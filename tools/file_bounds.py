#!/usr/bin/env python3
"""Find translation-unit (file) boundaries in the Metrowerks code from its data layout.

    python tools/file_bounds.py [--region alchemy] [--list] [--json out.json]
    python tools/file_bounds.py --markers | --sections CUTS | --game

The data block of SLUS_209.40 is laid out by mwldps2 section by section (.data,
.rodata, .init, .ctor, .vtables, .sdata, .sbss, .bss; docs/units.md "Data"), and in
each section the files follow the code's link order. Inside one file's part of a
section the items keep the object's order: file-scope definitions first, in
definition order, then each function's own literals, tables and local statics in
function order (calibrated on zlib, whose files are known; docs/game-engine.md 8.2).

Evidence used, per function, from its own references and one level of pointers out of
the .data items it takes the address of (Alchemy reaches its field-name strings that way):

  * file-local items: string literals and switch tables in .rodata, and the .data
    arrays a function takes the address of. A cut between two functions is POSSIBLE
    only if, in every section, every such item used before it lies below every one
    used after it (no window: the whole region is compared).
  * duplicate literals: Metrowerks pools equal strings (and float constants) only
    within one file and the linker does not merge them across files, so two
    functions using two copies of one string are in different files; when only one
    possible cut lies between them it is CERTAIN. The $gp float pool (.lit,
    0x46E680-0x46E728) is not used: the linker built it, its entries serve several
    files and some values sit there twice with interleaved users (units5,
    docs/game-engine.md 8.2). Its copies are all closer than 0x100, so the filter
    below dropped them before; now they are left out by name.

Only addresses and counts are printed, never game bytes.
"""
import argparse
import json
import re
import struct
from bisect import bisect_left, bisect_right
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BASE, FOFF = 0x100000, 0x80
TEXT_END = 0x3D8748
GP = 0x476670
# Output sections of the data block (vram ranges), from docs/units.md "Data".
SECTIONS = {
    ".data": (0x3EC6C0, 0x425180),
    ".rodata": (0x425180, 0x45A300),
    ".init": (0x45A300, 0x45BBD0),
    ".ctor": (0x45BBD0, 0x45BC20),
    ".vtables": (0x45BC20, 0x46E620),
    ".lit": (0x46E680, 0x46E780),
    ".sdata": (0x46E780, 0x46E800),
    ".sbss": (0x46E800, 0x46EB00),
    ".bss": (0x46EB00, 0x50AB80),
}
REGIONS = {
    "alchemy": (0x1027D0, 0x262280),
    "png_zlib": (0x262280, 0x278E10),
    "zlib": (0x2753A0, 0x278E10),
    "game": (0x2A7270, 0x3D8748),
}
LOADS = {0x20, 0x21, 0x23, 0x24, 0x25, 0x27, 0x37, 0x31, 0x35, 0x1E}
STORES = {0x28, 0x29, 0x2B, 0x3F, 0x39, 0x3D, 0x1F}
FLOAT_LOADS = {0x31, 0x35}


def section_of(a):
    for name, (lo, hi) in SECTIONS.items():
        if lo <= a < hi:
            return name
    return None


class Image:
    def __init__(self):
        self.elf = (ROOT / "orig" / "SLUS_209.40").read_bytes()

    def word(self, a):
        return struct.unpack_from("<I", self.elf, a - BASE + FOFF)[0]

    def byte(self, a):
        return self.elf[a - BASE + FOFF]

    def string_at(self, a):
        """The C string at a if it looks like text (2+ printable chars), else None."""
        lo, hi = SECTIONS[".rodata"]
        if not (SECTIONS[".data"][0] <= a < hi):
            return None
        out = bytearray()
        while a < hi and self.byte(a) != 0 and len(out) < 200:
            c = self.byte(a)
            if not (32 <= c < 127 or c in (9, 10, 13)):
                return None
            out.append(c)
            a += 1
        return bytes(out) if len(out) >= 2 else None


def load_starts():
    pat = re.compile(r"^glabel \S+\s*\n\s*/\* [0-9A-F]+ ([0-9A-F]{8}) ", re.M)
    starts = set()
    for s in (ROOT / "asm").rglob("*.s"):
        starts |= {int(x, 16) for x in pat.findall(s.read_text(errors="replace"))}
    return sorted(a for a in starts if BASE <= a < TEXT_END)


def code_refs(img, start, end):
    """(insn address, target, kind) for every %hi/%lo pair or $gp access in [start, end)."""
    out, luis = [], {}
    for a in range(start, end, 4):
        w = img.word(a)
        op, rs, rt, imm = w >> 26, (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF
        simm = imm - 0x10000 if imm & 0x8000 else imm
        if op == 0x0F:
            luis[rt] = (imm << 16, a)
            continue
        kind = ("addr" if op in (0x09, 0x19) else "fload" if op in FLOAT_LOADS
                else "load" if op in LOADS else "store" if op in STORES else None)
        if kind is None:
            continue
        if rs in luis and a - luis[rs][1] <= 64:
            out.append((a, (luis[rs][0] + simm) & 0xFFFFFFFF, kind))
        elif rs == 28:
            out.append((a, GP + simm, "gp" + kind))
        if kind == "load" and rt in luis:
            del luis[rt]
    return out


def analyse(img, starts, lo, hi, span):
    """Per function in [lo, hi): local items per section, and literal values used."""
    funcs = [s for s in starts if lo <= s < hi]
    bounds = funcs + [hi]
    # every address the code refers to, to bound .data arrays
    all_targets = set()
    per = []
    for i, s in enumerate(funcs):
        refs = code_refs(img, s, bounds[i + 1])
        per.append(refs)
        all_targets |= {t for _, t, _ in refs}
    dlo, dhi = SECTIONS[".data"]
    labels = sorted(t for t in all_targets if dlo <= t < dhi)

    def array_strings(t):
        """Strings pointed to from the .data array at t (up to the next label)."""
        k = bisect_right(labels, t)
        end = min(labels[k] if k < len(labels) else dhi, t + 0x400)
        found = []
        for a in range(t & ~3, end, 4):
            p = img.word(a)
            if SECTIONS[".rodata"][0] <= p < SECTIONS[".rodata"][1]:
                st = img.string_at(p)
                if st is not None:
                    found.append((p, st))
        return found

    # Items used by functions far apart are extern objects (zlib's inflate_mask is defined
    # in infutil.c and used by three other files; Alchemy has shared const vectors): an item
    # is trusted as file-local only if all its users lie within `span` functions.
    users = {}
    for i, refs in enumerate(per):
        for a, t, kind in refs:
            users.setdefault(t, set()).add(i)

    def local(t):
        u = users.get(t, ())
        return not u or max(u) - min(u) <= span

    out = []
    for i, s in enumerate(funcs):
        items = {}     # section -> set of local item addresses
        values = {}    # (kind, value) -> set of addresses (literal copies)
        for a, t, kind in per[i]:
            sec = section_of(t)
            if sec is None or not local(t):
                continue
            if sec == ".rodata" and kind == "addr":
                st = img.string_at(t)
                if st is not None:
                    items.setdefault(sec, set()).add(t)
                    values.setdefault(("str", st), set()).add(t)
                elif any((img.word(b) & 0xFC00003F) == 0x00000008
                         for b in range(a, min(a + 40, bounds[i + 1]), 4)):
                    items.setdefault(sec, set()).add(t)          # switch table
            elif sec == ".rodata" and kind in ("fload", "gpfload"):
                values.setdefault(("flt", img.word(t)), set()).add(t)
                items.setdefault(sec, set()).add(t)
            elif sec == ".data" and kind == "addr":
                items.setdefault(sec, set()).add(t)
                for p, st in array_strings(t):
                    if local(p):
                        items.setdefault(".rodata", set()).add(p)
                        values.setdefault(("str", st), set()).add(p)
        out.append({"start": s, "items": items, "values": values})
    return out


def possible_cuts(funcs, sections, window):
    """Indexes c (cut before funcs[c]) where, per section, every local item of the `window`
    functions before lies below every one of the `window` functions after."""
    n = len(funcs)
    ok = [True] * (n + 1)
    for sec in sections:
        mx = [max(f["items"][sec]) if sec in f["items"] else -1 for f in funcs]
        mn = [min(f["items"][sec]) if sec in f["items"] else 1 << 32 for f in funcs]
        for c in range(1, n):
            if ok[c] and max(mx[max(0, c - window):c]) >= min(mn[c:c + window]):
                ok[c] = False
    return [c for c in range(1, n) if ok[c]]


def certain_cuts(funcs, possible):
    """Cuts forced by two copies of one literal; also the minimum set explaining them all."""
    by_value = {}
    for i, f in enumerate(funcs):
        for key, addrs in f["values"].items():
            for a in addrs:
                by_value.setdefault(key, []).append((i, a))
    # Per value: each copy's users. Copies closer than 0x100 bytes are one file's inline or
    # template instances (Alchemy has a message string repeated five times, 0x30 apart, in
    # descending order), not two files.
    intervals = set()
    for uses in by_value.values():
        copies = {}
        for i, a in uses:
            copies.setdefault(a, []).append(i)
        order = sorted(copies.items(), key=lambda kv: min(kv[1]))
        for (a1, u1), (a2, u2) in zip(order, order[1:]):
            if abs(a2 - a1) >= 0x100 and max(u1) < min(u2):
                intervals.add((max(u1) + 1, min(u2)))
    pos = sorted(possible)
    certain, needed, empty = set(), [], 0
    for lo_c, hi_c in sorted(intervals, key=lambda t: t[1]):
        k0, k1 = bisect_left(pos, lo_c), bisect_right(pos, hi_c)
        if k1 - k0 == 1:
            certain.add(pos[k0])
        if k1 == k0:
            empty += 1
        if k1 > k0 and not (needed and lo_c <= needed[-1] <= hi_c):
            needed.append(pos[k1 - 1])
    return sorted(certain), intervals, needed, empty


def markers(img, starts, lo, hi):
    """File markers: module-init functions (guarded by a one-byte flag: lbu; bnez; flag = 1) and
    runs of deferred getMeta copies (16-byte, vtable-only functions loading one .bss word)."""
    funcs = [s for s in starts if lo <= s < hi]
    ends = dict(zip(funcs, funcs[1:] + [hi]))
    vt_lo, vt_hi = SECTIONS[".vtables"]
    in_vtables = {img.word(a) for a in range(vt_lo, vt_hi, 4)}
    print("module inits (flag-guarded):")
    for s in funcs:
        ins = [img.word(a) for a in range(s, min(ends[s], s + 40), 4)]
        lbu = {(x >> 21 & 31, x & 0xFFFF) for x in ins if x >> 26 == 0x24}
        sb = {(x >> 21 & 31, x & 0xFFFF) for x in ins if x >> 26 == 0x28}
        for base, off in lbu & sb:
            flag = f"{GP + (off - 0x10000 if off & 0x8000 else off):08X}" if base == 28 else "via lui"
            calls = sum(1 for a in range(s, ends[s], 4) if img.word(a) >> 26 == 3)
            print(f"  {s:08X} flag {flag} calls {calls}")
    print("getMeta tails (3+ copies, gaps under 30 functions):")
    getters = []
    for i, s in enumerate(funcs):
        if s in in_vtables and ends[s] - s <= 0x10:
            loads = [t for _, t, k in code_refs(img, s, ends[s]) if k == "load" and t >= SECTIONS[".sbss"][0]]
            if len(loads) == 1:
                getters.append((i, loads[0]))
    runs = []
    for g in getters:
        if runs and g[0] - runs[-1][-1][0] <= 30:
            runs[-1].append(g)
        else:
            runs.append([g])
    for r in runs:
        if len(r) >= 3:
            b = sorted(t for _, t in r)
            print(f"  {funcs[r[0][0]]:08X}-{funcs[r[-1][0]]:08X} {len(r):4} copies, _Meta {b[0]:08X}-{b[-1]:08X}")


def section_cuts(img, starts, cuts):
    """For text cuts [c0, c1, ..., end]: per section, where each unit's part starts. Items count
    for a unit when only that unit's code uses them (for .rodata strings, also through its .data
    arrays); the cut minimises the items left on the wrong side, which are printed as 'off'."""
    from bisect import bisect_right as br
    funcs = [s for s in starts if cuts[0] <= s < cuts[-1]]
    ends = dict(zip(funcs, funcs[1:] + [cuts[-1]]))
    users = {}
    for s in funcs:
        u = br(cuts, s) - 1
        for _, t, _ in code_refs(img, s, ends[s]):
            users.setdefault(t, set()).add(u)
    dlo, dhi = SECTIONS[".data"]
    labels = sorted(t for t in users if dlo <= t < dhi)
    for k, t in enumerate(labels):
        if len(users[t]) == 1:
            end = min(labels[k + 1] if k + 1 < len(labels) else dhi, t + 0x400)
            for a in range(t & ~3, end, 4):
                p = img.word(a)
                if SECTIONS[".rodata"][0] <= p < SECTIONS[".rodata"][1]:
                    users.setdefault(p, set()).update(users[t])
    for name in (".data", ".rodata", ".vtables", ".sbss", ".bss"):
        lo, hi = SECTIONS[name]
        items = sorted((t, next(iter(u))) for t, u in users.items() if lo <= t < hi and len(u) == 1)
        if not items:
            continue
        line = []
        for k in sorted({u for _, u in items}):
            best = None
            for b in sorted({t for t, u in items if u == k}):
                off = sum(1 for t, u in items if (u < k) == (t >= b))
                if best is None or off < best[0]:
                    best = (off, b)
            line.append(f"{cuts[k]:06X}:{best[1]:06X}" + (f"(off {best[0]})" if best[0] else ""))
        print(f"{name:9} " + " ".join(line))


CTORS = 0x45BBD0  # the constructor table: 20 pointers to the static initialisers in .init


def jump_target(img, a):
    """Target of a j/jal at a, else None."""
    w = img.word(a)
    return ((w & 0x3FFFFFF) << 2) | (a & 0xF0000000) if w >> 26 in (2, 3) else None


def game_evidence(img, starts):
    """Facts the game's file boundaries rest on (docs/units.md "Game translation units"):

    * static initialisers: per constructor-table entry its .init range, the functions it calls
      or passes as arguments, and the objects it touches. Text functions referenced only from
      .init (array-destructor thunks, out-of-line inline constructors and destructors) are
      written after all other functions of their file;
    * uncalled functions: no jal/j and no address load in the code, no pointer in the data
      outside .init and .vtables (vtable-only functions are inline virtuals, deferred to the
      end of the file that keeps them);
    * vtables: per game vtable its constructor (the function that loads its address);
    * script dispatchers: functions that index a table of code pointers in the data and tail-call
      through it (`return table[i]()`), with the table and its first and last target."""
    lo, hi = REGIONS["game"]
    funcs = [s for s in starts if lo <= s < hi]
    fset = set(funcs)
    ends = dict(zip(funcs, funcs[1:] + [hi]))
    called, addr_loads, init_refs = set(), {}, {}
    for a in range(0x100000, TEXT_END, 4):
        t = jump_target(img, a)
        if t is not None:
            called.add(t)
    for s in funcs:
        for _, t, k in code_refs(img, s, ends[s]):
            if k == "addr":
                addr_loads.setdefault(t, set()).add(s)
    ptrs = {}
    for a in range(SECTIONS[".data"][0], SECTIONS[".lit"][0], 4):
        w = img.word(a)
        if w in fset:
            ptrs.setdefault(w, set()).add(section_of(a))
    ents = [img.word(CTORS + 4 * i) for i in range(20)]
    order = sorted(ents) + [CTORS]
    print("static initialisers (constructor table entry: range, functions, objects):")
    for k, e in enumerate(ents, 1):
        nxt = order[order.index(e) + 1]
        fn = sorted({t for a in range(e, nxt, 4) for t in [jump_target(img, a)] if t in fset}
                    | {t for _, t, _ in code_refs(img, e, nxt) if t in fset})
        objs = sorted({t for _, t, _ in code_refs(img, e, nxt) if section_of(t) in (".bss", ".sbss", ".data")})
        for t in fn:
            init_refs.setdefault(t, set()).add(k)
        print(f"  #{k:2} {e:06X}-{nxt:06X} functions {' '.join(f'{t:06X}' for t in fn) or '-'}; "
              f"objects {objs[0]:06X}-{objs[-1]:06X} ({len(objs)})" if objs else
              f"  #{k:2} {e:06X}-{nxt:06X} functions {' '.join(f'{t:06X}' for t in fn) or '-'}; no objects")
    print("game functions with no caller (init: referenced only from that static initialiser):")
    line = []
    for s in funcs:
        if s in called or (addr_loads.get(s, set()) - {s}):
            continue
        where = ptrs.get(s, set())
        if where - {".vtables"}:
            continue
        tag = "init#" + ",".join(map(str, sorted(init_refs[s]))) if s in init_refs else \
            "vtables" if where else "none"
        line.append(f"{s:06X}:{tag}")
    for i in range(0, len(line), 6):
        print("  " + "  ".join(line[i:i + 6]))
    print("game vtables (address: constructor):")
    vlo, vhi = SECTIONS[".vtables"]
    for t, users in sorted(addr_loads.items()):
        if 0x46E230 <= t < vhi:
            print(f"  {t:06X}: {' '.join(f'{u:06X}' for u in sorted(users))}")
    print("script dispatchers (function: table, entries, first-last target):")
    disp = []
    for s in funcs:
        if ends[s] - s > 0x30:
            continue
        ws = [img.word(a) for a in range(s, ends[s], 4)]
        if not any((w & 0xFC00003F) == 0x00000008 for w in ws):  # jr
            continue
        disp += [(t, s) for _, t, k in code_refs(img, s, ends[s])
                 if section_of(t) in (".data", ".rodata") and img.word(t) in fset]
    tables = sorted(t for t, _ in disp)
    for t, s in sorted(disp, key=lambda x: x[1]):
        nxt = min([x for x in tables if x > t] + [vhi])
        tg = []
        a = t
        while a < nxt and img.word(a) in fset:
            tg.append(img.word(a))
            a += 4
        print(f"  {s:06X}: {t:06X} {len(tg):3} {min(tg):06X}-{max(tg):06X}")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--region", default="alchemy", choices=list(REGIONS))
    ap.add_argument("--list", action="store_true", help="print every atom")
    ap.add_argument("--json", help="write atoms and cuts as JSON")
    ap.add_argument("--window", type=int, default=150, help="functions compared on each side of a cut")
    ap.add_argument("--span", type=int, default=150, help="largest distance between users of a local item")
    ap.add_argument("--markers", action="store_true", help="print module inits and getMeta tails")
    ap.add_argument("--game", action="store_true", help="print the game's evidence: static initialisers, "
                    "uncalled functions, vtable constructors, script dispatchers")
    ap.add_argument("--sections", metavar="CUTS", help="comma-separated text cuts (hex, last = end): "
                    "print where each unit's part of each data section starts")
    args = ap.parse_args()
    img = Image()
    lo, hi = REGIONS[args.region]
    if args.markers:
        markers(img, load_starts(), lo, hi)
        return
    if args.game:
        game_evidence(img, load_starts())
        return
    if args.sections:
        section_cuts(img, load_starts(), [int(x, 16) for x in args.sections.split(",")])
        return
    funcs = analyse(img, load_starts(), lo, hi, args.span)
    n = len(funcs)
    possible = possible_cuts(funcs, (".data", ".rodata"), args.window)
    certain, intervals, needed, empty = certain_cuts(funcs, possible)
    cuts = [0] + possible + [n]
    atoms = [(cuts[j], cuts[j + 1]) for j in range(len(cuts) - 1)]
    with_items = sum(1 for f in funcs if f["items"])
    print(f"{args.region}: {n} functions, {with_items} with file-local data")
    print(f"  possible cuts {len(possible)}, atoms {len(atoms)}, certain cuts {len(certain)}; "
          f"{len(intervals)} duplicate-literal pairs need at least {len(needed)} cuts"
          + (f" ({empty} pairs have no possible cut between them)" if empty else ""))
    sizes = sorted(b - a for a, b in atoms)
    print(f"  atom size (functions): median {sizes[len(sizes) // 2]}, largest {sizes[-1]}")
    cs = set(certain)
    if args.list:
        for a, b in atoms:
            mark = "certain" if a in cs else "possible" if a else "start"
            print(f"{funcs[a]['start']:08X} {mark:8} {b - a:4} functions")
    if args.json:
        Path(args.json).write_text(json.dumps({
            "starts": [f["start"] for f in funcs],
            "possible": possible, "certain": certain,
            "items": [{k: sorted(v) for k, v in f["items"].items()} for f in funcs],
        }))


if __name__ == "__main__":
    main()
