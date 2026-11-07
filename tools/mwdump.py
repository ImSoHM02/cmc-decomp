#!/usr/bin/env python3
"""Dump what MWCC's register allocator and scheduler decide for one function.

    python tools/mwdump.py SRC FUNC [--src-override FILE] [--out DIR] [--timeout SECONDS] [--no-check]
    python tools/mwdump.py src/game/game_32E630.c func_0032E6F0

Compiles SRC under GDB with the compiler and flags the build uses for its objdiff object (from
build.ninja, -DNON_MATCHING as in tools/cc.py --base), so a function behind NON_MATCHING is dumped
from its C body. --src-override compiles another file in SRC's place, with the same flags plus
SRC's folder on the include path, for trying an edit without touching src/.

It writes the dump to DIR (default build/mwdump/FUNC-N, a new folder each run) and prints a short
summary. It then compiles the same input directly and compares the two objects, which must be
identical, and checks the registers of the last dump stage against the object's disassembly.
Exit status: 0 when all of that holds, 1 when a check fails, 2 when no dump was made.

Read a dump with tools/mwdump_read.py DIR. Compile profiles are in tools/mwdump_profiles/ and only
fit the exact compiler they were made from (SHA-256 checked); builds without one are refused.

Safe to run in several lanes at once: GDB drives its local child directly (no port), and every
output is in the run's own folder. GDB and the compiler run hidden, in a job that dies with this
script. Tools: GDB and Raikaru/mwccps2-debugger in build/tools-shared/ of this checkout or of the
main checkout (python tools/download_tools.py --only mwdump).
"""
import argparse
import ctypes
import hashlib
import json
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
PROFILES = ROOT / "tools" / "mwdump_profiles"
GDB_REL = Path("gdb-16.3.90/bin/gdb.exe")
UPSTREAM_REL = Path("mwccps2-debugger/gdb")
CREATE_NO_WINDOW = 0x08000000


def shared_dirs():
    """build/tools-shared of this checkout, then of the main checkout when this is a worktree."""
    yield ROOT / "build" / "tools-shared"
    git = ROOT / ".git"
    if git.is_file():  # "gitdir: <main>/.git/worktrees/<name>"
        m = re.match(r"gitdir:\s*(.+)", git.read_text())
        if m:
            yield Path(m.group(1).strip()).parents[2] / "build" / "tools-shared"


def find_shared(rel):
    for d in shared_dirs():
        if (d / rel).exists():
            return d / rel
    sys.exit(f"mwdump: {rel} is missing; run python tools/download_tools.py --only mwdump in the main checkout")


class Job:
    """A Windows job object with kill-on-close, so nothing outlives this script."""

    def __init__(self):
        from ctypes import wintypes as w

        class Basic(ctypes.Structure):
            _fields_ = [("a", ctypes.c_longlong), ("b", ctypes.c_longlong), ("flags", w.DWORD),
                        ("c", ctypes.c_size_t), ("d", ctypes.c_size_t), ("e", w.DWORD),
                        ("f", ctypes.c_size_t), ("g", w.DWORD), ("h", w.DWORD)]

        class Ext(ctypes.Structure):
            _fields_ = [("basic", Basic), ("io", ctypes.c_ulonglong * 6), ("x", ctypes.c_size_t * 4)]
        self.w = w
        self.k = ctypes.WinDLL("kernel32", use_last_error=True)
        self.k.CreateJobObjectW.restype = w.HANDLE
        self.k.OpenProcess.restype = w.HANDLE
        self.job = self.k.CreateJobObjectW(None, None)
        info = Ext()
        info.basic.flags = 0x2000  # JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE
        self.k.SetInformationJobObject(w.HANDLE(self.job), 9, ctypes.byref(info), ctypes.sizeof(info))

    def run(self, cmd, timeout, **kw):
        p = subprocess.Popen(cmd, creationflags=CREATE_NO_WINDOW, stdin=subprocess.DEVNULL,
                             stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True,
                             errors="replace", **kw)
        h = self.k.OpenProcess(0x1F0FFF, False, p.pid)
        self.k.AssignProcessToJobObject(self.w.HANDLE(self.job), self.w.HANDLE(h))
        try:
            out, _ = p.communicate(timeout=timeout)
        except subprocess.TimeoutExpired:
            self.k.TerminateJobObject(self.w.HANDLE(self.job), 124)
            out, _ = p.communicate()
            return 124, out + f"\nmwdump: timed out after {timeout} s\n"
        return p.returncode, out


def ninja_compile(src):
    """(mwcc path, flags) of SRC's objdiff object in build.ninja."""
    text = (ROOT / "build.ninja").read_text()
    m = re.search(rf"^build build/objdiff/{re.escape(src)}\.o: cc_base .*\n  mwcc = (.+)\n  mwccflags = (.*)$", text, re.M)
    if not m:
        sys.exit(f"mwdump: {src} has no objdiff object in build.ninja (is it a C unit? did you run configure.py?)")
    return Path(m.group(1)), m.group(2).split()


def find_profile(mwcc):
    digest = hashlib.sha256(mwcc.read_bytes()).hexdigest()
    for p in sorted(PROFILES.glob("*.json")):
        if json.loads(p.read_text(encoding="utf-8"))["binary"]["sha256"] == digest:
            return p
    sys.exit(f"mwdump: no profile for {mwcc.parent.name} (SHA-256 {digest}); see tools/mwdump_profiles/README.md")


def gdb_quote(s):
    return '"' + str(s).replace("\\", "/") + '"'


def new_out_dir(func):
    base = ROOT / "build" / "mwdump"
    base.mkdir(parents=True, exist_ok=True)
    n = 1
    while True:
        d = base / f"{func}-{n}"
        try:
            d.mkdir()
            return d
        except FileExistsError:
            n += 1


def sha(path):
    return hashlib.sha256(Path(path).read_bytes()).hexdigest()


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("src", help="the C file, relative to the repository root, as in build.ninja")
    ap.add_argument("func", help="the function, by its name in the source or its mangled symbol")
    ap.add_argument("--src-override", type=Path, help="compile this file in SRC's place")
    ap.add_argument("--out", type=Path, help="a new folder for the dump (default build/mwdump/FUNC-N)")
    ap.add_argument("--timeout", type=int, default=300)
    ap.add_argument("--no-check", action="store_true", help="skip the direct compile and the object checks")
    args = ap.parse_args()

    src = Path(args.src).as_posix()
    mwcc, flags = ninja_compile(src)
    profile = find_profile(mwcc)
    gdb_exe = find_shared(GDB_REL)
    upstream = find_shared(UPSTREAM_REL)
    if args.out:
        out = args.out.resolve()
        out.mkdir(parents=True, exist_ok=True)
        if any(out.iterdir()):
            sys.exit(f"mwdump: {out} is not empty")
    else:
        out = new_out_dir(args.func)
    capture = out / "capture"
    work = out / "object"
    work.mkdir()
    input_file = src
    extra = ["-DNON_MATCHING"]
    if args.src_override:
        input_file = args.src_override.resolve().as_posix()
        extra.append(f"-I{Path(src).parent.as_posix()}")
    obj_gdb, obj_direct = work / "under_gdb.o", work / "direct.o"
    cmd_args = [*flags, *extra, "-o", obj_gdb, input_file]
    script = out / "run.gdb"
    script.write_text("\n".join([
        "set pagination off",
        "set confirm off",
        "set breakpoint pending on",
        "set new-console off",  # this GDB build opens a console window for its child by default
        f"file {gdb_quote(mwcc)}",
        "set args " + " ".join(gdb_quote(a) for a in cmd_args),
        "starti",
        f"source {(ROOT / 'tools' / 'mwdump_gdb.py').as_posix()}",
        f"mwdump-capture --profile {gdb_quote(profile)} --output {gdb_quote(capture)} --function {gdb_quote(args.func)}",
        "continue",
        "mwdump-capture-stop",
        "quit",
        "",
    ]))
    env = dict(os.environ, MWCIncludes=str(ROOT / "include"), MWDUMP_UPSTREAM_GDB=str(upstream),
               PYTHONDONTWRITEBYTECODE="1")
    job = Job()
    rc, log = job.run([str(gdb_exe), "--batch", "--nx", "--quiet", "--command", str(script)],
                      args.timeout, cwd=ROOT, env=env)
    (out / "gdb.log").write_text(log, encoding="utf-8")
    manifest_path = capture / "manifest.json"
    if rc or not manifest_path.is_file() or not obj_gdb.is_file():
        print(f"mwdump: no dump (GDB status {rc}); last lines of {out / 'gdb.log'}:")
        print("\n".join(log.splitlines()[-8:]))
        return 2
    manifest = json.loads(manifest_path.read_text(encoding="utf-8"))
    pcode = [a for a in manifest["artifacts"] if a["kind"] == "pcode"]
    ra = [a for a in manifest["artifacts"] if a["kind"] == "regalloc"]
    names = sorted({a["function"] for a in pcode})
    print(f"dump: {out}")
    print(f"compiler: {mwcc.parent.name}; flags: {' '.join(flags + extra)}")
    print(f"functions: {', '.join(names) or 'NONE'}; stages {len(pcode)}, allocator passes {len(ra)}, "
          f"scheduler picks {manifest['scheduler']['events']}, warnings {len(manifest['errors'])}")
    status = 0
    if not names:
        print(f"mwdump: {args.func} was not compiled in this file (is it behind INCLUDE_ASM?)")
        status = 2
    if manifest["errors"]:
        print(f"warnings: first: {manifest['errors'][0]}")
        status = status or 1
    if not args.no_check:
        rc, log2 = job.run([str(mwcc), *flags, *extra, "-o", str(obj_direct), input_file],
                           args.timeout, cwd=ROOT, env=env)
        if rc or not obj_direct.is_file():
            print(f"object identity: FAILED, the direct compile failed ({rc})\n{log2[-500:]}")
            status = status or 1
        elif sha(obj_gdb) == sha(obj_direct):
            print(f"object identity: OK ({sha(obj_gdb)[:16]}, direct == under GDB)")
        else:
            print(f"object identity: FAILED ({sha(obj_gdb)[:16]} under GDB, {sha(obj_direct)[:16]} direct)")
            status = status or 1
        if names:
            sys.path.insert(0, str(Path(__file__).resolve().parent))
            import mwdump_read
            good, msg = mwdump_read.check_against_object(capture, obj_gdb, ROOT)
            print(f"registers against the object: {msg}")
            if not good:
                status = status or 1
    print(f"read it: python tools/mwdump_read.py {out}")
    return status


if __name__ == "__main__":
    sys.exit(main())
