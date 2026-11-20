#!/usr/bin/env bash
# A lane's quick OK build: `nice -n 19 bash tools/lane/ok.sh` from anywhere.
#
# Runs configure.py, which splits again only when what the split reads changed
# (tools/split_key.py: config, the original, and each src/ file's function, INCLUDE_ASM and
# INCLUDE_RODATA names); a split keeps the mtime of every unchanged file, so only units whose
# asm changed rebuild. Then builds build/SLUS_209.40.ok with the venv's ninja at -j2 and
# prints the check's line. It uses the venv's ninja on purpose: an older ninja on the PATH
# (1.12) finds the venv ninja's version 7 build log "too new", deletes it, and then rebuilds
# every object. Prints the time of each step; exits with ninja's code.
set -u -o pipefail
cd "$(dirname "$0")/../.."
VENV=build/tools-shared/venv
if [[ -x "$VENV/Scripts/python.exe" ]]; then
    PY="$VENV/Scripts/python.exe"; NINJA="$VENV/Scripts/ninja.exe"
else
    PY="$VENV/bin/python"; NINJA="$VENV/bin/ninja"
fi
t0=$(date +%s)
"$PY" configure.py | grep -v '^wrote build.ninja' || { echo "OK.SH: configure.py failed"; exit 1; }
t1=$(date +%s)
"$NINJA" -j2 build/SLUS_209.40.ok > build/ok.log 2>&1
rc=$?
t2=$(date +%s)
grep -c '^\[.*\] CC src/' build/ok.log | sed 's/^/compiled units: /'
tail -1 build/ok.log
echo "OK.SH: configure $((t1 - t0)) s, ninja $((t2 - t1)) s, exit $rc (log build/ok.log)"
exit $rc
