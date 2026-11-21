#!/usr/bin/env python3
"""Value-provenance gate: where each stored, compared, returned or passed value comes from.

    python tools/behav_check.py [--report PATH] [--unit U] [--function F] [--no-detail]
    python tools/behav_check.py --selftest

For every function below 100% in the objdiff report (default: the newest
build/*/report.json) that our objdiff base object defines, this takes the values that leave
the function or decide its path (tools/mipsfn.py): every store, every compare, every call's
argument registers and the return registers. Each value is an expression over
leaves: an argument, a constant, a field (base, offset, width), a stack address, a data
symbol or literal, a call's return. The two sides' values are paired by where they go (the
store's address, the call to the same target whose arguments agree most, the compare) and
compared by evaluating both expressions on random leaf values, so `x * 4` and `x << 2` or
`a + b` and `b + a` are the same value while `a - b` and `b - a` are not. A call compares
exactly the registers its callee reads, and a return counts when a caller reads it
(tools/argmap.py, from the original's objects). Stores to stack locals compare slot by slot
when the layouts agree, else as counts per value. Also which arithmetic operations each side
uses, and a store or load off the stack on the other side of a call. A value in a loop or
after a merge stays comparable (a walk, a loop's value or a set; mipsfn._join), and a filter
per form takes the other shapes of one correct loop out: unrolled copies, loop tests, a walk's
offset (README-gates.md, "Values in loops and merges"). One line per function:

    OK    every paired value is the same
    SOFT  differences that cannot change behaviour, or that the analysis cannot decide:
          a stack slot's address, a value it lost track of, a store or compare only one
          side has (equiv_check's domain), a register only an indirect call in the callee
          could read, set on one side, a stack store on one side
          only, two stack locals the other way round, a store or load across a call
    HIT   a register the callee reads, set wrongly or on one side only (even a value it lost
          track of); v0 a caller reads and ours does not set; a value from a wrong field,
          base, constant, argument, data symbol or call; a store
          of the right value to the wrong place; reversed compare operands (a < b against
          b < a); a different expression over the same leaves; another value in a stack local;
          an arithmetic operation only one side uses

--no-detail prints the HIT and KNOWN lines and the summary only. The exit code is 1 on
any HIT that config/gate_known.txt does not list (a listed one prints as KNOWN).
A function config/linkcheck.txt lists is judged by tools/linkcheck.sh on the trial linked
object (ruling linkcheck1): here it prints as LINKED (with --no-detail only in the
summary's count), whatever its verdict on the base object, and never sets the exit code.
With --object (linkcheck.sh's own run) the list is not read.
"""
import argparse
import hashlib
import struct
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import argmap  # noqa: E402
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
        self.active = ()

    def h(self, key):
        d = hashlib.blake2b(repr(key).encode(), digest_size=4,
                            key=self.seed.to_bytes(4, "little")).digest()
        return int.from_bytes(d, "little")

    def ev(self, v):
        if v is None:
            raise Unknown
        key = (v, self.active) if self.active else v
        try:
            r = self.memo.get(key)
        except TypeError:
            r = None
        if r is not None:
            return r
        r = self._ev(v) & M
        try:
            self.memo[key] = r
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
            if key[0] == "local" and isinstance(key[2], int):  # an offset adds, as for abs
                return self.h(("ref", key[:2] + (0,) + key[3:])) + key[2]
            return key[1] if key[0] == "abs" else self.h(("ref", key))
        if k == "sp":
            # the frame's base plus the offset: sp-0x60 + 0x21 and sp-0x40 + 1 are one address
            return (self.h(("sp",)) + v[1]) & M
        if k == "ret":
            return self.h(("ret", v[1]))
        if k == "hi":
            return self.h(("hi", _hi_key(self.ctx, self.func, v)[0]))
        if k == "load":
            return self._load(v)
        if k == "op":
            return self._op(v[1], v[2])
        if k == "x":  # the index and the stride are one number: a walk reads the same at any
            # factor, so a loop unrolled by another one or a pointer loop compares with an
            # index loop (the stride is compared on its own)
            return (self.ev(v[1]) if v[1] is not None else 0) + self.h(("index",)) + v[2]
        if k == "alt":
            return self.h(("alt", tuple(sorted(self.ev(a) for a in v[1]))))
        if k == "phi":
            return self._phi(v)
        raise Unknown

    def _phi(self, v):
        """A value a loop changes: its entry value and the step in terms of itself. Depth 2
        at most, so coupled ones end; the outer one reads as a marker."""
        eq = getattr(self.func, "_phis", {}).get(v)
        if eq is None:
            raise Unknown
        if v in self.active or len(self.active) >= 2:
            return self.h(("self",))
        self.active = self.active + (v,)
        try:
            return self.h(("phi", self.ev(eq[0]), self.ev(eq[1])))
        finally:
            self.active = self.active[:-1]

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
            # a word, doubleword or quadword read at one address has one low word: `ld` then
            # the low half is `lw`, and `lwc1` the same bits
            raw = self.h(("mem", (self.ev(base) + off) & M, "w" if width in ("d", "q", "f") else width))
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
        if name in ("movz", "movn") and len(vals) == 3:
            # the condition is a number on both sides, so `x ? a : b` reads the same either way
            return vals[1] if (vals[2] == 0) == (name == "movz") else vals[0]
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
            if name == "zext":  # a narrow reload from a stack slot
                return a & ((1 << b) - 1)
            if name == "sext":
                return _sx(a, b)
            if name == "slt":
                return int(_sx(a, 32) < _sx(b, 32))
            if name == "sltu":
                return int(a < b)
        if name in MOVE_WITH_ZERO and len(vals) == 2 and 0 in vals:
            return vals[0] if vals[1] == 0 else vals[1]  # MWCC's `paddub rd, rs, $zero` move
        if len(vals) == 1 and name == "neg":
            return -vals[0]
        if len(vals) == 1 and name == "not":
            return ~vals[0]
        if len(vals) == 1 and name == "cvt.w.s":
            f = struct.unpack("<f", (vals[0] & M).to_bytes(4, "little"))[0]
            if f == f and abs(f) < 2147483648.0:
                return int(f)  # truncates, as the EE does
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
        sp = set()
        _sp_leaves(v[1], sp)
        if sp:  # a local array's element: where the frame puts it is no difference
            kind = "stack"
        out[(kind, describe(v, 8))] += 1
        if v[1] is not None and _merged(v[1]):
            out[("?", "?")] += 1
    elif k == "op":
        for a in v[2]:
            leaves(a, out)
    elif k == "x":
        out[("index", describe(v, 8))] += 1
        if v[1] is not None:
            leaves(v[1], out)
    elif k == "phi":
        out[("?", "?")] += 1
    elif k == "alt":
        out[("?", "?")] += 1
        for a in v[1]:
            leaves(a, out)
    return out


def _has_walk(v):
    if v is None:
        return False
    if v[0] == "x":
        return True
    if v[0] == "op":
        return any(_has_walk(a) for a in v[2])
    if v[0] == "load":
        return _has_walk(v[1])
    return False


def _unwalked(v):
    """v with each walk at its first trip: a loop written out, or a pointer walked over what
    the other side reads anew from data the function steps itself."""
    return _at_trip(v, 0, False)


def _phase_free(v):
    """v with each walk's offset gone, and the field read through it."""
    if v is None:
        return None
    if v[0] == "x":
        return ("x", v[1], 0, v[3])
    if v[0] == "load":
        b = _phase_free(v[1])
        return ("load", b, 0 if v[1] is not None and v[1][0] == "x" else v[2], v[3], v[4])
    if v[0] == "op":
        return ("op", v[1], tuple(_phase_free(a) for a in v[2]), v[3])
    return v


def _walk_accesses(f):
    """{walk base's description: {(offset, width)}} of every memory access through a walk."""
    out = {}
    for row in list(f.stores) + list(f.loads):
        base, imm, width = row[1], row[2], row[3]
        if base is not None and base[0] == "x":
            out.setdefault(describe(base[1], 6), set()).add((imm + base[2], width))
    return out


def _anchors(ours, orig):
    """(bases whose walks agree, bases they disagree on): a walked base is anchored when at
    least half of the accesses of the side with fewer are on the other side too. One with some
    in common and less than half has another split between the walk's start and its offsets."""
    wo, wg = _walk_accesses(ours), _walk_accesses(orig)
    good, bad = set(), set()
    offsets = {b: ({o for o, _ in wo[b]}, {o for o, _ in wg[b]}) for b in set(wo) & set(wg)}
    for b in set(wo) & set(wg):
        n = len(wo[b] & wg[b])
        so, sg = sorted(o for o, _ in wo[b]), sorted(o for o, _ in wg[b])
        if len(so) == len(sg) and len({y - x for x, y in zip(so, sg)}) == 1 and so[0] != sg[0]:
            bad.add(b)  # every access one fixed distance on: the same walk from another start
        elif n * 2 >= min(len(wo[b]), len(wg[b])):
            good.add(b)
        elif n:
            bad.add(b)
    return good, bad, offsets


def _walk_base(v):
    """The description of the first walk's base in v, or None."""
    if v is None:
        return None
    if v[0] == "x":
        return describe(v[1], 6)
    if v[0] == "load":
        return _walk_base(v[1])
    if v[0] == "op":
        for a in v[2]:
            b = _walk_base(a)
            if b is not None:
                return b
    return None


def _first_offset(v):
    """The offset through the first walk in v, or None."""
    if v is None:
        return None
    if v[0] == "x":
        return v[2]
    if v[0] == "load" and v[1] is not None and v[1][0] == "x":
        return v[2] + v[1][2]
    if v[0] == "load":
        return _first_offset(v[1])
    if v[0] == "op":
        for a in v[2]:
            k = _first_offset(a)
            if k is not None:
                return k
    return None


def _anchored(v, w, anchors):
    """Does some agreeing access pin the walk v rests on? A base with no access in common counts
    as pinned when another base is: one field read through it, the wrong one. Not when the
    difference between v and w moves the base's accesses onto the other side's better than
    no move: then the whole walk starts elsewhere."""
    good, bad, offsets = anchors
    b = _walk_base(v)
    if b in offsets and offsets[b][0] != offsets[b][1]:
        kv, kw = _first_offset(v), _first_offset(w)
        if kv is not None and kw is not None and kv != kw:
            mine, other = offsets[b]
            if len({o + kw - kv for o in mine} & other) > len(mine & other):
                return False
    return b in good or (b not in bad and bool(good))


def _skeleton(v, func, active=()):
    """The tree of a value, merges opened, with its leaves' values and offsets gone; None if
    something in it is lost. Two equal skeletons with different values differ in a leaf."""
    if v is None:
        raise_none = None
        return raise_none
    k = v[0]
    if k in ("const", "arg", "ref", "sp", "ret", "hi"):
        return k
    if k == "load":
        b = _skeleton(v[1], func, active)
        return None if b is None else ("load", v[3], b)
    if k == "x":
        if v[1] is None:
            return "x"
        b = _skeleton(v[1], func, active)
        return None if b is None else ("x", b)
    if k == "op":
        parts = tuple(_skeleton(a, func, active) for a in v[2])
        return None if any(p is None for p in parts) else (v[1], parts)
    if k == "alt":
        parts = [_skeleton(a, func, active) for a in v[1]]
        return None if any(p is None for p in parts) else ("alt", tuple(sorted(parts, key=repr)))
    if k == "phi":
        if v in active or len(active) >= 2:
            return "self"
        eq = getattr(func, "_phis", {}).get(v)
        if eq is None:
            return None
        a, b = _skeleton(eq[0], func, active + (v,)), _skeleton(eq[1], func, active + (v,))
        return None if a is None or b is None else ("phi", a, b)
    return None


def _merged(v):
    """Does this value rest on something lost, or a loop's or an if/else's merge?"""
    if v is None or v[0] in ("phi", "alt"):
        return True
    if v[0] == "op":
        return any(_merged(a) for a in v[2])
    if v[0] == "load":
        return _merged(v[1])
    if v[0] == "x":
        return v[1] is not None and _merged(v[1])
    return False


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
    if v[0] == "x":
        return ("x", simplify(v[1])) + tuple(v[2:])
    return v


def show(v):
    return describe(simplify(v), 6)


def classify(a, b, anchored=True):
    """(level, why) for two values that evaluate differently: ours a, the original's b.
    anchored says some access through a walk agrees between the sides, so a walk whose offset
    differs is a wrong field; without that, a peeled first trip or another split between
    the walk's start and its offsets gives the same difference."""
    la, lb = leaves(simplify(a)), leaves(simplify(b))
    if ("?", "?") in la or ("?", "?") in lb:
        return "SOFT", f"lost track ({show(a)} against the original's {show(b)})"
    only_a, only_b = la - lb, lb - la
    kinds = {k for k, _ in only_a} | {k for k, _ in only_b}
    if kinds and _has_walk(a) != _has_walk(b) and show(_unwalked(a)) == show(_unwalked(b)):
        return "SOFT", f"a walk on one side only ({show(a)} against the original's {show(b)})"
    if kinds and not anchored and _has_walk(a) and _has_walk(b) and show(_phase_free(a)) == show(_phase_free(b)):
        return "SOFT", f"a walk's offset, with no access to anchor it ({show(a)} against the original's {show(b)})"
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


def compare(ours, orig, ctx_ours=None, ctx_orig=None, ctx=None, amap=None):
    """(verdict, [(level, text)]) for two Facts. amap (argmap.ArgMap) says which registers a
    callee reads and whether callers read this function's return; without it every register
    a side sets is compared and return values go by the temporary rule."""
    ctx = ctx or mipsfn.Context()
    so, sg = Sides(ctx, ours.func), Sides(ctx, orig.func)
    out = []
    anchors = _anchors(ours, orig)

    def judge(a, b):
        if so.sig(_no_masks(a, True)) == sg.sig(_no_masks(b, True)):
            # `(u16)param` where the other side's parameter is already that narrow (known
            # difference 1 re-masks parameters)
            return "SOFT", f"a parameter's width ({show(a)} against the original's {show(b)})"
        lvl, why = classify(a, b, _anchored(a, b, anchors))
        if lvl == "SOFT" and why.startswith("lost track") and a is not None and b is not None:
            ska, skb = _skeleton(a, ours.func), _skeleton(b, orig.func)
            sp = set()
            _sp_leaves(a, sp)
            if ska == skb and ska is not None and not sp:
                return "HIT", "another value in one shape of merge: " + why[12:-1]
        return lvl, why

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
            if _local_array(base):  # where the frame puts it is no difference
                key = (("?", "sp[?]"), width)
            if key[1] == "f":  # the same four bytes, through an FPU or an integer register
                key = (key[0], "w")
            where = _where(base, imm, width)
            # a store keeps only its width's low bits: lb or lbu, sra or srl before an sb,
            # or lw of the field before an sh, store the same bytes
            kept = _kept(val, width)
            items.append((key, val, side.sig(kept), where, base, imm))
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
            lvl, why = judge(x[1], y[1])
            add(lvl, f"store to {y[3]}: {why}")
        rest_o += lo
        rest_g += lg
    _drop_unrolled(rest_o, rest_g, so_st, sg_st, so, sg, add)
    _compare_strides(ours, orig, add)

    # the same value stored somewhere else: a wrong field or base on the store's side
    def lost(item):  # the address is not known, or rests on a merge
        return isinstance(item[0][0][0], str) or _merged(item[4])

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

    _compare_stack(ours, orig, so, sg, add)
    _compare_order(ours, orig, so, sg, add)
    _compare_ops(ours, orig, add)

    # ---- calls to each target, paired by what their arguments agree on; the registers the
    # callee reads (argmap), or for a varargs callee or an unknown one what the sides set
    def by_target(f):
        d = {}
        for c in f.calls:
            d.setdefault(c.target, []).append(c)
        return d

    co, cg = by_target(ours), by_target(orig)
    for target in sorted(set(co) & set(cg)):
        callee = amap.lookup(target) if amap is not None else None
        if callee is not None and callee.varargs:
            callee = None
        for k, a, b in _pair_calls(co[target], cg[target], so, sg, callee):
            nth = f" (call {k + 1})" if len(co[target]) > 1 else ""
            gw = [r for r in b.args]
            top_g = max((_argidx(r) for r in gw if _argidx(r)[0] == 0), default=(0, -1))[1]
            top_f = max((_argidx(r) for r in gw if _argidx(r)[0] == 1), default=(1, -1))[1]
            regs = set(a.args) | set(b.args)
            if callee is not None:
                regs = (regs & callee.maybe) | callee.reads
            for r in sorted(regs, key=_argidx):
                va = a.args[r] if r in a.args else a.regs.get(r)
                vb = b.args[r] if r in b.args else b.regs.get(r)
                sa, sb = so.sig(va), sg.sig(vb)
                if sa is not None and sa == sb:
                    continue
                if callee is not None and r in callee.reads:
                    wa, wb = r in a.args, r in b.args
                    if va is None and vb is None and not wa and not wb:
                        continue  # neither side sets it: the callee reads what is left there
                    lvl, why = judge(va, vb)
                    # set on one side only and read: a lost value can't excuse that
                    if lvl == "SOFT" and wa != wb and why.startswith("lost track"):
                        lvl, why = "HIT", f"only {'ours' if wa else 'the original'} sets it " \
                                          f"({show(va)} against the original's {show(vb)})"
                    add(lvl, f"call {target}{nth} argument {r}: {why}")
                    continue
                # the callee has an indirect call this register might reach: it could be either
                # a forwarded argument or a leftover. Two different constants look meant; a
                # computed value on one side is most likely left from something else.
                if callee is not None and not (va is not None and vb is not None
                                               and va[0] == "const" and vb[0] == "const"):
                    add("SOFT", f"call {target}{nth}: {r} is {show(va)} against the original's "
                                f"{show(vb)}, and only an indirect call in the "
                                f"callee could read it")
                    continue
                fam, idx = _argidx(r)
                top = top_g if fam == 0 else top_f
                # no callee known: t0-t3 here are most likely a loop's temporaries
                if callee is None and fam == 0 and idx >= 4 and target.startswith(("?", "[")) \
                        and (_has_walk(va) or _has_walk(vb)):
                    add("SOFT", f"call {target}{nth}: {r} is {show(va)} against the original's "
                                f"{show(vb)}; no callee is known to read it")
                    continue
                # A register only we set before the call: an argument the original passes
                # through unchanged (its own a0-a3 or f12-f15), or a temporary the original
                # keeps elsewhere when the original has no value there or it is a4-a7
                # (t0-t3 under EABI) above the last register the original sets.
                if r not in b.args and (vb is None or (idx >= 4 and idx > top)):
                    add("SOFT", f"call {target}{nth}: ours also sets {r} = {show(va)} "
                                f"(a temporary or an argument the original does not pass)")
                    continue
                lvl, why = judge(va, vb)
                add(lvl, f"call {target}{nth} argument {r}: {why}")

    # ---- compares
    def cmp_items(f, side):
        items = []
        for off, kind, a, b in f.cmpvals:
            # a loop's test on the walk itself: which trip's value it reads depends on where
            # the test is placed (a guard above, the bottom after the step)
            a, b = _test_form(a), _test_form(b)
            for _ in range(3):
                kind, a, b = _test_norm(kind, a, b)
                a, b = _bool_test(kind, a, b)
            sa, sb = side.sig(a), side.sig(b)
            key = None if sa is None or sb is None else \
                (kind,) + (tuple(sorted((sa, sb), key=repr)) if kind in ("eq", "feq") else (sa, sb))
            items.append((kind, a, b, sa, sb, key))
        return items

    io, ig = _drop_guards(cmp_items(ours, so), cmp_items(orig, sg))

    def cscore(x, y):
        if x[0] != y[0]:
            return -1
        # a counter's test against a walked pointer's: two forms of one loop
        if _test_kind(x) != _test_kind(y):
            return -1
        s = (x[3] is not None and x[3] in (y[3], y[4])) + (x[4] is not None and x[4] in (y[3], y[4]))
        return 10 * s + _sim(x[1], y[1]) + _sim(x[2], y[2])

    pairs, lo, lg = _pair_lists(io, ig, lambda x, y: x[5] is not None and x[5] == y[5], cscore)
    fo, fg = _forwards(ours, so), _forwards(orig, sg)

    def forwarded(v, sb, fw, side):
        """A field just stored, read back on one side, is the stored value the other side uses."""
        return v is not None and v[0] == "load" and sb in fw.get((side.sig(
            ("op", "add", (v[1], ("const", v[2])), None)), v[3]), ())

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
            if forwarded(va, sb, fo, so) or forwarded(vb, sa, fg, sg):
                continue
            if so.sig(_no_masks(va)) == sg.sig(_no_masks(vb)):
                # where a narrow value is masked: the width of a parameter or a local (known
                # difference 1 re-masks; the bits above are zero in the code that runs)
                levels.append(("SOFT", "a mask's place"))
                continue
            levels.append(judge(va, vb))
        if not levels:
            continue
        lvl = "HIT" if any(l == "HIT" for l, _ in levels) else "SOFT"
        add(lvl, f"compare {txt} against the original's {orig_txt}"
                 + (f" ({levels[0][1].split(':')[0]})" if levels else ""))
    if any(_test_kind(x) for x in lo) and any(_test_kind(y) for y in lg):
        # both sides have loop tests the other has not: another form of the same loop
        # (a counter against a pointer, or a bound the unroller moved)
        lo = [x for x in lo if not _test_kind(x)]
        lg = [y for y in lg if not _test_kind(y)]
    for x in lo:
        add("SOFT", f"compare {show(x[1])} {x[0]} {show(x[2])} only in ours")
    for y in lg:
        add("SOFT", f"compare {show(y[1])} {y[0]} {show(y[2])} only in the original")

    # ---- returns: v0 and f0 after the delay slot
    used_o, used_g = consumed(ours, so), consumed(orig, sg)
    me = amap.lookup(orig.func.name) if amap is not None else None
    for reg, idx in (("v0", 1), ("f0", 2)):
        status = me.returns(reg) if me is not None else "unknown"
        ro = [r[idx] for r in ours.returns if r[idx] is not None]
        rg = [r[idx] for r in orig.returns if r[idx] is not None]
        if not ro and not rg:
            continue
        if reg == "v0" and ((not ro and ours.returns and _writes_v0(ours.func))
                            or (not rg and orig.returns and _writes_v0(orig.func))):
            # a side has returns whose value it lost: not a side that returns nothing
            if status != "void":
                add("SOFT", f"{reg} at return: lost track on one side")
            continue
        sro = {so.sig(v) for v in ro}
        srg = {sg.sig(v) for v in rg}
        mo = [v for v in ro if so.sig(v) not in srg or so.sig(v) is None]
        mg = [v for v in rg if sg.sig(v) not in sro or sg.sig(v) is None]
        if not mo and not mg:
            continue
        if not ro or not rg:
            v = (mo or mg)[0]
            if status == "yes":
                add("SOFT" if mo else "HIT", f"{reg} at return is {show(v)} only in "
                    f"{'ours' if mo else 'the original'}, and a caller reads it")
                continue
            if status != "void":
                add("SOFT", f"{reg} at return is {show(v)} only in {'ours' if mo else 'the original'}"
                            " (a void function?)")
            continue
        for va, vb in zip(_dedup(mo or ro, so), _dedup(mg or rg, sg)):
            scratch = (so.sig(va) in used_o or sg.sig(vb) in used_g
                       or va[0] == "ret" or vb[0] == "ret")
            # f0 at a return is often only a call's leftover
            lvl, why = judge(va, vb) if status == "yes" or reg == "v0" else classify(va, vb, _anchored(va, vb, anchors))
            if status == "void":
                continue  # no caller reads it
            if lvl == "HIT" and scratch and status != "yes":
                lvl, why = "SOFT", why + "; a temporary in a void function?"
            add(lvl, f"{reg} at return: {why}")

    out = _uniq(out)
    verdict = "HIT" if any(l == "HIT" for l, _ in out) else "SOFT" if out else "OK"
    return verdict, out


# ---------------------------------------------------------------- loops

def _local_array(base):
    return base is not None and base[0] == "x" and base[1] is not None and base[1][0] == "sp"


def _test_form(v):
    """A loop's test reads the walk at any trip: a bare walk with its first trip's value gone."""
    return ("x", v[1], 0, v[3]) if v is not None and v[0] == "x" else v


def _writes_v0(func):
    for x in mipsfn.decode(func):
        if x.isFunctionCall() or (x.modifiesRd() and mipsfn._rv(x, "rd") == 2) \
                or (x.modifiesRt() and mipsfn._rv(x, "rt") == 2):
            return True
    return False


def _is_bool(v):
    """Is this value 0 or 1? slt and sltu, `!x`, a movz or movn between 0 and 1."""
    if v is None or v[0] != "op":
        return False
    if v[1] in ("slt", "sltu"):
        return True
    if v[1] == "xor" and ("const", 1) in v[2]:
        return all(a == ("const", 1) or _is_bool(a) for a in v[2])
    if v[1] == "and" and ("const", 0xFF) in v[2]:
        return all(a == ("const", 0xFF) or _is_bool(a) for a in v[2])
    if v[1] in ("movz", "movn") and len(v[2]) == 3:
        return {v[2][0], v[2][1]} == {("const", 0), ("const", 1)}
    return False


def _bool_test(kind, a, b):
    """A test of a boolean is a test of what it was made from: compares have no polarity here,
    so `(v ? 1 : 0) == 0`, `!(0 <u v) == 0` and `(0 <u v) == 1` all test v against zero."""
    zero, one = ("const", 0), ("const", 1)
    if kind != "eq":
        return a, b
    for _ in range(6):
        if b not in (zero, one) and a in (zero, one):
            a, b = b, a
        if b not in (zero, one) or not _is_bool(a):
            break
        if a[1] == "and":
            a = a[2][0] if a[2][1] == ("const", 0xFF) else a[2][1]
        elif a[1] == "xor":
            a = a[2][0] if a[2][1] == one else a[2][1]
        elif a[1] in ("movz", "movn"):
            a = a[2][2]
        elif a[1] == "sltu" and a[2][0] == zero:
            a = a[2][1]
        else:
            break
        b = zero
    return a, b


def _no_masks(v, params=False):
    """v with its `& 0xFF` and `& 0xFFFF` gone (params: only those on a parameter itself)."""
    if v is None:
        return None
    if v[0] == "op":
        if v[1] == "and" and len(v[2]) == 2 and (("const", 0xFF) in v[2] or ("const", 0xFFFF) in v[2]):
            rest = v[2][0] if v[2][1][0] == "const" else v[2][1]
            if not params or (rest is not None and rest[0] == "arg"):
                return _no_masks(rest, params)
        return ("op", v[1], tuple(_no_masks(a, params) for a in v[2]), v[3])
    if v[0] == "load":
        return ("load", _no_masks(v[1], params)) + tuple(v[2:])
    return v


def _nonneg(v):
    """Is this value never negative as a 32-bit number? A zero-extended field, a mask, a shift."""
    if v is None:
        return False
    if v[0] == "const":
        return v[1] >= 0
    if v[0] == "load":
        return bool(v[4]) and v[3] in ("b", "h")
    if v[0] == "op" and v[1] == "zext":
        return True
    if v[0] == "op" and v[1] == "and":
        return any(a is not None and a[0] == "const" and 0 <= a[1] <= 0x7FFFFFFF for a in v[2]) \
            or any(_nonneg(a) for a in v[2])
    if v[0] == "op" and v[1] == "srl" and len(v[2]) == 2:
        return v[2][1] is not None and v[2][1][0] == "const" and 0 < v[2][1][1] < 32
    if v[0] == "op" and v[1] in ("or", "xor"):
        return all(_nonneg(a) for a in v[2])
    return False


def _test_norm(kind, a, b):
    """One form per test: a signed and an unsigned compare of values that are never negative
    are the same (known difference 1), and `0 <u x`, `x <u 1` and, for such x, `0 < x`, `x < 1`
    test x against zero."""
    zero, one = ("const", 0), ("const", 1)
    if kind == "eq":
        for x, y in ((a, b), (b, a)):
            if y == zero and x is not None and x[0] == "op" and x[1] in ("xor", "sub") and len(x[2]) == 2:
                return "eq", x[2][0], x[2][1]  # `a ^ b == 0` is `a == b`
    if kind == "ltu" and _nonneg(a) and _nonneg(b):
        kind = "lt"
    if (kind == "ltu" and a == zero) or (kind == "lt" and a == zero and _nonneg(b)):
        return "eq", b, zero
    if (kind == "ltu" and b == one) or (kind == "lt" and b == one and _nonneg(a)):
        return "eq", a, zero
    return kind, a, b


def _test_kind(item):
    """What kind of walk a compare item tests: 1 a counter, 2 a walked pointer, 0 neither."""
    for v in item[1:3]:
        if v is not None and v[0] == "x":
            return 1 if v[1] is None else 2
    return 0


def _drop_guards(io, ig):
    """Loop tests against one bound count once, and a guard above the loop (`0 < n`, the first
    trip's test written out) goes with them; each loop form has its own number of them."""
    bounds = {}

    def bound(x):
        if x[1] is not None and x[1][0] == "x":
            return (x[0], x[4]), x[1][1]
        if x[2] is not None and x[2][0] == "x":
            return (x[0], "r", x[3]), x[2][1]
        return None

    def guard(x, bases):
        # a counter's first value, or a walked pointer's start
        if x[1] is not None and x[1][0] != "x" and (x[1][0] == "const" or x[1] in bases.get((x[0], x[4]), ())):
            return (x[0], x[4]) in bases
        if x[2] is not None and x[2][0] != "x" and (x[2][0] == "const" or x[2] in bases.get((x[0], "r", x[3]), ())):
            return (x[0], "r", x[3]) in bases
        return False

    for x in list(io) + list(ig):
        b = bound(x)
        if b is not None:
            bounds.setdefault(b[0], set()).add(b[1])

    def main_bound(x, items):
        """The unroller's main loop stops some trips early: i < n - k beside i < n."""
        if x[1] is None or x[1][0] != "x" or x[2] is None or x[2][0] != "op" or x[2][1] != "add":
            return False
        c, q = x[2][2] if x[2][2][0][0] == "const" else x[2][2][::-1]
        return c[0] == "const" and c[1] < 0 and any(
            y[0] == x[0] and y[2] == q and y[1] is not None and y[1][0] == "x" for y in items)

    def keep(items):
        out, seen = [], set()
        for x in items:
            if guard(x, bounds) or main_bound(x, items):
                continue
            if bound(x) is not None:
                if x[5] in seen:
                    continue
                seen.add(x[5])
            out.append(x)
        return out

    return keep(io), keep(ig)


def _forwards(f, side):
    """(address, width) -> what the function stores there."""
    out = {}
    for _, base, imm, width, val in f.stores:
        if base is not None and val is not None:
            a = side.sig(("op", "add", (base, ("const", imm)), None))
            out.setdefault((a, width), set()).add(side.sig(val))
    return out


def _at_trip(v, j, walk):
    """Value v on the trip j after the one it was written for: each walk moved on by j trips,
    as a walk (walk) or, when the other side has no loop, as the plain value."""
    if v is None:
        return None
    k = v[0]
    if k == "x":
        n = mipsfn._sx32(v[2] + j * v[3])
        if walk:
            return ("x", v[1], n, v[3])
        if v[1] is None:
            return ("const", n)
        return mipsfn.mkop("add", (v[1], ("const", n))) if n else v[1]
    if k == "load":
        return ("load", _at_trip(v[1], j, walk)) + tuple(v[2:])
    if k == "op":
        return ("op", v[1], tuple(_at_trip(a, j, walk) for a in v[2]), v[3])
    return v


def _anchor(side, item):
    """An address without its index: the seeds' values of base + offset."""
    base, imm = item[4], item[5]
    if base is None:
        return None
    if base[0] == "x":
        v = ("const", imm + base[2]) if base[1] is None else ("op", "add", (base[1], ("const", imm + base[2])), None)
    else:
        v = ("op", "add", (base, ("const", imm)), None)
    sig = side.sig(v)
    return None if sig[0] == "lost" else sig


def _copy_of(y, sy, x, sx):
    """Is store y a copy of x's loop body on a later trip? x walks with a smaller stride than y
    (the same loop unrolled by another factor, or written out with no loop at all), the two
    addresses a whole number of x's strides apart and y's value x's on that trip. None when y is
    at such a place with another value."""
    if x[4] is None or x[4][0] != "x" or not x[4][3] or x[0][1] != y[0][1]:
        return False
    stride = x[4][3]
    walk = y[4] is not None and y[4][0] == "x"
    if walk and y[4][3] <= stride:
        return False
    ax, ay = _anchor(sx, x), _anchor(sy, y)
    if ax is None or ay is None:
        return False
    deltas = {(b - a) & mipsfn.FULL & M for a, b in zip(ax, ay)}
    if len(deltas) != 1:
        return False
    d = mipsfn._sx32(deltas.pop())
    if d % stride or abs(d // stride) > 256:
        return False
    j = d // stride
    val = _at_trip(x[1], j, walk)
    if sx.sig(_kept(val, x[0][1])) == y[2]:
        return True
    return None if j and _definite(x[1]) and _definite(y[1]) else False


def _drop_unrolled(rest_o, rest_g, all_o, all_g, so, sg, add):
    """Stores left without a partner that are one loop's body on a later trip (known
    difference 16). A loop written out with no partner left of its own goes too. One at such
    a place with a value the loop's body would not store there is a wrong copy."""
    def run(rest, sy, others, sx, side):
        hit = set()
        for y in list(rest):
            if y[4] is not None and y[4][0] == "x" and any(x[0] == y[0] and x[2] == y[2] for x in others):
                rest.remove(y)  # the rest of an unrolled loop stores it again, in a loop of its own
                continue
            wrong = []
            for x in others:
                r = _copy_of(y, sy, x, sx)
                if r:
                    rest.remove(y)
                    hit.add(id(x))
                    wrong = []
                    break
                if r is None:
                    wrong.append(x)
            if len(wrong) == 1:  # with more, more loops write there and any may be the one
                wrong = wrong[0]
                rest.remove(y)
                add("HIT", f"store to {y[3]} in {side} is a later trip's copy of {wrong[3]} with "
                           f"another value: {show(y[1])} from {show(wrong[1])}")
        return hit

    used_g = run(rest_o, so, all_g, sg, "ours")
    used_o = run(rest_g, sg, all_o, so, "the original")
    rest_o[:] = [x for x in rest_o if id(x) not in used_o]
    rest_g[:] = [x for x in rest_g if id(x) not in used_g]


def _strides(f):
    """{walk base's description: its strides} of every memory access through a walk."""
    out = {}
    for row in list(f.stores) + list(f.loads):
        base = row[1]
        if base is not None and base[0] == "x" and base[3] and not _local_array(base):
            out.setdefault(describe(base[1], 6), set()).add(base[3])
    return out


def _compare_strides(ours, orig, add):
    """Walks of one base go by a multiple of each other (unrolled by another factor), or the
    element's size is wrong."""
    so, sg = _strides(ours), _strides(orig)
    for b in sorted(set(so) & set(sg)):
        if not any(x % y == 0 or y % x == 0 for x in so[b] for y in sg[b]):
            add("HIT", f"walk of {b or 'an index'} by {sorted(so[b])} against the original's {sorted(sg[b])}: "
                       "another element size")


# ---------------------------------------------------------------- stack locals

def _kept(val, width):
    """A stored value as the bytes it keeps. A wider load stored narrower is the narrow load
    at the same address (little-endian): a byte store of lhu or lbu of one field."""
    if width not in mipsfn.WIDTH_MASK or val is None:
        return val
    if val[0] == "load" and width in ("b", "h") and val[3] in ("h", "w") and val[3] != width:
        val = ("load", val[1], val[2], width, True)
    return ("op", "and", (val, ("const", mipsfn.WIDTH_MASK[width])), None)


def _lost(v):
    return v is None or ("?", "?") in leaves(simplify(v))


def _definite(v):
    """A value both sides can name: nothing lost, no stack address (frames differ)."""
    return not _lost(v) and not any(k == "stack" for k, _ in leaves(simplify(v)))


def _data_ref(ctx, func, v):
    """(context, function, key, size) of a plain load from data, else None."""
    if v is None or v[0] != "load" or v[1] is None or v[1][0] != "ref" or v[2]:
        return None
    n, key = mipsfn.NBYTES.get(v[3]), v[1][2]
    return (ctx, func, key, n) if n and key[0] in ("local", "abs") else None


def _same_stored(x, y):
    """One stack store's width and value. Our local template against the image's data (their
    sections are not placed at one address) counts by its bytes, relocated words included."""
    if x[1] != y[1]:
        return False
    if x[3] == y[3]:
        return True
    a, b = x[4], y[4]
    if a is None or b is None or a[2][0] != "local":
        return False
    ctx, func, key, n = a
    if b[2][0] == "abs":
        return ctx.local_is_image(func, key, n, b[2][1])
    mine, other = ctx.local_bytes(func, key, n), b[0].local_bytes(b[1], b[2], n)
    return mine is not None and mine == other


def _sp_leaves(v, out):
    if v is None:
        return
    if v[0] == "sp":
        out.add(v[1])
    elif v[0] == "op":
        for a in v[2]:
            _sp_leaves(a, out)
    elif v[0] in ("load", "x"):
        _sp_leaves(v[1], out)
    elif v[0] == "alt":
        for a in v[1]:
            _sp_leaves(a, out)


def _escapes(f):
    """Stack offsets whose address leaves the function's registers: passed to a call or
    stored. A slot at or above one may be part of a local the callee sees."""
    out = set()
    for c in f.calls:
        for v in c.args.values():
            _sp_leaves(v, out)
    for st in f.stores:
        _sp_leaves(st[4], out)
    for st in f.stackstores:
        _sp_leaves(st[3], out)
    return out


def _addresses_passed(f):
    """Per call in address order, the stack addresses it is given."""
    out = []
    for c in f.calls:
        got = set()
        for v in c.args.values():
            _sp_leaves(v, got)
        out.append(tuple(sorted(got)))
    return out


def _compare_stack(ours, orig, so, sg, add):
    """Stores to stack locals. A register save's value is not tracked, so saves drop out here.
    One layout (same frame, at least 85% of the slots, the same addresses passed to the
    calls): each slot's values against the original's. Else one count per stored value and
    width."""
    def items(f, side):
        ctx = side.evs[0].ctx
        return [(slot, width, val, side.sig(_kept(val, width)), _data_ref(ctx, f.func, val))
                for _, slot, width, val in f.stackstores]

    def no_spills(f, xs):
        """A slot read back whose address nothing takes is a register's copy: what reads it
        is compared with the value it holds."""
        esc = _escapes(f)
        return [x for x in xs if x[0] not in f.stackloads or any(k <= x[0] for k in esc)]

    io, ig = items(ours, so), items(orig, sg)
    lay_o, lay_g = {(i[0], i[1]) for i in io}, {(i[0], i[1]) for i in ig}
    if [c.target for c in ours.calls] == [c.target for c in orig.calls]:
        passed = _addresses_passed(ours) == _addresses_passed(orig)
    else:
        passed = set(_addresses_passed(ours)) == set(_addresses_passed(orig))
    if ours.frame and ours.frame == orig.frame and lay_o and passed and \
            len(lay_o & lay_g) >= 0.85 * len(lay_o | lay_g):
        _same_slots(ours, orig, io, ig, add)
    else:
        _value_counts(no_spills(ours, io), no_spills(orig, ig), add)


def _same_slots(ours, orig, io, ig, add):
    def by_slot(xs):
        d = {}
        for it in xs:
            if not _lost(it[2]):
                d.setdefault(it[0], []).append(it)
        return d

    do, dg = by_slot(io), by_slot(ig)
    all_o = {(i[1], i[3]) for i in io}
    all_g = {(i[1], i[3]) for i in ig}
    esc = _escapes(ours) | _escapes(orig)
    for slot in sorted(set(do) & set(dg)):
        pairs, _, _ = _pair_lists(do[slot], dg[slot], _same_stored,
                                  lambda x, y: _sim(x[2], y[2]) if x[1] == y[1] else -1)
        for x, y in pairs:
            where = f"stack local sp{slot:+#x}:{x[1]}"
            lvl, why = classify(x[2], y[2])
            # each value is stored by the other side too, in another slot: two locals laid out
            # the other way round, if a side reads the slot back (those reads are compared as
            # values) and its address is not passed on. A slot neither side reads is an outgoing
            # argument or a local a callee sees.
            if lvl == "HIT" and (x[1], x[3]) in all_g and (y[1], y[3]) in all_o \
                    and (slot in ours.stackloads or slot in orig.stackloads) \
                    and not any(k <= slot for k in esc):
                lvl, why = "SOFT", "another slot order? " + why
            add(lvl, f"{where}: {why}")


def _value_counts(io, ig, add):
    for width in sorted({i[1] for i in io} | {i[1] for i in ig}):
        wo = [i for i in io if i[1] == width]
        wg = [i for i in ig if i[1] == width]
        _, up_o, up_g = _pair_lists([i for i in wo if _definite(i[2])], [i for i in wg if _definite(i[2])],
                                    _same_stored, lambda x, y: -1)
        if not up_o and not up_g:
            continue
        names = lambda xs: ", ".join(sorted({show(i[2]) for i in xs}))
        # the same number of stores with some other value: a value replaced. A store on one
        # side only can be a spill.
        lvl = "HIT" if up_o and up_g and len(wo) == len(wg) else "SOFT"
        add(lvl, f"stack stores of width {width}: ours has more {{{names(up_o)}}}, "
                 f"the original {{{names(up_g)}}}")


# ---------------------------------------------------------------- order against calls

def _compare_order(ours, orig, so, sg, add):
    """With the same calls in address order: a store or a load off the stack on the other side
    of a call. Address order, so a branch's arms laid out the other way can show here: SOFT."""
    targets = [c.target for c in ours.calls]
    if not targets or targets != [c.target for c in orig.calls]:
        return

    def gaps(f, side, keys):
        offs = [c.offset for c in f.calls]
        out = [Counter() for _ in range(len(offs) + 1)]
        for off, key in keys(f, side):
            if key is not None:
                out[sum(1 for o in offs if o + 4 < off)][key] += 1
        return out

    def store_keys(f, side):
        for off, base, imm, width, val in f.stores:
            a = side.sig(("op", "add", (base, ("const", imm)), None)) if base is not None else None
            v = side.sig(_kept(val, width))
            ok = a is not None and a[0] != "lost" and v[0] != "lost"
            yield off, ((a, width, v), _where(base, imm, width)) if ok else None

    def load_keys(f, side):
        for off, base, imm, width in f.loads:
            a = side.sig(("op", "add", (base, ("const", imm)), None)) if base is not None else None
            ok = a is not None and a[0] != "lost"
            yield off, ((a, width), _where(base, imm, width)) if ok else None

    for what, keys in (("store to", store_keys), ("load from", load_keys)):
        go, gg = gaps(ours, so, keys), gaps(orig, sg, keys)
        # the description is not part of a pairing: other spellings of one address are equal
        def plain(g):
            return [Counter({k[0]: n for k, n in c.items()}) for c in g]
        pgo, pgg = plain(go), plain(gg)
        all_o, all_g = sum(pgo, Counter()), sum(pgg, Counter())
        names = {k[0]: k[1] for c in go for k in c}
        for k, (x, y) in enumerate(zip(pgo, pgg)):
            for key in x - y:
                if all_o[key] == all_g[key]:
                    after = targets[k - 1] if k else "the function's start"
                    add("SOFT", f"{what} {names[key]} after {after} in ours: the original has it "
                                f"across a call")


# ---------------------------------------------------------------- operations

# one name per operation; EE fused forms count as their parts
OP_CLASSES = {
    "sub": ("sub",), "subu": ("sub",), "dsub": ("sub",), "dsubu": ("sub",),
    "div": ("div",), "divu": ("divu",), "div1": ("div",), "divu1": ("divu",),
    "add.s": ("add.s",), "sub.s": ("sub.s",), "mul.s": ("mul.s",), "div.s": ("div.s",),
    "adda.s": ("add.s",), "suba.s": ("sub.s",), "mula.s": ("mul.s",),
    "madd.s": ("mul.s", "add.s"), "msub.s": ("mul.s", "sub.s"),
    "madda.s": ("mul.s", "add.s"), "msuba.s": ("mul.s", "sub.s"),
}


def _unroll_count(ins, i):
    """`subu n, end, p`, perhaps rounded and scaled, then `slti at, n, 9`: the trip count the
    compiler works out to unroll a pointer loop, no subtraction of the source's."""
    n = mipsfn._r(ins[i], "rd")
    for y in ins[i + 1:i + 4]:
        name = y.getOpcodeName()
        if name == "slti" and mipsfn._r(y, "rs") == n:
            return y.getProcessedImmediate() == 9
        src = mipsfn._r(y, "rs") if name == "addiu" else mipsfn._r(y, "rt") if name in ("sra", "srl") else None
        if src != n:
            return False
    return False


def op_classes(func):
    """The arithmetic operations a function uses that no other form of the same C replaces.
    `subu x, $zero, y` is a negation, `add` is left out (index against pointer loops)."""
    out = set()
    ins = mipsfn.decode(func)
    for i, x in enumerate(ins):
        name = x.getOpcodeName()
        if name in ("subu", "dsubu", "sub", "dsub") and (mipsfn._r(x, "rs") == 0 or _unroll_count(ins, i)):
            continue
        out.update(OP_CLASSES.get(name, ()))
    return out


def _compare_ops(ours, orig, add):
    co, cg = op_classes(ours.func), op_classes(orig.func)
    if co != cg:
        parts = []
        if co - cg:
            parts.append(f"only ours uses {', '.join(sorted(co - cg))}")
        if cg - co:
            parts.append(f"only the original uses {', '.join(sorted(cg - co))}")
        add("HIT", "operations differ: " + "; ".join(parts))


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


def _pair_calls(xs, ys, so, sg, callee):
    """[(k, ours' k-th call, its original)]: in order when every pair agrees on the registers
    compared; else, since calls to one target can be reordered, inlined or duplicated, each
    pair chosen by how many registers agree, the nearest on a tie."""
    def regs(a, b):
        return callee.reads if callee is not None else set(a.args) | set(b.args)

    def agree(a, b):
        n = 0
        for r in regs(a, b):
            sa = so.sig(a.args[r] if r in a.args else a.regs.get(r))
            n += sa is not None and sa == sg.sig(b.args[r] if r in b.args else b.regs.get(r))
        return n

    if len(xs) == len(ys) and all(agree(a, b) == len(regs(a, b)) for a, b in zip(xs, ys)):
        return [(k, a, b) for k, (a, b) in enumerate(zip(xs, ys))]
    left, rest, out = list(range(len(xs))), list(range(len(ys))), []
    scores = {(i, j): agree(xs[i], ys[j]) for i in left for j in rest}
    while left and rest:
        i, j = max(((i, j) for i in left for j in rest),
                   key=lambda p: (scores[p], -abs(p[0] - p[1]), -p[0]))
        out.append((i, xs[i], ys[j]))
        left.remove(i)
        rest.remove(j)
    return sorted(out, key=lambda t: t[0])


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
    known = mipsfn.KnownFindings("behav", complete=not (args.unit or args.function), linked=not args.object)
    amap = argmap.load(ctx)
    for uname, name, p, mine, orig in mipsfn.iter_gate_functions(report, args.unit, args.function, counts,
                                                                    mipsfn.object_arg(args)):
        try:
            ctx.pair_locals(mine, orig)
            verdict, items = compare(mipsfn.analyze(mine, ctx), mipsfn.analyze(orig, ctx), ctx=ctx, amap=amap)
        except Exception as e:  # one bad function must not hide the rest
            verdict, items = "HIT", [("HIT", f"analysis failed: {type(e).__name__}: {e}")]
        verdict, tag = known.judge(verdict, "HIT", f"{uname}:{name}", items, mipsfn.code_key(mine), mipsfn.code_of(mine))
        counts[verdict] += 1
        pc = f" {p:.1f}%" if p is not None else ""
        line = mipsfn.gate_line(f"{uname} {name}{pc}", verdict, tag, items, "HIT", args.no_detail)
        if line is not None:
            print(line)
    for line in known.finish():
        print(line)
    checked = counts["OK"] + counts["SOFT"] + counts["HIT"] + counts["KNOWN"]
    print(f"behav_check: {checked} checked, OK {counts['OK']}, SOFT {counts['SOFT']}, "
          f"HIT {counts['HIT']}, KNOWN {counts['KNOWN']}, LINKED {counts['LINKED']}; {counts['exact']} exact, "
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
# Callee-reads map. Callees shared by the cases: reads2 reads a0 and a1; reads1 reads a0 only;
# fwd forwards a1 by a tail call; slot sets a1 in the slot before calling reads2; indirect calls
# through a0 with a1 untouched; pf is a varargs prologue; gives returns v0 to a caller that reads
# it; hands returns it through a tail call.
ARG_CALLEES = """
.set noreorder
.set noat
.text
.globl reads2
.type reads2, @function
reads2:
    lw    $v0, 0($a0)
    jr    $ra
    sw    $a1, 4($a0)
.size reads2, .-reads2
.globl reads1
.type reads1, @function
reads1:
    move  $a1, $a0
    lw    $a2, 0($a1)
    jr    $ra
    sw    $a2, 4($a1)
.size reads1, .-reads1
.globl fwd
.type fwd, @function
fwd:
    lw    $v0, 0($a0)
    j     reads2
    nop
.size fwd, .-fwd
.globl reads5
.type reads5, @function
reads5:
    jr    $ra
    sw    $t1, 0($a0)
.size reads5, .-reads5
.globl slot
.type slot, @function
slot:
    addiu $sp, $sp, -16
    sd    $ra, 0($sp)
    jal   reads2
    li    $a1, 3
    ld    $ra, 0($sp)
    jr    $ra
    addiu $sp, $sp, 16
.size slot, .-slot
.globl tailslot
.type tailslot, @function
tailslot:
    j     reads2
    li    $a1, 3
.size tailslot, .-tailslot
.globl indirect
.type indirect, @function
indirect:
    lw    $t9, 0($a0)
    jr    $t9
    nop
.size indirect, .-indirect
.globl pf
.type pf, @function
pf:
    addiu $sp, $sp, -64
    sd    $a1, 8($sp)
    sd    $a2, 16($sp)
    sd    $a3, 24($sp)
    sd    $t0, 32($sp)
    sd    $t1, 40($sp)
    sd    $t2, 48($sp)
    sd    $t3, 56($sp)
    lw    $v0, 0($a0)
    jr    $ra
    addiu $sp, $sp, 64
.size pf, .-pf
.globl callspf
.type callspf, @function
callspf:
    addiu $sp, $sp, -16
    sd    $ra, 0($sp)
    jal   pf
    move  $a0, $zero
    ld    $ra, 0($sp)
    jr    $ra
    addiu $sp, $sp, 16
.size callspf, .-callspf
.globl gives
.type gives, @function
gives:
    jr    $ra
    lw    $v0, 0($a0)
.size gives, .-gives
.globl hands
.type hands, @function
hands:
    j     gives
    nop
.size hands, .-hands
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
    jal   hands
    nop
    jal   novalue
    sw    $v0, 8($sp)
    ld    $ra, 0($sp)
    jr    $ra
    addiu $sp, $sp, 16
.size reader, .-reader
"""

# (function, reads, maybe, varargs, v0 status)
ARG_MAP_CASES = [
    ("reads2", {"a0", "a1"}, set(), False, "void"),
    ("reads1", {"a0"}, set(), False, "unknown"),
    ("fwd", {"a0", "a1"}, set(), False, "unknown"),
    ("slot", {"a0"}, set(), False, "unknown"),        # the delay slot sets a1 before the callee
    ("tailslot", {"a0"}, set(), False, "unknown"),    # the same in a tail call's slot
    ("callspf", set(), set(), False, "unknown"),      # a varargs prologue's saves are not reads
    ("gives", {"a0"}, set(), False, "yes"),           # through hands' tail call to reader
    ("hands", {"a0"}, set(), False, "yes"),
    ("novalue", {"a0"}, set(), False, "void"),
]


def _call(callee, setup="", slot="nop", after=""):
    return f"""
    addiu $sp, $sp, -16
    sd    $ra, 0($sp)
    {setup}
    jal   {callee}
    {slot}
    {after}
    ld    $ra, 0($sp)
    jr    $ra
    addiu $sp, $sp, 16
"""


ARG_MERGE = """
    beqz  $a0, 1f
    li    $a1, 1
    li    $a1, 2
1:
"""
ARG_CASES = [
    ("a missing argument the callee reads", _call("reads2", "lw $a1, 4($a0)"), _call("reads2"),
     "HIT", "argument a1"),
    ("a missing argument after an earlier call",
     _call("reads1", after="li $a0, 7\n li $a1, 5\n jal reads2\n nop"), _call("reads1", after="li $a0, 7\n jal reads2\n nop"),
     "HIT", "only the original sets it"),
    ("a t1 (a5) argument missing in ours", _call("reads5", "li $t1, 1"), _call("reads5"), "HIT", "argument a5"),
    ("a t1 (a5) argument only in ours", _call("reads5"), _call("reads5", "li $t1, 1"), "HIT", "argument a5"),
    ("a clobbered argument: the original passes its own a1, ours overwrites it with a lost value",
     _call("reads2"), _call("reads2", ARG_MERGE), "HIT", "only ours sets it"),
    ("a wrong value in a register the callee reads", _call("reads2", "li $a1, 1"), _call("reads2", "li $a1, 2"),
     "HIT", "argument a1"),
    ("an unread register differs on both sides", _call("reads1", "li $a1, 1"), _call("reads1", "li $a1, 2"),
     "OK", ""),
    ("an unread register set by the original only", _call("reads1", "lw $a2, 4($a0)"), _call("reads1"), "OK", ""),
    ("a0-a3 leftover of ours at an unread register", _call("reads1"), _call("reads1", "lw $a1, 4($a0)"), "OK", ""),
    ("the delay slot sets the read register", _call("reads2", slot="li $a1, 1"), _call("reads2", slot="li $a1, 2"),
     "HIT", "argument a1"),
    ("a register set only before the slot overwrites it", _call("reads2", "li $a1, 2", "li $a1, 1"),
     _call("reads2", "li $a1, 1"), "OK", ""),
    ("a callee that sets a1 in its own delay slot", _call("slot", "li $a1, 1"), _call("slot", "li $a1, 2"), "OK", ""),
    ("a register forwarded by a tail call", _call("fwd", "li $a1, 1"), _call("fwd"), "HIT", "argument a1"),
    ("a varargs callee keeps the old rule", _call("pf", "li $a1, 1"), _call("pf", "li $a1, 2"), "HIT", "argument a1"),
    ("only an indirect call could read it, one side sets it", _call("indirect", "li $a1, 1"), _call("indirect"),
     "SOFT", "only an indirect call"),
    ("only an indirect call could read it, both sides set it", _call("indirect", "li $a1, 1"), _call("indirect", "li $a1, 2"),
     "HIT", "argument a1"),
    ("an unknown callee keeps the old rule", _call("elsewhere", "li $a1, 1"), _call("elsewhere", "li $a1, 2"),
     "HIT", "argument a1"),
    ("one stack address spelled from two bases", _call("reads1", "addu $v0, $sp, $a1\n addiu $a0, $v0, 0x21"),
     _call("reads1", "addiu $v0, $sp, 0x20\n addu $v0, $v0, $a1\n addiu $a0, $v0, 1"), "OK", ""),
    ("two calls in another order pair by their arguments",
     _call("reads2", "li $a0, 7\n li $a1, 1", after="li $a0, 7\n jal reads2\n li $a1, 2"),
     _call("reads2", "li $a0, 7\n li $a1, 2", after="li $a0, 7\n jal reads2\n li $a1, 1"), "OK", ""),
    ("a call missing on one side does not shift the pairing",
     _call("reads2", "li $a0, 7\n li $a1, 1",
           after="li $a0, 7\n jal reads2\n li $a1, 2\n li $a0, 7\n jal reads2\n li $a1, 3"),
     _call("reads2", "li $a0, 7\n li $a1, 1", after="li $a0, 7\n jal reads2\n li $a1, 3"), "OK", ""),
]
ARG_RET_CASES = [
    # a function whose callers read v0, or whom none does: the name decides
    ("a returned value a caller reads", "gives", "lw $v0, 0($a0)", "lw $v1, 0($a0)", "HIT", "a caller reads it"),
    ("v0 no caller reads", "novalue", "lw $v0, 0($a0)", "lw $v1, 0($a0)", "OK", ""),
]


def _arg_selftest(kit):
    """Failures of the callee-reads cases, printed as the other cases are."""
    failed = total = 0
    obj = kit.assemble(ARG_CALLEES, wrap=False)
    funcs = mipsfn.load_functions(obj, "orig")
    amap = argmap.ArgMap(argmap.from_functions(funcs), None)
    for name, reads, maybe, varargs, ret in ARG_MAP_CASES:
        c = amap.lookup(name)
        total += 1
        got = (set(c.reads), set(c.maybe), c.varargs, c.returns("v0"))
        ok = got == (reads, maybe, varargs, ret)
        failed += not ok
        print(f"selftest {'ok  ' if ok else 'FAIL'} map {name}: reads {sorted(c.reads)}, v0 {c.returns('v0')}"
              + ("" if ok else f" [wanted {sorted(reads)}, {ret}; got {got}]"))
    c = amap.lookup("indirect")
    total += 1
    ok = set(c.reads) == {"a0"} and "a1" in c.maybe
    failed += not ok
    print(f"selftest {'ok  ' if ok else 'FAIL'} map indirect: reads {sorted(c.reads)}, maybe has a1 {'a1' in c.maybe}")
    c = amap.lookup("pf")
    total += 1
    ok = c.varargs
    failed += not ok
    print(f"selftest {'ok  ' if ok else 'FAIL'} map pf: varargs {c.varargs}")

    def check(name, ref, new, want, words, m):
        ref_f, new_f = kit.func(kit.assemble(ref), "orig"), kit.func(kit.assemble(new), "ours")
        fr = mipsfn.analyze(ref_f, kit.ctx)
        same = compare(fr, fr, ctx=kit.ctx, amap=m)[0]
        verdict, items = compare(mipsfn.analyze(new_f, kit.ctx), fr, ctx=kit.ctx, amap=m)
        text = "; ".join(t for _, t in items)
        ok = verdict == want and words in text and same == "OK"
        print(f"selftest {'ok  ' if ok else 'FAIL'} {name}: {verdict}" + (f" ({text})" if text else "")
              + ("" if ok else f" [wanted {want} with '{words}'; self-compare {same}]"))
        return not ok

    for name, ref, new, want, words in ARG_CASES:
        total += 1
        failed += check(name, ref, new, want, words, amap)
    for name, who, ref, new, want, words in ARG_RET_CASES:
        total += 1
        # the function under test takes the map entry of `who`
        m = argmap.ArgMap({}, None)
        m.by_name["t"] = amap.lookup(who)
        failed += check(name, f"{ref}\n jr $ra\n nop\n", f"{new}\n jr $ra\n nop\n", want, words, m)
    return failed, total


def _frame(body, size=32):
    return f"""
    addiu $sp, $sp, -{size}
    sd    $ra, 0($sp)
    sd    $s0, 8($sp)
    {body}
    ld    $s0, 8($sp)
    ld    $ra, 0($sp)
    jr    $ra
    addiu $sp, $sp, {size}
"""


def _local(first, second, slots=(16, 20), size=32):
    """Two words stored to a local whose address goes to a call."""
    return _frame(f"""li    $v0, {first}
    sw    $v0, {slots[0]}($sp)
    li    $v1, {second}
    sw    $v1, {slots[1]}($sp)
    jal   fa
    addiu $a0, $sp, {slots[0]}""", size)


def _scalars(first, second, back=(16, 20)):
    """Two words stored and read back, no address taken."""
    return _frame(f"""sw    {first}, 16($sp)
    sw    {second}, 20($sp)
    jal   fa
    nop
    lw    $v0, {back[0]}($sp)
    lw    $v1, {back[1]}($sp)""")


_LOOP = """
    move  $v0, $zero
1:  lw    $v1, 0($a0)
    addiu $a0, $a0, 4
    addiu $a1, $a1, -1
    bnez  $a1, 1b
    {} $v0, $v0, $v1
    jr    $ra
    nop
"""
# (name, original, ours, verdict, words): stack locals, operations, order against calls
GAP_CASES = [
    ("stack local: wrong constant", _local(1, 2), _local(1, 3), "HIT", "stack local sp-0xc:w: wrong constant"),
    ("stack local: two constants swapped", _local(1, 2), _local(2, 1), "HIT", "stack local sp-0x10:w: wrong constant"),
    ("stack local: same values through other registers", _local(1, 2),
     _local(1, 2).replace("$v1", "$v0"), "OK", ""),
    ("stack local: wrong argument",
     _frame("sw $a1, 16($sp)\n jal fa\n addiu $a0, $sp, 16"),
     _frame("sw $a2, 16($sp)\n jal fa\n addiu $a0, $sp, 16"), "HIT", "wrong argument"),
    ("stack local: an outgoing argument, never read back, swapped",
     _frame("sw $a0, 16($sp)\n sw $a1, 20($sp)\n jal fa\n nop"),
     _frame("sw $a1, 16($sp)\n sw $a0, 20($sp)\n jal fa\n nop"), "HIT", "wrong argument"),
    ("stack local: two scalars read back in another slot order", _scalars("$a0", "$a1"), _scalars("$a1", "$a0", (20, 16)),
     "SOFT", "another slot order"),
    ("stack local: register saves in another order are not compared", _frame("nop"),
     _frame("nop").replace("$s0", "$s1"), "OK", ""),
    ("stack local: a constant against the same float converted",
     _frame("li $v0, 0x80\n sb $v0, 16($sp)\n jal fa\n addiu $a0, $sp, 16"),
     _frame("lui $v0, 0x4300\n mtc1 $v0, $f0\n .word 0x46000024\n mfc1 $v0, $f0\n sb $v0, 16($sp)\n jal fa\n addiu $a0, $sp, 16"),
     "OK", ""),
    ("stack local: a constant against another float converted",
     _frame("li $v0, 0x80\n sb $v0, 16($sp)\n jal fa\n addiu $a0, $sp, 16"),
     _frame("lui $v0, 0x4310\n mtc1 $v0, $f0\n .word 0x46000024\n mfc1 $v0, $f0\n sb $v0, 16($sp)\n jal fa\n addiu $a0, $sp, 16"),
     "HIT", "stack local"),
    ("stack, another frame: a constant replaced", _local(1, 2), _local(1, 3, (32, 36), 48), "HIT", "stack stores of width w"),
    ("stack, another frame: the same constants", _local(1, 2), _local(2, 1, (32, 36), 48), "OK", ""),
    ("stack, another frame: a spill on one side only", _frame("sw $a0, 16($sp)\n jal fa\n nop"),
     _frame("sw $a0, 32($sp)\n sw $a1, 36($sp)\n jal fa\n nop", 48), "SOFT", "stack stores of width w"),
    ("operation: subu for addu in a loop", _LOOP.format("addu"), _LOOP.format("subu"), "HIT", "only ours uses sub"),
    ("operation: the same subu", _LOOP.format("subu"), _LOOP.format("subu").replace("$v1", "$t0"), "OK", ""),
    ("operation: a negation is no subtraction",
     "subu $v0, $zero, $a0\n jr $ra\n sw $v0, 0($a1)\n", "nor $v0, $zero, $a0\n addiu $v0, $v0, 1\n jr $ra\n sw $v0, 0($a1)\n",
     "OK", ""),
    ("operation: div.s for mul.s",
     "mul.s $f0, $f12, $f13\n jr $ra\n swc1 $f0, 0($a0)\n", "div.s $f0, $f12, $f13\n jr $ra\n swc1 $f0, 0($a0)\n",
     "HIT", "only ours uses div.s"),
    ("order: a store moved across a call",
     _frame("move $s0, $a0\n li $v0, 1\n sw $v0, 0($s0)\n jal fa\n nop"),
     _frame("move $s0, $a0\n jal fa\n nop\n li $v0, 1\n sw $v0, 0($s0)"), "SOFT", "store to a0:w after fa in ours"),
    ("order: a store in the call's delay slot is before the call",
     _frame("move $s0, $a0\n li $v0, 1\n sw $v0, 0($s0)\n jal fa\n nop"),
     _frame("move $s0, $a0\n li $v0, 1\n jal fa\n sw $v0, 0($s0)"), "OK", ""),
    ("order: a load moved across a call",
     _frame("move $s0, $a0\n lw $s1, 4($s0)\n jal fa\n nop\n sw $s1, 8($s0)"),
     _frame("move $s0, $a0\n jal fa\n nop\n lw $s1, 4($s0)\n sw $s1, 8($s0)"), "SOFT", "load from a0+0x4:w after fa in ours"),
]


def _unit_selftest():
    """Failures of the small rules no pair of functions shows without game data."""
    class Stub:
        def local_is_image(self, func, key, n, addr):
            return func == "same"

    ctx = Stub()
    local = lambda func: (0, "q", None, ("a",), (ctx, func, ("local", ".data", 0), 16))
    label = (0, "q", None, ("b",), (ctx, None, ("abs", 0x400000), 16))
    label2 = (0, "q", None, ("c",), (ctx, None, ("abs", 0x400010), 16))
    load = lambda width: ("load", ("arg", "a0"), 0, width, True)
    cases = [
        ("a local template with the image's bytes is the original's label", _same_stored(local("same"), label), True),
        ("a local template with other bytes is not", _same_stored(local("other"), label), False),
        ("two labels stay two values, whatever their bytes", _same_stored(label2, label), False),
        ("a byte store of lhu is a byte store of lbu", _kept(load("h"), "b") == _kept(load("b"), "b"), True),
        ("a word store of lw stays a word", _kept(load("w"), "w")[2][0] == load("w"), True),
    ]
    failed = 0
    for name, got, want in cases:
        ok = got == want
        failed += not ok
        print(f"selftest {'ok  ' if ok else 'FAIL'} {name}: {got}")
    return failed, len(cases)


def _op_selftest(kit):
    """The fused forms count as their parts."""
    fused = "mula.s $f12, $f13\n madda.s $f14, $f15\n madd.s $f0, $f16, $f17\n jr $ra\n nop\n"
    plain = "mul.s $f0, $f12, $f13\n add.s $f0, $f0, $f14\n jr $ra\n nop\n"
    got, want = op_classes(kit.func(kit.assemble(fused), "ours")), op_classes(kit.func(kit.assemble(plain), "orig"))
    ok = got == want == {"mul.s", "add.s"}
    print(f"selftest {'ok  ' if ok else 'FAIL'} fused multiply-adds count as mul.s and add.s: {sorted(got)}, {sorted(want)}")
    failed = 0 if ok else 1
    tail = "\n slti $v0, $v1, {}\n jr $ra\n nop\n"
    count = "subu $v1, $a1, $a0\n addiu $v1, $v1, 15\n sra $v1, $v1, 4"
    for name, src, classes in (
            ("an unrolled pointer loop's trip count is no subtraction", count + tail.format(9), set()),
            ("one of bytes, not scaled", "subu $v1, $a1, $a0" + tail.format(9), set()),
            ("another test of a difference is", count + tail.format(5), {"sub"})):
        got = op_classes(kit.func(kit.assemble(src), "ours"))
        ok = got == classes
        failed += not ok
        print(f"selftest {'ok  ' if ok else 'FAIL'} {name}: {sorted(got)}")
    return failed, 4


def _loop(body, setup="", step="addiu $s1, $s1, 1\n slt $at, $s1, $a2\n bnez $at, 1b\n nop\n"):
    return f"daddu $s1, $zero, $zero\n {setup}\n1:\n {body}\n {step}\n jr $ra\n nop\n"


def _index_loop(u=0, v=4, dst="$a0", src="$a1", size=4):
    """x[i].a = p[i].u; x[i].b = p[i].v, by a scaled index."""
    return _loop(f"sll $t0, $s1, {size}\n addu $t1, {src}, $t0\n lw $t2, {u}($t1)\n lw $t3, {v}($t1)\n"
                 f" addu $t4, {dst}, $t0\n sw $t2, 0($t4)\n sw $t3, 4($t4)")


def _pointer_loop(u=0, v=4, dst="$a0", src="$a1", size=16):
    """The same over two walked pointers."""
    return _loop(f"lw $t2, {u}($t1)\n lw $t3, {v}($t1)\n sw $t2, 0($t4)\n sw $t3, 4($t4)\n"
                 f" addiu $t1, $t1, {size}\n addiu $t4, $t4, {size}",
                 f"daddu $t1, {src}, $zero\n daddu $t4, {dst}, $zero")


def _offset_loop():
    """Known difference 3: a byte offset added in the loop."""
    return _loop("addu $t1, $a1, $t0\n lw $t2, 0($t1)\n lw $t3, 4($t1)\n addu $t4, $a0, $t0\n"
                 " sw $t2, 0($t4)\n sw $t3, 4($t4)\n addiu $t0, $t0, 16", "daddu $t0, $zero, $zero")


def _unrolled_loop(second=16):
    """Known difference 16: two copies per trip and a loop for the rest."""
    return f"""daddu $t6, $zero, $zero
    daddu $t1, $a1, $zero
    daddu $t4, $a0, $zero
    addiu $t5, $a2, -2
1:  lw $t2, 0($t1)
    lw $t3, 4($t1)
    sw $t2, 0($t4)
    sw $t3, 4($t4)
    lw $t2, {second}($t1)
    lw $t3, 20($t1)
    sw $t2, 16($t4)
    sw $t3, 20($t4)
    addiu $t1, $t1, 32
    addiu $t4, $t4, 32
    addiu $t6, $t6, 2
    slt $at, $t6, $t5
    bnez $at, 1b
    nop
    slt $at, $t6, $a2
    beqz $at, 3f
    nop
2:  lw $t2, 0($t1)
    lw $t3, 4($t1)
    sw $t2, 0($t4)
    sw $t3, 4($t4)
    addiu $t1, $t1, 16
    addiu $t4, $t4, 16
    addiu $t6, $t6, 1
    slt $at, $t6, $a2
    bnez $at, 2b
    nop
3:  jr $ra
    nop
"""


def _sum_loop(op="addu", src="$a0"):
    return _loop(f"sll $t0, $s1, 4\n addu $t1, {src}, $t0\n lw $t2, 4($t1)\n {op} $t3, $t3, $t2",
                 "daddu $t3, $zero, $zero",
                 "addiu $s1, $s1, 1\n slt $at, $s1, $a2\n bnez $at, 1b\n nop\n daddu $v0, $t3, $zero")


def _call_loop(first=0, second=4):
    return _loop(f"sll $t0, $s1, 4\n addu $t1, $s0, $t0\n lw $a0, {first}($t1)\n jal callee\n"
                 f" lw $a1, {second}($t1)", "daddu $s0, $a1, $zero",
                 "addiu $s1, $s1, 1\n slti $at, $s1, 8\n bnez $at, 1b\n nop")


def _float_loop(op="mul.s"):
    return _loop(f"sll $t0, $s1, 2\n addu $t1, $a1, $t0\n lwc1 $f0, 0($t1)\n {op} $f0, $f0, $f12\n"
                 " addu $t4, $a0, $t0\n swc1 $f0, 0($t4)")


def _bound_loop(reg="$a2"):
    return _loop("sll $t0, $s1, 2\n addu $t1, $a0, $t0\n sw $zero, 0($t1)",
                 step=f"addiu $s1, $s1, 1\n slt $at, $s1, {reg}\n bnez $at, 1b\n nop")


def _list_loop(field=0):
    """A value a loop changes in no linear way: p = p->next."""
    return f"""daddu $t1, $a0, $zero
1:  lw $t1, {field}($t1)
    sw $zero, 8($t1)
    bnez $t1, 1b
    nop
    jr $ra
    nop
"""


LOOP_CASES = [
    # the audit's probes: wrong code against the loop it should be, and correct forms of that loop
    ("loop: fields swapped, index form", _index_loop(), _index_loop(4, 0), "HIT", "wrong field"),
    ("loop: fields swapped, pointer form", _pointer_loop(), _pointer_loop(4, 0), "HIT", "wrong field"),
    ("loop: fields swapped, index against pointer", _index_loop(), _pointer_loop(4, 0), "HIT", "wrong field"),
    ("loop: a pointer walk is the index loop", _index_loop(), _pointer_loop(), "OK", ""),
    ("loop: a byte offset is the index loop (known difference 3)", _index_loop(), _offset_loop(), "OK", ""),
    ("loop: the same, a pointer walk", _pointer_loop(), _offset_loop(), "OK", ""),
    ("loop: unrolled by 2 is the plain loop (known difference 16)", _index_loop(), _unrolled_loop(), "OK", ""),
    ("loop: an unrolled copy with the wrong field", _index_loop(), _unrolled_loop(20), "HIT", "later trip's copy"),
    ("loop: store through the wrong base, index form", _index_loop(), _index_loop(dst="$a2"), "HIT", "stores"),
    ("loop: store through the wrong base, pointer form", _pointer_loop(), _pointer_loop(dst="$a3"), "HIT", "stores"),
    ("loop: load from the wrong base, index form", _index_loop(), _index_loop(src="$a3"), "HIT", "wrong field"),
    ("loop: load from the wrong base, pointer form", _pointer_loop(), _pointer_loop(src="$a3"), "HIT", "wrong field"),
    ("loop: another element size", _index_loop(), _pointer_loop(size=12), "HIT", "element size"),
    ("loop: an element size that divides is an unroll's", _index_loop(), _pointer_loop(size=32), "OK", ""),
    ("loop: arguments swapped", _call_loop(), _call_loop(4, 0), "HIT", "wrong field"),
    ("loop: arguments as they were", _call_loop(), _call_loop(), "OK", ""),
    ("loop: / k for * k", _float_loop(), _float_loop("div.s"), "HIT", "div.s"),
    ("loop: sum -= for +=", _sum_loop(), _sum_loop("subu"), "HIT", ""),
    ("loop: sum over the wrong base", _sum_loop(), _sum_loop(src="$a1"), "HIT", ""),
    ("loop: sum as it was", _sum_loop(), _sum_loop(), "OK", ""),
    ("loop: another bound", _bound_loop(), _bound_loop("$a3"), "HIT", "wrong argument"),
    ("loop: a list walk by another field", _list_loop(), _list_loop(4), "HIT", "merge"),
    ("loop: a list walk as it was", _list_loop(), _list_loop(), "OK", ""),
]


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
                [(n, a, b, v, w, kit.assemble, kit.ctx) for n, a, b, v, w in ASM_CASES + GAP_CASES + LOOP_CASES] + \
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
        arg_failed, arg_total = _arg_selftest(kit)
        op_failed, op_total = _op_selftest(kit)
    unit_failed, unit_total = _unit_selftest()
    failed += arg_failed + op_failed + unit_failed
    total = len(cases) + arg_total + op_total + unit_total
    print(f"selftest: {total - failed}/{total} passed")
    return 1 if failed else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--report", help="objdiff report (default: newest build/*/report.json)")
    ap.add_argument("--unit", help="only this unit (alchemy/alchemy_1027F0 or alchemy_1027F0)")
    ap.add_argument("--function", help="only this function")
    ap.add_argument("--object", help="read our function from this object (a trial linked object, tools/lane/trycheck.sh) instead of the objdiff base object; needs --unit and --function")
    ap.add_argument("--no-detail", action="store_true", help="HIT lines and the summary only")
    ap.add_argument("--selftest", action="store_true", help="run the built-in cases")
    args = ap.parse_args()
    sys.exit(selftest() if args.selftest else run(args))


if __name__ == "__main__":
    main()
