#!/usr/bin/env python3
"""Find the closest matched functions to a function still linked from assembly ("near twins").

    python tools/similar.py FUNC [-n 5] [--window] [--min-window 6]
    python tools/similar.py --index [--out FILE] [-n 3] [--region game]

tools/twins.py finds identical bodies only; this ranks every matched function of the same
region (game, alchemy, ...) by how alike its instructions are, so a lane can start from a
sibling's C. Matched means the function is in a C unit and that unit's C file does not link it
from assembly (no INCLUDE_ASM, bare or guarded under #ifdef NON_MATCHING; tools/guarded.py).

Normalisation, per instruction: the opcode is kept; registers become classes (A argument,
S saved, T temporary including $v0/$v1/$at, F float, sp, zero, ra, gp); immediates up to 0x400
and field offsets are kept, larger constants become IMM; %hi/%lo/%gp_rel operands, $sp
offsets, the frame size and branch targets are masked; a jal keeps its callee's name.
Callees and the globals named by %hi/%lo/%gp_rel are also collected as sets.

Score (0-100): 80 * difflib's ratio over the normalised lines (it tolerates inserted or
deleted blocks) + 20 * the Jaccard overlap of the callee/global sets; when neither side names
a symbol, 100 * the ratio. Candidates are first cut to the best --pool by the Dice overlap of
normalised-line trigrams (C set intersection, fast), and only those are scored with difflib.

FUNC prints the top -n matches with score, ratio, symbol overlap, unit and the matched
function's source file and line. --window adds the longest identical normalised windows shared
with each match (coddog's submatch idea), with both sides' address ranges, so the C for that
stretch can be copied. --index writes one tab-separated line per untried (bare INCLUDE_ASM) or
guarded function of the region, best first: function, unit, status, size, the difference 33
screen (a nop outside a delay slot before the last jr ra: NOP33, else ok; gamemid1's
nopscan.py test), "row" when docs/hard-functions.md names the function (a bare INCLUDE_ASM
can still have been tried), best score, then the top -n matches as NAME@SCORE. Default
build/similar_index.txt.

Reads asm/ at run time (asm/matchings and asm/nonmatchings, configure.py's split) with
tools/twins.py's reader; standard library only.
"""
import argparse
import difflib
import json
import re
import sys
import time
from dataclasses import dataclass, field
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import guarded  # noqa: E402
import twins  # noqa: E402

ROOT = twins.ROOT
SMALL = 0x400
SYM_WEIGHT = 0.20

_REG = {f"$a{i}": "A" for i in range(4)}
_REG.update({f"$s{i}": "S" for i in range(8)})
_REG.update({"$fp": "S", "$s8": "S", "$at": "T", "$v0": "T", "$v1": "T", "$sp": "sp",
             "$zero": "zero", "$ra": "ra", "$gp": "gp", "$k0": "T", "$k1": "T"})
_REG.update({f"$t{i}": "T" for i in range(10)})
_RELOC = re.compile(r"^%(hi|lo|gp_rel)\(([^)]*)\)(?:\((\$\w+)\))?$")
_MEM = re.compile(r"^(-?(?:0x[0-9A-Fa-f]+|\d+))\((\$\w+)\)$")
_NUM = re.compile(r"^-?(?:0x[0-9A-Fa-f]+|\d+)$")


@dataclass
class Fn:
    name: str
    unit: str
    status: str                                     # matched, guarded, untried
    lines: list = field(default_factory=list)       # normalised instruction strings
    ops: list = field(default_factory=list)         # opcodes, for the nop screen
    addrs: list = field(default_factory=list)
    syms: set = field(default_factory=set)
    ids: list = field(default_factory=list)
    grams: set = field(default_factory=set)

    @property
    def region(self):
        return self.unit.split("/")[0]


def _reg(r):
    if r.startswith("$f"):
        return "F"
    return _REG.get(r, r)


def normalise(raw_lines, local):
    """(normalised lines, opcodes, addresses, symbol set) of one function's asm lines."""
    out, ops, addrs, syms = [], [], [], set()
    for line in raw_lines:
        m = twins.INSN.match(line)
        if not m:
            continue
        op, args = m.group(4), m.group(5).split("#")[0].split("/*")[0].strip()
        if op == ".word":
            continue
        vaddr = int(m.group(2), 16)
        parts = [a.strip() for a in args.split(",")] if args else []
        norm = []
        for a in parts:
            if a.startswith("$"):
                norm.append(_reg(a))
                continue
            r = _RELOC.match(a)
            if r:
                syms.add(r.group(2))
                norm.append(f"%{r.group(1)}" + (f"({_reg(r.group(3))})" if r.group(3) else ""))
                continue
            r = _MEM.match(a)
            if r:
                base = _reg(r.group(2))
                norm.append(f"off({base})" if base == "sp" else f"{int(r.group(1), 0)}({base})")
                continue
            if _NUM.match(a):
                v = int(a, 0)
                norm.append(str(v) if abs(v) <= SMALL else "IMM")
                continue
            if a in local or a.startswith(".L"):
                norm.append("L")
            elif op in ("jal", "j"):
                syms.add(a)
                norm.append(a)
            else:
                syms.add(a)
                norm.append("SYM")
        if op in ("addiu", "daddiu") and norm[:2] == ["sp", "sp"]:
            norm[2] = "FRAME"
        out.append(op + " " + ",".join(norm))
        ops.append(op)
        addrs.append(vaddr)
    return out, ops, addrs, syms


def _asm_files(kind, unit):
    if kind == "asm":
        p = ROOT / "asm" / f"{unit}.s"
        return [p] if p.exists() else []
    files = []
    for d in ("matchings", "nonmatchings"):
        files += sorted((ROOT / "asm" / d / unit).glob("*.s"))
    return files


def load(regions=None):
    """Every function of the C units (of `regions`, or all), with its status."""
    asm = {}
    for name, src in guarded._units():
        asm[name] = (guarded.asm_linked(name, src), guarded.guarded(name, src))
    fns = []
    for kind, unit in twins.units(ROOT):
        if kind != "c" or (regions and unit.split("/")[0] not in regions):
            continue
        linked, guards = asm.get(unit, ({}, set()))
        for p in _asm_files(kind, unit):
            for f in twins._split(unit, p.read_text(errors="replace")):
                if f.name in guards:
                    status = "guarded"
                elif f.name in linked:
                    status = "untried"
                else:
                    status = "matched"
                lines, ops, addrs, syms = normalise(f.lines, twins.local_labels(f))
                if lines:
                    fns.append(Fn(f.name, unit, status, lines, ops, addrs, syms))
    vocab = {}
    for f in fns:
        f.ids = [vocab.setdefault(s, len(vocab)) for s in f.lines]
        ids = f.ids
        if len(ids) >= 3:
            f.grams = set(ids) | set(zip(ids, ids[1:])) | set(zip(ids, ids[1:], ids[2:]))
        else:
            f.grams = {tuple(ids)}
    return fns


def nop33(f):
    """gamemid1's nopscan.py screen: a nop not in a delay slot before the last jr."""
    ops = f.ops
    last = max(i for i, x in enumerate(ops) if x == "jr") if "jr" in ops else len(ops)
    return any(ops[i] == "nop" and not (ops[i - 1].startswith("b") or ops[i - 1].startswith("j"))
               for i in range(1, last))


def score(q, m):
    """(score 0-100, ratio, symbol Jaccard or None, SequenceMatcher)."""
    sm = difflib.SequenceMatcher(None, q.ids, m.ids, autojunk=False)
    ratio = sm.ratio()
    union = q.syms | m.syms
    if not union:
        return 100.0 * ratio, ratio, None, sm
    jac = len(q.syms & m.syms) / len(union)
    return 100.0 * ((1 - SYM_WEIGHT) * ratio + SYM_WEIGHT * jac), ratio, jac, sm


def rank(q, pool, n, cut):
    """The top n (score, ratio, jaccard, fn, matcher) of pool for q."""
    qg, ql = q.grams, len(q.grams)
    pre = []
    for m in pool:
        if m is q:
            continue
        inter = len(qg & m.grams)
        union = len(q.syms | m.syms)
        dice = 2.0 * inter / (ql + len(m.grams))
        pre.append(((1 - SYM_WEIGHT) * dice + SYM_WEIGHT * len(q.syms & m.syms) / union if union else dice, m))
    pre.sort(key=lambda t: -t[0])
    scored = []
    for _, m in pre[:cut]:
        s, r, j, sm = score(q, m)
        scored.append((s, r, j, m, sm))
    scored.sort(key=lambda t: -t[0])
    return scored[:n]


_DEF_CACHE = {}


def source_line(fn):
    """(path relative to ROOT, line number) of fn's C definition, or (path, None)."""
    rel = f"src/{fn.unit}.c"
    if rel not in _DEF_CACHE:
        p = ROOT / rel
        _DEF_CACHE[rel] = p.read_text(encoding="utf-8", errors="replace").splitlines() if p.is_file() else []
    pat = re.compile(r"\b" + re.escape(fn.name) + r"\s*\(")
    for i, line in enumerate(_DEF_CACHE[rel], 1):
        if line[:1] not in (" ", "\t", "/", "*", "#", "") and pat.search(line) \
                and not line.rstrip().endswith(";") and "INCLUDE_ASM" not in line:
            return rel, i
    return rel, None


def windows(q, m, sm, min_len, top=5):
    blocks = sorted((b for b in sm.get_matching_blocks() if b.size >= min_len), key=lambda b: -b.size)
    out = []
    for b in blocks[:top]:
        out.append(f"      {b.size:4} insns  {q.name} {q.addrs[b.a]:08X}-{q.addrs[b.a + b.size - 1]:08X}"
                   f"  ==  {m.name} {m.addrs[b.b]:08X}-{m.addrs[b.b + b.size - 1]:08X}")
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("func", nargs="?")
    ap.add_argument("-n", type=int, default=None, help="matches to print (default 5, 3 with --index)")
    ap.add_argument("--index", action="store_true")
    ap.add_argument("--out", type=Path, default=ROOT / "build" / "similar_index.txt")
    ap.add_argument("--region", default="game", help="region to load first (default game; FUNC falls back to all)")
    ap.add_argument("--window", action="store_true", help="list the longest shared identical windows")
    ap.add_argument("--min-window", type=int, default=6)
    ap.add_argument("--pool", type=int, default=60, help="candidates scored with difflib (default 60)")
    args = ap.parse_args()
    if not args.index and not args.func:
        ap.error("give FUNC or --index")

    t0 = time.time()
    fns = load({args.region})
    if args.func and not any(f.name == args.func for f in fns):
        fns = load(None)
    if not fns:
        sys.exit("no functions found under asm/: run configure.py first")
    if args.index:
        n = args.n or 3
        pool = [f for f in fns if f.status == "matched"]
        hard = (ROOT / "docs" / "hard-functions.md").read_text(encoding="utf-8", errors="replace")
        rows = []
        for q in fns:
            if q.status == "matched":
                continue
            top = rank(q, pool, n, args.pool)
            best = top[0][0] if top else 0.0
            rows.append((best, q.addrs[0], "\t".join([
                q.name, q.unit, q.status, str(4 * len(q.addrs)), "NOP33" if nop33(q) else "ok",
                "row" if q.name in hard else "-", f"{best:.1f}"] + [f"{m.name}@{s:.1f}" for s, _, _, m, _ in top])))
        rows.sort(key=lambda r: (-r[0], r[1]))
        args.out.parent.mkdir(parents=True, exist_ok=True)
        args.out.write_text("function\tunit\tstatus\tsize\tnop33\thard\tbest\tmatches\n"
                            + "".join(r[2] + "\n" for r in rows), newline="\n")
        print(f"{len(rows)} functions against {len(pool)} matched ({args.region}); "
              f"wrote {args.out} in {time.time() - t0:.1f}s")
        return 0

    q = next((f for f in fns if f.name == args.func), None)
    if q is None:
        sys.exit(f"{args.func}: not a function of a C unit under asm/")
    pool = [f for f in fns if f.status == "matched" and f.region == q.region]
    print(f"{q.name} ({q.unit}, {q.status}, {4 * len(q.addrs)} bytes, "
          f"{'NOP33' if nop33(q) else 'no nop33'}) against {len(pool)} matched {q.region} functions")
    for i, (s, r, j, m, sm) in enumerate(rank(q, pool, args.n or 5, args.pool), 1):
        rel, line = source_line(m)
        js = "-" if j is None else f"{100 * j:.0f}"
        print(f"  {i}. {s:5.1f}  ratio {100 * r:5.1f}  syms {js:>3}  {m.name:28} {4 * len(m.addrs):5}B  "
              f"{rel}:{line if line else '?'}")
        if args.window:
            print("\n".join(windows(q, m, sm, args.min_window)) or "      (no shared window)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
