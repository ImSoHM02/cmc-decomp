#!/usr/bin/env python3
"""The functions whose C body is still under the guard.

    python tools/guarded.py            prints "UNIT NAME" for each, sorted

A function is guarded when its unit's C file has it in the form
#ifdef NON_MATCHING / body / #else / INCLUDE_ASM(..., NAME); / #endif. The build links its
assembly, so whatever objdiff scores the body it is not matched (orchestrator, fprcheck1:
"matched" needs the build itself to confirm the bytes). Both the INCLUDE_ASM name and the
label of its .s file are given (a template member's file is named by its address and defines
the mangled name the report uses). Standard library only: tools/progress.py and
tools/score.py use it.
"""
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
_INCLUDE_ASM = re.compile(r'INCLUDE_ASM\(\s*"[^"]*"\s*,\s*(\w+)\s*\);')
_GLABEL = re.compile(r'^glabel "?([^"\s,]+?)"?,?\s*$', re.M)


def guarded(unit, source=None):
    """Names of the guarded functions of report unit `unit` (game/game_2C3500); `source` is the
    C file relative to ROOT (default src/UNIT.c)."""
    src = ROOT / (source or f"src/{unit}.c")
    out = set()
    if not src.is_file():
        return out
    lines = src.read_text(encoding="utf-8", errors="replace").splitlines()
    for i, line in enumerate(lines):
        m = _INCLUDE_ASM.match(line.strip())
        if not m or i == 0 or lines[i - 1].strip() != "#else":
            continue
        out.add(m.group(1))
        for d in ("nonmatchings", "matchings"):
            s = ROOT / "asm" / d / unit / f"{m.group(1)}.s"
            if s.is_file():
                g = _GLABEL.search(s.read_text(encoding="utf-8", errors="replace"))
                if g:
                    out.add(g.group(1))
                break
    return out


def all_guarded():
    """{(unit, name)} over every unit of objdiff.json."""
    cfg = json.loads((ROOT / "objdiff.json").read_text())
    out = set()
    for u in cfg["units"]:
        src = u.get("metadata", {}).get("source_path")
        for n in guarded(u["name"], src):
            out.add((u["name"], n))
    return out


def load(path):
    """{(unit, name)} from a file this script printed."""
    out = set()
    for line in Path(path).read_text(encoding="utf-8").splitlines():
        parts = line.split()
        if len(parts) == 2:
            out.add((parts[0], parts[1]))
    return out


if __name__ == "__main__":
    for unit, name in sorted(all_guarded()):
        print(unit, name)
    sys.exit(0)
