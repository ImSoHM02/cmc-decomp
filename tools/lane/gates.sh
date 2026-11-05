#!/usr/bin/env bash
# Lane gates: run from a worktree root as `bash tools/lane/gates.sh LANE [--baseline]`
# (build/LANE/gates.sh, written by tools/lane/setup.sh, does that for you).
#
#   1. build with a fresh marker: delete build/SLUS_209.40 and its .ok marker, build
#      them again and require the check's OK line;
#   2. build the objdiff objects and write build/LANE/report.json (objdiff-cli report
#      generate). The README progress target is not run, so tracked files stay as
#      they are;
#   3. every gate found at run time: tools/*_check.py whose source names --no-detail,
#      run with --no-detail (other *_check.py scripts are reports and are listed as
#      skipped);
#   4. tools/score.py against build/LANE/report_start.json (any regression fails).
#
# --baseline stops after step 2 and saves the report as report_start.json instead.
# The last two lines are one summary line and `EXIT <code>`.
set -u

LANE="${1:-}"
MODE="${2:-}"
if [[ ! "$LANE" =~ ^[A-Za-z0-9_-]+$ ]]; then
    echo "usage: bash tools/lane/gates.sh LANE [--baseline]"
    echo "EXIT 2"
    exit 2
fi
if [[ ! -f configure.py || ! -d tools/lane ]]; then
    echo "error: run from the repository's root"
    echo "EXIT 2"
    exit 2
fi

VENV=build/tools-shared/venv
if [[ -x "$VENV/Scripts/python.exe" ]]; then
    PY="$VENV/Scripts/python.exe"; NINJA="$VENV/Scripts/ninja.exe"
else
    PY="$VENV/bin/python"; NINJA="$VENV/bin/ninja"
fi
OBJDIFF=build/tools-shared/objdiff-cli.exe
[[ -x "$OBJDIFF" ]] || OBJDIFF=build/tools-shared/objdiff-cli
DIR="build/$LANE"
mkdir -p "$DIR"
LOG="$DIR/gates.log"
: > "$LOG"

finish() {  # finish CODE SUMMARY
    echo "$2"
    echo "EXIT $1"
    exit "$1"
}

# 1. Build with a fresh marker.
rm -f build/SLUS_209.40 build/SLUS_209.40.ok
"$NINJA" build/SLUS_209.40.ok >> "$LOG" 2>&1
rc=$?
okline=$(grep -m1 '^OK: ' "$LOG")
if [[ $rc -ne 0 || -z "$okline" || ! -f build/SLUS_209.40.ok ]]; then
    grep -E '^(FAIL|error|FAILED)|error:' "$LOG" | head -20
    finish 1 "GATES $LANE: build FAILED (ninja exit $rc; log $LOG)"
fi
echo "$okline"

# 2. objdiff objects and report.
mapfile -t inputs < <("$NINJA" -t query progress | sed -n '/^  input:/,/^  outputs:/p' \
    | grep '^    [^|]' | sed 's/^ *//')
if [[ ${#inputs[@]} -eq 0 ]]; then
    finish 1 "GATES $LANE: no inputs for the ninja target 'progress'; has build.ninja changed?"
fi
if ! "$NINJA" "${inputs[@]}" >> "$LOG" 2>&1; then
    tail -20 "$LOG"
    finish 1 "GATES $LANE: objdiff objects FAILED (log $LOG)"
fi
REPORT="$DIR/report.json"
if ! "$OBJDIFF" report generate -p . -o "$REPORT" -f json >> "$LOG" 2>&1; then
    tail -5 "$LOG"
    finish 1 "GATES $LANE: objdiff report FAILED (log $LOG)"
fi

if [[ "$MODE" == "--baseline" ]]; then
    cp "$REPORT" "$DIR/report_start.json"
    finish 0 "GATES $LANE: baseline saved to $DIR/report_start.json"
fi

# 3. Gates discovered at run time.
failed=0; ran=0; failed_names=""
for g in tools/*_check.py; do
    [[ -f "$g" ]] || continue
    if ! grep -q -- '--no-detail' "$g"; then
        echo "skip $g (a report, not a gate: no --no-detail)"
        continue
    fi
    ran=$((ran + 1))
    echo "== $g"
    "$PY" "$g" --no-detail 2>&1 | tail -15
    if [[ ${PIPESTATUS[0]} -ne 0 ]]; then
        failed=$((failed + 1)); failed_names="$failed_names $(basename "$g" .py)"
    fi
done

# 4. Score against the baseline.
echo "== tools/score.py"
if [[ -f "$DIR/report_start.json" ]]; then
    "$PY" tools/score.py "$DIR/report_start.json" "$REPORT" --no-detail > "$DIR/score.txt" 2>&1
    score_rc=$?
    grep -v '^score:' "$DIR/score.txt" | head -30
    score_line=$(grep '^score:' "$DIR/score.txt" || echo "score: no output")
else
    score_rc=1
    score_line="score: no baseline $DIR/report_start.json"
fi
echo "$score_line"

code=0
[[ $failed -eq 0 ]] || code=1
[[ $score_rc -eq 0 ]] || code=1
gates_part="gates $((ran - failed))/$ran passed${failed_names:+ (failed:$failed_names)}"
finish "$code" "GATES $LANE: build OK, $gates_part, ${score_line#score: }"
