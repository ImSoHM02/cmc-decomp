#!/usr/bin/env python3
"""Recover Alchemy's class metadata (its "ark" reflection) from the original executable.

    python tools/alchemy_meta.py            (writes include/alchemy/, docs/alchemy-classes.md,
                                             config/alchemy_names.txt)
    python tools/alchemy_meta.py --json F   (also dumps everything recovered to F)
    python tools/alchemy_meta.py --out D    (writes the same files under D, to compare)

A run rewrites every header in include/alchemy/, and lanes have edited some by hand (lines
marked "hand edit" or with a lane name, igArkCore.h). Run it with --out and merge by hand.

Alchemy builds its meta-objects at run time; nothing is a static table. Every class has a
registration function that calls igMetaObject's register routine (REGISTER below) with the
class name, its instance size, its parent's getMeta, a factory and a field-setup callback.
The field-setup callback appends one meta-field per field from a table of field-type
factories, sets per-field extras (referenced class, enum, array size...) and finally names
the fields from three parallel tables: names, key slots and byte offsets. This script reads
those calls back with a small linear MIPS register tracker, so everything it prints is what
the code passes; see docs/alchemy-classes.md for the evidence and what is inferred.

It reads orig/SLUS_209.40 and config/functions_seed.txt (function starts) only.
"""
import argparse
import json
import re
import struct
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ELF = ROOT / "orig" / "SLUS_209.40"
SEED = ROOT / "config" / "functions_seed.txt"
OUT = ROOT                # --out moves every output under another folder

BASE = 0x100000          # vram of the load segment, file offset 0x80
TEXT_END = 0x3D8748
DATA_END = 0x46E800
BSS_END = 0x50AB80

# Alchemy's meta-object routines (addresses in this build; the evidence is in
# docs/alchemy-classes.md).
REGISTER = 0x15E830      # igMetaObject register: (out, abstract, &meta, parentRegister,
                         #   parentGetMeta, getMetaOrRegister, name, size, [sp] factory,
                         #   [sp+8] ?, [sp+0x10] fieldSetup, [sp+0x18] dep, [sp+0x20] deps)
NEW_META = 0x120590      # creates an igMetaObject (used by the core bootstrap)
SET_NAME = 0x15D9B0      # igMetaObject: set name
CORE_FIELD_META = 0x135010  # core bootstrap: (&meta, name) for the basic meta-field types
FIELD_COUNT = 0x15E070   # igMetaObject: number of meta-fields so far
APPEND_FIELDS = 0x15DB70 # (meta, field-type factory table, count)
GET_FIELD = 0x15DB30     # (meta, index) -> meta-field
SET_FIELDS = 0x15DBF0    # (meta, names, key slots, offsets, first index)
FIND_FIELD = 0x15DB50    # (meta, name) -> inherited meta-field
CLONE_FIELD = 0x160A90   # (meta-field, 1) -> a copy, re-typed by the caller
REPLACE_FIELD = 0x15DAA0 # (meta, index, meta-field)
INSTANTIATE = 0x15D620   # (meta, pool) -> new instance of a meta-object's class
MAKE_ENUM = 0x15BF90     # (name, member names, values, count) -> igMetaEnum
SETUP_PLUMBING = (GET_FIELD, SET_FIELDS, APPEND_FIELDS, FIELD_COUNT, FIND_FIELD, CLONE_FIELD,
                  REPLACE_FIELD)
CORE = 0x470908          # igArkCore singleton pointer
VT_LO = 0x3EC6C0         # start of the data; the vtables found lie in 0x45Bxxx-0x46Exxx
GETMETA_SLOT = 0x50      # vtable offset of the virtual getMeta()
SET_DEFAULT_SLOT = 0x84  # igMetaField vtable offset the default-value setters call

REGS = ["zero", "at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3", "t4", "t5",
        "t6", "t7", "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7", "t8", "t9", "k0", "k1",
        "gp", "sp", "fp", "ra"]
ARGREGS = [4, 5, 6, 7, 8, 9, 10, 11]   # a0-a3, t0-t3 (EABI-style 8 argument registers)
CALLER_SAVED = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 24, 25]


class Image:
    def __init__(self, path):
        raw = path.read_bytes()
        self.data = raw[0x80:0x80 + (DATA_END - BASE)]

    def word(self, addr):
        if not BASE <= addr < DATA_END - 3:
            return None
        return struct.unpack_from("<I", self.data, addr - BASE)[0]

    def cstr(self, addr):
        if not BASE <= addr < DATA_END:
            return None
        o = addr - BASE
        e = self.data.find(b"\0", o)
        s = self.data[o:e]
        if not s or len(s) > 200 or any(c < 0x20 or c > 0x7E for c in s):
            return None
        return s.decode("ascii")

    def is_text(self, addr):
        return BASE <= addr < TEXT_END and addr % 4 == 0


def load_function_starts(img):
    """Function starts: the split's seed list, every j/jal target, every 16-aligned text
    address built with lui/addiu or stored in the data, and every 16-aligned address that
    follows a `jr $ra` or `j` plus zero padding (functions only reached through pointers
    are missing from the seed list)."""
    starts = set()
    for line in SEED.read_text().splitlines():
        m = re.match(r"\s*\w+\s*=\s*0x([0-9A-Fa-f]+);", line)
        if m:
            starts.add(int(m.group(1), 16))
    hi = {}                 # register -> (address of its lui, value)
    for a in range(BASE, TEXT_END, 4):
        w = img.word(a)
        op = w >> 26
        if op == 0x0F:
            hi[(w >> 16) & 31] = (a, (w & 0xFFFF) << 16)
        elif op == 0x09 and (w >> 21) & 31 in hi and a - hi[(w >> 21) & 31][0] <= 48:
            t = (hi[(w >> 21) & 31][1] + s16(w & 0xFFFF)) & 0xFFFFFFFF
            if t % 16 == 0 and img.is_text(t):          # a function pointer built in code
                starts.add(t)
        if op in (2, 3):                                # j / jal targets
            starts.add(((a + 8) & 0xF0000000) | ((w & 0x3FFFFFF) << 2))
        if w == 0x03E00008 or op == 2:
            b = a + 8
            pad = 0
            while b < TEXT_END and img.word(b) == 0:
                b += 4
                pad += 1
            if pad and b % 16 == 0:
                starts.add(b)
    for a in range(TEXT_END, DATA_END, 4):
        w = img.word(a)
        if w and w % 16 == 0 and img.is_text(w) and w > BASE and (img.word(w - 8) & 0xFC1FFFFF == 8
                                                     or img.word(w - 4) == 0):
            starts.add(w)
    return sorted(x for x in starts if BASE <= x < TEXT_END)


def s16(x):
    return x - 0x10000 if x & 0x8000 else x


# ---------------------------------------------------------------- the register tracker
#
# Values are ints (known 32-bit constants) or tuples:
#   ("sp", off)            address of a stack slot
#   ("ret", call_index)    result of the call with that index in the event list
#   ("load", addr)         a word loaded from a known global address
#   ("mem", base, off)     a word loaded from base+off for a symbolic base
#   ("add", base, k)       symbolic base plus a constant
#   ("arg", reg)           the incoming value of an argument register

def add(v, k):
    if v is None:
        return None
    if isinstance(v, int):
        return (v + k) & 0xFFFFFFFF
    if v[0] == "sp":
        return ("sp", v[1] + k)
    if v[0] == "add":
        return ("add", v[1], v[2] + k) if v[2] + k else v[1]
    return ("add", v, k) if k else v


class Sim:
    """Run a function's instructions in address order (branches ignored)."""

    def __init__(self, img, start, end):
        self.img = img
        self.start, self.end = start, end
        self.regs = [None] * 32
        self.regs[0] = 0
        for r in ARGREGS:
            self.regs[r] = ("arg", REGS[r])
        self.regs[29] = ("sp", 0)
        self.fregs = [None] * 32   # float registers: ("bits", word) when known
        self.stack = {}
        self.events = []   # ("call", pc, target, args, stack) / ("store", pc, base, off, val, width)

    def run(self, stop_at=None):
        pc = self.start
        while pc < self.end:
            if stop_at is not None and pc == stop_at:
                break
            ins = self.img.word(pc)
            op = ins >> 26
            if op == 3 or (op == 0 and ins & 0x3F == 9):       # jal / jalr
                self.step(self.img.word(pc + 4), pc + 4)          # delay slot first
                if op == 3:
                    target = ((pc + 8) & 0xF0000000) | ((ins & 0x3FFFFFF) << 2)
                else:
                    target = ("ind", self.regs[(ins >> 21) & 31])
                args = [self.regs[r] for r in ARGREGS] + [self.fregs[12]]
                sp = self.regs[29][1] if isinstance(self.regs[29], tuple) else 0
                stk = {k - sp: v for k, v in self.stack.items() if k >= sp}
                self.events.append(("call", pc, target, args, stk, dict(self.stack)))
                idx = len(self.events) - 1
                for r in CALLER_SAVED:
                    self.regs[r] = None
                self.fregs = [None] * 32
                self.regs[2] = ("ret", idx)
                pc += 8
                continue
            if op == 0 and ins & 0x3F == 8 and (ins >> 21) & 31 == 31:   # jr ra
                self.step(self.img.word(pc + 4), pc + 4)
                self.events.append(("return", pc, self.regs[2]))
                pc += 8
                continue
            if op == 0 and ins & 0x3F == 8:                               # jr reg: tail call
                self.step(self.img.word(pc + 4), pc + 4)
                args = [self.regs[r] for r in ARGREGS] + [self.fregs[12]]
                self.events.append(("call", pc, ("ind", self.regs[(ins >> 21) & 31]), args, {}))
                pc += 8
                continue
            self.step(ins, pc)
            pc += 4
        return self.events

    def step(self, ins, pc):
        R = self.regs
        op = ins >> 26
        rs, rt, rd = (ins >> 21) & 31, (ins >> 16) & 31, (ins >> 11) & 31
        imm = ins & 0xFFFF
        dest, val = None, None
        if op == 0:
            fn = ins & 0x3F
            if fn in (0x21, 0x2D, 0x25):           # addu daddu or
                a, b = R[rs], R[rt]
                if b == 0:
                    val = a
                elif a == 0:
                    val = b
                elif isinstance(a, int) and isinstance(b, int):
                    val = (a + b) & 0xFFFFFFFF if fn != 0x25 else a | b
                elif isinstance(b, int) and fn != 0x25:
                    val = add(a, b)
                dest = rd
            elif fn in (0x08, 0x09, 0x0C, 0x0D, 0x0F):
                dest = rd if fn == 0x09 else None
            else:
                dest = rd
        elif op == 0x0F:                            # lui
            dest, val = rt, (imm << 16)
        elif op in (0x09, 0x19, 0x08, 0x18):        # addiu daddiu addi daddi
            dest, val = rt, add(R[rs], s16(imm))
        elif op == 0x0D:                            # ori
            dest = rt
            val = (R[rs] | imm) if isinstance(R[rs], int) else None
        elif op in (0x0A, 0x0B, 0x0C, 0x0E):        # slti sltiu andi xori
            dest = rt
        elif op in (0x23, 0x37, 0x1E, 0x20, 0x24, 0x21, 0x25, 0x27, 0x1A, 0x1B):  # loads
            dest = rt
            base = R[rs]
            off = s16(imm)
            if isinstance(base, int):
                val = ("load", (base + off) & 0xFFFFFFFF)
                self.events.append(("gload", pc, val[1]))
            elif base is not None and base[0] == "sp":
                val = self.stack.get(base[1] + off)
            elif base is not None:
                val = ("mem", base, off)
        elif op in (0x2B, 0x3F, 0x1F, 0x28, 0x29, 0x39, 0x3D):   # stores
            base = R[rs]
            off = s16(imm)
            width = {0x2B: 4, 0x3F: 8, 0x1F: 16, 0x28: 1, 0x29: 2, 0x39: 4, 0x3D: 8}[op]
            v = R[rt] if op not in (0x39, 0x3D) else ("fpr", rt, self.fregs[rt])
            if base is not None and not isinstance(base, int) and base[0] == "sp":
                self.stack[base[1] + off] = v
            else:
                self.events.append(("store", pc, base, off, v, width))
        elif op == 0x11:                            # COP1
            if rs == 0:                             # mfc1 writes a GPR
                dest = rt
            elif rs == 4:                           # mtc1 rt -> fs
                v = R[rt]
                self.fregs[rd] = ("bits", v) if isinstance(v, int) else None
            elif rs == 0x10 and ins & 0x3F == 6:    # mov.s fd, fs
                self.fregs[(ins >> 6) & 31] = self.fregs[rd]
            elif rs == 0x10:
                self.fregs[(ins >> 6) & 31] = None
        elif op == 0x1C:                            # MMI
            dest = rd
            if ins & 0x7FF == 0x628 and rt == 0:    # paddub rd, rs, $zero: a move
                val = R[rs]
        elif op == 0x31:                            # lwc1
            base = R[rs]
            w = self.img.word((base + s16(imm)) & 0xFFFFFFFF) if isinstance(base, int) else None
            self.fregs[rt] = ("bits", w) if w is not None else None
        elif op in (0x35, 0x36):                    # ldc1 lqc2: no GPR
            pass
        elif op in (0x02, 0x04, 0x05, 0x06, 0x07, 0x01, 0x14, 0x15, 0x16, 0x17, 0x2F, 0x33):
            pass
        else:
            dest = rt
        if dest:
            R[dest] = val


def simulate(img, bounds, start, stop_at=None):
    return Sim(img, start, bounds[start]).run(stop_at)


def func_bounds(starts):
    b = {}
    for i, s in enumerate(starts):
        b[s] = starts[i + 1] if i + 1 < len(starts) else TEXT_END
    return b


def containing(starts, addr):
    import bisect
    i = bisect.bisect_right(starts, addr) - 1
    return starts[i]


def find_calls(img, target):
    """Every jal to target in the text."""
    enc = (3 << 26) | ((target >> 2) & 0x3FFFFFF)
    out = []
    for a in range(BASE, TEXT_END, 4):
        if img.word(a) == enc:
            out.append(a)
    return out


class Analyzer:
    def __init__(self):
        self.img = Image(ELF)
        self.starts = load_function_starts(self.img)
        self.bounds = func_bounds(self.starts)
        self._ev = {}

    def events(self, f):
        if f not in self._ev:
            if f not in self.bounds and self.img.is_text(f):
                import bisect
                i = bisect.bisect_right(self.starts, f)
                self.bounds[f] = self.starts[i] if i < len(self.starts) else TEXT_END
            self._ev[f] = simulate(self.img, self.bounds, f) if f in self.bounds else []
        return self._ev[f]

    def returned_global(self, f):
        """The global a getter returns (`return X;` or `if (!X) register(); return X;`)."""
        if not isinstance(f, int) or not self.img.is_text(f):
            return None
        rets = [e[2] for e in self.events(f) if e[0] == "return"]
        vals = {r for r in rets if r is not None}
        if len(vals) == 1:
            v = vals.pop()
            if isinstance(v, tuple) and v[0] == "load":
                return v[1]
        return None

    # -------------------------------------------------------------- registration
    def registrations(self):
        out = []
        for site in find_calls(self.img, REGISTER):
            fn = containing(self.starts, site)
            ev = self.events(fn)
            call = [e for e in ev if e[0] == "call" and e[1] == site][0]
            a, st = call[3], call[4]
            out.append(dict(
                site=site, register=fn, name=self.img.cstr(a[6]) if isinstance(a[6], int) else None,
                abstract=a[1], meta=a[2], parent_register=a[3], parent_getmeta=a[4],
                getmeta_or_register=a[5], size=a[7], factory=st.get(0), unk_sp8=st.get(8),
                field_setup=st.get(0x10), dependency=st.get(0x18), dependency_list=st.get(0x20)))
        return out

    def core_metas(self):
        """Meta-objects the ark core creates by hand: (meta global, name)."""
        out = {}
        for site in find_calls(self.img, CORE_FIELD_META):
            fn = containing(self.starts, site)
            for e in self.events(fn):
                if e[0] == "call" and e[1] == site:
                    a = e[3]
                    if isinstance(a[0], int) and isinstance(a[1], int):
                        out[a[0]] = self.img.cstr(a[1])
        for site in find_calls(self.img, NEW_META):
            fn = containing(self.starts, site)
            ev = self.events(fn)
            stored = {}
            for i, e in enumerate(ev):
                if e[0] == "store" and isinstance(e[2], int) and isinstance(e[4], tuple)                         and e[4][0] == "ret" and ev[e[4][1]][2] == NEW_META:
                    stored[e[4][1]] = (e[2] + e[3]) & 0xFFFFFFFF
                if e[0] == "call" and e[2] == SET_NAME and isinstance(e[3][0], tuple)                         and e[3][0][0] == "ret" and e[3][0][1] in stored and isinstance(e[3][1], int):
                    out[stored[e[3][0][1]]] = self.img.cstr(e[3][1])
        return out

    # -------------------------------------------------------------- field setup
    def field_setup(self, f):
        """Field records, per-field extras and overrides of inherited fields from a class's
        field-setup callback."""
        ev = self.events(f)
        fields, extras = [], defaultdict(list)
        tag = {}                # call index -> field number (int) or inherited field name (str)
        for i, e in enumerate(ev):
            if e[0] != "call":
                continue
            tgt, a = e[2], e[3]
            if tgt == APPEND_FIELDS and isinstance(a[1], int) and isinstance(a[2], int):
                for k in range(a[2]):
                    fields.append(dict(type_factory=self.img.word(a[1] + 4 * k)))
            elif tgt == GET_FIELD:
                k = rel_index(a[1])
                if k is not None:
                    tag[i] = k
            elif tgt == FIND_FIELD and isinstance(a[1], int):
                tag[i] = self.img.cstr(a[1])
            elif tgt == CLONE_FIELD and field_ref(a[0], tag) is not None:
                tag[i] = field_ref(a[0], tag)
            elif tgt == SET_FIELDS and all(isinstance(x, int) for x in a[1:4]):
                for k in range(len(fields)):
                    nm = self.img.word(a[1] + 4 * k)
                    fields[k]["name"] = self.img.cstr(nm) if nm else None
                    fields[k]["key"] = self.img.word(a[2] + 4 * k)
                    fields[k]["offset"] = self.img.word(a[3] + 4 * k)
        for i, e in enumerate(ev):
            if e[0] == "call" and e[2] not in SETUP_PLUMBING:
                k = field_ref(e[3][0], tag)
                if k is not None:
                    extras[k].append(["call", e[2], [show(x, ev) for x in e[3][1:4]] + [show(e[3][8], ev)]
                                      + [stack_words(e[3][1], e[5])]])
            elif e[0] == "store":
                k = field_ref(e[2], tag)
                if k is not None:
                    extras[k].append(["store", e[3], show(e[4], ev), e[5]])
        overrides = {}
        for k, x in extras.items():
            if isinstance(k, int) and 0 <= k < len(fields):
                fields[k]["extras"] = x
            elif isinstance(k, str):
                overrides[k] = x
        return fields, overrides

    def instances(self):
        """Globals holding a meta-field instance (`X = meta->instantiate(pool)`): X -> meta."""
        out = {}
        for site in find_calls(self.img, INSTANTIATE):
            fn = containing(self.starts, site)
            ev = self.events(fn)
            for e in ev:
                if e[0] == "store" and isinstance(e[2], int) and isinstance(e[4], tuple) \
                        and e[4][0] == "ret":
                    c = ev[e[4][1]]
                    if c[2] == INSTANTIATE and isinstance(c[3][0], tuple) and c[3][0][0] == "load":
                        out[(e[2] + e[3]) & 0xFFFFFFFF] = c[3][0][1]
        return out

    def enum(self, getter):
        """An enum's name, members and values from its getMetaEnum function."""
        if not isinstance(getter, int):
            return None
        for e in self.events(getter):
            if e[0] == "call" and e[2] == MAKE_ENUM:
                name, names, values, count = e[3][:4]
                if not all(isinstance(x, int) for x in (name, names, count)):
                    return None
                members = []
                for k in range(count):
                    v = self.img.word(values + 4 * k) if isinstance(values, int) and values else k
                    members.append((self.img.cstr(self.img.word(names + 4 * k)), s32(v)))
                if not self.img.cstr(name):      # the unnamed, empty default enum
                    return None
                return dict(getter=getter, name=self.img.cstr(name), members=members)
        return None

    def factory_vtables(self, f):
        """The vtables the factory stores at offset 0 of the new object, in order, up to the
        first repeat: the inlined constructor chain, ending with the class's own vtable."""
        seq = []
        for e in self.events(f):
            if e[0] == "store" and e[3] == 0 and isinstance(e[4], int) and VT_LO <= e[4] < DATA_END:
                if e[4] in seq:
                    break
                seq.append(e[4])
        return seq

    def default_setter(self, f):
        """How a per-field setter passes its value to the meta-field's virtual setDefault
        (vtable slot 0x84): "int" or "float" by value, "ptr" as a pointer, None otherwise."""
        if not isinstance(f, int):
            return None
        sim = Sim(self.img, f, self.bounds.get(f) or self._end(f))
        ev = sim.run()
        for e in ev:
            if e[0] == "call" and isinstance(e[2], tuple) and e[2][0] == "ind":
                t = e[2][1]
                if not (isinstance(t, tuple) and t[0] == "mem" and t[2] == SET_DEFAULT_SLOT):
                    continue
                a1 = e[3][1]
                if a1 == ("arg", "a1"):
                    return "ptr"
                if isinstance(a1, tuple) and a1[0] == "sp":
                    v = sim.stack.get(a1[1])
                    if v == ("arg", "a1"):
                        return "int"
                    if isinstance(v, tuple) and v[:2] == ("fpr", 12):
                        return "float"
        return None

    def _end(self, f):
        import bisect
        i = bisect.bisect_right(self.starts, f)
        return self.starts[i] if i < len(self.starts) else TEXT_END

    def vtable_slots(self, v):
        out = []
        a = v + 8
        while a < DATA_END and self.img.is_text(self.img.word(a)):
            out.append(self.img.word(a))
            a += 4
        return out


def s32(x):
    return x - (1 << 32) if x is not None and x & 0x80000000 else x


def rel_index(v):
    """Field number from the index argument of GET_FIELD (first + k)."""
    if isinstance(v, tuple):
        if v[0] == "ret":
            return 0
        if v[0] == "add" and isinstance(v[1], tuple) and v[1][0] == "ret":
            return v[2]
    return None


def field_ref(v, tag):
    if isinstance(v, tuple) and v[0] == "ret" and v[1] in tag:
        return tag[v[1]]
    return None


def stack_words(v, stack):
    """The 16 words at a stack address argument (a default built on the stack)."""
    if not (isinstance(v, tuple) and v[0] == "sp"):
        return None
    out = []
    for i in range(16):
        w = stack.get(v[1] + 4 * i)
        if isinstance(w, tuple) and w[0] == "fpr" and w[2]:
            w = w[2][1]
        out.append(w if isinstance(w, int) else None)
    return out


def show(v, ev):
    """A JSON-friendly rendering of a tracked value."""
    if v is None or isinstance(v, int):
        return v
    if v[0] == "ret":
        e = ev[v[1]]
        return ["ret", e[2] if isinstance(e[2], int) else None]
    if v[0] == "load":
        return ["load", v[1]]
    if v[0] == "bits":
        return ["f32", struct.unpack("<f", struct.pack("<I", v[1]))[0]]
    return [v[0]]


# ---------------------------------------------------------------- the model

SCALAR = {
    "igBoolMetaField": ("bool", 1), "igCharMetaField": ("char", 1),
    "igUnsignedCharMetaField": ("unsigned char", 1), "igShortMetaField": ("short", 2),
    "igUnsignedShortMetaField": ("unsigned short", 2), "igIntMetaField": ("int", 4),
    "igUnsignedIntMetaField": ("unsigned int", 4), "igLongMetaField": ("long", 8),
    "igUnsignedLongMetaField": ("unsigned long", 8), "igFloatMetaField": ("float", 4),
    "igDoubleMetaField": ("double", 8), "igEnumMetaField": ("int", 4),
    "igStringMetaField": ("const char*", 4), "igRawRefMetaField": ("void*", 4),
    "igRefMetaField": ("void*", 4), "igObjectRefMetaField": ("igObject*", 4),
    "igMemoryRefMetaField": ("void*", 4), "igVec2fMetaField": ("igVec2f", 8),
    "igVec3fMetaField": ("igVec3f", 12), "igVec4fMetaField": ("igVec4f", 16),
    "igVec4ucMetaField": ("igVec4uc", 4), "igMatrix44fMetaField": ("igMatrix44f", 64),
}
ALIGN = {1: 1, 2: 2, 4: 4, 8: 8, 12: 4, 16: 4, 64: 4}
# Per-field extras the field-setup code writes, by meta-field type (offsets into the
# meta-field object): the referenced class, the element type, the element count.
REF_META = 0x38          # igObjectRefMetaField / igObjectRefArrayMetaField: referenced class
MEM_ELEM = 0x3C          # igMemoryRefMetaField: meta-field instance of the element type
ARRAY_COUNT = 0x34       # ig*ArrayMetaField: element count
OBJARRAY_COUNT = 0x44    # igObjectRefArrayMetaField: element count
ENUMARRAY_COUNT = 0x38   # igEnumArrayMetaField: element count (0x34 holds its enum getter)
ENUM_GETTER = 0x34       # igEnumMetaField / igEnumArrayMetaField: getMetaEnum function
STRUCT_SIZE = 0x14       # igStructMetaField: size in bytes (halfword)


def build(an):
    regs = an.registrations()
    core = an.core_metas()
    metas = dict(core)
    for r in regs:
        metas[r["meta"]] = r["name"]
    inst = an.instances()
    by_name = {}
    classes = []
    for r in regs:
        c = dict(r)
        c["parent_meta"] = an.returned_global(r["parent_getmeta"])
        c["parent"] = metas.get(c["parent_meta"])
        classes.append(c)
        by_name[c["name"]] = c
    # igObject is created by the ark core, not registered; its layout is the vptr and the
    # reference count (decremented at +4 and masked to 23 bits by every release).
    root = dict(name="igObject", meta=next(m for m, n in core.items() if n == "igObject"),
                parent=None, size=8, abstract=1, register=None, fields=[], overrides={},
                root=True)
    classes.insert(0, root)
    by_name["igObject"] = root

    def ftype(fac):
        for e in an.events(fac):
            if e[0] == "gload" and e[2] in metas:
                return metas[e[2]]
        return None

    enums = {}
    for c in classes:
        fl, ov = (an.field_setup(c["field_setup"]) if c.get("field_setup") else ([], {}))
        c["fields"], c["overrides"] = fl, ov
        for f in fl:
            f["type"] = ftype(f["type_factory"])
            ex = {(x[1], x[3]): x[2] for x in f.get("extras", []) if x[0] == "store"}
            t = f["type"] or ""
            if t.startswith("igObjectRef"):
                v = ex.get((REF_META, 4))
                if isinstance(v, list) and v[0] == "load":
                    f["ref"] = metas.get(v[1])
                if t == "igObjectRefArrayMetaField" and isinstance(ex.get((OBJARRAY_COUNT, 4)), int):
                    f["count"] = ex[(OBJARRAY_COUNT, 4)]
            elif t == "igMemoryRefMetaField":
                v = ex.get((MEM_ELEM, 4))
                if isinstance(v, list) and v[0] == "load":
                    f["elem"] = metas.get(inst.get(v[1]), metas.get(v[1]))
            elif t == "igEnumArrayMetaField" and isinstance(ex.get((ENUMARRAY_COUNT, 4)), int):
                f["count"] = ex[(ENUMARRAY_COUNT, 4)]
            elif t.endswith("ArrayMetaField") and isinstance(ex.get((ARRAY_COUNT, 4)), int):
                f["count"] = ex[(ARRAY_COUNT, 4)]
            elif t == "igStructMetaField" and isinstance(ex.get((STRUCT_SIZE, 2)), int):
                f["struct_size"] = ex[(STRUCT_SIZE, 2)]
            if t.startswith("igEnum"):
                g = ex.get((ENUM_GETTER, 4))
                if isinstance(g, int):
                    if g not in enums:
                        enums[g] = an.enum(g)
                    if enums[g]:
                        f["enum"] = enums[g]["name"]

    describe_extras(an, classes, by_name, metas)

    # vtables: the virtual getMeta (slot GETMETA_SLOT) returns the class's meta global
    getmeta = {}
    for a in range(TEXT_END, DATA_END, 4):
        w = an.img.word(a)
        if w and an.img.is_text(w) and w not in getmeta:
            getmeta[w] = an.returned_global(w)
    by_meta = {c["meta"]: c for c in classes}
    cands = defaultdict(list)
    for a in range(VT_LO, DATA_END - GETMETA_SLOT - 4, 4):
        g = getmeta.get(an.img.word(a + GETMETA_SLOT))
        if g in by_meta and an.img.word(a) == 0 and an.img.word(a + 4) == 0 and \
                all(an.img.is_text(an.img.word(a + k)) for k in range(8, GETMETA_SLOT + 4, 4)):
            cands[g].append(a)
    owner = {}
    for c in classes:
        cs = cands.get(c["meta"], [])
        chain = an.factory_vtables(c["factory"]) if c.get("factory") else []
        own = [v for v in chain if v in cs]
        # keep the chain up to the class's own vtable (an inlined destructor stores the
        # bases' vtables again after it)
        c["ctor_chain"] = chain[:chain.index(own[0]) + 1] if own else []
        if own:
            c["vtable"], c["vtable_how"] = own[0], "factory + getMeta slot"
        elif len(cs) == 1:
            c["vtable"], c["vtable_how"] = cs[0], "getMeta slot"
        else:
            c["vtable"], c["vtable_how"] = None, f"{len(cs)} candidates" if cs else "none"
        if c["vtable"]:
            owner[c["vtable"]] = c["name"]
            c["getmeta"] = an.img.word(c["vtable"] + GETMETA_SLOT)
    # vtables whose getMeta is inherited: unregistered subclasses (probably template
    # instances such as the typed lists), placed by the constructor chains
    extra = {}
    for c in classes:
        for v in c.get("ctor_chain", [])[:-1]:
            if v not in owner:
                extra.setdefault(v, set()).add(c["name"])
    for m, vs in cands.items():
        for v in vs:
            if v not in owner and v not in extra:
                extra[v] = set()
    for c in classes:
        if c.get("vtable"):
            c["slots"] = an.vtable_slots(c["vtable"])
    for c in classes:
        p = by_name.get(c["parent"]) if c.get("parent") else None
        # the vtable just before the own one in the constructor chain is the direct base
        chain = c.get("ctor_chain", [])
        base_vt = chain[-2] if len(chain) >= 2 and c.get("vtable") == chain[-1] else (p or {}).get("vtable")
        c["base_vtable"] = base_vt
        c["base_slots"] = an.vtable_slots(base_vt) if base_vt else []
        if base_vt and base_vt in extra and not (p and p.get("vtable") == base_vt):
            c["intermediate"] = base_vt
    pure_slots(an, classes, by_name, sorted(set(owner) | set(extra)))
    model = dict(classes=classes, enums={k: v for k, v in enums.items() if v}, extra_vtables=extra,
                 enum_list=place_enums(classes, by_name, enums),
                 instances=inst, metas=metas)
    return model


def pure_slots(an, classes, by_name, vt_starts):
    """c["pure"]: the pure virtual slots after the class's last code pointer. vtable_slots stops
    at the first word that is not code, so a class whose last slots are pure (0 in its vtable)
    loses them. A concrete class's vtable is all code, so its slot count is exact, and every
    descendant has at least its ancestors' slots: the zeros that follow an abstract class's last
    code pointer, up to the smallest slot count among its concrete descendants and before the
    next vtable, are pure slots. The bound keeps out the zeros that pad a vtable to the next
    one (alch1: igEventProducer 0x54-0x5C, igWindow 0x60-0xA4, igInterfaceManager 0x60-0x9C,
    igController 0x60-0x8C)."""
    children = defaultdict(list)
    for c in classes:
        if c.get("parent") in by_name:
            children[c["parent"]].append(c)

    def concrete_counts(n):
        for ch in children[n]:
            if ch.get("vtable") and not ch.get("abstract"):
                yield len(ch["slots"])
            yield from concrete_counts(ch["name"])

    for c in classes:
        if not c.get("vtable"):
            continue
        own = len(c["slots"])
        bound = min(concrete_counts(c["name"]), default=own) if c.get("abstract") else own
        v = c["vtable"]
        nxt = next((s for s in vt_starts if s > v), DATA_END)
        a = v + 8 + 4 * own
        k = own
        while k < bound and a < nxt and an.img.word(a) == 0:
            k += 1
            a += 4
        c["pure"] = k - own


SHOWN = {"_metaObject", "_memType", "_num", "_getMetaEnumFunction"}


def describe_extras(an, classes, by_name, metas):
    """Turn each field's extras into notes named after the meta-field classes' own fields
    (the metadata describes igMetaField and its subclasses too)."""
    layouts = {}

    def fields_of(t):
        if t not in layouts:
            m, c = {}, by_name.get(t)
            while c:
                for f in c["fields"]:
                    m.setdefault(f.get("offset"), (f.get("name"), f.get("type")))
                c = by_name.get(c.get("parent"))
            layouts[t] = m
        return layouts[t]

    setters = {}
    for c in classes:
        for f in c["fields"]:
            notes = []
            lay = fields_of(f.get("type"))
            for x in f.get("extras", []):
                if x[0] == "store":
                    nm, ft = lay.get(x[1], (None, None))
                    if nm in SHOWN or (nm == "_size" and f.get("type") == "igStructMetaField"):
                        continue
                    v = x[2]
                    if isinstance(v, list) and v[0] == "load":
                        v = metas.get(v[1], f"[0x{v[1]:X}]")
                    elif isinstance(v, int) and an.img.is_text(v):
                        v = f"func_{v:08X}"
                    elif isinstance(v, list):
                        v = "?"
                    notes.append(f"{nm or f'+0x{x[1]:X}'}={v}")
                else:
                    tgt, args = x[1], x[2]
                    if tgt not in setters:
                        setters[tgt] = an.default_setter(tgt)
                    d = default_value(an, f, setters[tgt], args)
                    if d is not None:
                        f["default"] = d
                        notes.append(f"default {d}")
                    else:
                        notes.append(f"func_{tgt:08X}({', '.join(fmt_arg(a) for a in args[:1])})")
            if notes:
                f["notes"] = notes


def fmt_arg(a):
    if isinstance(a, int):
        return hex(a) if a > 9 else str(a)
    return "?" if a is None else str(a[0])


def default_value(an, f, kind, args):
    a1, f12 = args[0], args[3]
    t = f.get("type") or ""
    if kind == "int" and isinstance(a1, int):
        v = s32(a1)
        if t == "igBoolMetaField":
            return "true" if v & 0xFF else "false"
        if t.startswith("igUnsigned"):
            return str(a1)
        return str(v)
    if kind == "float" and isinstance(f12, list) and f12[0] == "f32":
        return f"{f12[1]:g}"
    n = {"igVec2fMetaField": 2, "igVec3fMetaField": 3, "igVec4fMetaField": 4,
         "igMatrix44fMetaField": 16}.get(t)
    if kind == "ptr" and n and args[4] and all(w is not None for w in args[4][:n]):
        vals = [struct.unpack("<f", struct.pack("<I", w))[0] for w in args[4][:n]]
        return "{" + ", ".join(f"{v:g}" for v in vals) + "}"
    if kind == "ptr" and isinstance(a1, int) and a1:
        if n:
            vals = [struct.unpack("<f", struct.pack("<I", an.img.word(a1 + 4 * k)))[0] for k in range(n)]
            return "{" + ", ".join(f"{v:g}" for v in vals) + "}"
        if t in ("igEnumMetaField", "igIntMetaField", "igUnsignedIntMetaField"):
            return str(s32(an.img.word(a1)))
        if t in ("igLongMetaField", "igUnsignedLongMetaField"):
            return str(an.img.word(a1) | (an.img.word(a1 + 4) << 32))
    return None


def place_enums(classes, by_name, enums):
    """One declaration per enum name. IG_* enums are global; the others (OpenMode,
    MessageLevel...: their k-prefixed members collide across enums) go inside the class
    that uses them, or the users' nearest common base (inferred)."""
    users = defaultdict(set)
    for c in classes:
        for f in c["fields"]:
            if f.get("enum"):
                users[f["enum"]].add(c["name"])

    def ancestors(n):
        out = []
        while n:
            out.append(n)
            n = (by_name.get(n) or {}).get("parent")
        return out

    out, seen = [], set()
    for g, e in sorted(((g, e) for g, e in enums.items() if e), key=lambda kv: kv[1]["name"]):
        if e["name"] in seen:
            continue
        seen.add(e["name"])
        e = dict(e, getters=[x for x, y in enums.items() if y and y["name"] == e["name"]])
        if not e["name"].startswith("IG_") and users.get(e["name"]):
            common = None
            for u in sorted(users[e["name"]]):
                a = ancestors(u)
                common = a if common is None else [x for x in common if x in a]
            e["owner"] = common[0] if common else None
        out.append(e)
    return out


def enum_decl(e, indent):
    getters = ", ".join(f"func_{g:08X}" for g in sorted(e["getters"]))
    L = [f"{indent}enum {e['name']} {{ /* getMetaEnum {getters} */"]
    L += [f"{indent}    {nm} = {v}," for nm, v in e["members"]]
    L.append(f"{indent}}};")
    return L


# ---------------------------------------------------------------- writers

def ctype(f, enums_by_name):
    t = f.get("type") or ""
    if t == "igObjectRefMetaField":
        return (f.get("ref") or "igObject") + "*", 4, 4
    if t == "igMemoryRefMetaField":
        e = SCALAR.get(f.get("elem") or "", ("void", 0))[0] if f.get("elem") != "igObjectRefMetaField" else "igObject*"
        return e + "*", 4, 4
    if t == "igEnumMetaField" and f.get("enum"):
        return f["enum"], 4, 4
    if t == "igStructMetaField" and f.get("struct_size"):
        return "unsigned char", f["struct_size"], 1, f["struct_size"]
    if t in SCALAR:
        n, size = SCALAR[t]
        return n, size, ALIGN[size]
    if t.endswith("ArrayMetaField"):
        base = t.replace("ArrayMetaField", "MetaField")
        if t == "igObjectRefArrayMetaField":
            n, size = (f.get("ref") or "igObject") + "*", 4
        elif t == "igEnumArrayMetaField" and f.get("enum"):
            n, size = f["enum"], 4
        else:
            n, size = SCALAR.get(base, ("unsigned char", 1))
        cnt = f.get("count")
        if cnt:
            return n, size * cnt, ALIGN[size], cnt
        return n, None, ALIGN[size]
    return None, None, 1


def layout(c, parent_size, notes=False):
    """Header members for a class: fields in offset order with explicit padding where the
    metadata leaves bytes unaccounted for."""
    lines, problems = [], []
    cur = parent_size
    fl = sorted((f for f in c["fields"] if f.get("offset") is not None), key=lambda f: f["offset"])
    for i, f in enumerate(fl):
        off = f["offset"]
        nxt = fl[i + 1]["offset"] if i + 1 < len(fl) else c["size"]
        r = ctype(f, None)
        name, size, align = r[0], r[1], r[2]
        count = r[3] if len(r) > 3 else None
        if name is None or size is None:      # unknown width: take the gap
            name, size, align, count = "unsigned char", nxt - off, 1, nxt - off
            note = f"{f.get('type')}, width from the next offset (inferred)"
        else:
            note = f.get("type")
        aligned = (cur + align - 1) // align * align
        if off > aligned:
            lines.append(f"    unsigned char _pad{cur:02X}[0x{off - cur:X}]; /* 0x{cur:02X} not in the metadata */")
        elif off < cur:
            problems.append(f"{f.get('name')} at 0x{off:X} overlaps the previous member (ends 0x{cur:X})")
        decl = f"{name} {f.get('name')}" + (f"[{count}]" if count else "")
        extra = ""
        if f.get("enum"):
            extra = f" enum {f['enum']}"
        if f.get("type") == "igMemoryRefMetaField" and f.get("elem"):
            extra = f" of {f['elem']}"
        if notes and f.get("notes"):
            extra += "; " + " ".join(f["notes"])
        lines.append(f"    {decl}; /* 0x{off:02X} {note}{extra} */")
        cur = off + size
        if cur > nxt:
            problems.append(f"{f.get('name')} (0x{off:X}, {size} bytes) runs past the next offset 0x{nxt:X}")
    if c["size"] is not None and c["size"] > cur:
        lines.append(f"    unsigned char _pad{cur:02X}[0x{c['size'] - cur:X}]; /* 0x{cur:02X} not in the metadata */")
    return lines, problems


def write_outputs(model, an, notes=False):
    classes = model["classes"]
    by_name = {c["name"]: c for c in classes}
    inc = OUT / "include" / "alchemy"
    inc.mkdir(parents=True, exist_ok=True)
    for old in inc.glob("*.h"):
        old.unlink()
    gen = "/* Generated by tools/alchemy_meta.py from the Alchemy metadata in the original executable. Do not edit. */"
    # shared types and enums
    enum_lines = [gen, "#ifndef ALCHEMY_IGTYPES_H", "#define ALCHEMY_IGTYPES_H", "",
                  "/* Math types named by Alchemy's meta-field classes (igVec3fMetaField...). Their members",
                  "   are inferred from the sizes the field offsets show. */",
                  "struct igVec2f { float x, y; };", "struct igVec3f { float x, y, z; };",
                  "struct igVec4f { float x, y, z, w; };", "struct igVec4uc { unsigned char x, y, z, w; };",
                  "struct igMatrix44f { float m[4][4]; };", "",
                  "class igMetaObject;", "class igMetaField;", ""]
    enum_lines.append("/* Global enums (the IG_* ones), from each enum field's getMetaEnum function: name,")
    enum_lines.append("   member names and values. The others are nested in the class that uses them. */")
    for e in model["enum_list"]:
        if not e.get("owner"):
            enum_lines += enum_decl(e, "")
    enum_lines += ["", "#endif", ""]
    (inc / "igTypes.h").write_text("\n".join(enum_lines), encoding="utf-8", newline="\n")

    problems_all = {}
    for c in classes:
        n = c["name"]
        p = by_name.get(c.get("parent"))
        psize = p["size"] if p else 0
        if c.get("root"):
            members = ["    /* vptr at 0x00 */", "    int _refCount; /* 0x04 not in the metadata: the reference count (inferred) */"]
            probs = []
        else:
            members, probs = layout(c, psize, notes)
        if probs:
            problems_all[n] = probs
        guard = "ALCHEMY_" + re.sub(r"\W", "_", n).upper() + "_H"
        L = [gen, f"#ifndef {guard}", f"#define {guard}", "", '#include "alchemy/igTypes.h"']
        if p:
            L.append(f'#include "alchemy/{p["name"]}.h"')
        refs = sorted({f["ref"] for f in c["fields"] if f.get("ref") and f["ref"] != n})
        if refs:
            L.append("")
            L += [f"class {r};" for r in refs]
        L.append("")
        L.append(f"/* {n}: meta 0x{c['meta']:08X}" + (f", size 0x{c['size']:X}" if c.get("size") is not None else "")
                 + (", abstract" if c.get("abstract") else "")
                 + (f", registered by func_{c['register']:08X}" if c.get("register") else "") + ".")
        if c.get("vtable"):
            L.append(f"   vtable 0x{c['vtable']:08X} ({len(c['slots'])} slots; from {c['vtable_how']}).")
            if c.get("intermediate"):
                L.append(f"   Its constructor goes through an unregistered base with vtable 0x{c['intermediate']:08X}"
                         f" between it and {c.get('parent')} (probably a template instance).")
            own = slot_list(c)
            if own:
                L.append("   Slots this class sets (offset: function):")
                for i in range(0, len(own), 4):
                    L.append("     " + "  ".join(own[i:i + 4]))
        else:
            L.append(f"   vtable not found ({c.get('vtable_how')}).")
        for nm, x in c.get("overrides", {}).items():
            L.append(f"   Overrides the inherited field {nm} (re-typed by the field setup).")
        L.append("*/")
        base = f" : public {p['name']}" if p else ""
        L.append(f"class {n}{base} {{")
        L.append("public:")
        for e in model["enum_list"]:
            if e.get("owner") == n:
                L += enum_decl(e, "    ")
        if c.get("vtable"):
            L += virtual_decls(c, p)
        L += members
        L.append("};")
        L += ["", "#endif", ""]
        (inc / f"{n}.h").write_text("\n".join(L), encoding="utf-8", newline="\n")
    return problems_all


def slot_list(c):
    out = []
    for i, f in enumerate(c["slots"]):
        if i < len(c["base_slots"]) and c["base_slots"][i] == f:
            continue
        out.append(f"0x{8 + 4 * i:02X}: func_{f:08X}")
    return out


def virtual_decls(c, p):
    """Placeholder declarations for the virtual slots this class adds, so that slot offsets
    are right; names are vfuncXX except getMeta (slot 0x50, which returns the class meta).
    A registered subclass declares its static members and its getMeta override first with
    IG_DECLARE_META (include/alchemy/igObject.h; getMeta first decides where MWCC emits the
    vtable). Slots that are 0 in the vtable (pure_slots) are declared pure."""
    if p and p.get("slots"):
        start = len(p["slots"]) + p.get("pure", 0)
    elif p:
        start = len(c["base_slots"])
    else:
        start = 0
    out = []
    if p and c.get("register"):
        out.append(f"    IG_DECLARE_META({c['name']})")
    for i in range(start, len(c["slots"]) + c.get("pure", 0)):
        off = 8 + 4 * i
        if i >= len(c["slots"]):
            out.append(f"    virtual void vfunc{off:02X}() = 0; /* 0x{off:02X} placeholder, pure (0 in the vtable) */")
        elif off == GETMETA_SLOT:
            out.append(f"    virtual igMetaObject* getMeta(); /* 0x{off:02X} */")
        else:
            out.append(f"    virtual void vfunc{off:02X}(); /* 0x{off:02X} placeholder, signature unknown */")
    return out


def write_names(model):
    """config/alchemy_names.txt: splat-style lines for the roles the metadata proves."""
    rows = []

    def mangle(cls, member):
        return f"{member}__{len(cls)}{cls}"

    for c in model["classes"]:
        n = c["name"]
        if not re.fullmatch(r"[A-Za-z_]\w*", n):
            continue
        rows.append((c["meta"], mangle(n, "_Meta"), "data", f"{n}::_Meta, the class's igMetaObject*"))
        if c.get("vtable"):
            rows.append((c["vtable"], f"__vt__{len(n)}{n}", "data", f"{n} vtable ({c['vtable_how']})"))
        if c.get("getmeta") and c.get("vtable"):
            rows.append((c["getmeta"], f"{n}_getMeta", "func", f"{n}::getMeta, virtual slot 0x50"))
        if c.get("register"):
            rows.append((c["register"], f"{n}_arkRegister", "func", "calls the igMetaObject register routine"))
        if c.get("getmeta_or_register"):
            rows.append((c["getmeta_or_register"], f"{n}_getClassMeta", "func",
                         "returns _Meta, registering the class first if needed"))
        if c.get("field_setup"):
            rows.append((c["field_setup"], f"{n}_arkRegisterFields", "func", "field-setup callback"))
        if c.get("factory"):
            rows.append((c["factory"], f"{n}_instantiateVtable", "func",
                         "builds a temporary instance and returns its vtable"))
        for f in c["fields"]:
            if f.get("key") and f.get("name"):
                rows.append((f["key"], f"{n}_k{f['name']}", "data", f"receives the index of the field {n}::{f['name']} (_externalEnumStorage)"))
    for g, e in model["enums"].items():
        rows.append((g, f"getMetaEnum_{e['name']}", "func", f"returns the igMetaEnum of {e['name']}"))
    seen, used = {}, set()
    out = ["// Alchemy class metadata roles, written by tools/alchemy_meta.py from the original.",
           "// Data names use the CodeWarrior mangling of the member they hold (_Meta__<len><class>,",
           "// __vt__<len><class>). Function names are role names (<class>_<role>), not mangled:",
           "// their real member names and signatures are not in the binary.",
           "// Not merged into symbol_addrs.txt yet."]
    for addr, name, kind, why in sorted(rows):
        if addr in seen:            # one role per address; the first (lowest-level) wins
            continue
        if name in used:            # e.g. two getters build enums of the same name
            name = f"{name}_{addr:08X}"
        used.add(name)
        seen[addr] = name
        out.append(f"{name} = 0x{addr:08X}; // type:{kind} {why}")
    (OUT / "config").mkdir(parents=True, exist_ok=True)
    (OUT / "config" / "alchemy_names.txt").write_text("\n".join(out) + "\n", encoding="utf-8", newline="\n")
    return len(seen)


DOC_HEAD = """# Alchemy classes

Generated by `tools/alchemy_meta.py` from the original executable. Do not edit by hand; rerun
the script. The reflection system is summarised in game-engine.md 2.1.

## Evidence

Alchemy builds every meta-object at run time; nothing is a static table. Everything below comes
from reading the calls that build them, with a linear register tracker over each function.

- **Register routine `0x15E830`.** Each class has one function that calls it (the Register
  column), reached through `0x15E780` from the ark core's start-up lists. Its arguments land in
  igMetaObject members, named by igMetaObject's own metadata (it is a registered class too):
  `a1` → `_abstractState` (+0x1A), `a2` → the class's `_Meta` global, `a3`/`t0` → the parent's
  register routine and getMeta (the result goes to `_parent`, +0x38, through `0x15D850`),
  `t1` → `_getMetaObjectFunction` (+0x58), `t2` → `_name` (+0x1C, through `0x15D9B0`),
  `t3` → `_sizeofSize` (+0x48), stack `+0x00` → a factory whose result goes to
  `_vTablePointer` (+0x60), stack `+0x08` → `_instanceFunction` (+0x54), stack `+0x10` → the
  field-setup callback, stack `+0x18`/`+0x20` → dependencies to register first.
- **Fields.** The field-setup callback calls `0x15DB70(meta, table, n)`, which appends one
  meta-field per entry of a table of meta-field factories (each entry instantiates one
  meta-field class, recognised by the `_Meta` global it tests), then `0x15DBF0(meta, names,
  slots, offsets, first)`, which passes three parallel tables to `0x15C3A0`: the name goes to
  `_fieldName`, the offset to `_offset` (+0x08) and the slot address to
  `_externalEnumStorage` (+0x1C), a static that receives the field's index. Between the two
  calls `0x15DB30(meta, first + k)` fetches field k for its extras, read with the meta-field
  classes' own field names: `_metaObject` (+0x38, the referenced class), `_memType` (+0x3C,
  the element type of a memory reference), `_num` (+0x34, or +0x38/+0x44 for enum and object
  arrays), `_getMetaEnumFunction` (+0x34), and the default value through the meta-field's
  virtual at +0x84. List classes re-type an inherited field instead: `0x15DB50` finds it by
  name, `0x160A90` copies it and `0x15DAA0` puts the copy back.
- **Enums.** A getMetaEnum function calls `0x15BF90(name, member names, values, count)` once.
- **Vtables.** The virtual at vtable offset 0x50 returns the class's `_Meta` (getMeta): every
  vtable whose slot 0x50 returns a class's `_Meta`, with two zero header words and code
  pointers up to 0x50, belongs to that class. Where a class has several such vtables (the typed
  lists inherit their base's getMeta), the factory decides: it builds a temporary instance
  (inlined constructors store each base's vtable in turn) and returns the word at the vptr.
- **Layouts.** `python tools/alchemy_meta.py --layout-test F.cpp` writes 2,025 compile-time
  checks (each class's sizeof, each field's offset); the Alchemy compiler (3.0b38-030307,
  `-lang c++`) compiles them all with the generated headers. A wrong size or offset fails as an
  "illegal constant expression" (checked by breaking one of each).
- **Hand check, igMemoryFile.** The header gives `bool _bIsOpen` at 0x2C, `void* _buffer` at
  0x30, `int _iBufferSize` at 0x34 and `int _iSeekPosition` at 0x38 (size 0x3C). Its virtual
  at 0x64, `func_00151EC0`, is a read: `lbu 0x2C(a0)` (a one-byte bool) returns -1 when the
  file is closed; it loads the words at 0x34 and 0x38 and subtracts them to get the bytes
  left; it uses the word at 0x30 plus the position as memcpy's source; it adds the count to
  0x38 and stores it back. All four offsets and widths match.

## What is inferred

- The virtuals other than getMeta are placeholders (`vfuncXX`), declared only so that slot
  offsets are right; their names and signatures are unknown.
- `igObject` is not registered: its `_refCount` at +4 comes from the release code (decrement at
  +4, masked to 23 bits), and its size 8 from its subclasses' first fields.
- The members of igVec2f/3f/4f/4uc and igMatrix44f come from their sizes.
- The non-`IG_` enums (OpenMode, MessageLevel...) are nested in the class whose fields use them
  (for MessageLevel, the users' common base igMemoryPool); their members collide across enums,
  so they cannot all be global.
- Vtables of unregistered subclasses are probably template instances (the typed lists).
- Function names in `config/alchemy_names.txt` are role names; data names use CodeWarrior's
  mangling of the members `_Meta` and `__vt`, which is the usual Alchemy and MW spelling but
  not proven by this binary.
- Each field's default value and flags (`_persistent`, `_construct`...) are recovered too
  (`--notes`) but left out of the tracked headers: they are values from the game.

## Classes

"""


def write_doc(model, problems):
    classes = model["classes"]
    nf = sum(len(c["fields"]) for c in classes)
    nvt = sum(1 for c in classes if c.get("vtable"))
    L = DOC_HEAD.splitlines() + [
         f"{len(classes)} classes ({len(classes) - 1} registered, plus igObject), {nf} fields with offsets,",
         f"{nvt} classes tied to a vtable, {len(model['enums'])} enums, "
         f"{len(model['extra_vtables'])} vtables of unregistered subclasses.", "",
         "Columns: the class's `_Meta` global, instance size, vtable, the registration function",
         "(it calls the register routine), the virtual getMeta, and the slots that differ from the",
         "base class's vtable (offset:function).", "",
         "| Class | Base | Meta | Size | Vtable | Register | getMeta | Fields | Own slots |",
         "|---|---|---|---|---|---|---|---|---|"]
    for c in sorted(classes, key=lambda c: c["name"].lower()):
        own = " ".join(s.replace("func_00", "") for s in slot_list(c)) if c.get("vtable") else ""
        L.append("| {} | {} | `{:06X}` | {} | {} | {} | {} | {} | {} |".format(
            c["name"], c.get("parent") or "", c["meta"],
            f"0x{c['size']:X}" if c.get("size") is not None else "",
            f"`{c['vtable']:06X}`" if c.get("vtable") else c.get("vtable_how", ""),
            f"`{c['register']:06X}`" if c.get("register") else "",
            f"`{c['getmeta']:06X}`" if c.get("getmeta") else "",
            len(c["fields"]), own))
    L += ["", "## Vtables of unregistered subclasses", "",
          "Their getMeta slot is inherited, so they belong to classes with no meta-object of their",
          "own; the typed lists' constructors pass through one each (probably template instances).", "",
          "| Vtable | getMeta returns | Constructed on the way to |", "|---|---|---|"]
    for v, users in sorted(model["extra_vtables"].items()):
        g = model["getmeta_of_vt"].get(v)
        L.append(f"| `{v:06X}` | {g or ''} | {', '.join(sorted(users))} |")
    if problems:
        L += ["", "## Layout problems", "", "Fields whose widths do not fit the next offset:", ""]
        for n, ps in sorted(problems.items()):
            for p in ps:
                L.append(f"- {n}: {p}")
    (OUT / "docs").mkdir(parents=True, exist_ok=True)
    (OUT / "docs" / "alchemy-classes.md").write_text("\n".join(L) + "\n", encoding="utf-8", newline="\n")


def write_layout_test(model, path):
    out = ["/* Layout checks for include/alchemy, written by tools/alchemy_meta.py --layout-test. */"]
    out += [f'#include "alchemy/{c["name"]}.h"' for c in model["classes"]]
    n = 0
    for c in model["classes"]:
        cn = c["name"]
        if c.get("size") is not None:
            out.append(f"typedef char check{n}[sizeof({cn}) == {c['size']} ? 1 : -1];")
            n += 1
        for f in c["fields"]:
            if f.get("offset") is not None and f.get("name"):
                out.append(f"typedef char check{n}[((int)&((({cn}*)0x100)->{f['name']}) - 0x100) == "
                           f"{f['offset']} ? 1 : -1];")
                n += 1
    path.write_text("\n".join(out) + "\n", encoding="utf-8", newline="\n")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--json", help="also dump the model to this file")
    ap.add_argument("--layout-test", metavar="CPP",
                    help="write a C++ file that includes every header and checks each sizeof and "
                         "field offset at compile time (compile it with the Alchemy compiler, "
                         "-lang c++; any wrong layout is an 'illegal constant expression')")
    ap.add_argument("--notes", action="store_true",
                    help="add each field's default value and meta-field flags to the headers "
                         "(for local use: they are values from the game, so the tracked headers "
                         "leave them out)")
    ap.add_argument("--out", metavar="DIR",
                    help="write include/alchemy/, config/alchemy_names.txt and "
                         "docs/alchemy-classes.md under DIR instead of the repository (to compare "
                         "a run with the tracked files, whose hand edits a run would overwrite)")
    args = ap.parse_args()
    global OUT
    if args.out:
        OUT = Path(args.out).resolve()
    an = Analyzer()
    model = build(an)
    by_meta = {c["meta"]: c["name"] for c in model["classes"]}
    model["getmeta_of_vt"] = {v: by_meta.get(an.returned_global(an.img.word(v + GETMETA_SLOT)))
                              for v in model["extra_vtables"]}
    problems = write_outputs(model, an, args.notes)
    n_names = write_names(model)
    write_doc(model, problems)
    if args.layout_test:
        write_layout_test(model, Path(args.layout_test))
    if args.json:
        Path(args.json).write_text(json.dumps(model, indent=1, default=lambda o: sorted(o) if isinstance(o, set) else str(o)))
    classes = model["classes"]
    print(f"classes {len(classes)}, fields {sum(len(c['fields']) for c in classes)}, "
          f"vtables {sum(1 for c in classes if c.get('vtable'))}, enums {len(model['enums'])}, "
          f"unregistered vtables {len(model['extra_vtables'])}, names {n_names}, "
          f"layout problems {sum(len(p) for p in problems.values())}")


if __name__ == "__main__":
    main()
