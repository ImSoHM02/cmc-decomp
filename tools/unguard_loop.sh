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
# If the executable is no longer byte-identical, every guard goes back; when several functions
# were taken out it retries them one at a time in source order, keeping out of the guard only
# those that leave the image identical. Each function put back gets a "kept guarded NAME: why"
# line, and the last line is the final check's.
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

check() {  # build and check the executable; status 0 when the check's last line is OK
    "$NINJA" build/SLUS_209.40.ok 2>&1 | grep -E "^(OK|FAIL)|error" | cut -c1-200 | tail -5 > "$dir/${base}_check.txt"
    tail -1 "$dir/${base}_check.txt" | grep -q "^OK"
}
if check; then
    cat "$dir/${base}_check.txt"
    exit 0
fi

# The image changed. Names (glabel) of the functions this run took out of their guard: the
# INCLUDE_ASM lines of the original source that the new one lost.
names_of() {
    grep -oE '^INCLUDE_ASM\("[^"]+",[[:space:]]*\w+[[:space:]]*\);' "$1" |
        sed -E 's/^INCLUDE_ASM\("([^"]+)",[[:space:]]*(\w+).*/\1\/\2/' | sort
}
taken=()
while read -r stem; do
    [[ -n "$stem" ]] || continue
    name=$(basename "$stem")
    if [[ -f "$stem.s" ]]; then
        g=$(grep -m1 '^glabel ' "$stem.s" | awk '{print $2}' | tr -d '",')
        [[ -n "$g" ]] && name=$g
    fi
    taken+=("$name")
done < <(comm -23 <(names_of "$dir/$base.c.orig") <(names_of "$src"))
if [[ ${#taken[@]} -le 1 ]]; then
    # Nothing or one function taken out: put the source back as it was.
    cp "$dir/$base.c.orig" "$src"
    for f in "${taken[@]}"; do echo "  kept guarded $f: unguarding it changes the image"; done
    check
    cat "$dir/${base}_check.txt"
    exit 0
fi

# Several: put every guard back, then take them out one at a time (in source order), keeping
# out of the guard only those that leave the executable byte-identical with the ones before.
echo "  the image changed with ${#taken[@]} functions unguarded; retrying one at a time"
ok=()
for f in "${taken[@]}"; do
    cp "$dir/$base.c.orig" "$src"
    "$PY" tools/unguard.py "$unit" "$report" --log "${logs[@]}" "$@" --only "${ok[@]}" "$f" > "$dir/${base}_one.txt"
    if ! "$NINJA" "build/$src.o" > "$dir/${base}_one.log" 2>&1; then
        echo "  kept guarded $f: the unit does not build with it unguarded (see $dir/${base}_one.log)"
    elif check; then
        ok+=("$f")
        echo "  unguarded $f"
    else
        echo "  kept guarded $f: unguarding it changes the image ($(tail -1 "$dir/${base}_check.txt" | cut -c1-80))"
    fi
done
cp "$dir/$base.c.orig" "$src"
if [[ ${#ok[@]} -gt 0 ]]; then
    "$PY" tools/unguard.py "$unit" "$report" --log "${logs[@]}" "$@" --only "${ok[@]}" > "$dir/$base.txt"
    head -1 "$dir/$base.txt"
fi
check
cat "$dir/${base}_check.txt"
