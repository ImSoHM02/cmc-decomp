#!/usr/bin/env python3
"""Write a C context file for m2c (`--context`) from the project's headers.

    python tools/m2c_context.py [--out FILE]     # default build/m2c_context/context.c
    python tools/m2c_context.py --check          # the context's layouts (as m2c reads them) against clang's

m2c parses its context with pycparser, which reads C only; the game and Alchemy headers are
C++ (classes, igRef<T>, inline members, templates, extern "C" blocks). So the context is not a
text rewrite of the headers: clang parses one probe file that includes every header (as C++,
with tools/clangast.py's command line), and the context is written from what clang reports:

- every named record, from clang's record layout (-fdump-record-layouts): each field at clang's
  offset, the gaps as `char unk_XX[n]` arrays (m2c reads those as unknown space), the tail padded
  to clang's size. A class's vtable pointer becomes `void *__vtable`; base classes are flattened
  into the derived struct at their offsets; anonymous and unnamed structs and unions are kept
  inline. `igRef<T>` becomes `T *`, a reference a pointer, a function pointer `void *`, `bool`
  `u8`, an enum `s32`. A field whose type has no C spelling (another template, __int128, a
  bit-field) is left out, so its bytes are unknown space. Nested names are joined with `_`
  (`Outer::Inner` -> `Outer_Inner`);
- typedefs that have a C spelling;
- prototypes of the C-linkage functions whose types all have one (C++ methods are left out:
  m2c's mwcc-c++ target demangles their names itself);
- `extern` declarations of the globals named in config/symbol_addrs.txt that a header declares.

The file is build output (build/ is gitignored); m2c's names and types in a draft made with it
are never evidence of the original source (CLAUDE.md).
"""
import argparse
import json
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import clangast  # noqa: E402

ROOT = clangast.ROOT
OUT_DIR = ROOT / "build" / "m2c_context"
M2C_DIR = ROOT / "build" / "tools-shared" / "m2c-src"
M2C_BUILTIN = {"u8", "s8", "u16", "s16", "u32", "s32", "u64", "s64", "f32", "f64"}
C_BASIC = {
    "void": "void", "char": "char", "signed char": "signed char", "unsigned char": "unsigned char",
    "short": "short", "unsigned short": "unsigned short", "int": "int", "unsigned int": "unsigned int",
    "long": "long", "unsigned long": "unsigned long", "long long": "long long",
    "unsigned long long": "unsigned long long", "float": "float", "double": "double",
    "long double": "double", "bool": "u8", "_Bool": "u8", "signed int": "int", "unsigned": "unsigned int",
    "short int": "short", "unsigned short int": "unsigned short", "long int": "long",
}
C_KEYWORDS = {"auto", "break", "case", "char", "const", "continue", "default", "do", "double", "else",
              "enum", "extern", "float", "for", "goto", "if", "int", "long", "register", "return",
              "short", "signed", "sizeof", "static", "struct", "switch", "typedef", "union",
              "unsigned", "void", "volatile", "while", "inline", "restrict"}


def headers():
    inc = ROOT / "include"
    hs = [p for p in sorted(inc.rglob("*.h"))]
    return [p.relative_to(inc).as_posix() for p in hs]


def probe_command(probe, extra=()):
    cmd = [clangast.clang(), *clangast.TARGET, "-x", "c++", "-std=gnu++14", "-fsyntax-only", "-w",
           "-ferror-limit=0", "-fno-color-diagnostics", "-Iinclude", "-Isrc", "-DNON_MATCHING",
           "-include", clangast.SHIM.relative_to(ROOT).as_posix(), *extra]
    return cmd + [probe.as_posix()]


def run_clang(probe, extra, what):
    r = subprocess.run(probe_command(probe, extra)[:-1] + ["-Xclang", what, probe.as_posix()], cwd=ROOT,
                       capture_output=True)
    errs = [ln for ln in r.stderr.decode(errors="replace").splitlines() if ": error:" in ln or "fatal error:" in ln]
    return r.stdout, errs


# ---------------------------------------------------------------- clang


def walk_decls(node, out, scope=""):
    """Top-level typedefs, functions, variables and record names (through namespaces and extern "C")."""
    for n in node.get("inner", ()):
        k = n.get("kind")
        if k in ("LinkageSpecDecl", "NamespaceDecl"):
            walk_decls(n, out, scope)
        elif k in ("TypedefDecl", "TypeAliasDecl") and n.get("name"):
            out["typedefs"].setdefault(n["name"], n["type"]["qualType"])
        elif k == "FunctionDecl" and n.get("name") and not n.get("isImplicit"):
            c = n.get("mangledName", n["name"]) == n["name"]
            params = [p.get("name", "") for p in n.get("inner", ()) if p.get("kind") == "ParmVarDecl"]
            out["functions"].setdefault(n["name"], (n["type"]["qualType"], params, c))
        elif k == "VarDecl" and n.get("name"):
            out["vars"].setdefault(n["name"], n["type"]["qualType"])
        elif k == "EnumDecl" and n.get("name"):
            out["enums"].add(scope + n["name"])
        elif k in clangast.RECORD_KINDS and n.get("name") and n.get("completeDefinition") \
                and k != "ClassTemplateSpecializationDecl":
            name = scope + n["name"]
            out["records"].add((n.get("tagUsed", "struct"), name))
            walk_records(n, out, name + "::")


def walk_records(node, out, scope):
    for n in node.get("inner", ()):
        if n.get("kind") in clangast.RECORD_KINDS and n.get("name") and n.get("completeDefinition") \
                and not n.get("isImplicit"):
            out["records"].add((n.get("tagUsed", "struct"), scope + n["name"]))
            walk_records(n, out, scope + n["name"] + "::")
        elif n.get("kind") == "EnumDecl" and n.get("name"):
            out["enums"].add(scope + n["name"])


def gather():
    """Parse the probe twice: the AST (declarations), then the layouts of every named record."""
    OUT_DIR.mkdir(parents=True, exist_ok=True)
    probe = OUT_DIR / "probe.cpp"
    probe.write_text("".join(f'#include "{h}"\n' for h in headers()))
    rel = probe.relative_to(ROOT)
    raw, errs = run_clang(rel, [], "-ast-dump=json")
    extra = []
    heads = sorted({m.group(1) for e in errs
                    for m in [re.match(r"(include/[\w/.]+\.h):\d+:\d+: error: templates must have C\+\+ linkage", e)] if m})
    if heads:
        extra = [a for h in heads for a in ("-include", h[len("include/"):])]
        raw, errs = run_clang(rel, extra, "-ast-dump=json")
    ast = json.loads(raw)
    del raw
    info = {"typedefs": {}, "functions": {}, "vars": {}, "records": set(), "enums": set()}
    walk_decls(ast, info)
    del ast
    names = sorted(r for r in info["records"] if r[0] in ("struct", "class", "union"))
    probe2 = OUT_DIR / "probe_layout.cpp"
    probe2.write_text(probe.read_text() + "".join(
        f"char m2c_context_probe_{i}[sizeof({t} {n})];\n" for i, (t, n) in enumerate(names)))
    out, errs2 = run_clang(probe2.relative_to(ROOT), extra, "-fdump-record-layouts")
    info["layouts"] = parse_layouts(out.decode(errors="replace"))
    info["errors"] = errs + errs2
    return info


def parse_layouts(text):
    """{record head text: (size, [(offset, depth, text, bitfield)])}, first dump of each."""
    out, cur = {}, None
    for line in text.splitlines():
        if line.startswith("*** Dumping AST Record Layout"):
            cur = None
            continue
        m = re.match(r"\s*(\d+)(:\d+-\d+)? \| (\s*)(.*)$", line)
        if m and cur is None:
            cur = [m.group(4), None, []]
        elif m:
            cur[2].append((int(m.group(1)), len(m.group(3)) // 2, m.group(4).strip(), bool(m.group(2))))
        else:
            m = re.search(r"\[sizeof=(\d+)", line)
            if m and cur is not None:
                cur[1] = int(m.group(1))
                out.setdefault(cur[0], (cur[1], cur[2]))
                cur = None
    return out


# ---------------------------------------------------------------- types


SIZES = {"void": 0, "char": 1, "signed char": 1, "unsigned char": 1, "short": 2, "unsigned short": 2,
         "int": 4, "unsigned int": 4, "long": 4, "unsigned long": 4, "long long": 8,
         "unsigned long long": 8, "float": 4, "double": 8, "u8": 1, "s8": 1, "u16": 2, "s16": 2,
         "u32": 4, "s32": 4, "u64": 8, "s64": 8, "f32": 4, "f64": 8}


def cname(name):
    return name.replace("::", "_")


def clean(t):
    t = re.sub(r"\b(const|volatile)\b", "", t)
    return re.sub(r"\s+", " ", t).strip().replace(" *", "*").replace(" &", "&")


class Types:
    """C spellings of clang's type spellings: decl() gives (`T name`, record needed by value, size)."""

    def __init__(self, records, sizes, enums):
        self.records = records          # C tag -> "struct" | "union"
        self.sizes = sizes              # C tag -> size
        self.enums = enums              # enum names (C spelling)
        self.typedefs = {}              # C typedef name -> (record needed by value, size)

    def base(self, t):
        if t in C_BASIC:
            c = C_BASIC[t]
            return c, None, SIZES[c]
        if t in M2C_BUILTIN:
            return t, None, SIZES[t]
        m = re.fullmatch(r"(struct|class|union|enum) (.+)", t)
        tag = None
        if m:
            tag, t = m.group(1), m.group(2)
        if "<" in t or "(" in t:
            return None
        c = cname(t)
        if tag == "enum" or (tag is None and c in self.enums):
            return "s32", None, 4
        if c in self.records and tag is not None:
            return f"{self.records[c]} {c}", c, self.sizes[c]
        if c in self.typedefs:
            return c, *self.typedefs[c]
        if c in self.records:
            return f"{self.records[c]} {c}", c, self.sizes[c]
        return None

    def decl(self, t, name):
        t = clean(t)
        m = re.fullmatch(r"(.*?)\s*\[(\d+)\]((?:\[\d+\])*)", t)
        if m:
            d = self.decl(m.group(1) + m.group(3), f"{name}[{m.group(2)}]" if not name.startswith("*")
                          else f"({name})[{m.group(2)}]")
            return (d[0], d[1], d[2] * int(m.group(2))) if d else None
        if "(*)" in t or "(&)" in t or t.endswith(")"):
            return (f"void *{name}", None, 4) if "(*)" in t or "(&)" in t else None
        if t.endswith(("*", "&")):
            d = self.decl(t[:-1], f"*{name}")
            return (d[0], None, 4) if d else (f"void *{name}", None, 4)
        m = re.fullmatch(r"(?:class |struct )?igRef<(?:class |struct )?(.+)>", t)
        if m:
            d = self.decl(m.group(1), f"*{name}")
            return (d[0], None, 4) if d else (f"void *{name}", None, 4)
        b = self.base(t)
        if not b:
            return None
        return (f"{b[0]} {name}".strip(), b[1], b[2])


# ---------------------------------------------------------------- records


HEAD = re.compile(r"(struct|class|union) (.+)$")
BASE = re.compile(r"(?:struct |class )?(.+?) \((?:primary )?(?:virtual )?base\)$")
VPTR = re.compile(r"\((.+) vtable pointer\)$")
ANON = re.compile(r"(struct|union|class) (?:\S*::)?\((?:unnamed|anonymous)(?: (?:struct|union|class))? at [^)]+\)(?: (\w+))?$")
EMPTY = re.compile(r"\(empty\)$")


def end_of(entries, i):
    """The index past entries[i]'s children (the entries deeper than it)."""
    d, j = entries[i][1], i + 1
    while j < len(entries) and entries[j][1] > d:
        j += 1
    return j


class Member:
    def __init__(self, off, text, size, names, fields=None):
        self.off, self.text, self.size, self.names = off, text, size, names
        # (name, offset, C declaration) of every field reachable by name through this member
        self.fields = fields if fields is not None else [(names[0], off, text)]


def members(types, entries, depth, lo, hi, deps, skipped):
    """The members at `depth` in entries[lo:hi] as [Member], bases flattened, offsets absolute."""
    out, i = [], lo
    while i < hi:
        off, dep, text, bit = entries[i]
        end = end_of(entries, i)
        if dep != depth:
            i = end
            continue
        if bit:
            skipped.append(text)
        elif VPTR.match(text):
            out.append(Member(off, "void *__vtable", 4, ["__vtable"]))
        elif BASE.match(text):
            out += members(types, entries, depth + 1, i + 1, end, deps, skipped)
        else:
            m = ANON.match(text)
            if m:
                inner = members(types, entries, depth + 1, i + 1, end, deps, skipped)
                union = m.group(1) == "union"
                size = max((x.off - off + x.size for x in inner), default=0)
                if inner and not m.group(2):
                    body = body_lines(union, inner, off, None)
                    out.append(Member(off, f"{'union' if union else 'struct'} {{\n" + body + "}", size,
                                      [n for x in inner for n in x.names], [f for x in inner for f in x.fields]))
                elif inner:
                    body = body_lines(union, inner, off, None)
                    out.append(Member(off, f"{'union' if union else 'struct'} {{\n" + body + "} " + m.group(2),
                                      size, [m.group(2)], [(m.group(2), off, None)]))
            else:
                m = re.match(r"(.*\S)\s+(\w+)$", text)
                d = types.decl(m.group(1), m.group(2)) if m and m.group(2) not in C_KEYWORDS else None
                if d and d[2] > 0:
                    out.append(Member(off, d[0], d[2], [m.group(2)]))
                    if d[1]:
                        deps.add(d[1])
                else:
                    skipped.append(text)
        i = end
    return out


def body_lines(union, mems, base, size):
    """A record's member lines: overlapping members dropped (a struct keeps the first), gaps as
    `char unk_XX[n]`, a repeated name (from a flattened base) numbered."""
    lines, pos, seen = [], 0, set()
    for x in sorted(mems, key=lambda x: x.off) if not union else mems:
        rel = x.off - base
        if union:
            if rel != 0:
                continue
        elif rel < pos:
            continue
        elif rel > pos:
            lines.append(f"char unk_{pos:X}[0x{rel - pos:X}];")
        text = x.text
        for n in x.names:
            if n in seen:
                k = 2
                while f"{n}_{k}" in seen:
                    k += 1
                text = re.sub(rf"\b{n}\b(?!.*\b{n}\b)", f"{n}_{k}", text, flags=re.S)
                seen.add(f"{n}_{k}")
            else:
                seen.add(n)
        lines.append(text + ";")
        pos = max(pos, rel + x.size)
    if size is not None and not union and size > pos:
        lines.append(f"char unk_{pos:X}[0x{size - pos:X}];")
    elif size is not None and union and size > max((x.size for x in mems if x.off == base), default=0):
        lines.append(f"char unk_0[0x{size:X}];")
    return "".join("    " + ln + "\n" for text in lines for ln in text.split("\n"))


# ---------------------------------------------------------------- context


def build(info):
    """The context text, and {C tag: (clang size, [(offset, name)])} for the check."""
    layouts = info["layouts"]
    by_name = {}
    for head, (size, entries) in layouts.items():
        m = HEAD.match(head)
        if m and "<" not in m.group(2) and "(" not in m.group(2) and size is not None:
            by_name[cname(m.group(2))] = ("union" if m.group(1) == "union" else "struct", size, entries, head)
    records = {c: v[0] for c, v in by_name.items()}
    sizes = {c: v[1] for c, v in by_name.items()}
    types = Types(records, sizes, {cname(e) for e in info["enums"]})

    # typedefs, until no new one gets a C spelling
    tdefs, pending = {}, {cname(n): t for n, t in info["typedefs"].items()
                          if n not in M2C_BUILTIN and not n.startswith("__") and cname(n) not in C_KEYWORDS}
    changed = True
    while changed:
        changed = False
        for n, t in list(pending.items()):
            if n in records and re.fullmatch(rf"(?:struct |class |union )?{re.escape(n)}", clean(t)):
                del pending[n]
                continue
            d = types.decl(t, n)
            if d:
                types.typedefs[n] = (d[1], d[2])
                tdefs[n] = d
                del pending[n]
                changed = True

    defs, check, fields = {}, {}, {}
    for c, (kind, size, entries, head) in by_name.items():
        deps, skipped = set(), []
        mems = members(types, entries, 1, 0, len(entries), deps, skipped)
        body = body_lines(kind == "union", mems, 0, size)
        defs[c] = (f"{kind} {c} {{\n{body}}};\n", deps)
        fields[c] = [f for x in mems for f in x.fields]
        check[c] = (size, [(x.off, x.names[0]) for x in mems if len(x.names) == 1 and not x.text.startswith(("struct {", "union {"))])

    # one order for typedefs and record definitions: a typedef after the typedefs it names, a
    # record after the records it holds by value (a pointer needs only the forward declaration)
    tnames = {n for n in tdefs if n not in records}
    items = {}
    for n in tnames:
        text, dep = tdefs[n][0], tdefs[n][1]
        items[("t", n)] = (f"typedef {text};\n",
                           {("t", w) for w in re.findall(r"\w+", text) if w in tnames and w != n}
                           | ({("r", dep)} if dep in defs else set()))
    for c, (text, deps) in defs.items():
        items[("r", c)] = (text, {("r", d) for d in deps if d in defs and d != c}
                           | {("t", w) for w in re.findall(r"\w+", text) if w in tnames})
    order, state = [], {}

    def visit(k):
        if state.get(k):
            return
        state[k] = 1
        for d in sorted(items[k][1]):
            visit(d)
        order.append(k)
    for k in sorted(items):
        visit(k)

    out = ["/* m2c context written by tools/m2c_context.py from clang's view of include/ (build output). */\n"]
    out += [f"{records[c]} {c};\n" for c in sorted(records)]
    out += [f"typedef {records[c]} {c} {c};\n" for c in sorted(records) if c not in tnames and c not in M2C_BUILTIN]
    out += [items[k][0] for k in order]

    # globals named in symbol_addrs.txt that a header declares
    syms = set()
    for line in (ROOT / "config" / "symbol_addrs.txt").read_text().splitlines():
        m = re.match(r"\s*(\w+)\s*=", line)
        if m:
            syms.add(m.group(1))
    nv = nf = 0
    for name, t in sorted(info["vars"].items()):
        if name in syms:
            d = types.decl(t, name)
            if d:
                out.append(f"extern {d[0]};\n")
                nv += 1
    for name, (t, params, c_link) in sorted(info["functions"].items()):
        if not c_link or name.startswith("__") or name in C_KEYWORDS:
            continue
        p = proto(types, t, name, params)
        if p:
            out.append(p + ";\n")
            nf += 1
    return "".join(out), check, fields, {"records": len(defs), "typedefs": len(tdefs), "globals": nv, "functions": nf}


def split_args(s):
    out, depth, cur = [], 0, ""
    for ch in s:
        if ch in "(<[":
            depth += 1
        elif ch in ")>]":
            depth -= 1
        if ch == "," and depth == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


def proto(types, t, name, params):
    m = re.fullmatch(r"(.+?)\s*\((.*)\)", t.strip())
    if not m:
        return None
    ret = "void" if clean(m.group(1)) == "void" else m.group(1)
    r = types.decl(ret, name) if ret != "void" else ("void " + name, None, 0)
    if not r:
        return None
    args = split_args(m.group(2))
    va = args[-1:] == ["..."]
    if va:
        args = args[:-1]
    if args == ["void"]:
        args = []
    out = []
    for i, a in enumerate(args):
        pn = params[i] if i < len(params) and params[i] and params[i] not in C_KEYWORDS else f"arg{i}"
        d = types.decl(a, pn)
        if not d:
            return None
        out.append(d[0])
    if va:
        out.append("...")
    head = r[0]
    return f"{head}({', '.join(out) or 'void'})" if "(*" not in head else None


# ---------------------------------------------------------------- check


def m2c_layouts(path):
    """m2c's own reading of the context: {tag: (size, {offset: [names]})}."""
    sys.path.append(str(M2C_DIR))
    from m2c.c_types import build_typemap  # noqa: E402
    from m2c.arch_mips import MipseeArch  # noqa: E402
    tm = build_typemap([path], MipseeArch(), use_cache=False)
    return {k: (s.size, {o: [f.name for f in fs] for o, fs in s.fields.items()})
            for k, s in tm.structs.items() if isinstance(k, str)}, tm


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--out", type=Path, default=OUT_DIR / "context.c")
    ap.add_argument("--check", action="store_true", help="check m2c's layouts of the context against clang's")
    args = ap.parse_args()
    info = gather()
    text, check, fields, counts = build(info)
    args.out.parent.mkdir(parents=True, exist_ok=True)
    (args.out.parent / "fields.json").write_text(json.dumps(fields), encoding="utf-8")
    args.out.write_text(text, encoding="utf-8", newline="\n")
    print(f"{args.out}: {counts['records']} records, {counts['typedefs']} typedefs, "
          f"{counts['globals']} globals, {counts['functions']} prototypes; clang errors {len(info['errors'])}")
    for e in info["errors"][:10]:
        print("  " + e)
    if not args.check:
        return 0
    got, _ = m2c_layouts(args.out)
    bad = 0
    for c, (size, fields) in sorted(check.items()):
        if c not in got:
            print(f"MISSING {c}: m2c has no struct of that name")
            bad += 1
            continue
        msize, mfields = got[c]
        if msize != size:
            print(f"SIZE {c}: clang {size:#x}, m2c {msize:#x}")
            bad += 1
        for off, name in fields:
            if name not in mfields.get(off, []) and not any(n.startswith(name + "_") for n in mfields.get(off, [])):
                print(f"OFFSET {c}.{name}: clang {off:#x}, m2c {[o for o, ns in mfields.items() if name in ns]}")
                bad += 1
    print(f"check: {len(check)} records, {sum(len(f) for _, f in check.values())} fields; {bad} mismatches")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
