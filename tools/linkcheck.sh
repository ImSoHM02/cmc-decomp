#!/usr/bin/env bash
# usage: bash tools/linkcheck.sh [LIST]   (default config/linkcheck.txt)
# The merge step for guarded drafts the objdiff base object cannot judge: for each `UNIT FUNC`
# line of LIST it runs tools/lane/trycheck.sh (the draft bare in a trial linked object,
# equiv_check, behav_check and defuse_check on it, the source restored). Prints the checkers'
# verdict lines, then "LINKCHECK: N checked, clean C, flagged F" and "EXIT <code>": 1 when a
# checker gave WARN, SOFT or HIT (or LINKED: the linked object was not read), or a trial
# failed. Run it after the gates, alone (it edits and restores each listed source in turn and
# rebuilds its linked object). The gates print these functions as LINKED (ruling linkcheck1).
set -u
cd "$(dirname "$0")/.."
list=${1:-config/linkcheck.txt}
# LINKCHECK_TRYCHECK stands in for tools/lane/trycheck.sh (tools/linkcheck_test.py).
trycheck=${LINKCHECK_TRYCHECK:-tools/lane/trycheck.sh}
mkdir -p build/try
n=0; clean=0; flagged=0
while read -r unit func rest; do
    [[ -z "${unit:-}" || "$unit" == \#* ]] && continue
    n=$((n + 1))
    out=build/try/linkcheck_$n.txt
    bash "$trycheck" "$unit" "$func" < /dev/null > "$out" 2>&1
    grep -E "^(OK|NOTE|WARN|SOFT|HIT|KNOWN|SKIP|LINKED) $unit $func |^error|^ninja [1-9]|^bare\.py" "$out"
    if grep -qE "^(WARN|SOFT|HIT|LINKED) |^error|^ninja [1-9]|^bare\.py" "$out" || ! grep -q "^TRYCHECK END" "$out"; then
        flagged=$((flagged + 1))
    else
        clean=$((clean + 1))
    fi
done < "$list"
echo "LINKCHECK: $n checked, clean $clean, flagged $flagged"
code=0
[[ $flagged -gt 0 ]] && code=1
echo "EXIT $code"
exit $code
