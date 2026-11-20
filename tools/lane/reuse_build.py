#!/usr/bin/env python3
"""Start a lane's build from the main checkout's build outputs (tools/lane/setup.sh runs it).

    python tools/lane/reuse_build.py pre MAIN    before configure.py: mirror mtimes, copy outputs
    python tools/lane/reuse_build.py post MAIN   after configure.py: carry the build log over

Run from the root of a fresh worktree. Nothing in MAIN is written: files are read and copied.

Ninja decides staleness from mtimes (an output older than an input is dirty), from the build
log (.ninja_log: each output's recorded mtime and a hash of the command that built it) and
from the deps log (.ninja_deps: each object's headers). The worktree is made to look, to
ninja and to configure.py's split check, exactly like the main checkout wherever the two have
the same bytes, so ninja makes the same decisions it would make in the main checkout:

  pre:  every file of the worktree (tracked, or untracked and not ignored) whose bytes equal
        the main checkout's copy gets that copy's mtime; every other one (different, or
        missing in MAIN) gets the current time, newer than any output, so whatever depends
        on it rebuilds. Then asm/, assets/, linker/ (when absent), build/split.stamp and split.log,
        the objects under build/{asm,src,objdiff,expected,assets}/ and .ninja_log and .ninja_deps
        are copied with their mtimes (copies, never hard links: tools rewrite outputs).
  post: build.ninja names the tools by absolute path, so every command differs from the
        main checkout's by the root folder and its log hash would not match. For each log
        entry whose hash equals the hash of the worktree's command with this worktree's
        root replaced by MAIN's (the main checkout built that output with that very
        command), the hash is replaced by the worktree command's hash. Any other entry is
        left as it is, and ninja rebuilds that output ("command line changed").

Main-checkout outputs that are stale there stay stale here; a source the lane changes (now or
later) is newer than its outputs. The lane builds with the venv's ninja 1.13 (build log v7,
rapidhash). A main checkout built with ninja 1.12 has a v6 log (MurmurHash64A), which ninja
1.13 deletes on load ("build log version is too old"); `post` checks each v6 entry with
MurmurHash64A and writes the log as v7, with rapidhash for the entries it proved. If no v6
entry checks out (the hash is not ninja's), or the log has any other version, `post` leaves
the log alone, which means a full build.
Prints one summary line per phase. Skips everything if the worktree already has a build log.
"""
import json
import os
import shutil
import subprocess
import sys
import time
from pathlib import Path

ROOT = Path.cwd().resolve()
VENV = ROOT / "build" / "tools-shared" / "venv"
NINJA = VENV / ("Scripts/ninja.exe" if os.name == "nt" else "bin/ninja")
OBJ_DIRS = ["build/asm", "build/src", "build/objdiff", "build/expected", "build/assets"]
SPLIT_FILES = ["build/split.stamp", "build/split.key", "build/split.log",  # the split also writes asm/, assets/, linker/
               "config/undefined_funcs_auto.txt", "config/undefined_syms_auto.txt"]
M64 = (1 << 64) - 1

# rapidhash V1 (Nicolas De Carli, MIT), as ninja 1.13 uses it for the build log (v7).
SECRET = (0x2D358DCCAA6C78A5, 0x8BB84B93962EACC9, 0x4B33A62ED433D4A3)
SEED = 0xBDD89AA982704029


def _mum(a, b):
    r = a * b
    return r & M64, r >> 64


def _mix(a, b):
    lo, hi = _mum(a, b)
    return lo ^ hi


def _r64(p, i):
    return int.from_bytes(p[i:i + 8], "little")


def _r32(p, i):
    return int.from_bytes(p[i:i + 4], "little")


def rapidhash(p):
    n = len(p)
    seed = SEED ^ _mix(SEED ^ SECRET[0], SECRET[1]) ^ n
    if n <= 16:
        if n >= 4:
            last = n - 4
            a = (_r32(p, 0) << 32) | _r32(p, last)
            delta = (n & 24) >> (n >> 3)
            b = (_r32(p, delta) << 32) | _r32(p, last - delta)
        elif n > 0:
            a, b = (p[0] << 56) | (p[n >> 1] << 32) | p[n - 1], 0
        else:
            a = b = 0
    else:
        i, o = n, 0
        if i > 48:
            see1 = see2 = seed
            while i >= 48:
                seed = _mix(_r64(p, o) ^ SECRET[0], _r64(p, o + 8) ^ seed)
                see1 = _mix(_r64(p, o + 16) ^ SECRET[1], _r64(p, o + 24) ^ see1)
                see2 = _mix(_r64(p, o + 32) ^ SECRET[2], _r64(p, o + 40) ^ see2)
                o += 48
                i -= 48
            seed ^= see1 ^ see2
        if i > 16:
            seed = _mix(_r64(p, o) ^ SECRET[2], _r64(p, o + 8) ^ seed ^ SECRET[1])
            if i > 32:
                seed = _mix(_r64(p, o + 16) ^ SECRET[2], _r64(p, o + 24) ^ seed)
        a, b = _r64(p, o + i - 16), _r64(p, o + i - 8)
    a ^= SECRET[1]
    b ^= seed
    a, b = _mum(a, b)
    return _mix(a ^ SECRET[0] ^ n, b ^ SECRET[1])


def murmurhash64a(p):
    """ninja 1.12's command hash (build log v6): MurmurHash64A, seed 0xDECAFBADDECAFBAD."""
    m, r = 0xC6A4A7935BD1E995, 47
    n = len(p)
    h = 0xDECAFBADDECAFBAD ^ ((n * m) & M64)
    end = n - (n & 7)
    for o in range(0, end, 8):
        k = (_r64(p, o) * m) & M64
        k ^= k >> r
        k = (k * m) & M64
        h ^= k
        h = (h * m) & M64
    if n & 7:
        h ^= int.from_bytes(p[end:], "little")
        h = (h * m) & M64
    h ^= h >> r
    h = (h * m) & M64
    return h ^ (h >> r)


LOG_HASH = {"# ninja log v6": murmurhash64a, "# ninja log v7": rapidhash}


def git_files(*args):
    out = subprocess.run(["git", "ls-files", "-z", *args], cwd=ROOT, capture_output=True, check=True).stdout
    return [f for f in out.decode("utf-8").split("\0") if f]


def same_bytes(a, b):
    try:
        if a.stat().st_size != b.stat().st_size:
            return False
        return a.read_bytes() == b.read_bytes()
    except OSError:
        return False


def copy_tree(src, dst, only_suffix=None):
    """Copy files under src to dst with their mtimes; returns (files, bytes)."""
    n = size = 0
    for dirpath, _, names in os.walk(src):
        rel = Path(dirpath).relative_to(src)
        made = False
        for name in names:
            if only_suffix and not name.endswith(only_suffix):
                continue
            if not made:
                (dst / rel).mkdir(parents=True, exist_ok=True)
                made = True
            s = Path(dirpath) / name
            shutil.copy2(s, dst / rel / name)
            n += 1
            size += s.stat().st_size
    return n, size


def pre(main):
    if (ROOT / ".ninja_log").exists() or (ROOT / "asm").exists():
        print("reuse: skipped (this worktree already has asm/ or a build log)")
        return
    if not (main / ".ninja_log").exists() or not (main / "asm").is_dir():
        print("reuse: skipped (the main checkout has no build): full build")
        return
    now = time.time_ns()
    files = git_files() + git_files("-o", "--exclude-standard")
    same = 0
    differ = []
    for f in files:
        w, m = ROOT / f, main / f
        if not w.is_file():
            continue
        if same_bytes(w, m):
            st = m.stat()
            os.utime(w, ns=(st.st_atime_ns, st.st_mtime_ns))
            same += 1
        else:
            os.utime(w, ns=(now, now))
            differ.append(f)
    n = size = 0
    for d in ["asm", "assets"] + (["linker"] if not (ROOT / "linker").exists() else []) + OBJ_DIRS:
        if (main / d).is_dir():
            a, b = copy_tree(main / d, ROOT / d, None if d in ("asm", "assets", "linker") else ".o")
            n += a
            size += b
    for f in SPLIT_FILES + [".ninja_log", ".ninja_deps"]:
        if (main / f).exists():
            (ROOT / f).parent.mkdir(parents=True, exist_ok=True)
            shutil.copy2(main / f, ROOT / f)
            n += 1
            size += (main / f).stat().st_size
    shown = ", ".join(differ[:8]) + (", ..." if len(differ) > 8 else "")
    print(f"reuse: {same} files as in the main checkout, {len(differ)} differ{': ' + shown if differ else ''}; "
          f"copied {n} files ({size >> 20} MB)")


def post(main):
    log = ROOT / ".ninja_log"
    if not log.exists():
        print("reuse: no build log: full build")
        return
    with open(log, encoding="utf-8", errors="replace", newline="") as f:
        lines = f.read().splitlines(keepends=True)
    version = lines[0].strip() if lines else "empty"
    logged_hash = LOG_HASH.get(version)
    if logged_hash is None:
        print(f"reuse: build log is {version}, not v6 or v7: left alone (full build)")
        return
    r = subprocess.run([str(NINJA), "-t", "compdb"], cwd=ROOT, capture_output=True, text=True)
    if r.returncode:
        print(f"reuse: ninja -t compdb failed: left alone (full build)\n{r.stderr}")
        return
    cmds = {e["output"]: e["command"] for e in json.loads(r.stdout) if "output" in e}
    wt, mn = ROOT.as_posix() + "/", main.as_posix() + "/"
    out = ["# ninja log v7\n"]
    kept = stale = 0
    for line in lines[1:]:
        parts = line.rstrip("\n").split("\t")
        cmd = cmds.get(parts[3]) if len(parts) == 5 else None
        if cmd is not None:
            try:
                logged = int(parts[4], 16)
            except ValueError:
                logged = None
            if logged == logged_hash(cmd.replace(wt, mn).encode("utf-8")):
                parts[4] = format(rapidhash(cmd.encode("utf-8")), "x")
                line = "\t".join(parts) + "\n"
                kept += 1
            else:
                stale += 1
        out.append(line)
    if logged_hash is not rapidhash and kept == 0:
        # Not one v6 entry has the hash of its command: the hash function is not ninja's.
        print(f"reuse: build log {version}: none of {stale} entries checked with MurmurHash64A: "
              "left alone (full build)")
        return
    with open(log, "w", encoding="utf-8", newline="") as f:
        f.write("".join(out))
    conv = f" (converted from {version[-2:]})" if logged_hash is not rapidhash else ""
    print(f"reuse: {kept} build log entries carried over{conv}, {stale} built with another command (rebuilt)")


def main():
    if len(sys.argv) != 3 or sys.argv[1] not in ("pre", "post"):
        sys.exit("usage: python tools/lane/reuse_build.py pre|post MAIN")
    m = Path(sys.argv[2]).resolve()
    if m == ROOT:
        sys.exit("reuse: MAIN is this checkout")
    (pre if sys.argv[1] == "pre" else post)(m)


if __name__ == "__main__":
    main()
