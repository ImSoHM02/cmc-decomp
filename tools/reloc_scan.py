#!/usr/bin/env python3
"""List data words the split writes as symbols that are probably numbers, and the reverse.

Reads the split's output (asm/), so run it after configure.py --split. spimdisasm writes any
data word equal to a known symbol's address as `.word symbol` and makes a new label for any
other word that falls inside the program's address range (docs/building.md, "Numbers and
pointers in data"). A table of numbers whose values happen to land on a function or data label
therefore gets false references, and a pointer into the middle of a sized object or a function
stays a number. Two modes:

- default: symbol words that are probably numbers. Each data object (a dlabel up to the next)
  is scored from its own words: the share of its other words that are numbers in the address
  range (they point into a function or a sized object, so the split could not make them
  labels), a symbol word whose value fits the object's common step (all values multiples of
  0x800, say) or a run of evenly stepped neighbours, and the same symbol repeated in a row.
  `certain` rows hold more address-range numbers than symbols and every symbol value has the
  same step; the fix is `can_reference:False` on the object in config/symbol_addrs.txt.
- --reverse: numbers that point at a function start, at a data label, or into a sized object,
  in objects whose other address-range words are mostly symbols. The fix is a size: change or a
  reloc line in config/reloc_addrs.txt; check the C users first.

  Every .ctor piece is listed too: it holds only pointers.
- --outside: the split's symbols that fall in no section (config/undefined_syms_auto.txt) with
  the files that use them through %hi/%lo or .word. Most are byte addresses inside a labelled
  object (a field read through its own label); one at or above 16 MB, or below 0x100000, is a
  constant: ban its range in config/ignored_addrs.txt.

Each row names the object, its counts, the C declarations of it in src/ and include/, and the
words. Objects already marked can_reference:False are skipped.

    python tools/reloc_scan.py [--all] [--reverse] [--outside]
"""
import argparse
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ASM = ROOT / "asm"

DLABEL = re.compile(r"^dlabel\s+(\"[^\"]+\"|\S+)")
ENDD = re.compile(r"^enddlabel\b")
GLABEL = re.compile(r"^glabel\s+(\"[^\"]+\"|\S+)")
INSN = re.compile(r"/\*\s*[0-9A-F]+\s+([0-9A-F]{8})\s+[0-9A-F]{8}\s*\*/")
WORD = re.compile(r"/\*\s*[0-9A-F]+\s+([0-9A-F]{8})\s+([0-9A-F]{8})\s*\*/\s*\.word\s+(.+?)\s*$")
SYMATTR = re.compile(r"^\s*(\S+)\s*=\s*(0x[0-9A-Fa-f]+);\s*//(.*)$")
LO = 0x100000


def le_value(raw):
    return int.from_bytes(bytes.fromhex(raw), "little")


def code_symbols():
    """Function starts and ends from every code file (asm/ outside asm/data)."""
    funcs = []
    for path in sorted(ASM.rglob("*.s")):
        if "data" in path.relative_to(ASM).parts[:1]:
            continue
        name, first, last = None, None, None
        for line in path.read_text(errors="replace").splitlines():
            m = GLABEL.match(line)
            if m:
                if name and first is not None:
                    funcs.append((first, last + 4, name))
                name, first, last = m.group(1).strip('"'), None, None
                continue
            i = INSN.search(line)
            if i and name:
                a = int(i.group(1), 16)
                first = a if first is None else first
                last = a
        if name and first is not None:
            funcs.append((first, last + 4, name))
    return sorted(funcs)


def data_objects():
    """Yield (file, name, start, words) per dlabel; words = [(vram, value, text)]."""
    for path in sorted((ASM / "data").rglob("*.s")):
        if path.name.endswith(".bss.s"):
            continue
        name, words = None, []
        for line in path.read_text(errors="replace").splitlines():
            m = DLABEL.match(line)
            if m:
                if name and words:
                    yield path, name, words
                name, words = m.group(1).strip('"'), []
                continue
            if ENDD.match(line):
                if name and words:
                    yield path, name, words
                name, words = None, []
                continue
            w = WORD.search(line)
            if w and name:
                words.append((int(w.group(1), 16), le_value(w.group(2)), w.group(3).strip('"')))
        if name and words:
            yield path, name, words


ANYADDR = re.compile(r"/\*\s*[0-9A-F]+\s+([0-9A-F]{8})\b")


def data_label_extents():
    """[(start, end, name)] for every dlabel in asm/data (bss included), from its first line."""
    out = []
    for path in sorted((ASM / "data").rglob("*.s")):
        found, pending = [], None
        last = None
        for line in path.read_text(errors="replace").splitlines():
            m = DLABEL.match(line)
            if m:
                pending = m.group(1).strip('"')
                continue
            a = ANYADDR.search(line)
            if a:
                last = int(a.group(1), 16)
                if pending is not None:
                    found.append((last, pending))
                    pending = None
        for i, (addr, name) in enumerate(found):
            end = found[i + 1][0] if i + 1 < len(found) else (last or addr) + 4
            out.append((addr, end, name))
    return sorted(out)


def symbol_attrs():
    """name -> (address, attribute text) from config/symbol_addrs.txt."""
    out = {}
    for line in (ROOT / "config" / "symbol_addrs.txt").read_text().splitlines():
        m = SYMATTR.match(line)
        if m:
            out[m.group(1)] = (int(m.group(2), 16), m.group(3))
    return out


def c_declarations(names):
    """name -> first declaration line in src/ or include/ naming it."""
    wanted = set(names)
    found = {}
    pat = re.compile(r"\b(" + "|".join(re.escape(n) for n in wanted) + r")\b") if wanted else None
    if not pat:
        return found
    for path in list((ROOT / "src").rglob("*.[ch]*")) + list((ROOT / "include").rglob("*.h*")):
        for line in path.read_text(errors="replace").splitlines():
            if "extern" not in line and "=" not in line:
                continue
            for m in pat.finditer(line):
                found.setdefault(m.group(1), f"{path.relative_to(ROOT).as_posix()}: {line.strip()}")
    return found


def is_number_text(text):
    return text.startswith("0x") or text.lstrip("-").isdigit()


def common_step(values):
    """Largest power of two (up to 0x10000) dividing every value, or 0."""
    step = 0x10000
    while step > 4 and any(v % step for v in values):
        step >>= 1
    return step if step > 4 else 0


def forward(objs, top, show_all):
    rows = []
    for path, name, words in objs:
        syms = [(a, v, t) for a, v, t in words if not is_number_text(t)]
        if not syms:
            continue
        nums_in = [v for a, v, t in words if is_number_text(t) and LO <= v < top]
        small = sum(1 for a, v, t in words if is_number_text(t) and v < LO and v != 0)
        sym_vals = [v for a, v, t in syms]
        step = common_step(nums_in + sym_vals) if nums_in else 0
        repeats = sum(1 for i in range(1, len(words)) if words[i][2] == words[i - 1][2]
                      and not is_number_text(words[i][2]))
        stepped = 0
        for i, (a, v, t) in enumerate(words):
            if is_number_text(t):
                continue
            prev = words[i - 1][1] if i else None
            nxt = words[i + 1][1] if i + 1 < len(words) else None
            if prev is not None and nxt is not None and prev <= v <= nxt and prev < nxt:
                stepped += 1
        score = 0
        if nums_in:
            score += 3 * min(len(nums_in) / len(syms), 3)
        if step >= 0x100:
            score += 3
        score += 2 * stepped / len(syms) + repeats / len(syms)
        certain = len(nums_in) > len(syms) and step >= 0x100
        if score < 3 and not show_all:
            continue
        rows.append((certain, score, path, name, words[0][0], len(words), len(syms), len(nums_in),
                     small, step, stepped, repeats, sorted({t for a, v, t in syms})))
    rows.sort(key=lambda r: (not r[0], -r[1], r[4]))
    return rows


def reverse(objs, funcs, extents, sized, top):
    """Numbers in mostly-symbol objects (and in every .ctor piece, which holds only pointers)."""
    starts = {a: n for a, e, n in funcs}
    labels = {a: n for a, e, n in extents}
    rows = []
    for path, name, words in objs:
        in_range = [(a, v, t) for a, v, t in words if LO <= v < top]
        syms = [x for x in in_range if not is_number_text(x[2])]
        nums = [x for x in in_range if is_number_text(x[2])]
        ctor = path.name.startswith("ctor_")
        if not nums or (len(syms) < len(nums) and not ctor):
            continue
        hits = []
        for a, v, t in nums:
            if v in starts:
                hits.append((a, v, f"function start {starts[v]}"))
            elif v in labels:
                hits.append((a, v, f"data label {labels[v]}"))
            else:
                for s, (base, size) in sized.items():
                    if base < v < base + size:
                        hits.append((a, v, f"inside {s} + 0x{v - base:X}"))
                        break
                else:
                    for s, e, n in extents:
                        if s < v < e:
                            hits.append((a, v, f"inside {n} + 0x{v - s:X}"))
                            break
        if hits:
            rows.append((len(hits) / len(in_range), path, name, words[0][0], len(syms), len(nums), hits))
    rows.sort(key=lambda r: (-r[0], r[3]))
    return rows


def outside():
    """Names in config/undefined_syms_auto.txt (the split's symbols with no section) and their users."""
    path = ROOT / "config" / "undefined_syms_auto.txt"
    names = {}
    for line in path.read_text().splitlines():
        m = re.match(r"^\s*(\S+)\s*=\s*(0x[0-9A-Fa-f]+);", line)
        if m and m.group(1) != "_stack_size":
            names[m.group(1)] = int(m.group(2), 16)
    pat = re.compile(r"(?:%(?:hi|lo)\(|\.word\s+)\"?([\w.$<>]+)")
    users = {}
    for p in sorted(ASM.rglob("*.s")):
        for line in p.read_text(errors="replace").splitlines():
            for m in pat.finditer(line):
                if m.group(1) in names:
                    kind = "word" if ".word" in m.group(0) else "hi/lo"
                    users.setdefault(m.group(1), set()).add(f"{p.stem}:{kind}")
    return [(names[n], n, sorted(users.get(n, ()))) for n in sorted(names, key=names.get)]


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--all", action="store_true", help="list every object with a symbol word")
    ap.add_argument("--reverse", action="store_true", help="list numbers that look like pointers")
    ap.add_argument("--outside", action="store_true",
                    help="list symbols outside every section (undefined_syms_auto) and their users")
    args = ap.parse_args()
    if args.outside:
        rows = outside()
        for addr, name, used in rows:
            print(f"{addr:08X} {name}  <- {', '.join(used[:6]) or '(no user)'}")
        print(f"reloc_scan --outside: {len(rows)} symbols")
        return
    attrs = symbol_attrs()
    skip = {n for n, (a, t) in attrs.items() if re.search(r"can_reference:\s*(False|false|no)", t)}
    objs = [o for o in data_objects() if o[1] not in skip]
    funcs = code_symbols()
    extents = data_label_extents()
    top = max(max(e for s, e, n in funcs), max(e for s, e, n in extents))
    if args.reverse:
        sized = {}
        for n, (a, t) in attrs.items():
            m = re.search(r"size:\s*(0x[0-9A-Fa-f]+|\d+)", t)
            if m and "type:func" not in t:
                sized[n] = (a, int(m.group(1), 0))
        rows = reverse(objs, funcs, extents, sized, top)
        decl = c_declarations([r[2] for r in rows])
        for share, path, name, start, ns, nn, hits in rows:
            print(f"{start:08X} {name} ({path.name}) symbols:{ns} numbers:{nn}  {decl.get(name, '')}")
            for a, v, why in hits[:6]:
                print(f"    {a:08X} 0x{v:08X} {why}")
        print(f"reloc_scan --reverse: {len(rows)} objects")
        return
    rows = forward(objs, top, args.all)
    decl = c_declarations([r[3] for r in rows])
    for (certain, score, path, name, start, nw, ns, nn, small, step, stepped, repeats,
         symnames) in rows:
        shown = " ".join(symnames[:4]) + (f" ... ({len(symnames)})" if len(symnames) > 4 else "")
        print(f"{'certain' if certain else 'maybe':7} {score:4.1f} {start:08X} {name} ({path.name}) "
              f"words:{nw} symbols:{ns} addr-numbers:{nn} small:{small} step:0x{step:X} "
              f"stepped:{stepped} repeats:{repeats}  {shown}  {decl.get(name, '')}")
    print(f"reloc_scan: {sum(r[0] for r in rows)} certain, {sum(not r[0] for r in rows)} maybe")


if __name__ == "__main__":
    main()
