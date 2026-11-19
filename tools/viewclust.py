#!/usr/bin/env python3
"""Find the per-unit struct views of the game code that describe the same object.

Each game unit was matched on its own and declared its own "view" of the structs it touched,
so one object can appear under several names and partial layouts. This tool parses every
struct/union/class definition in src/game/ and include/game/, collects how each type is
reached (globals, function parameters and return values matched by function name across
units, casts of D_/g_ symbols, pointer and embedded fields of views already known to be the
same object, and "game_XXXXXX's Name" / "view of Name" notes in the comment above a
definition), joins the views with union-find and prints each cluster: its member views, the
union of their named fields by offset with conflicts marked, the header that already holds one
of them and a proposed shared name.

Name similarity is a weak hint only: same-named views with no other link are listed apart.

Usage: python tools/viewclust.py [--root R] [--out build/viewclust/clusters.md] [--min 2] [--type UNIT:NAME]
"""

import argparse
import os
import re
import sys
from collections import defaultdict

PRIM = {
    "u8": 1, "s8": 1, "char": 1, "bool": 1, "unsigned char": 1, "signed char": 1,
    "u16": 2, "s16": 2, "short": 2, "unsigned short": 2,
    "u32": 4, "s32": 4, "int": 4, "unsigned int": 4, "unsigned": 4, "f32": 4, "float": 4,
    "long": 4, "unsigned long": 4, "size_t": 4,
    "u64": 8, "s64": 8, "f64": 8, "double": 8, "long long": 8, "unsigned long long": 8,
    "u128": 16, "s128": 16,
    "igVec2f": 8, "igVec3f": 12, "igVec4f": 16, "igQuaternionf": 16, "igMatrix44f": 64,
}
# Alignment of the 16-byte vector types is 16; the rest is natural.
ALIGN16 = {"u128", "s128", "igVec4f", "igQuaternionf", "igMatrix44f"}

EVMAX = 200
COMMENT_RE = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)
OFF_RE = re.compile(r"/\*\s*(0x[0-9A-Fa-f]+)\b")


def strip_comments(s):
    return COMMENT_RE.sub(lambda m: " " * len(m.group(0)) if "\n" not in m.group(0)
                          else re.sub(r"[^\n]", " ", m.group(0)), s)


def match_brace(text, i, code):
    """text[i] == '{'; return the index of the matching '}' (code = comment-blanked text)."""
    depth = 0
    for j in range(i, len(code)):
        c = code[j]
        if c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                return j
    return len(code) - 1


class Field:
    __slots__ = ("off", "name", "type", "ptr", "arr", "size", "bits", "comment")

    def __init__(self, off, name, typ, ptr, arr, size, bits=None):
        self.off, self.name, self.type, self.ptr, self.arr = off, name, typ, ptr, arr
        self.size, self.bits = size, bits


class TypeDef:
    def __init__(self, name, kind, file, unit, line, body, code_body, note, base):
        self.name, self.kind, self.file, self.unit, self.line = name, kind, file, unit, line
        self.body, self.code_body, self.note, self.base = body, code_body, note, base
        self.fields = []
        self.size = None
        self.align = 1
        self.aliases = {name}

    @property
    def key(self):
        return (self.unit, self.name)

    @property
    def label(self):
        return f"{self.unit}:{self.name}"

    def is_header(self):
        return self.unit.startswith("include/")


def norm_type(t):
    t = re.sub(r"\b(const|volatile|struct|union|class|enum|mutable|static)\b", " ", t)
    t = re.sub(r"\s+", " ", t).strip()
    t = re.sub(r"\s*<\s*", "<", t)
    t = re.sub(r"\s*>\s*", ">", t)
    return t


def split_top(s, sep):
    out, depth, cur = [], 0, []
    for c in s:
        if c in "(<[{":
            depth += 1
        elif c in ")>]}":
            depth -= 1
        if c == sep and depth == 0:
            out.append("".join(cur))
            cur = []
        else:
            cur.append(c)
    out.append("".join(cur))
    return out


DECL_RE = re.compile(r"^(?P<type>.*?[\w>])(?P<ptr>[\s\*&]*?)\s*\b(?P<name>\w+)\s*(?P<arr>(?:\[[^\]]*\]\s*)*)"
                     r"(?::\s*(?P<bits>\w+))?\s*(?:=.*)?$", re.S)
FPTR_RE = re.compile(r"^(?P<ret>.*?)\(\s*(?P<ptr>\*+)\s*(?P<name>\w+)\s*(?P<arr>(?:\[[^\]]*\]\s*)*)\)\s*\(.*\)$", re.S)


def parse_decl(stmt):
    """'u8 a, *b[4]' -> [(type, ptr, name, [dims], bits)]"""
    stmt = stmt.strip()
    m = FPTR_RE.match(stmt)
    if m:
        return [("fnptr", len(m.group("ptr")), m.group("name"), dims(m.group("arr")), None)]
    if "(" in stmt:
        return []
    parts = split_top(stmt, ",")
    first = DECL_RE.match(parts[0].strip())
    if not first:
        return []
    base = norm_type(first.group("type"))
    if base in ("typedef", "friend", "using", "return") or base.startswith("typedef ") or base.startswith("friend "):
        return []
    out = [(base, first.group("ptr").count("*"), first.group("name"), dims(first.group("arr")), first.group("bits"))]
    for p in parts[1:]:
        m2 = re.match(r"^\s*(\**)\s*(\w+)\s*((?:\[[^\]]*\]\s*)*)(?::\s*(\w+))?", p)
        if m2:
            out.append((base, len(m2.group(1)), m2.group(2), dims(m2.group(3)), m2.group(4)))
    return out


def dims(arr):
    out = []
    for d in re.findall(r"\[([^\]]*)\]", arr or ""):
        d = d.strip()
        try:
            out.append(int(d, 0) if d else 0)
        except ValueError:
            out.append(None)
    return out


class Parser:
    def __init__(self, root):
        self.root = root
        self.types = {}          # key -> TypeDef
        self.by_file = defaultdict(dict)   # unit -> name -> TypeDef
        self.includes = {}       # unit -> [header unit]
        self.uses = defaultdict(list)   # evidence key -> [(unit, typename, ptr, where)]
        self.notes = []          # (typedef key, unit-or-None, name)

    def units(self):
        out = []
        for d in ("include/game", "src/game"):
            p = os.path.join(self.root, d)
            for f in sorted(os.listdir(p)):
                if f.endswith((".c", ".cpp", ".h")):
                    out.append(f"{d}/{f}")
        return out

    @staticmethod
    def unit_name(rel):
        if rel.startswith("src/game/"):
            return os.path.splitext(os.path.basename(rel))[0]
        return rel

    def run(self):
        for rel in self.units():
            text = open(os.path.join(self.root, rel), encoding="utf-8", errors="replace").read()
            self.parse_file(rel, text)
        for t in self.types.values():
            self.layout(t, set())

    # ---- definitions -------------------------------------------------------------------
    def parse_file(self, rel, text):
        unit = self.unit_name(rel)
        code = strip_comments(text)
        self.includes[unit] = ["include/" + m for m in re.findall(r'#include\s+"(game/[\w./]+)"', code)]
        defs = []
        for m in re.finditer(r"(?<![\w])(typedef\s+)?(struct|union|class)\s+(\w+)?\s*(:\s*[^{;()]*)?\{", code):
            # Only definitions at file scope or in extern "C" blocks (nested ones are fields).
            if self.depth_at(code, m.start()) > 0:
                continue
            start = m.end() - 1
            end = match_brace(text, start, code)
            tail = re.match(r"\s*(\w+)?\s*[;,\[]", code[end + 1:end + 200])
            tdname = tail.group(1) if tail and m.group(1) else None
            name = m.group(3) or tdname
            if not name:
                continue
            line = code.count("\n", 0, m.start()) + 1
            note = self.note_before(text, m.start())
            base = None
            if m.group(4):
                bm = re.search(r"(\w+)\s*$", m.group(4).strip())
                base = bm.group(1) if bm else None
            t = TypeDef(name, m.group(2), rel, unit, line, text[start + 1:end], code[start + 1:end], note, base)
            if m.group(3) and tdname and tdname != m.group(3):
                t.aliases.add(tdname)
            self.parse_fields(t)
            if not t.fields and not re.search(r"\w", t.code_body):
                continue
            prev = self.by_file[unit].get(name)
            if prev is not None:
                continue
            for a in t.aliases:
                self.by_file[unit][a] = t
            self.types[t.key] = t
            defs.append(t)
        self.parse_uses(unit, text, code)

    _depth_cache = {}

    def depth_at(self, code, pos):
        """Brace depth at pos, not counting extern "C" { blocks."""
        key = (len(code), hash(code))
        if key not in self._depth_cache:
            self._depth_cache.clear()
            arr = bytearray(len(code) + 1)
            depth, stack = 0, []
            i = 0
            for i, c in enumerate(code):
                if c == "{":
                    is_extern = re.search(r'extern\s+"C"\s*$', code[max(0, i - 20):i]) is not None
                    stack.append(is_extern)
                    if not is_extern:
                        depth += 1
                elif c == "}":
                    if stack and not stack.pop():
                        depth -= 1
                arr[i] = min(depth, 255)
            arr[len(code)] = min(depth, 255)
            self._depth_cache[key] = arr
        return self._depth_cache[key][pos]

    @staticmethod
    def note_before(text, pos):
        before = text[max(0, pos - 600):pos].rstrip()
        if before.endswith("*/"):
            i = before.rfind("/*")
            return before[i:]
        return ""

    def parse_fields(self, t):
        body, code = t.body, t.code_body
        # Blank method bodies and nested struct bodies; parse nested bodies separately.
        flat = list(code)
        nested = []
        i = 0
        while i < len(code):
            if code[i] == "{":
                j = match_brace(body, i, code)
                head = code[max(0, i - 80):i]
                if re.search(r"\b(struct|union)\s*\w*\s*$", head):
                    nested.append((i, j, "union" if re.search(r"\bunion\s*\w*\s*$", head) else "struct"))
                for k in range(i, j + 1):
                    flat[k] = " "
                if not re.search(r"\b(struct|union)\s*\w*\s*$", head):
                    flat[j] = ";"   # method body ends a statement
                i = j + 1
            else:
                i += 1
        flat = "".join(flat)
        self.fields_from(t, body, flat, 0, t.kind == "union")
        for (i, j, kind) in nested:
            sub = body[i + 1:j]
            subcode = strip_comments(sub)
            # Nested blocks of a nested block are left out (rare).
            self.fields_from(t, sub, re.sub(r"\{[^{}]*\}", lambda m: " " * len(m.group(0)), subcode), None,
                             kind == "union", nested=True)

    def fields_from(self, t, body, flat, start_off, is_union, nested=False):
        pos = 0
        for m in re.finditer(r";", flat):
            stmt_code = flat[pos:m.start()]
            stmt_text = body[pos:m.start()]
            pos = m.end()
            # The comment on the line of the previous ';' belongs to the previous field.
            nl = stmt_text.find("\n")
            if nl >= 0 and stmt_code[:nl].strip() == "":
                lead_text, lead_code = stmt_text[nl:], stmt_code[nl:]
            else:
                lead_text, lead_code = stmt_text, stmt_code
            s = re.sub(r"\b(public|private|protected)\s*:", " ", lead_code)
            s = re.sub(r"\b(inline|virtual|static|explicit)\b", " ", s).strip()
            if not s or s.startswith(("typedef", "friend", "enum", "using", "template")):
                continue
            off = None
            # The offset comment directly before the declaration.
            code_start = len(lead_code) - len(lead_code.lstrip())
            offs = OFF_RE.findall(lead_text[:code_start])
            if offs:
                off = int(offs[-1], 16)
            decls = parse_decl(s)
            if nested and not decls and re.match(r"^(struct|union)?\s*$", s):
                continue
            for k, (typ, ptr, name, ds, bits) in enumerate(decls):
                f = Field(off if k == 0 else None, name, typ, ptr, ds, None, bits)
                f.comment = "nested" if nested else None
                t.fields.append(f)
        t._union = is_union and not nested

    # ---- layout ------------------------------------------------------------------------
    def resolve(self, unit, name, seen=None):
        """The TypeDef `name` means in `unit` (unit-local first, then included headers)."""
        d = self.by_file.get(unit, {})
        if name in d:
            return d[name]
        seen = seen or set()
        for h in self.includes.get(unit, []):
            if h in seen:
                continue
            seen.add(h)
            r = self.resolve(h, name, seen)
            if r is not None:
                return r
        return None

    def sizeof(self, unit, typ, ptr, ds, stack):
        if ptr or typ == "fnptr" or typ.startswith("igRef<"):
            sz, al = 4, 4
        elif typ in PRIM:
            sz = PRIM[typ]
            al = 16 if typ in ALIGN16 else min(sz, 8) if sz else 1
        else:
            r = self.resolve(unit, typ)
            if r is None or r.key in stack:
                return None, 1
            self.layout(r, stack)
            sz, al = r.size, r.align
            if sz is None:
                return None, al
        n = 1
        for d in ds:
            if d is None or d == 0:
                return (None, al) if d is None else (0, al)
            n *= d
        return sz * n, al

    def layout(self, t, stack):
        if getattr(t, "_done", False) or t.key in stack:
            return
        stack = stack | {t.key}
        cur = 0
        if t.base:
            b = self.resolve(t.unit, t.base)
            if b is not None:
                self.layout(b, stack)
                cur = b.size
            else:
                cur = None
        maxal = 1
        end = cur
        bit_unit = None
        for f in t.fields:
            sz, al = self.sizeof(t.unit, f.type, f.ptr, f.arr, stack)
            if f.comment == "nested":
                # A member of an anonymous struct/union block: only its offset comment places it.
                f.size = sz
                continue
            if f.bits is not None and sz:
                # Bitfields: consecutive ones of one type share their storage word.
                f.size = sz
                if f.off is None:
                    f.off = bit_unit[0] if bit_unit and bit_unit[1] == f.type else (
                        None if cur is None else (cur + al - 1) // al * al)
                bit_unit = (f.off, f.type)
                if f.off is not None:
                    cur = max(cur or 0, f.off + sz) if not getattr(t, "_union", False) else 0
                    end = max(end or 0, f.off + sz)
                maxal = max(maxal, al)
                continue
            bit_unit = None
            f.size = sz
            maxal = max(maxal, al)
            if getattr(t, "_union", False):
                if f.off is None:
                    f.off = 0
            elif f.off is None and cur is not None:
                f.off = (cur + al - 1) // al * al
            if f.off is not None and sz is not None:
                cur = f.off + sz if not getattr(t, "_union", False) else 0
                end = max(end or 0, f.off + sz)
            elif not getattr(t, "_union", False):
                cur = None
        t.align = maxal
        if end is not None and all(f.off is not None and f.size is not None for f in t.fields if f.bits is None and f.comment != "nested"):
            t.size = (end + maxal - 1) // maxal * maxal
        elif end is not None:
            t.size = None
        t.known_end = end
        t._done = True

    # ---- uses --------------------------------------------------------------------------
    def parse_uses(self, unit, text, code):
        # Top-level text with all non-extern-C brace bodies blanked to "{}".
        out, i, n = [], 0, len(code)
        bodies, gtypes = [], {}
        while i < n:
            c = code[i]
            if c == "{" and not re.search(r'extern\s+"C"\s*$', code[max(0, i - 20):i]):
                j = match_brace(text, i, code)
                body = code[i + 1:j]
                bodies.append(body)
                out.append("{}")
                i = j + 1
                continue
            out.append(c)
            i += 1
        top = "".join(out)
        top = re.sub(r'extern\s+"C"\s*\{', " ", top)
        top = re.sub(r"^\s*#.*$", " ", top, flags=re.M)
        # Globals.
        for m in re.finditer(r"(?:^|(?<=[;}{]))\s*(?:extern\s+(?:\"C\"\s+)?)?(static\s+)?(?:const\s+)?"
                             r"(?:struct\s+|union\s+|class\s+)?(\w+(?:<\w+>)?)(?=[\s*])\s*((?:\*\s*)*)\s*(\w+)\s*"
                             r"((?:\[[^\]]*\]\s*)*)\s*(?:=[^;]*)?;", top):
            stat, typ, ptr, name = m.group(1), m.group(2), m.group(3).count("*"), m.group(4)
            if typ in ("return", "typedef", "struct", "union", "class", "extern", "else") or name in ("void",):
                continue
            if stat:
                name = f"{unit}::{name}"   # file-local: never the same object as another unit's
            self.add_use(unit, typ, ptr, ("global", name), f"extern {name}")
            gtypes[m.group(4)] = (typ, ptr + (1 if m.group(5).strip() else 0))
        # Functions (prototypes and definitions).
        for m in re.finditer(r"(?:^|(?<=[;}{]))\s*(?:extern\s+(?:\"C\"\s+)?)?(?:static\s+)?(?:inline\s+)?(?:const\s+)?"
                             r"(\w+(?:<\w+>)?)(?=[\s*])\s*((?:\*\s*)*)\s*([\w:]+)\s*\(([^()]*(?:\([^()]*\)[^()]*)*)\)\s*(?:const\s*)?[;{]",
                             top):
            rtyp, rptr, fname, params = m.group(1), m.group(2).count("*"), m.group(3), m.group(4)
            if rtyp in ("return", "typedef", "else", "new", "delete") or fname in ("if", "while", "for", "switch", "sizeof"):
                continue
            self.add_use(unit, rtyp, rptr, ("ret", fname), f"{fname} return")
            ps = [p.strip() for p in split_top(params, ",")]
            for k, p in enumerate(ps):
                if not p or p == "void" or p == "...":
                    continue
                d = parse_decl(re.sub(r"^\s*(const|struct|union|class)\s+", "", p)) or \
                    parse_decl(re.sub(r"^\s*(const|struct|union|class)\s+", "", p) + " _anon")
                if not d:
                    continue
                typ, ptr = d[0][0], d[0][1] + (1 if "&" in p else 0)
                self.add_use(unit, typ, ptr, ("param", fname, k), f"{fname} arg{k}")
            if "::" in fname:
                cls = fname.split("::")[0]
                self.add_use(unit, cls, 1, ("param", fname, "this"), f"{fname} this")
        # Calls that pass a global as it is: the callee's parameter has the global's type.
        for body in bodies:
            self.casts(unit, body)
            for m in re.finditer(r"\b(\w+)\s*\(([^()]*)\)", body):
                fname = m.group(1)
                if fname in ("if", "while", "for", "switch", "sizeof", "return"):
                    continue
                for k, a in enumerate(split_top(m.group(2), ",")):
                    am = re.match(r"^\s*(&?)\s*((?:g|D)_\w+)\s*$", a)
                    if am and am.group(2) in gtypes:
                        typ, ptr = gtypes[am.group(2)]
                        self.add_use(unit, typ, ptr + (1 if am.group(1) else 0), ("param", fname, k),
                                     f"{fname}({am.group(2)})")

    def casts(self, unit, body):
        for m in re.finditer(r"\(\s*(?:struct\s+)?(\w+)\s*(\*+)\s*\)\s*(&?)\s*\(?\s*((?:D|g)_\w+)\b(?=\s*[),;])", body):
            typ, ptr, amp, sym = m.group(1), len(m.group(2)), m.group(3), m.group(4)
            # (T *)&D_x: the object at D_x is a T.  (T *)D_x: D_x holds or is a T (by its declaration).
            self.add_use(unit, typ, ptr - 1 if amp else ptr, ("castsym", sym, bool(amp)), f"cast {sym}")

    def add_use(self, unit, typ, ptr, key, where):
        t = self.resolve(unit, typ)
        if t is None:
            return
        self.uses[key].append((unit, t, ptr, where))


# ---- clustering ------------------------------------------------------------------------
class UF:
    def __init__(self):
        self.p = {}

    def find(self, x):
        self.p.setdefault(x, x)
        while self.p[x] != x:
            self.p[x] = self.p[self.p[x]]
            x = self.p[x]
        return x

    def union(self, a, b):
        ra, rb = self.find(a), self.find(b)
        if ra != rb:
            self.p[ra] = rb
            return True
        return False


def is_pad(f):
    return re.match(r"^(pad|_pad|unk_pad|filler|reserved)", f.name) is not None


def named(f):
    return not is_pad(f) and not re.match(r"^unk_?[0-9A-Fa-f]+$", f.name) and not re.match(r"^(field|f)_?[0-9A-Fa-f]+$", f.name)


def holds(outer, inner):
    """inner lies inside outer, an array or embedded struct, at a place it can be: an array of
    scalars or pointers holds only fields of its element width at element boundaries."""
    if not (outer.arr or outer.size > 8):
        return False
    if not (outer.off <= inner.off and inner.off + inner.size <= outer.off + outer.size):
        return False
    if outer.arr:
        n = 1
        for d in outer.arr:
            if not d:
                return True
            n *= d
        elem = outer.size // n
        if elem <= 8:
            return (inner.off - outer.off) % elem == 0 and inner.size % elem == 0
    return True


def conflicts(a, b, hard_only=False):
    """Field pairs of views a and b that overlap with different offsets or widths."""
    out = []
    if a.kind == "union" or b.kind == "union":
        return out   # members of a union overlap by design
    fa = [f for f in a.fields if f.off is not None and f.size and not is_pad(f) and f.bits is None]
    fb = [f for f in b.fields if f.off is not None and f.size and not is_pad(f) and f.bits is None]
    for x in fa:
        for y in fb:
            if x.off < y.off + y.size and y.off < x.off + x.size:
                if x.off == y.off and (x.size == y.size or (hard_only and x.size <= 8 and y.size <= 8 and not x.arr and not y.arr)):
                    continue
                # An array or embedded struct holding a smaller field at an offset inside it is fine
                # when the element width matches.
                if holds(x, y):
                    continue
                if holds(y, x):
                    continue
                out.append((x, y))
    return out


def cluster(p, use_fields=True, use_notes=True, max_poly=2, base_by_size=True, min_support=3):
    uf = UF()
    why = defaultdict(list)   # (keyA, keyB) -> evidence
    members = {t.key: [t] for t in p.types.values()}
    refused = []              # (evidence, view a, view b, a conflicting field pair)
    hints = []                # (evidence, [views]) left out as shared-base helpers

    def link(a, b, ev, strong=False, prefix_check=False):
        if a.key == b.key:
            return False
        ra, rb = uf.find(a.key), uf.find(b.key)
        if ra == rb:
            why[tuple(sorted([a.key, b.key]))].append(ev)
            return False
        # A view under a quarter of the other's extent tied by fewer than min_support signatures is
        # most often the prefix a helper takes (game_33D360's 0xC-byte bank header UnkRec33D).
        ea, eb = getattr(a, "known_end", None), getattr(b, "known_end", None)
        if prefix_check and ea and eb and min(ea, eb) * 4 < max(ea, eb):
            hints.append((f"{ev} (small prefix view)", [a, b]))
            return False
        # Views of one object have compatible layouts: refuse a join that overlaps two fields
        # of different offsets or widths.
        for x in members[ra]:
            for y in members[rb]:
                c = None if strong else conflicts(x, y, hard_only=True)
                if c:
                    refused.append((ev, x, y, c[0]))
                    return False
        why[tuple(sorted([a.key, b.key]))].append(ev)
        uf.union(a.key, b.key)
        members[uf.find(a.key)] = members.pop(ra) + members.pop(rb)
        return True

    for t in p.types.values():
        uf.find(t.key)
    # Globals and function signatures, matched by name across units (and within one).
    # Globals and casts of one symbol first; then parameters and return values. A helper whose
    # parameter is declared with three or more types takes a common base or prefix of several
    # objects (the transform helpers func_002B03F0, func_002B0730), so it is a hint only.
    # A type that parameters and return values tie to more than max_poly other types is a base
    # taken by helpers of several objects (game_2AFC10's UnkAnimObj: StageEntry, UnkLight, ...):
    # its parameter links are hints only.
    partners = defaultdict(set)
    support = defaultdict(set)   # (type, type) -> functions that tie them
    for key, lst in p.uses.items():
        if key[0] in ("param", "ret"):
            ts = {(it[2], it[1].key) for it in lst}
            for (l1, k1) in ts:
                for (l2, k2) in ts:
                    if l1 == l2 and k1 != k2:
                        partners[k1].add(k2)
                        if len({k for (_, k) in ts}) == 2:
                            support[(k1, k2)].add(key[1])
    base = {k for k, s in partners.items() if len(s) > max_poly}
    if base_by_size:
        base = {k for k in base if p.types[k].known_end is None or sum(
            1 for o in partners[k] if (p.types[o].known_end or 0) > p.types[k].known_end + 0x10) >= 2}
    # A type declared for two or more different globals is a value or bit type (actor.h's
    # UnkBits8 for g_settings and D_00505221): its globals are different objects of one type.
    gsyms = defaultdict(set)
    for key, lst in p.uses.items():
        if key[0] == "global":
            for it in lst:
                gsyms[(it[1].key, it[2])].add(key[1])
    generic = {k for (k, lvl), s in gsyms.items() if len(s) > 1 and (p.types[k].known_end or 0) <= 8}
    order = {"global": 0, "castsym": 0, "ret": 1, "param": 1}
    for key, lst in sorted(p.uses.items(), key=lambda kv: (order[kv[0][0]], str(kv[0]))):
        ks = sorted({it[1].key for it in lst})
        # Two types that min_support or more functions tie together are views of one object
        # even when one of them is also a base (StageEntry and game_337FF0's UnkActor2: 16).
        trusted = len(ks) == 2 and len(support[(ks[0], ks[1])]) >= min_support
        if key[0] in ("param", "ret") and any(it[1].key in base for it in lst) \
                and len(ks) > 1 and not trusted:
            hints.append((f"{key[0]}:{'/'.join(str(k) for k in key[1:])} (base type)",
                          list({it[1].key: it[1] for it in lst}.values())))
            continue
        # Mangled engine (Alchemy) functions and classes derived from an engine class take a base
        # (igObject, igNode) of many objects: hints only.
        if key[0] in ("param", "ret") and len({it[1].key for it in lst}) > 1 and \
                ("__" in key[1] or any(it[1].base for it in lst)):
            hints.append((f"{key[0]}:{'/'.join(str(k) for k in key[1:])} (engine class)",
                          list({it[1].key: it[1] for it in lst}.values())))
            continue
        bylevel = defaultdict(list)
        kind = key[0]
        for (unit, t, ptr, where) in lst:
            lvl = ptr
            if kind == "castsym" and not key[2]:
                lvl = ("sym", ptr)
            bylevel[lvl].append((unit, t, where))
        strong = kind == "global" or (kind == "castsym" and key[2])
        for lvl, items in bylevel.items():
            distinct = {it[1].key: it[1] for it in items}
            if kind in ("param", "ret") and len(distinct) > max_poly:
                hints.append((f"{kind}:{'/'.join(str(k) for k in key[1:])}", list(distinct.values())))
                continue
            if any(it[1].key in generic for it in items) and len(distinct) > 1:
                hints.append((f"{kind}:{'/'.join(str(k) for k in key[1:])} (value type)",
                              list(distinct.values())))
                items = [it for it in items if it[1].key not in generic]
                if not items:
                    continue
            first = items[0]
            for it in items[1:]:
                if it[1].key != first[1].key:
                    link(first[1], it[1], f"{kind}:{'/'.join(str(k) for k in key[1:])} ({first[0]} / {it[0]})", strong,
                         prefix_check=kind in ("param", "ret") and len(support[tuple(sorted((first[1].key, it[1].key)))]) < min_support)
    # Comment notes: "game_XXXXXX's Name", "view of Name".
    if use_notes:
        names = defaultdict(list)
        for t in p.types.values():
            for a in t.aliases:
                names[a].append(t)
        for t in p.types.values():
            note = t.note
            for m in re.finditer(r"(game_[0-9A-F]{6})'s (\w+)", note):
                # "game_36EB00's UnkBank1Entry from 0x0C", "points to game_X's Y": a part or a
                # pointee of the other type, not the same object.
                if re.match(r"\s*(from|at|\+)\s*0x", note[m.end():]) or \
                        re.search(r"\b(points? to|pointer to|holds|member|field|inside|within|of)\s*$",
                                  note[max(0, m.start() - 30):m.start()]):
                    continue
                o = p.by_file.get(m.group(1), {}).get(m.group(2))
                if o is not None:
                    link(t, o, f"note:{m.group(1)}'s {m.group(2)}", True)
                else:
                    o = p.resolve(m.group(1), m.group(2))
                    if o is not None:
                        link(t, o, f"note:{m.group(1)}'s {m.group(2)}", True)
            for m in re.finditer(r"\b(?:a |second |another )?views? of (?:the )?([A-Z]\w+)", note):
                cands = names.get(m.group(1), [])
                o = p.resolve(t.unit, m.group(1))
                if o is None and len(cands) == 1:
                    o = cands[0]
                if o is None:
                    hdr = [c for c in cands if c.is_header()]
                    o = hdr[0] if len(hdr) == 1 else None
                if o is not None:
                    link(t, o, f"note:view of {m.group(1)}", True)
    # Fields of views of one object: pointer fields at one offset point to one object.
    if use_fields:
        changed = True
        while changed:
            changed = False
            groups = defaultdict(list)
            for t in p.types.values():
                groups[uf.find(t.key)].append(t)
            for g in groups.values():
                if len(g) < 2:
                    continue
                at = defaultdict(list)
                for t in g:
                    for f in t.fields:
                        if f.off is None or f.bits is not None or f.type == "fnptr":
                            continue
                        r = p.resolve(t.unit, f.type)
                        if r is None:
                            continue
                        at[(f.off, f.ptr, len(f.arr) > 0)].append((t, f, r))
                for (off, ptr, arr), lst in at.items():
                    for (t, f, r) in lst[1:]:
                        t0, f0, r0 = lst[0]
                        if r.key == r0.key:
                            continue
                        if ptr == 0 and not (r.size and r.size == r0.size):
                            continue   # embedded, different sizes: a prefix or a different member
                        if link(r0, r, f"field:{t0.name}+0x{off:X} / {t.name}+0x{off:X}"):
                            changed = True
    groups = defaultdict(list)
    for t in p.types.values():
        groups[uf.find(t.key)].append(t)
    return groups, why, refused, hints


def merged_fields(views):
    rows = defaultdict(list)
    for v in views:
        for f in v.fields:
            if f.off is None or is_pad(f):
                continue
            rows[f.off].append((v, f))
    return rows


def best_name(views):
    def score(v):
        real = not v.name.startswith("Unk") and not v.name.endswith("View") and not re.match(r"^D_", v.name)
        return (real, v.is_header(), sum(1 for f in v.fields if named(f)), -len(v.name))
    v = max(views, key=score)
    if v.name.startswith("Unk") or v.name.endswith("View"):
        return None
    return v.name


def report(p, groups, why, minsize, out, refused=(), hints=()):
    clusters = []
    for root, views in groups.items():
        units = {v.unit for v in views}
        if len(views) < minsize:
            continue
        rows = merged_fields(views)
        nnamed = len({(off, f.name) for off, lst in rows.items() for (v, f) in lst if named(f)})
        clusters.append((len(units) * max(1, nnamed), views, rows, units, nnamed))
    clusters.sort(key=lambda c: (-c[0], c[1][0].name))
    w = out.write
    w("# View clusters\n\nGenerated by tools/viewclust.py. Each cluster lists the views (unit:name) that the\n"
      "evidence ties to one object; fields are the union by offset, `!` marks a conflict (two views\n"
      "give overlapping fields different offsets or widths).\n\n")
    w(f"{len(p.types)} type definitions; {len(clusters)} clusters of {minsize} or more views.\n\n")
    for i, (score, views, rows, units, nnamed) in enumerate(clusters, 1):
        name = best_name(views)
        hdrs = sorted({v.unit for v in views if v.is_header()})
        w(f"## {i}. {name or '(no real name)'}: {len(views)} views, {len(units)} files, {nnamed} named fields\n\n")
        w(f"Header: {', '.join(hdrs) if hdrs else 'none'}\n\n")
        keys0 = {v.key for v in views}
        gl = sorted({k[1] for k, lst in p.uses.items() if k[0] == "global" and "::" not in k[1]
                     and any(it[1].key in keys0 for it in lst)})
        if gl:
            w(f"Reached through: {', '.join(gl[:8])}{' ...' if len(gl) > 8 else ''}\n\n")
        for v in sorted(views, key=lambda v: (not v.is_header(), v.unit)):
            sz = f"0x{v.size:X}" if v.size is not None else (f">=0x{v.known_end:X}" if getattr(v, 'known_end', None) else "?")
            w(f"- `{v.label}` ({v.kind}, size {sz}, line {v.line})\n")
        keys = {v.key for v in views}
        evs = []
        for (a, b), e in why.items():
            if a in keys and b in keys:
                evs.append(f"{a[0]}:{a[1]} = {b[0]}:{b[1]}: {e[0]}" + (f" (+{len(e) - 1})" if len(e) > 1 else ""))
        w("\nEvidence:\n\n")
        for e in sorted(evs)[:EVMAX]:
            w(f"- {e}\n")
        if len(evs) > EVMAX:
            w(f"- ... {len(evs) - 12} more\n")
        bad = set()
        vs = list(views)
        for x in range(len(vs)):
            for y in range(x + 1, len(vs)):
                for (fa, fb) in conflicts(vs[x], vs[y]):
                    bad.add((vs[x].key, fa.off, fa.name))
                    bad.add((vs[y].key, fb.off, fb.name))
        # Offsets where views give one field different real names: the names a fold must choose.
        clash = []
        for off in sorted(rows):
            ns = sorted({f.name for (v, f) in rows[off] if named(f) and f.bits is None})
            if len(ns) > 1:
                clash.append(f"0x{off:X} {'/'.join(ns)}")
        w(f"\nName clashes: {'; '.join(clash) if clash else 'none'}\n")
        w(f"Layout conflicts: {len(bad) // 2 if bad else 0} field pairs (marked !)\n")
        w("\n| off | fields (view: type name) |\n|---|---|\n")
        for off in sorted(rows):
            cells = []
            for (v, f) in rows[off]:
                mark = "!" if (v.key, f.off, f.name) in bad else ""
                arr = "".join(f"[{d}]" for d in f.arr)
                cells.append(f"{mark}{v.name}@{v.unit.replace('include/game/', '')}: {f.type}{'*' * f.ptr} {f.name}{arr}")
            w(f"| 0x{off:X} | {'; '.join(cells)} |\n")
        w("\n")
    # Same name, no other evidence: weak hint only.
    byname = defaultdict(list)
    for root, views in groups.items():
        for v in views:
            byname[v.name].append((root, v))
    w("## Same name, not linked (weak hint only)\n\n")
    for n, lst in sorted(byname.items()):
        roots = {r for r, v in lst}
        if len(roots) > 1 and not n.startswith("Unk"):
            w(f"- {n}: {', '.join(v.label for r, v in lst)}\n")
    w("\n## Links refused for a layout conflict\n\n")
    seen = set()
    for (ev, x, y, (fa, fb)) in refused:
        k = (ev.split(" (")[0], x.key, y.key)
        if k in seen:
            continue
        seen.add(k)
        w(f"- {ev}: `{x.label}` {fa.name}@0x{fa.off:X}/{fa.size} vs `{y.label}` {fb.name}@0x{fb.off:X}/{fb.size}\n")
    w("\n## Shared-base helpers (parameter declared with several types; not linked)\n\n")
    for ev, vs in hints:
        w(f"- {ev}: {', '.join(v.label for v in vs)}\n")
    return clusters


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--root", default=os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
    ap.add_argument("--out", default=None)
    ap.add_argument("--min", type=int, default=2)
    ap.add_argument("--max-poly", type=int, default=2, help="most distinct types a parameter may link")
    ap.add_argument("--no-fields", action="store_true", help="skip the field propagation step")
    ap.add_argument("--no-notes", action="store_true", help="skip the comment notes")
    ap.add_argument("--type", help="print the parsed fields of UNIT:NAME and exit")
    a = ap.parse_args()
    p = Parser(a.root)
    p.run()
    if a.type:
        u, n = a.type.split(":")
        t = p.by_file[u][n]
        print(t.label, t.kind, t.size, t.base)
        for f in t.fields:
            print(f"  {'' if f.off is None else hex(f.off)} {f.size} {f.type}{'*' * f.ptr} {f.name} {f.arr} {f.bits or ''}")
        return
    groups, why, refused, hints = cluster(p, not a.no_fields, not a.no_notes, a.max_poly)
    out_path = a.out or os.path.join(a.root, "build", "viewclust", "clusters.md")
    os.makedirs(os.path.dirname(out_path), exist_ok=True)
    with open(out_path, "w", encoding="utf-8", newline="\n") as out:
        cl = report(p, groups, why, a.min, out, refused, hints)
    multi = [c for c in cl if len(c[3]) > 1]
    print(f"{len(p.types)} types, {len(cl)} clusters ({len(multi)} across files) -> {out_path}")
    for i, (score, views, rows, units, nnamed) in enumerate(cl[:15], 1):
        print(f"{i:2}. {best_name(views) or '-':20} views={len(views):2} files={len(units):2} named={nnamed:3}  "
              + ", ".join(v.label for v in views[:6]) + (" ..." if len(views) > 6 else ""))


if __name__ == "__main__":
    main()
