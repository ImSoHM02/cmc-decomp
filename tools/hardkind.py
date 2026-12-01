#!/usr/bin/env python3
"""Sort the rows of docs/hard-functions.md into one fixed kind each, from their text.

    python tools/hardkind.py              # write docs/hard-kinds.tsv, print the counts
    python tools/hardkind.py --count      # the counts only (nothing written)
    python tools/hardkind.py --list KIND  # the rows of one kind: unit, function, difference, line

Kinds:
  colour    registers only (colouring, a swap, one register for another)
  sched     instruction order (scheduling, loads or stores in another order)
  slot      delay-slot fill, `nop`s
  stack     frame size or stack slot layout, spills
  compiler  a numbered known compiler difference (matching-notes "Known compiler
            differences"); its number goes in the difference column
  type      a missing or wrong type, field or name (sign or zero extension, masks)
  struct    a construct or ruling question (loops, switch, inline, fakematch, stand-in)
  depends   waits on another function, a rename or a type elsewhere
  unknown   nothing above found
A row's Status cell may start with "kind: KIND" (or "kind: compiler N", N such as 33b); that tag is
read first, then the last such tag later in the cell (a later lane's note).
Then the overrides at the top of docs/hard-kinds.tsv ("override<TAB>FUNCTION<TAB>KIND[<TAB>N]",
FUNCTION being the first function the row names), kept when the file is written again. Then the
rules: a numbered difference (or `cvt.w.s`, difference 7) in the row's "Left" cell, then in its
"The diff showed" cell; then, in the Left cell, the diff cell and the whole row, a wait, a delay
slot or `nop`, the stack, registers, order, types, constructs and dependencies; registers count as `colour` only when the same text names no order, slot,
stack or type. Register names are read with scratch paths removed (`build/LANE/t4.txt`, a bare try
file such as `a8.txt`), so a file name is never a register. The table's line numbers move as lanes edit rows: write the file again first.
--scan [TSV] (default build/kindscan.tsv, from tools/kindscan.py --report): a row the rules leave
`unknown` takes `compiler N` when one of its functions' targets shows a strict open difference
(N as kindscan names it, 33b included). The file it writes then depends on a build file: run
tools/kindscan.py --report first, and say so when committing docs/hard-kinds.tsv.
A guarded row's "equivalence: static" or "equivalence: runtime (SCENARIO)" tag in its Status
cell (after the kind tag) is left out before the kind is read; level() returns it, and
tools/fnindex.py uses that to count the guarded functions by level.
"""
import argparse
import re
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
MD = ROOT / "docs" / "hard-functions.md"
TSV = ROOT / "docs" / "hard-kinds.tsv"
KINDS = ["colour", "sched", "slot", "stack", "compiler", "type", "struct", "depends", "unknown"]
HEADER = """# docs/hard-kinds.tsv: one line per docs/hard-functions.md row, written by tools/hardkind.py.
# Overrides (hand-edited, kept when the file is written again): "override<TAB>FUNCTION<TAB>KIND[<TAB>N]",
# FUNCTION the first function the row names. A row's own "kind: KIND" Status tag still wins.
"""

COMPILER = re.compile(r"(?:known )?(?:compiler )?difference(?:s)? (\d+)|\bkd ?(\d+)\b|\bdiff(?:erence)? #?(\d+)\b",
                      re.I)
# Named known differences, for rows that describe one without its number.
NAMED = [(re.compile(r"`cvt\.w\.s`|\bfptosi\b"), "7"),
         (re.compile(r"recursion inlined|inlines the recursion", re.I), "17"),
         (re.compile(r"byte struct copy|4-byte `u8` struct cop", re.I), "14"),
         (re.compile(r"`this` in a stack slot|constructor `this` slot", re.I), "11")]
ONLY = re.compile(r"\b(registers?|colou?ring|colou?r) only\b", re.I)
SLOT = re.compile(r"delay[- ]slot|branch slot|\bslot fill|`nop`|\bnops?\b|\bpads?\b|padding|\bbeql|branch-likely", re.I)
STACK = re.compile(r"\bstack\b|\bframe\b|\bspill|\$sp\b|\bsp\)|stack slot|slot layout", re.I)
COLOUR = re.compile(r"\bregisters?\b|colou?r|\bswapped\b|\bswap\b|allocat", re.I)
REGNAME = re.compile(r"\$?\b[astv][0-9]\b|\$f\d+")
# Scratch paths a row may still carry (`build/LANE/t4.txt`, a bare try file `a8.txt`, a build
# object): removed before REGNAME reads the text, so a file named like a register is no register.
SCRATCH = re.compile(r"`?\bbuild/[^\s`|;,)]*`?|\b[\w-]+\.(?:txt|chk|sh|o)\b")
SCHED = re.compile(r"schedul|\border\b|\bordering\b|reorder|\bhoist", re.I)
TYPE = re.compile(r"\btypes?\b|\btyped\b|sign[- ]?ext|zero[- ]?ext|\bextension\b|\bandi\b|\bmask|\bsigned\b|"
                  r"unsigned|\bfield\b|\bname[sd]?\b|signature|prototype|struct (layout|type)", re.I)
STRUCT = re.compile(r"\bloops?\b|unroll|\bswitch\b|jump table|\binline|\bruling\b|construct|fakematch|stand-in|"
                    r"\bgoto\b|\bwhile\b|\bfor\b|\bcondition|\bbranch(es)?\b|\bfloat temporar|cfg|"
                    r"\bshape\b|\bform\b|propagat", re.I)
# Read in the Next and Status cells only: "Wait for loops.", "waits on func_X", "blocked by".
DEPENDS = re.compile(r"(?<![-\w])(waits?|waiting)(?![-\w])|\bdepends on\b|\bblocked\b|\bheld by\b|"
                     r"\bneeds? `?\w+`? (typed|renamed|matched|exact)", re.I)
ON = re.compile(r"func_[0-9A-F]{8}|__\w+F|\brenam|\btyped\b|\bmatched\b|\bmerge", re.I)  # what it waits on
# A guarded row's equivalence level in its Status cell: "equivalence: static" or
# "equivalence: runtime (tests/behaviour/NAME)", with the separator after it.
TAG = re.compile(r"\bkind:\s*(\w+)(?:\s+(\d+b?)\b)?")
LEVEL = re.compile(r"\bequivalence:\s*(static|runtime)\b(?:\s*\(([^)]*)\))?\s*[;,.]?\s*")


def compiler(t):
    m = COMPILER.search(t)
    if m:
        return "compiler", next(g for g in m.groups() if g)
    for r, n in NAMED:
        if r.search(t):
            return "compiler", n
    return None


def classify_text(t, left=False):
    """(kind, number) from one piece of text, or None (numbered differences: compiler()).
    Bare register names count as registers only in the short Left cell."""
    if ONLY.search(t):
        return "colour", ""
    has = {k: bool(r.search(t)) for k, r in
           (("slot", SLOT), ("stack", STACK), ("colour", COLOUR), ("sched", SCHED), ("type", TYPE),
            ("struct", STRUCT))}
    has["colour"] |= left and bool(REGNAME.search(SCRATCH.sub(" ", t)))
    for k in ("slot", "stack"):
        if has[k]:
            return k, ""
    if has["colour"] and not (has["sched"] or has["type"] or has["struct"]):
        return "colour", ""
    for k in ("sched", "type", "struct", "colour"):
        if has[k]:
            return k, ""
    return None


def cells(line):
    c = [x.strip() for x in line.strip().strip("|").split(" | ")]
    return c


def functions(cell):
    # The names before the description in parentheses: "`func_X` (what it does, `other`)".
    cut = re.search(r"\s\(", cell)
    names = re.findall(r"`([^`]+)`", cell[:cut.start()] if cut else cell)
    names = [n for n in names if re.match(r"^[\w:~]+$", n)]
    return names or [cell.split()[0] if cell.split() else "?"]


def read_overrides():
    out = {}
    if TSV.exists():
        for l in TSV.read_text(encoding="utf8").splitlines():
            p = l.split("\t")
            if p[0] == "override" and len(p) >= 3 and p[2] in KINDS:
                out[p[1]] = (p[2], p[3] if len(p) > 3 else "")
    return out


def rows():
    section = ""
    for n, l in enumerate(MD.read_text(encoding="utf8").splitlines(), 1):
        if l.startswith("## "):
            section = l[3:].strip()
        if not l.startswith("| ") or l.startswith("| Unit ") or l.startswith("|---"):
            continue
        c = cells(l)
        if len(c) < 3:
            continue
        yield n, section, c, l


def level(status):
    """The equivalence level a Status cell names: ("static", ""), ("runtime", SCENARIO) or None."""
    m = LEVEL.search(status)
    if not m:
        return None
    return m.group(1), (m.group(2) or "").strip()


def classify(section, c, line, overrides):
    # The equivalence tag says nothing about the kind: read the row without it.
    c = c[:-1] + [LEVEL.sub("", c[-1]).strip()]
    line = LEVEL.sub("", line)
    funcs = functions(c[1])
    status = c[-1]
    m = TAG.match(status)
    if m and m.group(1) in KINDS:
        return m.group(1), m.group(2) or "", "tag"
    # A later note in the Status cell may name the kind ("...; nearmiss1: kind: colour"): the last wins.
    tags = [t for t in TAG.finditer(status) if t.group(1) in KINDS]
    if tags:
        return tags[-1].group(1), tags[-1].group(2) or "", "tag"
    if funcs[0] in overrides:
        return (*overrides[funcs[0]], "override")
    if section.startswith("Fakematch") or section.startswith("Original-code"):
        return "struct", "", "section"
    pieces = [c[2], c[4] if len(c) > 5 else "", line]
    for p, where in zip(pieces[:2], ("left", "diff")):
        r = compiler(p)
        if r:
            return (*r, where)
    tail = c[-2:] if len(c) > 5 else c[-1:]
    if any(re.match(r"\W*(?:" + DEPENDS.pattern + ")", t, re.I) and ON.search(t) for t in tail):
        return "depends", "", "next"
    for p, where in zip(pieces, ("left", "diff", "row")):
        r = classify_text(p, where == "left") or (compiler(p) if where == "row" else None)
        if r:
            return (*r, where)
    return "unknown", "", "rule"


def read_scan(path):
    """function -> first strict difference tools/kindscan.py --report found in its target."""
    sys.path.insert(0, str(ROOT / "tools"))
    import kindscan
    out = {}
    lines = Path(path).read_text(encoding="utf8").splitlines()
    head = lines[0].split("	")
    for l in lines[1:]:
        p = dict(zip(head, l.split("	")))
        hits = [d for d in kindscan.DIFFS if p.get(d) and d not in kindscan.ADVISORY]
        if hits and p["state"] != "exact":
            out[p["function"]] = hits[0]
    return out


def table(scan=None):
    ov = read_overrides()
    out = []
    for n, section, c, l in rows():
        kind, num, how = classify(section, c, l, ov)
        fns = functions(c[1])
        if kind == "unknown" and scan:
            hit = next((scan[f] for f in fns if f in scan), None)
            if hit:
                kind, num, how = "compiler", hit, "scan"
        out.append((c[0], ",".join(fns), kind, num, n, how))
    return out, ov


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--count", action="store_true")
    ap.add_argument("--list", metavar="KIND", choices=KINDS)
    ap.add_argument("--scan", nargs="?", const=str(ROOT / "build" / "kindscan.tsv"), metavar="TSV")
    a = ap.parse_args()
    t, ov = table(read_scan(a.scan) if a.scan else None)
    if a.list:
        for unit, fn, kind, num, n, how in t:
            if kind == a.list:
                print(f"{n:5}  {unit}  {fn}" + (f"  difference {num}" if num else "") + f"  ({how})")
        return 0
    cnt = Counter(r[2] for r in t)
    print(f"{len(t)} rows: " + ", ".join(f"{k} {cnt[k]}" for k in KINDS))
    if a.count:
        return 0
    lines = [HEADER]
    lines += [f"override\t{f}\t{k}" + (f"\t{n}" if n else "") + "\n" for f, (k, n) in sorted(ov.items())]
    lines.append("unit\tfunction\tkind\tdifference\tline\n")
    lines += [f"{u}\t{f}\t{k}\t{num}\t{n}\n" for u, f, k, num, n, _ in t]
    TSV.write_text("".join(lines), encoding="utf8", newline="\n")
    print(f"written {TSV.relative_to(ROOT)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
