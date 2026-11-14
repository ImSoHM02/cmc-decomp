#!/usr/bin/env bash
# Try one block of C bodies in a unit and score them; the source is restored on exit.
#
#   bash tools/lane/try.sh UNIT BLOCKS [--keep] [-v]
#
# UNIT is a source path under src/ without .c (alchemy/alchemy_1C9820). BLOCKS is a blocks file
# for tools/lane/try.py: "//== NAME" lines, each starting the C that replaces INCLUDE_ASM NAME,
# or the whole #ifdef NON_MATCHING ... #endif region when NAME already has a guarded body
# ("#nm" first: guarded; "//== @head": declarations put after the includes as one piece, skipped
# only if that exact text is already there). A block whose function is in neither form stops the
# run with a FAIL line and "TRY FAILED" before anything is built or scored. The script copies
# src/UNIT.c to build/try/, puts the blocks in, builds the unit's objdiff base object, prints the
# compiler errors and one score line per block (a bare block exact in the base is compared again
# in the full-build object, built only then, log build/try/UNIT.full.log: the full build's
# INCLUDE_ASM placeholders can change what 2.3 makes of later functions, fprcheck1; a "#nm"
# block is scored in the base object only; a block exact there too is "OUT OF ORDER: func_X
# emitted after func_Y (...)" instead of EXACT when the full-build object has some function of
# the unit out of address order, tools/emit_order.py), then copies the source back (an EXIT trap, so
# also on an error or Ctrl-C). --keep then puts the blocks that scored EXACT back in, each in
# #ifdef NON_MATCHING / #else INCLUDE_ASM / #endif (with the @head lines), ready for
# tools/unguard_loop.sh. -v writes each differing function side by side to build/try/UNIT.chk
# (it is always written; -v also prints it). Symbol lines for config/symbol_addrs.txt (Class::
# methods in func_ADDR blocks) go to build/try/syms_BLOCKS.txt. A differing function of 1 KB or
# more also gets "NAME regions: R0 ok, R1 21 diff, ..." (0x100 bytes each). The last line is "TRY END".
# The score is a quick look; the gates' objdiff report is the one that counts.
set -u
cd "$(dirname "$0")/../.."
VENV=build/tools-shared/venv
if [[ -x "$VENV/Scripts/python.exe" ]]; then
    PY="$VENV/Scripts/python.exe"; NINJA="$VENV/Scripts/ninja.exe"
else
    PY="$VENV/bin/python"; NINJA="$VENV/bin/ninja"
fi
keep=0; verbose=0; pos=()
for a in "$@"; do
    case "$a" in
        --keep) keep=1 ;;
        -v) verbose=1 ;;
        *) pos+=("$a") ;;
    esac
done
if [[ ${#pos[@]} -ne 2 || ! -f "src/${pos[0]}.c" || ! -f "${pos[1]}" ]]; then
    echo "usage: bash tools/lane/try.sh UNIT BLOCKS [--keep] [-v]   (src/UNIT.c and BLOCKS must exist)"
    exit 2
fi
unit=${pos[0]}; blk=${pos[1]}
src=src/$unit.c
base=$(basename "$unit")
dir=build/try
mkdir -p "$dir"
orig=$dir/$base.c.orig
if [[ -e "$orig" ]]; then
    echo "error: $orig exists: an earlier try was stopped before it could restore $src."
    echo "Compare the two, keep the right one in $src, delete $orig and run again."
    exit 2
fi
cp "$src" "$orig"
restore=$orig
# A plain cp (new mtime) so ninja rebuilds the objects made from the tried source. On Windows
# the copy can fail for a moment while another process holds the file ("Device or resource
# busy", alch295, alch296), so it is retried before giving up with a message.
cleanup() {
    local n
    for n in 1 2 3 4 5 6; do
        if cp "$restore" "$src" 2>/dev/null; then
            rm -f "$orig" "$dir/$base.c.keep"
            return
        fi
        sleep 1
    done
    echo "error: could not restore $src from $restore; copy it back by hand, then delete $orig."
}
trap cleanup EXIT
trap 'exit 130' INT TERM

if ! "$PY" tools/lane/try.py put "$unit" "$blk"; then
    echo "TRY FAILED: a block could not be put in (FAIL lines above); nothing was built or scored"
    exit 1
fi
"$NINJA" "build/objdiff/$src.o" > "$dir/$base.cc.log" 2>&1
echo "ninja $?"
grep -B1 -A2 "Error: " "$dir/$base.cc.log" | grep -v "^--" | head -30 | cut -c1-160
syms=$dir/syms_$(basename "${blk%.*}").txt
"$PY" tools/lane/try.py score "$unit" "$blk" -v --syms "$syms" > "$dir/$base.chk"
if [[ $verbose -eq 1 ]]; then
    cat "$dir/$base.chk"
else
    grep -v "^\(  \|!!\)" "$dir/$base.chk"
fi
if [[ $keep -eq 1 ]]; then
    exact=$(grep -E "^\S+ \S+: EXACT" "$dir/$base.chk" | cut -d' ' -f1)
    if [[ -n "$exact" ]]; then
        cp "$orig" "$src"
        # shellcheck disable=SC2086
        "$PY" tools/lane/try.py put "$unit" "$blk" --guard --only @head $exact | sed 's/^/keep: /'
        [[ ${PIPESTATUS[0]} -eq 0 ]] || echo "keep: FAILED, the source is left as it was"
        cp "$src" "$dir/$base.c.keep"
        restore=$dir/$base.c.keep
    else
        echo "keep: nothing exact"
    fi
fi
echo "TRY END"
