#!/usr/bin/env python3
"""The smallest asm-only game functions with no hard-functions row and no mention in the matching log.

    python tools/pick.py           the first 25, smallest first, leaving out functions whose target
                                   shows a strict open compiler difference (tools/kindscan.py)
    python tools/pick.py -n 50     the first 50
    python tools/pick.py --all     keep those too, tagged "skip D:COUNT"

A function a kindscan advisory rule marks (19) stays in, tagged "maybe D:COUNT": the build's
compiler gives that shape in some exact functions too. FOLD11 marks the units the type-folding
lane fold11 was editing when cdraft25 wrote the list (2026-11-21, `Image2D`/`Image2DBank`
types, docs/game-structs.md); drop a unit from SKIP_UNITS once no lane works on its types.
From cdraft25's worker script (build/tools-shared/worker_tools/cdraft25/pick.py).
"""
import argparse
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import kindscan  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
SKIP_UNITS = {"game_2B7750", "game_2BB7A0", "game_337FF0", "game_33D360", "game_36EB00", "game_373860",
              "game_2F5850", "game_2FC0B0", "game_300F70"}
INS = re.compile(r"\s*/\* [0-9A-F]+ ")


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("-n", type=int, default=25)
    ap.add_argument("--all", action="store_true")
    a = ap.parse_args()
    hard = (ROOT / "docs" / "hard-functions.md").read_text(encoding="utf8")
    log = (ROOT / "docs" / "matching-log.md").read_text(encoding="utf8")
    out, skipped = [], 0
    for path in sorted((ROOT / "src" / "game").glob("game_*.c")):
        u = path.stem
        lines = path.read_text(encoding="utf8").split("\n")
        for i, l in enumerate(lines):
            m = re.match(r'INCLUDE_ASM\("([^"]+)", (\w+)\);', l)
            if not m or (i > 0 and lines[i - 1].startswith("#else")):
                continue
            name = m.group(2)
            p = ROOT / m.group(1) / (name + ".s")
            if not p.exists() or name in hard or name in log:
                continue
            n = sum(1 for x in p.open(encoding="utf8", errors="replace") if INS.match(x))
            r = kindscan.scan_file(p)
            strict = {d: c for d, c in r.items() if d not in kindscan.ADVISORY}
            maybe = {d: c for d, c in r.items() if d in kindscan.ADVISORY}
            if strict and not a.all:
                skipped += 1
                continue
            tags = (["FOLD11"] if u in SKIP_UNITS else []) + (["skip " + kindscan.fmt(strict)] if strict else []) \
                + (["maybe " + kindscan.fmt(maybe)] if maybe else [])
            out.append((n, u, name, " ".join(tags)))
    for n, u, f, t in sorted(out)[:a.n]:
        print(n, u, f, t)
    if skipped:
        print(f"({skipped} left out: an open compiler difference in the target; --all lists them)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
