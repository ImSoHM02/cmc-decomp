#!/usr/bin/env python3
"""Place a C unit's data objects inside the assembly data pieces, at link time.

tools/cc.py renames each data section of a C object that the original has inside an assembly
piece (asm/data/...) to .cplace.<kind>.<VRAM>, the address it found by comparing the section
with the original image. tools/link.py calls carve() on the linker script: every such section
takes its place in its piece, so the C really supplies those bytes, and the assembly supplies
only what no linked C function owns yet:

    build/asm/data/alchemy/U_rodata.data.s.o(.data);

becomes

    build/carve/alchemy_U_rodata.o(.carve.0);
    build/src/alchemy/U.c.o(.cplace.rodata.0042F110);
    build/carve/alchemy_U_rodata.o(.carve.1);
    ...

A carved object is the piece's object with those byte ranges cut out and its labels and
relocations split over the remaining chunks. A label that was inside a cut range becomes
PROVIDE(label = address), so assembly still naming it resolves, and C defining it wins. So does
a D_XXXXXXXX a C object names that no assembly labels any more (splat labels an address only
while assembly code uses it).

Errors stop the link: a section outside every piece, overlapping sections, or an address its
alignment can't reach. The executable's SHA-1 check stays the proof of the result.

docs/matching-notes.md section 3 has the how-to and docs/building.md "Data placement" the design.
"""
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CARVE_DIR = ROOT / "build" / "carve"
PLACE = re.compile(r"^\.cplace\.(\w+)\.([0-9A-F]{8})$")
PIECE_LINE = re.compile(r"^(\s*)(build/asm/data/\S+\.s\.o)\((\.data|\.bss)\);\s*$", re.M)
C_OBJ = re.compile(r"build/src/\S+\.c\.o")
LABEL_ADDR = re.compile(r"^(?:D|jtbl)_([0-9A-F]{6,8})$")
SHT_NOBITS, SHT_REL, SHT_SYMTAB = 8, 9, 2
R_MIPS_32 = 2
STT_SECTION = 3


class Obj:
    """Just enough of a relocatable little-endian ELF32."""

    def __init__(self, path):
        self.path = path
        self.raw = raw = Path(path).read_bytes()
        (self.e_flags,) = struct.unpack_from("<I", raw, 36)
        shoff, = struct.unpack_from("<I", raw, 32)
        shnum, shstrndx = struct.unpack_from("<HxxH", raw, 48)[0], struct.unpack_from("<H", raw, 50)[0]
        self.machine = struct.unpack_from("<H", raw, 18)[0]
        self.sections = []
        for i in range(shnum):
            self.sections.append(dict(zip(
                ("name_off", "type", "flags", "addr", "off", "size", "link", "info", "align", "ent"),
                struct.unpack_from("<10I", raw, shoff + i * 40))))
        names = self.sections[shstrndx]
        for s in self.sections:
            end = raw.index(b"\0", names["off"] + s["name_off"])
            s["name"] = raw[names["off"] + s["name_off"]:end].decode()

    def symbols(self):
        for s in self.sections:
            if s["type"] == SHT_SYMTAB:
                strs = self.sections[s["link"]]
                out = []
                for i in range(s["size"] // 16):
                    name, value, size, info, other, shndx = struct.unpack_from("<IIIBBH", self.raw, s["off"] + i * 16)
                    end = self.raw.index(b"\0", strs["off"] + name)
                    out.append(dict(name=self.raw[strs["off"] + name:end].decode(), value=value, size=size,
                                    info=info, other=other, shndx=shndx))
                return out
        return []

    def rels(self, shndx):
        out = []
        for s in self.sections:
            if s["type"] == SHT_REL and s["info"] == shndx:
                for i in range(s["size"] // 8):
                    out.append(struct.unpack_from("<II", self.raw, s["off"] + i * 8))
        return out


def symbol_table():
    addrs = {}
    for f in ("symbol_addrs.txt", "functions_seed.txt", "vu1_symbols.txt"):
        p = ROOT / "config" / f
        if p.exists():
            for line in p.read_text().splitlines():
                m = re.match(r"\s*([^\s=]+)\s*=\s*(0x[0-9A-Fa-f]+)", line)
                if m:
                    addrs[m.group(1)] = int(m.group(2), 16)
    return addrs


class Piece:
    """An assembly data piece: its object, its one data section and its address range."""

    def __init__(self, path, input_section, addrs):
        self.path = path
        self.obj = Obj(ROOT / path)
        self.input = input_section
        self.shndx = next((i for i, s in enumerate(self.obj.sections) if s["name"] == input_section), None)
        self.size = self.obj.sections[self.shndx]["size"] if self.shndx is not None else 0
        self.start = None
        self.syms = self.obj.symbols()
        for s in self.syms:
            if s["shndx"] != self.shndx or not s["name"]:
                continue
            m = LABEL_ADDR.match(s["name"])
            at = int(m.group(1), 16) if m else addrs.get(s["name"])
            if at is not None:
                self.start = at - s["value"]
                break
        self.cuts = []  # (vram, size, object, section name, section alignment)


def carve_object(piece, out):
    """Write the piece's object without the cut ranges. Returns (chunks, labels in the cuts):
    chunks is [(section name, start offset, end offset)]."""
    obj, data = piece.obj, piece.obj.sections[piece.shndx]
    cuts = sorted((v - piece.start, v - piece.start + n) for v, n, *_ in piece.cuts)
    spans, at = [], 0
    for lo, hi in cuts:
        spans.append((at, lo))
        at = hi
    spans.append((at, piece.size))
    nobits = data["type"] == SHT_NOBITS

    def chunk_of(offset, for_label=False):
        for k, (lo, hi) in enumerate(spans):
            if lo <= offset < hi or (for_label and offset == hi == piece.size and hi > lo):
                return k
        return None

    syms = obj.symbols()
    locals_, globals_, provided, index = [], [], [], {}
    for i, s in enumerate(syms):
        if i == 0 or s["info"] & 15 == STT_SECTION or (s["info"] >> 4 == 0 and s["shndx"] != piece.shndx):
            continue
        if s["shndx"] == piece.shndx:
            k = chunk_of(s["value"], True)
            if k is None:
                provided.append((s["name"], piece.start + s["value"]))
                s = dict(s, value=0, size=0, shndx=0)  # kept undefined if a relocation needs it
            else:
                s = dict(s, value=s["value"] - spans[k][0], shndx=k + 1)
        elif s["shndx"] not in (0, 0xFFF1):
            continue  # another section's symbol (.text, .bss of a .data piece: empty)
        (locals_ if s["info"] >> 4 == 0 else globals_).append((i, s))

    strtab = bytearray(b"\0")
    entries = [struct.pack("<IIIBBH", 0, 0, 0, 0, 0, 0)]
    for k in range(len(spans)):  # section symbols
        entries.append(struct.pack("<IIIBBH", 0, 0, 0, STT_SECTION, 0, k + 1))
    for i, s in locals_ + globals_:
        name_off = len(strtab)
        strtab += s["name"].encode() + b"\0"
        index[i] = len(entries)
        entries.append(struct.pack("<IIIBBH", name_off, s["value"], s["size"], s["info"], s["other"], s["shndx"]))
    first_global = 1 + len(spans) + len(locals_)

    content = None if nobits else bytearray(obj.raw[data["off"]:data["off"] + data["size"]])
    rels = [[] for _ in spans]
    for offset, info in obj.rels(piece.shndx):
        k = chunk_of(offset)
        if k is None:
            continue  # the C object's section has its own relocation here
        rtype, sym = info & 255, info >> 8
        if rtype != R_MIPS_32:
            sys.exit(f"data_place: {piece.path}: relocation type {rtype} at {offset:#x}")
        if syms[sym]["info"] & 15 == STT_SECTION:
            sys.exit(f"data_place: {piece.path}: section-relative relocation at {offset:#x}")
        rels[k].append((offset - spans[k][0], (index[sym] << 8) | rtype))

    # The file: header, chunk data, relocations, symbols, strings, section headers.
    names = bytearray(b"\0")

    def name(n):
        off = len(names)
        names.extend(n.encode() + b"\0")
        return off

    body = bytearray(52)
    headers = [struct.pack("<10I", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)]
    chunk_names = []
    n_chunks = len(spans)
    symtab_index = 2 * n_chunks + 1
    for k, (lo, hi) in enumerate(spans):
        cname = f".carve.{k}"
        chunk_names.append(cname)
        off = len(body)
        if not nobits:
            body += content[lo:hi]
        # The first chunk keeps the piece's alignment: a shared piece can follow a C object's
        # data that ends unaligned (data_43DB24 after zlib's inftrees.c, lane place2); the
        # later chunks follow the C sections cut out in front of them.
        align = max(data.get("align", 1), 1) if k == 0 else 1
        headers.append(struct.pack("<10I", name(cname), data["type"], data["flags"], 0, off, hi - lo, 0, 0,
                                   align, 0))
    for k, rel in enumerate(rels):
        while len(body) % 4:
            body.append(0)
        off = len(body)
        for r in rel:
            body += struct.pack("<II", *r)
        headers.append(struct.pack("<10I", name(f".rel.carve.{k}"), SHT_REL, 0, 0, off, 8 * len(rel),
                                   symtab_index, k + 1, 4, 8))
    while len(body) % 4:
        body.append(0)
    off = len(body)
    for e in entries:
        body += e
    headers.append(struct.pack("<10I", name(".symtab"), SHT_SYMTAB, 0, 0, off, 16 * len(entries),
                               symtab_index + 1, first_global, 4, 16))
    off = len(body)
    body += strtab
    headers.append(struct.pack("<10I", name(".strtab"), 3, 0, 0, off, len(strtab), 0, 0, 1, 0))
    off = len(body)
    shstr_name = name(".shstrtab")
    body += names
    headers.append(struct.pack("<10I", shstr_name, 3, 0, 0, off, len(names), 0, 0, 1, 0))
    while len(body) % 4:
        body.append(0)
    shoff = len(body)
    for h in headers:
        body += h
    ident = obj.raw[:16]
    struct.pack_into("<16sHHIIIIIHHHHHH", body, 0, ident, 1, obj.machine, 1, 0, 0, shoff, obj.e_flags,
                     52, 0, 0, 40, len(headers), len(headers) - 1)
    Path(out).parent.mkdir(parents=True, exist_ok=True)
    Path(out).write_bytes(bytes(body))
    return [(chunk_names[k], *spans[k]) for k in range(n_chunks)], provided


def placed_sections(c_obj):
    """[(vram, size, section name, alignment)] of one C object's .cplace sections."""
    raw = (ROOT / c_obj).read_bytes()
    if b".cplace." not in raw:
        return []
    out = []
    for s in Obj(ROOT / c_obj).sections:
        m = PLACE.match(s["name"])
        if m:
            out.append((int(m.group(2), 16), s["size"], s["name"], s["align"]))
    return out


LIT_PLACE = re.compile(r"^\.cplace\.lit[48]\.")


def pool_literals(placed):
    """Keep one copy of each pooled $gp literal that several C objects place (lane ivt4).

    CodeWarrior's linker kept one copy of a float literal for all units (D_0046E6D0, 0.6f, is
    loaded by alchemy_1027D0 and alchemy_1911B0). tools/cc.py gives each placed literal a weak
    global symbol named after its address and points the loads at it; the first object in link
    order keeps its section, which defines the symbol ld picks. A later copy must have the
    same size and bytes, and no load of it may still use a local symbol; it is left out of the
    script, so the /DISCARD/ rule drops it, and its loads reach the kept copy by name."""
    kept, out = {}, []
    for p in placed:
        vram, size, sec, _, c_obj = p
        first = kept.get((vram, sec)) if LIT_PLACE.match(sec) else None
        if first is None:
            if LIT_PLACE.match(sec):
                kept[(vram, sec)] = p
            out.append(p)
            continue
        a, b = Obj(ROOT / first[4]), Obj(ROOT / c_obj)
        ia = next(i for i, s in enumerate(a.sections) if s["name"] == sec)
        ib = next(i for i, s in enumerate(b.sections) if s["name"] == sec)
        sa, sb = a.sections[ia], b.sections[ib]
        if size != first[1] or a.raw[sa["off"]:sa["off"] + size] != b.raw[sb["off"]:sb["off"] + size]:
            sys.exit(f"data_place: {c_obj} {sec} differs from {first[4]}'s copy of the pooled literal")
        syms = b.symbols()
        if not any(s["shndx"] == ib and s["info"] >> 4 == 2 for s in syms):
            sys.exit(f"data_place: {c_obj} {sec}: no weak symbol to resolve to {first[4]}'s copy")
        # Every relocation of the object, each read once (calling rels() per relocation section
        # scanned every section again: 15 of the link's 21 s, lane buildspeed1).
        for s in b.sections:
            if s["type"] == SHT_REL:
                for _, info in struct.iter_unpack("<II", b.raw[s["off"]:s["off"] + s["size"] // 8 * 8]):
                    t = syms[info >> 8]
                    if t["shndx"] == ib and t["info"] >> 4 == 0:
                        sys.exit(f"data_place: {c_obj} {sec}: a load still uses a local symbol of the"
                                 f" duplicate pooled literal")
    return out


def carve(script):
    """The linker script with every placed section in its piece, or the script as it was."""
    placed = []
    for c_obj in dict.fromkeys(C_OBJ.findall(script)):  # link order: the order ld loads them
        if (ROOT / c_obj).exists():
            placed.extend((*p, c_obj) for p in placed_sections(c_obj))
    placed = pool_literals(placed)
    if not placed:
        return script
    addrs = symbol_table()
    pieces = {}
    for m in PIECE_LINE.finditer(script):
        pieces[m.group(2)] = Piece(m.group(2), m.group(3), addrs)
    ranges = sorted((p.start, p.start + p.size, p) for p in pieces.values() if p.start is not None and p.size)
    for vram, size, sec, align, c_obj in placed:
        home = next((p for lo, hi, p in ranges if lo <= vram and vram + size <= hi), None)
        if home is None:
            sys.exit(f"data_place: {c_obj} {sec} ({size:#x} bytes) is in no assembly piece")
        if vram % max(align, 1):
            sys.exit(f"data_place: {c_obj} {sec}: address not {align}-aligned")
        home.cuts.append((vram, size, c_obj, sec, align))

    provide = []

    def replace(m):
        piece = pieces[m.group(2)]
        if not piece.cuts:
            return m.group(0)
        piece.cuts.sort()
        for a, b in zip(piece.cuts, piece.cuts[1:]):
            if a[0] + a[1] > b[0]:
                sys.exit(f"data_place: {a[2]} {a[3]} overlaps {b[3]}")
        out_path = CARVE_DIR / (Path(m.group(2)).name.split(".")[0] + ".o")
        chunks, labels = carve_object(piece, out_path)
        provide.extend(labels)
        rel = out_path.relative_to(ROOT).as_posix()
        lines = []
        for k, (cname, lo, hi) in enumerate(chunks):
            if hi > lo:
                lines.append(f"{m.group(1)}{rel}({cname});")
            if k < len(piece.cuts):
                _, _, c_obj, sec, _ = piece.cuts[k]
                lines.append(f"{m.group(1)}{c_obj}({sec});")
        return "\n".join(lines)

    script = PIECE_LINE.sub(replace, script)
    # splat labels an address inside a piece only while some assembly names it: once the last
    # function using D_XXXXXXXX links from C, the label is gone. Its name gives its address.
    named = {n for n, _ in provide}
    for c_obj in sorted(set(C_OBJ.findall(script))):
        if (ROOT / c_obj).exists():
            for s in Obj(ROOT / c_obj).symbols():
                m = LABEL_ADDR.match(s["name"])
                if m and s["shndx"] == 0 and s["name"] not in named:
                    named.add(s["name"])
                    provide.append((s["name"], int(m.group(1), 16)))
    head = "".join(f'PROVIDE("{n}" = {a:#x});\n' for n, a in sorted(provide))
    return head + script


if __name__ == "__main__":
    text = carve((ROOT / "linker/main.ld").read_text())
    print(text[:2000])
