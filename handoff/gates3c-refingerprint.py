#!/usr/bin/env python3
"""Regenerate the gate_known proposals of lane gates3c from a run of the gates.

    python handoff/gates3c-refingerprint.py [--report build/LANE/report.json] [--out FILE] [--apply]

Runs equiv, behav and defuse over the report with config/gate_known.txt as it stands. The new
decoder moves fingerprints, so entries print as failures with their new fingerprint:

    ## REMOVE    entries the gate says pass now (full lines)
    ## REPLACE   `# was: <old line>` then the same line with the new fingerprint
    ## ADD       the real findings this lane reported (OPEN below), so the merge stays green
                 until a lane fixes them; any other finding without an entry is a comment for a
                 person to read, with the function and the gate's text

--out appends nothing: it overwrites FILE. --apply rewrites config/gate_known.txt for a local
check; it is meant for a checkout you then restore or commit on purpose. Reasons are kept as
they are, except the few in REASONS.
"""
import argparse
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
KNOWN = ROOT / "config" / "gate_known.txt"
GATES = {"equiv": "tools/equiv_check.py", "behav": "tools/behav_check.py", "defuse": "tools/defuse_check.py"}
FP = re.compile(r"^(WARN|HIT) (\S+) (\S+?)(?: [\d.]+%)? \[fp ([0-9a-f]+)(?:; config/gate_known\.txt:(\d+) lists ([0-9a-f]+):[^\]]*)?\]: (.*)$")
GONE = re.compile(r"^NOTE config/gate_known\.txt:(\d+) (\S+) (\S+): the gate passes now")
TODAY = "2026-11-08"
TABLES = ("REAL, open (gates3c): the game's table at D_0049BB80+0x3DC is bytes (lbu, sb, stride 1) and the one at "
          "+0x3F4 halfwords (sh, stride 2); ours declares D_0049BF5C u16[8] and D_0049BF74 s32[8], so its stores "
          "run over the next table. Remove when fixed")
# new reasons for entries that stay
REASONS = {
    ("equiv", "game/game_2FC0B0:func_002FF0F0"): TABLES,
    ("equiv", "game/game_2FC0B0:func_002FF220"): TABLES,
    ("equiv", "game/game_32B1C0:func_0032C250"): "fptosi call against the game's inline cvt.w.s (game5). The narrowing around it "
                                                 "is to s16, not s64: see the behav entry (gates3c)",
}
# real findings the gates now see, listed so the merge stays green until a lane fixes them
OPEN = {
    ("behav", "game/game_2BFB00:func_002C1500"):
        "REAL, open (gates3c): the game sign-extends the 16-bit value (dsll32, dsra32 16) before cvt.s.w; 2.3 drops "
        "it for `s16 value = ...; f32 f = value`, so a value of 0x8000 or more gives another float. Remove when fixed",
    ("behav", "game/game_2FC0B0:func_002FF0F0"): TABLES,
    ("behav", "game/game_2FC0B0:func_002FF220"): TABLES,
    ("behav", "game/game_32B1C0:func_0032C250"):
        "REAL, open (gates3c): the game narrows x / 10 and z / 10 to s16 for func_0032B620 (dsll32, dsra32 16); ours "
        "passes the int. The prototype's two parameters are s16. Remove when fixed",
    ("equiv", "game/game_32B1C0:func_0032C2A0"):
        "REAL, open, harmless here (gates3c): `rand() % 100 < state->unk0E` reads the field lhu, the game lh, and this "
        "function keeps it in 0..100; the field is s16 in the game. Remove when fixed",
}


def python():
    venv = ROOT / "build/tools-shared/venv/Scripts/python.exe"
    return str(venv) if venv.exists() else sys.executable


def run(gate, script, report):
    cmd = [python(), script] + (["--report", report] if report else [])
    r = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True, encoding="utf-8", errors="replace")
    return r.stdout.splitlines()


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--report")
    ap.add_argument("--out")
    ap.add_argument("--apply", action="store_true")
    args = ap.parse_args()
    lines = KNOWN.read_text(encoding="utf-8").splitlines()
    remove, replace, add = {}, {}, []
    for gate, script in GATES.items():
        for row in run(gate, script, args.report):
            m = GONE.match(row)
            if m and m.group(2) == gate:
                remove[int(m.group(1))] = lines[int(m.group(1)) - 1]
                continue
            m = FP.match(row)
            if not m:
                continue
            _, unit, func, fp, n, old, text = m.groups()
            key = (gate, f"{unit}:{func}")
            if n and lines[int(n) - 1].split()[0] == gate:
                line = lines[int(n) - 1].replace(old, fp, 1)
                if key in REASONS:
                    line = "  ".join(line.split(None, 4)[:4] + [REASONS[key]])
                replace[int(n)] = (lines[int(n) - 1], line)
            elif key in OPEN:
                add.append(f"{gate}  {unit}:{func}  {fp}  {TODAY}  {OPEN[key]}")
            else:
                add.append(f"# to read, no entry proposed: {gate}  {unit}:{func}  {fp}  {text[:300]}")
    out = ["## REMOVE"] + [remove[k] for k in sorted(remove)] + ["", "## REPLACE"]
    for k in sorted(replace):
        out += [f"# was: {replace[k][0]}", replace[k][1]]
    out += ["", "## ADD"] + sorted(add)
    text = "\n".join(out) + "\n"
    if args.out:
        Path(args.out).write_text(text, encoding="utf-8", newline="\n")
    else:
        sys.stdout.write(text)
    if args.apply:
        new = []
        for i, line in enumerate(lines, 1):
            if i in remove:
                continue
            new.append(replace[i][1] if i in replace else line)
        new += [a for a in sorted(add) if not a.startswith("#")]
        KNOWN.write_text("\n".join(new) + "\n", encoding="utf-8", newline="\n")
    print(f"{len(remove)} to remove, {len(replace)} to replace, {len(add)} without an entry", file=sys.stderr)


if __name__ == "__main__":
    main()
