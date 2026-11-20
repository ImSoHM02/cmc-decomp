#!/usr/bin/env python3
"""Propose name rows from structure the code already proves (rows for config/renames.tsv).

    python tools/namefill.py [--pass N] [--out FILE] [--sample K] [--write]

Each pass writes its proposals to build/namefill/PASS.tsv in the columns of config/renames.tsv
(old, new, kind, lane `namefill1`, evidence), plus build/namefill/PASS.skipped.tsv with the
candidates it left out and why. The passes:

  1 slots      Alchemy virtual slots. Every vtable of tools/alchemy_meta.py's model (the
               registered classes and the unregistered bases between them) is read from the
               original; a slot that a class's vtable shares with its base (same offset, below
               the base's length) is one virtual. When the functions of one virtual carry exactly
               one real member name (not vfuncXX), each `vfuncXX__<class><signature>` of that
               virtual takes it, keeping its own class and signature. XX must equal the slot's
               offset. Only asm-only functions are proposed: a function with a C++ body
               (asm/matchings, or `Class::vfuncXX` written anywhere in src/ or include/) keeps
               its name until a lane renames the member in the sources (listed as skipped).
  2 ops        Script step handlers. A dispatcher is a function that loads the byte
               g_script_subop and indexes a table of code pointers with it (`jtbl_X[step]()`,
               or a local copy of a template table). A `func_XXXXXXXX` whose only reference in
               the whole image is one entry of such a table becomes
               `script_op_<table address>_<index>` (index in decimal): what it is and which
               step, not yet what it does.
  3 accessors  A C function whose whole body is `return p->field;` or `p->field = v;` on a
               named type with a named field becomes `<type>_get_<field>`/`<type>_set_<field>`
               (snake_case).
  4 forwards   (report only) a function whose body is only a tail jump to one named function,
               passing its arguments on.
  5 alchemy-accessors  Alchemy virtuals named get<Field>/set<Field>: the class that
               introduces the slot has a body of `jr $ra` plus one load into $v0/$f0 or one
               store of $a1/$f12 on `this`, at the offset of a reflected field (header line
               naming an igXMetaField) of the class or a base, with the field type's width and a
               fitting signature. The name drops the underscore and a Hungarian b/p prefix;
               every override of the slot takes it. A slot pure in the base is named only when
               every override is the same accessor (two classes or more). The rows have C++
               bodies: tools/rename.py renames the member in the sources.
  6 strings    Alchemy methods named by their own assert or error string: a `func_X` or
               `vfuncXX__<class>` whose referenced strings (asm/data `.asciz`) name exactly one
               `igClass::method`, each such string referenced by no other function, the method
               not yet a symbol of that class (else the string came with an inlined copy). A
               vfunc of the same class keeps its class and signature (`method__<class><sig>`);
               a C-linkage `func_X` becomes snake_case `ig_class_method` (as `ig_object_release`).
               Constructors, destructors and game-code functions are left out.
  7 nops       Empty script handlers (ruling read18): a `script_op_<table>_<index>` or `func_X`
               that is one entry of a code table whose address a game function takes while it
               reads the script's argument bytes and calls through a register, and whose whole
               asm body sets $v0 to a constant and returns, at most after moving g_script_pos
               forward by a constant, becomes `script_op_nop_<table>_<index>`; the evidence
               gives the value and the operand bytes skipped.

--report [FILE] lists each game unit's functions still under placeholder names (func_,
script_op_<table>_<n>, vfuncXX) with address, size and state (default
build/namefill/placeholders.txt).

Rows of the units other lanes are naming by hand (SKIP_UNITS), names that already have a row in
config/renames.tsv and new names that would collide are left out. --sample K prints K random
proposals of the pass (seeded) for the precision check. --write appends the pass's rows to
config/renames.tsv as a `# LANE, DATE` block (only after its sample was checked); run
`python tools/rename.py --apply --dry-run` after it.
"""
import argparse
import datetime
import json
import random
import re
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import rename  # noqa: E402  (symbols(), load_rows(), the TSV path)

OUT = ROOT / "build" / "namefill"
LANE = "namefill5"
# the units other lanes are editing now (fold5, read40, read41): their functions get no rows
SKIP_UNITS = {"game/game_38B320", "game/game_3B1960", "game/game_3B8680", "game/game_32B1C0", "game/game_300F70",
              "game/game_3A63C0", "game/game_2AFC10"}
PASSES = {1: "slots", 2: "ops", 3: "accessors", 4: "forwards", 5: "alchemy-accessors", 6: "strings", 7: "nops"}
SPLAT_FUNC = re.compile(r"^func_[0-9A-F]{8}$")
VFUNC = re.compile(r"^vfunc([0-9A-F]+)__(\d+)(.+)$")
MANGLED = re.compile(r"^(\w+?)__(Q\d|\d)")
REF = re.compile(r"(?:\bjal\s+|\bj\s+|\.word\s+|%lo\(|%hi\(|%gp_rel\()([A-Za-z_]\w*)")


def rd(p):
    return p.read_bytes().decode("utf-8", "surrogateescape")


class Asm:
    """Every asm file: function -> (unit, matched?), references per name, data tables."""

    def __init__(self):
        self.func = {}                    # name -> (unit, path, matched)
        self.refs = defaultdict(list)     # name -> [(referrer, kind)]
        self.tables = {}                  # dlabel -> [word name or None]
        self.table_addr = {}
        for p in sorted((ROOT / "asm").rglob("*.s")):
            rel = p.relative_to(ROOT / "asm").parts
            text = rd(p)
            if rel[0] in ("matchings", "nonmatchings") and len(rel) >= 4:
                name = p.stem
                self.func[name] = (f"{rel[1]}/{rel[2]}", p, rel[0] == "matchings")
                for m in REF.finditer(text):
                    if m.group(1) != name:
                        self.refs[m.group(1)].append((name, "code"))
            elif rel[0] in ("data", "lib", "sdk"):
                cur = None
                for line in text.splitlines():
                    s = line.strip()
                    if s.startswith("dlabel "):
                        cur = s.split()[1]
                        self.tables[cur] = []
                        m = re.match(r"/\* [0-9A-F]+ ([0-9A-F]{8})", s)
                        continue
                    if s.startswith("enddlabel"):
                        cur = None
                        continue
                    if cur is not None and cur not in self.table_addr:
                        m = re.match(r"/\* [0-9A-F]+ ([0-9A-F]{8}) ", s)
                        if m:
                            self.table_addr[cur] = int(m.group(1), 16)
                    m = re.search(r"\.word\s+(\S+)", s)
                    if m:
                        w = m.group(1)
                        if cur is not None:
                            self.tables[cur].append(w if re.match(r"[A-Za-z_]", w) else None)
                        if re.match(r"[A-Za-z_]", w):
                            self.refs[w].append((cur or p.name, "data"))
                    elif cur is not None and s.startswith("/*") and (".byte" in s or ".short" in s or ".float" in s):
                        self.tables[cur].append("<non-word>")
            if rel[0] in ("matchings", "nonmatchings"):
                pass


def existing_rows():
    rows = rename.load_rows()
    return {r["old"] for r in rows}, {r["new"] for r in rows}


def src_text():
    out = {}
    for d in ("src", "include"):
        for q in (ROOT / d).rglob("*"):
            if q.suffix in (".c", ".cpp", ".h", ".inc"):
                out[q] = rd(q)
    return out


# ---------------------------------------------------------------- pass 1: virtual slots

def alchemy_model():
    p = OUT / "alchemy_meta.json"
    if not p.is_file():
        tmp = OUT / "alchemy_meta_out"
        subprocess.run([sys.executable, str(ROOT / "tools" / "alchemy_meta.py"), "--json", str(p),
                        "--out", str(tmp)], check=True, cwd=ROOT, stdout=subprocess.DEVNULL)
    return json.loads(p.read_text())


def slot_groups(model, syms):
    """The model's virtuals: {root (vtable, slot index): [(vtable, index, function address)]}
    (a slot a vtable shares with its base's is one virtual), and {address: [symbol names]}."""
    by_addr = defaultdict(list)
    for n, a in syms.items():
        by_addr[a].append(n)
    classes = model["classes"]
    by_name = {c["name"]: c for c in classes}
    vt_slots, vt_owner = {}, {}
    parent = defaultdict(set)      # (vt, i) unions
    uf = {}

    def find(x):
        while uf.setdefault(x, x) != x:
            uf[x] = uf[uf[x]]
            x = uf[x]
        return x

    def union(a, b):
        uf[find(a)] = find(b)

    for c in classes:
        if c.get("vtable"):
            vt_slots[c["vtable"]] = c["slots"]
            vt_owner[c["vtable"]] = c["name"]
        if c.get("base_vtable") and c["base_vtable"] not in vt_slots:
            vt_slots[c["base_vtable"]] = c["base_slots"]
    for c in classes:
        v, b = c.get("vtable"), c.get("base_vtable")
        p = by_name.get(c.get("parent")) if c.get("parent") else None
        if v and b:
            for i in range(min(len(c["slots"]), len(vt_slots[b]))):
                union((v, i), (b, i))
        pv = p.get("vtable") if p else None
        top = b or v
        if top and pv and pv != top:
            for i in range(min(len(vt_slots[top]), len(vt_slots[pv]))):
                union((top, i), (pv, i))
    groups = defaultdict(list)     # root -> [(vt, i, func addr)]
    for vt, sl in vt_slots.items():
        for i, f in enumerate(sl):
            if f:
                groups[find((vt, i))].append((vt, i, f))
    return groups, by_addr


def pass_slots(asm, syms, texts, verbose=False):
    model = alchemy_model()
    groups, by_addr = slot_groups(model, syms)
    rows, skipped = [], []
    member_words = set()
    for t in texts.values():
        member_words.update(re.findall(r"(\w+)::(vfunc[0-9A-F]+)\b", t))
    stats = defaultdict(int)
    for root, mem in groups.items():
        off = 8 + 4 * root[1]
        names = set()
        real = defaultdict(set)
        for vt, i, f in mem:
            for n in by_addr.get(f, []):
                names.add(n)
                if VFUNC.match(n) or SPLAT_FUNC.match(n) or n.startswith("FUN_"):
                    continue
                m = MANGLED.match(n)
                if m and not n.startswith("__") and not n.startswith("vfunc"):
                    real[m.group(1)].add(n)
                elif n.startswith("__dt__") or n.startswith("__ct__"):
                    real[n[:6]].add(n)
        vnames = sorted(n for n in names if VFUNC.match(n))
        stats["virtuals"] += 1
        stats["with a real name"] += bool(real)
        stats["with a vfuncXX"] += bool(vnames)
        stats["shared by 2+ vtables"] += len({x[0] for x in mem}) > 1
        if not real:
            continue
        if not vnames:
            continue
        if len(real) != 1:
            for n in vnames:
                skipped.append((n, "", f"slot 0x{off:X}: several member names {sorted(real)}"))
            continue
        member, holders = next(iter(real.items()))
        if verbose:
            print(f"  slot 0x{off:X} {member}: {sorted(holders)[:3]} vfuncs {vnames[:4]}")
        if member.startswith("__"):
            for n in vnames:
                skipped.append((n, "", f"slot 0x{off:X}: {member} (constructor/destructor) left to a lane"))
            continue
        ex = sorted(holders)[0]
        for n in vnames:
            m = VFUNC.match(n)
            cls = m.group(3)[:int(m.group(2))]
            new = f"{member}__{m.group(2)}{m.group(3)}"
            why = None
            if int(m.group(1), 16) != off:
                why = f"vfunc offset 0x{m.group(1)} is not the slot 0x{off:X}"
            elif n in asm.func and asm.func[n][2]:
                why = "has a C++ body (asm/matchings)"
            elif (cls, f"vfunc{m.group(1)}") in member_words:
                why = f"{cls}::vfunc{m.group(1)} is written in src/ or include/"
            elif n not in asm.func:
                why = "no asm file"
            ev = (f"slot 0x{off:X} of {cls}'s vtable shares the virtual {member} with {ex}"
                  f" ({len(mem)} vtables, {len(holders)} named)")
            if why:
                skipped.append((n, new, why))
            else:
                rows.append((n, new, "function", ev))
    print("    virtual slots: " + ", ".join(f"{k} {v}" for k, v in stats.items()))
    return rows, skipped


# ---------------------------------------------------------------- pass 2: script step handlers

def pass_ops(asm, syms, texts):
    rows, skipped = [], []
    code_tables = {}
    for t, words in asm.tables.items():
        fn = [w for w in words if w]
        if words and all(w is None or (w in asm.func) for w in words) and fn:
            code_tables[t] = words
    dispatch = defaultdict(set)    # table -> dispatchers
    for name, (unit, path, _m) in asm.func.items():
        if not unit.startswith("game/"):
            continue
        text = rd(path)
        if "%lo(g_script_subop)" not in text or ("jalr" not in text and not re.search(r"\bjr\s+\$(?!ra)", text)):
            continue
        if text.count("/*") > 60:
            continue
        used = {m.group(1) for m in re.finditer(r"%lo\((\w+)\)", text)} & set(code_tables)
        if len(used) == 1:
            dispatch[used.pop()].add(name)
    for t, ds in sorted(dispatch.items()):
        words = code_tables[t]
        addr = asm.table_addr.get(t)
        for i, w in enumerate(words):
            if not w:
                continue
            if not SPLAT_FUNC.match(w):
                skipped.append((w, "", f"{t}[{i}] already named"))
                continue
            refs = asm.refs.get(w, [])
            new = f"script_op_{addr:06X}_{i}"
            ev = f"only reference: entry {i} of {t}, indexed by g_script_subop in {', '.join(sorted(ds))}"
            unit = asm.func[w][0]
            if len(refs) != 1 or words.count(w) != 1:
                skipped.append((w, new, f"{len(refs)} references: " + ", ".join(sorted({r[0] for r in refs}))[:200]))
            elif unit in SKIP_UNITS:
                skipped.append((w, new, f"in {unit} (named by hand)"))
            else:
                rows.append((w, new, "function", ev))
    return rows, skipped


# ---------------------------------------------------------------- pass 3: accessors

FUNC_DEF = re.compile(
    r"^(?:extern \"C\" )?[A-Za-z_][\w \*<>]*?\b(func_[0-9A-F]{8})\(\s*(?:const\s+)?(\w+)\s*\*\s*(\w+)\s*"
    r"(?:,\s*((?:const\s+)?\w+[\s\*]+?)\s*(\w+)\s*)?\)\s*\{\s*\n"
    r"\s*(?:return\s+\3->(\w+)\s*;|\3->(\w+)\s*=\s*\*?\5\s*;)\s*\n\}", re.M)
# placeholders: unkXX, padXX, fieldXX, and a kind plus its offset (ref10, ptrA8, bit6)
UNNAMED = re.compile(r"^(unk|pad|field|f|ref|ptr|obj|val|word|byte|bit|flag|sub)_?[0-9A-Fa-f]*$|^unk", re.I)


def snake(name):
    s = re.sub(r"(?<=[a-z0-9])([A-Z])", r"_\1", name)
    return re.sub(r"(?<=[A-Z])([A-Z][a-z])", r"_\1", s).lower()


def pass_accessors(asm, syms, texts):
    rows, skipped = [], []
    for p, t in texts.items():
        if p.suffix not in (".c", ".cpp"):
            continue
        for m in FUNC_DEF.finditer(t):
            fn, typ, _var, _pt, _pn, get, put = m.groups()
            field = get or put
            if get and m.group(4):
                continue
            # an Alchemy reflected field `_name` (Hungarian b/p prefix dropped, as in pass 5)
            # gives `ig_<class>_get_<name>`, the C-linkage form of ruling namefill3
            bare = re.sub(r"^_(?:[bp](?=[A-Z]))?", "", field) if field.startswith("_") else field
            new = f"{snake(typ)}_{'get' if get else 'set'}_{snake(bare[:1].lower() + bare[1:])}"
            if field.startswith("_") and (not typ.startswith("ig") or not re.match(r"[A-Za-z]", bare)):
                skipped.append((fn, new, f"field {typ}::{field} is not a named reflected field"))
                continue
            ev = f"whole body `{m.group(0).splitlines()[-2].strip()}` on {typ}::{field} ({p.relative_to(ROOT).as_posix()})"
            unit = asm.func.get(fn, ("?",))[0]
            if typ.startswith("Unk") or typ in ("void", "u8", "s8", "u16", "s16", "u32", "s32", "char"):
                skipped.append((fn, new, f"type {typ} has no real name"))
            elif UNNAMED.match(field):
                skipped.append((fn, new, f"field {field} has no real name"))
            elif unit in SKIP_UNITS:
                skipped.append((fn, new, f"in {unit} (named by hand)"))
            else:
                rows.append((fn, new, "function", ev))
    return rows, skipped


# ---------------------------------------------------------------- pass 4: forwarders (report)

def pass_forwards(asm, syms, texts):
    rows, skipped = [], []
    for name, (unit, path, _m) in asm.func.items():
        if not SPLAT_FUNC.match(name) or not unit.startswith("game/"):
            continue
        text = rd(path).split("endlabel", 1)[0]
        ins = [l.split("*/", 1)[1].strip() for l in text.splitlines()
               if l.strip().startswith("/*") and "*/" in l]
        ins = [re.sub(r"\s+", " ", i) for i in ins if i]
        body = [i for i in ins if not i.startswith("nop")]
        tgt = None
        if len(body) == 1 and body[0].startswith("j "):
            tgt, shape = body[0].split()[1], "`j`"
        elif len(body) == 6:
            # addiu $sp,-N / sd $ra / jal T / ld $ra / jr $ra / addiu $sp,N: no argument touched
            mn = sorted(i.split()[0] for i in body)
            if mn == ["addiu", "addiu", "jal", "jr", "ld", "sd"] and "jr $ra" in body and \
                    all(("$sp" in i) for i in body if i.split()[0] in ("addiu", "sd", "ld")) and \
                    all("$ra" in i for i in body if i.split()[0] in ("sd", "ld")):
                tgt = next(i for i in body if i.startswith("jal ")).split()[1]
                shape = "a frame around `jal`"
        if not tgt or tgt.startswith("."):
            continue
        ev = f"whole body {shape} to {tgt}, argument registers untouched"
        if SPLAT_FUNC.match(tgt):
            skipped.append((name, "", ev + " (target unnamed)"))
        else:
            rows.append((name, f"{tgt}_fwd?", "function", ev))
    return rows, skipped


# ---------------------------------------------------------------- pass 5: Alchemy accessors

CLASS_DECL = re.compile(r"^(?:class|struct)\s+(\w+)\s*(?::\s*public\s+(\w+))?[^;{]*\{", re.M)
FIELD_LINE = re.compile(r"^\s+((?:const\s+|unsigned\s+|signed\s+)*[A-Za-z_][\w<>:, ]*?)\s*([*&]*)\s*(_\w+)(\[[^\]]*\])?;"
                        r"\s*/\*\s*0x([0-9A-F]+)\b *(\w*)", re.M)
LOADS = {"lb": 1, "lbu": 1, "lh": 2, "lhu": 2, "lw": 4, "ld": 8, "lwc1": "f"}
STORES = {"sb": 1, "sh": 2, "sw": 4, "sd": 8, "swc1": "f"}
WIDTH = {"bool": 1, "char": 1, "unsigned char": 1, "signed char": 1, "short": 2,
         "unsigned short": 2, "int": 4, "unsigned int": 4, "long": 8, "unsigned long": 8, "float": "f"}
ENUM = re.compile(r"^(?:\w+::)?[A-Z][A-Z0-9_]+$")


def header_classes(texts):
    """{class: (base, {offset: (field, width, type)})} from the class bodies in include/alchemy/
    and the unit-local classes of src/alchemy/. A field's width is 1/2/4/8, "f" for a float, 4
    for a pointer, an igRef or an enum (an upper-case type); None for anything else (a struct,
    an array, a vector, a reference), which takes no accessor. Only reflected fields count (the
    offset comment names an igXMetaField): padding and a field a lane named by hand are no
    evidence."""
    out = {}
    for p, t in texts.items():
        rel = p.relative_to(ROOT).as_posix()
        if not (rel.startswith("include/alchemy/") or rel.startswith("src/alchemy/")):
            continue
        for m in CLASS_DECL.finditer(t):
            name, base = m.group(1), m.group(2)
            depth, i = 1, m.end()
            while depth and i < len(t):
                depth += {"{": 1, "}": -1}.get(t[i], 0)
                i += 1
            body = t[m.end():i - 1]
            fields = {}
            for f in FIELD_LINE.finditer(body):
                typ, ptr, fname, arr, off, meta = f.groups()
                typ = re.sub(r"\s+", " ", typ.strip())
                if re.match(r"_(pad|unk)", fname, re.I) or typ.startswith("static"):
                    continue
                if not re.match(r"^ig\w*MetaField$", meta):     # not reflected: a lane's name
                    continue
                if arr or ptr == "&":
                    w = None
                elif ptr or typ.startswith("igRef<") or typ == "igStringRef":
                    w = 4
                elif typ in WIDTH:
                    w = WIDTH[typ]
                elif ENUM.match(typ):
                    w = 4
                else:
                    w = None
                fields[int(off, 16)] = (fname, w, typ + ptr)
            if name not in out or (fields and not out[name][1]):
                out[name] = (base, fields)
    return out


def body_ins(path):
    text = rd(path).split("endlabel", 1)[0]
    ins = [l.split("*/", 1)[1].strip() for l in text.splitlines() if l.strip().startswith("/*") and "*/" in l]
    return [re.sub(r"\s+", " ", i) for i in ins if i and not i.startswith("nop")]


def accessor_shape(ins):
    """('get'|'set', offset, width) for a body that is `jr $ra` and one load into the return
    register or one store of the first argument, both on `this` ($a0); else None."""
    if len(ins) != 2 or "jr $ra" not in ins:
        return None
    op = ins[1] if ins[0] == "jr $ra" else ins[0]
    m = re.match(r"^(\w+) \$(\w+), (-?0x[0-9A-Fa-f]+|-?\d+)\(\$a0\)$", op)
    if not m:
        return None
    mn, reg, off = m.group(1), m.group(2), int(m.group(3), 0)
    if mn in LOADS and reg == ("f0" if LOADS[mn] == "f" else "v0"):
        return "get", off, LOADS[mn]
    if mn in STORES and reg == ("f12" if STORES[mn] == "f" else "a1"):
        return "set", off, STORES[mn]
    return None


def pass_alchemy_accessors(asm, syms, texts):
    """Pass 5: each virtual whose introducing class's body is a one-field accessor."""
    model = alchemy_model()
    hc = header_classes(texts)
    parent = {c["name"]: c.get("parent") for c in model["classes"]}
    for n, (b, _f) in hc.items():
        if b and not parent.get(n):
            parent[n] = b

    def chain(c):
        seen = []
        while c and c not in seen:
            seen.append(c)
            c = parent.get(c)
        return seen

    def field_at(cls, off):
        for c in chain(cls):
            f = hc.get(c, (None, {}))[1].get(off)
            if f:
                return c, f
        return None, None

    groups, by_addr = slot_groups(model, syms)
    rows, skipped = [], []
    shape_of = {}
    for name, (unit, path, _m) in asm.func.items():
        if VFUNC.match(name):
            shape_of[name] = accessor_shape(body_ins(path))
    stats = defaultdict(int)
    stats["vfunc bodies"] = len(shape_of)
    stats["accessor bodies"] = sum(1 for s in shape_of.values() if s)
    in_model = set()
    old_new = defaultdict(set)
    for root, mem in groups.items():
        off = 8 + 4 * root[1]
        vfs = []                        # (vfunc name, class, match)
        for vt, i, f in mem:
            for n in by_addr.get(f, []):
                m = VFUNC.match(n)
                if m and n not in [v[0] for v in vfs]:
                    vfs.append((n, m.group(3)[:int(m.group(2))], m))
                    in_model.add(n)
        acc = {}                        # vfunc -> (proposed name or None, evidence or reason)
        for n, cls, m in vfs:
            sh = shape_of.get(n)
            if not sh:
                continue
            kind, foff, width = sh
            owner, f = field_at(cls, foff)
            if not f:
                acc[n] = (None, f"{kind} at 0x{foff:X} of {cls}: no named field there in {cls} or its bases")
                continue
            fname, fw, ftyp = f
            if fw != width:
                acc[n] = (None, f"{kind} of width {width} at 0x{foff:X} but {owner}::{fname} is {ftyp}")
                continue
            sig = m.group(3)[int(m.group(2)):]
            if kind == "get" and sig not in ("Fv", "CFv"):
                acc[n] = (None, f"getter shape but signature {sig} takes arguments")
                continue
            if kind == "set" and sig in ("Fv", "CFv"):
                acc[n] = (None, "setter shape but the signature takes no argument")
                continue
            stem = fname[1:]
            # A Hungarian prefix the field carries for its type (`_bBlendingEnabled` bool,
            # `_pVertexArray` pointer) is no part of the accessor's name.
            if re.match(r"^[bp][A-Z]", stem) and (stem[0] == "b") == (ftyp == "bool"):
                stem = stem[1:]
            acc[n] = (kind + stem[0].upper() + stem[1:],
                      f"whole body `{' ; '.join(body_ins(asm.func[n][1]))}` {kind}s {owner}::{fname} ({ftyp}, 0x{foff:X})")
        if not acc:
            continue
        stats["virtuals with an accessor body"] += 1
        classes = {cls for _n, cls, _m in vfs}
        tops = [c for c in classes if all(c in chain(d) for d in classes)]
        top_vf = [n for n, cls, _m in vfs if tops and cls == tops[0]]
        names = {v[0] for v in acc.values() if v[0]}
        why = None
        pure_base = None
        if not tops:
            # The base declares the slot pure (no function): accept when every function of
            # the virtual is an accessor of the same field name, in two classes or more.
            addrs = {f for _vt, _i, f in mem}
            all_acc = all(any(n in acc and acc[n][0] for n in by_addr.get(f, [])) for f in addrs)
            common = set.intersection(*(set(chain(c)[1:]) for c in classes))
            if all_acc and len(names) == 1 and len(classes) >= 2 and common:
                pure_base = sorted(common, key=lambda c: -len(chain(c)))[0]
                top_vf = [sorted(acc)[0]]
            else:
                why = f"slot 0x{off:X}: none of {sorted(classes)} is a base of the others"
        if why or pure_base:
            pass
        elif len(top_vf) != 1 or top_vf[0] not in acc or not acc[top_vf[0]][0]:
            why = (f"slot 0x{off:X}: introduced by {tops[0]}, whose body is no accessor"
                   + (f" ({acc[top_vf[0]][1]})" if len(top_vf) == 1 and top_vf[0] in acc else ""))
        elif len(names) != 1 or any(not v[0] for v in acc.values()):
            why = f"slot 0x{off:X}: overrides disagree: " + "; ".join(
                f"{k}: {v[0] or v[1]}" for k, v in sorted(acc.items()))
        if why:
            for n in sorted(acc):
                skipped.append((n, acc[n][0] or "", why))
            continue
        member = names.pop()
        ev0 = acc[top_vf[0]][1]
        if pure_base:
            ev0 = (f"slot 0x{off:X} pure in {pure_base}; all {len(classes)} overrides are the same accessor"
                   f" (as {top_vf[0]}: {ev0})")
        for n, cls, m in vfs:
            new = f"{member}__{m.group(2)}{m.group(3)}"
            if int(m.group(1), 16) != off:
                skipped.append((n, new, f"vfunc offset 0x{m.group(1)} is not the slot 0x{off:X}"))
                continue
            if n not in asm.func:
                skipped.append((n, new, "no asm file"))
                continue
            if asm.func[n][0] in SKIP_UNITS:
                skipped.append((n, new, f"in {asm.func[n][0]} (named by hand)"))
                continue
            ev = ev0 if n == top_vf[0] or pure_base else f"overrides {top_vf[0]} (slot 0x{off:X}): {ev0}"
            if asm.func[n][2]:
                ev += "; C++ body"
            old_new[n].add(new)
            rows.append((n, new, "function", ev))
    for n, sh in shape_of.items():
        if sh and n not in in_model:
            skipped.append((n, "", "not in a vtable of tools/alchemy_meta.py's model"))
    dup = {o for o, s in old_new.items() if len(s) > 1}
    for r in [r for r in rows if r[0] in dup]:
        rows.remove(r)
        skipped.append((r[0], r[1], "one function in two slots with different names"))
    seen = set()
    rows = [r for r in rows if not (r[0] in seen or seen.add(r[0]))]
    stats["rows"] = len(rows)
    print("    alchemy accessors: " + ", ".join(f"{k} {v}" for k, v in stats.items()))
    return rows, skipped


# ---------------------------------------------------------------- driver

# ---------------------------------------------------------------- pass 6: assert/error strings

NAMES_METHOD = re.compile(r"^(ig\w+)::(~?[A-Za-z_]\w*)\b")


def data_strings():
    """dlabel -> the string it starts with (asm/data `.asciz`)."""
    out = {}
    for p in sorted((ROOT / "asm").rglob("*.s")):
        if p.relative_to(ROOT / "asm").parts[0] not in ("data", "lib"):
            continue
        cur = None
        for line in rd(p).splitlines():
            s = line.strip()
            if s.startswith("dlabel "):
                cur = s.split()[1]
            elif cur and ".asci" in s:
                m = re.search(r'\.asci[iz]\s+"((?:[^"\\]|\\.)*)"', s)
                if m:
                    out[cur] = m.group(1)
                cur = None
            elif s and not s.startswith(".align"):
                cur = None
    return out


def pass_strings(asm, syms, texts):
    """A function named `func_X` or `vfuncXX__<class>` whose own strings name exactly one
    `Class::method`, the string used by no other function and the method not yet a symbol."""
    rows, skipped = [], []
    strings = data_strings()
    named = defaultdict(set)              # function -> {(class, method)}
    labels = defaultdict(set)
    for lab, s in strings.items():
        m = NAMES_METHOD.match(s)
        if not m:
            continue
        users = {r for r, k in asm.refs.get(lab, ()) if k == "code"}
        for u in users:
            named[u].add((m.group(1), m.group(2)))
            labels[u].add((lab, len(users)))
    have = set(syms)
    for fn in sorted(named):
        pairs = named[fn]
        v = VFUNC.match(fn)
        if not (SPLAT_FUNC.match(fn) or v):
            continue
        unit = asm.func.get(fn, ("?",))[0]
        cls, meth = next(iter(pairs))
        if len(pairs) > 1:
            skipped.append((fn, "", f"its strings name {len(pairs)} methods: {sorted(pairs)}"))
            continue
        shared = sorted(lab for lab, n in labels[fn] if n > 1)
        if shared:
            skipped.append((fn, "", f"{cls}::{meth}'s string {shared[0]} is used by other functions too"))
            continue
        if meth.startswith("~") or meth == cls:
            skipped.append((fn, "", f"{cls}::{meth} is a constructor or destructor"))
            continue
        if any(s.startswith(f"{meth}__{len(cls)}{cls}") for s in have):
            skipped.append((fn, "", f"{cls}::{meth} is already a symbol (an inlined copy?)"))
            continue
        labs = sorted(lab for lab, _ in labels[fn])
        ev = f"its string {', '.join(labs)} names {cls}::{meth} (\"{strings[labs[0]][:70]}\")"
        if v:
            n = int(v.group(2))
            if v.group(3)[:n] != cls:
                skipped.append((fn, "", f"its string names {cls}::{meth}, another class"))
                continue
            new = f"{meth}__{n}{v.group(3)}"
        else:
            if unit.startswith("game/"):
                skipped.append((fn, "", f"{cls}::{meth} named from game code (in {unit})"))
                continue
            new = f"{snake(cls)}_{snake(meth)}"
        if unit in SKIP_UNITS:
            skipped.append((fn, new, f"in {unit} (named by hand)"))
            continue
        rows.append((fn, new, "function", ev))
    rows += sibling_slots(rows, asm, syms, skipped)
    return rows, skipped


# ---------------------------------------------------------------- pass 7: empty handlers

PLACEHOLDER_OP = re.compile(r"^script_op_([0-9A-F]{6})_(\d+)$")
ASM_INSN = re.compile(r"^\s*/\* [0-9A-F]+ [0-9A-F]{8} [0-9A-F]{8} \*/\s+([a-z0-9.]+)\s*(.*)$")
SCRIPT_ARG = re.compile(r"%lo\((?:g_script_subop|g_script_data|D_0048FDA[0-9A-F]|D_0048FDB[0-9A-F])\)")
POS_MEM = re.compile(r"%lo\(g_script_pos\)\((\$\w+)\)")


def asm_body(path):
    """The (mnemonic, operands) of a function up to its endlabel."""
    out = []
    for line in rd(path).split("endlabel", 1)[0].splitlines():
        m = ASM_INSN.match(line)
        if m:
            out.append((m.group(1), re.sub(r"\s+", "", m.group(2))))
    return out


def empty_shape(ins):
    """(return value, operand bytes skipped) when the body only moves g_script_pos forward by
    a constant and returns, else (None, reason). The return value is the constant in $v0 at
    `jr $ra` ('unset' when $v0 is not written)."""
    regs, skip, done = {}, 0, False
    for mn, ops in ins:
        a = ops.split(",")
        if mn == "nop":
            if done == "slot":
                done = True                   # a nop in the delay slot
            continue
        if done is True:
            return None, f"code after the return: {mn} {ops}"
        if mn == "jr" and ops == "$ra" and not done:
            done = "slot"
            continue
        m = POS_MEM.fullmatch(a[1]) if len(a) == 2 else None
        if mn == "lui" and len(a) == 2 and a[1] == "%hi(g_script_pos)":
            regs[a[0]] = ("hi",)
        elif mn == "lw" and m and regs.get(m.group(1)) == ("hi",):
            regs[a[0]] = ("pos", 0)
        elif mn in ("addiu", "daddiu", "ori") and len(a) == 3 and a[0] != "$zero":
            try:
                n = int(a[2], 0)
            except ValueError:
                return None, f"{mn} {ops}"
            if a[1] == "$zero":
                regs[a[0]] = ("k", n)
            elif mn != "ori" and regs.get(a[1], ("",))[0] == "pos":
                regs[a[0]] = ("pos", regs[a[1]][1] + n)
            else:
                return None, f"{mn} {ops}"
        elif mn in ("addu", "daddu", "or") and len(a) == 3 and a[0] != "$zero" and a[2] == "$zero":
            v = ("k", 0) if a[1] == "$zero" else regs.get(a[1])
            if v is None:
                return None, f"{mn} {ops}"
            regs[a[0]] = v
        elif mn == "sw" and m and regs.get(m.group(1)) == ("hi",) and regs.get(a[0], ("",))[0] == "pos":
            skip = regs[a[0]][1]
        else:
            return None, f"{mn} {ops}"
        if done == "slot":
            done = True
    if not done:
        return None, "no jr $ra"
    if skip < 0:
        return None, f"moves g_script_pos back {-skip} bytes"
    v0 = regs.get("$v0", ("unset",))
    if v0[0] in ("pos", "hi"):
        return None, "returns an address or g_script_pos"
    return ("unset" if v0[0] == "unset" else v0[1]), skip


def dispatch_tables(asm):
    """{code table: dispatchers}: tables of code pointers whose address a game function takes
    (%lo) while it reads the script's argument bytes (g_script_subop, g_script_data,
    D_0048FDAx) and makes an indirect call or jump."""
    code = {t for t, w in asm.tables.items()
            if w and any(w) and all(x is None or x in asm.func for x in w)}
    out = defaultdict(set)
    for name, (unit, path, _m) in asm.func.items():
        if not unit.startswith("game/"):
            continue
        text = rd(path)
        if not SCRIPT_ARG.search(text) or ("jalr" not in text and not re.search(r"\bjr\s+\$(?!ra)", text)):
            continue
        for t in {m.group(1) for m in re.finditer(r"%lo\((\w+)\)", text)} & code:
            out[t].add(name)
    return out


def pass_nops(asm, syms, texts):
    rows, skipped = [], []
    tables = dispatch_tables(asm)
    entry = defaultdict(list)                 # function -> [(table, index)]
    for t, words in asm.tables.items():
        if t in tables:
            for i, w in enumerate(words):
                if w:
                    entry[w].append((t, i))
    for name, ents in sorted(entry.items()):
        m = PLACEHOLDER_OP.match(name)
        if not (m or SPLAT_FUNC.match(name)) or name not in asm.func:
            continue
        unit, path, _m = asm.func[name]
        ret, skip = empty_shape(asm_body(path))
        if ret is None:
            continue                          # not empty: nothing to name here
        refs = asm.refs.get(name, [])
        tbl, idx = ents[0]
        addr = asm.table_addr.get(tbl)
        if m:
            new = f"script_op_nop_{m.group(1)}_{m.group(2)}"
        else:
            new = f"script_op_nop_{addr:06X}_{idx}" if addr is not None else ""
        what = (f"returns {ret}" if ret != "unset" else "returns without setting $v0") + \
            (f" after moving g_script_pos past {skip} operand byte{'s' if skip != 1 else ''}" if skip
             else ", g_script_pos untouched (skips no operand bytes)")
        ev = (f"whole body (asm) {what}; entry {idx} of {tbl}, called by "
              f"{', '.join(sorted(tables[tbl]))} (ruling read18)")
        if len(refs) != 1 or len(ents) != 1:
            skipped.append((name, new, f"{len(refs)} references: " + ", ".join(sorted({r[0] for r in refs}))[:200]))
        elif m and addr is not None and (int(m.group(1), 16) != addr or int(m.group(2)) != idx):
            skipped.append((name, new, f"name disagrees with its entry {tbl}[{idx}]"))
        elif unit in SKIP_UNITS:
            skipped.append((name, new, f"in {unit} (named by hand)"))
        else:
            rows.append((name, new, "function", ev))
    return rows, skipped


# ---------------------------------------------------------------- --report: placeholders left

PLACEHOLDER = re.compile(r"^(?:func_[0-9A-F]{8}|script_op_[0-9A-F]{6}_\d+|vfunc[0-9A-F]+(?:__.*)?)$")


def report(asm, out_path):
    """Per game unit: the functions still under placeholder names (func_, script_op_<table>_<n>,
    vfuncXX) with address, size and state (C, guarded, asm)."""
    import fnindex
    import guarded
    import namepack
    fns = namepack.all_functions()
    size = {n: 4 * len(asm_body(asm.func[n][1])) if n in asm.func else v[2] for n, v in fns.items()}
    lines, summary = [], []
    for unit, _, is_c in sorted(fnindex.units()):
        names = [n for n, v in fns.items() if v[0] == unit]
        if not unit.startswith("game/") or not names:
            continue
        src_rel = f"src/{unit}.c"
        linked = guarded.asm_linked(unit, src_rel) if is_c else {}
        guards = guarded.guarded(unit, src_rel) if is_c else set()
        left = []
        for n in names:
            if PLACEHOLDER.match(n):
                state = "guarded" if n in guards else "asm" if (not is_c or n in linked) else "C"
                left.append((fns[n][1], size[n], state, n))
        summary.append((unit, len(names), len(left), sum(x[1] for x in left), sum(size[n] for n in names)))
        if left:
            lines.append(f"\n## {unit}: {len(left)} of {len(names)} functions under placeholder names "
                         f"({summary[-1][3]} of {summary[-1][4]} bytes)")
            lines += [f"  0x{v:06X}  {s:6d}  {st:7s}  {n}" for v, s, st, n in sorted(left)]
    nf, nl, bl = (sum(s[i] for s in summary) for i in (1, 2, 3))
    head = [f"# Placeholder names left in the game units: {nl} of {nf} functions, {bl} bytes", "",
            "unit, functions, placeholders, placeholder bytes, unit bytes (most bytes left first):"]
    head += [f"  {u}  {a}  {b}  {c}  {d}" for u, a, b, c, d in sorted(summary, key=lambda s: -s[3]) if b]
    out_path.parent.mkdir(parents=True, exist_ok=True)
    with open(out_path, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(head + lines) + "\n")
    print("\n".join(head[:13]))
    print(f"  ... -> {out_path.relative_to(ROOT) if out_path.is_relative_to(ROOT) else out_path}")


def sibling_slots(rows, asm, syms, skipped):
    """Pass 6's virtual rows carried to the other `vfuncXX__<class>` functions of the same
    virtual (pass 1's slot groups): a C++ override keeps its member name. A sibling in more than
    one virtual, or a virtual whose rows disagree, is left out."""
    groups, by_addr = slot_groups(alchemy_model(), syms)
    group_of = defaultdict(set)                  # function address -> roots
    for root, mem in groups.items():
        for _vt, _i, f in mem:
            group_of[f].add(root)
    named = {r[0]: r for r in rows if VFUNC.match(r[0])}
    out, seen = [], set(r[0] for r in rows)
    for root, mem in sorted(groups.items()):
        off = 8 + 4 * root[1]
        vfs = []
        for _vt, _i, f in mem:
            for n in by_addr.get(f, []):
                m = VFUNC.match(n)
                if m and int(m.group(1), 16) == off and n not in [v[0] for v in vfs]:
                    vfs.append((n, m, f))
        src = [named[n] for n, _m, _f in vfs if n in named]
        if not src:
            continue
        meths = {VFUNC.match(r[0]) and r[1].split("__")[0] for r in src}
        if len(meths) != 1:
            for n, _m, _f in vfs:
                skipped.append((n, "", f"slot 0x{off:X}: string rows disagree {sorted(meths)}"))
            continue
        meth = meths.pop()
        names = " and ".join(sorted(f"{VFUNC.match(r[0]).group(3)[:int(VFUNC.match(r[0]).group(2))]}::{meth}"
                                    for r in src))
        for n, m, f in vfs:
            if n in seen:
                continue
            new = f"{meth}__{m.group(2)}{m.group(3)}"
            if len(group_of[f]) > 1:
                skipped.append((n, new, f"in {len(group_of[f])} virtuals"))
            elif n in asm.func and asm.func[n][0] in SKIP_UNITS:
                skipped.append((n, new, f"in {asm.func[n][0]} (named by hand)"))
            else:
                seen.add(n)
                out.append((n, new, "function", f"same virtual (slot 0x{off:X}) as {names}, named by its string"))
    return out


def collide(rows, syms, texts, done_old, done_new):
    words = set()
    for p, t in texts.items():
        words.update(rename.code_words(t))
    others = rename.other_symbol_names()
    seen = defaultdict(list)
    for r in rows:
        seen[r[1]].append(r[0])
    keep, skipped = [], []
    for r in rows:
        old, new = r[0], r[1]
        if old in done_old:
            skipped.append((old, new, "already has a row in config/renames.tsv"))
        elif new in done_new or new in syms or new in others or new in words:
            skipped.append((old, new, "new name already exists"))
        elif len(seen[new]) > 1:
            skipped.append((old, new, "new name proposed twice: " + ", ".join(seen[new])))
        else:
            keep.append(r)
    return keep, skipped


def write_tsv(path, rows):
    path.parent.mkdir(parents=True, exist_ok=True)
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        for r in rows:
            if len(r) == 4:
                f.write(f"{r[0]}\t{r[1]}\t{r[2]}\t{LANE}\t{r[3]}\n")
            else:
                f.write("\t".join(r) + "\n")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--pass", dest="passes", type=int, action="append", choices=sorted(PASSES))
    ap.add_argument("--out", help="proposal file (one pass only); default build/namefill/PASS.tsv")
    ap.add_argument("--sample", type=int, default=0, help="print K random proposals (seed 1)")
    ap.add_argument("--write", action="store_true", help="append the pass's rows to config/renames.tsv")
    ap.add_argument("--verbose", action="store_true", help="pass 1: print each named slot")
    ap.add_argument("--report", nargs="?", const=str(OUT / "placeholders.txt"), metavar="FILE",
                    help="list each game unit's functions still under placeholder names and stop")
    a = ap.parse_args()
    if a.report:
        report(Asm(), Path(a.report))
        return
    passes = a.passes or sorted(PASSES)
    if a.write and (len(passes) != 1 or passes[0] == 4):
        ap.error("--write takes exactly one pass other than 4")
    syms = rename.symbols()
    texts = src_text()
    asm = Asm()
    done_old, done_new = existing_rows()
    fns = {1: pass_slots, 2: pass_ops, 3: pass_accessors, 4: pass_forwards, 5: pass_alchemy_accessors,
           6: pass_strings, 7: pass_nops}
    for n in passes:
        rows, skipped = fns[n](asm, syms, texts, a.verbose) if n == 1 else fns[n](asm, syms, texts)
        rows, more = collide(rows, syms, texts, done_old, done_new) if n != 4 else (rows, [])
        skipped += more
        rows.sort()
        out = Path(a.out) if a.out and len(passes) == 1 else OUT / f"{PASSES[n]}.tsv"
        write_tsv(out, rows)
        write_tsv(out.with_suffix(".skipped.tsv"), sorted(skipped))
        why = defaultdict(int)
        for s in skipped:
            why[re.sub(r"0x[0-9A-F]+|\d+|\{.*|\[.*|:.*", "#", s[2])] += 1
        print(f"pass {n} ({PASSES[n]}): {len(rows)} rows -> {out.relative_to(ROOT) if out.is_relative_to(ROOT) else out}; "
              f"{len(skipped)} skipped")
        for k, v in sorted(why.items(), key=lambda kv: -kv[1])[:8]:
            print(f"    skipped {v:5d}  {k}")
        if a.sample:
            for r in random.Random(1).sample(rows, min(a.sample, len(rows))):
                print("  " + "\t".join((r[0], r[1], r[3])))
        if a.write:
            with open(rename.TSV, "a", encoding="utf-8", newline="\n") as f:
                f.write(f"# {LANE}, {datetime.date.today().isoformat()} (tools/namefill.py pass {n}, {PASSES[n]})\n")
                for r in rows:
                    f.write(f"{r[0]}\t{r[1]}\t{r[2]}\t{LANE}\t{r[3]}\n")
            print(f"appended {len(rows)} rows to config/renames.tsv")


if __name__ == "__main__":
    main()
