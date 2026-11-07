#!/usr/bin/env python3
"""Callee-reads map: which argument registers each original function reads, and which return
values its callers read. behav_check and defuse_check compare exactly these registers.

    python tools/argmap.py [--rebuild] [NAME ...]    print the map's size, or NAME's entries

Built from the original's objects (build/expected/**.o, and build/asm/**.o for what stays
assembly: the Sony block, the runtime) and cached in build/argmap.json, keyed by a hash of
those objects and of this file. Both are derived from the owner's binary and stay under
build/, out of git.

The analysis is backward liveness over each function's blocks, to a fixpoint over the call
graph, on the 16 argument registers (a0-a7, f12-f19) and the two return registers (v0, f0):

- A branch's or a call's delay slot runs before the callee's reads, so `jal f; move a1, s0`
  does not make the caller read a1. A likely branch's slot runs on the taken edge only.
- A call reads what its callee reads, then defines every caller-saved register.
- A tail call (`j` out of the function) reads what its target reads; v0 stays live through it.
- A call or tail jump with no known callee (`jalr`, `jr` through a register, a `syscall`, a
  name no object defines) could read anything still holding the caller's value. Those
  registers are `maybe`, never `reads`. `maybe` passes up through tail calls only: f13-f19
  and a4-a7 are hardly ever written, so through ordinary calls it would soon cover most of
  the game (5,409 functions) and say nothing.

An entry has `reads`, `maybe`, `varargs` (the entry block saves all of a4-a7 to the stack: the
printf family) and `returns`, per return register: "yes" (a direct caller reads it after the
call, or returns it to one that does), "void" (direct callers exist, none reads it, the address
is not taken) or "unknown" (no direct caller, or the address is taken).
"""
import argparse
import hashlib
import json
import os
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import mipsfn  # noqa: E402

CACHE = mipsfn.ROOT / "build" / "argmap.json"
HILO_DEF = {"mult", "multu", "div", "divu", "mult1", "multu1", "div1", "divu1", "madd",
            "maddu", "madd1", "maddu1", "mthi", "mtlo", "mthi1", "mtlo1", "dmult", "dmultu",
            "ddiv", "ddivu"}
HILO_USE = {"mfhi", "mflo", "mfhi1", "mflo1", "madd", "maddu", "madd1", "maddu1"}
ACC_DEF = {"adda.s", "suba.s", "mula.s", "madda.s", "msuba.s"}
ACC_USE = {"madd.s", "msub.s", "madda.s", "msuba.s"}


def _reg(r, kind):
    if r is None:
        return None
    if kind == "g":
        return None if r.value == 0 else ("g", r.value)
    return ("f", r.value)


def uses_defs(x):
    """(uses [(role, reg)], defs [reg], stack) for one instruction; stack is
    ("load"|"store", offset) for an access through $sp. Calls and returns are handled by
    the walker."""
    name = x.getOpcodeName()
    uses, defs = [], []
    is_fpu_mem = x.uniqueId.name in ("cpu_lwc1", "cpu_swc1", "cpu_ldc1", "cpu_sdc1")
    for field, kind, rd_, wr_ in (("rs", "g", "readsRs", "modifiesRs"), ("rt", "g", "readsRt", "modifiesRt"),
                                  ("rd", "g", "readsRd", "modifiesRd"), ("fs", "f", "readsFs", "modifiesFs"),
                                  ("ft", "f", "readsFt", "modifiesFt"), ("fd", "f", "readsFd", "modifiesFd")):
        if is_fpu_mem and field == "rt":
            continue
        try:
            reads, writes = getattr(x, rd_)(), getattr(x, wr_)()
        except AttributeError:
            continue
        if not reads and not writes:
            continue
        r = _reg(mipsfn._r(x, field), kind)
        if r is None:
            continue
        if reads:
            uses.append((field, r))
        if writes:
            defs.append(r)
    if is_fpu_mem:
        ft = _reg(mipsfn._r(x, "ft"), "f")
        if x.doesStore():
            uses.append(("ft", ft))
        else:
            defs.append(ft)
    if name in ("movz", "movn") and not any(f == "rd" for f, _ in uses):
        rd = _reg(mipsfn._r(x, "rd"), "g")
        if rd is not None:
            uses.append(("rd", rd))
    if name in HILO_USE:
        uses += [("hi", "hi"), ("lo", "lo")]
    if name in HILO_DEF:
        defs += ["hi", "lo"]
    if name.startswith("c.") and name[-2:] in (".s", ".d"):
        defs.append("fcc")
    if name in ("bc1t", "bc1f", "bc1tl", "bc1fl"):
        uses.append(("fcc", "fcc"))
    if name in ACC_USE:
        uses.append(("acc", "acc"))
    if name in ACC_DEF:
        defs.append("acc")
    stack = None
    if (x.doesLoad() or x.doesStore()) and mipsfn._r(x, "rs") is not None and mipsfn._r(x, "rs").value == 29:
        stack = ("load" if x.doesLoad() else "store", mipsfn._sx16(x.getRaw() & 0xFFFF))
    return uses, defs, stack


# ---------------------------------------------------------------- registers as bits

BIT = {("g", r): 1 << k for k, r in enumerate(mipsfn.ARG_GPR)}
BIT.update({("f", r): 1 << (8 + k) for k, r in enumerate(mipsfn.ARG_FPR)})
ARGS = 0xFFFF
VARARGS = 0xF0  # a4-a7
V0, F0 = 1 << 16, 1 << 17
RETS = V0 | F0
BIT[("g", 2)], BIT[("f", 0)] = V0, F0
CLOBBER = ARGS | RETS
NAMES = [mipsfn.GPR_NAMES[r] for r in mipsfn.ARG_GPR] + [f"f{r}" for r in mipsfn.ARG_FPR]


def _names(mask):
    return frozenset(n for k, n in enumerate(NAMES) if mask >> k & 1)


def _masks(x):
    u, d = 0, 0
    uses, defs, _ = uses_defs(x)
    for _, r in uses:
        u |= BIT.get(r, 0)
    for r in defs:
        d |= BIT.get(r, 0)
    return u, d


# ---------------------------------------------------------------- one function

def _target_name(func, x, i):
    """The symbol a J-type call or tail jump names, or None."""
    for t, sym, add in func.relocs.get(i * 4, []):
        if t != mipsfn.R_MIPS_26:
            continue
        if sym.type == mipsfn.STT_SECTION:
            off = add if add is not None else (x.getRaw() & 0x3FFFFFF) << 2
            for s in func.elf.symbols:
                if s.shndx == sym.shndx and s.type == mipsfn.STT_FUNC and s.value == off:
                    return s.name
            return None
        return f"{sym.name}+{add:#x}" if add else sym.name
    return None


def varargs_saved(func):
    """The argument registers a varargs prologue saves to the stack, as a mask; 0 when the
    entry block does not save all of a4-a7. A caller reads only what is left of its callee's
    reads: printf "reading" a1-a7 and f12-f19 says nothing about what its callers pass."""
    ins = mipsfn.decode(func)
    saved = 0
    for x in ins[:40]:
        if x.isBranch() or x.isJump() or x.isFunctionCall():
            break
        if x.doesStore() and mipsfn._r(x, "rs") is not None and mipsfn._r(x, "rs").value == 29:
            uses = uses_defs(x)[0]
            for role, r in uses:
                if role != "rs":
                    saved |= BIT.get(r, 0) & ARGS
    return saved if saved & VARARGS == VARARGS else 0


def summarize(func):
    """{start: (ops, likely slot, successors, exits)} with ops in execution order: (use, def)
    pairs, compressed, and ("call", target or None). An exit is "ret", "open" or ("tail", t)."""
    ins = mipsfn.decode(func)
    blocks, targets = mipsfn._blocks(func, ins)
    n = len(ins)
    out = {}
    for s, (e, succ, br) in blocks.items():
        ops = []

        def add(u, d):
            if not u and not d:
                return
            if ops and ops[-1][0] != "call":
                pu, pd = ops[-1]
                ops[-1] = (pu | (u & ~pd), pd | d)
            else:
                ops.append((u, d))

        likely, exits = None, []
        i = s
        while i < e:
            x = ins[i]
            if x.isFunctionCall() and i != br:
                add(*_masks(x))
                if i + 1 < e:
                    add(*_masks(ins[i + 1]))
                ops.append(("call", _target_name(func, x, i) if x.isJType() else None))
                i += 2
                continue
            if i == br:
                add(*_masks(x))
                if x.isBranchLikely():
                    likely = _masks(ins[i + 1]) if i + 1 < e else None
                elif i + 1 < e:
                    add(*_masks(ins[i + 1]))
                if x.isReturn():
                    exits.append("ret")
                elif x.isBranch():
                    if i not in targets:
                        exits.append("open")  # a branch out of the function
                elif i not in targets:
                    if x.isJType():
                        t = _target_name(func, x, i)
                        exits.append(("tail", t) if t else "open")
                    elif not mipsfn._has_jump_table(func, None) and all(
                            all(y.isNop() for y in ins[t:blocks[t][0]]) for t in succ):
                        # jr through a register with no table and no case blocks (padding is
                        # an orphan block too): an indirect tail call
                        exits.append("open")
                i += 2
                continue
            if x.getOpcodeName() == "syscall":
                ops.append(("call", None))
            else:
                add(*_masks(x))
            i += 1
        if br is None and e >= n and not succ and not all(x.isNop() for x in ins[s:e]):
            exits.append("open")  # runs off the end into the next function
        out[s] = (ops, likely, list(succ), exits)
    return out


class Builder:
    """The fixpoint over summaries {name: blocks}."""

    def __init__(self, funcs, saved=None):
        self.funcs = funcs
        self.saved = saved or {}
        self.reads = {nm: 0 for nm in funcs}
        self.upper = {nm: 0 for nm in funcs}
        self.rets = {nm: 0 for nm in funcs}
        self.called = set()

    def _solve(self, name, blocks, table, tails, unknown, record):
        """Live-in at the entry; with record, what callers read of their callees' returns.
        table gives a call's reads, tails a tail call's."""
        order = sorted(blocks, reverse=True)
        live_in = {s: 0 for s in order}
        own = self.rets[name]
        pending = {}
        changed = True
        while changed:
            changed = False
            for s in order:
                ops, likely, succ, exits = blocks[s]
                live = 0
                for t in succ:
                    v = live_in.get(t, 0)
                    # a likely branch's slot runs only on the taken edge (the first successor)
                    if likely is not None and t == succ[0]:
                        v = (v & ~likely[1]) | likely[0]
                    live |= v
                for x in exits:
                    if x == "ret":
                        live |= own
                    elif x == "open":
                        live |= unknown
                    else:
                        r = tails.get(x[1])
                        if r is not None:
                            r &= ~self.saved.get(x[1], 0)
                        live |= (unknown if r is None else r) | own
                        if record and own and r is not None:
                            pending[x[1]] = pending.get(x[1], 0) | own
                for op in reversed(ops):
                    if op[0] == "call":
                        t = op[1]
                        r = table.get(t) if t is not None else None
                        if r is not None:
                            r &= ~self.saved.get(t, 0)
                        if record and r is not None and live & RETS:
                            pending[t] = pending.get(t, 0) | (live & RETS)
                        live = (live & ~CLOBBER) | (unknown if r is None else r)
                    else:
                        live = (live & ~op[1]) | op[0]
                if live != live_in[s]:
                    live_in[s] = live
                    changed = True
        return live_in.get(0, 0) & ARGS, pending

    def run(self):
        callers = {nm: set() for nm in self.funcs}
        for nm, blocks in self.funcs.items():
            for ops, _, _, exits in blocks.values():
                for op in ops:
                    if op[0] == "call" and op[1] in callers:
                        callers[op[1]].add(nm)
                        self.called.add(op[1])
                for x in exits:
                    if isinstance(x, tuple) and x[1] in callers:
                        callers[x[1]].add(nm)
                        self.called.add(x[1])
        work = set(self.funcs)
        while work:
            nm = work.pop()
            blocks = self.funcs[nm]
            r, pending = self._solve(nm, blocks, self.reads, self.reads, 0, True)
            u, _ = self._solve(nm, blocks, self.reads, self.upper, ARGS, False)
            if r != self.reads[nm] or u != self.upper[nm]:
                self.reads[nm], self.upper[nm] = r, u
                work |= callers[nm]
            for t, bits in pending.items():
                if self.rets[t] | bits != self.rets[t]:
                    self.rets[t] |= bits
                    work.add(t)
        return self


# ---------------------------------------------------------------- the map

class Callee:
    __slots__ = ("reads", "maybe", "varargs", "rets", "ret_known")

    def __init__(self, reads, upper, rets=0, ret_known=False, saved=0):
        self.reads, self.maybe = _names(reads), _names(upper & ~reads)
        self.varargs = bool(saved)
        self.rets, self.ret_known = rets, ret_known

    def returns(self, reg):
        """"yes", "void" or "unknown" for "v0" or "f0"."""
        if self.rets & (V0 if reg == "v0" else F0):
            return "yes"
        return "void" if self.ret_known else "unknown"


class ArgMap:
    """lookup(name) takes a raw symbol, a mangled name of ours, or the label Context.resolve
    gives (a call's target); None when no original object defines the function."""

    def __init__(self, entries, image=None):
        """entries: {name: [reads, upper, rets, ret_known, varargs_saved]}."""
        self.by_name = {nm: Callee(*v) for nm, v in entries.items()}
        self.image = image
        self.by_addr = {}
        for nm, c in self.by_name.items():
            a = self._addr(nm)
            if a is not None:
                self.by_addr.setdefault(a, c)

    def _addr(self, name):
        a = self.image.addr(name) if self.image is not None else None
        if a is None:
            m = mipsfn._SPLIT_NAME.match(name)
            a = int(m.group(1), 16) if m else None
        return a

    def lookup(self, name):
        c = self.by_name.get(name)
        if c is None:
            c = self.by_addr.get(self._addr(name))
        return c if c is not None else self.by_name.get(mipsfn.demangle_base(name))


def from_functions(funcs, taken=()):
    """Entries from {name: Func}, for the selftests and for build()."""
    saved = {nm: varargs_saved(f) for nm, f in funcs.items()}
    b = Builder({nm: summarize(f) for nm, f in funcs.items()}, saved).run()
    return {nm: [b.reads[nm], b.upper[nm], b.rets[nm], nm in b.called and nm not in taken, saved[nm]]
            for nm in funcs}


def _objects():
    """The original's objects: expected ones first, then assembly the units do not cover."""
    paths = []
    for u in mipsfn.load_units().values():
        tp = u.get("target_path")
        if tp and (mipsfn.ROOT / tp).exists():
            paths.append(mipsfn.ROOT / tp)
    asm = mipsfn.ROOT / "build" / "asm"
    if asm.exists():
        paths += sorted(p for p in asm.rglob("*.o") if p.is_file())
    return paths


def _key(paths):
    h = hashlib.sha1(Path(__file__).read_bytes())
    for p in sorted(paths, key=str):
        h.update(p.name.encode())
        h.update(p.read_bytes())
    return h.hexdigest()


def _taken(elfs):
    """Function names something other than a jal or j refers to: a %hi/%lo in code, a data
    word's relocation."""
    out = set()
    for elf in elfs:
        for idx, rels in elf.relocs.items():
            if not elf.sections[idx].flags & 2:  # .pdr and the like name every function
                continue
            for rl in rels.values():
                for t, sym, _ in rl:
                    if t != mipsfn.R_MIPS_26 and sym.type != mipsfn.STT_SECTION and sym.name:
                        out.add(sym.name)
    return out


def _data_words(funcs):
    """Names of functions whose address is a word in the linked image's data: tables moved
    to C data have no relocation in the objects read here. The image is byte-identical."""
    img = mipsfn.ROOT / "build" / "main.elf"
    if not img.exists():
        return set()
    elf = mipsfn.Elf(img)
    addrs = {}
    for nm in funcs:
        m = mipsfn._SPLIT_NAME.match(nm)
        if m:
            addrs[int(m.group(1), 16)] = nm
    for s in elf.symbols:
        if s.defined and s.type == mipsfn.STT_FUNC:
            addrs.setdefault(s.value, s.name)
    out = set()
    for sec in elf.sections:
        if sec.flags & 2 and not sec.flags & 4 and sec.type != mipsfn.SHT_NOBITS:
            d = sec.data[:len(sec.data) & ~3]
            for (w,) in struct.iter_unpack("<I", d):
                nm = addrs.get(w)
                if nm is not None:
                    out.add(nm)
                    out.add(mipsfn.demangle_base(nm))
    return out


def build():
    funcs, elfs = {}, []
    for p in _objects():
        try:
            fs = mipsfn.load_functions(p, "orig")
        except ValueError:
            continue
        if fs:
            elfs.append(next(iter(fs.values())).elf)
        for nm, f in fs.items():
            funcs.setdefault(nm, f)
    return from_functions(funcs, _taken(elfs) | _data_words(funcs))


def load(ctx=None, rebuild=False):
    """The map, from the cache when its key still holds."""
    paths = _objects()
    key = _key(paths)
    entries = None
    if CACHE.exists() and not rebuild:
        try:
            d = json.loads(CACHE.read_text())
            if d.get("key") == key:
                entries = d["funcs"]
        except (ValueError, KeyError):
            entries = None
    if entries is None:
        entries = build()
        tmp = CACHE.with_name(f"{CACHE.name}.{os.getpid()}")
        tmp.write_text(json.dumps({"key": key, "funcs": entries}))
        tmp.replace(CACHE)
    return ArgMap(entries, ctx.image if ctx is not None else None)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--rebuild", action="store_true", help="ignore the cache")
    ap.add_argument("names", nargs="*", help="print these functions' entries")
    args = ap.parse_args()
    m = load(mipsfn.Context(), args.rebuild)
    by = m.by_name.values()
    print(f"argmap: {len(m.by_name)} functions, {sum(c.varargs for c in by)} varargs, "
          f"{sum(bool(c.maybe) for c in by)} with maybe-registers, {sum(bool(c.rets) for c in by)} returning")
    for nm in args.names:
        c = m.lookup(nm)
        print(nm, "no entry" if c is None else
              f"reads {sorted(c.reads)} maybe {sorted(c.maybe)} varargs {c.varargs} "
              f"v0 {c.returns('v0')} f0 {c.returns('f0')}")


if __name__ == "__main__":
    main()
