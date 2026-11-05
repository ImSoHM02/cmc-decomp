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
    if Path(src).as_posix().startswith(DEADSTRIP_DIRS):
        dead_strip(Path(out))
    if Path(src).as_posix().startswith(DATA_ALIGN_DIRS):
        align_data(Path(out))


# Imported libraries are compiled whole, unpruned. The original linker (Metrowerks)
# dead-stripped every function and data object nothing referenced; GNU ld does not, so
# dead_strip() does it here for the files under these folders.
DEADSTRIP_DIRS = ("src/zlib/", "src/libpng/")
SYMBOL_ADDRS = ROOT / "config" / "symbol_addrs.txt"


def dead_strip(path):
    """Emulate the Metrowerks linker's dead-stripping for one object, and its data alignment.

    MWCC puts every function and every data object in its own section. The kept sections are
    those defining a symbol named in config/symbol_addrs.txt (everything that exists in the
    original executable has its name there) and, transitively, every section a kept section's
    relocations point into. The other allocated sections are renamed ".dead", which the
    linker script's /DISCARD/ rule drops."""
    from mwccgap.elf import Elf, RelocationRecord

    names = set()
    for line in SYMBOL_ADDRS.read_text().splitlines():
        line = line.split("//")[0].strip()
        if "=" in line:
            names.add(line.split("=")[0].strip())

    elf = Elf(path.read_bytes())
    secs = elf.sections
    syms = elf.symtab.symbols
    alloc = {i for i, s in enumerate(secs) if s.sh_flags & 2}  # SHF_ALLOC
    relocs = {}
    for r in secs:
        if isinstance(r, RelocationRecord):
            relocs.setdefault(r.sh_info, []).extend(r.relocations)

    keep = {s.st_shndx for s in syms if s.name in names and s.st_shndx in alloc}
    todo = list(keep)
    while todo:
        for rel in relocs.get(todo.pop(), ()):
            target = syms[rel.symbol_index].st_shndx
            if target in alloc and target not in keep:
                keep.add(target)
                todo.append(target)

    dead_name = elf.add_sh_symbol(".dead")
    for i in alloc:
        if i not in keep:
            secs[i].sh_name = dead_name
    path.write_bytes(elf.pack())


# The Metrowerks linker places each data object at a minimum alignment that GNU ld does not
# know about. Files in these folders get it by raising their sections' alignment.
DATA_ALIGN_DIRS = ("src/zlib/", "src/libpng/", "src/alchemy/")
SMALL_DATA = (".sdata", ".sbss")
DATA_MIN_ALIGN = 8
SMALL_DATA_MIN_ALIGN = 4


def align_data(path):
    """Raise each data object's section to the alignment the Metrowerks linker gave it.

    MWCC aligns a data section by its size (1, 2, 4, 8 or 16). In the image every object of
    .data, .rodata, .bss and .vtables starts at least 8-aligned (zlib's and libpng's 4-byte
    objects take 8 bytes; Alchemy's 4-byte _Meta pointers in .bss are 8 apart), and every
    small-data object (.sdata, .sbss) at least 4-aligned (Alchemy's one-byte module-init flags
    are 4 apart: 0x46E808, 0x46E80C; 0x46EA60, 0x46EA64). Code (.text, .init) keeps its own
    alignment, and so does .ctor, whose 4-byte entries are 4 apart."""
    from mwccgap.elf import Elf

    elf = Elf(path.read_bytes())
    changed = False
    for sec in elf.sections:
        if not sec.sh_flags & 2 or sec.sh_flags & 4 or sec.name == ".ctor":  # not ALLOC, or code
            continue
        least = SMALL_DATA_MIN_ALIGN if sec.name in SMALL_DATA else DATA_MIN_ALIGN
        if sec.sh_addralign < least:
            sec.sh_addralign = least
            changed = True
    if changed:
        path.write_bytes(elf.pack())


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
