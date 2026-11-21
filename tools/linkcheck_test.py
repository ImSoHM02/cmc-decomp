#!/usr/bin/env python3
"""Tests for config/linkcheck.txt's two sides (ruling linkcheck1).

    python tools/linkcheck_test.py

1. The gates: mipsfn.KnownFindings gives a listed function LINKED in equiv_check,
   behav_check and defuse_check whatever its verdict on the objdiff base object, no LINKED
   with --object (linked=False), and --no-detail hides the line (KnownFindings.selftest()).
2. tools/linkcheck.sh, with a stand-in for tools/lane/trycheck.sh (LINKCHECK_TRYCHECK) that
   prints one verdict line: EXIT 0 for OK, NOTE, KNOWN and SKIP; EXIT 1 for WARN, SOFT, HIT and
   LINKED, a failed compile, and a trial with no "TRYCHECK END".
Needs bash (Git's bash on Windows). Writes only to a temporary folder and build/try/linkcheck_N.txt.
"""
import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import mipsfn  # noqa: E402


def find_bash():
    """Git's bash on Windows (the PATH's first bash there can be WSL's, which cannot read F:/
    paths); bash elsewhere."""
    if os.name == "nt":
        git = shutil.which("git")
        if git:
            for up in Path(git).resolve().parents:
                for c in (up / "bin" / "bash.exe", up / "usr" / "bin" / "bash.exe"):
                    if c.exists():
                        return str(c)
    return "bash"


FAKE = """#!/usr/bin/env bash
echo "ninja ${FAKE_NINJA:-0}"
echo "== equiv_check"
echo "$FAKE_VERDICT $1 $2 90.0%: fake"
[[ -n "${FAKE_NO_END:-}" ]] || echo "TRYCHECK END"
"""

CASES = [  # (verdict, extra environment, expected exit code)
    ("OK", {}, 0), ("NOTE", {}, 0), ("KNOWN", {}, 0), ("SKIP", {}, 0),
    ("WARN", {}, 1), ("SOFT", {}, 1), ("HIT", {}, 1), ("LINKED", {}, 1),
    ("OK", {"FAKE_NINJA": "1"}, 1), ("OK", {"FAKE_NO_END": "1"}, 1),
]


def main():
    failed = 0
    bad = mipsfn.KnownFindings.selftest()
    print(f"{'FAIL' if bad else 'ok  '} KnownFindings: LINKED and gate_known.txt"
          + (": " + "; ".join(bad) if bad else ""))
    failed += bool(bad)
    with tempfile.TemporaryDirectory(prefix="linkcheck_") as tmp:
        fake, lst = Path(tmp) / "trycheck.sh", Path(tmp) / "list.txt"
        fake.write_text(FAKE, encoding="utf-8", newline="\n")
        lst.write_text("# comment\n\ngame/game_X f\n", encoding="utf-8", newline="\n")
        for verdict, extra, want in CASES:
            env = dict(os.environ, LINKCHECK_TRYCHECK=fake.as_posix(), FAKE_VERDICT=verdict, **extra)
            r = subprocess.run([find_bash(), (ROOT / "tools" / "linkcheck.sh").as_posix(), lst.as_posix()],
                               env=env, capture_output=True, text=True)
            lines = r.stdout.splitlines()
            ok = r.returncode == want and lines[-1:] == [f"EXIT {want}"] \
                and any(l.startswith("LINKCHECK: 1 checked") for l in lines)
            name = verdict + "".join(f" {k}={v}" for k, v in extra.items())
            print(f"{'ok  ' if ok else 'FAIL'} linkcheck.sh {name}: exit {r.returncode}, want {want}"
                  + ("" if ok else f": {r.stdout!r} {r.stderr!r}"))
            failed += not ok
    print(f"linkcheck_test: {len(CASES) + 1 - failed}/{len(CASES) + 1} passed")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
