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
# First, if an INCLUDE_ASM line names a .s file missing from asm/nonmatchings/ (a split older
# than the source), it runs configure.py --split, and stops with a FAIL line naming the files if
# that does not help. A round whose unit build fails for another reason restores the source.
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

# The .s file of every INCLUDE_ASM line, missing when the split is older than the source: a
# function that was C at the last split has its file in asm/matchings/, and a renamed one (a
# try that changed config/symbol_addrs.txt) its old name. Split again then (the split only
# rewrites asm/ and linker/ from config/ and src/, so it is safe to repeat), and stop before
# touching the source if a file is still missing.
missing_asm() {
    grep -oE '^[[:space:]]*INCLUDE_ASM\("[^"]+",[[:space:]]*[^)[:space:]]+[[:space:]]*\)' "$src" |
        sed -E 's/^[[:space:]]*INCLUDE_ASM\("([^"]+)",[[:space:]]*([^)[:space:]]+).*/\1\/\2.s/' |
        while read -r f; do
            [[ "$f" == asm/nonmatchings/* && -f "$f" ]] || echo "$f"
        done
}
miss=$(missing_asm)
if [[ -n "$miss" ]]; then
    echo "  split: $(echo "$miss" | wc -l) INCLUDE_ASM files missing, e.g. $(echo "$miss" | head -1); running configure.py --split"
    "$PY" configure.py --split > "$dir/${base}_split.log" 2>&1 || { tail -3 "$dir/${base}_split.log"; echo "FAIL: configure.py --split failed, see $dir/${base}_split.log"; exit 1; }
    miss=$(missing_asm)
    if [[ -n "$miss" ]]; then
        echo "$miss" | sed 's/^/  still missing: /' | head -20
        echo "FAIL: INCLUDE_ASM lines of $src name no .s file after a split (a name not in config/symbol_addrs.txt?); source untouched"
        exit 1
    fi
fi

cp "$src" "$dir/$base.c.orig"
logs=()
for n in 1 2 3 4 5 6 7 8; do
    cp "$dir/$base.c.orig" "$src"
    "$PY" tools/unguard.py "$unit" "$report" --log "${logs[@]}" "$@" > "$dir/$base.txt"
    head -1 "$dir/$base.txt"
    log=$dir/${base}_$n.log
    "$NINJA" "build/$src.o" > "$log" 2>&1
    if ! grep -q "no address in the original" "$log"; then
        if grep -n "Error\|FAILED" "$log" | head -5 | grep .; then
            # Any other failure: put the source back so no function is left outside its guard.
            cp "$dir/$base.c.orig" "$src"
            echo "  round $n: the unit does not build; $src restored from $dir/$base.c.orig"
        fi
        break
    fi
    echo "  round $n: $(grep -c 'no address in the original' "$log") sections without an address"
    logs+=("$log")
done
"$NINJA" build/SLUS_209.40.ok 2>&1 | grep -E "^(OK|FAIL)|error" | cut -c1-200 | tail -5
