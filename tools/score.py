#!/usr/bin/env python3
"""Compare an objdiff report with a lane's baseline, function by function.

    python tools/score.py START REPORT [--no-detail]

START is the baseline (build/LANE/report_start.json, written by tools/lane/setup.sh)
and REPORT the current report (objdiff-cli report generate -f json). Functions are
paired by unit and address in the target object, so a rename is not a change; the
rest are then paired by name, so a function moved to another unit by a re-cut is not
a change either. One missing from the current report counts as a regression.

Prints one line per changed function ('+' better, '-' worse), then one summary line.
Exit status 1 if any function got worse, 0 otherwise. --no-detail prints only the
regressions and the summary.

"Matched functions" counts those at 100% the build links from C: not an INCLUDE_ASM of the
unit, bare or guarded under #ifdef NON_MATCHING, by name or by address (tools/guarded.py;
fprcheck1 and count2: objdiff scores the base object, not what the build links). The
baseline's INCLUDE_ASM functions are read from guarded_start.txt next to START (written with it
by tools/lane/gates.sh --baseline); without that file the current source's are used for both.
Names in START and guarded_start.txt are mapped through config/renames.tsv first, so a function
tools/rename.py renamed since the baseline is the same function, not a lost one.
"""
import argparse
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import guarded  # noqa: E402


def rename_map():
    """{old: new} from config/renames.tsv (function and data rows), so a baseline written
    before tools/rename.py applied a row pairs with the renamed function."""
    tsv = Path(__file__).resolve().parent.parent / "config" / "renames.tsv"
    out = {}
    if tsv.is_file():
        for line in tsv.read_text(encoding="utf-8").splitlines():
            parts = line.split("	")
            if len(parts) >= 3 and not line.startswith("#") and parts[2].strip() in ("function", "data"):
                out[parts[0].strip()] = parts[1].strip()
    return out


def functions(path, asm, names=None):
    """({(unit, address): (name, size, percent)}, the keys the build links from assembly);
    `asm` is guarded.all_asm()'s map; `names` ({old: new}) renames the report's functions."""
    report = json.loads(Path(path).read_text())
    if names:
        for unit in report.get("units", []):
            for f in unit.get("functions", []):
                f["name"] = names.get(f["name"], f["name"])
    skip = guarded.not_matched(report, asm)
    out, linked_asm = {}, set()
    for unit in report.get("units", []):
        for f in unit.get("functions", []):
            key = (unit["name"], f.get("address", f["name"]))
            out[key] = (f["name"], int(f.get("size", 0)), float(f.get("fuzzy_match_percent", 0.0)))
            if (unit["name"], f["name"]) in skip:
                linked_asm.add(key)
    return out, linked_asm


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("start")
    ap.add_argument("report")
    ap.add_argument("--no-detail", action="store_true", help="print only regressions and the summary")
    args = ap.parse_args()

    asm_now = guarded.all_asm()
    asm_start = guarded.load_baseline(Path(args.start).with_name("guarded_start.txt"), asm_now)
    names = rename_map()  # the baseline may predate a tools/rename.py run
    asm_start = {u: {names.get(n, n): v for n, v in labels.items()} for u, labels in asm_start.items()}
    start, asm_before = functions(args.start, asm_start, names)
    now, asm_after = functions(args.report, asm_now)
    # Functions a re-cut moved to another unit: pair the leftovers by name.
    moved = {}
    left_now = {v[0]: k for k, v in now.items() if k not in start}
    for key, (name, _, _) in start.items():
        if key not in now and name in left_now:
            moved[key] = left_now.pop(name)
    better, worse, lines = [], [], []
    for key, (name, size, before) in start.items():
        unit = key[0]
        if key not in now and key not in moved:
            worse.append(size)
            lines.append(("-", f"- {unit} {name}: {before:.2f}% -> missing from the report"))
            continue
        nkey = moved.get(key, key)
        if nkey != key:
            unit = f"{unit} (now {nkey[0]})"
        new_name, _, after = now[nkey]
        label = name if new_name == name else f"{name} (now {new_name})"
        if after > before + 1e-9:
            better.append((size, after))
            lines.append(("+", f"+ {unit} {label}: {before:.2f}% -> {after:.2f}%"))
        elif after < before - 1e-9:
            worse.append(size)
            lines.append(("-", f"- {unit} {label}: {before:.2f}% -> {after:.2f}%"))
    paired = set(moved.values())
    added = [key for key in now if key not in start and key not in paired]
    for key in added:
        name, _, after = now[key]
        lines.append(("+", f"  {key[0]} {name}: new in the report, {after:.2f}%"))

    for kind, line in lines:
        if kind == "-" or not args.no_detail:
            print(line)
    matched_before = sum(1 for k, (_, _, p) in start.items() if p == 100.0 and k not in asm_before)
    matched_now = sum(1 for k, (_, _, p) in now.items() if p == 100.0 and k not in asm_after)
    print(f"score: {len(better)} better ({sum(1 for _, p in better if p == 100.0)} now 100%), "
          f"{len(worse)} worse, {len(added)} new; matched functions {matched_before} -> {matched_now}")
    return 1 if worse else 0


if __name__ == "__main__":
    sys.exit(main())
