#!/usr/bin/env python3
"""Compile one C/C++ file with Metrowerks through mwccgap (INCLUDE_ASM support).

    python tools/cc.py [--base] MWCC AS in.c out.o [compiler flags...]

mwccps2 wants the MWCIncludes environment variable, which ninja cannot set on
Windows, hence this wrapper. --base compiles the file alone for objdiff
(NON_MATCHING defined, INCLUDE_ASM functions left out), without mwccgap.
"""
import io
import os
import runpy
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
MWCCGAP = ROOT / "build" / "tools-shared" / "mwccgap" / "mwccgap.py"


class ClosedTempFile:
    """Stand-in for tempfile.NamedTemporaryFile: buffers writes, writes and closes the
    file on flush(), and deletes it when the with-block ends."""

    def __init__(self, suffix="", dir=None, **_):
        fd, self.name = tempfile.mkstemp(suffix=suffix, dir=dir)
        os.close(fd)
        self.data = bytearray()

    def write(self, b):
        self.data += b

    def writelines(self, lines):
        for b in lines:
            self.data += b

    def flush(self):
        Path(self.name).write_bytes(self.data)

    def read(self):  # the assembler writes its object to the file's name
        return Path(self.name).read_bytes()

    def seek(self, *_):
        pass

    def __enter__(self):
        return self

    def __exit__(self, *exc):
        Path(self.name).unlink(missing_ok=True)


def main():
    args = sys.argv[1:]
    base = args[0] == "--base"
    if base:
        args = args[1:]
    mwcc, as_, src, out, flags = args[0], args[1], args[2], args[3], args[4:]
    env = dict(os.environ, MWCIncludes=str(ROOT / "include"))
    Path(out).parent.mkdir(parents=True, exist_ok=True)
    if base:
        r = subprocess.run([mwcc, *flags, "-DNON_MATCHING", "-o", out, src], cwd=ROOT, env=env,
                           stdin=subprocess.DEVNULL)
        sys.exit(r.returncode)
    # mwccgap runs in this process. It hands the compiler a NamedTemporaryFile that is
    # still open, which mwccps2 cannot read on Windows; ClosedTempFile closes it on flush.
    os.environ["MWCIncludes"] = env["MWCIncludes"]
    os.chdir(ROOT)
    tempfile.NamedTemporaryFile = ClosedTempFile
    sys.path.insert(0, str(MWCCGAP.parent))
    sys.stdin = io.StringIO("")  # mwccgap reads C from stdin unless stdin is empty
    sys.argv = [str(MWCCGAP), src, out, "--mwcc-path", mwcc, "--as-path", as_,
                "--as-march", "r5900", "--as-mabi", "eabi", "--macro-inc-path", "include/mwccgap.inc",
                "--asm-dir-prefix", ".", *flags]
    runpy.run_path(str(MWCCGAP), run_name="__main__")


if __name__ == "__main__":
    main()
