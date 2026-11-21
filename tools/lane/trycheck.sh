#!/usr/bin/env bash
# usage: bash tools/lane/trycheck.sh UNIT FUNC [DRAFT]   (UNIT as game/game_2B2C00)
# Builds the linked object build/src/UNIT.c.o with FUNC's draft bare (its guarded region, or
# DRAFT, a try.sh block file, in place of its INCLUDE_ASM line: tools/lane/bare.py), runs
# equiv_check, behav_check and defuse_check on FUNC against that object (--object), prints
# their lines, then restores src/UNIT.c and rebuilds the object. The objdiff base object can
# inline a same-unit callee that the linked object calls (docs/toolchain.md 5.6): this judges
# the code that links. The checkers' data addresses come from the last full link's map.
# The last line is "TRYCHECK END".
set -u
cd "$(dirname "$0")/../.."
VENV=build/tools-shared/venv
if [[ -x "$VENV/Scripts/python.exe" ]]; then
    PY="$VENV/Scripts/python.exe"; NINJA="${NINJA:-$VENV/Scripts/ninja.exe}"
else
    PY="$VENV/bin/python"; NINJA="${NINJA:-$VENV/bin/ninja}"
fi
# NINJA overrides the venv's ninja: the main checkout's merge passes NINJA=ninja, the one that
# wrote its build log (a lane's 1.13 and main's 1.12 do not share a log).
if [[ $# -lt 2 || $# -gt 3 || ! -f "src/$1.c" ]]; then
    echo "usage: bash tools/lane/trycheck.sh UNIT FUNC [DRAFT]   (src/UNIT.c must exist)"
    exit 2
fi
unit=$1; func=$2; draft=${3:-}
src=src/$unit.c
obj=build/$src.o
dir=build/try
mkdir -p "$dir"
orig=$dir/$(basename "$unit").c.tcorig
if [[ -e "$orig" ]]; then
    echo "error: $orig exists: an earlier trycheck was stopped before it could restore $src."
    exit 2
fi
cp "$src" "$orig"
cleanup() {
    local n
    for n in 1 2 3 4 5 6; do
        if cp "$orig" "$src" 2>/dev/null; then
            rm -f "$orig"
            "$NINJA" -j2 "$obj" > "$dir/trycheck.restore.log" 2>&1
            echo "restored $src (ninja $?)"
            echo "TRYCHECK END"
            return
        fi
        sleep 1
    done
    echo "error: could not restore $src from $orig; copy it back by hand, then delete $orig."
}
trap cleanup EXIT
trap 'exit 130' INT TERM

"$PY" tools/lane/bare.py "$unit" "$func" ${draft:+"$draft"} || exit 1
"$NINJA" -j2 "$obj" > "$dir/trycheck.cc.log" 2>&1
r=$?
echo "ninja $r"
if [[ $r -ne 0 ]]; then
    grep -B1 -A2 "Error: " "$dir/trycheck.cc.log" | head -20 | cut -c1-160
    exit 1
fi
for c in equiv_check behav_check defuse_check; do
    echo "== $c"
    "$PY" "tools/$c.py" --unit "$unit" --function "$func" --object "$obj" 2>&1 | tail -25
done
