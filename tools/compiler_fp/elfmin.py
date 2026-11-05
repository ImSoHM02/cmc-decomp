"""Minimal ELF32 little-endian reader for MIPS objects and executables.

Reads sections, symbols, relocations (REL and RELA) and maps virtual
addresses of an executable to file bytes. No third-party dependencies.
"""
import struct


class Section:
    __slots__ = ("idx", "name", "type", "flags", "addr", "offset", "size",
                 "link", "info", "align", "entsize", "data")


class Symbol:
    __slots__ = ("name", "value", "size", "info", "other", "shndx")

    @property
    def bind(self):
        return self.info >> 4

    @property
    def type(self):
        return self.info & 15


class Reloc:
    __slots__ = ("offset", "type", "sym", "addend")


class Elf:
    def __init__(self, path):
        with open(path, "rb") as f:
            self.raw = f.read()
        raw = self.raw
        if raw[:4] != b"\x7fELF" or raw[4] != 1 or raw[5] != 1:
            raise ValueError("%s: not an ELF32 little-endian file" % path)
        (self.e_type, self.machine, _, self.entry, self.phoff, self.shoff,
         self.flags, _, self.phentsize, self.phnum, self.shentsize,
         self.shnum, self.shstrndx) = struct.unpack_from("<HHIIIIIHHHHHH", raw, 16)
        self.segments = []
        for i in range(self.phnum):
            p = struct.unpack_from("<IIIIIIII", raw, self.phoff + i * self.phentsize)
            self.segments.append(p)  # type, offset, vaddr, paddr, filesz, memsz, flags, align
        self.sections = []
        for i in range(self.shnum):
            s = Section()
            (nm, s.type, s.flags, s.addr, s.offset, s.size, s.link, s.info,
             s.align, s.entsize) = struct.unpack_from("<IIIIIIIIII", raw, self.shoff + i * self.shentsize)
            s.idx = i
            s.name = nm
            s.data = raw[s.offset:s.offset + s.size] if s.type != 8 else b""
            self.sections.append(s)
        if self.shnum:
            strtab = self.sections[self.shstrndx].data
            for s in self.sections:
                s.name = _cstr(strtab, s.name)
        self.symbols = []
        for s in self.sections:
            if s.type == 2:  # SHT_SYMTAB
                names = self.sections[s.link].data
                for o in range(0, s.size, 16):
                    y = Symbol()
                    nm, y.value, y.size, y.info, y.other, y.shndx = struct.unpack_from("<IIIBBH", s.data, o)
                    y.name = _cstr(names, nm)
                    self.symbols.append(y)

    def section(self, name):
        for s in self.sections:
            if s.name == name:
                return s
        return None

    def relocs_for(self, sec):
        """Relocations that apply to section `sec` (REL type 9, RELA type 4)."""
        out = []
        for s in self.sections:
            if s.type in (4, 9) and s.info == sec.idx:
                step = 12 if s.type == 4 else 8
                for o in range(0, s.size, step):
                    r = Reloc()
                    if s.type == 4:
                        r.offset, info, r.addend = struct.unpack_from("<IIi", s.data, o)
                    else:
                        r.offset, info = struct.unpack_from("<II", s.data, o)
                        r.addend = None
                    r.type = info & 0xFF
                    r.sym = info >> 8
                    out.append(r)
        return out

    def read_vaddr(self, addr, size):
        for (ptype, off, vaddr, _, filesz, _, _, _) in self.segments:
            if ptype == 1 and vaddr <= addr and addr + size <= vaddr + filesz:
                return self.raw[off + addr - vaddr: off + addr - vaddr + size]
        raise ValueError("address range %#x+%#x not in a loaded segment" % (addr, size))


def _cstr(buf, off):
    end = buf.find(b"\0", off)
    return buf[off:end].decode("latin1")


# MIPS relocation types -> mask of the instruction bits the linker fills in.
RELOC_MASK = {
    2: 0xFFFFFFFF,   # R_MIPS_32
    4: 0x03FFFFFF,   # R_MIPS_26
    5: 0x0000FFFF,   # R_MIPS_HI16
    6: 0x0000FFFF,   # R_MIPS_LO16
    7: 0x0000FFFF,   # R_MIPS_GPREL16
    9: 0x0000FFFF,   # R_MIPS_GOT16
    10: 0x0000FFFF,  # R_MIPS_PC16
    11: 0x0000FFFF,  # R_MIPS_CALL16
    12: 0x0000FFFF,  # R_MIPS_GPREL32
}


def reloc_mask(rtype):
    return RELOC_MASK.get(rtype, 0xFFFFFFFF)
