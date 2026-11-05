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
"""
import argparse
import json
import sys
from pathlib import Path


def functions(path):
    report = json.loads(Path(path).read_text())
    out = {}
    for unit in report.get("units", []):
        for f in unit.get("functions", []):
            key = (unit["name"], f.get("address", f["name"]))
            out[key] = (f["name"], int(f.get("size", 0)), float(f.get("fuzzy_match_percent", 0.0)))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("start")
    ap.add_argument("report")
    ap.add_argument("--no-detail", action="store_true", help="print only regressions and the summary")
    args = ap.parse_args()

    start, now = functions(args.start), functions(args.report)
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
    matched_before = sum(1 for _, _, p in start.values() if p == 100.0)
    matched_now = sum(1 for _, _, p in now.values() if p == 100.0)
    print(f"score: {len(better)} better ({sum(1 for _, p in better if p == 100.0)} now 100%), "
          f"{len(worse)} worse, {len(added)} new; matched functions {matched_before} -> {matched_now}")
    return 1 if worse else 0


if __name__ == "__main__":
    sys.exit(main())
