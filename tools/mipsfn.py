"""Per-function facts for the MIPS (R5900) gates: equiv_check, and later behav_check,
defuse_check and data_check.

    from mipsfn import Context, load_functions, analyze

A gate reads one function from our object (the objdiff base, built with NON_MATCHING) and
the same function from the original's expected object (build/expected/UNIT.o), decodes
both with rabbitizer (R5900: MMI, the EE FPU extras, COP2 loads and stores), resolves
relocations to symbols and pairs %hi/%lo halves by following the registers, so a pair
split across a branch or interleaved with other code still resolves. analyze() runs a small
abstract interpretation over the function's blocks (registers and stack slots hold
symbolic values: argument, constant, data address, loaded field, call result, expression)
and returns a Facts object whose contents do not depend on register numbers or on the
order of independent instructions:

    calls      every call in address order: Call(kind, target, offset, args)
               kind jal | jalr (through a pointer) | tail (j or jr leaving the function)
    order      the calls' order relation from the control-flow graph (who can reach whom)
    refs       data symbols referenced (resolved to an address through build/main.elf)
    refacc     data addresses accessed through a base register that holds a known data
               address (`addiu b, %lo(D_x)` then `lhu 6(b)` accesses D_x+6), and
    basesyms   the materialised addresses (`%hi`/`%lo` into a register) that some access
               uses as its base, directly or through `addiu`; equiv_check compares data
               symbols by address with these (gatefp2)
    consts     constants used: ALU immediates, materialised values (lui/ori/addiu chains)
               that are consumed, shift amounts, literal-pool values
    mem        memory accesses: (load|store, base, offset, width, signed); stack accesses
               are kept apart in `stack`, since frame layout is register allocation
    compares   compares and branch conditions as (kind, left, right), polarity-free
    conds      per conditional branch: (compare, calls/stores only when true, only when
               false), which shows an inverted condition whatever the block layout
    argconsts  constants and data addresses in argument registers at each call
    refvals    the bytes each load from data reads (our literals; the original's data
               through build/main.elf)
    values     (for later gates) per instruction the symbolic values read and written;
               Call.args holds each call's argument values (the registers written since
               the previous call), Call.regs every argument register's value at the call
    stores     value-level stores off the stack: (offset, base, imm, width, value)
    stackstores value-level stores to the stack: (offset, slot, width, value); slot counts
               from the entry $sp, a register save's value is None (not tracked)
    loads      loads off the stack: (offset, base, imm, width)
    stackloads the stack slots a load reads back
    cmpvals    value-level compares: (offset, kind, left, right); kind lt, ltu, eq (either
               order), or f<cond> for c.cond.fmt; a branch on an slt result is the slt's
    returns    per return: (offset, v0, f0), the values after the delay slot

The gates' common run (report, units, pairing) is iter_gate_functions(); KnownFindings
and gate_line() apply config/gate_known.txt (reviewed findings, printed as KNOWN); their
selftests build cases with SelftestKit (the build's MWCC 3.0b38 and GNU as).

Values are tuples; describe(v) turns one into a short stable string such as `a0->0x10:w`
(the word at offset 0x10 of the first argument) or `D_004373E0` or `ret(func_00112B40)`.
"""
import bisect
import heapq
import math
import re
import struct
import sys
from collections import Counter
from pathlib import Path

import rabbitizer as rz

ROOT = Path(__file__).resolve().parent.parent

# ---------------------------------------------------------------- ELF reading

R_MIPS_32, R_MIPS_26, R_MIPS_HI16, R_MIPS_LO16, R_MIPS_GPREL16, R_MIPS_LITERAL = 2, 4, 5, 6, 7, 8
R_MIPS_PC16 = 10
SHT_SYMTAB, SHT_RELA, SHT_NOBITS, SHT_REL = 2, 4, 8, 9
STT_SECTION, STT_FUNC = 3, 2


class Sym:
    __slots__ = ("name", "value", "size", "type", "bind", "shndx")

    def __init__(self, name, value, size, info, shndx):
        self.name, self.value, self.size, self.shndx = name, value, size, shndx
        self.type, self.bind = info & 0xF, info >> 4

    @property
    def defined(self):
        return 0 < self.shndx < 0xFF00

    def __repr__(self):
        return f"Sym({self.name!r}, {self.value:#x}, sec {self.shndx})"


class Section:
    __slots__ = ("idx", "name", "type", "flags", "addr", "offset", "size", "link", "info", "data")


class Elf:
    """A little-endian ELF32 file: sections, symbols, relocations (REL and RELA)."""

    def __init__(self, path):
        self.path = str(path)
        b = Path(path).read_bytes()
        if b[:4] != b"\x7fELF" or b[4] != 1 or b[5] != 1:
            raise ValueError(f"{path}: not a little-endian ELF32 file")
        shoff, = struct.unpack_from("<I", b, 0x20)
        shentsize, shnum, shstrndx = struct.unpack_from("<HHH", b, 0x2E)
        self.sections = []
        for i in range(shnum):
            s = Section()
            (nm, s.type, s.flags, s.addr, s.offset, s.size, s.link, s.info, _al, _es) = \
                struct.unpack_from("<10I", b, shoff + i * shentsize)
            s.idx, s.name = i, nm
            s.data = b"" if s.type == SHT_NOBITS else b[s.offset:s.offset + s.size]
            self.sections.append(s)
        shstr = self.sections[shstrndx].data
        for s in self.sections:
            s.name = _cstr(shstr, s.name)
        self.symbols = []
        for s in self.sections:
            if s.type == SHT_SYMTAB:
                strtab = self.sections[s.link].data
                for nm, val, size, info, _o, shndx in struct.iter_unpack("<IIIBBH", s.data):
                    self.symbols.append(Sym(_cstr(strtab, nm), val, size, info, shndx))
                break
        # relocations by target section: {section index: {offset: [(type, sym, addend|None)]}}
        self.relocs = {}
        for s in self.sections:
            if s.type not in (SHT_REL, SHT_RELA):
                continue
            out = self.relocs.setdefault(s.info, {})
            if s.type == SHT_REL:
                for off, info in struct.iter_unpack("<II", s.data):
                    out.setdefault(off, []).append((info & 0xFF, self.symbols[info >> 8], None))
            else:
                for off, info, add in struct.iter_unpack("<IIi", s.data):
                    out.setdefault(off, []).append((info & 0xFF, self.symbols[info >> 8], add))

    def section_bytes(self, idx, off, n):
        d = self.sections[idx].data
        return d[off:off + n] if off + n <= len(d) else None

    def is_text(self, idx):
        s = self.sections[idx] if 0 < idx < len(self.sections) else None
        return s is not None and bool(s.flags & 4)  # SHF_EXECINSTR


def _cstr(tab, off):
    end = tab.find(b"\0", off)
    return tab[off:end].decode("latin-1")


# ---------------------------------------------------------------- the linked image

class Image:
    """build/main.elf: global symbol addresses and the bytes of the byte-identical build.
    Both sides' data references resolve here to absolute addresses, so `D_x+8` and a
    symbol at D_x+8 compare equal, and the original's pool literals can be read."""

    def __init__(self, path=None):
        self.path = Path(path) if path else ROOT / "build" / "main.elf"
        self._elf = None
        self.by_name = {}
        self.by_addr = {}

    def _load(self):
        if self._elf is not None or not self.path.exists():
            return
        self._elf = Elf(self.path)
        syms = [s for s in self._elf.symbols if s.defined and s.name and s.type != STT_SECTION
                and not s.name.startswith((".", "$"))]
        for s in sorted(syms, key=_name_rank):  # the split's names before linker symbols
            self.by_name.setdefault(s.name, s.value)
            self.by_addr.setdefault(s.value, s.name)
        self._addrs = sorted(self.by_addr)

    def label(self, addr):
        """A stable name for an address: the symbol there, or the nearest symbol below
        plus an offset (both sides then spell D_x+8 the same way)."""
        self._load()
        nm = self.by_addr.get(addr)
        if nm is not None:
            return nm
        i = bisect.bisect_right(getattr(self, "_addrs", []), addr) - 1
        if i >= 0 and addr - self._addrs[i] < 0x10000:
            return f"{self.by_addr[self._addrs[i]]}+{addr - self._addrs[i]:#x}"
        return f"abs_{addr:08X}"

    def addr(self, name):
        self._load()
        a = self.by_name.get(name)
        if a is None:
            base = demangle_base(name)
            if base != name:
                a = self.by_name.get(base)
        return a

    def name_at(self, addr):
        self._load()
        return self.by_addr.get(addr)

    def read(self, addr, n):
        self._load()
        if self._elf is None:
            return None
        for s in self._elf.sections:
            if s.type != SHT_NOBITS and s.flags & 2 and s.addr <= addr and addr + n <= s.addr + s.size:
                return s.data[addr - s.addr:addr - s.addr + n]
        return None

    def is_zero_init(self, addr, n):
        """True if [addr, addr + n) lies in a section with no bytes in the file (.bss)."""
        self._load()
        if self._elf is None:
            return False
        return any(s.type == SHT_NOBITS and s.flags & 2 and s.addr <= addr and addr + n <= s.addr + s.size
                   for s in self._elf.sections)

    def map_entries(self):
        """{object path: [(section name, address, size)]} from build/main.map (the
        linker map next to main.elf), in link order; discarded sections are left out."""
        if getattr(self, "_map", None) is None:
            self._map = {}
            mp = self.path.with_suffix(".map")
            if mp.exists():
                pat = re.compile(r"^ (\.[\w.]+)\s+0x([0-9a-fA-F]+)\s+0x([0-9a-fA-F]+)\s+(\S+\.o)\s*$")
                for line in mp.read_text(errors="replace").splitlines():
                    m = pat.match(line)
                    if m and int(m.group(2), 16):
                        self._map.setdefault(m.group(4), []).append(
                            (m.group(1), int(m.group(2), 16), int(m.group(3), 16)))
        return self._map

    def section_addrs(self, elf):
        """{section index: linked address} for the data sections of one of our objects.
        An objdiff base object (build/objdiff/src/X.c.o) takes the addresses of the linked
        build/src/X.c.o; sections pair in order by name and size, after leaving out what
        the build's dead-stripping drops (kept_sections()), so a section the link
        dropped or that differs in size stays unmapped."""
        try:
            rel = Path(elf.path).resolve().relative_to(ROOT).as_posix()
        except ValueError:
            return {}
        if rel.startswith("build/objdiff/"):
            rel = "build/" + rel[len("build/objdiff/"):]
        placed = placed_sections(ROOT / rel)
        entries = [e for e in self.map_entries().get(rel, []) if not e[0].startswith(".cplace.")]
        if not entries and not placed:
            return {}
        src = rel[len("build/"):-len(".o")]  # src/alchemy/x.c: dead_strip() finds the unit by it
        keep = kept_sections(elf, src)
        out = {}
        pos = {}
        used = set()
        kinds = {p[0] for p in placed}
        for s in elf.sections:
            if not s.flags & 2 or s.flags & 4 or s.size == 0 or s.idx not in keep:  # kept data only
                continue
            m = _CPLACE.match(s.name)
            if m:  # the linked object itself: the name is the address
                out[s.idx] = int(m.group(2), 16)
                continue
            if s.name in kinds:
                # Placed sections: the linked object lacks the data of functions still guarded
                # there, so order and size alone mis-pair. Pair by a name the section defines
                # (not the compiler's @N), else by size and bytes; a .bss section with neither
                # only when one candidate is left.
                names, data = _own_names(elf, s), _masked(elf, s)
                cand = [k for k, p in enumerate(placed) if k not in used and p[0] == s.name
                        and p[2] == s.size and (names & p[4] if names else p[3] == data)]
                if cand and (names or s.type != SHT_NOBITS or len(cand) == 1):
                    used.add(cand[0])
                    out[s.idx] = placed[cand[0]][1]
                continue
            lst = [e for e in entries if e[0] == s.name]
            i = pos.get(s.name, 0)
            j = next((k for k in range(i, len(lst)) if lst[k][2] == s.size), None)
            if j is not None:
                out[s.idx] = lst[j][1]
                pos[s.name] = j + 1
        return out


_CPLACE = re.compile(r"^\.cplace\.([\w.]+)\.([0-9A-Fa-f]{8})$")


def placed_sections(path):
    """[(kind, address, size, bytes, {names})] for the data sections tools/cc.py's place_data()
    named .cplace.KIND.VRAM in the linked object `path`, in object order, under their kind's
    name (.data, .rodata, .vtables, .bss...); names are the symbols each defines, the
    compiler's @N left out. tools/data_place.py links each at VRAM (the build's check proves
    it). build/main.map is no help: it lists them in address order, and ld wraps their long
    names onto a line of their own, which map_entries() does not read."""
    try:
        elf = Elf(path)
    except (OSError, ValueError):
        return []
    out = []
    for s in elf.sections:
        m = _CPLACE.match(s.name)
        if m:
            out.append(("." + m.group(1), int(m.group(2), 16), s.size, _masked(elf, s), _own_names(elf, s)))
    return out


def _own_names(elf, s):
    """The names a data section defines that both compiles of a unit share: not the
    compiler's @N, and not a split name tools/cc.py's name_data_refs() gave the base object."""
    return {y.name for y in elf.symbols if y.shndx == s.idx and y.name and y.name[0] != "@"
            and not _SPLIT_NAME.match(y.name)}


def _masked(elf, s):
    """A data section's bytes with each relocated word zeroed (name_data_refs() rewrites the
    base object's relocations)."""
    b = bytearray(s.data)
    for off in elf.relocs.get(s.idx, {}):
        b[off:off + 4] = bytes(len(b[off:off + 4]))
    return bytes(b)


def _cc():
    """tools/cc.py, the build's compile wrapper: the dead-strip and alignment rules live there,
    and the gates use them from there rather than keeping a copy."""
    import importlib
    import sys
    for d in (ROOT / "tools", ROOT / "build" / "tools-shared" / "mwccgap"):  # cc, mwccgap.elf
        if str(d) not in sys.path:
            sys.path.append(str(d))
    return importlib.import_module("cc")


DEADSTRIP_DIRS = _cc().DEADSTRIP_DIRS
DATA_ALIGN_DIRS = _cc().DATA_ALIGN_DIRS



class _Bytes:
    """A stand-in for the Path that cc.dead_strip() reads its object from and writes it to."""

    def __init__(self, data):
        self.data = data

    def read_bytes(self):
        return self.data

    def write_bytes(self, data):
        self.data = data


def kept_sections(elf, src, root=None):
    """Section indices of allocated sections the build keeps for our object `elf` compiled
    from `src` (src/game/x.c): tools/cc.py's dead_strip() runs on a copy in memory, and the
    sections it renames .dead are left out. Files outside cc.DEADSTRIP_DIRS keep everything.
    `root` (selftests) stands in for the repository: its asm/{non,}matchings/UNIT/ function
    files and config/symbol_addrs.txt are what dead_strip() reads."""
    alloc = {s.idx for s in elf.sections if s.flags & 2}  # SHF_ALLOC
    if not src or not src.startswith(DEADSTRIP_DIRS):
        return alloc
    cc = _cc()
    from mwccgap.elf import Elf as GapElf
    obj = _Bytes(Path(elf.path).read_bytes())
    saved = cc.ROOT, cc.SYMBOL_ADDRS
    try:
        if root is not None:
            cc.ROOT, cc.SYMBOL_ADDRS = Path(root), Path(root) / "config" / "symbol_addrs.txt"
        cc.dead_strip(obj, src)
    finally:
        cc.ROOT, cc.SYMBOL_ADDRS = saved
    secs = GapElf(obj.data).sections
    if len(secs) != len(elf.sections):
        raise RuntimeError(f"{elf.path}: cc.dead_strip() changed the section count")
    return {i for i in alloc if secs[i].name != ".dead"}


_SPLIT_NAME = re.compile(r"^(?:D|func|lbl)_([0-9A-Fa-f]{8})$")


def _is_table_of_code(elf, shndx, off):
    """A data word at (section, offset) that relocates into code: a switch's jump table."""
    for (t, sym, _) in elf.relocs.get(shndx, {}).get(off, []):
        if t == R_MIPS_32 and sym.defined and elf.is_text(sym.shndx):
            return True
    return False


_LINKER_NAME = re.compile(r"^_|_(START|END|VRAM|ROM_START|ROM_END|SIZE|TEXT_START|DATA_START)$")


def _name_rank(s):
    """Which of several names at one address to show: typed symbols, then the split's
    labels, then linker-script symbols (_fdata, main_VRAM) and locals."""
    linker = bool(_LINKER_NAME.search(s.name))
    return (s.type not in (STT_FUNC, 1), linker, s.bind == 0)


_MANGLED = re.compile(r"^(.+?)__(?:F|C|[0-9]+[A-Za-z_]).*$")


def demangle_base(name):
    """`func_00112B40__Fi` -> `func_00112B40`; `Draw__5ShapeFv` -> `Draw`. Only for pairing a
    mangled name in our C with the plain name the split gave the original."""
    m = _MANGLED.match(name)
    return m.group(1) if m and not name.startswith("__") else name


# ---------------------------------------------------------------- functions

class Func:
    def __init__(self, name, elf, secidx, start, size, side):
        self.name, self.elf, self.secidx, self.start, self.size, self.side = \
            name, elf, secidx, start, size, side
        data = elf.sections[secidx].data[start:start + size]
        self.words = [w for (w,) in struct.iter_unpack("<I", data[:len(data) & ~3])]
        rel = elf.relocs.get(secidx, {})
        self.relocs = {}  # function offset -> list of (type, Sym, addend|None)
        for off in range(start, start + len(self.words) * 4, 4):
            if off in rel:
                self.relocs[off - start] = rel[off]
        # trailing alignment nops after the last return are padding, not code
        while len(self.words) > 2 and self.words[-1] == 0 and self.words[-2] == 0 \
                and (len(self.words) - 1) * 4 not in self.relocs:
            self.words.pop()


def load_functions(path, side):
    """{name: Func} for every function symbol of an object. side is 'ours' or 'orig'."""
    elf = Elf(path)
    funcs = {}
    by_sec = {}
    for s in elf.symbols:
        if s.defined and elf.is_text(s.shndx) and s.type in (STT_FUNC, 0) and s.name \
                and not s.name.startswith((".L", "$", "L0")) and s.type != STT_SECTION:
            by_sec.setdefault(s.shndx, []).append(s)
    for sec, syms in by_sec.items():
        syms.sort(key=lambda s: s.value)
        end_sec = elf.sections[sec].size
        for i, s in enumerate(syms):
            if s.type != STT_FUNC:
                continue
            size = s.size or ((syms[i + 1].value if i + 1 < len(syms) else end_sec) - s.value)
            funcs[s.name] = Func(s.name, elf, sec, s.value, size, side)
    return funcs


# ---------------------------------------------------------------- symbolic values

ARG_GPR = list(range(4, 12))          # EABI a0-a7 ($4-$11)
ARG_FPR = list(range(12, 20))         # f12-f19
CALLER_SAVED_GPR = set(range(1, 16)) | {24, 25, 31}
CALLER_SAVED_FPR = set(range(0, 20))
GPR_NAMES = ["zero", "at", "v0", "v1", "a0", "a1", "a2", "a3", "a4", "a5", "a6", "a7", "t4",
             "t5", "t6", "t7", "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7", "t8", "t9",
             "k0", "k1", "gp", "sp", "fp", "ra"]
SP = ("g", 29)
MAX_DEPTH = 16
FACT_DEPTH = 4  # a value deeper than this is "?" in equiv_check's text facts

# Runtime conversions MWCC 2.3-991202 calls where the game's compiler has the instruction
# inline: `jal fptosi` with the float in f12 returns in v0 what `cvt.w.s f0, f12; mfc1 v0,
# f0` gives, so the call is read as that value and not as a call. (fptoui is not here: the
# game's code calls it too, and its inline form is a longer sequence.)
SOFT_CONVERSIONS = {"fptosi": ("cvt.w.s", ("f", 12))}

# Demanded bits (_demand_facts): the low bits a store of each width keeps.
FULL = (1 << 64) - 1
WIDTH_MASK = {"b": 0xFF, "h": 0xFFFF, "w": 0xFFFFFFFF}
MOVE_WITH_ZERO = ("paddub", "padduh", "padduw", "paddb", "paddh", "paddw", "por", "pxor")

COMMUTATIVE = {"add", "and", "or", "xor", "nor", "mult", "multu", "add.s", "mul.s", "max.s",
               "min.s", "c.eq.s", "paddw", "pand", "por", "pxor"}

WIDTH = {"BYTE": "b", "SHORT": "h", "WORD": "w", "DOUBLEWORD": "d", "QUADWORD": "q",
         "FLOAT": "f", "DOUBLEFLOAT": "df", "WORD_LEFT": "wl", "WORD_RIGHT": "wr",
         "DOUBLEWORD_LEFT": "dl", "DOUBLEWORD_RIGHT": "dr"}
NBYTES = {"b": 1, "h": 2, "w": 4, "d": 8, "q": 16, "f": 4, "df": 8}


# Spellings of one operation: an immediate form, a 64-bit form and a register form compute
# the same thing on the values this code handles, and the compiler picks among them.
OPNORM = {"addiu": "add", "daddiu": "add", "addu": "add", "daddu": "add", "dadd": "add",
          "addi": "add", "subu": "sub", "dsubu": "sub", "dsub": "sub", "andi": "and",
          "ori": "or", "xori": "xor", "slti": "slt", "sltiu": "sltu", "dsll": "sll",
          "dsrl": "srl", "dsra": "sra", "sllv": "sll", "srlv": "srl", "srav": "sra",
          "dsllv": "sll", "dsrlv": "srl", "dsrav": "sra", "dsll32": "sll32", "dsrl32": "srl32",
          "dsra32": "sra32", "negu": "neg", "dnegu": "neg", "multu": "multu", "mult1": "mult",
          "div1": "div", "divu1": "divu", "mflo1": "mflo", "mfhi1": "mfhi",
          "trunc.w.s": "cvt.w.s"}  # the EE FPU rounds toward zero only


FOLDS = {"add": lambda a, b: a + b, "sub": lambda a, b: a - b, "and": lambda a, b: a & b,
         "or": lambda a, b: a | b, "xor": lambda a, b: a ^ b, "mult": lambda a, b: a * b,
         "sll": lambda a, b: a << b, "sra": lambda a, b: a >> min(b, 63),
         "srl": lambda a, b: (a & 0xFFFFFFFF) >> b if b < 32 else 0}


def depth(v):
    """Nesting depth of a symbolic value."""
    if v is None or v[0] in ("const", "arg", "ref", "sp", "ret", "hi"):
        return 1
    if v[0] == "load":
        return 1 + depth(v[1])
    if v[0] == "op":
        return 1 + max((depth(a) for a in v[2]), default=0)
    if v[0] == "x":
        return 1 + depth(v[1]) if v[1] is not None else 1
    if v[0] == "alt":
        return 1 + max(depth(a) for a in v[1])
    return 1


def opname(name):
    return OPNORM.get(name, name)


def mkop(name, args, imm=None):
    """An expression value; None (unknown) if an operand is unknown or it nests too deep.
    An immediate becomes a constant operand, so `addiu x, 4` equals `addu x, (li 4)`."""
    if imm is not None:
        args = tuple(args) + (("const", imm),)
    if any(a is None for a in args):
        return None
    name = opname(name)
    if any(a[0] == "x" for a in args):
        v = _x_op(name, tuple(args))
        if v is not None:
            return v
    if len(args) == 2 and args[0][0] == "const" and args[1][0] == "const" and name in FOLDS \
            and (name != "sll" or 0 <= args[1][1] < 32):
        return ("const", _sx32(FOLDS[name](args[0][1], args[1][1])))  # a counter's first trip
    if name == "sra" and len(args) == 2 and args[1][0] == "const" and args[0][0] == "op" and args[0][1] == "sll" \
            and args[0][2][1:] == (args[1],) and args[0][2][0] is not None and args[0][2][0][0] == "const":
        bits = 64 - args[1][1]  # dsll32 and dsra32 of a constant: an `s16` of it
        c = args[0][2][0][1] & ((1 << bits) - 1)
        return ("const", _sx32(c - (1 << bits) if c >> (bits - 1) else c))
    if name in ("sra", "srl") and len(args) == 2 and args[1][0] == "const" and args[0][0] == "op" \
            and args[0][1] == "sll" and args[0][2][1:] == (args[1],) and args[0][2][0] is not None \
            and args[0][2][0][0] == "x":
        return args[0][2][0]  # dsll32 and dsra32 of an `s16` counter
    if name == "sub" and len(args) == 2 and args[0][0] == "op" and args[0][1] == "add" and args[1] in args[0][2] \
            and len(args[0][2]) == 2:
        return args[0][2][0] if args[0][2][1] == args[1] else args[0][2][1]  # end - start of a pointer loop
    if name == "sra" and len(args) == 2 and args[1][0] == "const" and args[0][0] == "op" and args[0][1] == "add" \
            and len(args[0][2]) == 2:
        # (n << k) + (1 << k) - 1 >> k: the same pointer loop's trip count, rounded
        for c, q in (args[0][2], args[0][2][::-1]):
            if c[0] == "const" and 0 <= c[1] < (1 << args[1][1]) and q[0] == "op" and q[1] == "sll" \
                    and q[2][1:] == (args[1],):
                return q[2][0]
    if name == "and" and len(args) == 2:
        c, q = args if args[0][0] == "const" else args[::-1]
        if c[0] == "const" and q[0] == "load" and q[4] and (
                (q[3] == "b" and c[1] & 0xFF == 0xFF) or (q[3] == "h" and c[1] & 0xFFFF == 0xFFFF)):
            return q  # a zero-extended field has no higher bits to clear
    if name == "add.s" and len(args) == 2 and ("const", 0) in args:
        return args[0] if args[1] == ("const", 0) else args[1]  # a sum starting from 0.0
    if name == "add" and len(args) == 2 and ("const", 0) in args and args[0][0] != args[1][0]:
        return args[0] if args[1] == ("const", 0) else args[1]
    if name in COMMUTATIVE:
        args = sorted(args, key=repr)
    v = ("op", name, tuple(args), None)
    return v if depth(v) <= MAX_DEPTH else None


# ---------------------------------------------------------------- values across a merge
#
# Where two paths bring different values to a block (analyze), the block's state keeps one of:
#   ("x", base, k, stride)  a walk: base + index * stride + k, the same whether a loop walks a
#                           pointer or adds a scaled index (base None: the index itself; k is
#                           the value on the first trip). What a loop keeps per trip.
#   ("phi", (block, key))   a value a loop changes in another way (`sum += p[i]`, `p = p->next`);
#                           func._phis[v] = [value on entry, value after a trip in terms of v].
#   ("alt", (a, b, ...))    one of these values: the merge of an if/else.
# describe() marks each with a "?", so equiv_check's facts about them stay "unknown origin".
ALT_MAX = 4


def _x_new(base, k, stride):
    """A walk, with a constant added to its base moved into k."""
    if base is not None:
        b, c = _split(base)
        if b is None or (b[0] not in ("refb", "spb") and c):
            base, k = b, k + c
    return ("x", base, _sx32(k), stride)


def _x_op(name, args):
    """An arithmetic operation on a walk, as a walk; None if it is not one."""
    if len(args) == 1:
        return args[0] if name == "mflo" else None  # after the `mult` below
    if len(args) != 2:
        return None
    a, b = args
    if name == "add":
        if a[0] != "x":
            a, b = b, a
        if b[0] == "const":
            return _x_new(a[1], a[2] + b[1], a[3])
        if b[0] == "x":
            if a[1] is not None and b[1] is not None:
                return None
            if a[1] is None and b[1] is None:
                return _x_new(None, a[2] + b[2], a[3] + b[3])  # 4i + i
            # an inner index on an outer walk: the steps it takes are the inner ones
            return _x_new(a[1] if a[1] is not None else b[1], a[2] + b[2], b[3] if a[1] is not None else a[3])
        base = b if a[1] is None else mkop("add", (a[1], b))
        return None if base is None else _x_new(base, a[2], a[3])
    if a[0] != "x":
        if name in ("mult", "multu") and a[0] == "const":
            a, b = b, a
        else:
            return None
    if name == "sub":
        if b[0] == "const":
            return _x_new(a[1], a[2] - b[1], a[3])
        if b[0] == "x" and a[1] == b[1]:
            if a[3] == b[3]:
                return ("const", _sx32(a[2] - b[2]))
            if a[1] is None:
                return _x_new(None, a[2] - b[2], abs(a[3] - b[3]))
        if b[0] != "x" and a[1] is not None:
            base = mkop("sub", (a[1], b))
            return None if base is None else _x_new(base, a[2], a[3])
        return None
    if b[0] != "const" or (a[1] is not None and name != "sll"):
        return None
    if name == "and" and a[1] is None and b[1] in (0xFF, 0xFFFF):
        return a  # a `u8` or `u16` counter
    if name in ("sra", "srl") and a[1] is None and 0 <= b[1] < 32 \
            and not (a[2] & ((1 << b[1]) - 1) or a[3] & ((1 << b[1]) - 1)):
        return _x_new(None, a[2] >> b[1], a[3] >> b[1])  # after the sll of an `s16` counter
    if name == "sll" and 0 <= b[1] < 32:
        base = None if a[1] is None else mkop("sll", (a[1], b))
        if a[1] is not None and base is None:
            return None
        return _x_new(base, a[2] << b[1], a[3] << b[1])
    if name in ("mult", "multu") and a[1] is None:
        return _x_new(None, a[2] * b[1], abs(a[3] * b[1]))
    return None


def _split(v):
    """v as (base, k), v = base + k. Data and stack addresses have their base without an offset."""
    if v[0] == "const":
        return None, v[1]
    if v[0] == "op" and v[1] == "add" and len(v[2]) == 2:
        a, b = v[2]
        if a is not None and a[0] == "const" and b is not None and b[0] != "const":
            a, b = b, a
        if b is not None and b[0] == "const" and a is not None and a[0] != "const":
            base, k = _split(a)
            return base, k + b[1]
    if v[0] == "sp":
        return ("spb",), v[1]
    if v[0] == "ref":
        key = v[2]
        if key[0] == "abs":
            return ("refb", "abs"), key[1]
        if key[0] == "local" and isinstance(key[2], int):
            return ("refb",) + key[:2] + key[3:], key[2]
    return v, 0


def _same_walk(v, w):
    """Is v, not a walk itself, a point of the walk w?"""
    return _split(v)[0] == (None if w[1] is None else _split(w[1])[0])


def _gen_of(a, b, phis, seen=()):
    """b is a with some parts generalised to what a loop makes of them: a block after a loop
    that first saw the first trip's value (a counter's 0), then the loop's."""
    if a == b:
        return True
    if a is None or b is None:
        return False
    if b[0] == "x":
        if a[0] == "x":
            return a[1] == b[1] or (a[1] is not None and b[1] is not None and _gen_of(a[1], b[1], phis, seen))
        return _same_walk(a, b)
    if b[0] == "phi":
        eq = phis.get(b)
        return eq is not None and b not in seen and _gen_of(a, eq[0], phis, seen + (b,))
    if a[0] != b[0]:
        return False
    if b[0] == "load":
        return a[2:] == b[2:] and _gen_of(a[1], b[1], phis, seen)
    if b[0] == "op":
        return a[1] == b[1] and len(a[2]) == len(b[2]) and all(
            _gen_of(x, y, phis, seen) for x, y in zip(a[2], b[2]))
    return False


def _alt(a, b):
    vs = set(a[1] if a[0] == "alt" else (a,)) | set(b[1] if b[0] == "alt" else (b,))
    if len(vs) > ALT_MAX:
        return None
    v = ("alt", tuple(sorted(vs, key=repr)))
    return v if depth(v) <= MAX_DEPTH and not _too_big(v, 400) else None


def _too_big(v, n):
    """Does v have more than n nodes? Merges in a row double a value's tree."""
    stack = [v]
    while stack:
        x = stack.pop()
        n -= 1
        if n < 0:
            return True
        if x is None:
            continue
        if x[0] == "load" or x[0] == "x":
            stack.append(x[1])
        elif x[0] == "op":
            stack.extend(x[2])
        elif x[0] == "alt":
            stack.extend(x[1])
    return False


def _join(a, b, back, t, key, phis):
    """The value of a state key at block t, holding a so far, when an edge brings b (back: the
    edge closes a loop). The result only ever generalises a, so the analysis ends."""
    if a == b:
        return a
    if a is None or b is None:
        return None
    if a[0] == "phi" and a[1] == (t, key):
        eq = phis[a]
        if back:
            eq[1] = b
        else:
            eq[0] = _join(eq[0], b, False, t, key, phis)
        return a
    if a[0] == "x" and b[0] == "x" and a[1] == b[1]:
        s = math.gcd(a[3], b[3], abs(b[2] - a[2]))
        # a second loop goes on from where a first walk stopped: whole trips of that walk say
        # nothing about the element, the index counts them
        k = a[2] % a[3] if back and a[3] and s != a[3] else a[2]
        return a if s == a[3] and k == a[2] else ("x", a[1], k, s)
    if back and a[0] != "x" and b[0] == "x" and _same_walk(a, b):
        # the walk comes back a trip on: it starts at what entered
        ka, kb = _split(a)[1], b[2]
        if b[1] is not None and _split(b[1])[0] != b[1]:  # a data or stack address as the base
            return ("x", a, 0, math.gcd(b[3], abs(kb)))
        return ("x", b[1], _sx32(ka), math.gcd(b[3], abs(kb - ka)))
    if back and a[0] != "x" and b[0] != "x":
        ba, ka = _split(a)
        bb, kb = _split(b)
        if ba == bb and ka != kb:
            if ba is not None and ba[0] in ("refb", "spb"):
                return ("x", a, 0, abs(kb - ka))
            return ("x", ba, _sx32(ka), abs(kb - ka))
    if _gen_of(a, b, phis):
        return b
    if _gen_of(b, a, phis):
        return a
    if back:
        v = ("phi", (t, key))
        phis[v] = [a, b]
        return v
    return _alt(a, b)


def _merge(preds, t, phis):
    """The state entering block t from its predecessors' states."""
    first = None
    for s in sorted(preds):
        out = preds[s]
        if first is None:
            first = dict(out)
            continue
        new = {"written": first["written"] | out["written"]}
        for k, v in first.items():
            if k == "written":
                continue
            o = out.get(k)
            if o == v:
                new[k] = v
            elif isinstance(v, tuple) and o is not None:
                j = _join(v, o, False, t, k, phis)
                if j is not None:
                    new[k] = j
        first = new
    return first


def _forget(old, out):
    """The state after too many visits: keep only what has not changed."""
    new = {k: v for k, v in old.items() if k != "written" and out.get(k) == v}
    new["written"] = old["written"] | out["written"]
    return new


def _order(blocks):
    """Blocks' reverse postorder. A loop's blocks come before those after it, whichever end
    the loop's test is at: the higher-addressed successor is walked first."""
    post, seen = [], {0}
    stack = [(0, iter(sorted(blocks[0][1], reverse=True)))]
    while stack:
        s, it = stack[-1]
        t = next(it, None)
        if t is None:
            post.append(s)
            stack.pop()
        elif t not in seen:
            seen.add(t)
            stack.append((t, iter(sorted(blocks[t][1], reverse=True))))
    return {s: n for n, s in enumerate(reversed(post))}


def describe(v, d=3):
    """A short, register-free description of a symbolic value."""
    if v is None or (d <= 3 and depth(v) > FACT_DEPTH):
        return "?"
    k = v[0]
    if k == "x":
        b = "" if v[1] is None else describe(v[1], d - 1)
        return f"{b}[?]" + (f"{v[2]:+#x}" if v[2] else "")
    if k == "phi":
        return "?loop"
    if k == "alt":
        return "?alt"
    if k == "const":
        return hex(v[1]) if v[1] >= 0 else "-" + hex(-v[1])
    if k == "arg":
        return v[1]
    if k == "ref":
        return v[1]
    if k == "sp":
        return f"sp{v[1]:+#x}"
    if k == "ret":
        return f"ret({v[1]})"
    if k == "load":
        if d <= 0:
            return "*"
        return f"{describe(v[1], d - 1)}->{v[2]:#x}:{v[3]}{'u' if v[4] else ''}"
    if k == "op":
        if d <= 0:
            return v[1]
        parts = [describe(a, d - 1) for a in v[2]]
        if v[3] is not None:
            parts.append(hex(v[3]) if v[3] >= 0 else "-" + hex(-v[3]))
        return f"{v[1]}({','.join(parts)})"
    if k == "hi":
        return f"%hi({v[1][1].name})" if isinstance(v[1], tuple) and len(v[1]) == 3 else f"%hi({v[1]})"
    return repr(v)


class Call:
    __slots__ = ("kind", "target", "offset", "args", "idx", "regs")

    def __init__(self, kind, target, offset):
        self.kind, self.target, self.offset, self.args, self.idx = kind, target, offset, {}, 0
        self.regs = {}

    def __repr__(self):
        return f"{self.kind} {self.target} @{self.offset:#x}"


class Facts:
    def __init__(self, func):
        self.func = func
        self.ninstr = 0
        self.frame = 0
        self.calls = []
        self.order = Counter()
        self.refs = Counter()
        self.refacc = Counter()      # names accessed through a known data address in a base
        self.refmat = Counter()      # (key, name) of each address materialised in a register
        self.refderive = Counter()   # (key, key + k) for each addiu on a known address
        self.refbase = Counter()     # keys of known addresses used as an access's base
        self.basesyms = set()        # names in refmat that reach a refbase (analyze)
        self.consts = Counter()
        self.addrfold = Counter()  # constants folded into an access's offset (_addr_fold)
        self.shifts = Counter()      # sra and srl as the code has them, before _demand_facts
        self.argconsts = Counter()   # (callee, arg register, const or address) at a call
        self.mem = Counter()
        self.stack = Counter()
        self.compares = Counter()
        self.conds = Counter()       # (compare, events only when true, only when false)
        self.literals = Counter()    # (width, hex) loaded from our own read-only data
        self.refvals = Counter()     # (data name, width, hex) for every load from data
        self.values = {}             # offset -> (reads, writes) for later gates
        self.stores = []             # (offset, base, imm, width, value) off the stack
        self.stackstores = []        # (offset, slot, width, value) on the stack
        self.loads = []              # (offset, base, imm, width) off the stack
        self.stackloads = set()      # stack slots read back
        self.cmpvals = []            # (offset, kind, left, right) with values
        self.returns = []            # (offset, v0, f0) after the return's delay slot
        self.unknown = []            # instructions the decoder did not know


# ---------------------------------------------------------------- the analysis

class Context:
    """Shared state for one run: the linked image for resolving symbols."""

    def __init__(self, image=None, map_locals=False):
        """map_locals: resolve our object's local data (string literals, static tables,
        each in its own MWCC section) to the address the linked build gave it, through
        build/main.map, and a split name such as D_0043CC30 to its address when main.elf
        does not define it. Both sides then name the same bytes the same way. Off by
        default (equiv_check keeps its own literal pairing). A section the map does not
        place (its function is still assembly in the linked build) or a table of code
        addresses takes the address pair_locals() found for it."""
        self.image = image if image is not None else Image()
        self.map_locals = map_locals
        self._secaddr = {}
        self._paired = {}  # (our Elf, section index) -> address in the image
        self._local_elf = {}  # (section name, index) of a local key -> our Elf (shifted)

    def pair_locals(self, ours, orig):
        """Pair our function's local data sections with the original's data labels, as
        tools/cc.py's name_data_refs() does for the objdiff objects: each %lo or %gp_rel
        operand of ours that names one of our data sections, set against the original's
        operand at the same place (in order when both have the same kinds of operands,
        else at the same offset), places that section where the original's operand points,
        if its bytes are the image's bytes there and each relocated word in it points
        where the image's word does (a string, a table of pointers, a switch's table).
        Only used with map_locals, and only for sections the map does not place."""
        if not self.map_locals:
            return
        mine, theirs = _addr_operands(ours), _addr_operands(orig)
        if [k for _, k, _, _ in mine] == [k for _, k, _, _ in theirs]:
            pairs = list(zip(mine, theirs))
        else:
            at = {(o, k): r for r in theirs for o, k in [r[:2]]}
            pairs = [(r, at[r[:2]]) for r in mine if r[:2] in at]
        elf = ours.elf
        for (_o, k, sym, add), (_, _, osym, oadd) in pairs:
            if not sym.defined or elf.is_text(sym.shndx) or not elf.sections[sym.shndx].flags & 2:
                continue
            if sym.type != STT_SECTION and sym.bind != 0:
                continue  # a global or weak name resolves through main.elf
            key = (elf, sym.shndx)
            off = (sym.value if sym.type != STT_SECTION else 0) + add
            if key in self._paired or (not _is_table_of_code(elf, sym.shndx, off)
                                       and self.section_addr(elf, sym.shndx) is not None):
                continue
            if k == R_MIPS_HI16 or (osym.defined and osym.bind == 0):
                continue
            target, _ = self.named(osym.name, oadd)
            if target[0] != "abs":
                continue
            base = target[1] - off
            if self._section_is_at(elf, sym.shndx, base):
                self._paired[key] = base

    def _section_is_at(self, elf, shndx, base):
        """Are our data section's bytes the image's at `base`, relocated words included?"""
        sec = elf.sections[shndx]
        if sec.type == SHT_NOBITS or not sec.size:
            return False
        img = self.image.read(base, sec.size)
        if img is None:
            return False
        mine = bytearray(sec.data)
        for o, lst in elf.relocs.get(shndx, {}).items():
            for (t, sym, add) in lst:
                if t != R_MIPS_32 or o + 4 > len(mine):
                    return False
                add = add if add is not None else int.from_bytes(mine[o:o + 4], "little")
                want = int.from_bytes(img[o:o + 4], "little")
                if self._abs_of(elf, sym, add, shndx, base) != want:
                    return False
                mine[o:o + 4] = img[o:o + 4]
        return bytes(mine) == img

    def local_is_image(self, func, key, n, addr):
        """Are n bytes of our local data at key the image's at addr (zero in .bss), relocated
        words included? For a template our object places elsewhere than the original's."""
        if key[0] != "local":
            return False
        img = self.image.read(addr, n)
        if img is None and self.image.is_zero_init(addr, n):
            img = bytes(n)
        if img is None:
            return False
        elf, start = func.elf, key[2]
        for sec in _key_sections(elf, key):
            if sec.type == SHT_NOBITS or start + n > sec.size:
                continue
            mine = bytearray(elf.section_bytes(sec.idx, start, n))
            for o, lst in elf.relocs.get(sec.idx, {}).items():
                if not start <= o < start + n:
                    continue
                for t, sym, add in lst:
                    i = o - start
                    if t != R_MIPS_32 or i + 4 > n:
                        return False
                    add = add if add is not None else int.from_bytes(mine[i:i + 4], "little")
                    if self._abs_of(elf, sym, add, sec.idx, addr - start) != int.from_bytes(img[i:i + 4], "little"):
                        return False
                    mine[i:i + 4] = img[i:i + 4]
            return bytes(mine) == img
        return False

    def _abs_of(self, elf, sym, add, shndx, base):
        """The image address of our symbol + addend, or None: a name main.elf has, a place
        in one of our functions (through that function's name), or this same section."""
        if not sym.defined:
            a = self.image.addr(sym.name)
            return None if a is None else (a + add) & 0xFFFFFFFF
        off = (sym.value if sym.type != STT_SECTION else 0) + add
        if sym.shndx == shndx:
            return base + off
        if elf.is_text(sym.shndx):
            funcs = [s for s in elf.symbols if s.shndx == sym.shndx and s.type == STT_FUNC and s.value <= off]
            f = max(funcs, key=lambda s: s.value, default=None)
            a = self.image.addr(f.name) if f is not None else None
            return None if a is None else a + off - f.value
        if sym.bind != 0 and sym.type != STT_SECTION:
            a = self.image.addr(sym.name)
            return None if a is None else a + add
        return None

    # A data or function symbol + addend -> (key, display name). The key is an absolute
    # address when main.elf knows the symbol, so both sides agree.
    def resolve(self, func, sym, addend):
        elf = func.elf
        if sym.type == STT_SECTION or (sym.defined and sym.bind == 0):
            sec = elf.sections[sym.shndx] if sym.defined else None
            off = (sym.value if sym.type != STT_SECTION else 0) + addend
            if sec is not None and elf.is_text(sym.shndx):
                # a local function or label in our own object
                for s in elf.symbols:
                    if s.shndx == sym.shndx and s.type == STT_FUNC and s.value == off:
                        return self.named(s.name, 0)
                return ("local", sec.name, off), f"{sec.name}+{off:#x}"
            if sec is not None and self.map_locals:
                a = None if _is_table_of_code(elf, sym.shndx, off) else self.section_addr(elf, sym.shndx)
                if a is None:
                    a = self._paired.get((elf, sym.shndx))
                if a is not None:
                    return ("abs", a + off), self.image.label(a + off)
            if sec is None:
                return ("local", sym.name, off), f"{sym.name}+{off:#x}" if off else sym.name
            # the key carries the section index: MWCC gives each literal its own section,
            # and several share a name (.lit4); a unit can also have several .data or
            # .rodata sections, so every local datum reads its own section
            self._local_elf[(sec.name, sym.shndx)] = elf
            return ("local", sec.name, off, sym.shndx), _local_name(elf, sym.shndx, off)
        return self.named(sym.name, addend)

    def named(self, name, addend):
        a = self.image.addr(name)
        if a is None and self.map_locals:
            m = _SPLIT_NAME.match(name)
            a = int(m.group(1), 16) if m else None
        if a is not None:
            return ("abs", a + addend), self.image.label(a + addend)
        nm = demangle_base(name)
        return ("sym", nm, addend), f"{nm}+{addend:#x}" if addend else nm

    def section_addr(self, elf, shndx):
        """The linked address of one data section of our object, or None."""
        m = self._secaddr.get(elf.path)
        if m is None:
            m = self._secaddr[elf.path] = self.image.section_addrs(elf)
        return m.get(shndx)

    def is_jumptable(self, func, key, nm):
        """A switch's table: the split names it jtbl_X; the compiler's is local data
        whose words relocate into code."""
        if nm.startswith("jtbl_"):
            return True
        if key[0] != "local":
            return False
        elf = func.elf
        for s in _key_sections(elf, key):
            if not s.flags & 4:
                for (t, sym, _) in elf.relocs.get(s.idx, {}).get(key[2], []):
                    if t == R_MIPS_32 and sym.defined and elf.is_text(sym.shndx):
                        return True
        return False

    def shifted(self, key, k):
        """(key, name) of a data address moved by k bytes."""
        if key[0] == "jtbl":
            return key, "jtbl"
        if key[0] == "abs":
            return ("abs", key[1] + k), self.image.label(key[1] + k)
        off = key[2] + k
        elf = self._local_elf.get((key[1],) + key[3:]) if len(key) > 3 else None
        if elf is not None:
            # the name resolve gives that address, so a load's value pairs by the name
            # its reference has (refs and refvals agree)
            return key[:2] + (off,) + key[3:], _local_name(elf, key[3], off)
        return (key[0], key[1], off) + key[3:], f"{key[1]}+{off:#x}" if off else key[1]

    def local_bytes(self, func, key, n):
        """Bytes of read-only local data in our object (a literal pool entry)."""
        if key[0] != "local":
            return None
        elf = func.elf
        for s in _key_sections(elf, key):
            if not s.flags & 4 and s.type != SHT_NOBITS:
                return elf.section_bytes(s.idx, key[2], n)
        return None


def _key_sections(elf, key):
    """The sections a local key names: the one of its index (resolve), else (an older key
    without one) each section of its name."""
    if len(key) > 3:
        return [elf.sections[key[3]]]
    return [s for s in elf.sections if s.name == key[1]]

def _local_name(elf, shndx, off):
    """The display name of our local datum at off in section shndx (.lit4, .data, .rodata).
    When other sections share the name (MWCC gives each literal its own; a unit can have
    several .data or .rodata), the name is the nearest label at or before off (@2883,
    @2883+0x4; fingerprints leave the number out, KnownFindings), else the name and
    section index (.data#12+0x4), so two data of one
    function have two names and equiv_check pairs each with the original's datum by the
    bytes it loads. A section with a name of its own keeps the name (.data+0x10)."""
    name = elf.sections[shndx].name
    if sum(1 for s in elf.sections if s.name == name) > 1:
        labels = [(s.value, s.name) for s in elf.symbols if s.defined and s.shndx == shndx
                  and s.name and s.type != STT_SECTION and s.bind == 0 and s.value <= off]
        if labels:
            # the nearest label at or before off: @133, @133+0x4
            v, lab = max(labels, key=lambda t: t[0])
            return f"{lab}+{off - v:#x}" if off != v else lab
        name = f"{name}#{shndx}"
    return f"{name}+{off:#x}" if off else name


def _r(x, field):
    """A register operand of x, or None when x has no such operand."""
    try:
        return getattr(x, field)
    except RuntimeError:
        return None


def _rv(x, field):
    r = _r(x, field)
    return r.value if r is not None else 0


def _sx16(x):
    return x - 0x10000 if x & 0x8000 else x


def _reg_gpr(e):
    return ("g", e.value)


def _reg_fpr(e):
    return ("f", e.value)


def decode(func):
    out = []
    for i, w in enumerate(func.words):
        out.append(rz.Instruction(w, i * 4, rz.InstrCategory.R5900))
    return out


def _jump_local(func, x, i):
    """The instruction index a j (not jal) lands on inside func, or None if it leaves."""
    field = (x.getRaw() & 0x3FFFFFF) << 2
    rl = func.relocs.get(i * 4)
    if not rl:
        target = field
    else:
        t, sym, add = rl[0]
        if t != R_MIPS_26 or not sym.defined or sym.shndx != func.secidx:
            return None
        target = (0 if sym.type == STT_SECTION else sym.value) + (add if add is not None else field)
    idx = (target - func.start) // 4
    return idx if 0 <= idx < len(func.words) else None


def call_target(func, ctx, x, i):
    """The display name of the function a jal, or a j leaving func, names (what _step puts in
    Call.target); None for a jump inside func or a call through a register."""
    if not x.isJType() or (not x.isFunctionCall() and _jump_local(func, x, i) is not None):
        return None
    for t, sym, add in func.relocs.get(i * 4, []):
        if t == R_MIPS_26:
            field = (x.getRaw() & 0x3FFFFFF) << 2
            return ctx.resolve(func, sym, add if add is not None else (field if sym.type == STT_SECTION else 0))[1]
    return f"abs_{x.getInstrIndexAsVram():08X}"


def _blocks(func, ins):
    """Basic blocks: {start: (end_exclusive, [successor starts])}. A branch's delay slot is
    the last instruction of its block."""
    n = len(ins)
    leaders = {0}
    targets = {}
    for i, x in enumerate(ins):
        if x.isBranch() or (x.isJump() and not x.isFunctionCall()):
            t = None
            if x.isBranch():
                t = (x.vram + x.getBranchOffset()) // 4
                rl = [r for r in func.relocs.get(i * 4, []) if r[0] == R_MIPS_PC16]
                if rl:
                    # GNU as leaves a branch to a global or local label as a PC16
                    # relocation: target = S + A + 4, with A the field << 2 (REL)
                    _, sym, add = rl[0]
                    if sym.defined and sym.shndx == func.secidx:
                        a = add if add is not None else _sx16(x.getRaw() & 0xFFFF) << 2
                        s = 0 if sym.type == STT_SECTION else sym.value
                        t = (s + a + 4 - func.start) // 4
            elif x.isJType():
                t = _jump_local(func, x, i)
            if t is not None and 0 <= t < n:
                targets[i] = t
                leaders.add(t)
            if i + 2 <= n:
                leaders.add(i + 2)
    starts = sorted(leaders)
    blocks = {}
    for k, s in enumerate(starts):
        e = starts[k + 1] if k + 1 < len(starts) else n
        succ = []
        last = e - 1
        br = last - 1 if last - 1 >= s and (ins[last - 1].isBranch() or ins[last - 1].isJump()) \
            and not ins[last - 1].isFunctionCall() else None
        if br is None:
            if e < n:
                succ.append(e)
        else:
            x = ins[br]
            if br in targets:
                succ.append(targets[br])
            if x.isBranch() and not x.isUnconditionalBranch():
                if e < n:
                    succ.append(e)
        blocks[s] = (e, succ, br)
    # blocks nobody reaches (jump-table cases) are entered from every jr that is not a return
    reached = {s for _, (_, sc, _) in blocks.items() for s in sc} | {0}
    orphans = [s for s in blocks if s not in reached]
    for s, (e, succ, br) in blocks.items():
        if br is not None and ins[br].isJumptableJump():
            succ.extend(orphans)
    return blocks, targets


def analyze(func, ctx):
    f = Facts(func)
    ins = decode(func)
    f.ninstr = sum(1 for x in ins if not x.isNop())
    blocks, targets = _blocks(func, ins)
    entry = {SP: ("sp", 0), ("g", 0): ("const", 0)}
    for k, r in enumerate(ARG_GPR):
        entry[("g", r)] = ("arg", f"a{k}")
    for k, r in enumerate(ARG_FPR):
        entry[("f", r)] = ("arg", f"f{r}")
    entry["written"] = frozenset()
    state_in = {0: entry}
    rpo = _order(blocks)
    headers = {t for s, (_, succ, _) in blocks.items() for t in succ
               if s in rpo and t in rpo and rpo[s] >= rpo[t]}
    edges = {}  # block without a loop's back edge -> {predecessor: its state on the last visit}
    phis = func._phis = {}
    work = [(0, 0)]
    queued = {0}
    visits = Counter()
    results = {}  # block start -> list of per-instruction records from the final pass
    passes = 0
    while work and passes < 4000:
        passes += 1
        s = heapq.heappop(work)[1]
        queued.discard(s)
        st = dict(state_in[s])
        e, succ, br = blocks[s]
        recs = []
        fall_state = None
        for i in range(s, e):
            if br is not None and i == br + 1 and ins[br].isBranchLikely():
                fall_state = dict(st)
            recs.append(_step(func, ctx, ins, i, st))
            if i - 1 >= s and ins[i - 1].isReturn() and recs[i - 1 - s] is not None:
                recs[i - 1 - s]["ret"] = (st.get(("g", 2)), st.get(("f", 0)))
        results[s] = recs
        for t in succ:
            out = st
            if fall_state is not None and t == e and br is not None and ins[br].isBranchLikely():
                out = fall_state
            changed = t not in state_in
            if t not in headers:
                # the latest state of every edge, so what a loop's first trip showed its
                # later blocks is gone once the loop has settled
                visits[t] += 1
                preds = edges.setdefault(t, {})
                preds[s] = out
                new = _merge(preds, t, phis) if visits[t] < 40 else _forget(state_in[t], out)
                if changed or new != state_in[t]:
                    state_in[t] = new
                    changed = True
            elif changed:
                state_in[t] = dict(out)
            else:
                old = state_in[t]
                visits[t] += 1
                back = rpo.get(s, 0) >= rpo.get(t, 0)
                new = {"written": old["written"] | out["written"]}
                changed = new["written"] != old["written"]
                for k, v in old.items():
                    if k == "written":
                        continue
                    o = out.get(k)
                    if o == v:
                        new[k] = v
                    elif isinstance(v, tuple) and o is not None and visits[t] < 40:
                        j = _join(v, o, back, t, k, phis)
                        if j is not None:
                            new[k] = j
                        changed = changed or j != v
                    else:
                        changed = True
                if changed:
                    state_in[t] = new
            if changed and t not in queued:
                queued.add(t)
                heapq.heappush(work, (rpo.get(t, 1 << 30), t))
    # collect facts from the final records, in address order
    call_sites = []
    for s in sorted(results):
        for rec in results[s]:
            if rec is None:
                continue
            f.values[rec["off"]] = (rec.get("reads"), rec.get("writes"))
            if "store" in rec:
                f.stores.append((rec["off"],) + rec["store"])
            if "stackslot" in rec:
                f.stackstores.append((rec["off"],) + rec["stackslot"])
            if "load" in rec:
                f.loads.append((rec["off"],) + rec["load"])
            if "stackload" in rec:
                f.stackloads.add(rec["stackload"])
            if "cmpv" in rec:
                f.cmpvals.append((rec["off"],) + rec["cmpv"])
            if "ret" in rec:
                f.returns.append((rec["off"],) + rec["ret"])
            slot = rec.get("slot")  # a call's delay slot, applied inside the call
            if slot is not None:
                if "store" in slot:
                    f.stores.append((slot["off"],) + slot["store"])
                if "stackslot" in slot:
                    f.stackstores.append((slot["off"],) + slot["stackslot"])
                if "load" in slot:
                    f.loads.append((slot["off"],) + slot["load"])
                if "stackload" in slot:
                    f.stackloads.add(slot["stackload"])
                if "cmpv" in slot:
                    f.cmpvals.append((slot["off"],) + slot["cmpv"])
            for kind, item in rec.get("facts", []):
                if kind == "call":
                    call_sites.append((rec["off"], item))
                elif kind == "frame":
                    f.frame = max(f.frame, item)
                else:
                    getattr(f, kind)[item] += 1
    # a constant added into an address is part of the access (mem), not a constant of its own
    for k, n in f.addrfold.items():
        c = ("const", k)
        if c in f.consts:
            f.consts[c] -= min(n, f.consts[c])
            if not f.consts[c]:
                del f.consts[c]
    # the materialised addresses some access uses as its base, directly or after addiu
    kids = {}
    for (p, c) in f.refderive:
        kids.setdefault(p, set()).add(c)
    for (key, nm) in f.refmat:
        seen, todo = set(), [key]
        while todo:
            k = todo.pop()
            if k in seen:
                continue
            seen.add(k)
            if k in f.refbase:
                f.basesyms.add(nm)
                break
            todo.extend(kids.get(k, ()))
    call_sites.sort(key=lambda c: c[0])
    for lst in (f.stores, f.stackstores, f.loads, f.cmpvals, f.returns):
        lst.sort(key=lambda t: t[0])
    for k, (_, c) in enumerate(call_sites):
        c.idx = k
        f.calls.append(c)
    f.order = _call_order(f.calls, blocks)
    f.conds = _cond_facts(f, results, blocks, targets, ins)
    for i, x in enumerate(ins):
        if not x.isValid() and x.getRaw() != 0:
            f.unknown.append(i * 4)
    _demand_facts(f, results)
    return f


def _demand(v, m, loads, ops, seen):
    """Propagate the demanded bits m of value v to its leaves: loads[load] and ops[op] get
    the union of the bits something that leaves the function reads from them."""
    if v is not None and m and v[0] == "x" and v[1] is not None:
        _demand(v[1], FULL, loads, ops, seen)
    if v is not None and m and v[0] == "alt":
        for a in v[1]:
            _demand(a, m, loads, ops, seen)
    if v is None or not m or v[0] not in ("load", "op") or (v, m) in seen:
        return
    seen.add((v, m))
    if v[0] == "load":
        loads[v] = loads.get(v, 0) | m
        _demand(v[1], FULL, loads, ops, seen)  # an address: every bit
        return
    ops[v] = ops.get(v, 0) | m
    name, args = v[1], v[2]
    const = [a[1] & FULL for a in args if a is not None and a[0] == "const"]
    rest = [a for a in args if a is None or a[0] != "const"]
    low = (1 << m.bit_length()) - 1  # carries move up only
    if name in MOVE_WITH_ZERO and len(args) == 2 and ("const", 0) in args:
        demands = [m]
    elif name == "and" and const:
        demands = [m & const[0]]
    elif name in ("or", "xor", "nor"):
        demands = [m]
    elif name in ("add", "sub", "neg", "mult", "multu"):
        demands = [low]
    elif name in ("sll", "srl", "sra") and len(args) == 2 and const and len(rest) == 1:
        s = const[0]
        if s >= 32:
            demands = [FULL]
        elif name == "sll":
            # a 32-bit sll sign-extends bit 31 - s into the upper word
            demands = [(m >> s) | ((1 << (31 - s)) if m >> 31 else 0)]
        else:
            d = (m << s) & FULL
            if name == "sra" and m >> (32 - s):  # demanded bits that copy the sign
                d |= 0x80000000 | (1 << 63)
            demands = [d]
    else:
        demands = [FULL]
    for a in rest:
        _demand(a, demands[0], loads, ops, seen)


def _demand_facts(f, results):
    """A light demanded-bits pass: facts that differ only in bits nothing reads are made
    the same on both sides.

    The bits each value contributes are followed back from what leaves the function: a store
    keeps its width's low bits, everything else (an address, a compare, a call's argument, a
    return value, a value the analysis loses) keeps all; v0 or f0 at a return that is also a
    stored value counts as a void function's temporary. Then:
    - a byte, halfword or word load of which only bits inside its width are read has no
      signedness (`lb` and `lbu` before an `sb`; `lh` and `lhu` before an `sh`): its memory
      fact is recorded unsigned;
    - an `sra` none of whose sign-filled bits are read, or whose operand is a zero-extended
      byte or halfword, counts as `srl`;
    - an `andi` or `xori` constant that covers every demanded bit is not a constant of its own
      (`andi 0xFF` before an `sb` masks nothing; `xori 0xFF` there is `nor` with $zero);
    - `sll k` then `srl k` counts as the mask it is (`& 0x0FFFFFFF` for k = 4).
    A store to the stack counts as a store of its width (a local passed by address).
    A use the analysis has lost (a value merged from two paths) is not seen, so a load read
    in full on one path only may be counted narrow."""
    f.shifts = Counter({k: n for k, n in f.consts.items() if k[0] == "shift" and k[1] in ("sra", "srl")})
    loads, ops, seen = {}, {}, set()

    def full(v):
        _demand(v, FULL, loads, ops, seen)

    for _, base, _, width, val in f.stores:
        full(base)
        _demand(val, WIDTH_MASK.get(width, FULL), loads, ops, seen)
    for _, _, a, b in f.cmpvals:
        full(a), full(b)
    # v0 or f0 at a return that the function also stores is taken for a temporary of a void
    # function, as behav_check does
    for eq in getattr(f.func, "_phis", {}).values():
        full(eq[0]), full(eq[1])
    passed = {s[4] for s in f.stores}
    for _, v0, f0 in f.returns:
        for v in (v0, f0):
            if v not in passed:
                full(v)
    for c in f.calls:
        for v in list(c.args.values()) + list(c.regs.values()):
            full(v)
    for recs in results.values():
        for rec in recs:
            for r in ([rec] + ([rec["slot"]] if rec and rec.get("slot") else [])) if rec else ():
                reads = r.get("reads") or ()
                if "writes" in r:
                    if r["writes"] is None:  # the result is lost: count every bit as read
                        for v in reads:
                            full(v)
                elif reads:  # a memory access's base, a jump's target
                    full(reads[0])
                if "stackstore" in r:  # a local passed by address keeps its width's bits
                    width, val = r["stackstore"]
                    _demand(val, WIDTH_MASK.get(width, FULL), loads, ops, seen)
    if not loads and not ops:
        return
    for v, m in loads.items():
        _, base, imm, width, uns = v
        if not uns and width in WIDTH_MASK and not m & ~WIDTH_MASK[width]:
            key = ("load", describe(base, 2), imm, width, True)
            n = f.mem.pop(key, 0)
            if n:
                f.mem[key[:4] + (False,)] += n
    for v, m in ops.items():
        name, args = v[1], v[2]
        k = [a[1] & FULL for a in args if a is not None and a[0] == "const"]
        if name == "sra" and len(args) == 2 and k and k[0] < 32:
            a = args[0]
            zext = a is not None and a[0] == "load" and a[4] and a[3] in ("b", "h")
            if zext or not m >> (32 - k[0]):
                key = ("shift", "sra", k[0])
                if f.consts.get(key):
                    f.consts[key] -= 1
                    f.consts[("shift", "srl", k[0])] += 1
                    if not f.consts[key]:
                        del f.consts[key]
        elif name == "srl" and len(args) == 2 and k and 0 < k[0] < 64 and args[0] is not None \
                and args[0][0] == "op" and args[0][1] == "sll" and args[0][2][1:] == (("const", k[0]),):
            # sll k then srl k clears the top k bits (dsll32/dsrl32: of the doubleword): the
            # `and` with the mask
            sll, srl = ("shift", "sll", k[0]), ("shift", "srl", k[0])
            if f.consts.get(sll) and f.consts.get(srl):
                for key in (sll, srl):
                    f.consts[key] -= 1
                    if not f.consts[key]:
                        del f.consts[key]
                mask = 0xFFFFFFFF >> k[0] if k[0] < 32 else (1 << (64 - k[0])) - 1
                f.consts[("const", mask & 0xFFFFFFFF)] += 1
        elif name in ("and", "xor") and k and not m & ~k[0]:
            key = ("const", k[0] & 0xFFFFFFFF)
            if f.consts.get(key):
                f.consts[key] -= 1
                if not f.consts[key]:
                    del f.consts[key]


def _call_order(calls, blocks):
    """Counter of (A, B, A reaches B, B reaches A) over pairs of calls, from the CFG."""
    if len(calls) < 2:
        return Counter()
    starts = sorted(blocks)

    def block_of(off):
        i = off // 4
        best = 0
        for s in starts:
            if s <= i:
                best = s
            else:
                break
        return best

    reach = {}

    def reachable(b):
        if b in reach:
            return reach[b]
        seen, stack = set(), list(blocks[b][1])
        while stack:
            x = stack.pop()
            if x in seen or x not in blocks:
                continue
            seen.add(x)
            stack.extend(blocks[x][1])
        reach[b] = seen
        return seen

    out = Counter()
    for a in calls:
        for b in calls:
            if a is b:
                continue
            ba, bb = block_of(a.offset), block_of(b.offset)
            if ba == bb:
                ab = a.offset < b.offset or ba in reachable(ba)
                ba_ = b.offset < a.offset or ba in reachable(ba)
            else:
                ab, ba_ = bb in reachable(ba), ba in reachable(bb)
            out[(a.target, b.target, ab, ba_)] += 1
    return out


def _step(func, ctx, ins, i, st):
    """Apply instruction i to state st and return a record of reads, writes and facts."""
    x = ins[i]
    off = i * 4
    if x.isNop():
        return None
    name = x.getOpcodeName()
    uid = x.uniqueId.name
    rels = func.relocs.get(off, [])
    facts = []
    rec = {"off": off, "op": name, "facts": facts}

    def g(r):
        if r is None:
            return None
        return st.get(("g", r.value)) if r.value else ("const", 0)

    def fp(r):
        return st.get(("f", r.value)) if r is not None else None

    def setg(r, v):
        if r is not None and r.value:
            if v is not None:
                st[("g", r.value)] = v
            else:
                st.pop(("g", r.value), None)
            if r.value in ARG_GPR:
                st["written"] = st["written"] | {("g", r.value)}

    def setf(r, v):
        if r is None:
            return
        if v is not None:
            st[("f", r.value)] = v
        else:
            st.pop(("f", r.value), None)
        if r.value in ARG_FPR:
            st["written"] = st["written"] | {("f", r.value)}

    def use_const(v):
        if v is not None and v[0] == "const" and v[1] not in (0,):
            facts.append(("consts", ("const", v[1] & 0xFFFFFFFF)))
        elif v is not None and v[0] == "ref":
            facts.append(("consts", ("addr", v[1])))

    reloc = None
    for t, sym, add in rels:
        if t in (R_MIPS_HI16, R_MIPS_LO16, R_MIPS_GPREL16, R_MIPS_LITERAL, R_MIPS_26):
            reloc = (t, sym, add)

    # ---- calls and jumps
    if x.isFunctionCall() or (x.isJump() and not x.isJrRa()) or x.isReturn():
        if x.isReturn():
            facts.append(("frame", 0))
            return rec
        if x.isJType():
            t = None
            if not x.isFunctionCall() and _jump_local(func, x, i) is not None:
                return rec  # a jump inside the function
            if reloc and reloc[0] == R_MIPS_26:
                sym = reloc[1]
                field = (x.getRaw() & 0x3FFFFFF) << 2
                add = reloc[2] if reloc[2] is not None else (field if sym.type == STT_SECTION else 0)
                t = ctx.resolve(func, sym, add)[1]
            else:
                t = f"abs_{x.getInstrIndexAsVram():08X}"
            if t in SOFT_CONVERSIONS:
                r = _soft_conversion(func, ctx, ins, i, st, rec, t)
                if not x.isFunctionCall():  # a tail call: what it returns is what this returns
                    r["ret"] = (st.get(("g", 2)), None)
                return r
            c = Call("jal" if x.isFunctionCall() else "tail", t, off)
        else:  # jalr / jr through a register
            v = g(_r(x, "rs"))
            if v is not None and v[0] == "ref":
                c = Call("jal" if x.isFunctionCall() else "tail", v[1], off)
            elif not x.isFunctionCall() and (_is_switch(v) or (
                    (v is None or v[0] in ("phi", "alt") or (v[0] == "load" and (
                        v[1] is None or v[1][0] in ("phi", "alt"))))
                    and _has_jump_table(func, ctx))):
                # a table jump; the index expression may be lost (too deep, or merged)
                rec["reads"] = (v,)
                facts.append(("compares", ("switch", describe(v), "")))
                return rec
            else:
                c = Call("jalr" if x.isFunctionCall() else "tail", describe(v), off)
            rec["reads"] = (v,)
        # arguments: the delay slot runs before the call
        if i + 1 < len(ins) and not ins[i + 1].isNop():
            slot = _step(func, ctx, ins, i + 1, st)
            if slot is not None:
                facts.extend(slot.get("facts", []))
                rec["slot"] = slot
        for r in ARG_GPR:
            c.regs[GPR_NAMES[r]] = st.get(("g", r))
        for r in ARG_FPR:
            c.regs[f"f{r}"] = st.get(("f", r))
        for r in st["written"]:
            v = st.get(r)
            reg = GPR_NAMES[r[1]] if r[0] == "g" else f"f{r[1]}"
            c.args[reg] = v
            if v is not None and v[0] in ("const", "ref"):
                facts.append(("argconsts", (c.target, reg, describe(v))))
        facts.append(("call", c))
        if c.kind == "tail":
            rec["ret"] = (("ret", c.target), ("ret", c.target))
        for r in list(st):
            if not isinstance(r, tuple):
                continue
            if (r[0] == "g" and r[1] in CALLER_SAVED_GPR) or (r[0] == "f" and r[1] in CALLER_SAVED_FPR):
                del st[r]
        st["written"] = frozenset()
        if x.isFunctionCall():
            st[("g", 2)] = ("ret", c.target)
            st[("f", 0)] = ("ret", c.target)
        st["skip_next"] = i + 1
        return rec
    if st.get("skip_next") == i:  # the delay slot of a call, already applied
        del st["skip_next"]
        return None
    st.pop("skip_next", None)

    # ---- memory
    if x.doesLoad() or x.doesStore():
        width = WIDTH.get(x.getAccessType().name, x.getAccessType().name)
        signed = x.doesLoad() and not x.doesUnsignedMemoryAccess() and width in ("b", "h", "w")
        imm = _sx16(x.getRaw() & 0xFFFF)
        base = g(_r(x, "rs"))
        if reloc and reloc[0] in (R_MIPS_LO16, R_MIPS_GPREL16, R_MIPS_LITERAL):
            addr, nm = _lo_ref(func, ctx, reloc, x, base)
            facts.append(("refs", nm))
            base, imm = addr, 0
            if base is not None and base[0] == "x" and base[2]:
                base, imm = ("x", base[1], 0, base[3]), base[2]
        else:
            base, imm = _addr_fold(base, imm, facts)
            if base is not None and base[0] == "ref" and len(base) > 2:
                facts.append(("refbase", base[2]))
                base = _shift_ref(ctx, base, imm)
                imm = 0
                if base[1] != "jtbl":
                    facts.append(("refacc", base[1]))
        kind = "load" if x.doesLoad() else "store"
        if base is not None and base[0] == "sp":
            slot = ("stack", base[1] + imm, width)
            facts.append(("stack", (kind, width)))
            if x.doesStore():
                st[slot] = _store_value(x, st, g, fp)
                rec["stackstore"] = (width, st[slot])
                rec["stackslot"] = (base[1] + imm, width, st[slot])
            else:
                val = st.get(slot)
                if val is not None and width in ("b", "h") and val[0] != "const":
                    # what the slot gives back is its bytes: `sh` of a sum, then `lhu`, keeps
                    # the low half whichever way the sum's parts were read
                    val = mkop("sext" if signed else "zext", (val, ("const", 8 if width == "b" else 16)))
                _set_load_dest(x, st, setg, setf, val)
                rec["stackload"] = base[1] + imm
            rec["reads"] = (base,)
            return rec
        bdesc = describe(base, 2)
        if base is not None and base[0] == "x" and base[1] is not None and base[1][0] == "sp":
            # a local array: where the frame puts it is no fact
            facts.append(("mem", (kind, "sp[?]", 0, width, bool(signed))))
        else:
            facts.append(("mem", (kind, bdesc, imm, width, bool(signed))))
        if x.doesLoad():
            val = ("load", base, imm, width, not signed and width in ("b", "h", "w"))
            if base is not None and base[0] == "ref":
                # A load from data: our own read-only data is a literal (its value is
                # the constant); the original's data comes from the linked image and is
                # only a candidate, since it may be a variable.
                n = NBYTES.get(width)
                lit = ctx.local_bytes(func, base[2], n) if n else None
                raw = lit
                if raw is None and n and base[2][0] == "abs":
                    raw = ctx.image.read(base[2][1], n)
                if raw is not None:
                    facts.append(("refvals", (base[1], width, raw.hex())))
                if lit is not None:
                    facts.append(("literals", (width, lit.hex())))
            _set_load_dest(x, st, setg, setf, val)
            rec["reads"] = (base,)
            rec["load"] = (base, imm, width)
        else:
            sv = _store_value(x, st, g, fp)
            use_const(sv)
            rec["reads"] = (base, sv)
            rec["store"] = (base, imm, width, sv)
        return rec

    # ---- hi/lo pairs and constants
    imm16 = x.getRaw() & 0xFFFF
    if uid == "cpu_lui":
        if reloc and reloc[0] == R_MIPS_HI16:
            setg(_r(x, "rt"), ("hi", reloc, imm16))
        else:
            setg(_r(x, "rt"), ("const", _sx32(imm16 << 16)))
        return rec
    if reloc and reloc[0] in (R_MIPS_LO16, R_MIPS_GPREL16) and uid in ("cpu_addiu", "cpu_daddiu", "cpu_ori"):
        v, nm = _lo_ref(func, ctx, reloc, x, g(_r(x, "rs")))
        facts.append(("refs", nm))
        if v is not None and v[0] == "ref" and len(v) > 2:
            facts.append(("refmat", (v[2], nm)))
        setg(_r(x, "rt"), v)
        return rec

    # ---- branches and compares
    if x.isBranch():
        rec["branch"] = _branch_fact(x, uid, g, st, facts)
        cv = _branch_values(uid, g(_r(x, "rs")), g(_r(x, "rt")))
        if cv is not None:
            rec["cmpv"] = cv
        return rec

    if uid in ("cpu_slt", "cpu_sltu"):
        a, b = g(_r(x, "rs")), g(_r(x, "rt"))
        facts.append(("compares", ("lt" if uid == "cpu_slt" else "ltu", describe(a), describe(b))))
        rec["cmpv"] = ("lt" if uid == "cpu_slt" else "ltu", a, b)
        use_const(a), use_const(b)
        setg(_r(x, "rd"), mkop(name, (a, b)))
        return rec
    if uid in ("cpu_slti", "cpu_sltiu"):
        a = g(_r(x, "rs"))
        k = _sx16(imm16)
        facts.append(("compares", ("lt" if uid == "cpu_slti" else "ltu", describe(a), describe(("const", k)))))
        rec["cmpv"] = ("lt" if uid == "cpu_slti" else "ltu", a, ("const", k))
        setg(_r(x, "rt"), mkop(name, (a, ("const", k))))
        return rec
    if name.startswith("c.") and (name.endswith(".s") or name.endswith(".d")):
        a, b = fp(_r(x, "fs")), fp(_r(x, "ft"))
        cond = name[2:-2]
        da, db = describe(a), describe(b)
        if cond == "eq":
            da, db = sorted((da, db))
        facts.append(("compares", ("f" + cond, da, db)))
        rec["cmpv"] = ("f" + cond, a, b)
        st["fcc"] = ("op", name, (a, b), None)
        return rec

    # ---- moves between files
    if uid in ("cpu_mtc1", "cpu_dmtc1"):
        v = g(_r(x, "rt"))
        setf(_r(x, "fs"), v)
        return rec
    if uid in ("cpu_mfc1", "cpu_dmfc1"):
        setg(_r(x, "rt"), fp(_r(x, "fs")))
        return rec
    if name in ("mov.s", "mov.d"):
        setf(_r(x, "fd"), fp(_r(x, "fs")))
        return rec

    # ---- integer ALU with an immediate
    if x.isIType() and x.hasOperandAlias(rz.OperandType.cpu_immediate) and x.modifiesRt():
        a = g(_r(x, "rs"))
        k = imm16 if uid in ("cpu_andi", "cpu_ori", "cpu_xori") else _sx16(imm16)
        if a is not None and a[0] == "const":
            v = _fold(uid, a[1], k)
            setg(_r(x, "rt"), ("const", v) if v is not None else None)
            return rec
        if a is not None and a[0] == "sp":
            if uid in ("cpu_addiu", "cpu_daddiu"):
                if _rv(x, "rt") == 29 and k < 0:
                    facts.append(("frame", -k))
                setg(_r(x, "rt"), ("sp", a[1] + k))
            else:
                setg(_r(x, "rt"), None)
            return rec
        if a is not None and a[0] == "ref" and uid in ("cpu_addiu", "cpu_daddiu"):
            v = _shift_ref(ctx, a, k)
            if len(a) > 2:
                facts.append(("refderive", (a[2], v[2])))
            setg(_r(x, "rt"), v)
            return rec
        if k:
            facts.append(("consts", ("const", k & 0xFFFFFFFF)))
        setg(_r(x, "rt"), mkop(name, (a,), k))
        return rec

    # ---- integer register moves (or/addu/daddu with $zero; MWCC's `paddub rd, rs, $zero`)
    if uid in ("cpu_or", "cpu_addu", "cpu_daddu") or name == "move" or name in MOVE_WITH_ZERO:
        a, b = g(_r(x, "rs")), g(_r(x, "rt"))
        if _rv(x, "rt") == 0 or _rv(x, "rs") == 0:
            setg(_r(x, "rd"), a if _rv(x, "rt") == 0 else b)
            return rec

    # ---- shifts
    if uid in ("cpu_sll", "cpu_srl", "cpu_sra", "cpu_dsll", "cpu_dsrl", "cpu_dsra",
               "cpu_dsll32", "cpu_dsrl32", "cpu_dsra32"):
        a = g(_r(x, "rt"))
        sa = x.sa + (32 if name.endswith("32") else 0)
        base = opname(name[:-2] if name.endswith("32") else name)
        if sa:
            facts.append(("consts", ("shift", base, sa)))
        setg(_r(x, "rd"), mkop(base, (a,), sa) if sa else a)
        return rec

    # ---- conditional moves: the destination's old value is the other case
    if uid in ("cpu_movz", "cpu_movn"):
        # the same test as a branch around a move
        cond = g(_r(x, "rt"))
        if cond is None or cond[0] != "op" or cond[1] not in ("slt", "sltu"):  # slt recorded its own
            facts.append(("compares", ("eq",) + tuple(sorted((describe(cond), describe(("const", 0)))))))
        setg(_r(x, "rd"), mkop(name, (g(_r(x, "rd")), g(_r(x, "rs")), g(_r(x, "rt")))))
        rec["reads"] = (g(_r(x, "rs")), g(_r(x, "rt")))
        rec["writes"] = st.get(("g", _rv(x, "rd")))
        return rec

    # ---- the second multiply/divide pipeline has its own LO and HI
    if name in ("div1", "divu1", "mult1", "multu1"):
        a, b = g(_r(x, "rs")), g(_r(x, "rt"))
        v = mkop(name, (a, b))
        st["lo1"] = v
        rec["reads"] = (a, b)
        if x.modifiesRd():
            setg(_r(x, "rd"), v)
        rec["writes"] = v
        return rec
    if name in ("mflo1", "mfhi1"):
        v = mkop(name, (st.get("lo1"),))
        setg(_r(x, "rd"), v)
        rec["writes"] = v
        return rec

    # ---- the VU0 accumulator: mula.s and adda.s start a sum, madda.s adds to it, madd.s ends
    # it, so a fused sum reads as the mul.s and add.s the other spelling has (known difference 2)
    if name in ("mula.s", "madda.s", "adda.s", "madd.s", "msuba.s", "msub.s"):
        a, b = fp(_r(x, "fs")), fp(_r(x, "ft"))
        term = mkop("add.s" if name == "adda.s" else "mul.s", (a, b))
        rec["reads"] = (a, b)
        if name in ("mula.s", "adda.s"):
            st["acc"] = term
        elif name in ("madda.s", "msuba.s"):
            st["acc"] = mkop("add.s" if name == "madda.s" else "sub.s", (st.get("acc"), term))
        else:
            v = mkop("add.s" if name == "madd.s" else "sub.s", (st.get("acc"), term))
            setf(_r(x, "fd"), v)
            rec["writes"] = v
        return rec

    # ---- anything else: dest = op(sources)
    reads = []
    if x.readsRs():
        reads.append(g(_r(x, "rs")))
    if x.readsRt():
        reads.append(g(_r(x, "rt")))
    if x.readsFs():
        reads.append(fp(_r(x, "fs")))
    if x.readsFt():
        reads.append(fp(_r(x, "ft")))
    if x.readsFd():
        reads.append(fp(_r(x, "fd")))
    for v in reads:
        use_const(v)
    v = mkop(name, tuple(reads))
    rec["reads"] = tuple(reads)
    wrote = False
    if x.modifiesRd():
        setg(_r(x, "rd"), v)
        wrote = True
    if x.modifiesRt() and not x.doesLoad():
        setg(_r(x, "rt"), v)
        wrote = True
    if x.modifiesFd():
        setf(_r(x, "fd"), v)
        wrote = True
    elif x.modifiesFs():
        setf(_r(x, "fs"), v)
        wrote = True
    if x.modifiesFt() and not wrote:
        setf(_r(x, "ft"), v)
    if x.modifiesHI() or x.modifiesLO():
        st["lo"] = v
    if x.readsLO() or x.readsHI():
        if x.modifiesRd():
            setg(_r(x, "rd"), mkop(name, (st.get("lo"),)))
    rec["writes"] = v
    return rec


def _sx32(v):
    v &= 0xFFFFFFFF
    return v - (1 << 32) if v & 0x80000000 else v


def _fold(uid, a, k):
    if uid in ("cpu_addiu", "cpu_daddiu"):
        return _sx32(a + k)
    if uid == "cpu_ori":
        return _sx32(a | k)
    if uid == "cpu_andi":
        return a & k
    if uid == "cpu_xori":
        return _sx32(a ^ k)
    if uid == "cpu_slti":
        return int(a < k)
    if uid == "cpu_sltiu":
        return int((a & 0xFFFFFFFF) < (k & 0xFFFFFFFF))
    return None


def _addr_fold(base, imm, facts):
    """Move constants added to an access's base into its offset. `lui at, 2; addu at, p, at;
    sw x, -0x7a24(at)` and `lui v1, 1; ori v1, 0x85dc; addu v1, p, v1; sw x, 0(v1)` both
    become p->0x185dc, as do `addiu v0, a0, 4; lw 8(v0)` and `lw 0xc(a0)`. Each folded
    constant is counted in `addrfold`; analyze() takes those off `consts`."""
    if base is not None and base[0] == "x" and base[2]:
        facts.append(("addrfold", base[2] & 0xFFFFFFFF))
        return ("x", base[1], 0, base[3]), _sx32(imm + base[2])
    while base is not None and base[0] == "op" and base[1] == "add" and len(base[2]) == 2:
        a, b = base[2]
        if a is not None and a[0] == "const" and b is not None and b[0] != "const":
            k, rest = a[1], b
        elif b is not None and b[0] == "const" and a is not None and a[0] != "const":
            k, rest = b[1], a
        else:
            break
        facts.append(("addrfold", k & 0xFFFFFFFF))
        base, imm = rest, _sx32(imm + k)
    return base, imm


def _shift_ref(ctx, v, k):
    key, nm = ctx.shifted(v[2], k)
    return ("ref", nm, key)


def _addr_operands(func):
    """A function's %hi, %lo and %gp_rel operands in order: [(offset, type, Sym, addend)].
    The addend of a %lo is the full one, its %hi's immediate (the nearest before it of the
    same symbol) included; a %hi's is 0 (it is only kept for pairing in order)."""
    out = []
    his = {}
    for o, lst in sorted(func.relocs.items()):
        for (t, sym, add) in lst:
            if t not in (R_MIPS_HI16, R_MIPS_LO16, R_MIPS_GPREL16):
                continue
            imm = func.words[o // 4] & 0xFFFF
            if t == R_MIPS_HI16:
                his[id(sym)] = imm
                out.append((o, t, sym, 0))
                continue
            if add is None:
                hi = 0
                if t == R_MIPS_LO16:
                    hi = his.get(id(sym))
                    if hi is None:
                        hi = next((func.words[p // 4] & 0xFFFF for p, rl in sorted(func.relocs.items())
                                   for (tt, ss, _) in rl if tt == R_MIPS_HI16 and ss is sym), 0)
                add = _sx32((hi << 16) + _sx16(imm))
            out.append((o, t, sym, add))
    return out


def _lo_ref(func, ctx, reloc, x, base, _unused=0):
    """The data address a %lo (or %gp_rel) half names, paired with its %hi through the
    register value (base) or, when the flow lost it, any %hi of the same symbol. A base of
    %hi plus an index (`table[i]`, a jump table) gives add(symbol, index)."""
    t, sym, add = reloc
    index = ()
    hi_v = base
    walk = None
    if base is not None and base[0] == "x" and base[1] is not None and base[1][0] == "hi":
        walk, hi_v = base, base[1]
    if base is not None and base[0] == "op" and base[1] == "add":
        his = [a for a in base[2] if a is not None and a[0] == "hi"]
        if len(his) == 1:
            hi_v = his[0]
            index = tuple(a for a in base[2] if a is not his[0])
    if add is not None:  # RELA: the addend is explicit
        addend = add
    else:  # REL: the addend is (%hi immediate << 16) + sign-extended %lo immediate
        lo = _sx16(x.getRaw() & 0xFFFF)
        hi = 0
        if t == R_MIPS_LO16:
            if hi_v is not None and hi_v[0] == "hi" and hi_v[1][1] is sym:
                hi = hi_v[2]
            else:
                hits = [func.words[o // 4] & 0xFFFF for o, rl in sorted(func.relocs.items())
                        for (tt, ss, _) in rl if tt == R_MIPS_HI16 and ss is sym]
                hi = hits[0] if hits else 0
        addend = _sx32((hi << 16) + lo)
    key, nm = ctx.resolve(func, sym, addend)
    if ctx.is_jumptable(func, key, nm):
        key, nm = ("jtbl",), "jtbl"  # a switch table: ours is local data, theirs jtbl_X
        if base is None:  # the index is lost: the entry read is unknown, not the first
            return None, nm
    ref = ("ref", nm, key)
    if walk is not None:
        return ("x", ref, walk[2], walk[3]), nm
    if index:
        return ("op", "add", tuple(sorted((ref,) + index, key=repr)), None), nm
    return ref, nm


def _is_switch(v):
    """A jr target loaded from a table indexed by a value, or from a switch table whose
    index the analysis lost: a switch, not a tail call."""
    return v is not None and v[0] == "load" and v[1] is not None and (
        v[1][0] in ("op", "x") or (v[1][0] == "ref" and v[1][1] == "jtbl"))


def _has_jump_table(func, ctx):
    """Does the function address a switch table (the split's jtbl_X, or our local data whose
    words relocate into code)? Then a `jr` through a word loaded from a lost address is the
    switch, not a call (game2: func_002AF9B0's table index nests too deep to follow)."""
    has = getattr(func, "_jtbl", None)
    if has is None:
        has = False
        for rl in func.relocs.values():
            for t, sym, _ in rl:
                if t not in (R_MIPS_HI16, R_MIPS_LO16):
                    continue
                if sym.name.startswith("jtbl_") or (
                        sym.defined and not func.elf.is_text(sym.shndx)
                        and any(_is_table_of_code(func.elf, sym.shndx, o)
                                for o in func.elf.relocs.get(sym.shndx, {}))):
                    has = True
        func._jtbl = has
    return has


def _soft_conversion(func, ctx, ins, i, st, rec, target):
    """A call to a runtime conversion (SOFT_CONVERSIONS) read as the instruction it stands
    for: the delay slot runs, then v0 holds the converted argument. It is no call (the
    original has the instruction inline), but as at a call the caller-saved registers are
    lost: our code keeps nothing in them across it."""
    if i + 1 < len(ins) and not ins[i + 1].isNop():
        slot = _step(func, ctx, ins, i + 1, st)
        if slot is not None:
            rec["facts"].extend(slot.get("facts", []))
            rec["slot"] = slot
    op, reg = SOFT_CONVERSIONS[target]
    arg = st.get(reg)
    rec["reads"] = (arg,)
    for r in list(st):
        if isinstance(r, tuple) and ((r[0] == "g" and r[1] in CALLER_SAVED_GPR)
                                     or (r[0] == "f" and r[1] in CALLER_SAVED_FPR)):
            del st[r]
    st["written"] = frozenset()
    v = mkop(op, (arg,))
    if v is not None:
        st[("g", 2)] = v
    st["skip_next"] = i + 1
    return rec


def _set_load_dest(x, st, setg, setf, val):
    if x.modifiesFt() or x.uniqueId.name in ("cpu_lwc1", "cpu_ldc1"):
        setf(_r(x, "ft"), val)
    elif x.uniqueId.name in ("r5900_lqc2",):
        pass
    else:
        setg(_r(x, "rt"), val)


def _store_value(x, st, g, fp):
    u = x.uniqueId.name
    if u in ("cpu_swc1", "cpu_sdc1"):
        return fp(_r(x, "ft"))
    if u == "r5900_sqc2":
        return None
    return g(_r(x, "rt"))


def _branch_fact(x, uid, g, st, facts):
    """Record a branch's compare (polarity-free) and return (compare, taken when true), or
    None for an unconditional branch."""
    u = uid[4:] if uid.startswith("cpu_") else uid
    if u.endswith("l") and u not in ("bal",):
        u = u[:-1]  # branch likely: same condition
    if u in ("bc1t", "bc1f"):
        c = st.get("fcc")
        cmp = (c[1], describe(c[2][0]), describe(c[2][1])) if c is not None else ("fcc", "?", "?")
        if cmp[0] == "c.eq.s":
            cmp = ("c.eq.s",) + tuple(sorted(cmp[1:]))
        cmp = ("f" + cmp[0][2:-2],) + cmp[1:] if cmp[0].startswith("c.") else cmp
        return cmp, u == "bc1t"  # the c.cond.fmt before it recorded the compare
    a = g(_r(x, "rs"))
    if u in ("beqz", "bnez"):  # their own instruction ids, without an rt
        u = u[:-1]
    if u in ("beq", "bne"):
        b = g(_r(x, "rt")) if _r(x, "rt") is not None else ("const", 0)
        for v, w in ((a, b), (b, a)):
            if w == ("const", 0) and v is not None and v[0] == "op" and v[1] in ("slt", "sltu"):
                # the slt recorded the compare; beqz takes the branch when it is false
                return (_LT[v[1]], describe(v[2][0]), describe(v[2][1])), u == "bne"
        if a == ("const", 0) and b == ("const", 0):
            return None  # an unconditional b
        da, db = sorted((describe(a), describe(b)))
        facts.append(("compares", ("eq", da, db)))
        return ("eq", da, db), u == "beq"
    if u in ("bltz", "bgez", "bltzal", "bgezal"):
        cmp = ("lt", describe(a), "0")
        facts.append(("compares", cmp))
        return cmp, u.startswith("bltz")
    if u in ("blez", "bgtz"):
        cmp = ("lt", "0", describe(a))
        facts.append(("compares", cmp))
        return cmp, u == "bgtz"
    return None


_LT = {"slt": "lt", "sltu": "ltu"}


def _branch_values(uid, a, b):
    """A conditional branch's compare as values (kind, left, right), polarity-free like
    _branch_fact; None when the compare was recorded elsewhere (slt, c.cond) or there is
    none."""
    u = uid[4:] if uid.startswith("cpu_") else uid
    if u.endswith("l") and u != "bal":
        u = u[:-1]
    zero = ("const", 0)
    if u in ("beqz", "bnez"):  # their own instruction ids, without an rt
        u, b = u[:-1], zero
    if u in ("beq", "bne"):
        for v, w in ((a, b), (b, a)):
            if w == zero and v is not None and v[0] == "op" and v[1] in ("slt", "sltu"):
                return None
        if a == zero and b == zero:
            return None
        return ("eq", a, b)
    if u in ("bltz", "bgez", "bltzal", "bgezal"):
        return ("lt", a, zero)
    if u in ("blez", "bgtz"):
        return ("lt", zero, a)
    return None


def _cond_facts(f, results, blocks, targets, ins):
    """For each conditional branch: (compare, events only when true, events only when
    false), where events are the calls and stores reachable on one side and not the other.
    Swapping the two sides is how an inverted condition shows, whatever the layout."""
    events = {}
    for s, recs in results.items():
        ev = []
        for rec in recs:
            if rec is None:
                continue
            for kind, item in rec.get("facts", []):
                if kind == "call":
                    ev.append(f"call {item.target}")
                elif kind == "mem" and item[0] == "store":
                    ev.append(f"store {item[1]}{item[2]:+#x}:{item[3]}")
        events[s] = ev
    reach = {}

    def closure(b):
        if b not in reach:
            seen, stack = set(), [b]
            while stack:
                x = stack.pop()
                if x in seen or x not in blocks:
                    continue
                seen.add(x)
                stack.extend(blocks[x][1])
            reach[b] = seen
        return reach[b]

    out = Counter()
    for s, recs in results.items():
        e, succ, br = blocks[s]
        if br is None or br not in targets or e not in blocks:
            continue
        rec = next((r for r in recs if r is not None and r["off"] == br * 4), None)
        if rec is None or rec.get("branch") is None:
            continue
        cmp, taken_true = rec["branch"]
        rt, rf = closure(targets[br]), closure(e)
        only_t = tuple(sorted(x for b in rt - rf for x in events.get(b, ())))
        only_f = tuple(sorted(x for b in rf - rt for x in events.get(b, ())))
        if not taken_true:
            only_t, only_f = only_f, only_t
        out[(cmp, only_t, only_f)] += 1
    return out


# ---------------------------------------------------------------- the gates' common run

def newest_report():
    reps = sorted(ROOT.glob("build/*/report.json"), key=lambda p: p.stat().st_mtime, reverse=True)
    return reps[0] if reps else None


def report_path(arg):
    """--report PATH (relative to the current directory) or the newest build/*/report.json."""
    return Path(arg).resolve() if arg else newest_report()


def report_label(report):
    if report is None:
        return "none: all functions"
    try:
        return Path(report).resolve().relative_to(ROOT).as_posix()
    except ValueError:
        return Path(report).as_posix()


def load_units():
    import json
    cfg = json.loads((ROOT / "objdiff.json").read_text())
    return {u["name"]: u for u in cfg["units"]}


def unit_selected(uname, unit):
    return not unit or unit in (uname, uname.split("/")[-1])


def find_ours(funcs, name):
    if name in funcs:
        return funcs[name]
    for n, f in funcs.items():
        if demangle_base(n) == name:
            return f
    return None


def object_arg(args):
    """The --object option of the checkers: our function read from this object (a trial
    linked object, tools/lane/trycheck.sh) in place of the unit's objdiff base object. It
    needs --unit and --function; the objdiff base object can inline a same-unit callee that
    the linked object calls (docs/toolchain.md 5.6, linkcheck1)."""
    obj = getattr(args, "object", None)
    if obj and not (args.unit and args.function):
        sys.exit("--object needs --unit and --function")
    return Path(obj).resolve() if obj else None


def iter_gate_functions(report, unit=None, function=None, counts=None, obj=None):
    """Yield (unit, name, percent or None, our Func, original Func) for every function
    below 100% in the report (every function without a report) that our objdiff base
    object defines (`obj`, a Path: that object instead, object_arg()). counts (a Counter)
    collects 'exact', 'not decompiled' and 'missing objects'."""
    import json
    counts = counts if counts is not None else Counter()
    pct = {}
    if report and Path(report).exists():
        rep = json.loads(Path(report).read_text())
        for u in rep.get("units", []):
            for fn in u.get("functions", []):
                pct[(u["name"], fn["name"])] = float(fn.get("fuzzy_match_percent", 0.0))
    for uname, u in sorted(load_units().items()):
        if not unit_selected(uname, unit):
            continue
        base, target = u.get("base_path"), u.get("target_path")
        if not base or not target:
            continue
        bp, tp = obj or ROOT / base, ROOT / target
        if not bp.exists() or not tp.exists():
            counts["missing objects"] += 1
            continue
        ours_f = load_functions(bp, "ours")
        if not ours_f:
            continue
        orig_f = load_functions(tp, "orig")
        for name in sorted(orig_f, key=lambda n: orig_f[n].start):
            if function and function != name:
                continue
            p = pct.get((uname, name), 0.0 if report else None)
            if p is not None and p >= 100.0:
                counts["exact"] += 1
                continue
            mine = find_ours(ours_f, name)
            if mine is None:
                counts["not decompiled"] += 1
                continue
            yield uname, name, p, mine, orig_f[name]


# ---------------------------------------------------------------- reviewed findings

KNOWN_PATH = ROOT / "config" / "gate_known.txt"
KNOWN_GATES = ("equiv", "behav", "defuse", "data")
LINKCHECK_PATH = ROOT / "config" / "linkcheck.txt"
LINKED_TAG = ("config/linkcheck.txt lists it: tools/linkcheck.sh judges it on the linked "
              "object, not this objdiff base object")


# The compiler's numbered anonymous labels (@131): an edit to an included header renumbers
# them, so a known finding's fingerprint leaves the number out (code_of, KnownFindings).
ANON_LABEL = re.compile(r"(?<![\w@$])@\d+\b")


def anon_label_key(sym, elf):
    """What a reference to the anonymous label sym stands for in a fingerprint: "@" and the
    bytes it labels (its size, else up to 16 bytes, within its section), so a different
    literal value still changes the fingerprint and a renumbered one does not."""
    data = b""
    if sym.defined and sym.shndx < len(elf.sections):
        sec = elf.sections[sym.shndx].data
        n = sym.size or 16
        data = sec[sym.value:sym.value + n]
    return "@" + data.hex()


_CANON_ROWS = None


def canon_names(text):
    """Text with renamed symbols mapped back to their first names (config/renames.tsv,
    newest row first, repeated for chains), so that a known finding's fingerprint stays
    the same when tools/rename.py renames a symbol it names."""
    global _CANON_ROWS
    if _CANON_ROWS is None:
        _CANON_ROWS = ()
        try:
            import sys
            sys.path.insert(0, str(ROOT / "tools"))
            import rename
            # symbols only: field rows rename struct members, which never appear in a
            # relocation or a finding, and their short names (data, time) are common words
            rows = [r for r in rename.load_rows() if r.get("new") and not r.get("bad") and not r.get("retired")
                    and r.get("kind") in ("function", "data", "type")]
            back = {}
            for r in rows:
                back.setdefault(r["new"], r["old"])
            first = {}
            for new in back:            # follow chains a -> b -> c back to a
                old, seen = back[new], {new}
                while old in back and old not in seen:
                    seen.add(old)
                    old = back[old]
                first[new] = old
            types = [dict(r, old=r["new"], new=r["old"]) for r in reversed(rows) if r["kind"] == "type"]
            if first:
                _CANON_ROWS = (rename, first, rename.word_re(first), types)
        except Exception:
            _CANON_ROWS = ()
    if not _CANON_ROWS:
        return text
    rename, first, pat, types = _CANON_ROWS
    text = pat.sub(lambda m: first[m.group(1)], text)
    for r in types:                     # mangled forms (<len>Name) of renamed types
        if r["old"] in text:
            text = rename.replace_all(text, [dict(r, kind="type")])
    return text


# Fingerprint scheme 2 (gatefp1): names that the linked build places are written as their
# addresses, so a rename, a rename chain, or a split label folded into an object
# (D_004FE914 -> g_board_marker+0x4) leaves a known finding's fingerprint as it was.
_CANON_IMAGE = None
CANON_ADDRS = {}    # name -> address, consulted before build/main.elf (the selftests)
_CANON_TOKEN = re.compile(r"(?<![\w@$.])([A-Za-z_$][\w$]*)(?:\+(0x[0-9a-fA-F]+))?(?![\w$])")
_REGISTER = re.compile(r"(?:zero|at|v[01]|a[0-7]|t\d|s[0-8]|k[01]|gp|sp|fp|ra|f\d+|hi|lo|"
                       r"vf\d+|vi\d+|acc)\Z")


def canon_addr(name):
    """The address the byte-identical build gives a symbol name (build/main.elf, or the
    address a split name D_x/func_x/lbl_x spells), else None."""
    global _CANON_IMAGE
    if name in CANON_ADDRS:
        return CANON_ADDRS[name]
    if _CANON_IMAGE is None:
        _CANON_IMAGE = Image()
    _CANON_IMAGE._load()
    a = _CANON_IMAGE.by_name.get(name)
    if a is None:
        # a split name, or a name config/renames.tsv traces back to one
        m = _SPLIT_NAME.match(name) or _SPLIT_NAME.match(canon_names(name))
        a = int(m.group(1), 16) if m else None
    return a


def canon_text(text):
    """A finding's text for fingerprint scheme 2: each NAME or NAME+0xN the build places
    becomes &ADDRESS (register names stay), anonymous label numbers are left out, and
    what is left is mapped back to first names (canon_names)."""
    def sub(m):
        if _REGISTER.match(m.group(1)):
            return m.group(0)
        a = canon_addr(m.group(1))
        if a is None:
            return m.group(0)
        return f"&{(a + int(m.group(2) or '0', 16)) & 0xFFFFFFFF:08X}"
    return canon_names(_CANON_TOKEN.sub(sub, ANON_LABEL.sub("@", text)))


_REL_FIELD = {R_MIPS_32: 0xFFFFFFFF, R_MIPS_26: 0x3FFFFFF, R_MIPS_HI16: 0xFFFF,
              R_MIPS_LO16: 0xFFFF, R_MIPS_GPREL16: 0xFFFF, R_MIPS_LITERAL: 0xFFFF}


def _rel_addends(func):
    """[(offset, type, symbol, full addend)] in order: a REL addend read from the code, a
    %hi with the %lo that follows it for the same symbol and a %lo with the %hi before it
    (so %hi/%lo of D_x and of obj+0x8130 give the same symbol + addend)."""
    words = func.words
    items = [(off, t, s, a) for off in sorted(func.relocs) for t, s, a in func.relocs[off]]

    def imm(off):
        return words[off // 4] & 0xFFFF if off // 4 < len(words) else 0

    def same(x, y):
        return x is y or (x.name, x.shndx, x.value) == (y.name, y.shndx, y.value)
    out = []
    for i, (off, t, s, a) in enumerate(items):
        if a is None:
            w = words[off // 4] if off // 4 < len(words) else 0
            if t == R_MIPS_HI16:
                lo = next((x for x in items[i + 1:] if x[1] == R_MIPS_LO16 and same(x[2], s)), None)
                a = (imm(off) << 16) + (_sx16(imm(lo[0])) if lo else 0)
            elif t == R_MIPS_LO16:
                hi = next((x for x in reversed(items[:i]) if x[1] == R_MIPS_HI16 and same(x[2], s)), None)
                a = _sx16(imm(off)) + ((imm(hi[0]) << 16) if hi else 0)
            elif t in (R_MIPS_GPREL16, R_MIPS_LITERAL):
                a = _sx16(imm(off))
            elif t == R_MIPS_26:
                a = (w & 0x3FFFFFF) << 2
            elif t == R_MIPS_32:
                a = w
            else:
                a = 0
        out.append((off, t, s, a))
    return out


def code_key(func):
    """Fingerprint scheme 2's part for our code: the bytes with each relocated field
    cleared, and each relocation as (offset, type, target). A target the build places is
    its address (symbol + full addend), so a renamed symbol or a split label folded into
    an object plus an addend reads the same; an anonymous label stays its bytes
    (anon_label_key), other local data its section name, both with the addend. The
    instructions count as a sorted list, without their order: a fold can move the
    scheduler (fold15 swapped two independent loads in script_op_415750_15), and the
    finding's own text still covers what the code does."""
    words = list(func.words)
    rel = _rel_addends(func)
    for off, t, s, a in rel:
        if off // 4 < len(words):
            words[off // 4] &= ~_REL_FIELD.get(t, 0) & 0xFFFFFFFF
    toks = [[f"{w:08x}"] for w in words]
    for off, t, s, a in rel:
        if ANON_LABEL.fullmatch(s.name):
            tgt = f"{anon_label_key(s, func.elf)}+{a:x}"
        else:
            addr = None
            if s.name and s.type != STT_SECTION and (not s.defined or s.bind != 0
                                                    or _SPLIT_NAME.match(s.name)):
                addr = canon_addr(s.name)
            if addr is not None:
                tgt = f"&{(addr + a) & 0xFFFFFFFF:08X}"
            elif s.type == STT_SECTION and s.defined:
                tgt = f"{func.elf.sections[s.shndx].name}+{a:x}"
            else:
                tgt = f"{canon_names(s.name)}+{a:x}"
        if off // 4 < len(toks):
            toks[off // 4].append(f"{t},{tgt}")
        else:
            toks.append([f"{off:x},{t},{tgt}"])
    return "\n".join(sorted(" ".join(x) for x in toks)).encode()


def code_of(func):
    """A function's bytes and relocations (offset, type, symbol, addend): what a known
    finding's fingerprint (scheme 1, still accepted) covers besides the finding's text. A
    numbered anonymous label (@131) is named by the bytes it labels, not its number
    (anon_label_key); a renamed symbol by its first name (canon_names). Scheme 2 is
    code_key()."""
    out = bytearray(struct.pack(f"<{len(func.words)}I", *func.words))
    for off in sorted(func.relocs):
        for typ, sym, add in func.relocs[off]:
            name = anon_label_key(sym, func.elf) if ANON_LABEL.fullmatch(sym.name) else canon_names(sym.name)
            out += f"|{off:x},{typ},{name},{add}".encode()
    return bytes(out)


class KnownFindings:
    """config/gate_known.txt: findings the orchestrator reviewed and accepted (the C is
    equivalent and the gate cannot see it). One per line, fields separated by blanks:

        GATE  UNIT:FUNCTION  FINGERPRINT  DATE  REASON...

    GATE is equiv, behav, defuse or data; data_check's key is the unit alone. The
    fingerprint (12 hex digits) covers the finding's failing items and, for the function
    gates, our function's bytes and relocations, so a changed finding or changed code fails
    again. The compiler's anonymous labels (@131) count by the bytes they label, not their
    number, which any edit to an included header changes (ANON_LABEL). A gate prints a listed finding as KNOWN and does not count it as a failure;
    every failing line carries its fingerprint ([fp ...]) so an entry can be proposed.

    A function config/linkcheck.txt lists (`UNIT FUNC` lines, ruling linkcheck1) is judged
    by tools/linkcheck.sh on the trial linked object, so on the objdiff base object judge()
    gives it LINKED whatever the verdict there: no WARN, SOFT or HIT, no exit 1. With
    linked=False (a checker's --object run, which is linkcheck.sh's own check) the list
    is not read."""

    def __init__(self, gate, complete=True, path=None, linked=True, linked_path=None):
        import hashlib
        self._sha1 = hashlib.sha1
        self.gate, self.complete = gate, complete
        self.path = Path(path) if path else KNOWN_PATH
        self.entries = {}   # key -> list of (fingerprint, line number, reason)
        self.errors = []
        self.state = {}     # key -> "pass", "known" or "fail" in this run
        lines = self.path.read_text(encoding="utf-8").splitlines() if self.path.exists() else []
        for n, raw in enumerate(lines, 1):
            line = raw.strip()
            if not line or line.startswith("#"):
                continue
            f = line.split(None, 4)
            if len(f) < 5 or f[0] not in KNOWN_GATES or not re.fullmatch(r"[0-9a-f]{12}", f[2]) \
                    or not re.fullmatch(r"\d{4}-\d{2}-\d{2}", f[3]):
                self.errors.append(f"error: {self._where(n)}: want GATE UNIT:FUNCTION "
                                   f"FINGERPRINT(12 hex) YYYY-MM-DD REASON")
                continue
            if f[0] == gate:
                self.entries.setdefault(f[1], []).append((f[2], n, f[4]))
        self.linked = set()  # "UNIT:FUNC" keys of config/linkcheck.txt
        lpath = Path(linked_path) if linked_path else LINKCHECK_PATH
        if linked and lpath.exists():
            for n, raw in enumerate(lpath.read_text(encoding="utf-8").splitlines(), 1):
                f = raw.split()
                if not f or f[0].startswith("#"):
                    continue
                if len(f) != 2 or "/" not in f[0]:
                    self.errors.append(f"error: {lpath.as_posix()}:{n}: want UNIT FUNC "
                                       "(UNIT as game/game_2B2C00)")
                    continue
                self.linked.add(f"{f[0]}:{f[1]}")

    def _where(self, n):
        try:
            p = self.path.resolve().relative_to(ROOT).as_posix()
        except ValueError:
            p = self.path.as_posix()
        return f"{p}:{n}"

    def fingerprint(self, texts, code=b""):
        """Scheme 2: 12 hex digits over the failing items' texts (canon_text: placed names as
        addresses, anonymous label numbers left out) and code (code_key)."""
        h = self._sha1("\n".join(canon_text(t) for t in texts).encode("utf-8"))
        h.update(b"\0" + code)
        return h.hexdigest()[:12]

    def fingerprint_v1(self, texts, code=b""):
        """Scheme 1 (before gatefp1, still accepted): the texts with anonymous label numbers
        left out and names mapped back to first names, and code (code_of)."""
        h = self._sha1(canon_names(ANON_LABEL.sub("@", "\n".join(texts))).encode("utf-8"))
        h.update(b"\0" + code)
        return h.hexdigest()[:12]

    def judge(self, verdict, fail, key, items, code=b"", legacy=None):
        """(verdict, tag): a failing verdict whose fingerprint is listed becomes KNOWN; the
        tag names the fingerprint (and the entry) for the printed line. code is code_key()'s
        bytes, legacy code_of()'s (scheme 1; code when not given): an entry may carry
        either scheme's fingerprint, and one still on scheme 1 is printed with its scheme 2
        fingerprint, which can replace it. A key config/linkcheck.txt lists gives LINKED,
        its tag naming the verdict on this object."""
        if key in self.linked:
            self.state[key] = "linked"
            return "LINKED", f" [{verdict} here; {LINKED_TAG}]"
        if verdict != fail:
            self.state.setdefault(key, "pass")
            return verdict, ""
        texts = [t for l, t in items if l == fail]
        fp = self.fingerprint(texts, code)
        fp1 = self.fingerprint_v1(texts, code if legacy is None else legacy)
        listed = self.entries.get(key, [])
        for efp, n, reason in listed:
            if efp in (fp, fp1):
                self.state[key] = "known"
                old = "" if efp == fp else f" (scheme 1; scheme 2 {fp})"
                return "KNOWN", f" [known {efp}{old}, {self._where(n)}: {reason}]"
        self.state[key] = "fail"
        if listed:
            efp, n, _ = listed[0]
            return verdict, f" [fp {fp}; {self._where(n)} lists {efp}: the code or the finding changed]"
        return verdict, f" [fp {fp}]"

    def finish(self):
        """Lines to print before the summary: file errors and entries no longer used."""
        out = list(self.errors)
        for key, lst in sorted(self.entries.items()):
            st = self.state.get(key)
            for _, n, _ in lst:
                if st == "pass":
                    out.append(f"NOTE {self._where(n)} {self.gate} {key}: the gate passes now; "
                               "remove the entry")
                elif st is None and self.complete:
                    out.append(f"NOTE {self._where(n)} {self.gate} {key}: not checked in this run "
                               "(exact, or not in our objects); remove the entry")
        return out

    @staticmethod
    def selftest():
        """Problems with the list's handling (empty when all is well); run by equiv_check
        --selftest."""
        import tempfile
        bad = []
        items = [("WARN", "constants differ: original 0x1"), ("NOTE", "5 instructions against 6")]
        with tempfile.TemporaryDirectory(prefix="known_") as tmp:
            path = Path(tmp) / "known.txt"
            fp = KnownFindings("equiv").fingerprint(["constants differ: original 0x1"], b"code")
            path.write_text("# comment\n"
                            f"equiv  u/a:f  {fp}  2026-11-06  the same test\n"
                            f"equiv  u/a:g  {fp}  2026-11-06  passes now\n"
                            f"equiv  u/a:h  {fp}  2026-11-06  never checked\n"
                            f"behav  u/a:f  {fp}  2026-11-06  another gate's entry\n", encoding="utf-8")
            k = KnownFindings("equiv", path=path)
            if k.judge("WARN", "WARN", "u/a:f", items, b"code")[0] != "KNOWN":
                bad.append("a listed finding is not KNOWN")
            v, tag = k.judge("WARN", "WARN", "u/a:f", items, b"other code")
            if v != "WARN" or "changed" not in tag:
                bad.append(f"changed code still KNOWN or not named: {v}{tag}")
            k = KnownFindings("equiv", path=path)
            v, tag = k.judge("WARN", "WARN", "u/a:x", items, b"code")
            if v != "WARN" or fp not in tag:
                bad.append(f"an unlisted finding: {v}{tag}")
            if k.judge("OK", "WARN", "u/a:g", [], b"code")[0] != "OK":
                bad.append("a passing function changed verdict")
            fin = "\n".join(k.finish())
            if "u/a:g: the gate passes now" not in fin or "u/a:h: not checked" not in fin \
                    or "u/a:f" not in fin:
                bad.append(f"unused entries not named: {fin!r}")
            if KnownFindings("behav", path=path).judge("WARN", "HIT", "u/a:f", items, b"code")[0] != "WARN":
                bad.append("another gate's verdict changed")
            lpath = Path(tmp) / "linkcheck.txt"
            lpath.write_text("# comment\nu/a f\nu/a j\n", encoding="utf-8")
            for gate, fail in (("equiv", "WARN"), ("behav", "HIT"), ("defuse", "WARN")):
                k = KnownFindings(gate, path=path, linked_path=lpath)
                for v0 in (fail, "SOFT", "OK", "SKIP"):
                    v, tag = k.judge(v0, fail, "u/a:j", items, b"code")
                    if v != "LINKED" or v0 not in tag or "linkcheck" not in tag:
                        bad.append(f"{gate}: a linkcheck.txt function with {v0} gives {v}{tag}")
                if k.judge(fail, fail, "u/a:f", items, b"code")[0] != "LINKED":
                    bad.append(f"{gate}: a linkcheck.txt function with a known entry is not LINKED")
                if "u/a:f" in "\n".join(k.finish()) and gate == "equiv":
                    bad.append("a linkcheck.txt function's entry is named as unused")
                if k.judge(fail, fail, "u/a:x", items, b"code")[0] != fail:
                    bad.append(f"{gate}: an unlisted function is LINKED")
                if gate_line("u/a j", "LINKED", "", items, fail, True) is not None:
                    bad.append(f"{gate}: --no-detail prints a LINKED line")
                k = KnownFindings(gate, path=path, linked=False, linked_path=lpath)
                if k.judge(fail, fail, "u/a:j", items, b"code")[0] != fail:
                    bad.append(f"{gate}: an --object run (linked=False) still gives LINKED")
            lpath.write_text("u/a\n", encoding="utf-8")
            if not KnownFindings("equiv", path=path, linked_path=lpath).errors:
                bad.append("a malformed linkcheck.txt line is accepted")
            path.write_text(f"equiv u/a:f {fp[:8]} 2026-11-06 short fingerprint\n", encoding="utf-8")
            if not KnownFindings("equiv", path=path).errors:
                bad.append("a malformed line is accepted")
        return bad


def gate_line(head, verdict, tag, items, fail, no_detail, limit=400):
    """A gate's printed line for one function or unit; None when --no-detail hides it.
    With --no-detail a KNOWN line shows only its entry."""
    if no_detail and verdict not in (fail, "KNOWN"):
        return None
    shown = [] if no_detail and verdict == "KNOWN" else \
        [t for l, t in sorted(items, key=lambda i: i[0] != fail) if not no_detail or l == fail]
    line = f"{verdict} {head}{tag}" + (": " + "; ".join(shown) if shown else "")
    return line[:limit] if no_detail else line


# ---------------------------------------------------------------- selftest builds

# Assembly for the gates' selftests of the patterns mipsfn reads as the same operation
# (SOFT_CONVERSIONS, _has_jump_table, _demand_facts); "orig" is the game's form.
PATTERN_ASM = {
    # CVT: `.word 0x46006024` (cvt.w.s $f0, $f12, which GNU as refuses for the R5900) or
    # `trunc.w.s $f0, $f12`
    "cvt": """
    CVT
    mfc1  $v0, $f0
    jr    $ra
    sw    $v0, 4($a0)
""",
    "fptosi": """
    addiu $sp, $sp, -32
    sd    $ra, 0($sp)
    sd    $s0, 8($sp)
    jal   fptosi
    move  $s0, $a0
    sw    $v0, 4($s0)
    ld    $s0, 8($sp)
    ld    $ra, 0($sp)
    jr    $ra
    addiu $sp, $sp, 32
""",
    # a switch whose table index is too deep to follow (the analysis loses it); TEMP is
    # a scratch register value left in a1 at the jr
    "switch_deep": """
    sltiu $at, $a0, 2
    beqz  $at, 3f
    sll   $v1, $a0, 2
    addu  $v1, $v1, $a2
    subu  $v1, $v1, $a2
    lui   $at, %hi(jtbl_t)
    addu  $at, $at, $v1
    li    $a1, TEMP
    lw    $v1, %lo(jtbl_t)($at)
    jr    $v1
    nop
1:  jr    $ra
    li    $v0, 1
2:  jr    $ra
    li    $v0, 2
3:  jr    $ra
    li    $v0, 0
    .pushsection .rodata
jtbl_t: .word 1b, 2b
    .popsection
""",
    "lb_not": """
    lb    $v0, 0($a0)
    xori  $v0, $v0, 0xff
    andi  $v0, $v0, 0xff
    jr    $ra
    sb    $v0, 0($a1)
""",
    "lbu_nor": """
    lbu   $v0, 0($a0)
    nor   $v0, $v0, $zero
    jr    $ra
    sb    $v0, 0($a1)
""",
    # SIGN: lb/lbu; SHIFT: sra/srl; MASK: andi 0x1f or a nop
    "byte_shift": """
    SIGN  $t0, 1($a0)
    SHIFT $t0, $t0, 2
    MASK
    jr    $ra
    sb    $t0, 0($a1)
""",
    "half_local": """
    addiu $sp, $sp, -32
    sd    $ra, 0($sp)
    LOAD  $v0, 2($a0)
    sh    $v0, 16($sp)
    jal   fc
    addiu $a0, $sp, 16
    ld    $ra, 0($sp)
    jr    $ra
    addiu $sp, $sp, 32
""",
    "mask28": """
    lui   $v0, 0x0FFF
    ori   $v0, $v0, 0xFFFF
    and   $v0, $a0, $v0
    jr    $ra
    sw    $v0, 0($a1)
""",
    "shift28": """
    dsll32 $v0, $a0, 4
    dsrl32 $v0, $v0, 4
    jr    $ra
    sw    $v0, 0($a1)
""",
}


def pattern_asm(name, **subst):
    """PATTERN_ASM[name] with its placeholders (TEMP, SIGN, ...) replaced."""
    text = PATTERN_ASM[name]
    for k, v in subst.items():
        text = text.replace(k, v)
    return text


class SelftestKit:
    """Builds selftest cases in a temporary folder with the build's own tools: MWCC 3.0b38
    for C (no window: CREATE_NO_WINDOW, stdin closed, 60 s timeout) and GNU as for fixed
    instruction lists. Use as a context manager; .ctx resolves symbols through a tiny
    linked image holding D_00400100 (0.1f)."""

    MWCC = ROOT / "build" / "tools-shared" / "mwcps2" / "3.0b38-030307" / "mwccps2.exe"
    AS = ROOT / "build" / "tools-shared" / "binutils" / "mips-ps2-decompals-as.exe"
    LD = ROOT / "build" / "tools-shared" / "binutils" / "mips-ps2-decompals-ld.exe"
    CFLAGS = ["-c", "-O4,p", "-sdatathreshold", "0", "-lang", "c++"]
    IMAGE_ASM = ".data\n.globl D_00400100\nD_00400100: .word 0x3DCCCCCD\n"
    ASM_HEAD = ".set noreorder\n.set noat\n.text\n.globl t\n.type t, @function\nt:\n"
    ASM_TAIL = ".size t, .-t\n"

    def __init__(self, prelude=""):
        self.prelude = prelude
        self.n = 0

    def missing(self):
        return [str(t) for t in (self.MWCC, self.AS, self.LD) if not t.exists()]

    def __enter__(self):
        import tempfile
        self._td = tempfile.TemporaryDirectory(prefix="gate_")
        self.tmp = Path(self._td.name)
        (self.tmp / "img.s").write_text(self.IMAGE_ASM, newline="\n")
        for cmd in ([str(self.AS), "-EL", "-march=r5900", "-mabi=eabi", "-G", "0", "-o", "img.o", "img.s"],
                    [str(self.LD), "-EL", "-Tdata=0x400100", "-e", "0", "-o", "img.elf", "img.o"]):
            r = self.run(cmd)
            if r.returncode:
                raise RuntimeError(f"cannot build the test image: {r.stdout}{r.stderr}")
        self.ctx = Context(Image(self.tmp / "img.elf"))
        return self

    def __exit__(self, *exc):
        self._td.cleanup()

    def run(self, cmd, env=None):
        import subprocess
        return subprocess.run(cmd, cwd=self.tmp, env=env, stdin=subprocess.DEVNULL,
                              capture_output=True, text=True, timeout=60,
                              creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0))

    def compile_c(self, src, extra=()):
        """Compile C++ source (after the prelude); returns the object's path."""
        import os
        self.n += 1
        out = self.tmp / f"c{self.n}.o"
        (self.tmp / "x.c").write_text(self.prelude + src + "\n", newline="\n")
        r = self.run([str(self.MWCC), *self.CFLAGS, *extra, "-o", str(out), "x.c"],
                     env=dict(os.environ, MWCIncludes=str(self.tmp)))
        if r.returncode:
            raise RuntimeError(r.stdout + r.stderr)
        return out

    def assemble(self, src, wrap=True):
        """Assemble an instruction list (wrapped as function t unless wrap is False)."""
        self.n += 1
        out = self.tmp / f"a{self.n}.o"
        (self.tmp / "x.s").write_text((self.ASM_HEAD + src + self.ASM_TAIL) if wrap else src,
                                      newline="\n")
        r = self.run([str(self.AS), "-EL", "-march=r5900", "-mabi=eabi", "-G", "0", "-o",
                      str(out), "x.s"])
        if r.returncode:
            raise RuntimeError(r.stdout + r.stderr)
        return out

    def func(self, obj, side, name="t"):
        return load_functions(obj, side)[name]
