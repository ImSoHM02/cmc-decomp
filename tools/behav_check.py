#!/usr/bin/env python3
"""Value-provenance gate: where each stored, compared, returned or passed value comes from.

    python tools/behav_check.py [--report PATH] [--unit U] [--function F] [--no-detail]
    python tools/behav_check.py --selftest

For every function below 100% in the objdiff report (default: the newest
build/*/report.json) that our objdiff base object defines, this takes the values that leave
the function or decide its path (tools/mipsfn.py): every store off the stack, every compare,
every call's argument registers and the return registers. Each value is an expression over
leaves: an argument, a constant, a field (base, offset, width), a stack address, a data
symbol or literal, a call's return. The two sides' values are paired by where they go (the
store's address, the k-th call to the same target, the compare) and compared by evaluating
both expressions on random leaf values, so `x * 4` and `x << 2` or `a + b` and `b + a` are
the same value while `a - b` and `b - a` are not. One line per function:

    OK    every paired value is the same
    SOFT  differences that cannot change behaviour, or that the analysis cannot decide:
          a stack slot's address, a value it lost track of, a store or compare only one
          side has (equiv_check's domain), a register set before a call that the original
          does not pass, v0 in what looks like a void function
    HIT   a value from a wrong field, base, constant, argument, data symbol or call; a store
          of the right value to the wrong place; reversed compare operands (a < b against
          b < a); a different expression over the same leaves

--no-detail prints the HIT and KNOWN lines and the summary only. The exit code is 1 on
any HIT that config/gate_known.txt does not list (a listed one prints as KNOWN).
"""
import argparse
import hashlib
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import mipsfn  # noqa: E402
from mipsfn import describe  # noqa: E402

M = 0xFFFFFFFF
SEEDS = (1, 2, 3, 4, 5, 6)
FLOATW = ("f", "df")
MULDIV = ("mult", "multu", "div", "divu")
# MMI operations that copy the other operand when one is zero (the compiler's 128-bit moves)
MOVE_WITH_ZERO = ("paddub", "padduh", "padduw", "paddb", "paddh", "paddw", "por", "pxor")


class Unknown(Exception):
    pass


def _sx(v, bits):
    v &= (1 << bits) - 1
    return v - (1 << bits) if v >> (bits - 1) else v


# ---------------------------------------------------------------- evaluation

class Evaluator:
    """Evaluates a symbolic value on one side with random leaf values. Leaves draw their
    value from a keyed hash, so the same leaf has the same value on both sides; a field
    reads memory at the evaluated address, so `p->8` with p = a0 + 4 is `a0->0xc`."""

    def __init__(self, ctx, func, seed):
        self.ctx, self.func, self.seed = ctx, func, seed
        self.memo = {}

    def h(self, key):
        d = hashlib.blake2b(repr(key).encode(), digest_size=4,
                            key=self.seed.to_bytes(4, "little")).digest()
        return int.from_bytes(d, "little")

    def ev(self, v):
        if v is None:
            raise Unknown
        try:
            r = self.memo.get(v)
        except TypeError:
            r = None
        if r is not None:
            return r
        r = self._ev(v) & M
        try:
            self.memo[v] = r
        except TypeError:
            pass
        return r

    def _ev(self, v):
        k = v[0]
        if k == "const":
            return v[1]
        if k == "arg":
            return self.h(("arg", v[1]))
        if k == "ref":
            key = v[2]
            return key[1] if key[0] == "abs" else self.h(("ref", key))
        if k == "sp":
            return self.h(("sp", v[1]))
        if k == "ret":
            return self.h(("ret", v[1]))
        if k == "hi":
            return self.h(("hi", _hi_key(self.ctx, self.func, v)[0]))
        if k == "load":
            return self._load(v)
        if k == "op":
            return self._op(v[1], v[2])
        raise Unknown

    def literal(self, v):
        """The bytes a load from data reads when they are a constant: our own read-only
        literal, or a float in the original's data. Integer data is a variable."""
        base, width = v[1], v[3]
        if base is None or base[0] != "ref" or width not in mipsfn.NBYTES:
            return None
        n = mipsfn.NBYTES[width]
        key = base[2]
        if key[0] == "local":
            return self.ctx.local_bytes(self.func, key, n)
        if key[0] == "abs" and width in FLOATW:
            return self.ctx.image.read(key[1], n)
        return None

    def _load(self, v):
        _, base, off, width, uns = v
        lit = self.literal(v)
        if lit is not None:
            raw = int.from_bytes(lit, "little")
        else:
            raw = self.h(("mem", (self.ev(base) + off) & M, width))
        if width == "b":
            return raw & 0xFF if uns else _sx(raw, 8)
        if width == "h":
            return raw & 0xFFFF if uns else _sx(raw, 16)
        return raw

    def _op(self, name, args):
        if name in ("mflo", "mfhi") and args and args[0] is not None and args[0][0] == "op" \
                and args[0][1] in MULDIV and len(args[0][2]) == 2:
            inner = args[0]
            a, b = (self.ev(x) for x in inner[2])
            lo, hi = _muldiv(inner[1], a, b)
            if lo is None:
                return self.h((name, inner[1], a, b))
            return lo if name == "mflo" else hi
        vals = [self.ev(a) for a in args]
        if name in ("mult", "multu") and len(vals) == 2:
            return _muldiv(name, *vals)[0]
        if len(vals) == 2:
            a, b = vals
            if name == "add":
                return a + b
            if name == "sub":
                return a - b
            if name == "and":
                return a & b
            if name == "or":
                return a | b
            if name == "xor":
                return a ^ b
            if name == "nor":
                return ~(a | b)
            if name == "sll":
                return a << (b & 31)
            if name == "srl":
                return a >> (b & 31)
            if name == "sra":
                return _sx(a, 32) >> (b & 31)
            if name == "slt":
                return int(_sx(a, 32) < _sx(b, 32))
            if name == "sltu":
                return int(a < b)
        if name in MOVE_WITH_ZERO and len(vals) == 2 and 0 in vals:
            return vals[0] if vals[1] == 0 else vals[1]  # MWCC's `paddub rd, rs, $zero` move
        if len(vals) == 1 and name == "neg":
            return -vals[0]
        if name in mipsfn.COMMUTATIVE:
            vals = sorted(vals)
        return self.h(("op", name, tuple(vals)))  # an uninterpreted operation


def _hi_key(ctx, func, v):
    """(key, name) of the symbol a lone %hi half names (its %lo is elsewhere or unused)."""
    _, (t, sym, add), imm = v
    try:
        return ctx.resolve(func, sym, add if add is not None else mipsfn._sx32(imm << 16))
    except Exception:
        return ("hi", sym.name, imm), sym.name


def _muldiv(name, a, b):
    if name in ("mult", "div"):
        a, b = _sx(a, 32), _sx(b, 32)
    if name in ("mult", "multu"):
        p = a * b
        return p & M, (p >> 32) & M
    if b == 0:
        return None, None
    q = abs(a) // abs(b) * (1 if (a < 0) == (b < 0) else -1)  # C truncation
    return q & M, (a - q * b) & M


class Sides:
    """Per side: one evaluator per seed and a signature cache."""

    def __init__(self, ctx, func):
        self.evs = [Evaluator(ctx, func, s) for s in SEEDS]

    def sig(self, v):
        """The value's results over the seeds. A value that involves an unknown has its
        description instead (equal descriptions are the same computation on the same
        lost value); an entirely unknown value is ("lost", "?")."""
        if v is None:
            return ("lost", "?")
        try:
            return tuple(e.ev(v) for e in self.evs)
        except (Unknown, RecursionError):
            return ("lost", describe(v, 8))


# ---------------------------------------------------------------- leaves

def leaves(v, out=None):
    """Counter of (kind, text) leaves of a value: const, arg, field, data, stack, call, ?."""
    out = Counter() if out is None else out
    if v is None:
        out[("?", "?")] += 1
        return out
    k = v[0]
    if k == "const":
        out[("constant", describe(v))] += 1
    elif k == "arg":
        out[("argument", v[1])] += 1
    elif k in ("ref", "hi"):
        out[("data symbol", describe(v))] += 1
    elif k == "sp":
        out[("stack", describe(v))] += 1
    elif k == "ret":
        out[("call result", describe(v))] += 1
    elif k == "load":
        if v[1] is None:
            out[("?", "?")] += 1
        kind = "data symbol" if v[1] is not None and v[1][0] == "ref" else "field"
        out[(kind, describe(v, 8))] += 1
    elif k == "op":
        for a in v[2]:
            leaves(a, out)
    return out


def simplify(v):
    """Drop the compiler's moves (`paddub x, $zero`) so descriptions show the value."""
    if v is None:
        return v
    if v[0] == "op":
        args = tuple(simplify(a) for a in v[2])
        if v[1] in MOVE_WITH_ZERO and len(args) == 2 and ("const", 0) in args:
            return args[0] if args[1] == ("const", 0) else args[1]
        return ("op", v[1], args, v[3])
    if v[0] == "load":
        return ("load", simplify(v[1])) + tuple(v[2:])
    return v


def show(v):
    return describe(simplify(v), 6)


def classify(a, b):
    """(level, why) for two values that evaluate differently: ours a, the original's b."""
    la, lb = leaves(simplify(a)), leaves(simplify(b))
    if ("?", "?") in la or ("?", "?") in lb:
        return "SOFT", f"lost track ({show(a)} against the original's {show(b)})"
    only_a, only_b = la - lb, lb - la
    kinds = {k for k, _ in only_a} | {k for k, _ in only_b}
    if kinds and kinds <= {"stack"}:
        return "SOFT", f"stack address {show(a)} against the original's {show(b)}"
    if not kinds:
        return "HIT", f"expression differs: {show(a)} against the original's {show(b)}"
    order = ("field", "argument", "constant", "data symbol", "call result", "stack")
    names = [k for k in order if k in kinds]
    return "HIT", f"wrong {'/'.join(names)}: {show(a)} against the original's {show(b)}"


# ---------------------------------------------------------------- comparing sinks

def _pair_lists(xs, ys, same, score):
    """Pair two lists: first everything `same` says is equal, then the best `score` pairs.
    Returns (pairs of unequal items, leftovers of xs, leftovers of ys)."""
    xs, ys = list(xs), list(ys)
    for x in list(xs):
        for y in ys:
            if same(x, y):
                xs.remove(x)
                ys.remove(y)
                break
    pairs = []
    while xs and ys:
        best = max(((score(x, y), i, j) for i, x in enumerate(xs) for j, y in enumerate(ys)),
                   key=lambda t: t[0])
        if best[0] < 0:
            break
        pairs.append((xs.pop(best[1]), ys.pop(best[2])))
    return pairs, xs, ys


def _sim(a, b):
    la, lb = leaves(simplify(a)), leaves(simplify(b))
    return sum((la & lb).values())


def compare(ours, orig, ctx_ours=None, ctx_orig=None, ctx=None):
    """(verdict, [(level, text)]) for two Facts."""
    ctx = ctx or mipsfn.Context()
    so, sg = Sides(ctx, ours.func), Sides(ctx, orig.func)
    out = []

    def add(level, text):
        out.append((level, text))

    # values consumed somewhere (for telling a returned value from a scratch v0)
    def consumed(f, side):
        sigs = set()
        for st in f.stores:
            sigs.add(side.sig(st[4]))
        for c in f.calls:
            for v in c.args.values():
                sigs.add(side.sig(v))
        for cv in f.cmpvals:
            sigs.add(side.sig(cv[2]))
            sigs.add(side.sig(cv[3]))
        sigs.discard(None)
        return sigs

    # ---- stores, paired by the evaluated address and width
    def store_items(f, side):
        items = []
        for off, base, imm, width, val in f.stores:
            a = side.sig(("op", "add", (base, ("const", imm)), None)) if base is not None else None
            key = (a, width) if a is not None else (("?", describe(base, 4), imm), width)
            where = _where(base, imm, width)
            # a store keeps only its width's low bits: lb or lbu, sra or srl before an sb
            # store the same byte (mipsfn._demand_facts does the same for equiv_check)
            kept = val if width not in mipsfn.WIDTH_MASK or val is None else \
                ("op", "and", (val, ("const", mipsfn.WIDTH_MASK[width])), None)
            items.append((key, val, side.sig(kept), where))
        return items

    so_st, sg_st = store_items(ours, so), store_items(orig, sg)
    keys = {k for k, *_ in so_st} | {k for k, *_ in sg_st}
    rest_o, rest_g = [], []
    for key in sorted(keys, key=repr):
        xo = [s for s in so_st if s[0] == key]
        xg = [s for s in sg_st if s[0] == key]
        pairs, lo, lg = _pair_lists(xo, xg, lambda x, y: x[2] is not None and x[2] == y[2],
                                    lambda x, y: _sim(x[1], y[1]))
        for x, y in pairs:
            lvl, why = classify(x[1], y[1])
            add(lvl, f"store to {y[3]}: {why}")
        rest_o += lo
        rest_g += lg
    # the same value stored somewhere else: a wrong field or base on the store's side
    def lost(item):  # the address is not known (keyed by its description)
        return isinstance(item[0][0][0], str)

    for x in list(rest_o):
        y = next((y for y in rest_g if not isinstance(x[2][0], str) and y[2] == x[2] and y[0][1] == x[0][1]), None)
        if y is None:
            continue
        rest_o.remove(x)
        rest_g.remove(y)
        add("SOFT" if lost(x) or lost(y) else "HIT",
            f"stores {show(x[1])} to {x[3]}, the original to {y[3]}")
    for x in rest_o:
        add("SOFT", f"store to {x[3]} ({show(x[1])}) only in ours")
    for y in rest_g:
        add("SOFT", f"store to {y[3]} ({show(y[1])}) only in the original")

    # ---- calls: the k-th call to each target; argument registers
    def by_target(f):
        d = {}
        for c in f.calls:
            d.setdefault(c.target, []).append(c)
        return d

    co, cg = by_target(ours), by_target(orig)
    for target in sorted(set(co) & set(cg)):
        for k, (a, b) in enumerate(zip(co[target], cg[target])):
            gw = [r for r in b.args]
            top_g = max((_argidx(r) for r in gw if _argidx(r)[0] == 0), default=(0, -1))[1]
            top_f = max((_argidx(r) for r in gw if _argidx(r)[0] == 1), default=(1, -1))[1]
            regs = sorted(set(a.args) | set(b.args), key=_argidx)
            for r in regs:
                va = a.args[r] if r in a.args else a.regs.get(r)
                vb = b.args[r] if r in b.args else b.regs.get(r)
                sa, sb = so.sig(va), sg.sig(vb)
                if sa is not None and sa == sb:
                    continue
                fam, idx = _argidx(r)
                top = top_g if fam == 0 else top_f
                nth = f" (call {k + 1})" if len(co[target]) > 1 else ""
                # A register only we set before the call: an argument the original passes
                # through unchanged (its own a0-a3 or f12-f15), or a temporary the original
                # keeps elsewhere when the original has no value there or it is a4-a7
                # (t0-t3 under EABI) above the last register the original sets.
                if r not in b.args and (vb is None or (idx >= 4 and idx > top)):
                    add("SOFT", f"call {target}{nth}: ours also sets {r} = {show(va)} "
                                f"(a temporary or an argument the original does not pass)")
                    continue
                lvl, why = classify(va, vb)
                add(lvl, f"call {target}{nth} argument {r}: {why}")

    # ---- compares
    def cmp_items(f, side):
        items = []
        for off, kind, a, b in f.cmpvals:
            sa, sb = side.sig(a), side.sig(b)
            key = None if sa is None or sb is None else \
                (kind,) + (tuple(sorted((sa, sb), key=repr)) if kind in ("eq", "feq") else (sa, sb))
            items.append((kind, a, b, sa, sb, key))
        return items

    io, ig = cmp_items(ours, so), cmp_items(orig, sg)

    def cscore(x, y):
        if x[0] != y[0]:
            return -1
        s = (x[3] is not None and x[3] in (y[3], y[4])) + (x[4] is not None and x[4] in (y[3], y[4]))
        return 10 * s + _sim(x[1], y[1]) + _sim(x[2], y[2])

    pairs, lo, lg = _pair_lists(io, ig, lambda x, y: x[5] is not None and x[5] == y[5], cscore)
    for x, y in pairs:
        txt = f"{show(x[1])} {x[0]} {show(x[2])}"
        orig_txt = f"{show(y[1])} {y[0]} {show(y[2])}"
        if x[3] is not None and x[3] == y[4] and x[4] == y[3]:
            add("HIT", f"compare operands reversed: {txt} against the original's {orig_txt}")
            continue
        levels = []
        for va, vb, sa, sb in ((x[1], y[1], x[3], y[3]), (x[2], y[2], x[4], y[4])):
            if sa is not None and sa == sb:
                continue
            levels.append(classify(va, vb))
        lvl = "HIT" if any(l == "HIT" for l, _ in levels) else "SOFT"
        add(lvl, f"compare {txt} against the original's {orig_txt}"
                 + (f" ({levels[0][1].split(':')[0]})" if levels else ""))
    for x in lo:
        add("SOFT", f"compare {show(x[1])} {x[0]} {show(x[2])} only in ours")
    for y in lg:
        add("SOFT", f"compare {show(y[1])} {y[0]} {show(y[2])} only in the original")

    # ---- returns: v0 and f0 after the delay slot
    used_o, used_g = consumed(ours, so), consumed(orig, sg)
    for reg, idx in (("v0", 1), ("f0", 2)):
        ro = [r[idx] for r in ours.returns if r[idx] is not None]
        rg = [r[idx] for r in orig.returns if r[idx] is not None]
        if not ro and not rg:
            continue
        sro = {so.sig(v) for v in ro}
        srg = {sg.sig(v) for v in rg}
        mo = [v for v in ro if so.sig(v) not in srg or so.sig(v) is None]
        mg = [v for v in rg if sg.sig(v) not in sro or sg.sig(v) is None]
        if not mo and not mg:
            continue
        if not ro or not rg:
            v = (mo or mg)[0]
            add("SOFT", f"{reg} at return is {show(v)} only in {'ours' if mo else 'the original'}"
                        " (a void function?)")
            continue
        for va, vb in zip(_dedup(mo or ro, so), _dedup(mg or rg, sg)):
            scratch = (so.sig(va) in used_o or sg.sig(vb) in used_g
                       or va[0] == "ret" or vb[0] == "ret")
            lvl, why = classify(va, vb)
            if lvl == "HIT" and scratch:
                lvl, why = "SOFT", why + "; a temporary in a void function?"
            add(lvl, f"{reg} at return: {why}")

    out = _uniq(out)
    verdict = "HIT" if any(l == "HIT" for l, _ in out) else "SOFT" if out else "OK"
    return verdict, out


def _where(base, imm, width):
    b = describe(base, 3)
    if "->" in b or "(" in b:
        b = f"[{b}]"
    return f"{b}{imm:+#x}:{width}" if imm else f"{b}:{width}"


def _dedup(vals, side):
    seen, out = set(), []
    for v in vals:
        s = side.sig(v)
        if s is None or s not in seen:
            out.append(v)
            if s is not None:
                seen.add(s)
    return out


def _uniq(items):
    seen, out = set(), []
    for it in items:
        if it not in seen:
            seen.add(it)
            out.append(it)
    return out


def _argidx(r):
    """(0, n) for a0..a7, (1, n) for f12..f19."""
    if r.startswith("f"):
        return (1, int(r[1:]) - 12)
    return (0, mipsfn.GPR_NAMES.index(r) - 4)


# ---------------------------------------------------------------- the project run

def run(args):
    report = mipsfn.report_path(args.report)
    ctx = mipsfn.Context(map_locals=True)
    counts = Counter()
    known = mipsfn.KnownFindings("behav", complete=not (args.unit or args.function))
    for uname, name, p, mine, orig in mipsfn.iter_gate_functions(report, args.unit, args.function, counts):
        try:
            ctx.pair_locals(mine, orig)
            verdict, items = compare(mipsfn.analyze(mine, ctx), mipsfn.analyze(orig, ctx), ctx=ctx)
        except Exception as e:  # one bad function must not hide the rest
            verdict, items = "HIT", [("HIT", f"analysis failed: {type(e).__name__}: {e}")]
        verdict, tag = known.judge(verdict, "HIT", f"{uname}:{name}", items, mipsfn.code_of(mine))
        counts[verdict] += 1
        pc = f" {p:.1f}%" if p is not None else ""
        line = mipsfn.gate_line(f"{uname} {name}{pc}", verdict, tag, items, "HIT", args.no_detail)
        if line is not None:
            print(line)
    for line in known.finish():
        print(line)
    checked = counts["OK"] + counts["SOFT"] + counts["HIT"] + counts["KNOWN"]
    print(f"behav_check: {checked} checked, OK {counts['OK']}, SOFT {counts['SOFT']}, "
          f"HIT {counts['HIT']}, KNOWN {counts['KNOWN']}; {counts['exact']} exact, "
          f"{counts['not decompiled']} not decompiled (report {mipsfn.report_label(report)})")
    return 1 if counts["HIT"] or known.errors else 0


# ---------------------------------------------------------------- selftest

C_PRELUDE = r"""
typedef struct S { int a; int b; short h; signed char sc; unsigned char uc; float f; } S;
extern "C" { void fa(int); void fb(int); void f2(int, int); void fc(S *); int fr(int); }
"""

# (name, reference C, changed C, expected verdict, expected words)
C_CASES = [
    ("store of the wrong field's value",
     "extern \"C\" void t(S *s, S *u) { s->a = u->b; }",
     "extern \"C\" void t(S *s, S *u) { s->a = u->a; }", "HIT", "wrong field"),
    ("right value stored to the wrong field",
     "extern \"C\" void t(S *s, int v) { s->a = v; fa(0); }",
     "extern \"C\" void t(S *s, int v) { s->b = v; fa(0); }", "HIT", "the original to a0:w"),
    ("right value stored through the wrong base",
     "extern \"C\" void t(S *s, S *u, int v) { s->b = v; }",
     "extern \"C\" void t(S *s, S *u, int v) { u->b = v; }", "HIT", "the original to a0+0x4:w"),
    ("swapped call arguments",
     "extern \"C\" void t(int x, int y) { f2(x, y); }",
     "extern \"C\" void t(int x, int y) { f2(y, x); }", "HIT", "argument a0: wrong argument"),
    ("a < b against b < a",
     "extern \"C\" int t(int a, int b) { if (a < b) fa(1); return 0; }",
     "extern \"C\" int t(int a, int b) { if (b < a) fa(1); return 0; }", "HIT", "operands reversed"),
    ("wrong constant in a stored value",
     "extern \"C\" void t(S *s, int x) { s->b = x + 3; }",
     "extern \"C\" void t(S *s, int x) { s->b = x + 4; }", "HIT", "wrong constant"),
    ("wrong argument compared",
     "extern \"C\" void t(S *s, int x, int y) { if (s->a == x) fa(1); }",
     "extern \"C\" void t(S *s, int x, int y) { if (s->a == y) fa(1); }", "HIT", "wrong argument"),
    ("subtraction the other way round",
     "extern \"C\" int t(int a, int b) { return a - b; }",
     "extern \"C\" int t(int a, int b) { return b - a; }", "HIT", "expression differs"),
    ("wrong call result passed on",
     "extern \"C\" void t(int x) { int r = fr(x); fa(x); fb(r); }",
     "extern \"C\" void t(int x) { int r = fr(x); fa(r); fb(x); }", "HIT", "argument a0"),
    ("same value, other expression",
     "extern \"C\" int t(int x) { return (x + 1) * 4; }",
     "extern \"C\" int t(int x) { return x * 4 + 4; }", "OK", ""),
    ("commuted operands",
     "extern \"C\" void t(S *s, int x, int y) { s->a = x + y; s->b = x * y; }",
     "extern \"C\" void t(S *s, int x, int y) { s->a = y + x; s->b = y * x; }", "OK", ""),
    ("independent stores reordered",
     "extern \"C\" void t(S *s, int x, int y) { s->a = x; s->b = y; }",
     "extern \"C\" void t(S *s, int x, int y) { s->b = y; s->a = x; }", "OK", ""),
]

ASM_CASES = [
    ("other stack slot passed",
     """
    addiu $sp, $sp, -32
    sd    $ra, 0($sp)
    jal   fc
    addiu $a0, $sp, 16
    ld    $ra, 0($sp)
    jr    $ra
    addiu $sp, $sp, 32
""", """
    addiu $sp, $sp, -32
    sd    $ra, 0($sp)
    jal   fc
    addiu $a0, $sp, 24
    ld    $ra, 0($sp)
    jr    $ra
    addiu $sp, $sp, 32
""", "SOFT", "stack address"),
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
""", "SOFT", "void function"),
    ("returned value from the wrong field",
     """
    lw    $v0, 4($a0)
    jr    $ra
    addiu $v0, $v0, 1
""", """
    lw    $v1, 8($a0)
    jr    $ra
    addiu $v0, $v1, 1
""", "HIT", "v0 at return: wrong field"),
    ("our literal against the original's data symbol",
     """
    lui   $at, %hi(D_00400100)
    lwc1  $f0, %lo(D_00400100)($at)
    lwc1  $f2, 0($a0)
    jr    $ra
    mul.s $f0, $f0, $f2
""", """
    lui   $at, %hi(.Llit)
    lwc1  $f0, %lo(.Llit)($at)
    lwc1  $f2, 0($a0)
    jr    $ra
    mul.s $f0, $f2, $f0
    .pushsection .rodata
.Llit: .word 0x3DCCCCCD
    .popsection
""", "OK", ""),
    ("our literal with another value",
     """
    lui   $at, %hi(D_00400100)
    lwc1  $f0, %lo(D_00400100)($at)
    lwc1  $f2, 0($a0)
    jr    $ra
    mul.s $f0, $f0, $f2
""", """
    lui   $at, %hi(.Llit)
    lwc1  $f0, %lo(.Llit)($at)
    lwc1  $f2, 0($a0)
    jr    $ra
    mul.s $f0, $f0, $f2
    .pushsection .rodata
.Llit: .word 0x3E4CCCCD
    .popsection
""", "HIT", "f0 at return"),
    # patterns mipsfn reads as the same operation (toolsfix1)
    ("fptosi call against inline cvt.w.s", mipsfn.pattern_asm("cvt", CVT=".word 0x46006024"),
     mipsfn.pattern_asm("fptosi"), "SOFT", "f0 at return"),
    ("fptosi call, another value stored", mipsfn.pattern_asm("cvt", CVT=".word 0x46006024"),
     mipsfn.pattern_asm("fptosi").replace("move  $s0, $a0", "move  $s0, $a0\n    addiu $v0, $v0, 1"),
     "HIT", "store to a0+0x4:w"),
    ("switch: scratch registers at the table jump", mipsfn.pattern_asm("switch_deep", TEMP="5"),
     mipsfn.pattern_asm("switch_deep", TEMP="7"), "OK", ""),
    ("lb, sll against lbu, sll before sb",
     mipsfn.pattern_asm("byte_shift", SIGN="lb ", SHIFT="sll", MASK="nop"),
     mipsfn.pattern_asm("byte_shift", SIGN="lbu", SHIFT="sll", MASK="nop"), "OK", ""),
    ("lb, sra against lbu, srl, unmasked before sb",
     mipsfn.pattern_asm("byte_shift", SIGN="lb ", SHIFT="sra", MASK="nop"),
     mipsfn.pattern_asm("byte_shift", SIGN="lbu", SHIFT="srl", MASK="nop"), "HIT", "store to a1:b"),
]


# Our own .data against the original's data label, with map_locals and no linker map (the
# function is still assembly in the linked build): pair_locals() places the section at the
# label when the bytes are the same (func_002B27F0's string, func_002E7D50's table).
LOCAL_ORIG = """
    lui   $v0, %hi(D_00400100)
    addiu $v0, $v0, %lo(D_00400100)
    lui   $v1, %hi(D_00400000)
    jr    $ra
    sw    $v0, %lo(D_00400000)($v1)
"""
LOCAL_OURS = """
    lui   $v0, %hi(.Ltab)
    addiu $v0, $v0, %lo(.Ltab)
    lui   $v1, %hi(D_00400000)
    jr    $ra
    sw    $v0, %lo(D_00400000)($v1)
    .pushsection .data
.Ltab: .word 0x3DCCCCCD
    .popsection
"""
LOCAL_CASES = [
    ("our .data at the original's label (same bytes)", LOCAL_ORIG, LOCAL_OURS, "OK", ""),
    ("our .data with other bytes", LOCAL_ORIG, LOCAL_OURS.replace("0x3DCCCCCD", "0x3DCCCCCE"), "HIT", "wrong data symbol"),
]


def selftest():
    kit = mipsfn.SelftestKit(C_PRELUDE)
    if kit.missing():
        print(f"selftest: missing {', '.join(kit.missing())} (run tools/lane/setup.sh)")
        return 2
    failed = 0
    with kit:
        local = mipsfn.Context(kit.ctx.image, map_locals=True)
        cases = [(n, a, b, v, w, kit.compile_c, kit.ctx) for n, a, b, v, w in C_CASES] + \
                [(n, a, b, v, w, kit.assemble, kit.ctx) for n, a, b, v, w in ASM_CASES] + \
                [(n, a, b, v, w, kit.assemble, local) for n, a, b, v, w in LOCAL_CASES]
        for name, ref, new, want, words, build, ctx in cases:
            try:
                ref_f = kit.func(build(ref), "orig")
                new_f = kit.func(build(new), "ours")
                ctx.pair_locals(new_f, ref_f)
                fr = mipsfn.analyze(ref_f, ctx)
                same = compare(fr, fr, ctx=ctx)[0]
                verdict, items = compare(mipsfn.analyze(new_f, ctx), fr, ctx=ctx)
            except Exception as e:
                print(f"selftest FAIL {name}: {type(e).__name__}: {e}")
                failed += 1
                continue
            text = "; ".join(t for _, t in items)
            ok = verdict == want and words in text and same == "OK"
            failed += not ok
            print(f"selftest {'ok  ' if ok else 'FAIL'} {name}: {verdict}" + (f" ({text})" if text else "")
                  + ("" if ok else f" [wanted {want} with '{words}'; self-compare {same}]"))
    print(f"selftest: {len(cases) - failed}/{len(cases)} passed")
    return 1 if failed else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--report", help="objdiff report (default: newest build/*/report.json)")
    ap.add_argument("--unit", help="only this unit (alchemy/alchemy_1027F0 or alchemy_1027F0)")
    ap.add_argument("--function", help="only this function")
    ap.add_argument("--no-detail", action="store_true", help="HIT lines and the summary only")
    ap.add_argument("--selftest", action="store_true", help="run the built-in cases")
    args = ap.parse_args()
    sys.exit(selftest() if args.selftest else run(args))


if __name__ == "__main__":
    main()
