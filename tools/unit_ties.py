#!/usr/bin/env python3
"""Test whether one Alchemy unit can be cut into several files (lane units5).

    python tools/unit_ties.py START END [--max K] [--cut ADDR ...]

Two tests, over the functions in [START, END):

  * literal ties: Metrowerks pools equal string literals within one object and the
    linker never merges them across objects (docs/units.md "Alchemy translation units"),
    so a string copy that two functions address directly puts both in one file. A copy
    also addressed from outside the unit is a named object (two in alchemy_1169E0) and is
    not counted. For every cut position the tool counts the copies whose users lie on both
    sides; it prints the stretches where that count is K or less (default 0).
  * section order (for each stretch with no tie, or each --cut): the files follow link
    order in every data section, so if the code from the cut on were a later file, each
    item that only that code addresses would lie above every item that only the code
    before the cut addresses. The tool prints, per section, how many items break that.
    A vtable counts for its emitter only when the class's own slots are code after the
    cut, which the tool lists for the .vtables breakers.

It also groups the class registrations (callers of the meta registration 0x15E830) by
the module init they call first. Only addresses and counts are printed, never game bytes.
"""
import argparse
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import file_bounds as fb  # noqa: E402

ALCHEMY = (0x1027D0, 0x262280)
REGISTER = 0x15E830
ORDER_SECTIONS = (".data", ".rodata", ".vtables", ".sbss", ".bss")


def jal_targets(img, s, e):
    return [((img.word(a) & 0x3FFFFFF) << 2) | (a & 0xF0000000)
            for a in range(s, e, 4) if img.word(a) >> 26 == 3]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("start", type=lambda x: int(x, 16))
    ap.add_argument("end", type=lambda x: int(x, 16))
    ap.add_argument("--max", type=int, default=0, help="print stretches tied by at most this many copies")
    ap.add_argument("--cut", type=lambda x: int(x, 16), nargs="*", default=[], help="also test these cuts")
    args = ap.parse_args()
    img, starts = fb.Image(), fb.load_starts()
    allf = [s for s in starts if ALCHEMY[0] <= s < ALCHEMY[1]]
    ends = dict(zip(allf, allf[1:] + [ALCHEMY[1]]))
    refs = {s: fb.code_refs(img, s, ends[s]) for s in allf}
    funcs = [s for s in allf if args.start <= s < args.end]
    pos = {s: i for i, s in enumerate(funcs)}
    n = len(funcs)

    # literal ties
    copies = defaultdict(set)
    for s in allf:
        for _, t, kind in refs[s]:
            if kind == "addr" and fb.section_of(t) == ".rodata" and img.string_at(t) is not None:
                copies[t].add(s)
    cover, named = [0] * (n + 1), 0
    for t, u in copies.items():
        inside = [x for x in u if x in pos]
        if len(inside) < len(u):
            named += bool(inside)
            continue
        if len(u) >= 2:
            idx = sorted(pos[x] for x in u)
            for c in range(idx[0] + 1, idx[-1] + 1):
                cover[c] += 1
    print(f"{n} functions; {sum(len(u) >= 2 for u in copies.values() if all(x in pos for x in u))} "
          f"string copies used by 2+ functions of the unit only; {named} named (used outside too)")
    stretches = []
    c = 1
    while c < n:
        if cover[c] <= args.max:
            d = c
            while d + 1 < n and cover[d + 1] <= args.max:
                d += 1
            stretches.append((c, d))
            print(f"  tied by <= {args.max} copies: cuts before {funcs[c]:06X}..{funcs[d]:06X} "
                  f"({d - c + 1} positions, fewest {min(cover[c:d + 1])})")
            c = d + 1
        else:
            c += 1

    # section order
    users = defaultdict(set)
    for s in funcs:
        for _, t, _ in refs[s]:
            if fb.section_of(t) in ORDER_SECTIONS:
                users[t].add(s)
    outside = set()
    for s in allf:
        if s not in pos:
            outside |= {t for _, t, _ in refs[s]}
    items = {}   # section -> [(address, first user index, last user index)]
    for sec in ORDER_SECTIONS:
        lo, hi = fb.SECTIONS[sec]
        items[sec] = sorted((t, min(pos[x] for x in u), max(pos[x] for x in u)) for t, u in users.items()
                            if lo <= t < hi and t not in outside and t != fb.GP)

    def breakers(c):
        """Per section: items used only from funcs[c] on, and those of them lying below an item
        used only before funcs[c] (impossible if funcs[c] started a later file)."""
        out = {}
        for sec, its in items.items():
            top = max((t for t, a, z in its if z < c), default=-1)
            after = [t for t, a, z in its if a >= c]
            out[sec] = (after, [t for t in after if t < top])
        return out

    def vtable_slots(t):
        slots, a = [], t + 8
        while a < t + 0x400 and not (img.word(a) == 0 and img.word(a + 4) == 0):
            slots.append(img.word(a))
            a += 4
        return slots

    for c0, c1 in stretches:
        free = [c for c in range(max(c0, 1), c1 + 1) if not any(b for _, b in breakers(c).values())]
        print(f"stretch {funcs[c0]:06X}..{funcs[c1]:06X}: {len(free)} cut positions pass the section-order "
              f"test{': ' + ' '.join(f'{funcs[c]:06X}' for c in free[:12]) if free else ''}")
    for cut in args.cut:
        if cut not in pos:
            sys.exit(f"--cut {cut:06X} is not a function start in the unit")
        print(f"cut before {cut:06X} as the start of a later file:")
        for sec, (after, bad) in breakers(pos[cut]).items():
            print(f"  {sec:9} {len(after)} items used only after it, {len(bad)} of them below an item "
                  f"used only before it")
            if sec == ".vtables":
                for t in bad[:6]:
                    sl = [p for p in vtable_slots(t) if args.start <= p < args.end]
                    print(f"    vtable {t:06X}: {sum(p >= cut for p in sl)} slots after the cut, "
                          f"{sum(p < cut for p in sl)} before it")

    # registrations by module init
    groups = defaultdict(list)
    for s in funcs:
        calls = jal_targets(img, s, ends[s])
        if REGISTER in calls:
            groups[calls[0]].append(s)
    print("class registrations by first call:")
    for t, l in sorted(groups.items()):
        print(f"  {t:06X}: {len(l)} ({l[0]:06X}..{l[-1]:06X})")


if __name__ == "__main__":
    main()
