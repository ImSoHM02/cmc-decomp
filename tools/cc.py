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
    try:
        runpy.run_path(str(MWCCGAP), run_name="__main__")
    except SystemExit as e:
        if e.code:
            raise
    pad_text_sections(Path(out))


FUNC_ALIGN = 16


def pad_text_sections(path):
    """Pad each function's .text section to 16 bytes with zero words.

    Metrowerks gives every function its own .text section (16-aligned in the 3.x builds,
    4-aligned in 2.3-991202, the game's reconstructed compiler), but splat's linker script
    places input sections with SUBALIGN(4) (the GNU-as objects of the Sony SDK start
    8-aligned), which would pack a decompiled function against the next one. In the
    Metrowerks regions every function starts 16-aligned with nop padding before it, so
    padding the section reproduces the original layout. (decomp-kit's pad_functions.py
    solves the same problem from the asm files' sizes.)"""
    from mwccgap.elf import Elf, TextSection

    elf = Elf(path.read_bytes())
    changed = False
    for section in elf.sections:
        if isinstance(section, TextSection):
            extra = -len(section.data) % FUNC_ALIGN
            if extra:
                section.data += bytes(extra)
                changed = True
    if changed:
        path.write_bytes(elf.pack())


if __name__ == "__main__":
    main()
