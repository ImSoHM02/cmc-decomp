#!/usr/bin/env python3
"""The functions the build still links from assembly, whatever objdiff scores them.

    python tools/guarded.py                 prints "UNIT NAME VRAM" for each INCLUDE_ASM
                                            function of every unit (the baseline file
                                            tools/lane/gates.sh writes), sorted
    python tools/guarded.py --list [REPORT] prints the functions REPORT (default
                                            build/report.json) scores 100% that are not
                                            matched, and why, then a count

A function is guarded when its unit's C file has it in the form
#ifdef NON_MATCHING / body / #else / INCLUDE_ASM(..., NAME); / #endif. The build links its
assembly, so whatever objdiff scores the body it is not matched (orchestrator, fprcheck1:
"matched" needs the build itself to confirm the bytes). The same holds for a bare
INCLUDE_ASM (count2): the objdiff base object can still hold a compiled copy of it, a template
member some other C body instantiates (`__dt__28igRef<19igUnsignedShortList>Fv` at 0x1ADB10,
instantiated by a guarded draft in alchemy_1911B0.c), while the build links the .s file.
Both the INCLUDE_ASM name and the label of its .s file are taken (a template member's file is
named by its address and defines the mangled name the report uses), and the address of its
first instruction, so a report name that is neither still matches by address (report address
plus the unit's base, worked out from the report's own func_XXXXXXXX and label names).
Standard library only: tools/progress.py, tools/score.py and tools/bytes_check.py use it.
"""
import json
import re
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
_INCLUDE_ASM = re.compile(r'INCLUDE_ASM\(\s*"[^"]*"\s*,\s*(\w+)\s*\);')
_GLABEL = re.compile(r'^glabel "?([^"\s,]+?)"?,?\s*$', re.M)
_VRAM = re.compile(r'^\s*/\*\s*[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\s', re.M)
_FUNC = re.compile(r'^func_([0-9A-Fa-f]{8})$')


def _asm_file(unit, stem):
    for d in ("nonmatchings", "matchings"):
        s = ROOT / "asm" / d / unit / f"{stem}.s"
        if s.is_file():
            return s
    return None


def _labels(unit, stem):
    """{name: vram or None} for the INCLUDE_ASM `stem` of `unit`: the stem and its glabel."""
    out = {stem: None}
    s = _asm_file(unit, stem)
    if s is None:
        return out
    text = s.read_text(encoding="utf-8", errors="replace")
    v = _VRAM.search(text)
    vram = int(v.group(1), 16) if v else None
    out[stem] = vram
    for g in _GLABEL.finditer(text):
        out[g.group(1)] = vram
    return out


def _source_lines(unit, source):
    src = ROOT / (source or f"src/{unit}.c")
    if not src.is_file():
        return []
    return src.read_text(encoding="utf-8", errors="replace").splitlines()


def guarded(unit, source=None):
    """Names of the guarded functions of report unit `unit` (game/game_2C3500); `source` is the
    C file relative to ROOT (default src/UNIT.c)."""
    lines = _source_lines(unit, source)
    out = set()
    for i, line in enumerate(lines):
        m = _INCLUDE_ASM.match(line.strip())
        if not m or i == 0 or lines[i - 1].strip() != "#else":
            continue
        out.update(_labels(unit, m.group(1)))
    return out


def asm_linked(unit, source=None):
    """{name: vram or None} for every INCLUDE_ASM of the unit's C file, bare or guarded."""
    out = {}
    for line in _source_lines(unit, source):
        m = _INCLUDE_ASM.match(line.strip())
        if m:
            out.update(_labels(unit, m.group(1)))
    return out


def unit_base(functions, labels):
    """The address the report's function addresses count from, or None: the most common
    vram - address over the functions whose vram a name gives (func_XXXXXXXX or a label)."""
    votes = Counter()
    for f in functions:
        m = _FUNC.match(f["name"])
        vram = int(m.group(1), 16) if m else labels.get(f["name"])
        if vram is not None and "address" in f:
            votes[vram - int(f["address"])] += 1
    return votes.most_common(1)[0][0] if votes else None


def excluded(functions, labels):
    """{name: reason} for the report functions (one unit's list) the build links from assembly:
    `labels` is asm_linked()'s map for that unit."""
    base = unit_base(functions, labels)
    vrams = {v: n for n, v in labels.items() if v is not None}
    out = {}
    for f in functions:
        if f["name"] in labels:
            out[f["name"]] = "INCLUDE_ASM " + f["name"]
        elif base is not None and "address" in f and base + int(f["address"]) in vrams:
            out[f["name"]] = f"INCLUDE_ASM {vrams[base + int(f['address'])]} at the same address"
    return out


def _units():
    return [(u["name"], u.get("metadata", {}).get("source_path"))
            for u in json.loads((ROOT / "objdiff.json").read_text())["units"]]


def all_asm():
    """{unit: {name: vram or None}} over every unit of objdiff.json."""
    return {name: asm_linked(name, src) for name, src in _units()}


def all_guarded():
    """{(unit, name)} over every unit of objdiff.json."""
    return {(name, n) for name, src in _units() for n in guarded(name, src)}


def load(path):
    """{unit: {name: vram or None}} from a file this script printed. An older file (count2's
    predecessor) has "UNIT NAME" lines for guarded functions only; they load without a vram."""
    out = {}
    for line in Path(path).read_text(encoding="utf-8").splitlines():
        parts = line.split()
        if len(parts) in (2, 3):
            vram = int(parts[2], 16) if len(parts) == 3 and parts[2] != "-" else None
            out.setdefault(parts[0], {})[parts[1]] = vram
    return out


def load_baseline(path, current):
    """load(path), or `current` (all_asm()) without the file. An older file lists only the
    guarded functions; the current source's bare INCLUDE_ASM functions are added to it, so a
    lane started before count2 counts its baseline the same way as its current report."""
    if not Path(path).is_file():
        return current
    out = load(path)
    if all(v is None for labels in out.values() for v in labels.values()):
        for unit, labels in current.items():
            merged = out.setdefault(unit, {})
            for name, vram in labels.items():
                if merged.get(name) is None:
                    merged[name] = vram
    return out


def not_matched(report, asm=None):
    """{(unit, name): reason} for the functions of `report` (parsed JSON) the build links from
    assembly; `asm` is all_asm()'s map (default: the current source)."""
    asm = all_asm() if asm is None else asm
    out = {}
    for u in report.get("units", []):
        for name, why in excluded(u.get("functions", []), asm.get(u["name"], {})).items():
            out[(u["name"], name)] = why
    return out


def main(argv):
    if argv[:1] == ["--list"]:
        path = Path(argv[1]) if len(argv) > 1 else ROOT / "build" / "report.json"
        report = json.loads(path.read_text())
        guards = all_guarded()
        full = {(u["name"], f["name"]) for u in report.get("units", []) for f in u.get("functions", [])
                if f.get("fuzzy_match_percent") == 100.0}
        rows = sorted((k, v) for k, v in not_matched(report).items() if k in full)
        for (unit, name), why in rows:
            kind = "guarded" if (unit, name) in guards else "bare"
            print(f"{unit} {name}: 100% in objdiff, {kind} {why}")
        nguard = sum(1 for k, _ in rows if k in guards)
        print(f"guarded: {len(rows)} functions at 100% linked from assembly "
              f"({nguard} guarded, {len(rows) - nguard} bare); {len(full) - len(rows)} matched")
        return 0
    if argv:
        print(__doc__)
        return 2
    for unit, labels in sorted(all_asm().items()):
        for name, vram in sorted(labels.items()):
            print(unit, name, "-" if vram is None else f"{vram:08X}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
