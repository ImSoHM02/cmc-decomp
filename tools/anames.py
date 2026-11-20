#!/usr/bin/env python3
"""Alchemy readability: where the names are, the meta boilerplate comments, and progress.

    python tools/anames.py --survey [FILE]
    python tools/anames.py --comments [--dry-run] [--sample K] [UNIT ...]
    python tools/anames.py --report [FILE]

--survey classifies every Alchemy function still under a placeholder name (func_X, vfuncXX) by
the evidence that exists for it, one function in several classes when it has several:
  slot          a vfuncXX__<class>: the class is known from the symbol;
  slot-named    ... and another function of the same virtual (tools/namefill.py's slot groups)
                has a real member name (pass 1 names those that are asm-only);
  caller1       exactly one reference in the image, from code (the only caller);
  caller1-named ... and that caller has a real name;
  vtable-only   referenced only from data (a vtable or a function table);
  empty         `jr $ra` alone; const: `jr $ra` and one constant into $v0/$f0;
  accessor      one load or store on `this` (namefill pass 5's shape);
  thunk         at most four instructions ending in a tail jump to another function;
  ctor-dtor     takes the address of a `__vt__X` (stores a vtable: constructor or destructor);
  meta          calls the meta system's register/create entry points (0x15E780, 0x15E830,
                0x15D620) or reads a class's `_Meta`;
  strings       references a string (`.asciz` data label);
  twin-named    its instructions and relocations equal a named function's (an out-of-line
                copy of a named inline, or a template twin).
The counts go to stdout and the per-function lines to FILE (default build/anames/survey.txt).

--comments inserts aread2's one-line role comments above the meta boilerplate members of the
Alchemy units (instantiateVtable, registerClass, arkRegister, getClassMeta, getStaticMeta,
getMeta, instantiateFromPool, arkRegisterFields), in aread2's wording (its
`build/aread2/addcomments.py`), only where the line above the definition is not already a
comment. alchemy_1027D0 (aread4) is left out. --dry-run prints the count per unit and writes
nothing; --sample K prints K random comments with the head line they go above (seed 1).

--field-types (anames2) rewrites the arkRegisterFields comments of --comments' wording so that each
field has its value type; --element-meta (anames2) writes getElementMeta rows for list slot 0x58
to build/anames/element-meta.tsv. docs/building.md "Renaming symbols" has both.

--report writes, per Alchemy unit and per class, the share of functions with a real name
(symbols in asm/) and the share of source function heads with a comment above them (C bodies
and INCLUDE_ASM lines in src/alchemy/), to FILE (default build/anames/report.txt).
"""
import argparse
import datetime
import hashlib
import random
import re
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import namefill  # noqa: E402
import rename  # noqa: E402

OUT = ROOT / "build" / "anames"
LANE = "anames1"
SKIP_COMMENT_UNITS = {"alchemy_1027D0"}
PLACEHOLDER = re.compile(r"^(?:func_[0-9A-F]{8}|vfunc[0-9A-F]+(?:__.*)?)$")
META_CALLS = {"func_0015E780", "func_0015E830", "func_0015D620"}


_GLABEL = re.compile(r'^glabel\s+"?([^"\s]+)"?', re.M)


def alchemy_functions(asm):
    """{symbol: (unit, path, matched)}; a template member's file is named func_ADDR, so the
    symbol comes from the file's glabel line."""
    out = {}
    for n, v in asm.func.items():
        if v[0].startswith("alchemy/"):
            m = _GLABEL.search(namefill.rd(v[1])[:400])
            out[m.group(1) if m else n] = v + (n,)
    return out


def class_of(name):
    """The class of a mangled member name `method__<len><class>...`, else None."""
    m = re.match(r"^.+?__(\d+)(\S+)", name)
    if not m:
        return None
    c = m.group(2)[:int(m.group(1))]
    return c if len(c) == int(m.group(1)) and re.match(r"^\w+$", c) else None


def body_key(path):
    """Instructions with relocation names kept and addresses/labels dropped."""
    out = []
    for mn, ops in namefill.asm_body(path):
        ops = re.sub(r"\.L[0-9A-F]+", "L", ops)
        out.append(mn + " " + ops)
    return hashlib.sha1("\n".join(out).encode()).hexdigest(), len(out)


def string_labels():
    out = set()
    for p in (ROOT / "asm" / "data").rglob("*.s"):
        label = None
        for line in namefill.rd(p).splitlines():
            s = line.strip()
            if s.startswith("dlabel "):
                label = s.split()[1]
                continue
            if label and ".asciz" in s:
                out.add(label)
                label = None
            elif label and s.startswith("/*"):
                label = None
    return out


def survey(asm, out_path):
    fns = alchemy_functions(asm)
    syms = rename.symbols()
    strings = string_labels()
    # code references made by each function
    made = defaultdict(set)
    for target, refs in asm.refs.items():
        for who, kind in refs:
            if kind == "code":
                made[who].add(target)
    # twins: body key -> named functions
    keys = {n: body_key(v[1]) for n, v in fns.items()}
    named_by_key = defaultdict(list)
    for n, k in keys.items():
        if not PLACEHOLDER.match(n):
            named_by_key[k[0]].append(n)
    # slot groups
    try:
        model = namefill.alchemy_model()
        groups, by_addr = namefill.slot_groups(model, syms)
        addr_group = {}
        for root, members in groups.items():
            for _, _, f in members:
                addr_group.setdefault(f, root)
    except Exception as e:  # the model is optional for the survey
        print("slot groups unavailable:", e)
        groups, by_addr, addr_group = {}, {}, {}

    def group_named(n):
        a = syms.get(n)
        root = addr_group.get(a)
        if root is None:
            return None
        for _, _, f in groups[root]:
            for s in by_addr.get(f, []):
                if not s.startswith("vfunc") and not s.startswith("func_"):
                    return s
        return None

    counts = defaultdict(int)
    lines = []
    placeholders = sorted(n for n in fns if PLACEHOLDER.match(n))
    for n in placeholders:
        unit, path, _, stem = fns[n]
        ins = namefill.body_ins(path)
        ev = []
        if n.startswith("vfunc"):
            ev.append("slot")
            g = group_named(n)
            if g:
                ev.append("slot-named:" + g)
        refs = asm.refs.get(stem, [])
        code = [r for r, k in refs if k == "code"]
        data = [r for r, k in refs if k == "data"]
        if len(refs) == 1 and code:
            ev.append("caller1")
            if not PLACEHOLDER.match(code[0]):
                ev.append("caller1-named:" + code[0])
        if refs and not code:
            ev.append("vtable-only")
        if ins == ["jr $ra"]:
            ev.append("empty")
        elif len(ins) == 2 and "jr $ra" in ins and re.search(r"\$(v0|f0), ", [i for i in ins if i != "jr $ra"][0]) \
                and not re.search(r"\(\$", [i for i in ins if i != "jr $ra"][0]):
            ev.append("const")
        if namefill.accessor_shape(ins):
            ev.append("accessor")
        if 0 < len(ins) <= 4 and re.match(r"^j \w", ins[-1] if not ins[-1].startswith("jr") else "") \
                or (len(ins) >= 2 and len(ins) <= 4 and re.match(r"^j [A-Za-z_]", ins[-2])):
            ev.append("thunk")
        targets = made.get(stem, set())
        if any(t.startswith("__vt__") for t in targets):
            ev.append("ctor-dtor")
        if targets & META_CALLS or any(t.startswith("_Meta__") for t in targets):
            ev.append("meta")
        if targets & strings:
            ev.append("strings")
        twins = [t for t in named_by_key.get(keys[n][0], []) if t != n]
        if twins and keys[n][1] > 2:
            ev.append("twin-named:" + twins[0])
        if not ev:
            ev.append("none")
        for e in ev:
            counts[e.split(":")[0]] += 1
        counts["(all)"] += 0
        lines.append(f"{unit}\t{n}\t{len(ins)}\t" + " ".join(ev))
    out_path.parent.mkdir(parents=True, exist_ok=True)
    head = [f"# Alchemy placeholder functions: {len(placeholders)} of {len(fns)}", "",
            "evidence class, functions (a function can be in several):"]
    head += [f"  {k:14s} {v}" for k, v in sorted(counts.items(), key=lambda kv: -kv[1]) if k != "(all)"]
    with open(out_path, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(head + ["", "unit\tfunction\tinstructions\tevidence"] + lines) + "\n")
    print("\n".join(head))
    print(f"  ... -> {out_path}")


# ---------------------------------------------------------------- names: C-linkage meta boilerplate

def mangled_class(sym, method):
    m = re.match(r"^%s__(\d+)(\w+)Fv$" % method, sym)
    if m and len(m.group(2)) >= int(m.group(1)):
        c = m.group(2)[:int(m.group(1))]
        if m.group(2) == c:
            return c
    return None


def meta_names(asm):
    """Rows for C-linkage Alchemy functions whose whole body is one of two meta boilerplate shapes:
    registerClass (`lui/addiu $a0, X::arkRegister` around `j 0x15E780`) and instantiateFromPool
    (call X's registerClass, then `0x15D620(_Meta__X, pool)` with the pool from $a0). The class
    comes from the relocations; the name is `ig_<class>_register_class` /
    `ig_<class>_instantiate_from_pool` (ruling namefill3, C linkage)."""
    fns = alchemy_functions(asm)
    reg = {}                        # function -> class it registers
    rows, skipped = [], []
    bodies = {n: namefill.asm_body(v[1]) for n, v in fns.items() if n.startswith("func_")}
    for n, b in bodies.items():
        b = [x for x in b if x[0] != "nop"]
        if [x[0] for x in b] == ["lui", "j", "addiu"] and b[1][1] == "func_0015E780":
            m1 = re.match(r"^\$a0,%hi\((\w+)\)$", b[0][1])
            m2 = re.match(r"^\$a0,\$a0,%lo\((\w+)\)$", b[2][1])
            if m1 and m2 and m1.group(1) == m2.group(1):
                c = mangled_class(m1.group(1), "arkRegister")
                if c:
                    reg[n] = c
                    rows.append((n, "%s_register_class" % namefill.snake(c), "function",
                                 "whole body: j 0x15E780 (register a class) with $a0 = %s" % m1.group(1)))
                else:
                    skipped.append((n, "", "registerClass shape, arkRegister not named: " + m1.group(1)))
    # arkRegister: a func_X that a named `registerClass__<n>XFv` hands to 0x15E780, whose own body
    # calls 0x15E830 (create the meta object) on &_Meta__X
    for r, v in fns.items():
        c = mangled_class(r, "registerClass")
        if not c:
            continue
        b = [x for x in namefill.asm_body(v[1]) if x[0] != "nop"]
        if [x[0] for x in b] != ["lui", "j", "addiu"] or b[1][1] != "func_0015E780":
            continue
        m1 = re.match(r"^\$a0,%hi\((func_[0-9A-F]{8})\)$", b[0][1])
        if not m1 or m1.group(1) not in bodies:
            continue
        f = m1.group(1)
        fb = bodies[f]
        metas = set(re.findall(r"%(?:hi|lo)\((_Meta__\w+)\)", " ".join(x[1] for x in fb)))
        if ("jal", "func_0015E830") in fb and "_Meta__%d%s" % (len(c), c) in metas:
            rows.append((f, "%s_ark_register" % namefill.snake(c), "function",
                         "%s hands it to 0x15E780; its body calls 0x15E830 (create the meta object) on "
                         "&_Meta__%d%s" % (r, len(c), c)))
        else:
            skipped.append((f, "", "registered by %s but no 0x15E830 call on _Meta__%d%s" % (r, len(c), c)))
    for n, b in bodies.items():
        b = [x for x in b if x[0] != "nop"]
        jals = [x[1] for x in b if x[0] == "jal"]
        if len(jals) != 2 or jals[1] != "func_0015D620" or len(b) > 14:
            continue
        c = reg.get(jals[0]) or mangled_class(jals[0], "registerClass")
        metas = set(re.findall(r"%lo\((_Meta__\w+)\)", " ".join(x[1] for x in b)))
        pool_kept = any(x[0] == "daddu" and re.match(r"^\$s0,\$a0,\$zero$", x[1]) for x in b) and \
            any(x[0] == "daddu" and x[1] == "$a1,$s0,$zero" for x in b)
        if not c:
            skipped.append((n, "", "instantiateFromPool shape, registerClass not known: " + jals[0]))
            continue
        if metas != {"_Meta__%d%s" % (len(c), c)} or not pool_kept:
            skipped.append((n, "", "instantiateFromPool shape, but meta %s / pool %s" % (metas, pool_kept)))
            continue
        rows.append((n, "%s_instantiate_from_pool" % namefill.snake(c), "function",
                     "whole body: %s (register %s), then 0x15D620(_Meta__%d%s, pool) (make an instance in "
                     "the pool)" % (jals[0], c, len(c), c)))
    return rows, skipped


def names(sample, write):
    asm = namefill.Asm()
    syms = rename.symbols()
    texts = namefill.src_text()
    done_old, done_new = namefill.existing_rows()
    rows, skipped = meta_names(asm)
    rows, more = namefill.collide(rows, syms, texts, done_old, done_new)
    skipped += more
    rows.sort()
    namefill.LANE = LANE
    namefill.write_tsv(OUT / "meta-names.tsv", rows)
    namefill.write_tsv(OUT / "meta-names.skipped.tsv", sorted(skipped))
    print(f"meta names: {len(rows)} rows -> build/anames/meta-names.tsv; {len(skipped)} skipped")
    for s in sorted(skipped):
        print("  skipped", "\t".join(s))
    if sample:
        for r in random.Random(1).sample(rows, min(sample, len(rows))):
            print("  " + "\t".join((r[0], r[1], r[3])))
    if write:
        with open(rename.TSV, "a", encoding="utf-8", newline="\n") as f:
            f.write(f"# {LANE}, {datetime.date.today().isoformat()} (tools/anames.py --names, C-linkage meta "
                    f"boilerplate)\n")
            for r in rows:
                f.write(f"{r[0]}\t{r[1]}\t{r[2]}\t{LANE}\t{r[3]}\n")
        print(f"appended {len(rows)} rows to config/renames.tsv")


# ---------------------------------------------------------------- meta boilerplate comments

HEAD = re.compile(r"^[A-Za-z_][\w<>\* ]*?\b(\w+)::(\w+)\(")


def _plain(text):
    return re.sub(r"\s+", " ", text)


_PARENTS = {}


def model_parent(cls):
    """The parent class of tools/alchemy_meta.py's model (read from the image's type data)."""
    if not _PARENTS:
        for c in namefill.alchemy_model()["classes"]:
            _PARENTS[c["name"]] = c.get("parent") or ""
    return _PARENTS.get(cls) or None


BODY_CHECK = {
    "instantiateVtable": r"new \(0\) .*_vTablePointerOffset.*delete ",
    "registerClass": r"\{ func_0015E780\(\w+(::arkRegister)?\); \}$",
    "getClassMeta": r"\{ if \(!_Meta \|\| !_Meta->isRegistered\(\)\) \{ \w+(::registerClass)?\(\); \} return _Meta; \}$",
    "getStaticMeta": r"\{ return _Meta; \}$",
    "getMeta": r"\{ return _Meta; \}$",
    "instantiateFromPool": r"\{ \w+(::registerClass)?\(\); return \(\w+\*\)func_0015D620\(_Meta, pool\); \}$",
    "arkRegister": r"\{ (static igRegisterClassFunction dependencies\[\] = \{[^}]*\}; )?func_[0-9A-F]{8}\(\); "
                   r"igObjectRef list = func_0015E830\(",
    "arkRegisterFields": r"",
}


def meta_comment(cls, method, body):
    """aread2's addcomments.py wording, given only when the body has the boilerplate's shape
    (BODY_CHECK), so that a hand-written member of the same name is not described wrongly."""
    b = _plain(body)
    if method not in BODY_CHECK or not re.search(BODY_CHECK[method], b):
        return None
    if method == "instantiateVtable":
        return ("Builds a throwaway %s (no pool), reads its vtable pointer at the core's "
                "vtable-pointer offset, deletes the object and returns the vtable." % cls)
    if method == "registerClass":
        return "Registers %s by handing its arkRegister to the meta system (0x15E780)." % cls
    if method == "getClassMeta":
        return "Returns %s's meta object, registering the class first when it is not registered yet." % cls
    if method == "getStaticMeta":
        return "Returns %s's meta object as it is, without registering (for subclasses' arkRegister)." % cls
    if method == "getMeta":
        return "Slot 0x50: returns %s's meta object." % cls
    if method == "instantiateFromPool":
        return "Registers %s when needed and returns a new instance made in the given memory pool." % cls
    if method == "arkRegister":
        m = re.search(r"func_0015E830\((?:true|false), &_Meta, (\w+?)(?:::arkRegister)?,.*?\"\w+\", "
                      r"(\w+), (\w+), (\w+), (\w+)", b)
        if not m:
            return None
        base, size, vt, pool, fields = m.groups()
        base = {"func_0011F6F0": "igObjectList", "func_0015F280": "igObject"}.get(base, base)
        if not base.startswith("ig"):
            # the base's arkRegister has no member name yet: the class model's parent instead
            base = model_parent(cls) or "registered by " + base
        text = "Runs the file's module init, then creates and returns %s's meta object (base %s, instance size %s" % (
            cls, base, size)
        if vt == "NULL":
            text += ", abstract"
        deps = re.search(r"dependencies\[\] = \{(.*?)\}", b)
        if deps:
            # aread2 listed only `X::registerClass` entries; a C-linkage registerClass copy
            # (`func_X`) is listed by its symbol, so that no dependency is left out
            names = [d.strip().split("::")[0] for d in deps.group(1).split(",")
                     if "::" in d or re.match(r"^\s*(func_[0-9A-F]{8}|ig_\w+)\s*$", d)]
            if names:
                text += "; depends on " + " and ".join(names)
        return text + ")."
    if method == "arkRegisterFields":
        names = re.search(r"names\[\] = \{(.*?)\}", b)
        proxy = re.search(r"_abstractProxy = (\w+)::getClassMeta", b)
        ptext = ""
        if proxy:
            ptext = " Sets the abstract proxy, so that instantiating %s makes a %s." % (cls, proxy.group(1))
        if not names:
            return ptext.strip() or None
        fl = [n.strip().strip('"') for n in names.group(1).split(",") if n.strip()]
        text = "Adds %s's own meta-fields after the inherited ones: %s" % (cls, ", ".join("`%s`" % n for n in fl))
        typed = re.findall(r"_metaObject = (\w+)::_Meta", b)
        if typed:
            text += " (object references of " + ", ".join(typed) + ")"
        return text + "." + ptext
    return None


# ---------------------------------------------------------------- list slot 0x58 (anames2)

ELEMENT_META_EVIDENCE = (
    "igObjectList/igNonRefCountedObjectList slot 0x58: every override's whole body returns the element "
    "class's _Meta (T of igTObjectList<T>/igTNonRefCountedObjectList<T>, igObject for the untyped lists)")


def element_meta_rows():
    """Rows `vfunc58__<list>` -> `getElementMeta__<list>` for every function of the two slot-0x58
    virtuals (igObjectList's, igNonRefCountedObjectList's), each checked to be `lui/jr/lw` of
    `_Meta__T` with T the list's element class; ([rows], [left out])."""
    asm = namefill.Asm()
    syms = rename.symbols()
    fns = alchemy_functions(asm)
    groups, by_addr = namefill.slot_groups(namefill.alchemy_model(), syms)
    members = set()
    for top in ("vfunc58__12igObjectListFv", "vfunc58__25igNonRefCountedObjectListFv"):
        roots = [r for r, ms in groups.items() if any(f == syms[top] for _, _, f in ms)]
        if len(roots) == 1:
            members |= {f for _, _, f in groups[roots[0]]}
    rows, bad = [], []
    for f in sorted(members):
        cand = [n for n in by_addr.get(f, []) if n in fns]
        if not cand:
            bad.append((hex(f), "no Alchemy function"))
            continue
        n = cand[0]
        m = re.match(r"^vfunc58__(\d+)(.*)Fv$", n)
        cls = m.group(2)[:int(m.group(1))] if m else ""
        t = re.match(r"^igT(?:NonRefCounted)?ObjectList<(\d+)(\w+)>$", cls)
        el = t.group(2) if t and len(t.group(2)) == int(t.group(1)) else (
            "igObject" if cls in ("igObjectList", "igNonRefCountedObjectList") else None)
        body = [x for x in namefill.asm_body(fns[n][1]) if x[0] != "nop"]
        metas = set(re.findall(r"%(?:hi|lo)\((_Meta__\w+)\)", " ".join(x[1] for x in body)))
        if el and [x[0] for x in body] == ["lui", "jr", "lw"] and metas == {"_Meta__%d%s" % (len(el), el)}:
            rows.append((n, "getElementMeta" + n[len("vfunc58"):], "function", ELEMENT_META_EVIDENCE))
        else:
            bad.append((n, "body is not `return %s::_Meta`" % el))
    return rows, bad


def element_meta():
    rows, bad = element_meta_rows()
    namefill.LANE = "anames2"
    namefill.write_tsv(OUT / "element-meta.tsv", rows)
    print(f"list slot 0x58: {len(rows)} rows -> build/anames/element-meta.tsv; {len(bad)} left out")
    for b in bad:
        print("  left out:", *b)


# ---------------------------------------------------------------- field types (anames2)

FIELDS_HEAD = re.compile(r"^Adds (\w+)'s own meta-fields after the inherited ones: ")
_FACTORY = {}


def factory_classes():
    """{factory symbol: meta-field class}: a member `igXMetaField::instantiateFromPool` is its own
    class; a C-linkage factory (`func_X`, `ig_..._instantiate_from_pool`) is the one meta-field
    class whose `_Meta` its C body reads (`igXMetaField::_Meta`)."""
    if _FACTORY:
        return _FACTORY
    head = re.compile(r'^(?:extern "C" )?igMetaField\*\s+(\w+)\(igMemoryPool\*\s*\w*\)\s*\{')
    for p in sorted((ROOT / "src" / "alchemy").glob("*.c")):
        lines = p.read_bytes().decode("utf-8").split("\n")
        for i, line in enumerate(lines):
            m = head.match(line)
            if not m:
                continue
            body = []
            for j in range(i + 1, min(i + 20, len(lines))):
                if lines[j] == "}":
                    break
                body.append(lines[j])
            metas = set(re.findall(r"\b(ig\w+MetaField)::_Meta\b", "\n".join(body)))
            if len(metas) == 1:
                _FACTORY[m.group(1)] = metas.pop()
    return _FACTORY


def value_type(mf):
    """The value a meta-field class holds, in words: igIntMetaField `int`, igObjectRefMetaField
    `object reference`, igVec3fMetaField `igVec3f`."""
    core = mf[2:-len("MetaField")]
    m = re.match(r"^((?:Vec|Matrix|Quaternion)\w*?)(Array)?$", core)
    if m:
        return "ig" + m.group(1) + (" array" if m.group(2) else "")
    words = re.findall(r"[A-Z][a-z]*|\d+", core)
    text = " ".join(w.lower() for w in words)
    return (text.replace("object ref", "object reference").replace("memory ref", "memory reference")
            .replace("raw ref", "raw pointer"))


def fields_comment(cls, body):
    """arkRegisterFields of the boilerplate shape: each new field's name and value type in the
    order the names table gives them (the factories table is in the same order); an object
    reference names the class it is set to. None when a factory's class is unknown."""
    b = _plain(body)
    fac = re.search(r"factories\[\] = \{(.*?)\}", b)
    names = re.search(r"names\[\] = \{(.*?)\}", b)
    if not fac or not names:
        return None
    # an entry may carry a cast to the table's type: `(igMetaFieldFactory)igXMetaField::...`
    facs = [re.sub(r"^\(\w+\)\s*", "", f.strip()) for f in fac.group(1).split(",") if f.strip()]
    fl = [n.strip().strip('"') for n in names.group(1).split(",") if n.strip()]
    if len(facs) != len(fl):
        return None
    fmap = factory_classes()
    types = []
    for f in facs:
        if f.endswith("::instantiateFromPool"):
            mf = f.split("::")[0]
        else:
            mf = fmap.get(f)
        if not mf or not mf.endswith("MetaField"):
            return None
        types.append(value_type(mf))
    # the extras of field k sit between `func_0015DB30(meta, first + k)` and the next fetch
    refs = {}
    parts = re.split(r"func_0015DB30\(meta, first(?: \+ (\d+))?\)", b)
    for k in range(1, len(parts), 2):
        idx = int(parts[k]) if parts[k] else 0
        # a block re-typing an inherited field (`func_0015DB50(meta, "_name")`) ends the segment
        m = re.search(r"_metaObject = (\w+)::_Meta", parts[k + 1].split("func_0015DB50(")[0])
        if m:
            refs[idx] = m.group(1)
    items = []
    for k, (n, t) in enumerate(zip(fl, types)):
        if k in refs and t.startswith("object reference"):
            t = t.replace("object reference", "%s reference" % refs[k], 1)
        items.append("`%s` (%s)" % (n, t))
    text = "Adds %s's own meta-fields after the inherited ones, in order: %s." % (cls, ", ".join(items))
    proxy = re.search(r"_abstractProxy = (\w+)::getClassMeta", b)
    if proxy:
        text += " Sets the abstract proxy, so that instantiating %s makes a %s." % (cls, proxy.group(1))
    return text


def retype_fields(path):
    """(new text, [(head, comment)]): replaces aread2's/anames1's field-list comment above each
    arkRegisterFields (it starts `Adds X's own meta-fields after the inherited ones: `) with
    fields_comment's, and leaves any other comment alone."""
    lines = path.read_bytes().decode("utf-8").split("\n")
    out, changed = [], []
    for i, line in enumerate(lines):
        m = HEAD.match(line)
        if m and m.group(2) == "arkRegisterFields" and line.rstrip().endswith("{") and out \
                and out[-1].rstrip().endswith("*/"):
            k = len(out) - 1
            while k > 0 and not out[k].startswith("/*"):
                k -= 1
            old = _plain(" ".join(x.strip() for x in out[k:]))[3:-3].strip()
            if FIELDS_HEAD.match(old) and FIELDS_HEAD.match(old).group(1) == m.group(1):
                body = []
                for j in range(i, len(lines)):
                    body.append(lines[j])
                    if lines[j] == "}":
                        break
                c = fields_comment(m.group(1), "\n".join(body))
                # only the generated wording is replaced: a comment with more in it stays
                if c and old == meta_comment(m.group(1), "arkRegisterFields", "\n".join(body)):
                    del out[k:]
                    out.extend(wrap(c))
                    changed.append((line, c))
        out.append(line)
    return "\n".join(out), changed


def field_types(units, dry, sample):
    files = sorted((ROOT / "src" / "alchemy").glob("*.c"))
    if units:
        files = [p for p in files if p.stem in units]
    every = []
    for p in files:
        if p.stem in SKIP_COMMENT_UNITS or p.stem >= "alchemy_23DC20":
            continue
        text, changed = retype_fields(p)
        every += [(p.stem,) + a for a in changed]
        print(f"  {p.stem}: {len(changed)} comments")
        if changed and not dry:
            p.write_bytes(text.encode("utf-8"))
    print(f"total {len(every)}{' (dry run)' if dry else ''}")
    if sample:
        for u, h, c in random.Random(1).sample(every, min(sample, len(every))):
            print(f"--- {u}: {h.strip()}\n    {c}")


def wrap(c):
    parts, cur = [], "/* "
    for w in c.split(" "):
        if len(cur) + len(w) + 1 > 99:
            parts.append(cur.rstrip())
            cur = "   "
        cur += w + " "
    parts.append(cur.rstrip() + " */")
    return parts


def add_comments(path):
    """(new text, [(head line, comment)]) for one source file."""
    lines = path.read_bytes().decode("utf-8").split("\n")
    out, added = [], []
    for i, line in enumerate(lines):
        m = HEAD.match(line)
        if m and line.rstrip().endswith("{"):
            prev = out[-1] if out else ""
            if not prev.rstrip().endswith("*/") and not prev.lstrip().startswith("//"):
                body = []
                for j in range(i, len(lines)):
                    body.append(lines[j])
                    if lines[j] == "}":
                        break
                c = meta_comment(m.group(1), m.group(2), "\n".join(body))
                if c:
                    out.extend(wrap(c))
                    added.append((line, c))
        out.append(line)
    return "\n".join(out), added


def comments(units, dry, sample):
    files = sorted((ROOT / "src" / "alchemy").glob("*.c"))
    if units:
        files = [p for p in files if p.stem in units]
    every = []
    for p in files:
        if p.stem in SKIP_COMMENT_UNITS:
            continue
        text, added = add_comments(p)
        every += [(p.stem,) + a for a in added]
        print(f"  {p.stem}: {len(added)} comments")
        if added and not dry:
            p.write_bytes(text.encode("utf-8"))
    print(f"total {len(every)}{' (dry run)' if dry else ''}")
    if sample:
        for u, h, c in random.Random(1).sample(every, min(sample, len(every))):
            print(f"--- {u}: {h.strip()}\n    {c}")


# ---------------------------------------------------------------- report

def source_heads(path):
    """[(class or None, name or None, commented?)] for each function head of a source file."""
    lines = path.read_bytes().decode("utf-8").split("\n")
    out = []
    for i, line in enumerate(lines):
        if line.startswith((" ", "\t", "#if", "/", "}", "static ", "typedef")) and not line.startswith("INCLUDE_ASM"):
            continue
        name = cls = None
        m = re.match(r'^INCLUDE_ASM\("[^"]+", (.+)\);', line)
        if m:
            name = m.group(1).strip().strip('"')
            cls = class_of(name)
        elif line.rstrip().endswith("{") and "(" in line and not line.startswith(("struct", "class", "union",
                                                                                     "enum", "namespace")):
            mm = HEAD.match(line)
            if mm:
                cls, name = mm.group(1), mm.group(2)
            else:
                mm = re.match(r"^(?:extern \"C\" )?[\w<>\*\s]+?\b(\w+)\(", line)
                if not mm or "=" in line.split("(")[0]:
                    continue
                name = mm.group(1)
        else:
            continue
        j = i - 1
        while j >= 0 and lines[j].startswith("#") and not lines[j].startswith("#include"):
            j -= 1
        prev = lines[j].rstrip() if j >= 0 else ""
        out.append((cls, name, prev.endswith("*/") or prev.lstrip().startswith("//")))
    return out


def report(asm, out_path):
    fns = alchemy_functions(asm)
    unit_named = defaultdict(lambda: [0, 0])
    cls_named = defaultdict(lambda: [0, 0])
    for n, (unit, _, _, _) in fns.items():
        u = unit.split("/")[1]
        ok = not PLACEHOLDER.match(n)
        unit_named[u][0] += ok
        unit_named[u][1] += 1
        c = class_of(n) or "(no class in the symbol)"
        cls_named[c][0] += ok
        cls_named[c][1] += 1
    unit_com = defaultdict(lambda: [0, 0])
    cls_com = defaultdict(lambda: [0, 0])
    for p in sorted((ROOT / "src" / "alchemy").glob("*.c")):
        for cls, name, com in source_heads(p):
            unit_com[p.stem][0] += com
            unit_com[p.stem][1] += 1
            c = cls or "(no class in the head)"
            cls_com[c][0] += com
            cls_com[c][1] += 1

    def pct(a):
        return f"{a[0]}/{a[1]} ({100.0 * a[0] / a[1]:.0f}%)" if a[1] else "-"

    tn = [sum(v[0] for v in unit_named.values()), sum(v[1] for v in unit_named.values())]
    tc = [sum(v[0] for v in unit_com.values()), sum(v[1] for v in unit_com.values())]
    lines = [f"# Alchemy names and comments: named {pct(tn)} of functions, commented {pct(tc)} of source heads",
             "", "unit, named functions, commented heads:"]
    for u in sorted(set(unit_named) | set(unit_com)):
        lines.append(f"  {u}  named {pct(unit_named[u])}  commented {pct(unit_com[u])}")
    lines += ["", "class, named functions, commented heads (most functions first):"]
    for c in sorted(set(cls_named) | set(cls_com), key=lambda c: -(cls_named[c][1] + cls_com[c][1])):
        lines.append(f"  {c}  named {pct(cls_named[c])}  commented {pct(cls_com[c])}")
    out_path.parent.mkdir(parents=True, exist_ok=True)
    with open(out_path, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(lines) + "\n")
    print("\n".join(lines[:3 + len(set(unit_named) | set(unit_com))]))
    print(f"  ... -> {out_path}")


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--survey", nargs="?", const=str(OUT / "survey.txt"), metavar="FILE")
    ap.add_argument("--comments", action="store_true")
    ap.add_argument("--names", action="store_true")
    ap.add_argument("--field-types", action="store_true")
    ap.add_argument("--element-meta", action="store_true")
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--sample", type=int, default=0)
    ap.add_argument("--report", nargs="?", const=str(OUT / "report.txt"), metavar="FILE")
    ap.add_argument("units", nargs="*")
    a = ap.parse_args()
    if a.names:
        names(a.sample, a.write)
        return
    if a.comments:
        comments(set(a.units), a.dry_run, a.sample)
        return
    if a.field_types:
        field_types(set(a.units), a.dry_run, a.sample)
        return
    if a.element_meta:
        element_meta()
        return
    if a.survey or a.report:
        asm = namefill.Asm()
        if a.survey:
            survey(asm, Path(a.survey))
        if a.report:
            report(asm, Path(a.report))
        return
    ap.error("give --survey, --comments or --report")


if __name__ == "__main__":
    main()
