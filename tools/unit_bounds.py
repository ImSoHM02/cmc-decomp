#!/usr/bin/env python3
"""Look for translation-unit boundaries in the Metrowerks code from its data references.

    python tools/unit_bounds.py [--region game] [--list]

Metrowerks keeps a file's string literals, float constants and switch tables in that
file's own data sections, and the linker lays the files' data out in the same order
as their code. So, reading the functions in address order:

  * a cut between two functions is POSSIBLE only if every string, float constant and
    switch table used before it lies below every one used after it. Functions with no
    possible cut between them form an "atom": they must share one file.
  * a cut is CERTAIN where two neighbouring atoms use different copies of the same
    string or the same float constant: Metrowerks merges duplicates within a file but
    not across files, so the two copies belong to two files.

The result is evidence, not the answer: possible cuts that are not certain may or may
not be file boundaries. Only addresses and counts are printed, never game bytes.
"""
import argparse
import struct
from bisect import bisect_right
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BASE, FOFF = 0x100000, 0x80
TEXT_END, DATA_START, DATA_END = 0x3D8748, 0x3EC6C0, 0x46E800
GP = 0x476670
REGIONS = {
    "cw_runtime": (0x100000, 0x1027F0),
    "alchemy": (0x1027F0, 0x262280),
    "png_zlib": (0x262280, 0x2790B8),
    "game": (0x2A7270, 0x3D8748),
}
LOADS = {0x20, 0x21, 0x23, 0x24, 0x25, 0x27, 0x37, 0x31, 0x35, 0x1E}  # lb lh lw lbu lhu lwu ld lwc1 ldc1 lq
STORES = {0x28, 0x29, 0x2B, 0x3F, 0x39, 0x3D, 0x1F}
FLOAT_LOADS = {0x31, 0x35}


def load_starts():
    import re
    pat = re.compile(r"^glabel \S+\s*\n\s*/\* [0-9A-F]+ ([0-9A-F]{8}) ", re.M)
    starts = set()
    for s in (ROOT / "asm").rglob("*.s"):
        starts |= {int(x, 16) for x in pat.findall(s.read_text(errors="replace"))}
    return sorted(a for a in starts if BASE <= a < TEXT_END)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--region", default="game", choices=list(REGIONS))
    ap.add_argument("--list", action="store_true", help="print every certain cut and atom")
    ap.add_argument("--window", type=int, default=40, help="functions compared on each side of a cut")
    args = ap.parse_args()
    elf = (ROOT / "orig" / "SLUS_209.40").read_bytes()

    def word(a):
        return struct.unpack_from("<I", elf, a - BASE + FOFF)[0]

    def byte(a):
        return elf[a - BASE + FOFF]

    def string_at(a):
        if not (DATA_START <= a < DATA_END):
            return None
        out = bytearray()
        while a < DATA_END and byte(a) != 0 and len(out) < 200:
            c = byte(a)
            if not (32 <= c < 127 or c in (9, 10, 13)):
                return None
            out.append(c)
            a += 1
        return bytes(out) if len(out) >= 2 else None

    lo, hi = REGIONS[args.region]
    starts = [a for a in load_starts() if lo <= a < hi]
    bounds = starts + [hi]

    # References per function: kind -> {address: value}
    funcs = []
    for i, s in enumerate(starts):
        refs = {"str": {}, "flt": {}, "jtbl": {}}
        luis = {}
        for a in range(s, bounds[i + 1], 4):
            w = word(a)
            op, rs, rt, imm = w >> 26, (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF
            simm = imm - 0x10000 if imm & 0x8000 else imm
            if op == 0x0F:
                luis[rt] = (imm << 16, a)
                continue
            target = None
            if rs in luis and a - luis[rs][1] <= 32 and (op == 0x09 or op in LOADS or op in STORES):
                target = (luis[rs][0] + simm) & 0xFFFFFFFF
            elif rs == 28 and (op == 0x09 or op in LOADS or op in STORES):
                target = GP + simm
            if target is None or not (DATA_START <= target < DATA_END):
                continue
            if op in FLOAT_LOADS:
                refs["flt"][target] = word(target)
            elif op == 0x09:
                st = string_at(target)
                if st is not None:
                    refs["str"][target] = st
                elif any((word(b) >> 26) == 0x0B for b in range(max(s, a - 40), a, 4)):
                    refs["jtbl"][target] = None
        funcs.append(refs)

    # Possible cuts: within WINDOW functions on either side, everything used before the
    # cut lies below everything used after it, for each kind. (A window, so that one odd
    # reference far away cannot rule out every cut in the region.)
    n = len(starts)
    kinds = ("str", "flt", "jtbl")

    def possible_at(i):
        for kind in kinds:
            before = [x for f in funcs[max(0, i - args.window):i] for x in f[kind]]
            after = [x for f in funcs[i:i + args.window] for x in f[kind]]
            if before and after and max(before) >= min(after):
                return False
        return True
    possible = [i for i in range(1, n) if possible_at(i)]

    # Atoms between possible cuts; certain cuts where neighbouring atoms use two copies of a value.
    cuts = [0] + possible + [n]
    atoms = [(cuts[j], cuts[j + 1]) for j in range(len(cuts) - 1)]

    def values(a, b):
        v = {}
        for i in range(a, b):
            for kind in ("str", "flt"):
                for addr, val in funcs[i][kind].items():
                    v.setdefault((kind, val), set()).add(addr)
        return v

    # Two functions that use different copies of one string or constant sit in different
    # files: some cut lies between them. Where only one possible cut lies between, it is
    # certain. Greedy stabbing of those intervals gives the fewest cuts that explain them all.
    by_value = {}
    for i, f in enumerate(funcs):
        for kind in ("str", "flt"):
            for addr, val in f[kind].items():
                by_value.setdefault((kind, val), []).append((i, addr))
    intervals = set()
    for uses in by_value.values():
        uses.sort()
        for (i, a1), (j, a2) in zip(uses, uses[1:]):
            if a1 != a2 and i != j:
                intervals.add((i + 1, j))  # a cut at some position c with i < c <= j
    pos = sorted(possible)
    certain, needed = set(), []
    for lo_c, hi_c in sorted(intervals, key=lambda t: t[1]):
        k0, k1 = bisect_right(pos, lo_c - 1), bisect_right(pos, hi_c)
        if k1 - k0 == 1:
            certain.add(pos[k0])
        if k1 > k0 and not (needed and lo_c <= needed[-1] <= hi_c):
            needed.append(pos[k1 - 1])
    certain = sorted(certain)

    with_refs = sum(1 for f in funcs if any(f[k] for k in kinds))
    print(f"{args.region}: {n} functions, {with_refs} with string/float/switch references")
    print(f"  possible cuts {len(possible)}, atoms {len(atoms)}, certain cuts {len(certain)}, "
          f"duplicate-value intervals {len(intervals)} needing at least {len(needed)} cuts")
    sizes = sorted(b - a for a, b in atoms)
    if sizes:
        print(f"  atom size (functions): median {sizes[len(sizes) // 2]}, largest {sizes[-1]}")
    if args.list:
        cs = set(certain)
        for a, b in atoms:
            mark = "certain" if a in cs else "possible" if a else "start"
            print(f"{starts[a]:08X} {mark:8} {b - a:4} functions")


if __name__ == "__main__":
    main()
