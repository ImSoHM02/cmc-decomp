#!/usr/bin/env python3
"""Data gate: the data sections our C produces against the original's split data.

    python tools/data_check.py [--unit U] [--function SYMBOL] [--no-detail] [--linked]
    python tools/data_check.py --selftest

For every unit whose data comes from C (a subsegment with a dotted type such as `.data` or
`.rodata` in config/main.yaml: zlib and libpng today), this lays out the unit's sections of
that kind from our objdiff base object (built with NON_MATCHING) the way the build links
them: the sections tools/cc.py's dead_strip() would drop are left out, data alignment is
raised to 8, and the sections follow in object order from the original's start address.
Relocated words are filled in (our own sections from this layout, other symbols through
build/main.elf). Then it compares against the original executable (orig/SLUS_209.40) over
the range the split's asm/data/UNIT.KIND.s covers:

    sizes    our sections' extent against the split's
    bytes    every differing run, named by the original's label and our symbol there
    order    each of our global symbols against the address the split gives that name
    symbols  where each of our objects starts inside an original label (NOTE)

One line per unit:

    OK    same size, bytes and order
    NOTE  only trailing zero padding differs, or our objects start inside an original
          label (the split names only what the code references)
    WARN  any byte, size or order difference

--linked checks the objects the build links (build/src/..., without NON_MATCHING) instead.
--function SYMBOL limits the byte and order findings to one data symbol. --report is
accepted for the gates' common interface and not used. --no-detail prints the WARN lines
and the summary only; the exit code is 1 on any WARN.
"""
import argparse
import re
import struct
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import mipsfn  # noqa: E402

ROOT = mipsfn.ROOT
ORIG = ROOT / "orig" / "SLUS_209.40"
DATA_KINDS = (".data", ".rodata", ".sdata", ".sbss", ".bss")
DEADSTRIP_DIRS = ("src/zlib/", "src/libpng/")   # as tools/cc.py
SHF_WRITE, SHF_ALLOC, SHF_EXEC = 1, 2, 4


# ---------------------------------------------------------------- the original's split

ITEM = re.compile(r"^\s*/\*\s*([0-9A-Fa-f]+)\s+([0-9A-Fa-f]{8})(?:\s+[0-9A-Fa-f]+)?\s*\*/\s*(\.\w+)\s*(.*)$")
LABEL = re.compile(r"^\s*(?:dlabel|glabel|jlabel|\.globl)\s+(\S+)")
SIZES = {".byte": 1, ".short": 2, ".half": 2, ".hword": 2, ".word": 4, ".float": 4,
         ".double": 8, ".dword": 8, ".quad": 16}


def _string_len(arg):
    """Bytes of a quoted .ascii/.asciz argument (C escapes)."""
    m = re.match(r'^"(.*)"\s*$', arg)
    if not m:
        return 0
    s, n, i = m.group(1), 0, 0
    while i < len(s):
        if s[i] == "\\" and i + 1 < len(s):
            c = s[i + 1]
            if c in "01234567":
                j = i + 1
                while j < len(s) and j < i + 4 and s[j] in "01234567":
                    j += 1
                i = j
            elif c == "x":
                j = i + 2
                while j < len(s) and s[j] in "0123456789abcdefABCDEF":
                    j += 1
                i = j
            else:
                i += 2
        else:
            n += len(s[i].encode("utf-8")) - 1
            i += 1
        n += 1
    return n


class Split:
    """One asm/data/UNIT.KIND.s file: labels and the range it covers."""

    def __init__(self, path):
        self.path = path
        self.labels = []      # (name, vram)
        self.rom = self.vram = self.end = None
        pending = []
        for line in path.read_text(errors="replace").splitlines():
            m = LABEL.match(line)
            if m:
                pending.append(m.group(1))
                continue
            m = ITEM.match(line)
            if not m:
                continue
            rom, vram, d, arg = int(m.group(1), 16), int(m.group(2), 16), m.group(3), m.group(4)
            if self.vram is None:
                self.rom, self.vram = rom, vram
            for nm in pending:
                self.labels.append((nm, vram))
            pending = []
            if d in SIZES:
                n = SIZES[d]
            elif d in (".asciz", ".string"):
                n = _string_len(arg) + 1
            elif d == ".ascii":
                n = _string_len(arg)
            elif d in (".space", ".skip", ".zero"):
                n = int(arg.split(",")[0], 0)
            else:
                n = 1
            self.end = max(self.end or 0, vram + n)

    @property
    def size(self):
        return (self.end - self.vram) if self.vram is not None else 0

    def label_at(self, addr):
        """(name, offset) of the label containing addr."""
        best = None
        for nm, a in self.labels:
            if a <= addr and (best is None or a >= best[1]):
                best = (nm, a)
        return (best[0], addr - best[1]) if best else (None, 0)


class Original:
    """The original executable's bytes by VRAM (from the program headers)."""

    def __init__(self, path=ORIG):
        self.path = path
        self.b = path.read_bytes() if path.exists() else None
        self.segs = []
        if self.b is not None and self.b[:4] == b"\x7fELF":
            phoff, = struct.unpack_from("<I", self.b, 0x1C)
            phentsize, phnum = struct.unpack_from("<HH", self.b, 0x2A)
            for i in range(phnum):
                _t, off, vaddr, _p, filesz, memsz, _f, _a = struct.unpack_from("<8I", self.b, phoff + i * phentsize)
                self.segs.append((vaddr, off, filesz, memsz))

    def read(self, vram, n):
        for vaddr, off, filesz, memsz in self.segs:
            if vaddr <= vram and vram + n <= vaddr + memsz:
                if vram + n <= vaddr + filesz:
                    return self.b[off + vram - vaddr: off + vram - vaddr + n]
                return None  # bss
        return None


def c_data_units():
    """{unit: [kind]} for subsegments whose data comes from C (dotted type)."""
    out = {}
    pat1 = re.compile(r"type:\s*(\.\w+)\s*,\s*name:\s*([\w/]+)")
    pat2 = re.compile(r"\[\s*0x[0-9A-Fa-f]+\s*,\s*(\.\w+)\s*,\s*([\w/]+)\s*[,\]]")
    for line in (ROOT / "config" / "main.yaml").read_text().splitlines():
        line = line.split("#")[0]
        m = pat1.search(line) or pat2.search(line)
        if m and m.group(1) in DATA_KINDS:
            out.setdefault(m.group(2), [])
            if m.group(1) not in out[m.group(2)]:
                out[m.group(2)].append(m.group(1))
    return out


# ---------------------------------------------------------------- our layout

def symbol_names():
    names = set()
    p = ROOT / "config" / "symbol_addrs.txt"
    if p.exists():
        for line in p.read_text().splitlines():
            line = line.split("//")[0].strip()
            if "=" in line:
                names.add(line.split("=")[0].strip())
    return names


def kept_sections(elf, names, strip):
    """Section indices the build keeps (tools/cc.py dead_strip(): sections defining a name
    from symbol_addrs.txt and everything their relocations reach)."""
    alloc = {s.idx for s in elf.sections if s.flags & SHF_ALLOC}
    if not strip:
        return alloc
    keep = {s.shndx for s in elf.symbols if s.name in names and s.shndx in alloc}
    todo = list(keep)
    while todo:
        for lst in elf.relocs.get(todo.pop(), {}).values():
            for (_t, sym, _a) in lst:
                if sym.shndx in alloc and sym.shndx not in keep:
                    keep.add(sym.shndx)
                    todo.append(sym.shndx)
    return keep


class Layout:
    """Our sections of each kind placed from the original's start addresses."""

    def __init__(self, elf, starts, strip, names):
        self.elf = elf
        self.addr = {}       # section index -> address
        self.kinds = {}      # kind -> [(section index, address, size)]
        self.end = {}
        keep = kept_sections(elf, names, strip)
        for kind, start in starts.items():
            pos = start
            lst = []
            for s in elf.sections:
                if s.name != kind or s.idx not in keep:
                    continue
                al = 1
                # the alignment the build gives data (cc.py raises it to 8)
                hdr_align = _addralign(elf, s.idx)
                al = max(hdr_align, 8) if strip else hdr_align
                pos = (pos + al - 1) // al * al
                self.addr[s.idx] = pos
                lst.append((s.idx, pos, s.size))
                pos += s.size
            self.kinds[kind] = lst
            self.end[kind] = pos

    def symbols(self, kind):
        """[(name, address, size, global)] of our symbols in this kind's sections."""
        out = []
        idxs = {i for i, _, _ in self.kinds.get(kind, [])}
        for s in self.elf.symbols:
            if s.shndx in idxs and s.name and s.type != mipsfn.STT_SECTION and not s.name.startswith("$"):
                out.append((s.name, self.addr[s.shndx] + s.value, s.size, s.bind != 0))
        return sorted(out, key=lambda t: t[1])

    def bytes(self, kind, start, ctx, image):
        """Our bytes of one kind from start (relocated words filled in), and the list of
        relocation problems (symbols we could not place)."""
        size = self.end[kind] - start
        buf = bytearray(size)
        problems = []
        for idx, addr, n in self.kinds.get(kind, []):
            sec = self.elf.sections[idx]
            if sec.type != mipsfn.SHT_NOBITS:
                buf[addr - start: addr - start + n] = sec.data
            for off, lst in self.elf.relocs.get(idx, {}).items():
                for (t, sym, add) in lst:
                    if t != mipsfn.R_MIPS_32:
                        continue
                    a = self.sym_addr(sym, image)
                    if a is None:
                        problems.append(f"{sym.name or '?'} at {addr + off:#x}")
                        continue
                    p = addr - start + off
                    old, = struct.unpack_from("<I", buf, p)
                    struct.pack_into("<I", buf, p, (a + (add if add is not None else old)) & 0xFFFFFFFF)
        return bytes(buf), problems

    def sym_addr(self, sym, image):
        elf = self.elf
        if sym.defined:
            if sym.shndx in self.addr:
                return self.addr[sym.shndx] + (0 if sym.type == mipsfn.STT_SECTION else sym.value)
            if elf.is_text(sym.shndx):
                # code (a function pointer): place the section through a function in it
                if sym.type != mipsfn.STT_SECTION and sym.name:
                    a = image.addr(sym.name)
                    if a is not None:
                        return a
                base = 0 if sym.type == mipsfn.STT_SECTION else sym.value
                for s in elf.symbols:
                    if s.shndx == sym.shndx and s.type == mipsfn.STT_FUNC and s.name:
                        a = image.addr(s.name)
                        if a is not None:
                            return a - s.value + base
                return None
            if sym.type != mipsfn.STT_SECTION and sym.bind != 0:
                return image.addr(sym.name)
            return None
        a = image.addr(sym.name)
        if a is None:
            m = mipsfn._SPLIT_NAME.match(sym.name)
            a = int(m.group(1), 16) if m else None
        return a


def _addralign(elf, idx):
    """sh_addralign of a section (mipsfn.Elf keeps no alignment; read the header)."""
    b = Path(elf.path).read_bytes()
    shoff, = struct.unpack_from("<I", b, 0x20)
    shentsize, = struct.unpack_from("<H", b, 0x2E)
    return max(1, struct.unpack_from("<I", b, shoff + idx * shentsize + 32)[0])


# ---------------------------------------------------------------- comparing

def check_unit(unit, kinds, obj, orig, image, strip, names, only=None, split_dir=None):
    """(verdict, [(level, text)]) for one unit."""
    split_dir = split_dir or ROOT / "asm" / "data"
    out = []
    elf = mipsfn.Elf(obj)
    splits = {}
    for kind in kinds:
        p = split_dir / f"{unit}.{kind[1:]}.s"
        if not p.exists():
            out.append(("WARN", f"{kind}: no split file {p.relative_to(ROOT).as_posix() if p.is_relative_to(ROOT) else p}"))
            continue
        sp = Split(p)
        if sp.vram is None:
            continue
        splits[kind] = sp
    lay = Layout(elf, {k: s.vram for k, s in splits.items()}, strip, names)
    for kind, sp in splits.items():
        ours_end = lay.end[kind]
        data, problems = lay.bytes(kind, sp.vram, None, image)
        if problems:
            out.append(("WARN", f"{kind}: relocations we cannot place: {', '.join(problems[:3])}"))
        theirs = orig.read(sp.vram, sp.size) if kind not in (".bss", ".sbss") else None
        n_ours, n_theirs = ours_end - sp.vram, sp.size
        # sizes
        if n_ours != n_theirs:
            tail = theirs[n_ours:] if theirs is not None and n_ours < n_theirs else None
            if tail is not None and not any(tail) and (sp.vram + n_ours + 15) // 16 * 16 >= sp.end:
                pass  # the split runs on to the next unit's alignment: zero padding, not ours
            elif tail is not None and not any(tail) and n_theirs - n_ours < 32:
                out.append(("NOTE", f"{kind}: ours ends {n_theirs - n_ours} byte(s) of zero padding early"))
            else:
                out.append(("WARN", f"{kind}: size {n_ours:#x} against the original's {n_theirs:#x}"))
        # bytes
        if theirs is not None:
            runs = []
            n = min(len(data), len(theirs))
            i = 0
            while i < n:  # runs of differing bytes, joined across gaps under 4 bytes
                if data[i] != theirs[i]:
                    j = last = i
                    while j < n and j - last <= 4:
                        if data[j] != theirs[j]:
                            last = j
                        j += 1
                    runs.append((i, last + 1))
                    i = last + 1
                else:
                    i += 1
            ours_syms = lay.symbols(kind)
            shown = []
            for a, b in runs:
                addr = sp.vram + a
                lab, lo = sp.label_at(addr)
                mine = _ours_at(ours_syms, addr)
                if only and only not in (lab, mine[0]):
                    continue
                shown.append(f"{_nm(lab, lo)} ({b - a} byte(s); ours {_nm(*mine)}: "
                             f"{data[a:min(b, a + 8)].hex()} against {theirs[a:min(b, a + 8)].hex()})")
            if shown:
                out.append(("WARN", f"{kind}: {len(shown)} differing run(s): " + "; ".join(shown[:4])
                            + (f" (+{len(shown) - 4} more)" if len(shown) > 4 else "")))
        # order: our global names against the split's addresses
        split_addr = dict(sp.labels)
        for name, addr, size, glob in lay.symbols(kind):
            if only and name != only:
                continue
            if glob and name in split_addr and split_addr[name] != addr:
                out.append(("WARN", f"{kind}: {name} is at {addr:#x}, the original's at {split_addr[name]:#x} (order)"))
            elif glob and name not in split_addr:
                a = image.addr(name)
                if a is not None and sp.vram <= a < sp.end and a != addr:
                    out.append(("WARN", f"{kind}: {name} is at {addr:#x}, main.elf has it at {a:#x}"))
        # where our objects start inside an original label
        starts = {a for _, a in sp.labels}
        inside = [(nm, a) for nm, a, _, _ in lay.symbols(kind) if a not in starts and sp.vram <= a < sp.end]
        if inside and not only:
            nm, a = inside[0]
            lab, lo = sp.label_at(a)
            out.append(("NOTE", f"{kind}: {len(inside)} of our objects start inside an original label, "
                                f"first {nm} at {_nm(lab, lo)}"))
    sizes = ", ".join(f"{k} {s.size:#x}" for k, s in splits.items())
    verdict = "WARN" if any(l == "WARN" for l, _ in out) else "NOTE" if out else "OK"
    return verdict, out, sizes


def _ours_at(syms, addr):
    best = (None, 0)
    for nm, a, size, _g in syms:
        if a <= addr:
            best = (nm, addr - a)
    return best


def _nm(name, off):
    if name is None:
        return "?"
    return f"{name}+{off:#x}" if off else name


# ---------------------------------------------------------------- the project run

def run(args):
    units = mipsfn.load_units()
    image = mipsfn.Image()
    orig = Original()
    if orig.b is None:
        print(f"data_check: {ORIG} is missing (tools/lane/setup.sh links it)")
        return 2
    names = symbol_names()
    counts = Counter()
    for unit, kinds in sorted(c_data_units().items()):
        if not mipsfn.unit_selected(unit, args.unit):
            continue
        u = units.get(unit, {})
        src = (u.get("metadata") or {}).get("source_path")
        if args.linked:
            obj = ROOT / "build" / (src + ".o") if src else None
        else:
            obj = ROOT / u["base_path"] if u.get("base_path") else None
        if obj is None or not obj.exists():
            counts["missing objects"] += 1
            print(f"WARN {unit}: no object {obj}")
            counts["WARN"] += 1
            continue
        strip = bool(src) and src.startswith(DEADSTRIP_DIRS)
        try:
            verdict, items, sizes = check_unit(unit, kinds, obj, orig, image, strip, names, args.function)
        except Exception as e:
            verdict, items, sizes = "WARN", [("WARN", f"check failed: {type(e).__name__}: {e}")], ""
        counts[verdict] += 1
        if args.no_detail and verdict != "WARN":
            continue
        shown = [t for l, t in sorted(items, key=lambda i: i[0] != "WARN") if not args.no_detail or l == "WARN"]
        line = f"{verdict} {unit} ({sizes})" + (": " + "; ".join(shown) if shown else "")
        print(line[:400] if args.no_detail else line)
    checked = counts["OK"] + counts["NOTE"] + counts["WARN"]
    print(f"data_check: {checked} units checked, OK {counts['OK']}, NOTE {counts['NOTE']}, WARN {counts['WARN']}"
          f" ({'linked objects' if args.linked else 'objdiff base objects'})")
    return 1 if counts["WARN"] else 0


# ---------------------------------------------------------------- selftest

# The reference is an assembled "original" (data placed at fixed addresses in a tiny image),
# with its split file written alongside; each case compiles C as our object.
SELF_ORIG = {
    ".data": [("tab_a", [1, 2, 3, 4]), ("tab_b", [5, 6, 7, 8]), ("D_00400120", [7, 0])],
    ".rodata": [("D_00400200", "world!"), ("D_00400208", "hello")],
}
SELF_C = r"""
extern "C" {
int tab_a[4] = {1, 2, 3, 4};
int tab_b[4] = {5, 6, 7, 8};
static int sevens[2] = {7, 0};
int *keep_seven(void) { return sevens; }
const char *msg(int i) { return i ? "world!" : "hello"; }
}
"""
SELF_CASES = [
    ("identical", SELF_C, "OK", ""),
    ("one value changed", SELF_C.replace("{5, 6, 7, 8}", "{5, 6, 9, 8}"), "WARN", "tab_b+0x8"),
    ("two tables swapped", SELF_C.replace("int tab_a[4] = {1, 2, 3, 4};\nint tab_b[4] = {5, 6, 7, 8};",
                                          "int tab_b[4] = {5, 6, 7, 8};\nint tab_a[4] = {1, 2, 3, 4};"),
     "WARN", "(order)"),
    ("a string literal changed", SELF_C.replace('"world!"', '"wor1d!"'), "WARN", "D_00400200+0x3"),
    ("a table one entry longer", SELF_C.replace("int tab_b[4] = {5, 6, 7, 8};", "int tab_b[5] = {5, 6, 7, 8, 9};"),
     "WARN", "size"),
]


def _self_split(kind, items, base):
    lines = ['.include "macro.inc"', "", f".section {kind}", ""]
    addr = base
    for name, val in items:
        lines.append(f"dlabel {name}")
        if isinstance(val, str):
            lines.append(f"    /* {addr - 0x100000 + 0x80:X} {addr:08X} */ .asciz \"{val}\"")
            n = len(val) + 1
            pad = (-n) % 8
            addr += n
            for _ in range(pad):
                lines.append(f"    /* {addr - 0x100000 + 0x80:X} {addr:08X} */ .byte 0x00")
                addr += 1
        else:
            for v in val:
                lines.append(f"    /* {addr - 0x100000 + 0x80:X} {addr:08X} {struct.pack('<I', v).hex().upper()} */ .word 0x{v:08X}")
                addr += 4
            pad = (-addr) % 8
            for _ in range(pad):
                lines.append(f"    /* {addr - 0x100000 + 0x80:X} {addr:08X} */ .byte 0x00")
                addr += 1
        lines.append(f"enddlabel {name}")
    return "\n".join(lines) + "\n"


def _self_image(kit):
    """A tiny 'original': an ELF whose segment holds the data at 0x400100 and 0x400200."""
    src = [".data", ".globl tab_a", "tab_a: .word 1, 2, 3, 4", ".globl tab_b", "tab_b: .word 5, 6, 7, 8",
           "D_00400120: .word 7, 0", ".space 0xd8", 'D_00400200: .asciz "world!"', ".balign 8",
           'D_00400208: .asciz "hello"', ".balign 8"]
    (kit.tmp / "orig.s").write_text("\n".join(src) + "\n", newline="\n")
    for cmd in ([str(kit.AS), "-EL", "-march=r5900", "-mabi=eabi", "-G", "0", "-o", "orig.o", "orig.s"],
                [str(kit.LD), "-EL", "-Tdata=0x400100", "-e", "0", "-o", "orig.elf", "orig.o"]):
        r = kit.run(cmd)
        if r.returncode:
            raise RuntimeError(r.stdout + r.stderr)
    return Original(kit.tmp / "orig.elf")


def selftest():
    kit = mipsfn.SelftestKit()
    if kit.missing():
        print(f"selftest: missing {', '.join(kit.missing())} (run tools/lane/setup.sh)")
        return 2
    failed = 0
    with kit:
        orig = _self_image(kit)
        sd = kit.tmp / "split"
        (sd / "u").mkdir(parents=True)
        (sd / "u" / "t.data.s").write_text(_self_split(".data", SELF_ORIG[".data"], 0x400100), newline="\n")
        (sd / "u" / "t.rodata.s").write_text(_self_split(".rodata", SELF_ORIG[".rodata"], 0x400200), newline="\n")
        image = mipsfn.Image(kit.tmp / "orig.elf")
        for name, src, want, words in SELF_CASES:
            try:
                obj = kit.compile_c(src, ("-str", "readonly"))
                verdict, items, _ = check_unit("u/t", [".data", ".rodata"], obj, orig, image, True,
                                               {"keep_seven", "msg", "tab_a", "tab_b"}, split_dir=sd)
            except Exception as e:
                print(f"selftest FAIL {name}: {type(e).__name__}: {e}")
                failed += 1
                continue
            text = "; ".join(t for _, t in items)
            ok = verdict == want and words in text
            failed += not ok
            print(f"selftest {'ok  ' if ok else 'FAIL'} {name}: {verdict}" + (f" ({text})" if text else "")
                  + ("" if ok else f" [wanted {want} with '{words}']"))
    print(f"selftest: {len(SELF_CASES) - failed}/{len(SELF_CASES)} passed")
    return 1 if failed else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--report", help="accepted for the gates' common interface; not used")
    ap.add_argument("--unit", help="only this unit (zlib/inftrees or inftrees)")
    ap.add_argument("--function", help="only findings about this data symbol")
    ap.add_argument("--no-detail", action="store_true", help="WARN lines and the summary only")
    ap.add_argument("--linked", action="store_true", help="check the linked objects (build/src) instead")
    ap.add_argument("--selftest", action="store_true", help="run the built-in cases")
    args = ap.parse_args()
    sys.exit(selftest() if args.selftest else run(args))


if __name__ == "__main__":
    main()
