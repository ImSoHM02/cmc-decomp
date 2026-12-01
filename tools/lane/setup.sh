#!/usr/bin/env bash
# One-command setup of a lane's worktree: `bash tools/lane/setup.sh LANE BASE`, run
# from the root of a git worktree of the decomp repository (never the main checkout).
#
#   1. checks the worktree and that HEAD contains BASE;
#   2. hard-links orig/SLUS_209.40 from the main checkout (a copy if the link fails);
#   3. copies the tool folders from the main checkout's build/tools-shared/ and creates
#      the venv (tools/download_tools.py --only venv);
#   4. on a first run, starts from the main checkout's split, objects and ninja logs where
#      the files are the same as there (tools/lane/reuse_build.py: only what differs, or
#      is stale in the main checkout, is split or built again), configures and builds,
#      and requires the check's OK line;
#   5. writes build/LANE/gates.sh, which runs the standards lint on the lines added since
#      BASE (tools/standards_lint.py --diff) and then tools/lane/gates.sh LANE;
#   6. saves the baseline objdiff report as build/LANE/report_start.json.
#
# Ends with `SETUP OK` (exit 0) or a `SETUP FAILED` line. Safe to run again.
set -u -o pipefail

LANE="${1:-}"
BASE="${2:-}"
TOOL_ITEMS=(binutils mwccgap mwcps2 objdiff-cli.exe)
T_ALL=$(date +%s)

fail() { echo "SETUP FAILED: $*"; exit 1; }
t0=0
step() { t0=$(date +%s); echo "== $*"; }
took() { echo "   $1: $(( $(date +%s) - t0 )) s"; }

[[ "$LANE" =~ ^[A-Za-z0-9_-]+$ && -n "$BASE" ]] || fail "usage: bash tools/lane/setup.sh LANE BASE"

# 1. Where we are.
step "check worktree"
ROOT=$(git rev-parse --show-toplevel 2>/dev/null) || fail "not inside a git worktree"
COMMON=$(git rev-parse --path-format=absolute --git-common-dir) || fail "git rev-parse failed"
MAIN=$(cd "$COMMON/.." && pwd -P)
HERE=$(cd "$ROOT" && pwd -P)
[[ "$(pwd -P)" == "$HERE" ]] || fail "run from the worktree's root ($ROOT)"
[[ "$HERE" != "$MAIN" ]] || fail "this is the main checkout ($MAIN); run it in a lane's worktree"
[[ -f configure.py && -f tools/download_tools.py ]] || fail "$HERE is not the decomp repository"
git rev-parse --verify --quiet "$BASE^{commit}" > /dev/null || fail "unknown BASE $BASE"
git merge-base --is-ancestor "$BASE" HEAD || fail "HEAD $(git rev-parse --short HEAD) does not contain BASE $BASE"
echo "   worktree $HERE, main checkout $MAIN, HEAD $(git rev-parse --short HEAD) contains $BASE"
took check

# 2. The original executable, hard-linked.
step "orig/SLUS_209.40"
SRC="$MAIN/orig/SLUS_209.40"
[[ -f "$SRC" ]] || fail "$SRC is missing: run tools/extract.py in the main checkout"
mkdir -p orig
python -I - "$SRC" orig/SLUS_209.40 <<'EOF' || fail "could not link or copy $SRC"
import hashlib, os, shutil, sys
src, dst = sys.argv[1], sys.argv[2]
if os.path.exists(dst) and os.path.samefile(src, dst):
    how = "already hard-linked"
else:
    if os.path.exists(dst):
        os.remove(dst)
    try:
        os.link(src, dst)
        how = "hard-linked"
    except OSError as e:
        shutil.copyfile(src, dst)
        how = f"COPIED (hard link failed: {e})"
sha1 = hashlib.sha1(open(dst, "rb").read()).hexdigest()
if sha1 != "7e40ec73e5d6c3f7712c144f50c2f37a44166cce":
    sys.exit(f"{dst}: wrong SHA-1 {sha1}")
print(f"   {how}, {os.stat(dst).st_nlink} links, SHA-1 OK")
EOF
took orig

# 3. Tools.
step "tools"
mkdir -p build/tools-shared
for item in "${TOOL_ITEMS[@]}"; do
    s="$MAIN/build/tools-shared/$item"
    d="build/tools-shared/$item"
    [[ -e "$s" ]] || fail "$s is missing: run tools/download_tools.py in the main checkout"
    if [[ -e "$d" ]]; then
        echo "   $item: present, kept"
    else
        cp -r "$s" "$d" || fail "copying $item"
        echo "   $item: copied"
    fi
done
took copy
t0=$(date +%s)
# The venv is the main checkout's, linked rather than made again: a fresh venv means a pip
# download and install on every setup. download_tools.py below then finds it installed.
if [[ ! -e build/tools-shared/venv && -d "$MAIN/build/tools-shared/venv" ]]; then
    if [[ "${OS:-}" == "Windows_NT" ]]; then
        python -I -c "import _winapi, sys; _winapi.CreateJunction(sys.argv[1], sys.argv[2])" \
            "$(cygpath -w "$MAIN/build/tools-shared/venv")" "$(cygpath -w "$PWD/build/tools-shared/venv")" \
            && echo "   venv: linked to the main checkout's (junction)"
    else
        ln -s "$MAIN/build/tools-shared/venv" build/tools-shared/venv && echo "   venv: linked to the main checkout's"
    fi
fi
python tools/download_tools.py --only venv | tail -1 || fail "venv"
[[ -x build/tools-shared/venv/Scripts/python.exe || -x build/tools-shared/venv/bin/python ]] || fail "no venv"
took venv
# Compilers: every version folder of the main checkout the lane lacks is copied (the tools step
# copies mwcps2 whole only when the lane has none). download_tools.py then installs what is still
# missing or unmarked, taking archives and the licence stub from the main checkout's downloads/
# first, so it reaches the network only for an archive neither checkout has.
t0=$(date +%s)
for s in "$MAIN"/build/tools-shared/mwcps2/*/; do
    v=$(basename "$s")
    if [[ ! -e "build/tools-shared/mwcps2/$v" ]]; then
        cp -r "$s" "build/tools-shared/mwcps2/$v" || fail "copying mwcps2/$v"
        echo "   mwcps2/$v: copied from the main checkout"
    fi
done
python tools/download_tools.py --only mwcps2 --cache "$MAIN/build/tools-shared/downloads" | tail -1 \
    || fail "compilers"
took compilers

# 4. Reuse the main checkout's split and objects where the sources are the same
# (tools/lane/reuse_build.py; a first run only), then configure (split if needed) and build.
step "reuse the main checkout's build"
python -I tools/lane/reuse_build.py pre "$MAIN" | sed 's/^/   /' || fail "reuse_build.py pre"
took reuse
step "configure"
python configure.py > "build/configure.log" 2>&1 || { tail -20 build/configure.log; fail "configure.py"; }
tail -1 build/configure.log | sed 's/^/   /'
grep -q '^splitting' build/configure.log && echo "   split again"
python -I tools/lane/reuse_build.py post "$MAIN" | sed 's/^/   /' || fail "reuse_build.py post"
took configure

# 5. The gates wrapper.
mkdir -p "build/$LANE"
BASE_SHA=$(git rev-parse "$BASE^{commit}")
cat > "build/$LANE/gates.sh" <<EOF
#!/usr/bin/env bash
# Gates for lane $LANE (written by tools/lane/setup.sh; the logic is tools/lane/gates.sh).
# First the standards lint on the lines the lane adds since its base (its REFUSE lines and
# the STANDARDS summary), then the gates, whose summary and EXIT stay the last two lines.
cd "\$(dirname "\$0")/../.." || exit 1
if [[ "\${1:-}" != "--baseline" && -f tools/standards_lint.py ]]; then
    python tools/standards_lint.py --diff $BASE_SHA | grep -E '^(REFUSE|STANDARDS)'
fi
exec bash tools/lane/gates.sh $LANE "\$@"
EOF

# 6. First build and the baseline report.
step "build and baseline report"
out=$(bash "build/$LANE/gates.sh" --baseline 2>&1)
echo "$out" | sed 's/^/   /'
[[ "$(echo "$out" | tail -1)" == "EXIT 0" ]] || fail "first build (see build/$LANE/gates.log)"
echo "$out" | grep -q '^OK: ' || fail "no OK line"
took build

echo "   gates: bash build/$LANE/gates.sh"
echo "SETUP OK: lane $LANE in $HERE ($(( $(date +%s) - T_ALL )) s)"
