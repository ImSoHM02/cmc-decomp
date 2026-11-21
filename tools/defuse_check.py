#!/usr/bin/env python3
"""Def-use gate for register-only near-misses: same instructions, other registers.

    python tools/defuse_check.py [--report PATH] [--unit U] [--function F] [--no-detail]
    python tools/defuse_check.py --selftest

A function below 100% whose instructions are the original's one for one, apart from
register numbers (same opcodes, immediates, relocation types, call targets and branch
targets), looks like a pure register-allocation miss. It is not always one: `a < b` and
`b < a` compile to the same `slt` with the operands' registers swapped, and so do swapped
arguments or swapped stores. For each such function this computes reaching definitions on
both sides (registers, HI/LO, the FPU condition, the VU0 accumulator and stack slots; a
call defines the caller-saved registers; a branch's delay slot runs before the call or the
return it belongs to) and checks that each instruction reads its operands from the same
defining instructions as the original. A mismatch is followed through the def-use chains
(through moves too: swapped if/else arms differ only at their moves) to the values that
matter: stores, also to the stack, compares and branches, the arguments a callee reads and
the returned v0/f0. One line per function:

    OK    every instruction reads what the original's reads
    NOTE  only differences that cannot change behaviour: commuted operands of a
          commutative operation, a register only an indirect call in the callee could read
          (a varargs or unknown callee: one the original does not pass), v0 at return that
          no caller reads (tools/argmap.py), or in what looks like a void function
    WARN  a store, compare, call argument or returned value reads another definition than
          the original (named with the instruction that first differs)
    SKIP  (detail only) not a register-only near-miss; equiv_check and behav_check cover it

--no-detail prints the WARN and KNOWN lines and the summary only. The exit code is 1 on
any WARN that config/gate_known.txt does not list (a listed one prints as KNOWN).
A function config/linkcheck.txt lists is judged by tools/linkcheck.sh on the trial linked
object (ruling linkcheck1): here it prints as LINKED (with --no-detail only in the
summary's count), whatever its verdict on the base object, and never sets the exit code.
With --object (linkcheck.sh's own run) the list is not read.
"""
import argparse
import re
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import argmap  # noqa: E402
import mipsfn  # noqa: E402
from argmap import uses_defs  # noqa: E402

GPR = mipsfn.GPR_NAMES
CALLER_SAVED = [("g", r) for r in sorted(mipsfn.CALLER_SAVED_GPR)] + \
               [("f", r) for r in sorted(mipsfn.CALLER_SAVED_FPR)] + ["hi", "lo", "fcc", "acc"]
ARGS = [("g", r) for r in mipsfn.ARG_GPR] + [("f", r) for r in mipsfn.ARG_FPR]
FIXED_ENTRY = {("g", 29), ("g", 31), ("g", 28)} | set(ARGS)
CALLEE_SAVED = {("g", r) for r in range(16, 24)} | {("g", 30)} | {("f", r) for r in range(20, 32)}

COMMUTATIVE = {"addu", "add", "daddu", "dadd", "and", "or", "xor", "nor", "mult", "multu",
               "mult1", "multu1", "add.s", "mul.s", "max.s", "min.s", "c.eq.s", "beq", "bne",
               "beql", "bnel", "paddw", "paddh", "paddb", "pand", "por", "pxor", "pnor",
               "madd", "maddu", "madd1", "maddu1", "adda.s", "mula.s"}
MOVES = {"move", "or", "addu", "daddu", "paddub", "padduw", "por", "mov.s"}
SPECIAL_REGS = ("zero", "sp", "ra", "gp")
REGTOK = re.compile(r"\$(\w+)")


def _r(x, field):
    return mipsfn._r(x, field)


# ---------------------------------------------------------------- shape

def shapes(func, ins, ctx, targets):
    """Per instruction a register-free shape: mnemonic and operands with registers masked
    ($zero, $sp, $ra, $gp kept), branch and jump targets as instruction indices, call
    targets by symbol, a relocated immediate as the relocation type."""
    out = []
    for i, x in enumerate(ins):
        txt = " ".join(x.disassemble().split())

        def reg(m):
            n = m.group(1)
            if n in SPECIAL_REGS:
                return "$" + n
            return "$F" if re.fullmatch(r"f\d+", n) else "$R"
        txt = REGTOK.sub(reg, txt)
        rl = func.relocs.get(i * 4)
        if x.isBranch():
            txt = re.sub(r"\. \+ 4 \+ \(.*\)$", f"@{targets.get(i)}", txt)
        elif x.isJType():
            loc = mipsfn._jump_local(func, x, i)
            if loc is not None:
                txt = f"{x.getOpcodeName()} @{loc}"
            elif rl:
                t, sym, add = rl[0]
                field = (x.getRaw() & 0x3FFFFFF) << 2
                a = add if add is not None else (field if sym.type == mipsfn.STT_SECTION else 0)
                txt = f"{x.getOpcodeName()} {ctx.resolve(func, sym, a)[1]}"
        elif rl:
            txt = re.sub(r"(-?0x[0-9A-Fa-f]+|-?\b\d+\b)(?=\(|$)", f"%r{rl[0][0]}", txt)
        out.append(txt)
    return out


# ---------------------------------------------------------------- reaching definitions

class Side:
    """Reaching definitions for one side. A definition is an instruction index, or
    ('entry', reg) for a value the function received."""

    def __init__(self, func, ctx):
        self.func = func
        self.ins = mipsfn.decode(func)
        self.blocks, self.targets = mipsfn._blocks(func, self.ins)
        self.ud = [uses_defs(x) for x in self.ins]
        self.calls = {i for i, x in enumerate(self.ins) if x.isFunctionCall()}
        self.shapes = shapes(func, self.ins, ctx, self.targets)
        self.reads = {}      # index -> [(role, frozenset of defs)]
        self.callargs = {}   # call index -> {reg: defs}
        self.rets = {}       # return index -> {reg: defs}
        self.moves = {}      # index -> defs of the moved value
        self._solve()

    def _entry(self, reg):
        if reg in FIXED_ENTRY:
            return frozenset({("entry", reg)})
        if reg in CALLEE_SAVED:
            return frozenset({("entry", "callee-saved")})
        return frozenset({("entry", "undefined")})

    def _get(self, st, reg):
        v = st.get(reg)
        return v if v is not None else self._entry(reg)

    def _apply(self, st, i, record, phase="all"):
        """Apply instruction i to st. phase 'pre' (a branch's or call's own reads),
        'post' (a call's argument reads and clobbers, a return's reads) or 'all'."""
        x = self.ins[i]
        uses, defs, stack = self.ud[i]
        jumpish = x.isBranch() or x.isJump() or x.isFunctionCall()
        if phase in ("pre", "all"):
            reads = []
            for role, reg in uses:
                if jumpish and reg == ("g", 31) and x.isReturn():
                    continue
                reads.append((role, self._get(st, reg)))
            if stack and stack[0] == "load":
                reads.append(("stack", self._get(st, ("stack", stack[1]))))
            if record:
                self.reads[i] = reads
                if x.getOpcodeName() in MOVES and len(uses) >= 1 and defs:
                    srcs = [d for role, d in reads if d != frozenset({("entry", "zero")})]
                    real = [(role, reg) for role, reg in uses if reg != ("g", 0)]
                    if len(real) == 1:
                        self.moves[i] = self._get(st, real[0][1])
            if not jumpish:
                for d in defs:
                    st[d] = frozenset({i})
                if stack and stack[0] == "store":
                    st[("stack", stack[1])] = frozenset({i})
        if phase in ("post", "all") and jumpish:
            if x.isFunctionCall() or (x.isJump() and not x.isReturn() and not x.isBranch()
                                      and mipsfn._jump_local(self.func, x, i) is None
                                      and not x.isJumptableJump()):
                if record:
                    self.callargs[i] = {r: self._get(st, r) for r in ARGS}
                for r in CALLER_SAVED:
                    st[r] = frozenset({i})
                for d in defs:
                    st[d] = frozenset({i})
            elif x.isReturn():
                if record:
                    self.rets[i] = {("g", 2): self._get(st, ("g", 2)), ("f", 0): self._get(st, ("f", 0))}

    def _run_block(self, s, st, record):
        e, succ, br = self.blocks[s]
        fall = None
        i = s
        while i < e:
            x = self.ins[i]
            if (x.isBranch() or x.isJump() or x.isFunctionCall()) and i + 1 < e:
                self._apply(st, i, record, "pre")
                if x.isBranchLikely():
                    fall = dict(st)
                self._apply(st, i + 1, record, "all")
                self._apply(st, i, record, "post")
                i += 2
                continue
            self._apply(st, i, record, "all")
            i += 1
        return st, fall

    def _solve(self):
        state_in = {0: {}}
        work = [0]
        n = 0
        while work and n < 5000:
            n += 1
            s = work.pop()
            st, fall = self._run_block(s, dict(state_in[s]), False)
            e, succ, br = self.blocks[s]
            for t in succ:
                out = fall if fall is not None and t == e else st
                old = state_in.get(t)
                if old is None:
                    state_in[t] = dict(out)
                    work.append(t)
                    continue
                new = dict(old)
                changed = False
                for k in set(old) | set(out):
                    v = self._get(old, k) | self._get(out, k)
                    if v != old.get(k):
                        if k in old or v != self._entry(k):
                            new[k] = v
                            changed = True
                if changed:
                    state_in[t] = new
                    work.append(t)
        for s in self.blocks:
            if s in state_in:
                self._run_block(s, dict(state_in[s]), True)

    def canon(self, defs, seen=None):
        """Defs with moves followed to the value they copy."""
        seen = seen or set()
        out = set()
        for d in defs:
            if isinstance(d, int) and d in self.moves and d not in seen:
                out |= self.canon(self.moves[d], seen | {d})
            else:
                out.add(d)
        return frozenset(out)


# ---------------------------------------------------------------- comparing

def compare(ours, orig, ctx=None, amap=None):
    """(verdict, [(level, text)]) for two Funcs: SKIP when not register-only. amap
    (argmap.ArgMap) says which registers a callee reads and whether callers read this
    function's return."""
    ctx = ctx or mipsfn.Context(map_locals=True)
    a, b = Side(ours, ctx), Side(orig, ctx)
    if len(a.ins) != len(b.ins):
        return "SKIP", [("SKIP", f"not register-only: {len(a.ins)} instructions against {len(b.ins)}")]
    diff = [i for i in range(len(a.ins)) if a.shapes[i] != b.shapes[i]]
    if diff:
        i = diff[0]
        return "SKIP", [("SKIP", f"not register-only: {len(diff)} of {len(a.ins)} instructions differ, "
                                 f"first at {i * 4:#x}: {a.shapes[i]} against {b.shapes[i]}")]
    out = []

    def dis(side, i):
        return " ".join(side.ins[i].disassemble().split())

    # instructions whose operands come from other definitions
    bad, commuted = {}, set()
    for i in sorted(set(a.reads) | set(b.reads)):
        ra, rb = a.reads.get(i), b.reads.get(i)
        if ra is None or rb is None:
            continue
        da = [a.canon(d) for _, d in ra]
        db = [b.canon(d) for _, d in rb]
        if da == db:
            continue
        if a.ins[i].getOpcodeName() in COMMUTATIVE and Counter(da) == Counter(db):
            commuted.add(i)
            continue
        bad[i] = f"{i * 4:#x} `{dis(a, i)}` against the original's `{dis(b, i)}`"
    # taint: instructions whose value depends on a bad one (ours' chains)
    tainted = {i: i for i in bad}
    changed = True
    while changed:
        changed = False
        for i, rd in a.reads.items():
            if i in tainted:
                continue
            for _, d in rd:
                # the raw definitions, not canon(): a move that reads another value is a
                # definition of its own, and the value it carries stays tainted
                src = next((tainted[x] for x in d if isinstance(x, int) and x in tainted), None)
                if src is not None:
                    tainted[i] = src
                    changed = True
                    break

    def why(i):
        root = tainted.get(i)
        return bad.get(root, "") if root is not None else ""

    # sinks: stores, also to the stack (a register save reads its register's entry value,
    # one wildcard on both sides), compares and branches, call arguments, returns
    consumed = set()
    for i, x in enumerate(b.ins):
        if i in b.reads and (x.doesStore() or x.isBranch() or _is_compare(x)):
            for _, d in b.reads[i]:
                consumed |= {y for y in b.canon(d) if isinstance(y, int)}
    for c, regs in b.callargs.items():
        for d in regs.values():
            consumed |= {y for y in b.canon(d) if isinstance(y, int)}
    for i, x in enumerate(a.ins):
        kind = "store" if x.doesStore() else \
            "compare" if x.isBranch() or _is_compare(x) else None
        if kind and i in tainted:
            out.append(("WARN", f"{kind} at {i * 4:#x} (`{dis(a, i)}`) reads another value: {why(i)}"))
    for c in sorted(set(a.callargs) & set(b.callargs)):
        aa, bb = a.callargs[c], b.callargs[c]
        top = max((k for k, r in enumerate(ARGS[:8]) if _written(b, bb[r], c)), default=-1)
        topf = max((k for k, r in enumerate(ARGS[8:]) if _written(b, bb[r], c)), default=-1)
        callee = None
        if amap is not None:
            t = mipsfn.call_target(ours, ctx, a.ins[c], c)
            callee = amap.lookup(t) if t is not None else None
            if callee is not None and callee.varargs:
                callee = None
        for k, r in enumerate(ARGS):
            name = GPR[r[1]] if r[0] == "g" else f"f{r[1]}"
            if callee is not None and name not in callee.reads and name not in callee.maybe:
                continue
            da, db = a.canon(aa[r]), b.canon(bb[r])
            taint = next((tainted[x] for x in aa[r] if isinstance(x, int) and x in tainted and x not in a.calls), None)
            if da == db and taint is None:
                continue
            idx = k if k < 8 else k - 8
            wa, wb = _written(a, aa[r], c), _written(b, bb[r], c)
            read = callee is not None and name in callee.reads
            if not wa and not wb and not read:
                continue
            if callee is not None and not read and wa != wb:
                out.append(("NOTE", f"call at {c * 4:#x}: {name} is set on one side, and only an "
                                    f"indirect call in the callee could read it"))
                continue
            if wa and not wb and idx > (top if k < 8 else topf) and not read:
                out.append(("NOTE", f"call at {c * 4:#x}: ours sets {name}, the original does not"))
                continue
            root = bad.get(taint, "") if taint is not None else ""
            out.append(("WARN", f"call at {c * 4:#x} (`{dis(a, c)}`) argument {name} reads another value"
                                + (f": {root}" if root else "")))
    me = amap.lookup(orig.name) if amap is not None else None
    for r in sorted(set(a.rets) & set(b.rets)):
        for reg, name in ((("g", 2), "v0"), (("f", 0), "f0")):
            da, db = a.canon(a.rets[r][reg]), b.canon(b.rets[r][reg])
            taint = next((tainted[x] for x in a.rets[r][reg] if isinstance(x, int) and x in tainted), None)
            if da == db and taint is None:
                continue
            status = me.returns(name) if me is not None else "unknown"
            real_b = {x for x in db if isinstance(x, int) and x not in b.calls}
            if status == "void":
                out.append(("NOTE", f"{name} at return {r * 4:#x} differs (no caller reads it)"))
                continue
            if status != "yes" and (not real_b or real_b & consumed or (
                    da != db and not any(isinstance(x, int) for x in da) and not real_b)):
                out.append(("NOTE", f"{name} at return {r * 4:#x} differs (a void function?)"))
                continue
            root = bad.get(taint, "") if taint is not None else ""
            out.append(("WARN", f"{name} at return {r * 4:#x} reads another value" + (f": {root}" if root else "")))
    if commuted and not any(l == "WARN" for l, _ in out):
        out.append(("NOTE", f"commuted operands at {', '.join(f'{i * 4:#x}' for i in sorted(commuted)[:4])}"))
    if bad and not any(l == "WARN" for l, _ in out):
        out.append(("NOTE", f"{len(bad)} instruction(s) read other definitions but no store, compare, "
                            f"argument or return depends on them; first {next(iter(bad.values()))}"))
    seen, items = set(), []
    for it in out:
        if it not in seen:
            seen.add(it)
            items.append(it)
    verdict = "WARN" if any(l == "WARN" for l, _ in items) else "NOTE" if items else "OK"
    return verdict, items


def _is_compare(x):
    n = x.getOpcodeName()
    return n in ("slt", "sltu", "slti", "sltiu") or (n.startswith("c.") and n[-2:] in (".s", ".d"))


def _written(side, defs, call):
    """True if the value at a call was set by an instruction (not received at entry or left
    by an earlier call)."""
    return any(isinstance(d, int) and d not in side.calls for d in defs)


# ---------------------------------------------------------------- the project run

def run(args):
    report = mipsfn.report_path(args.report)
    ctx = mipsfn.Context(map_locals=True)
    counts = Counter()
    known = mipsfn.KnownFindings("defuse", complete=not (args.unit or args.function), linked=not args.object)
    amap = argmap.load(ctx)
    for uname, name, p, mine, orig in mipsfn.iter_gate_functions(report, args.unit, args.function, counts,
                                                                    mipsfn.object_arg(args)):
        try:
            ctx.pair_locals(mine, orig)
            verdict, items = compare(mine, orig, ctx, amap)
        except Exception as e:  # one bad function must not hide the rest
            verdict, items = "WARN", [("WARN", f"analysis failed: {type(e).__name__}: {e}")]
        verdict, tag = known.judge(verdict, "WARN", f"{uname}:{name}", items, mipsfn.code_key(mine), mipsfn.code_of(mine))
        counts[verdict] += 1
        pc = f" {p:.1f}%" if p is not None else ""
        line = mipsfn.gate_line(f"{uname} {name}{pc}", verdict, tag, items, "WARN", args.no_detail)
        if line is not None:
            print(line)
    for line in known.finish():
        print(line)
    checked = counts["OK"] + counts["NOTE"] + counts["WARN"] + counts["KNOWN"]
    print(f"defuse_check: {checked} register-only checked, OK {counts['OK']}, NOTE {counts['NOTE']}, "
          f"WARN {counts['WARN']}, KNOWN {counts['KNOWN']}, LINKED {counts['LINKED']}; {counts['SKIP']} not register-only, {counts['exact']} exact, "
          f"{counts['not decompiled']} not decompiled (report {mipsfn.report_label(report)})")
    return 1 if counts["WARN"] or known.errors else 0


# ---------------------------------------------------------------- selftest

C_PRELUDE = r"""
typedef struct S { int a; int b; short h; signed char sc; unsigned char uc; float f; } S;
extern "C" { void fa(int); void fb(int); void f2(int, int); void fc(S *); int fr(int); }
"""

C_CASES = [
    ("a < b against b < a",
     "extern \"C\" int t(int a, int b) { if (a < b) fa(1); return 0; }",
     "extern \"C\" int t(int a, int b) { if (b < a) fa(1); return 0; }", "WARN", "compare at"),
    ("a <= b against b <= a in a returned value",
     "extern \"C\" int t(int a, int b) { return a <= b; }",
     "extern \"C\" int t(int a, int b) { return b <= a; }", "WARN", "v0 at return"),
    ("swapped stores",
     "extern \"C\" void t(S *s, int x, int y) { s->a = x; s->b = y; }",
     "extern \"C\" void t(S *s, int x, int y) { s->a = y; s->b = x; }", "WARN", "store at"),
    ("wrong-field value stored, same instructions",
     "extern \"C\" void t(S *s, S *u, S *w) { s->a = u->b; }",
     "extern \"C\" void t(S *s, S *u, S *w) { s->a = w->b; }", "WARN", "store at"),
    ("identical",
     "extern \"C\" void t(S *s, int x) { if (s->a < x) fa(s->b); }",
     "extern \"C\" void t(S *s, int x) { if (s->a < x) fa(s->b); }", "OK", ""),
    ("not register-only",
     "extern \"C\" int t(int x) { return x + 1; }",
     "extern \"C\" int t(int x) { return x + 2; }", "SKIP", "not register-only"),
]

_ARMS = """
    beqz  $a1, 1f
    nop
    b     2f
    move  {2}, {0}
1:  move  {2}, {1}
2:  jr    $ra
    sw    {2}, 0($a0)
"""
_ARMS_CALL = """
    addiu $sp, $sp, -16
    sd    $ra, 0($sp)
    beqz  $a1, 1f
    nop
    b     2f
    move  $a0, {0}
1:  move  $a0, {1}
2:  jal   fa
    nop
    ld    $ra, 0($sp)
    jr    $ra
    addiu $sp, $sp, 16
"""
_STACK = """
    addiu $sp, $sp, -32
    sd    $ra, 0($sp)
    move  {1}, {0}
    sw    {1}, 16($sp)
    jal   fa
    addiu $a0, $sp, 16
    ld    $ra, 0($sp)
    jr    $ra
    addiu $sp, $sp, 32
"""
ASM_CASES = [
    ("other registers, same flow",
     """
    addiu $sp, $sp, -16
    sd    $ra, 0($sp)
    lw    $v0, 8($a0)
    lw    $v1, 12($a0)
    subu  $a0, $v0, $v1
    jal   fa
    nop
    ld    $ra, 0($sp)
    jr    $ra
    addiu $sp, $sp, 16
""", """
    addiu $sp, $sp, -16
    sd    $ra, 0($sp)
    lw    $13, 8($a0)
    lw    $12, 12($a0)
    subu  $a0, $13, $12
    jal   fa
    nop
    ld    $ra, 0($sp)
    jr    $ra
    addiu $sp, $sp, 16
""", "OK", ""),
    ("subtraction operands swapped",
     """
    addiu $sp, $sp, -16
    sd    $ra, 0($sp)
    lw    $v0, 8($a0)
    lw    $v1, 12($a0)
    subu  $a0, $v0, $v1
    jal   fa
    nop
    ld    $ra, 0($sp)
    jr    $ra
    addiu $sp, $sp, 16
""", """
    addiu $sp, $sp, -16
    sd    $ra, 0($sp)
    lw    $v0, 8($a0)
    lw    $v1, 12($a0)
    subu  $a0, $v1, $v0
    jal   fa
    nop
    ld    $ra, 0($sp)
    jr    $ra
    addiu $sp, $sp, 16
""", "WARN", "argument a0"),
    ("addition operands commuted",
     """
    lw    $v0, 8($a0)
    lw    $v1, 12($a0)
    addu  $v0, $v0, $v1
    jr    $ra
    nop
""", """
    lw    $v0, 8($a0)
    lw    $v1, 12($a0)
    addu  $v0, $v1, $v0
    jr    $ra
    nop
""", "NOTE", "commuted"),
    ("swapped call arguments",
     """
    addiu $sp, $sp, -16
    sd    $ra, 0($sp)
    lw    $v0, 8($a0)
    lw    $v1, 12($a0)
    move  $a0, $v0
    jal   f2
    move  $a1, $v1
    ld    $ra, 0($sp)
    jr    $ra
    addiu $sp, $sp, 16
""", """
    addiu $sp, $sp, -16
    sd    $ra, 0($sp)
    lw    $v0, 8($a0)
    lw    $v1, 12($a0)
    move  $a0, $v1
    jal   f2
    move  $a1, $v0
    ld    $ra, 0($sp)
    jr    $ra
    addiu $sp, $sp, 16
""", "WARN", "argument a0"),
    ("void function, other scratch register",
     """
    lw    $v0, 4($a0)
    addiu $v0, $v0, 1
    jr    $ra
    sw    $v0, 0($a0)
""", """
    lw    $v1, 4($a0)
    addiu $v1, $v1, 1
    jr    $ra
    sw    $v1, 0($a0)
""", "NOTE", "void function"),
    ("returned value left in another register",
     """
    lw    $v0, 4($a0)
    jr    $ra
    nop
""", """
    lw    $v1, 4($a0)
    jr    $ra
    nop
""", "WARN", "v0 at return"),
    ("if/else arms swapped, the merged value stored",
     _ARMS.format("$a2", "$a3", "$v1"), _ARMS.format("$a3", "$a2", "$v1"), "WARN", "store at"),
    ("if/else arms the same, the merged value in another register",
     _ARMS.format("$a2", "$a3", "$v1"), _ARMS.format("$a2", "$a3", "$t0"), "OK", ""),
    ("if/else arms swapped, the merged value passed to a call",
     _ARMS_CALL.format("$a3", "$a2"), _ARMS_CALL.format("$a2", "$a3"), "WARN", "argument a0"),
    ("if/else arms the same, the merged value passed to a call",
     _ARMS_CALL.format("$a3", "$a2"), _ARMS_CALL.format("$a3", "$a2"), "OK", ""),
    ("wrong value into a stack slot", _STACK.format("$a1", "$s0"), _STACK.format("$a2", "$s0"), "WARN", "store at"),
    ("a stack slot written from another register, the same value",
     _STACK.format("$a1", "$s0"), _STACK.format("$a1", "$s1"), "OK", ""),
    ("register saves in another order",
     """
    addiu $sp, $sp, -32
    sd    $s0, 0($sp)
    sd    $s1, 8($sp)
    move  $s0, $a0
    move  $s1, $a1
    sw    $s1, 0($s0)
    ld    $s0, 0($sp)
    ld    $s1, 8($sp)
    jr    $ra
    addiu $sp, $sp, 32
""", """
    addiu $sp, $sp, -32
    sd    $s1, 0($sp)
    sd    $s0, 8($sp)
    move  $s1, $a0
    move  $s0, $a1
    sw    $s0, 0($s1)
    ld    $s1, 0($sp)
    ld    $s0, 8($sp)
    jr    $ra
    addiu $sp, $sp, 32
""", "OK", ""),
    ("value read before the delay slot overwrites it",
     """
    lw    $14, 0($a0)
    beq   $14, $zero, 1f
    lw    $14, 4($a0)
    sw    $14, 8($a0)
1:  jr    $ra
    nop
""", """
    lw    $14, 0($a0)
    beq   $14, $zero, 1f
    lw    $15, 4($a0)
    sw    $15, 8($a0)
1:  jr    $ra
    nop
""", "OK", ""),
]


# Callee-reads map: reads2 reads a0 and a1, reads1 reads a0 only, gives returns v0 to a caller
# that reads it, novalue's v0 nobody reads, indirect reads a0 and could forward the rest.
ARG_CALLEES = """
.set noreorder
.set noat
.text
.globl reads2
.type reads2, @function
reads2:
    jr    $ra
    sw    $a1, 4($a0)
.size reads2, .-reads2
.globl reads1
.type reads1, @function
reads1:
    jr    $ra
    sw    $a0, 4($a0)
.size reads1, .-reads1
.globl gives
.type gives, @function
gives:
    jr    $ra
    lw    $v0, 0($a0)
.size gives, .-gives
.globl novalue
.type novalue, @function
novalue:
    lw    $v0, 0($a0)
    jr    $ra
    sw    $v0, 4($a0)
.size novalue, .-novalue
.globl reader
.type reader, @function
reader:
    addiu $sp, $sp, -16
    sd    $ra, 0($sp)
    jal   gives
    nop
    jal   novalue
    sw    $v0, 8($sp)
    ld    $ra, 0($sp)
    jr    $ra
    addiu $sp, $sp, 16
.size reader, .-reader
.globl indirect
.type indirect, @function
indirect:
    lw    $t9, 0($a0)
    jr    $t9
    nop
.size indirect, .-indirect
"""


def _call(callee, reg, slot="nop"):
    return f"""
    addiu $sp, $sp, -16
    sd    $ra, 0($sp)
    lw    {reg}, 4($a0)
    jal   {callee}
    {slot}
    ld    $ra, 0($sp)
    jr    $ra
    addiu $sp, $sp, 16
"""


# (name, original, ours, verdict, words, the map entry t takes or None)
ARG_CASES = [
    ("a register the callee reads is missing", _call("reads2", "$a1"), _call("reads2", "$a2"),
     "WARN", "argument a1", None),
    ("a register the callee does not read differs", _call("reads1", "$a1"), _call("reads1", "$a2"), "OK", "", None),
    ("a set register in the callee's unread high half", _call("reads1", "$t0"), _call("reads1", "$a1"), "OK", "", None),
    ("the delay slot sets the read register", _call("reads2", "$v0", "move $a1, $v0"), _call("reads2", "$v0", "move $a2, $v0"),
     "WARN", "argument a1", None),
    ("only an indirect call could read it, one side sets it", _call("indirect", "$a1"), _call("indirect", "$a2"),
     "NOTE", "only an", None),
    ("a returned value a caller reads", "lw $v0, 0($a0)\n jr $ra\n nop\n", "lw $v1, 0($a0)\n jr $ra\n nop\n",
     "WARN", "v0 at return", "gives"),
    ("v0 no caller reads", "lw $v0, 0($a0)\n jr $ra\n nop\n", "lw $v1, 0($a0)\n jr $ra\n nop\n",
     "NOTE", "no caller reads it", "novalue"),
]


def _arg_selftest(kit):
    failed = 0
    amap = argmap.ArgMap(argmap.from_functions(mipsfn.load_functions(kit.assemble(ARG_CALLEES, wrap=False), "orig")), None)
    for name, ref, new, want, words, who in ARG_CASES:
        m = amap
        if who:
            m = argmap.ArgMap({}, None)
            m.by_name["t"] = amap.lookup(who)
        ref_f, new_f = kit.func(kit.assemble(ref), "orig"), kit.func(kit.assemble(new), "ours")
        same = compare(ref_f, ref_f, kit.ctx, m)[0]
        verdict, items = compare(new_f, ref_f, kit.ctx, m)
        text = "; ".join(t for _, t in items)
        ok = verdict == want and words in text and same == "OK"
        failed += not ok
        print(f"selftest {'ok  ' if ok else 'FAIL'} {name}: {verdict}" + (f" ({text})" if text else "")
              + ("" if ok else f" [wanted {want} with '{words}'; self-compare {same}]"))
    return failed, len(ARG_CASES)


def selftest():
    kit = mipsfn.SelftestKit(C_PRELUDE)
    if kit.missing():
        print(f"selftest: missing {', '.join(kit.missing())} (run tools/lane/setup.sh)")
        return 2
    failed = 0
    with kit:
        cases = [(n, a, b, v, w, kit.compile_c) for n, a, b, v, w in C_CASES] + \
                [(n, a, b, v, w, kit.assemble) for n, a, b, v, w in ASM_CASES]
        for name, ref, new, want, words, build in cases:
            try:
                ref_f = kit.func(build(ref), "orig")
                new_f = kit.func(build(new), "ours")
                same = compare(ref_f, ref_f, kit.ctx)[0]
                verdict, items = compare(new_f, ref_f, kit.ctx)
            except Exception as e:
                print(f"selftest FAIL {name}: {type(e).__name__}: {e}")
                failed += 1
                continue
            text = "; ".join(t for _, t in items)
            ok = verdict == want and words in text and same == "OK"
            failed += not ok
            print(f"selftest {'ok  ' if ok else 'FAIL'} {name}: {verdict}" + (f" ({text})" if text else "")
                  + ("" if ok else f" [wanted {want} with '{words}'; self-compare {same}]"))
        arg_failed, arg_total = _arg_selftest(kit)
    failed += arg_failed
    print(f"selftest: {len(cases) + arg_total - failed}/{len(cases) + arg_total} passed")
    return 1 if failed else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--report", help="objdiff report (default: newest build/*/report.json)")
    ap.add_argument("--unit", help="only this unit (alchemy/alchemy_1027F0 or alchemy_1027F0)")
    ap.add_argument("--function", help="only this function")
    ap.add_argument("--object", help="read our function from this object (a trial linked object, tools/lane/trycheck.sh) instead of the objdiff base object; needs --unit and --function")
    ap.add_argument("--no-detail", action="store_true", help="WARN lines and the summary only")
    ap.add_argument("--selftest", action="store_true", help="run the built-in cases")
    args = ap.parse_args()
    sys.exit(selftest() if args.selftest else run(args))


if __name__ == "__main__":
    main()
