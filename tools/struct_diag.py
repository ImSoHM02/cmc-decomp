#!/usr/bin/env python3
"""Adapted from "Yu-Gi-Oh - The Falsebound Kingdom/decomp/tools/struct_diag.py" (the owner's previous decomp, PowerPC).

Near-miss classifier: what kind of difference does each function with a fuzzy score between
0 and 100 have, and is another attempt worth it? A diagnosis tool, never a gate: nothing in
the build reads it and it fails nothing.

Method (kept from the PowerPC tool). Both sides are decoded (mipsfn) into rows whose tokens
mask registers and branch offsets; relocated operands are compared by what they point at,
and a displacement off $sp is masked and compared apart. Basic blocks are paired by token
similarity with an order-preserving alignment, then unpaired blocks greedily regardless of
order (a moved block); inside a pair the tokens are aligned with difflib. What differs after
that is claimed by the first rule that explains it:
  1. the detectors of the known compiler differences (game code only), numbered as in
     docs/matching-notes.md "Known compiler differences, 2.3-991202-ra_sd";
  2. the structural rules: frame, count (calls, inlining, copies, constants, extensions),
     opcodes, blocks, moved blocks, memory or store order, schedule, pool or data.

The class of a function:
  register   the same instructions in the same order, register numbers aside
  known      every difference is claimed by a known-difference detector; no C spelling can
             fix these (with or without register numbers or schedule left around them)
  known+     a known difference plus unexplained structure: it cannot reach 100%, but C
             can still raise it
  structural structure and no known difference: the functions worth another attempt

A one-object candidate (notes 23, 26, 27: separate globals that turned out to be one object)
claims no rows and sets no class: C can fix it with a struct view, so the function keeps the
class its differences give it and the candidate is listed beside it.

Usage (after a build, repository root; the gates' Python, with rabbitizer):
  python tools/struct_diag.py --out build/diag      # index.md, summary.md, index.tsv, check_rows.tsv, funcs/
  python tools/struct_diag.py --function NAME       # one diagnosis with the aligned rows
  python tools/struct_diag.py --selftest            # synthetic instruction lists only
  python tools/struct_diag.py --check-rows          # detectors against docs/hard-functions.md
"""
import argparse
import collections
import difflib
import json
import os
import re
import sys
import time
from pathlib import Path

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

ROOT = Path(__file__).resolve().parent.parent
FIXTURES = Path(__file__).resolve().with_name("struct_diag_fixtures.json")
NOTES = ROOT / "docs" / "matching-notes.md"

# ---------------------------------------------------------------- rows

LOADS = {"lb", "lbu", "lh", "lhu", "lw", "lwu", "ld", "lq", "lwc1", "ldc1", "lwl", "lwr",
         "ldl", "ldr", "lqc2"}
STORES = {"sb", "sh", "sw", "sd", "sq", "swc1", "sdc1", "swl", "swr", "sdl", "sdr", "sqc2"}
LIKELY = {"beql", "bnel", "beqzl", "bnezl", "blezl", "bgtzl", "bltzl", "bgezl", "bc1tl", "bc1fl"}
BRANCHES = {"beq", "bne", "beqz", "bnez", "blez", "bgtz", "bltz", "bgez", "bc1t", "bc1f", "b",
            "bltzal", "bgezal"} | LIKELY
CALLS = {"jal", "jalr"}
NO_DEF = STORES | BRANCHES | {"jr", "j", "jal", "mtlo", "mthi", "mtlo1", "mthi1", "mtsab", "break", "syscall",
                              "sync", "nop", "cache", "ctc1", "adda.s", "suba.s", "mula.s", "madda.s",
                              "msuba.s"}
NO_DEF_HILO = {"mult", "multu", "div", "divu", "mult1", "multu1", "div1", "divu1", "madd", "maddu", "madd1", "maddu1"}
MOVE_OPS = {"paddub", "padduh", "padduw", "daddu", "addu", "or", "por", "move"}
LI_OPS = {"addiu", "daddiu", "ori", "addi", "li"}
HILO_READS = {"mflo", "mfhi", "mflo1", "mfhi1"}
SAVED_GPR = {"$s0", "$s1", "$s2", "$s3", "$s4", "$s5", "$s6", "$s7", "$fp", "$ra", "$gp"}
_MEM = re.compile(r"^(.*)\((\$\w+)\)$")
_REG = re.compile(r"^\$[\w.]+$")


def _int(s):
    try:
        return int(s, 0)
    except ValueError:
        return None


def mask_reg(r):
    if r in ("$zero", "$sp", "$ra", "$gp"):
        return r
    if re.match(r"^\$f(v|a|t|s)?\d+$", r):
        return "F"
    if r.startswith("$vf"):
        return "V"
    if r.startswith("$vi"):
        return "I"
    return "G"


class Row:
    """One instruction. ops: operands as text with their registers named; ref: what a
    relocated operand points at (a stable key), else None; target: a local branch's row."""
    __slots__ = ("i", "off", "op", "ops", "ref", "target", "tok", "disp", "base", "block", "imm",
                 "dst", "srcs", "text", "reltype")

    def __init__(self, i, op, ops, ref=None, reltype=None, target=None):
        self.i, self.off, self.op, self.ops = i, i * 4, op, ops
        self.ref, self.reltype, self.target = ref, reltype, target
        self.block = -1
        self.disp = self.base = self.imm = None
        toks, regs = [], []
        for k, o in enumerate(ops):
            m = _MEM.match(o)
            if m:
                self.base = m.group(2)
                d = _int(m.group(1))
                if ref is not None:
                    d = None
                self.disp = d
                regs.append(self.base)
                if self.base == "$sp":
                    toks.append("#($sp)")
                elif ref is not None:
                    toks.append("%s(%s)" % (ref, mask_reg(self.base)))
                else:
                    toks.append("%s(%s)" % (m.group(1), mask_reg(self.base)))
            elif _REG.match(o):
                regs.append(o)
                toks.append(mask_reg(o))
            elif k == len(ops) - 1 and (target is not None or (op in BRANCHES and ref is None)):
                toks.append("@")
            elif k == len(ops) - 1 and ref is not None:
                toks.append(ref)
            else:
                self.imm = _int(o)
                toks.append(o)
        # a frame adjustment or a stack address: the amount is frame layout, compared apart
        if len(regs) >= 2 and regs[1] == "$sp" and op in ("addiu", "daddiu", "addi") and self.imm is not None:
            toks[-1] = "#"
            self.disp, self.base = self.imm, "$sp"
        self.tok = op + " " + ",".join(toks)
        hasdef = op not in NO_DEF and not (op in NO_DEF_HILO and len(regs) < 3) and not op.startswith("c.")
        if op == "mtc1" or op == "dmtc1":  # mtc1 rt, fs: fs is written
            self.dst, self.srcs = regs[1], regs[:1]
        elif op == "jalr":
            self.dst, self.srcs = (regs[0] if len(regs) > 1 else "$ra"), regs[-1:]
        elif hasdef and regs and not _MEM.match(ops[0]):
            self.dst, self.srcs = regs[0], regs[1:]
        else:
            self.dst, self.srcs = None, regs
        self.text = op + " " + ", ".join(ops) if ops else op

    @property
    def is_load(self):
        return self.op in LOADS

    @property
    def is_store(self):
        return self.op in STORES

    @property
    def is_mem(self):
        return self.op in LOADS or self.op in STORES

    @property
    def is_call(self):
        return self.op in CALLS

    @property
    def is_branch(self):
        return self.op in BRANCHES

    @property
    def ends_block(self):
        return self.op in BRANCHES or self.op in ("j", "jr")

    @property
    def is_nop(self):
        return self.op == "nop"

    @property
    def is_move(self):
        return self.op in MOVE_OPS and len(self.ops) == 3 and self.ops[2] == "$zero" or self.op == "move"

    def li_value(self):
        """The constant a `li` form loads, else None."""
        if self.op in LI_OPS and len(self.ops) == 3 and self.ops[1] == "$zero" and self.imm is not None:
            return self.imm
        if self.op == "li":
            return self.imm
        return None

    def regs(self):
        return ([self.dst] if self.dst else []) + list(self.srcs)


def _parse_text(line):
    """(label or None, op, operands) of one synthetic assembly line."""
    line = line.strip()
    label = None
    m = re.match(r"^(\w+):\s*(.*)$", line)
    if m:
        label, line = m.group(1), m.group(2)
    if not line:
        return label, None, []
    parts = line.split(None, 1)
    ops = [o.strip() for o in parts[1].split(",")] if len(parts) > 1 else []
    return label, parts[0], ops


class Side:
    """One function's rows and basic blocks."""

    def __init__(self, name, rows, side, self_ref=None):
        self.name, self.rows, self.side = name, rows, side
        self.self_ref = self_ref or name
        self.blocks = []
        self.block_of = {}
        self._cut_blocks()

    @classmethod
    def from_text(cls, name, lines, side):
        """A side from synthetic assembly: `L1: bnez $v0, L1`, `lui $at, %hi(G)`,
        `lw $v0, %lo(G)($at)`, `jal f`. The selftest's fixtures hold only such lists."""
        raw = [_parse_text(x) for x in lines]
        labels = {}
        n = 0
        for label, op, _ in raw:
            if label:
                labels[label] = n
            if op:
                n += 1
        rows = []
        for label, op, ops in raw:
            if not op:
                continue
            i = len(rows)
            ref, target, rt = None, None, None
            for k, o in enumerate(ops):
                m = re.match(r"^%(hi|lo|gp_rel)\((\w+)\)(\(\$\w+\))?$", o)
                if m:
                    rt = m.group(1)
                    ref = "%%%s(%s)" % (m.group(1), m.group(2))
                    ops[k] = "0x0" + (m.group(3) or "")
            if op in BRANCHES or op == "j":
                if ops and ops[-1] in labels:
                    target = labels[ops[-1]]
                elif op == "j" and ops:
                    ref, ops = ops[-1], [ops[-1]]
            elif op == "jal" and ops:
                ref = ops[0]
            rows.append(Row(i, op, ops, ref, rt, target))
        return cls(name, rows, side)

    def _cut_blocks(self):
        n = len(self.rows)
        leaders = {0}
        for i, r in enumerate(self.rows):
            if r.ends_block:
                if r.target is not None and 0 <= r.target < n:
                    leaders.add(r.target)
                if i + 2 <= n:
                    leaders.add(i + 2)
        starts = sorted(x for x in leaders if x < n)
        for k, s in enumerate(starts):
            e = starts[k + 1] if k + 1 < len(starts) else n
            b = len(self.blocks)
            self.blocks.append((s, e))
            for i in range(s, e):
                self.rows[i].block = b
                self.block_of[i] = b

    def calls(self):
        return [r for r in self.rows if r.is_call]

    def back_edges(self):
        """[(first row, branch row)] of every backward local branch or jump."""
        return [(r.target, r.i) for r in self.rows if r.target is not None and r.target <= r.i]


def from_func(func, ctx):
    """A side from a mipsfn.Func; relocations become stable keys through ctx."""
    import mipsfn as m
    ins = m.decode(func)
    _, targets = m._blocks(func, ins)
    full = {o: (t, sym, add) for o, t, sym, add in m._addr_operands(func)}
    rows = []
    for i, x in enumerate(ins):
        text = x.disassemble()
        if text.startswith(".word"):  # rabbitizer keeps cvt.w.s and others in a comment
            m2 = re.search(r"#\s+(\S+)\s+(.*?)\s+#", text)
            if m2:
                text = m2.group(1) + " " + m2.group(2)
        parts = text.split(None, 1)
        op = parts[0]
        ops = [o.strip() for o in parts[1].split(",")] if len(parts) > 1 else []
        ref, rt = None, None
        off = i * 4
        rl = func.relocs.get(off)
        target = targets.get(i)
        if rl:
            t, sym, add = rl[0]
            if t == m.R_MIPS_26:
                if target is None:
                    key, nm = ctx.resolve(func, sym, add or 0)
                    ref = nm
                    ops = [nm]
            elif t in (m.R_MIPS_HI16, m.R_MIPS_LO16, m.R_MIPS_GPREL16) and off in full:
                ref, rt = _addr_key(func, ctx, t, sym, off, full, m)
        if op in BRANCHES and target is None:
            target = None
        rows.append(Row(i, op, ops, ref, rt, target))
    return Side(func.name, rows, func.side, ctx.named(func.name, 0)[1])


def _addr_key(func, ctx, t, sym, off, full, m):
    """The token of a %hi, %lo or %gp_rel operand: the address when both sides can reach
    it, else the name. A %hi takes the address of the %lo it pairs with, so it lines up."""
    if t == m.R_MIPS_HI16:
        for o in sorted(full):
            tt, ss, add = full[o]
            if o > off and tt == m.R_MIPS_LO16 and ss is sym:
                key, nm = ctx.resolve(func, sym, add)
                if ctx.is_jumptable(func, key, nm):
                    return "%hi(jtbl)", "hi"
                return "%hi(" + _hi_part(key, nm) + ")", "hi"
        key, nm = ctx.resolve(func, sym, 0)
        return "%hi(" + _hi_part(key, nm) + ")", "hi"
    _, _, add = full[off]
    key, nm = ctx.resolve(func, sym, add)
    kind = "lo" if t == m.R_MIPS_LO16 else "gp_rel"
    if ctx.is_jumptable(func, key, nm):
        nm = "jtbl"
    return "%%%s(%s)" % (kind, nm), kind


def _hi_part(key, nm):
    if key[0] == "abs":
        return "%x" % ((key[1] + 0x8000) >> 16)
    return nm


# ---------------------------------------------------------------- alignment

def align_blocks(T, C):
    """[(orig block, ours block)] (None on one side when unpaired) and the pairs out of order."""
    tb = [[T.rows[k].tok for k in range(a, b)] for a, b in T.blocks]
    cb = [[C.rows[k].tok for k in range(a, b)] for a, b in C.blocks]
    n, m = len(tb), len(cb)
    ct = [collections.Counter(x) for x in tb]
    cc = [collections.Counter(x) for x in cb]
    S = [[0.0] * m for _ in range(n)]
    for i in range(n):
        for j in range(m):
            if abs(len(tb[i]) - len(cb[j])) > max(len(tb[i]), len(cb[j])):
                continue
            inter = sum((ct[i] & cc[j]).values())
            S[i][j] = 2.0 * inter / (len(tb[i]) + len(cb[j])) if (tb[i] or cb[j]) else 1.0
    D = [[0.0] * (m + 1) for _ in range(n + 1)]
    B = [[0] * (m + 1) for _ in range(n + 1)]
    for i in range(1, n + 1):
        B[i][0] = 1
    for j in range(1, m + 1):
        B[0][j] = 2
    for i in range(1, n + 1):
        Di, Dp = D[i], D[i - 1]
        for j in range(1, m + 1):
            best, bk = Dp[j], 1
            if Di[j - 1] > best:
                best, bk = Di[j - 1], 2
            s = S[i - 1][j - 1]
            if s >= 0.34:
                v = Dp[j - 1] + s * (len(tb[i - 1]) + len(cb[j - 1]))
                if v > best:
                    best, bk = v, 3
            Di[j] = best
            B[i][j] = bk
    pairs = []
    i, j = n, m
    while i > 0 or j > 0:
        bk = B[i][j]
        if bk == 3:
            pairs.append((i - 1, j - 1))
            i -= 1
            j -= 1
        elif bk == 1:
            pairs.append((i - 1, None))
            i -= 1
        else:
            pairs.append((None, j - 1))
            j -= 1
    pairs.reverse()
    ut = [p[0] for p in pairs if p[1] is None]
    uc = [p[1] for p in pairs if p[0] is None]
    moved = set()
    cand = sorted(((S[a][b], a, b) for a in ut for b in uc if S[a][b] >= 0.6 and len(tb[a]) >= 2), reverse=True)
    usedt, usedc = set(), set()
    for s, a, b in cand:
        if a in usedt or b in usedc:
            continue
        usedt.add(a)
        usedc.add(b)
        moved.add((a, b))
    if moved:
        pairs = [p for p in pairs if not ((p[1] is None and p[0] in usedt) or (p[0] is None and p[1] in usedc))]
        pairs += sorted(moved)
    return pairs, moved


class Diff:
    """Per-instruction alignment of the original (T) and ours (C)."""

    def __init__(self, T, C):
        self.T, self.C = T, C
        self.pairs, self.moved = align_blocks(T, C)
        self.bpair = {a: b for a, b in self.pairs if a is not None and b is not None}
        self.match = {}       # orig row -> ours row, equal token
        self.repl = []        # (orig rows, ours rows) replaced chunks
        t_only, c_only = [], []
        self.order = []       # (orig block, ours block) with the same tokens in another order
        for tb, cb in self.pairs:
            if tb is None:
                c_only += range(*C.blocks[cb])
                continue
            if cb is None:
                t_only += range(*T.blocks[tb])
                continue
            ta, tb_ = T.blocks[tb]
            ca, cb_ = C.blocks[cb]
            tt = [T.rows[k].tok for k in range(ta, tb_)]
            ct = [C.rows[k].tok for k in range(ca, cb_)]
            if tt == ct:
                for k in range(len(tt)):
                    self.match[ta + k] = ca + k
                continue
            if collections.Counter(tt) == collections.Counter(ct):
                self.order.append((tb, cb))
                occ = collections.defaultdict(list)
                for k, t in enumerate(ct):
                    occ[t].append(ca + k)
                seen = collections.Counter()
                for k, t in enumerate(tt):
                    self.match[ta + k] = occ[t][seen[t]]
                    seen[t] += 1
                continue
            sm = difflib.SequenceMatcher(None, tt, ct, autojunk=False)
            for tag, i1, i2, j1, j2 in sm.get_opcodes():
                if tag == "equal":
                    for k in range(i2 - i1):
                        self.match[ta + i1 + k] = ca + j1 + k
                elif tag == "replace":
                    self.repl.append((list(range(ta + i1, ta + i2)), list(range(ca + j1, ca + j2))))
                    t_only += range(ta + i1, ta + i2)
                    c_only += range(ca + j1, ca + j2)
                elif tag == "delete":
                    t_only += range(ta + i1, ta + i2)
                else:
                    c_only += range(ca + j1, ca + j2)
        # the same token on both sides at another place: inside a paired block it is order,
        # across blocks a moved instruction
        self.inblock, self.cross = [], []
        used = set()
        byb = collections.defaultdict(list)
        for k in c_only:
            byb[(C.block_of[k], C.rows[k].tok)].append(k)
        keep = []
        for k in t_only:
            cb = self.bpair.get(T.block_of[k])
            lst = byb.get((cb, T.rows[k].tok)) if cb is not None else None
            if lst:
                c = lst.pop(0)
                used.add(c)
                self.inblock.append((k, c))
                self.match[k] = c
            else:
                keep.append(k)
        byt = collections.defaultdict(list)
        for k in c_only:
            if k not in used and not C.rows[k].is_nop:
                byt[C.rows[k].tok].append(k)
        left = []
        for k in keep:
            lst = byt.get(T.rows[k].tok)
            if lst:
                c = lst.pop(0)
                used.add(c)
                self.cross.append((k, c))
                self.match[k] = c
            else:
                left.append(k)
        self.t_left = left
        self.c_left = [k for k in c_only if k not in used]
        self.rmatch = {c: t for t, c in self.match.items()}

    def register_diffs(self):
        """Paired rows whose register numbers differ."""
        out = []
        for t, c in self.match.items():
            a, b = self.T.rows[t], self.C.rows[c]
            if a.regs() != b.regs():
                out.append((t, c))
        return out

    def stack_diffs(self):
        """Paired rows whose $sp displacement differs."""
        out = []
        for t, c in self.match.items():
            a, b = self.T.rows[t], self.C.rows[c]
            if a.base == "$sp" and b.base == "$sp" and a.disp != b.disp:
                out.append((t, c))
        return out

    def block_order_changed(self):
        pairs = [(a, b) for a, b in self.pairs if a is not None and b is not None]
        pairs.sort()
        ours = [b for _, b in pairs]
        return ours != sorted(ours)


def dump_alignment(D, claims=None):
    """Side-by-side text of the alignment, for --function."""
    T, C = D.T, D.C
    claims = claims or {}
    out = []

    def mark(side, k):
        n = claims.get((side, k))
        return ("[%s]" % n) if n else ""

    for tb, cb in sorted(D.pairs, key=lambda p: (p[0] if p[0] is not None else 1 << 30, p[1] or 0)):
        if tb is None:
            out.append("  -- ours only, block %d" % cb)
            for k in range(*C.blocks[cb]):
                out.append("%-44s > %04x %s %s" % ("", k * 4, C.rows[k].text, mark("c", k)))
            continue
        if cb is None:
            out.append("  -- orig only, block %d" % tb)
            for k in range(*T.blocks[tb]):
                out.append("%04x %-37s %s <" % (k * 4, T.rows[k].text, mark("t", k)))
            continue
        out.append("  -- blocks %d / %d%s" % (tb, cb, " (moved)" if (tb, cb) in D.moved else ""))
        ta, te = T.blocks[tb]
        ca, ce = C.blocks[cb]
        i, j = ta, ca
        while i < te or j < ce:
            if i < te and D.match.get(i) == j:
                a, b = T.rows[i], C.rows[j]
                sep = "=" if a.text == b.text else "~"
                out.append("%04x %-37s %s %04x %s %s%s" % (i * 4, a.text, sep, j * 4, b.text, mark("t", i), mark("c", j)))
                i += 1
                j += 1
            elif i < te and (i not in D.match or D.match[i] >= ce or D.match[i] < ca or D.match[i] < j):
                tag = "<"
                if i in D.match:
                    tag = "^ %04x" % (D.match[i] * 4)
                out.append("%04x %-37s %s %s" % (i * 4, T.rows[i].text, tag, mark("t", i)))
                i += 1
            elif j < ce:
                r = D.rmatch.get(j)
                tag = ">" if r is None else "^ %04x >" % (r * 4)
                out.append("%-44s %s %04x %s %s" % ("", tag, j * 4, C.rows[j].text, mark("c", j)))
                j += 1
            else:
                out.append("%04x %-37s < %s" % (i * 4, T.rows[i].text, mark("t", i)))
                i += 1
    return out


# ---------------------------------------------------------------- known compiler differences

KNOWN_TITLES = {
    1: "narrow unsigned compare (sltu/andi against slt)",
    2: "float multiply-add (mula.s/madda.s against mul.s/adda.s/madd.s)",
    3: "loop induction (pointer walk against base + byte offset)",
    4: "short-loop padding nops",
    5: "epilogue nops after mtc1",
    6: "forward branch-likely (bnel against beqz, nop, b)",
    7: "inline cvt.w.s against a call of fptosi",
    8: "nops between div/multu and mfhi/mflo",
    9: "compare in $v0/$v1 against $at",
    10: "switch default block after the cases, nop slots",
    11: "constructor keeps this in a stack slot",
    12: "address-taken s8 parameter stored sw, read lb",
    13: "recursion inlined once",
    14: "4-byte u8 struct copy loading bytes 3..0",
    15: "low-half mask as ori 0xFFFF; and",
    16: "unrolling differs",
    17: "recursion inlined 5-6 levels",
    18: "a or b as a value: sltu; bnel; andi 0xFF",
    19: "instruction kept after a branch-likely slot fill",
    20: "loaded byte zero-extended to 64 bits",
    21: "nops after mtc1, between div.s and a call",
    22: "second pipeline: div1/mflo1, mult1",
    24: "constant reused from a case compare's register",
    25: "0.0f stored from the live compare register",
}
# Numbered in the notes but not compiler differences: separate globals that are one object.
# C can fix these with a struct view (section 3, "One-object views"), so they never count as known.
ONE_OBJECT_TITLES = {
    23: "store order D_0048FD98 before D_0048FD9C",
    26: "byte global reloaded after a word store to another global",
    27: "store order D_0049D6A8 before D_0049D6AC",
}
# Their store pairs, by address.
STORE_ORDER = {23: (0x0048FD98, 0x0048FD9C), 27: (0x0049D6A8, 0x0049D6AC)}
NARROW_MASKS = (0xFF, 0xFFFF)
DIV_OPS = {"div", "divu", "mult", "multu", "div1", "divu1", "mult1", "multu1"}
FMADD_ACC = {"mula.s", "madda.s", "msuba.s"}
FMADD_T = {"adda.s", "madd.s", "suba.s", "msub.s"}
FMADD_ALL = FMADD_ACC | FMADD_T | {"mul.s"}
PRE_LOOP_OPS = {"beqz", "bnez", "beq", "bne", "blez", "bgtz", "bltz", "bgez", "b", "nop", "slt", "slti",
                "sltu", "sltiu", "bc1t", "bc1f", "c.lt.s", "c.le.s", "c.eq.s"} | LIKELY


def find_def(S, i, reg, lim=24):
    """The nearest row before i (by address) that writes reg."""
    for k in range(i - 1, max(-1, i - 1 - lim), -1):
        if S.rows[k].dst == reg:
            return S.rows[k]
    return None


def is_narrow_def(r):
    if r is None:
        return False
    if r.op in ("lbu", "lhu"):
        return True
    return r.op == "andi" and r.imm is not None and r.imm <= 0xFFFF


class Known:
    """Runs the detectors over one alignment. claims: {number: (orig rows, our rows)}."""

    def __init__(self, D):
        self.D, self.T, self.C = D, D.T, D.C
        self.lt, self.lc = set(D.t_left), set(D.c_left)
        self.claims = {}
        self.notes = collections.defaultdict(list)
        self.rclaim = set()   # paired rows whose register difference a detector explains
        self.one_object = {}  # {number: [notes]}: claims no rows, the rows stay unexplained

    def claim(self, n, t=(), c=(), note=None):
        a, b = self.claims.setdefault(n, (set(), set()))
        a.update(t)
        b.update(c)
        if note and len(self.notes[n]) < 6:
            self.notes[n].append(note)

    def candidate(self, n, note):
        lst = self.one_object.setdefault(n, [])
        if len(lst) < 6:
            lst.append(note)

    def same_pair(self, t, c):
        return self.D.bpair.get(self.T.block_of[t]) == self.C.block_of[c]

    def near_pair(self, t, c):
        """The rows sit in paired blocks, or one block off: a delay slot moves a row across."""
        for d in (0, -1, 1):
            cb = self.D.bpair.get(self.T.block_of[t] + d)
            if cb is not None and abs(cb - self.C.block_of[c]) <= abs(d):
                return True
        return False

    def run(self):
        for n in sorted(KNOWN_DETECTORS):
            KNOWN_DETECTORS[n](self)
        for n in sorted(ONE_OBJECT_DETECTORS):
            ONE_OBJECT_DETECTORS[n](self)
        return self

    def claim_near(self, n, tb, cb, pred):
        """Claim residual rows meeting pred in a block pair."""
        if tb is not None:
            for k in range(*self.T.blocks[tb]):
                if k in self.lt and pred(self.T.rows[k]):
                    self.claim(n, t=[k])
        if cb is not None:
            for k in range(*self.C.blocks[cb]):
                if k in self.lc and pred(self.C.rows[k]):
                    self.claim(n, c=[k])

    def loop_rows(self, S, first, br):
        return range(first, min(br + 2, len(S.rows)))

    def paired_loop(self, tfirst, tbr):
        """The back edge in ours with the most blocks paired with this one's; failing that,
        the one at the same position when both sides have as many loops."""
        ours = self.C.back_edges()
        mine = {self.D.bpair.get(self.T.block_of[k]) for k in range(tfirst, tbr + 1)} - {None}
        best, score = None, 0
        for cfirst, cbr in ours:
            blocks = {self.C.block_of[k] for k in range(cfirst, cbr + 1)}
            n = len(blocks & mine)
            if n > score:
                best, score = (cfirst, cbr), n
        if best is None:
            theirs = self.T.back_edges()
            if len(theirs) == len(ours) and (tfirst, tbr) in theirs:
                return ours[theirs.index((tfirst, tbr))]
        return best


def _is_mask(r):
    return r.op == "andi" and r.imm in NARROW_MASKS


def det_1(K):
    """2.3's sltu/sltiu on a zero-extended value where the game has slt/slti, with the
    andi around it; a switch bias as two addi."""
    T, C = K.T, K.C
    found = False
    used = set()
    for t in sorted(K.lt | {x for x, _ in K.D.cross}):
        a = T.rows[t]
        if a.op not in ("slt", "slti"):
            continue
        want = "sltu" if a.op == "slt" else "sltiu"
        for c in sorted(K.lc):
            b = C.rows[c]
            if c in used or b.op != want or not K.near_pair(t, c) or (a.op == "slti" and a.imm != b.imm):
                continue
            # one operand at least must be visibly narrow on either side
            narrow = is_narrow_def(find_def(C, c, b.srcs[0])) or is_narrow_def(find_def(T, t, a.srcs[0]))
            if a.op == "slt" and len(a.srcs) > 1:
                narrow = narrow or is_narrow_def(find_def(C, c, b.srcs[1])) or is_narrow_def(find_def(T, t, a.srcs[1]))
            if not narrow:
                continue
            used.add(c)
            K.claim(1, [t], [c], "%04x %s / %04x %s" % (a.off, a.text, b.off, b.text))
            K.claim_near(1, T.block_of[t], C.block_of[c], _is_mask)
            found = True
            break
    for c in range(len(C.rows) - 1):
        a, b = C.rows[c], C.rows[c + 1]
        if c in K.lc and c + 1 in K.lc and a.op == "addi" and b.op == "addi" and a.dst == b.dst:
            K.claim(1, c=[c, c + 1], note="%04x switch bias as two addi" % a.off)
            for t in K.lt:  # the original's lui/ori/add of the same bias
                x = T.rows[t]
                if x.op == "add" or (x.op in ("lui", "ori") and x.imm is not None and x.dst == "$at"):
                    K.claim(1, t=[t])
            found = True
    if found:
        # the game's extension or re-mask of a parameter at the use
        for t in K.lt:
            r = T.rows[t]
            if _is_mask(r) and r.srcs and r.srcs[0] in ("$a0", "$a1", "$a2", "$a3"):
                K.claim(1, t=[t])
        for c in K.lc:
            r = C.rows[c]
            if _is_mask(r) and r.srcs and r.srcs[0] in ("$a0", "$a1", "$a2", "$a3"):
                K.claim(1, c=[c])


def det_2(K):
    T, C = K.T, K.C
    acc = sorted(c for c in K.lc if C.rows[c].op in FMADD_ACC)
    game = sorted(t for t in K.lt if T.rows[t].op in FMADD_T)
    if not acc or not game:
        return
    K.claim(2, note="ours %s / orig %s" % (C.rows[acc[0]].text, T.rows[game[0]].text))
    K.claim(2, [t for t in K.lt if T.rows[t].op in FMADD_ALL], [c for c in K.lc if C.rows[c].op in FMADD_ALL])


def det_3(K):
    """Inside paired loops: ours steps a pointer used as a base; the game steps an offset
    (or an index it scales) and adds a base to it. Also 2.3's offset start `sll r, zero, n`."""
    T, C = K.T, K.C
    for c in sorted(K.lc):
        r = C.rows[c]
        if r.op in ("sll", "dsll") and r.srcs and r.srcs[0] == "$zero":
            K.claim(3, c=[c], note="%04x offset started as %s" % (r.off, r.text))
            cb = C.block_of[c]
            for k in K.lt:  # the game's plain start of the same offset
                x = T.rows[k]
                if (x.is_move or x.li_value() == 0) and K.D.bpair.get(T.block_of[k]) == cb:
                    K.claim(3, t=[k])
    for tfirst, tbr in T.back_edges():
        pair = K.paired_loop(tfirst, tbr)
        if pair is None:
            continue
        tl, cl = K.loop_rows(T, tfirst, tbr), K.loop_rows(C, pair[0], pair[1])
        civ = {}
        for k in cl:
            r = C.rows[k]
            if r.op in ("addiu", "daddiu") and r.dst == (r.srcs[0] if r.srcs else None) and r.imm:
                civ[r.dst] = (k, r.imm)
        bases = {C.rows[k].base for k in cl if C.rows[k].is_mem}
        if not [v for g, v in civ.items() if g in bases]:
            continue
        # the game: a base formed in the loop by addu from a stepped or scaled register
        tiv = {}
        scaled = {}
        for k in tl:
            r = T.rows[k]
            if r.op in ("addiu", "daddiu") and r.dst == (r.srcs[0] if r.srcs else None) and r.imm:
                tiv[r.dst] = (k, r.imm)
            if r.op in ("sll", "dsll", "mult", "multu") and r.dst:
                scaled[r.dst] = k
        hit = None
        for k in tl:
            r = T.rows[k]
            if (k in K.lt or K.D.match.get(k) not in cl) and r.op in ("addu", "daddu") and r.dst \
                    and any(s in tiv or s in scaled for s in r.srcs):
                # the base itself, or an addiu of it (the stack base plus a byte offset)
                bases_t = {r.dst} | {T.rows[j].dst for j in tl if T.rows[j].op in ("addiu", "daddiu") and T.rows[j].srcs == [r.dst]}
                if any(T.rows[j].base in bases_t and T.rows[j].is_mem for j in tl):
                    hit = k
                    break
        if hit is None:
            continue
        K.claim(3, note="loop at %04x: orig forms the base, %s; ours steps a pointer" % (tfirst * 4, T.rows[hit].text))
        # the rows of the induction only: the game's add, what scales it, its step; our pointer step
        adds = [k for k in tl if T.rows[k].op in ("addu", "daddu") and any(x in tiv or x in scaled for x in T.rows[k].srcs)]
        sources = {x for k in adds for x in T.rows[k].srcs}
        made = {T.rows[k].dst for k in adds}
        t_rows = adds + [k for k in tl if T.rows[k].op in ("addiu", "daddiu") and T.rows[k].srcs and T.rows[k].srcs[0] in made]
        t_rows += [v[0] for g, v in tiv.items() if g in sources] + [v for g, v in scaled.items() if g in sources]
        c_rows = [v[0] for g, v in civ.items() if g in bases]
        K.claim(3, [k for k in t_rows if k in K.lt], [k for k in c_rows if k in K.lc])
        # the setup in the block before each loop
        for S, side, first in ((T, "t", tfirst), (C, "c", pair[0])):
            b = S.block_of[first] - 1
            if b < 0:
                continue
            for k in range(*S.blocks[b]):
                r = S.rows[k]
                if (k in (K.lt if side == "t" else K.lc)) and (r.is_move or r.li_value() is not None
                                                                or r.op in ("addiu", "daddiu")):
                    K.claim(3, **{side: [k]})


def det_4(K):
    """A padding nop in a short loop of the game (or right after it), the back branch's slot empty."""
    T, C = K.T, K.C
    for first, br in T.back_edges():
        if br - first > 40:
            continue
        nops = [k for k in range(first, min(br + 3, len(T.rows))) if k in K.lt and T.rows[k].is_nop]
        if not nops:
            continue
        K.claim(4, t=nops, note="loop at %04x: %d nop" % (first * 4, len(nops)))
        pair = K.paired_loop(first, br)
        # the guard before the loop differs with the padding
        for S, side, f in ((T, "t", first), (C, "c", pair[0] if pair else None)):
            if f is None:
                continue
            b = S.block_of[f] - 1
            if b < 0:
                continue
            left = K.lt if side == "t" else K.lc
            K.claim(4, **{side: [k for k in range(*S.blocks[b]) if k in left and S.rows[k].op in PRE_LOOP_OPS]})


def _prev_real(S, k):
    k -= 1
    while k >= 0 and S.rows[k].is_nop:
        k -= 1
    return k


def _next_real(S, k):
    k += 1
    while k < len(S.rows) and S.rows[k].is_nop:
        k += 1
    return k


def _is_epilogue(r):
    return (r.op in ("ld", "lq") and r.base == "$sp" and r.dst in SAVED_GPR) or (r.op == "jr" and r.srcs == ["$ra"])


def det_5(K):
    T = K.T
    for t in sorted(K.lt):
        if not T.rows[t].is_nop:
            continue
        p, q = _prev_real(T, t), _next_real(T, t)
        if p >= 0 and q < len(T.rows) and T.rows[p].op in ("mtc1", "div.s") and _is_epilogue(T.rows[q]):
            K.claim(5, t=[t], note="%04x nop after %s, before the epilogue" % (T.rows[t].off, T.rows[p].text))


INVERSE = {"bnel": ("beqz", "beq"), "beql": ("bnez", "bne"), "beqzl": ("bnez", "bne"), "bnezl": ("beqz", "beq"),
           "bltzl": ("bgez",), "bgezl": ("bltz",), "blezl": ("bgtz",), "bgtzl": ("blez",),
           "bc1tl": ("bc1f",), "bc1fl": ("bc1t",)}


def det_6(K):
    """A forward branch-likely on one side against the inverted branch and a `b` on the other,
    at the same place (the rows before them agree). The notes give 2.3 the likely form; the
    rows cite the other way round too, and the note says which."""
    def scan(L, N, ll, ln, side):
        for i in sorted(ll):
            b = L.rows[i]
            if b.op not in INVERSE or b.target is None or b.target <= i or i == 0:
                continue
            for j in sorted(ln):
                a = N.rows[j]
                if a.op not in INVERSE[b.op] or j == 0 or j + 2 >= len(N.rows) or N.rows[j + 2].op != "b":
                    continue
                if N.rows[j - 1].tok != L.rows[i - 1].tok:
                    continue
                if a.srcs and b.srcs and [mask_reg(x) for x in a.srcs if x != "$zero"] != [mask_reg(x) for x in b.srcs if x != "$zero"]:
                    continue
                nj = [j, j + 1, j + 2]
                ni = [i, i + 1]
                note = "%04x %s against %s, nop/slot, b (%s has the likely form)" % (b.off, b.text, a.text, side)
                if side == "ours":
                    K.claim(6, nj, ni, note)
                else:
                    K.claim(6, ni, nj, note)
                ln.discard(j)
                break

    scan(K.C, K.T, set(K.lc), set(K.lt), "ours")
    scan(K.T, K.C, set(K.lt), set(K.lc), "orig")


def det_7(K):
    T, C = K.T, K.C
    calls = [c for c in K.lc if C.rows[c].op == "jal" and C.rows[c].ref and "fptosi" in C.rows[c].ref]
    conv = [t for t in K.lt if T.rows[t].op == "cvt.w.s"]
    if not calls or not conv:
        return
    K.claim(7, conv, calls, "%d cvt.w.s / %d fptosi calls" % (len(conv), len(calls)))
    for c in calls:  # the call's argument move in its slot or before it
        for k in (c + 1, c - 1):
            if k in K.lc and 0 <= k < len(C.rows) and C.rows[k].op == "mov.s":
                K.claim(7, c=[k])
    K.claim(7, t=[t for t in K.lt if T.rows[t].op == "mfc1" and (t - 1 in conv or t - 2 in conv or t + 1 in conv)])


def det_8(K):
    T = K.T
    for t in sorted(K.lt):
        if not T.rows[t].is_nop:
            continue
        q = _next_real(T, t)
        if q >= len(T.rows) or T.rows[q].op not in HILO_READS:
            continue
        for k in range(t - 1, max(-1, t - 6), -1):
            if T.rows[k].op in DIV_OPS:
                K.claim(8, t=[t], note="%04x nop after %s" % (T.rows[t].off, T.rows[k].text))
                break


def det_9(K):
    """Register-only: the compare writes $v0/$v1 in the game, $at in ours; the branch that
    reads it differs with it, and neither counts as a register difference."""
    T, C = K.T, K.C
    for t, c in K.D.match.items():
        a, b = T.rows[t], C.rows[c]
        if a.op in ("slt", "slti", "sltu", "sltiu") and b.dst == "$at" and a.dst in ("$v0", "$v1"):
            K.claim(9, note="%04x %s / %04x %s" % (a.off, a.text, b.off, b.text))
            K.rclaim.add((t, c))
            for k in range(t + 1, min(t + 4, len(T.rows))):
                c2 = K.D.match.get(k)
                if c2 is not None and a.dst in T.rows[k].srcs and "$at" in C.rows[c2].srcs:
                    K.rclaim.add((k, c2))


def det_10(K):
    """A switch: the game leaves the compare's slot empty where 2.3 hoists the target's first
    instruction into it, and sets a `default: return` block after the cases, jumped over by a
    `b`. The hoist through that `b` proves it alone; a plain hoist counts in a switch, or
    beside that proof."""
    T, C = K.T, K.C
    plain = []
    proved = False
    for t, c in sorted(K.D.match.items()):
        a = T.rows[t]
        if a.op not in ("beq", "bne", "beqz", "bnez", "b") or t + 1 >= len(T.rows) or c + 1 >= len(C.rows):
            continue
        s, d = T.rows[t + 1], C.rows[c + 1]
        if not (s.is_nop and t + 1 in K.lt and not d.is_nop and a.target is not None and a.target < len(T.rows)):
            continue
        tg = a.target
        if T.rows[tg].tok == d.tok:
            plain.append(([t + 1, tg], [c + 1], "%04x slot nop; ours hoists %s" % (a.off, d.text)))
        elif t + 2 < len(T.rows) and T.rows[t + 2].tok == d.tok:
            plain.append(([t + 1, t + 2], [c + 1], "%04x slot nop; ours hoists the next row, %s" % (a.off, d.text)))
        elif T.rows[tg].op == "b" and tg + 1 < len(T.rows) and T.rows[tg + 1].tok == d.tok and _is_epilogue(T.rows[tg + 1]):
            proved = True
            K.claim(10, [t + 1, tg, tg + 1], [c + 1], "%04x slot nop; ours hoists %s through a b" % (a.off, d.text))
            if tg >= 2 and T.rows[tg - 2].op == "b" and T.rows[tg - 2].target is not None and T.rows[tg - 2].target > tg:
                K.claim(10, [k for k in (tg - 2, tg - 1) if k in K.lt])
    tree = sum(1 for r in T.rows if r.op in ("beq", "bne") and "$zero" not in r.srcs and r.i > 0
               and T.rows[r.i - 1].li_value() is not None and T.rows[r.i - 1].dst in r.srcs)
    if proved or tree >= 2 or any(r.op == "jr" and r.srcs != ["$ra"] for r in T.rows):
        for t, c, note in plain:
            K.claim(10, t, c, note)


def det_11(K):
    """`this` in a stack slot, reloaded per member: `sw a0, N(sp)` and two reloads at least."""
    T, C = K.T, K.C
    slot = None
    for r in T.rows[:12]:
        if r.op == "sw" and r.base == "$sp" and r.srcs and r.srcs[0] == "$a0":
            slot = r
            break
    if slot is None:
        return
    reloads = [r.i for r in T.rows if r.op == "lw" and r.base == "$sp" and r.disp == slot.disp]
    ours = [r.i for r in C.rows[:12] if r.op == "sw" and r.base == "$sp" and r.srcs and r.srcs[0] == "$a0"]
    if len(reloads) < 2 or ours:
        return
    K.claim(11, [slot.i] + [k for k in reloads if k in K.lt or k in K.D.match],
            note="this at 0x%x(sp), %d reloads" % (slot.disp, len(reloads)))
    K.claim(11, c=[r.i for r in C.rows if r.op in ("lw", "sw") and r.base == "$sp" and r.i in K.lc])


def det_12(K):
    T, C = K.T, K.C
    for t in sorted(K.lt):
        r = T.rows[t]
        if r.op != "sw" or r.base != "$sp" or not r.srcs or r.srcs[0] not in ("$a0", "$a1", "$a2", "$a3"):
            continue
        reads = [x.i for x in T.rows if x.op == "lb" and x.base == "$sp" and x.disp == r.disp]
        if not reads:
            continue
        ours = sorted(c for c in K.lc if C.rows[c].op == "sb" and C.rows[c].base == "$sp")
        if ours:
            K.claim(12, [t], ours[:1], "%04x %s, read lb" % (r.off, r.text))


def _self_calls(S):
    return [r.i for r in S.rows if r.op == "jal" and r.ref == S.self_ref]


def det_13(K):
    """Recursion inlined once: ours calls itself, the game has the body again around its call."""
    T, C = K.T, K.C
    if not _self_calls(C):
        return
    ratio = len(T.rows) / max(1, len(C.rows))
    if 1.4 <= ratio < 2.5:
        K.claim(13, list(K.lt), list(K.lc), "%d rows against %d, ours calls itself" % (len(T.rows), len(C.rows)))


def det_14(K):
    T = K.T
    for b in range(len(T.blocks)):
        if K.D.bpair.get(b) is None:
            continue
        loads = [k for k in range(*T.blocks[b]) if T.rows[k].op == "lbu" and T.rows[k].disp is not None]
        for i in range(len(loads) - 3):
            run = loads[i:i + 4]
            rows = [T.rows[k] for k in run]
            if len({r.base for r in rows}) != 1 or [r.disp for r in rows] != [rows[0].disp - j for j in range(4)]:
                continue
            regs = {r.dst for r in rows}
            sb = [k for k in range(run[0], min(run[3] + 8, T.blocks[b][1])) if T.rows[k].op == "sb" and T.rows[k].srcs[0] in regs]
            if len(sb) < 4 or any(T.rows[k].dst in regs and k not in run for k in range(run[0], sb[-1])):
                continue
            mine = [K.D.match.get(k) for k in run]
            if None in mine or mine == sorted(mine):
                continue
            K.claim(14, run, mine, "%04x bytes %d..%d" % (rows[0].off, rows[0].disp, rows[3].disp))


def det_15(K):
    T, C = K.T, K.C
    for t in sorted(K.lt):
        r = T.rows[t]
        if r.li_value() != 0xFFFF or r.op != "ori":
            continue
        ands = [k for k in range(t + 1, min(t + 6, len(T.rows))) if T.rows[k].op == "and" and r.dst in T.rows[k].srcs and k in K.lt]
        ours = sorted(c for c in K.lc if C.rows[c].op == "andi" and C.rows[c].imm == 0xFFFF and K.near_pair(t, c))
        if ands and ours:
            K.claim(15, [t, ands[0]], ours[:1], "%04x %s; %s" % (r.off, r.text, T.rows[ands[0]].text))


def _body_ops(S, first, br):
    """Counter of a loop's operations, without its branch, compare, step and padding."""
    c = collections.Counter()
    for k in range(first, min(br + 2, len(S.rows))):
        r = S.rows[k]
        if k == br or r.is_nop or r.op in ("slt", "slti", "sltu", "sltiu"):
            continue
        if r.op in ("addiu", "daddiu") and r.srcs and r.dst == r.srcs[0]:
            continue
        c[r.op] += 1
    return c


def _unrolled_by(big, small):
    """The whole factor (4 or more) by which a loop's memory operations are the other loop's
    repeated, or 0: every store a multiple, every load at least that many (the game may add
    a base per copy)."""
    st = {k: v for k, v in small.items() if k in STORES}
    ld = {k: v for k, v in small.items() if k in LOADS}
    if not st and not ld:
        return 0
    ref = st or ld
    k0 = next(iter(ref))
    f = big[k0] // ref[k0]
    if f < 4 or any(big[k] != f * v for k, v in ref.items()) or any(big[k] < f * v for k, v in ld.items()):
        return 0
    return f


def _stepped(rows, f):
    """Do these memory rows hold f copies: a displacement gap that repeats f-1 times or more,
    for one operation (two tables give two runs of one gap)?"""
    by = collections.defaultdict(set)
    for r in rows:
        if r.is_mem and r.disp is not None and r.base != "$sp":
            by[r.op].add(r.disp)
    for ds in by.values():
        ds = sorted(ds)
        gaps = collections.Counter(b - a for a, b in zip(ds, ds[1:]))
        if gaps and gaps.most_common(1)[0][1] >= f - 1:
            return True
    return False


def _periodic(toks, times=3, shortest=3, longest=24):
    """A run of tokens repeated `times` or more in a row (a loop written out)."""
    n = len(toks)
    for p in range(shortest, longest + 1):
        for i in range(0, n - p * times + 1):
            if all(toks[i + j] == toks[i + j % p] for j in range(p * times)):
                return True
    return False


def det_16(K):
    """One side keeps a loop the other unrolls: a loop's operations are the other loop's
    repeated a whole number of times (a tail loop of the plain body may follow), or a loop
    around a call against the same call repeated in a row."""
    T, C = K.T, K.C

    def scan(A, B, side):
        """A is the unrolling side."""
        done = False
        for first, br in A.back_edges():
            big = _body_ops(A, first, br)
            for bfirst, bbr in B.back_edges():
                small = _body_ops(B, bfirst, bbr)
                f = _unrolled_by(big, small)
                if not f or not _stepped([A.rows[k] for k in K.loop_rows(A, first, br)], f):
                    continue
                ar = [k for k in K.loop_rows(A, first, br)]
                br_rows = [k for k in K.loop_rows(B, bfirst, bbr)]
                # the unrolled side's guard and tail in the rows around the loop, one-sided only
                ar += list(range(max(0, first - 8), first)) + list(range(br + 2, min(br + 16, len(A.rows))))
                t, c = (ar, br_rows) if side == "orig" else (br_rows, ar)
                K.claim(16, [k for k in t if k in K.lt], [k for k in c if k in K.lc],
                        "%s unrolls the loop at %04x by %d" % (side, first * 4, f))
                done = True
                break
        return done

    scan(T, C, "orig")
    scan(C, T, "ours")

    def flat(A, B, left_a, side):
        """B has a loop with no partner; A's one-sided rows hold its stores three times over."""
        if len(A.back_edges()) >= len(B.back_edges()):
            return
        for first, br in B.back_edges():
            if B.block_of[first] in (K.D.bpair if side == "ours" else K.D.bpair.values()):
                continue
            stores = {k: v for k, v in _body_ops(B, first, br).items() if k in STORES}
            have = collections.Counter(A.rows[k].op for k in left_a if A.rows[k].is_store)
            if stores and all(have[k] >= 3 * v for k, v in stores.items()) and (
                    _stepped([A.rows[k] for k in left_a if A.rows[k].is_store and A.rows[k].op in stores], 3)
                    or _periodic([A.rows[k].tok for k in sorted(left_a)])):
                t, c = (list(K.lt), list(K.lc))
                K.claim(16, t, c, "the loop at %04x of the other side is written out by %s" % (first * 4, side))

    flat(T, C, K.lt, "orig")
    flat(C, T, K.lc, "ours")
    for A, B, Aside in ((T, C, "t"), (C, T, "c")):
        for first, br in A.back_edges():
            names = {A.rows[k].ref for k in K.loop_rows(A, first, br) if A.rows[k].op == "jal" and A.rows[k].ref}
            for name in names:
                m = sum(1 for r in B.rows if r.op == "jal" and r.ref == name)
                tot = sum(1 for r in A.rows if r.op == "jal" and r.ref == name)
                in_loop = any(B.rows[j].op == "jal" and B.rows[j].ref == name
                              for f2, b2 in B.back_edges() for j in K.loop_rows(B, f2, b2))
                if m >= 3 * tot and m >= 3 and not in_loop:
                    K.claim(16, list(K.lt), list(K.lc), "%s keeps a loop around %s, the other side calls it %d times" % (
                        "orig" if Aside == "t" else "ours", name, m))


def det_17(K):
    T, C = K.T, K.C
    if not _self_calls(C) or len(T.rows) / max(1, len(C.rows)) < 2.5 or len(_self_calls(T)) >= len(_self_calls(C)) * 3:
        return
    K.claim(17, list(K.lt), list(K.lc), "%d rows against %d, ours calls itself" % (len(T.rows), len(C.rows)))


def det_18(K):
    T = K.T
    for t in range(len(T.rows) - 2):
        a, b, c = T.rows[t], T.rows[t + 1], T.rows[t + 2]
        if a.op in ("sltu", "sltiu") and b.op in LIKELY and a.dst in b.srcs and c.op == "andi" and c.imm == 0xFF \
                and (t in K.lt or t + 1 in K.lt or t + 2 in K.lt):
            K.claim(18, [k for k in (t, t + 1, t + 2) if k in K.lt], note="%04x %s; %s; %s" % (a.off, a.text, b.text, c.text))
            k = b.target - 1 if b.target is not None else -1
            if k > t + 2 and T.rows[k].text == c.text:  # the last operand: sltu; andi, no branch
                K.claim(18, [j for j in (k - 1, k) if j in K.lt])


def det_19(K):
    """A branch-likely's slot holds a copy of its target's first instruction and branches past
    it; the game keeps that first instruction though the fall-in can skip it, 2.3 drops it."""
    T = K.T
    for t, r in enumerate(T.rows):
        if r.op not in LIKELY or r.target is None or t + 1 >= len(T.rows):
            continue
        k = r.target - 1
        if 18 in K.claims and k in K.claims[18][0]:
            continue
        c = K.D.match.get(t)
        if c is None or K.C.rows[c].op not in LIKELY:  # ours has no such slot fill to compare with
            continue
        if k in K.lt and k > t + 1 and T.rows[k].text == T.rows[t + 1].text:
            K.claim(19, [k], note="%04x %s kept before the target of %04x" % (T.rows[k].off, T.rows[k].text, r.off))


def det_20(K):
    """A loaded value zero-extended to 64 bits: dsll32 r, x, 0 and dsrl32 d, r, 0 on the game's side only."""
    T = K.T
    for t in sorted(K.lt):
        r = T.rows[t]
        if r.op != "dsll32" or r.imm != 0 or not r.srcs:
            continue
        for k in range(t + 1, min(t + 7, len(T.rows))):
            x = T.rows[k]
            if x.op == "dsrl32" and x.imm == 0 and x.srcs == [r.dst] and k in K.lt:
                d = find_def(T, t, r.srcs[0])
                if d is not None and d.op in ("lbu", "lhu", "lw", "lwu"):
                    K.claim(20, [t, k], note="%04x %s after %s" % (r.off, r.text, d.text))
                    for j in range(k + 1, min(k + 5, len(T.rows))):
                        y = T.rows[j]
                        if y.op == "andi" and y.imm == 0xFF and y.srcs == [x.dst] and j in K.lt:
                            K.claim(20, [j])
                break


def det_21(K):
    T = K.T
    for t in sorted(K.lt):
        if not T.rows[t].is_nop:
            continue
        p, q = _prev_real(T, t), _next_real(T, t)
        if p < 0 or q >= len(T.rows):
            continue
        if _is_epilogue(T.rows[q]):
            continue
        if T.rows[p].op == "mtc1":
            K.claim(21, [t], note="%04x nop after %s" % (T.rows[t].off, T.rows[p].text))
        elif T.rows[p].op == "div.s" and T.rows[q].op in CALLS:
            K.claim(21, [t], note="%04x nop between div.s and %s" % (T.rows[t].off, T.rows[q].text))


def det_22(K):
    T, C = K.T, K.C
    ones = [t for t in K.lt if T.rows[t].op in ("div1", "divu1", "mflo1", "mfhi1", "mult1", "multu1")]
    if not ones:
        return
    K.claim(22, ones, note="%d rows of pipeline 1" % len(ones))
    plain = {"div1": "div", "divu1": "divu", "mflo1": "mflo", "mfhi1": "mfhi", "mult1": "mult", "multu1": "multu"}
    want = collections.Counter(plain[T.rows[t].op] for t in ones)
    for c in sorted(K.lc):
        op = C.rows[c].op
        if want[op] > 0:
            want[op] -= 1
            K.claim(22, c=[c])


def det_store_order(K, n):
    T = K.T
    a, b = STORE_ORDER[n]
    names = ["D_%08X" % a, "D_%08X" % b]

    def stores(S, name):
        return [r.i for r in S.rows if r.is_store and r.ref and name in r.ref]

    for x in stores(T, names[0]):
        for y in stores(T, names[1]):
            if T.block_of[x] != T.block_of[y] or x > y:
                continue
            cx, cy = K.D.match.get(x), K.D.match.get(y)
            if cx is not None and cy is not None and cx > cy:
                K.candidate(n, "%s before %s in the game" % tuple(names))


def det_24(K):
    T, C = K.T, K.C
    for t in sorted(K.lt):
        r = T.rows[t]
        if r.op != "andi" or r.imm is None or r.imm > 0xFF:
            continue
        for c in sorted(K.lc):
            x = C.rows[c]
            if x.li_value() == r.imm and x.dst == r.dst and K.near_pair(t, c):
                K.claim(24, [t], [c], "%04x %s / %04x %s" % (r.off, r.text, x.off, x.text))
                break


def det_25(K):
    T, C = K.T, K.C
    for t in sorted(K.lt):
        r = T.rows[t]
        if r.op != "swc1":
            continue
        d = find_def(T, t, r.srcs[0], 40)
        if d is None or d.op != "mtc1" or d.srcs != ["$zero"]:
            continue
        for c in sorted(K.lc):
            x = C.rows[c]
            if x.op == "sw" and x.srcs and x.srcs[0] == "$zero" and x.ref == r.ref and x.disp == r.disp and K.near_pair(t, c):
                K.claim(25, [t], [c], "%04x %s / %04x %s" % (r.off, r.text, x.off, x.text))
                break


def det_26(K):
    """The game reads a byte global again after a word store to another global; ours keeps it."""
    T = K.T
    for t in sorted(K.lt):
        r = T.rows[t]
        if r.op not in ("lbu", "lb") or not r.ref or not r.ref.startswith("%lo"):
            continue
        prior = [x for x in T.rows[:t] if x.op == r.op and x.ref == r.ref]
        if not prior:
            continue
        between = [x for x in T.rows[prior[-1].i + 1:t] if x.op == "sw" and x.base != "$sp" and x.ref != r.ref]
        if not between:
            continue
        K.candidate(26, "%04x %s reloaded after %s" % (r.off, r.text, between[-1].text))


KNOWN_DETECTORS = {1: det_1, 2: det_2, 3: det_3, 4: det_4, 5: det_5, 6: det_6, 7: det_7, 8: det_8, 9: det_9,
                   10: det_10, 11: det_11, 12: det_12, 13: det_13, 14: det_14, 15: det_15, 16: det_16, 17: det_17,
                   18: det_18, 19: det_19, 20: det_20, 21: det_21, 22: det_22, 24: det_24, 25: det_25}
ONE_OBJECT_DETECTORS = {23: lambda K: det_store_order(K, 23), 26: det_26, 27: lambda K: det_store_order(K, 27)}


# ---------------------------------------------------------------- structural rules

# Kind -> levers: phrases that must occur in docs/matching-notes.md. Part None is any part;
# the selftest fails if a phrase no longer resolves, so an edit of the notes shows here.
LEVERS = {
    "register": [(None, "What moves registers"), ("game", "Saved registers follow declaration order"),
                 ("game", "A parameter copied to its `$s` after an early return"),
                 ("game", "A value used twice keeps its register only as a local"),
                 ("alchemy", "Function-scope locals number in reverse declaration order"),
                 (None, "Register puzzles: dump the compiler's internals")],
    "frame/size": [(None, "An unused stack slot is the unused end of a real object"),
                   ("game", "Stack order \"result temp, then the rest in reverse\""),
                   (None, "Address-taken locals ascending by size class")],
    "frame/saved": [("game", "Saved registers follow declaration order"),
                    ("game", "Passed to a call and used after: a second local first")],
    "frame/slots": [(None, "Address-taken locals ascending by size class"),
                    (None, "An unused stack slot is the unused end of a real object")],
    "count/calls": [(None, "Inline helpers show as repeated blocks"),
                    ("game", "A release before the creating call is written out"),
                    ("game", "An out-of-line `operator=` from an implicit assignment")],
    "count/inlining": [(None, "Inline helpers show as repeated blocks"),
                       ("game", "Inline evidence: an argument loaded ahead of tests"),
                       ("game", "A loop helper called from an inline helper stays out of line"),
                       (None, "Inline depth: `release` is one level")],
    "count/copies": [("game", "A parameter copied to its `$s` after an early return"),
                     ("game", "Passed to a call and used after: a second local first"),
                     ("game", "A value used twice keeps its register only as a local")],
    "count/constants": [("game", "`daddiu reg, zero, imm`"), ("game", "A reused sub-expression")],
    "count/extension": [("game", "Narrow values: a byte loaded before a byte store"),
                        ("game", "`s16` sign-extended into fresh registers"),
                        ("game", "A byte tested `& 0x80`")],
    "count/other": [(None, "What moves registers")],
    "opcodes": [("game", "Narrow values: a byte loaded before a byte store"),
                ("game", "Branches: `x ? p->count : 0`"), ("game", "`bool`: returned `!busy`"),
                ("game", "64-bit: `lo = v & 0xFFFFFFFF`")],
    "blocks/control": [(None, "An unfolded `bne body; b exit`"), ("game", "Early returns: `if ((x & m) == 0) return 0;`"),
                       ("game", "Branches: `x ? p->count : 0`"),
                       ("alchemy", "`if (p) { ...; return true; } return false;`")],
    "blocks/switch": [(None, "`switch`: few cases a compare tree"), ("game", "2.3 emits a jump table only"),
                      ("game", "A `return 0` block after the last case"),
                      ("alchemy", "A small sparse `switch`")],
    "blocks/delay slot": [("game", "Branches: `x ? p->count : 0`"), ("game", "Early returns: `if ((x & m) == 0) return 0;`"),
                          (None, "An unfolded `bne body; b exit`")],
    "count/nops": [("game", "scheduler ties by opcode class")],
    "blocks/loops": [(None, "Unrolled loops show as identical statements"), ("game", "conditional code leaves loops")],
    "moved": [(None, "An unfolded `bne body; b exit`"), ("game", "Early returns: `if ((x & m) == 0) return 0;`"),
              ("alchemy", "`if (p) { ...; return true; } return false;`")],
    "memory/store order": [("game", "Globals that are one object"), ("game", "Store order follows statements"), ("game", "An inline setter: base+offset stores")],
    "memory/load order": [("game", "`D_0048FD40` loaded before `D_0048FD9C`"),
                          ("game", "A global loaded after the call it is compared with")],
    "memory/re-read": [("game", "Globals that are one object"), ("game", "Struct copies member by member"), (None, "What moves registers"),
                       ("game", "Member offset not folded into `%lo`")],
    "memory/field": [("game", "Bitfields fill from bit 0"), ("game", "Member offset not folded into `%lo`")],
    "schedule": [("game", "scheduler ties by opcode class"), ("game", "Integer address arguments")],
    "pool/data": [("game", "Globals that are one struct need a struct view"),
                  (None, "`-str readonly` puts strings"), ("game", "Member offset not folded into `%lo`")],
}


class Finding:
    def __init__(self, kind, text, words=0):
        self.kind, self.text, self.words = kind, text, words


def frame_info(S):
    """(frame size, saved GPRs, saved FPRs) from the prologue."""
    size, g, f = 0, set(), set()
    for r in S.rows[:40]:
        if r.op in ("addiu", "daddiu") and r.dst == "$sp" and r.imm is not None and r.imm < 0 and not size:
            size = -r.imm
        elif r.base == "$sp" and r.op in ("sq", "sd") and r.srcs and r.srcs[0] in SAVED_GPR:
            g.add(r.srcs[0])
        elif r.base == "$sp" and r.op in ("swc1", "sdc1") and r.srcs and re.match(r"^\$f(2\d|3\d)$", r.srcs[0]):
            f.add(r.srcs[0])
        elif r.is_branch:
            break
    return size, g, f


def mem_order(S, a, b, stores, skip=()):
    return [S.rows[k].tok for k in range(a, b) if (S.rows[k].is_store if stores else S.rows[k].is_load)
            and S.rows[k].base != "$sp" and k not in skip]


def classify(D, K=None):
    """The structural findings of what the known detectors left."""
    T, C = D.T, D.C
    ct, cc = set(), set()
    if K:
        for a, b in K.claims.values():
            ct |= a
            cc |= b
    lt = [k for k in D.t_left if k not in ct]
    lc = [k for k in D.c_left if k not in cc]
    F = []
    unexplained = bool(lt or lc)

    def add(kind, text, trows=(), crows=()):
        trows, crows = list(trows), list(crows)
        for k in trows:
            lt.remove(k)
        for k in crows:
            lc.remove(k)
        F.append(Finding(kind, text, len(trows) + len(crows)))

    # frame (a fptosi call or a home for `this` changes it by itself: knock-on of 7 and 11)
    ft, fc = frame_info(T), frame_info(C)
    if K and (7 in K.claims or 11 in K.claims):
        for side, S, rows in (("t", T, lt), ("c", C, lc)):
            for k in list(rows):
                r = S.rows[k]
                if r.base == "$sp" and r.op in ("sq", "sd", "lq", "ld") and ((r.srcs and r.srcs[0] in SAVED_GPR) or r.dst in SAVED_GPR):
                    rows.remove(k)
                elif r.dst == "$sp" and r.op in ("addiu", "daddiu"):
                    rows.remove(k)
        ft = fc
    if ft[0] != fc[0]:
        F.append(Finding("frame/size", "frame 0x%x in the original, 0x%x in ours" % (ft[0], fc[0])))
    if ft[1] != fc[1] or ft[2] != fc[2]:
        F.append(Finding("frame/saved", "saved registers: %d GPR, %d FPR in the original, %d, %d in ours" % (
            len(ft[1]), len(ft[2]), len(fc[1]), len(fc[2]))))
        add("frame/saved", "save and restore rows",
            [k for k in lt if T.rows[k].base == "$sp" and T.rows[k].op in ("sq", "sd", "lq", "ld", "swc1", "lwc1")
             and ((T.rows[k].srcs and T.rows[k].srcs[0] in SAVED_GPR) or T.rows[k].dst in SAVED_GPR)],
            [k for k in lc if C.rows[k].base == "$sp" and C.rows[k].op in ("sq", "sd", "lq", "ld", "swc1", "lwc1")
             and ((C.rows[k].srcs and C.rows[k].srcs[0] in SAVED_GPR) or C.rows[k].dst in SAVED_GPR)])
    slots = D.stack_diffs()
    if slots and ft is not fc:
        F.append(Finding("frame/slots", "%d stack accesses at other offsets" % len(slots), 0))
    # moved blocks
    if D.moved or D.block_order_changed():
        F.append(Finding("moved", "%d blocks in another order" % max(len(D.moved), 1),
                         sum(T.blocks[a][1] - T.blocks[a][0] for a, _ in D.moved)))
    # blocks on one side only: loops, switches, control
    loops = (len(T.back_edges()), len(C.back_edges()))
    if loops[0] != loops[1] and unexplained:
        F.append(Finding("blocks/loops", "%d loops in the original, %d in ours" % loops, 0))
    tj = sum(1 for r in T.rows if r.op == "jr" and r.srcs != ["$ra"])
    cj = sum(1 for r in C.rows if r.op == "jr" and r.srcs != ["$ra"])
    if tj != cj and unexplained:
        F.append(Finding("blocks/switch", "%d jump tables in the original, %d in ours" % (tj, cj), 0))
    if len(T.blocks) != len(C.blocks) and unexplained:
        F.append(Finding("blocks/control", "%d blocks in the original, %d in ours" % (len(T.blocks), len(C.blocks)), 0))
    # calls and inlining
    jt = [k for k in lt if T.rows[k].is_call]
    jc = [k for k in lc if C.rows[k].is_call]
    if jt or jc:
        # a call on one side against a run of rows on the other reads as inlining
        if (jc and len(lt) - len(jt) >= 4 and not jt) or (jt and len(lc) - len(jc) >= 4 and not jc):
            add("count/inlining", "%d calls on one side, more rows on the other: %s" % (
                len(jt) + len(jc), ", ".join(sorted({(T.rows[k].ref or "?") for k in jt} | {(C.rows[k].ref or "?") for k in jc}))[:80]), jt, jc)
        else:
            add("count/calls", "calls on one side: %d in the original, %d in ours" % (len(jt), len(jc)), jt, jc)
    # same-shape replacements: opcodes, field displacements, pool or data
    for rt, rc in D.repl:
        if len(rt) != len(rc):
            continue
        for a, b in zip(rt, rc):
            if a not in lt or b not in lc:
                continue
            x, y = T.rows[a], C.rows[b]
            if x.is_nop or y.is_nop:
                continue
            if x.op == y.op and x.ref and y.ref and x.ref != y.ref:
                add("pool/data", "%04x %s against %s" % (x.off, x.ref, y.ref), [a], [b])
            elif x.op == y.op and x.is_mem and x.disp != y.disp:
                add("memory/field", "%04x %s against %s" % (x.off, x.text, y.text), [a], [b])
            elif x.op != y.op:
                add("opcodes", "%04x %s against %s" % (x.off, x.text, y.text), [a], [b])
    # one-sided rows by what they are
    def prev_ends(S, r):
        return r.i > 0 and S.rows[r.i - 1].ends_block

    a = [k for k in lt if T.rows[k].is_nop and prev_ends(T, T.rows[k])]
    b = [k for k in lc if C.rows[k].is_nop and prev_ends(C, C.rows[k])]
    if a or b:
        add("blocks/delay slot", "an empty delay slot: %d in the original, %d in ours" % (len(a), len(b)), a, b)
    a = [k for k in lt if T.rows[k].is_nop]
    b = [k for k in lc if C.rows[k].is_nop]
    if a or b:
        add("count/nops", "%d nops in the original, %d in ours" % (len(a), len(b)), a, b)
    groups = [
        ("count/copies", lambda r: r.is_move),
        ("count/constants", lambda r: r.li_value() is not None or (r.op == "lui" and not r.ref)),
        ("count/extension", lambda r: (r.op == "andi" and r.imm in NARROW_MASKS) or r.op in ("seb", "seh", "pextlw")
         or (r.op in ("dsll32", "dsrl32", "dsra32", "sra", "srl") and r.imm in (0, 16, 24))),
        ("memory/re-read", lambda r: r.is_load and r.base != "$sp" or (r.op == "lui" and r.ref)),
        ("blocks/control", lambda r: r.is_branch or r.op in ("movz", "movn", "slt", "slti", "sltu", "sltiu", "xori")),
    ]
    for kind, pred in groups:
        a = [k for k in lt if pred(T.rows[k])]
        b = [k for k in lc if pred(C.rows[k])]
        if a or b:
            add(kind, "%d rows in the original, %d in ours" % (len(a), len(b)), a, b)
    if lt or lc:
        add("count/other", "%d rows in the original, %d in ours (%s)" % (
            len(lt), len(lc), ", ".join(sorted({T.rows[k].op for k in lt} | {C.rows[k].op for k in lc}))[:60]), list(lt), list(lc))
    # order inside and across blocks
    moved = [(t, c) for t, c in D.inblock + D.cross if t not in ct and c not in cc]
    perm = []
    for tb, cb in D.order:
        a, e = T.blocks[tb]
        perm += [(k, D.match[k]) for k in range(a, e) if k not in ct and D.match[k] not in cc]
    mem = {"s": 0, "l": 0}
    for tb, cb in D.bpair.items():
        ta, te = T.blocks[tb]
        ca, ce = C.blocks[cb]
        for key, stores in (("s", True), ("l", False)):
            x, y = mem_order(T, ta, te, stores, ct), mem_order(C, ca, ce, stores, cc)
            if x != y and sorted(x) == sorted(y):
                mem[key] += 1
    if mem["s"]:
        F.append(Finding("memory/store order", "%d blocks store in another order" % mem["s"], 0))
    if mem["l"]:
        F.append(Finding("memory/load order", "%d blocks load in another order" % mem["l"], 0))
    order_rows = [p for p in perm if p[1] != p[0] - T.blocks[T.block_of[p[0]]][0] + C.blocks[C.block_of[p[1]]][0]]
    n = len(moved) + len(order_rows)
    if n:
        F.append(Finding("schedule", "%d rows at another place in their block or across blocks" % n, n))
    return F


# ---------------------------------------------------------------- one function

PRIORITY = ["moved", "blocks/loops", "blocks/switch", "count/inlining", "count/calls", "frame/saved", "frame/size",
            "frame/slots", "blocks/control", "blocks/delay slot", "opcodes", "count/copies", "count/constants",
            "count/extension", "count/nops",
            "memory/store order", "memory/load order", "memory/re-read", "memory/field", "count/other", "pool/data",
            "schedule"]
CONTENT_KINDS = set(PRIORITY) - {"schedule", "frame/slots"}


class Result:
    def __init__(self, unit, name, fuzzy, T, C):
        self.unit, self.name, self.fuzzy = unit, name, fuzzy
        self.part = part_of(unit)
        self.size = len(T.rows) * 4
        self.D = Diff(T, C)
        self.K = Known(self.D)
        if self.part == "game":
            self.K.run()
        self.known = sorted(self.K.claims)
        self.one_object = sorted(self.K.one_object)
        self.F = classify(self.D, self.K)
        self.kinds = collections.Counter()
        for f in self.F:
            self.kinds[f.kind] += f.words or 0
        self.regs = len([p for p in self.D.register_diffs() if p not in self.K.rclaim])
        self.klass = self._klass()
        self.primary = self._primary()

    def structure(self):
        return [k for k in self.kinds if k in CONTENT_KINDS or k == "frame/slots"]

    def _klass(self):
        s = self.structure()
        order = "schedule" in self.kinds
        if self.known:
            if s:
                return "known+structure"
            if order:
                return "known+schedule"
            return "known+registers" if self.regs else "known only"
        if s:
            return "structural"
        if order:
            return "schedule only"
        return "register only" if self.regs else "identical tokens"

    def _primary(self):
        """The content kind with the most rows, the first listed on a tie; schedule only if alone."""
        best = None
        for k in PRIORITY:
            if k != "schedule" and k in self.kinds and (best is None or self.kinds[k] > self.kinds[best]):
                best = k
        if best:
            return best
        if "schedule" in self.kinds:
            return "schedule"
        return "register" if self.regs else "pool/data"


def part_of(unit):
    u = unit.split("/")[0]
    return {"game": "game", "alchemy": "alchemy", "zlib": "zlib/libpng", "libpng": "zlib/libpng"}.get(u, u)


# ---------------------------------------------------------------- levers

_NOTES = None


def lever_lines():
    """[(section heading, line number, text)] of docs/matching-notes.md."""
    global _NOTES
    if _NOTES is None:
        _NOTES = []
        head = ""
        sub = ""
        for i, l in enumerate(NOTES.read_text(encoding="utf-8").split("\n")):
            if l.startswith("## "):
                head, sub = l[3:].split(".")[0].strip(), ""
            elif l.startswith("### "):
                sub = l[4:].split(",")[0].strip()
            elif l.strip():
                _NOTES.append(("section %s%s" % (head, (" " + sub) if sub else ""), i + 1, l.strip()))
    return _NOTES


def lever_quote(phrase):
    for sec, line, text in lever_lines():
        p = text.find(phrase)
        if p >= 0:
            s = text[p:p + 150]
            return sec, line, s + ("..." if p + 150 < len(text) else "")
    return None


def levers_for(kind, part):
    out = []
    for want, phrase in LEVERS.get(kind, []):
        if want is not None and want != part:
            continue
        q = lever_quote(phrase)
        if q:
            out.append(q)
    return out


# ---------------------------------------------------------------- the run

CLASS_ORDER = ["register only", "identical tokens", "schedule only", "structural", "known+structure",
               "known+schedule", "known+registers", "known only", "error"]
CLASS_TEXT = {
    "register only": "register numbers only",
    "identical tokens": "no difference in the instructions (data or relocation names)",
    "schedule only": "order inside blocks only",
    "structural": "structural, no known difference",
    "known+structure": "known difference and unexplained structure (C can raise it, not to 100%)",
    "known+schedule": "known differences, order left around them",
    "known+registers": "known differences, register numbers left around them",
    "known only": "known differences and nothing else",
    "error": "tool error",
}
ONLY_KNOWN = ("known only", "known+registers", "known+schedule")


def default_report():
    import mipsfn
    reps = [p for p in [ROOT / "build" / "report.json", mipsfn.newest_report()] if p and p.exists()]
    return max(reps, key=lambda p: p.stat().st_mtime) if reps else None


def diagnose_all(report, function=None, unit=None):
    import mipsfn
    ctx = mipsfn.Context(map_locals=True)
    results, errors = [], []
    for uname, name, p, mine, orig in mipsfn.iter_gate_functions(report, unit, function):
        if p is None or p <= 0 or p >= 100:
            continue
        try:
            ctx.pair_locals(mine, orig)
            T, C = from_func(orig, ctx), from_func(mine, ctx)
            results.append(Result(uname, name, p, T, C))
        except Exception as ex:  # a diagnosis tool: one bad function must not stop the run
            errors.append((uname, name, p, "%s: %s" % (type(ex).__name__, ex)))
    return results, errors


def lever_refs(r):
    """`section N ...:line` of the levers of a function's main kinds, for its index line."""
    if r.klass in ONLY_KNOWN or r.klass == "known only":
        return ""
    kinds = ["register"] if r.klass == "register only" else [r.primary]
    out = []
    for k in kinds:
        for sec, line, _ in levers_for(k, r.part)[:2]:
            out.append("%s:%d" % (sec.replace("section ", "s"), line))
    return ", ".join(out)


def function_text(r):
    L = ["# %s %s" % (r.unit, r.name), "",
         "%.2f%%, %d bytes in the original. Class: %s." % (r.fuzzy, r.size, CLASS_TEXT[r.klass]),
         "Register differences on paired rows: %d." % r.regs, ""]
    if r.known:
        L.append("## Known differences (docs/matching-notes.md section 2)")
        for n in r.known:
            t, c = r.K.claims[n]
            L.append("- %d, %s: claims %d rows of the original, %d of ours." % (n, KNOWN_TITLES[n], len(t), len(c)))
            for x in r.K.notes[n]:
                L.append("  - %s" % x)
        L.append("")
    if r.one_object:
        L.append("## One-object candidate (C can fix this: docs/matching-notes.md section 3, \"One-object views\")")
        for n in r.one_object:
            L.append("- %d, %s" % (n, ONE_OBJECT_TITLES[n]))
            for x in r.K.one_object[n]:
                L.append("  - %s" % x)
        L.append("")
    if r.F:
        L.append("## What the known differences do not explain")
        for f in r.F:
            L.append("- %s (%d rows): %s" % (f.kind, f.words, f.text))
        L.append("")
    kinds = []
    if r.klass == "register only":
        kinds = ["register"]
    elif r.klass not in ONLY_KNOWN:
        kinds = [k for k in PRIORITY if k in r.kinds]
    if kinds:
        L.append("## Levers")
        seen = set()
        for k in kinds:
            for sec, line, text in levers_for(k, r.part):
                if (k, line) in seen:
                    continue
                seen.add((k, line))
                L.append("- %s, %s (line %d): %s" % (k, sec, line, text))
        L.append("")
    claims = {}
    for n, (t, c) in r.K.claims.items():
        for k in t:
            claims[("t", k)] = n
        for k in c:
            claims[("c", k)] = n
    L.append("## Alignment (original, ours; `=` same, `~` registers, `<` `>` one side, `^` elsewhere; [n] known)")
    L.append("```")
    L += dump_alignment(r.D, claims)
    L.append("```")
    return "\n".join(L) + "\n"


def summary_lines(results, errors, report, elapsed):
    parts = ["game", "alchemy", "zlib/libpng"]
    L = ["# Near-miss diagnosis", "",
         "`tools/struct_diag.py`, report `%s`: %d functions with a score above 0 and below 100, in %.0f s." % (
             report, len(results), elapsed), ""]
    L += ["## By class", "",
          "| Class | " + " | ".join("%s: functions, bytes" % p for p in parts) + " | Total: functions, bytes |",
          "|---|" + "---|" * (len(parts) + 1)]
    cnt = collections.Counter()
    size = collections.Counter()
    for r in results:
        cnt[(r.klass, r.part)] += 1
        size[(r.klass, r.part)] += r.size
    for k in CLASS_ORDER:
        if not any(cnt[(k, p)] for p in parts):
            continue
        L.append("| %s | " % CLASS_TEXT[k] + " | ".join("%d, %d" % (cnt[(k, p)], size[(k, p)]) for p in parts)
                 + " | %d, %d |" % (sum(cnt[(k, p)] for p in parts), sum(size[(k, p)] for p in parts)))
    only = [r for r in results if r.klass in ONLY_KNOWN]
    L.append("| **only known differences (no C spelling can fix these; the three known lines above)** | " + " | ".join(
        "%d, %d" % (sum(1 for r in only if r.part == p), sum(r.size for r in only if r.part == p)) for p in parts)
        + " | %d, %d |" % (len(only), sum(r.size for r in only)))
    L.append("| **any known difference (cannot reach 100% on this compiler)** | " + " | ".join(
        "%d, %d" % (sum(1 for r in results if r.known and r.part == p), sum(r.size for r in results if r.known and r.part == p))
        for p in parts) + " | %d, %d |" % (sum(1 for r in results if r.known), sum(r.size for r in results if r.known)))
    L.append("| **no known difference (can still reach 100%)** | " + " | ".join(
        "%d, %d" % (sum(1 for r in results if not r.known and r.part == p), sum(r.size for r in results if not r.known and r.part == p))
        for p in parts) + " | %d, %d |" % (sum(1 for r in results if not r.known), sum(r.size for r in results if not r.known)))
    L += ["", "## Structural functions by main kind", "",
          "Functions without a known difference; a function counts once, under the kind with the most rows.", "",
          "| Kind | " + " | ".join(parts) + " | Bytes |", "|---|" + "---|" * (len(parts) + 1)]
    st = [r for r in results if r.klass == "structural"]
    for k in PRIORITY:
        if any(r.primary == k for r in st):
            L.append("| %s | " % k + " | ".join(str(sum(1 for r in st if r.primary == k and r.part == p)) for p in parts)
                     + " | %d |" % sum(r.size for r in st if r.primary == k))
    L += ["", "## Every kind present", "", "A function counts under each kind it has; rows are the rows explained.", "",
          "| Kind | Functions | Rows |", "|---|---|---|"]
    for k in PRIORITY:
        fs = [r for r in results if k in r.kinds]
        if fs:
            L.append("| %s | %d | %d |" % (k, len(fs), sum(r.kinds[k] for r in fs)))
    L += ["", "## Known differences", "", "Game code only. `alone`: functions with this number and nothing unexplained.", "",
          "| No. | Difference | Functions | Alone |", "|---|---|---|---|"]
    for n in sorted(KNOWN_TITLES):
        fs = [r for r in results if n in r.known]
        L.append("| %d | %s | %d | %d |" % (n, KNOWN_TITLES[n], len(fs), sum(1 for r in fs if r.klass in ONLY_KNOWN)))
    L += ["", "## One-object candidates", "",
          "Not compiler differences: the function can still reach 100% with a struct view.", "",
          "| No. | Pattern | Functions |", "|---|---|---|"]
    for n in sorted(ONE_OBJECT_TITLES):
        L.append("| %d | %s | %d |" % (n, ONE_OBJECT_TITLES[n], sum(1 for r in results if n in r.one_object)))
    L += ["", "## Levers per kind", ""]
    for k in ["register"] + PRIORITY:
        qs = levers_for(k, "game") + [q for q in levers_for(k, "alchemy") if q not in levers_for(k, "game")]
        if qs:
            L.append("- **%s**" % k)
            for sec, line, text in qs:
                L.append("  - %s (line %d): %s" % (sec, line, text))
    if errors:
        L += ["", "## Tool errors", ""]
        L += ["- %s %s: %s" % (u, n, e) for u, n, _, e in errors]
    return L


def write_out(out, results, errors, report, elapsed):
    out = Path(out)
    (out / "funcs").mkdir(parents=True, exist_ok=True)
    rows = sorted(results, key=lambda r: (r.part != "game", CLASS_ORDER.index(r.klass), -r.fuzzy))
    idx = ["# Near-miss index", "",
           "One line per function: score, bytes, class, known numbers, one-object candidates, main kind, levers (`docs/matching-notes.md` section:line). "
           "Details in `funcs/`. Summary in `summary.md`.", "",
           "| Unit | Function | Score | Bytes | Class | Known | One object? | Main kind (rows) | Levers |", "|---|---|---|---|---|---|---|---|---|"]
    tsv = ["unit\tfunction\tfuzzy\tbytes\tclass\tknown\tprimary\tkinds\tregister_rows\tone_object"]
    for r in rows:
        kinds = ",".join("%s=%d" % (k, r.kinds[k]) for k in PRIORITY if k in r.kinds)
        idx.append("| %s | %s | %.2f | %d | %s | %s | %s | %s (%d) | %s |" % (
            r.unit, r.name, r.fuzzy, r.size, r.klass, ",".join(map(str, r.known)), ",".join(map(str, r.one_object)), r.primary, r.regs if r.primary == "register" else r.kinds[r.primary], lever_refs(r)))
        tsv.append("%s\t%s\t%.4f\t%d\t%s\t%s\t%s\t%s\t%d\t%s" % (
            r.unit, r.name, r.fuzzy, r.size, r.klass, ",".join(map(str, r.known)), r.primary, kinds, r.regs,
            ",".join(map(str, r.one_object))))
        d = out / "funcs" / r.unit.replace("/", "_")
        d.mkdir(exist_ok=True)
        (d / (re.sub(r"[^\w.]", "_", r.name)[:120] + ".md")).write_text(function_text(r), encoding="utf-8")
    for u, n, p, e in errors:
        idx.append("| %s | %s | %.2f | | error | | | %s | |" % (u, n, p, e.replace("|", "/")))
    (out / "index.md").write_text("\n".join(idx) + "\n", encoding="utf-8")
    (out / "index.tsv").write_text("\n".join(tsv) + "\n", encoding="utf-8")
    (out / "summary.md").write_text("\n".join(summary_lines(results, errors, report, elapsed)) + "\n", encoding="utf-8")


# ---------------------------------------------------------------- the rows' citations

# Prose that names one difference in docs/hard-functions.md and config/gate_known.txt.
PROSE = [(re.compile(p, re.I), n) for p, n in [
    (r"fptosi", 7), (r"cvt\.w\.s", 7), (r"constructor mechanism", 11), (r"`this` in a stack slot", 11),
    (r"short-loop padding", 4), (r"switch mechanism", 10), (r"div1", 22), (r"mult1", 22), (r"adda\.s", 2), (r"mula\.s", 2),
    (r"compare in `\$v[01]`", 9), (r"uses `\$at`", 9), (r"recursion inlined once", 13), (r"recursion inlined(?! once)", 17),
    (r"dsll32.{0,20}dsrl32", 20), (r"unroll", 16),
]]
CITE = re.compile(r"(?:mechanisms?|known differences?|compiler differences?|differences?)\s+((?:\d+)(?:\s*(?:/|,|and)\s*\d+)*)", re.I)
FUNC = re.compile(r"func_[0-9A-Fa-f]{8}")


def citations(text):
    """The numbers a row or note cites."""
    return set(citation_spans(text))


def citation_spans(text):
    """{number: [the sentence of each citation]}."""
    out = collections.defaultdict(list)

    def sentence(p, q):
        a = max(text.rfind(". ", 0, p), text.rfind("; ", 0, p), text.rfind("|", 0, p)) + 1
        ends = [x for x in (text.find(". ", q), text.find("; ", q), text.find("|", q)) if x >= 0]
        return text[a:min(ends) if ends else len(text)]

    for m in CITE.finditer(text):
        for x in re.findall(r"\d+", m.group(1)):
            if 1 <= int(x) <= 27:
                out[int(x)].append(sentence(m.start(), m.end()))
    for rx, n in PROSE:
        for m in rx.finditer(text):
            out[n].append(sentence(m.start(), m.end()))
    return out


def scoped(fs, spans):
    """A sentence that names a function by its last hex digits (`C250`) cites only that one."""
    short = {f: f[-4:].upper() for f in fs}
    hit = set()
    for sp in spans:
        here = [f for f, k in short.items() if re.search(r"(?<![0-9A-Fa-f])" + k.lstrip("0") + r"(?![0-9A-Fa-f])", sp) or f in sp]
        if here:
            hit.update(here)
        else:
            return list(fs)
    return sorted(hit)


def truth_rows():
    """[(source, {numbers}, [functions], explicit?)] from the rows, the notes' list and the gate list."""
    out = []
    hard = (ROOT / "docs" / "hard-functions.md").read_text(encoding="utf-8")
    hard = hard.split("## Fakematches")[0]
    for i, l in enumerate(hard.split("\n")):
        if not l.startswith("| game"):
            continue
        cells = l.split("|")
        fs = sorted(set(FUNC.findall(cells[2] if len(cells) > 2 else "")))
        rest = "|".join(cells[3:])
        for n, spans in citation_spans(rest).items():
            if fs:
                out.append(("hard-functions.md:%d" % (i + 1), {n}, scoped(fs, spans)))
    notes = NOTES.read_text(encoding="utf-8").split("\n")
    start = next(i for i, x in enumerate(notes) if x.startswith("### Known compiler differences"))
    for i in range(start + 1, len(notes)):
        m = re.match(r"^(\d+)\. (.*)$", notes[i])
        if not m:
            if notes[i].startswith("#"):
                break
            continue
        fs = sorted(set(FUNC.findall(m.group(2))))
        if fs:
            out.append(("matching-notes.md:%d" % (i + 1), {int(m.group(1))}, fs))
    for i, l in enumerate((ROOT / "config" / "gate_known.txt").read_text(encoding="utf-8").split("\n")):
        m = re.match(r"^\w+\s+(\S+?):(\S+)\s+\S+\s+\S+\s+(.*)$", l)
        if m:
            nums = {n for n in citations(m.group(3))}
            if nums:
                out.append(("gate_known.txt:%d" % (i + 1), nums, [m.group(2)]))
    return out


def check_rows(results, out=None):
    """Precision and recall per difference against what the rows cite. A row names a family,
    so a row's citation counts as found if a function of the row fires that number."""
    by = {r.name: r for r in results}
    truth = truth_rows()
    covered = set()       # functions some source has written about
    cited = collections.defaultdict(set)  # function -> numbers some source cites for it (family wide)
    groups = collections.defaultdict(list)
    for src, nums, fs in truth:
        here = [f for f in fs if f in by]
        covered.update(here)
        for f in here:
            cited[f] |= nums
        for n in nums:
            if here:
                groups[n].append((src, here))
    L = ["No.\tfires\tin rows\tagree\tprecision(rows)\tcited groups\tfound\trecall\tcited, not found\tfires the rows do not cite"]
    miss_all, extra_all = {}, {}
    def fires_on(r, n):
        return n in r.known or n in r.one_object

    for n in sorted(KNOWN_TITLES.keys() | ONE_OBJECT_TITLES.keys()):
        fires = [r.name for r in results if fires_on(r, n)]
        in_rows = [f for f in fires if f in covered]
        agree = [f for f in in_rows if n in cited[f]]
        g = groups.get(n, [])
        found = [x for x in g if any(fires_on(by[f], n) for f in x[1])]
        missed = [x for x in g if x not in found]
        extra = [f for f in in_rows if n not in cited[f]]
        miss_all[n], extra_all[n] = missed, extra
        L.append("%d\t%d\t%d\t%d\t%s\t%d\t%d\t%s\t%s\t%s" % (
            n, len(fires), len(in_rows), len(agree), ("%.2f" % (len(agree) / len(in_rows))) if in_rows else "-",
            len(g), len(found), ("%.2f" % (len(found) / len(g))) if g else "-",
            ";".join("%s(%s)" % (s, ",".join(f[5:] for f in fs[:3])) for s, fs in missed)[:300],
            ",".join(f[5:] for f in extra)[:300]))
    return L


# ---------------------------------------------------------------- selftest

def selftest():
    fixtures = json.loads(FIXTURES.read_text(encoding="utf-8"))
    bad = 0
    seen = set()
    for fx in fixtures:
        T = Side.from_text(fx["name"], list(fx["orig"]), "orig")
        C = Side.from_text(fx["name"], list(fx["ours"]), "ours")
        r = Result(fx.get("unit", "game/fixture"), fx["name"], 50.0, T, C)
        want = fx.get("expect", {})
        fails = []
        if "known" in want and r.known != want["known"]:
            fails.append("known %s, want %s" % (r.known, want["known"]))
        if r.one_object != want.get("one_object", []):
            fails.append("one_object %s, want %s" % (r.one_object, want.get("one_object", [])))
        if "class" in want and r.klass != want["class"]:
            fails.append("class %s, want %s" % (r.klass, want["class"]))
        for k in want.get("kinds", []):
            if k not in r.kinds:
                fails.append("no kind %s in %s" % (k, sorted(r.kinds)))
        seen.update(r.known)
        seen.update(r.one_object)
        if fails:
            bad += 1
            print("FAIL %s: %s" % (fx["name"], "; ".join(fails)))
            print("\n".join(dump_alignment(r.D)))
    missing = [n for n in list(KNOWN_DETECTORS) + list(ONE_OBJECT_DETECTORS) if n not in seen]
    if missing:
        bad += 1
        print("FAIL no fixture fires differences %s" % missing)
    for kind, lst in LEVERS.items():
        for _, phrase in lst:
            if lever_quote(phrase) is None:
                bad += 1
                print("FAIL lever of %s not in docs/matching-notes.md: %s" % (kind, phrase))
    print("selftest: %d fixtures, %d detectors covered, %s" % (len(fixtures), len(seen), "FAILED" if bad else "OK"))
    return 1 if bad else 0


# ---------------------------------------------------------------- main

def main():
    ap = argparse.ArgumentParser(description="Classify near-miss functions (diagnosis only, never a gate).")
    ap.add_argument("--out", help="write index.md, index.tsv, summary.md and funcs/ here")
    ap.add_argument("--function", help="print one function's diagnosis")
    ap.add_argument("--unit", help="only this unit")
    ap.add_argument("--report", help="objdiff report (default: the newest build/report.json or build/*/report.json)")
    ap.add_argument("--selftest", action="store_true", help="synthetic fixtures and the lever quotes")
    ap.add_argument("--check-rows", action="store_true", help="detectors against what docs/hard-functions.md cites")
    args = ap.parse_args()
    if args.selftest:
        return selftest()
    report = Path(args.report).resolve() if args.report else default_report()
    if report is None or not report.exists():
        print("struct_diag: no objdiff report; run a build first")
        return 0
    t0 = time.time()
    results, errors = diagnose_all(report, args.function, args.unit)
    for u, n, _, e in errors:
        print("error %s %s: %s" % (u, n, e))
    if args.function:
        for r in results:
            print(function_text(r))
        if not results and not errors:
            print("%s: no score between 0 and 100 in the report, or no such function" % args.function)
    if args.check_rows:
        print("\n".join(check_rows(results)))
    if args.out:
        write_out(args.out, results, errors, report.as_posix(), time.time() - t0)
        (Path(args.out) / "check_rows.tsv").write_text("\n".join(check_rows(results)) + "\n", encoding="utf-8")
        print("struct_diag: %d functions, %.0f s, %s/index.md" % (len(results), time.time() - t0, args.out))
    if not (args.out or args.function or args.check_rows):
        ap.print_help()
    return 0


if __name__ == "__main__":
    sys.exit(main())
