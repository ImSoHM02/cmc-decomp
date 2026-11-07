#!/usr/bin/env bash
# Take every exact function of one C unit out of its NON_MATCHING guard that links with its
# data (tools/unguard.py), then build and check the executable.
#
#   bash tools/unguard_loop.sh UNIT REPORT [unguard.py args...]
#
# UNIT is a source path under src/ without .c (alchemy/alchemy_1027D0), REPORT an objdiff
# report of the current source (a lane's build/LANE/report.json from its gates). Each round
# starts from the source as it was when the loop started (a copy in build/unguard/), runs
# tools/unguard.py with every earlier round's build log as --log and builds the unit's object;
# while tools/cc.py stops on data sections with no address in the original, their users (and
# for a vtable its class's getMeta) stay guarded in the next round. Then it builds and checks
# the executable; the last line is the check's OK or FAIL line. Logs: build/unguard/.
set -u
cd "$(dirname "$0")/.."
if [[ $# -lt 2 ]]; then
    echo "usage: bash tools/unguard_loop.sh UNIT REPORT [unguard.py args...]"
    exit 2
fi
VENV=build/tools-shared/venv
if [[ -x "$VENV/Scripts/python.exe" ]]; then
    PY="$VENV/Scripts/python.exe"; NINJA="$VENV/Scripts/ninja.exe"
else
    PY="$VENV/bin/python"; NINJA="$VENV/bin/ninja"
fi
unit=$1; report=$2; shift 2
src=src/$unit.c
base=$(basename "$unit")
dir=build/unguard
mkdir -p "$dir"
cp "$src" "$dir/$base.c.orig"
logs=()
for n in 1 2 3 4 5 6 7 8; do
    cp "$dir/$base.c.orig" "$src"
    "$PY" tools/unguard.py "$unit" "$report" --log "${logs[@]}" "$@" > "$dir/$base.txt"
    head -1 "$dir/$base.txt"
    log=$dir/${base}_$n.log
    "$NINJA" "build/$src.o" > "$log" 2>&1
    if ! grep -q "no address in the original" "$log"; then
        grep -n "Error\|FAILED" "$log" | head -5
        break
    fi
    echo "  round $n: $(grep -c 'no address in the original' "$log") sections without an address"
    logs+=("$log")
done
"$NINJA" build/SLUS_209.40.ok 2>&1 | grep -E "^(OK|FAIL)|error" | cut -c1-200 | tail -5
