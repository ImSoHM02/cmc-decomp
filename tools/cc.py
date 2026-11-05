#!/usr/bin/env python3
"""Compile one C/C++ file with Metrowerks through mwccgap (INCLUDE_ASM support).

    python tools/cc.py [--base] MWCC AS in.c out.o [compiler flags...]

mwccps2 wants the MWCIncludes environment variable, which ninja cannot set on
Windows, hence this wrapper. --base compiles the file alone for objdiff
(NON_MATCHING defined, INCLUDE_ASM functions left out), without mwccgap, and gives the
data its functions use the original's names where the contents match (name_data_refs).
"""
import io
import os
import re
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
        if r.returncode == 0:
            sys.path.insert(0, str(MWCCGAP.parent))
            name_data_refs(Path(out), src)
        sys.exit(r.returncode)
    # mwccgap runs in this process. It hands the compiler a NamedTemporaryFile that is
    # still open, which mwccps2 cannot read on Windows; ClosedTempFile closes it on flush.
    os.environ["MWCIncludes"] = env["MWCIncludes"]
    os.chdir(ROOT)
    tempfile.NamedTemporaryFile = ClosedTempFile
    sys.path.insert(0, str(MWCCGAP.parent))
    import mwccgap.mwccgap as gap
    gap.replace_sinit = replace_sinit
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


def replace_sinit(symbol_name, temp_file_name, c_file_name):
    """Stand-in for mwccgap's replace_sinit: the static initialiser's symbols name the file
    mwccgap compiled (a temporary copy); give them the source file's name instead.

    MWCC pads the file name in these names to a width taken from its first character, and
    3.0b38 garbles the constructor-table pointer's name past that width
    ('.p__sinit_tmpXXXX.c<spaces>.p__sinit_tmpXXXX.c '), which mwccgap's version rejects.
    The names are local and never reach the image, so a plain replacement is enough."""
    return symbol_name.replace(temp_file_name, c_file_name).rstrip()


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


# --- objdiff base objects: the original's names for data whose contents match -------------

IMAGE = ROOT / "orig" / "SLUS_209.40"
IMAGE_DATA = (0x100000, 0x46E800)  # vram of the loaded bytes; .sbss and .bss follow
IMAGE_BSS = (0x46E800, 0x50AB80)
NAME_ADDR = re.compile(r"^(?:D|func|jtbl|jlabel|lbl)_([0-9A-F]{6,8})$")
ASM_INSN = re.compile(r"/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/\s+(.*)")
ASM_REF = re.compile(r"%(hi|lo|gp_rel)\(([\w.$@]+)(?:\s*\+\s*(0x[0-9A-Fa-f]+|\d+))?\)")
R_MIPS_32, R_MIPS_HI16, R_MIPS_LO16, R_MIPS_GPREL16 = 2, 5, 6, 7
ASM_KIND = {"hi": R_MIPS_HI16, "lo": R_MIPS_LO16, "gp_rel": R_MIPS_GPREL16}


def symbol_addresses():
    """name -> vram from config/*.txt (name = 0xADDR;), plus the address in splat's own names."""
    addrs = {}
    for f in ("functions_seed.txt", "vu1_symbols.txt", "symbol_addrs.txt"):
        p = ROOT / "config" / f
        if p.exists():
            for line in p.read_text().splitlines():
                m = re.match(r"\s*([\w.$@]+)\s*=\s*(0x[0-9A-Fa-f]+)", line)
                if m:
                    addrs[m.group(1)] = int(m.group(2), 16)
    return addrs


def asm_refs(unit, func):
    """The %hi/%lo/%gp_rel operands of one original function, in order:
    [(offset in the function, relocation type, symbol name, addend)], or None if no asm."""
    for d in ("nonmatchings", "matchings"):
        p = ROOT / "asm" / d / unit / f"{func}.s"
        if p.exists():
            break
    else:
        return None
    refs, start = [], None
    for line in p.read_text(errors="replace").splitlines():
        m = ASM_INSN.search(line)
        if not m:
            continue
        vram = int(m.group(1), 16)
        start = vram if start is None else start
        for kind, name, add in ASM_REF.findall(m.group(2)):
            refs.append((vram - start, ASM_KIND[kind], name, int(add, 0) if add else 0))
    return refs


def name_data_refs(path, src):
    """Give the data a decompiled function uses the original's names, where the contents match.

    objdiff compares a relocation by its target's name and addend. The original's functions
    (the target object) name their data D_XXXXXXXX (or a name from config/symbol_addrs.txt);
    the C object names its literals @123 and its statics their own names, and holds the data
    itself. For every %hi/%lo/%gp_rel relocation of a function to data defined in this object,
    paired with the original function's operand at the same place, the object's data (its
    whole section: MWCC gives each object its own) is compared with the original image at the
    address the original operand points to, through every pointer inside it (string tables,
    jump tables). If it matches, the relocation is pointed at an undefined symbol with the
    original's name and addend, so objdiff shows the operand as equal; if not, it keeps its own
    name and objdiff shows the difference. A function whose literals are wrong therefore never
    scores 100% with name/address relocation diffs (objdiff.json)."""
    from mwccgap.elf import Elf, RelocationRecord, Symbol

    unit = Path(src).as_posix()
    if not unit.startswith("src/") or not IMAGE.exists():
        return
    unit = unit[len("src/"):].rsplit(".", 1)[0]
    elf = Elf(path.read_bytes())
    secs, syms = elf.sections, elf.symtab.symbols
    rels = {}
    for r in secs:
        if isinstance(r, RelocationRecord):
            rels.setdefault(r.sh_info, []).extend(r.relocations)
    image = IMAGE.read_bytes()
    addrs = symbol_addresses()

    def addr_of(name):
        if name in addrs:
            return addrs[name]
        m = NAME_ADDR.match(name)
        return int(m.group(1), 16) if m else None

    def is_data(i):
        return 0 < i < len(secs) and secs[i].sh_flags & 2 and not secs[i].sh_flags & 4

    def func_vram(i):  # vram of a text section's function, by its name
        for s in syms:
            if s.st_shndx == i and s.type == 2:
                return addr_of(s.name)
        return None

    placed = {}  # data section -> vram it was matched at

    def section_matches(i, vram):
        if i in placed:
            return placed[i] == vram
        placed[i] = vram
        sec = secs[i]
        size = sec.sh_size
        if sec.sh_type == 8:  # SHT_NOBITS: .bss, .sbss
            ok = IMAGE_BSS[0] <= vram and vram + size <= IMAGE_BSS[1]
        elif not (IMAGE_DATA[0] <= vram and vram + size <= IMAGE_DATA[1]):
            ok = False
        else:
            orig = image[vram - 0x100000 + 0x80:][:size]
            mine = bytearray(sec.data[:size])
            ok = True
            for rel in rels.get(i, ()):
                o = rel.r_offset
                if rel.reloc_type != R_MIPS_32 or o + 4 > size:
                    ok = False
                    break
                want = int.from_bytes(orig[o:o + 4], "little")
                add = int.from_bytes(mine[o:o + 4], "little")
                ok = ok and target_matches(syms[rel.symbol_index], add, want)
                mine[o:o + 4] = orig[o:o + 4]
            ok = ok and bytes(mine) == orig
        if not ok:
            del placed[i]
        return ok

    def target_matches(sym, add, want):  # does sym + add point at vram `want` in the original?
        if sym.st_shndx == 0:
            a = addr_of(sym.name)
            return a is not None and a + add == want
        off = sym.st_value + add
        if is_data(sym.st_shndx):
            return section_matches(sym.st_shndx, want - off)
        if secs[sym.st_shndx].sh_flags & 4:
            base = func_vram(sym.st_shndx)
            return base is not None and base + off == want
        return False

    new_syms = {}
    changed = False
    for fsym in syms:
        if fsym.type != 2 or fsym.st_shndx == 0 or fsym.st_shndx not in rels:
            continue
        refs = asm_refs(unit, fsym.name)
        if not refs:
            continue
        text = secs[fsym.st_shndx]
        code = bytearray(text.data)
        mine = sorted((r for r in rels[fsym.st_shndx] if r.reloc_type in ASM_KIND.values()),
                      key=lambda r: r.r_offset)
        if [r.reloc_type for r in mine] == [k for _, k, _, _ in refs]:
            pairs = list(zip(mine, refs))
        else:
            at = {(o, k): (o, k, n, a) for o, k, n, a in refs}
            pairs = [(r, at[(r.r_offset, r.reloc_type)]) for r in mine if (r.r_offset, r.reloc_type) in at]
        for rel, (_, kind, name, add) in pairs:
            sym = syms[rel.symbol_index]
            if not is_data(sym.st_shndx):
                continue
            word = int.from_bytes(code[rel.r_offset:rel.r_offset + 4], "little")
            imm = word & 0xFFFF
            mine_add = imm << 16 if kind == R_MIPS_HI16 else imm - ((imm & 0x8000) << 1)
            if kind == R_MIPS_HI16:  # the full addend comes with the next %lo of the same symbol
                lo = next((r for r in mine if r.r_offset > rel.r_offset and r.reloc_type == R_MIPS_LO16
                           and r.symbol_index == rel.symbol_index), None)
                if lo is not None:
                    li = int.from_bytes(code[lo.r_offset:lo.r_offset + 4], "little") & 0xFFFF
                    mine_add += li - ((li & 0x8000) << 1)
            want = addr_of(name)
            if want is None or not target_matches(sym, mine_add, want + add):
                continue
            if name not in new_syms:
                s = Symbol(0, 0, 0, 1 << 4, 0, 0)  # STB_GLOBAL, STT_NOTYPE, undefined
                s.name = name
                new_syms[name] = elf.add_symbol(s, force=True)
            rel.symbol_index = new_syms[name]
            rel.r_info = (rel.symbol_index << 8) | rel.reloc_type
            imm = ((add + 0x8000) >> 16) & 0xFFFF if kind == R_MIPS_HI16 else add & 0xFFFF
            code[rel.r_offset:rel.r_offset + 4] = ((word & ~0xFFFF) | imm).to_bytes(4, "little")
            changed = True
        text.data = bytes(code)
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
