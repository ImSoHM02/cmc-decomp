#!/usr/bin/env python3
"""Find functions and globals declared differently in different units (a readability tool, never a build step).

    python tools/protocheck.py [--out FILE] [--sym NAME ...] [UNIT ...]

C linkage drops the types from a symbol's name, so a unit can declare `extern "C" void f(u32)` where
the definition is `s32 f(s32)` and the build still links. This collects every declaration of a
C-linkage function or global (prototypes, `extern` declarations at file or block scope, definitions)
in the game and CW units and the headers they include, through clang's AST (tools/clangast.py's
command line, cached in build/protocheck/), and reports:

  MISMATCH  the same symbol with different types after typedefs are resolved (return type,
            parameter count or types, object type or array-ness), every location listed, ranked:
            object size/array, void vs value return, parameter count, scalar width or sign,
            other return types, pointer targets, same-size spellings (`long` vs `int`). `=def`
            marks the declarations that agree with a C definition; for an asm-only function
            the callers' use of $v0/$f0 after each `jal` (asm/) is given: `ret: used N/M`.
  REPEAT    a symbol declared in three or more units and in no header, with the header that
            already declares most symbols of its defining unit, or that defines its types.

`--hoist NAME ... [--header H] [--add-include]` moves a repeated declaration into a header (left
alone when the header's text already declares it, even if no unit includes the header yet) and
drops the unit copies that agree. `--add-include` includes the header above the unit's first use of
the name: after the last top-level `#include` above that use, so a guarded draft that uses it
early still compiles under `ninja -k 0`. A unit whose include of the header comes after a use gets
a new include above it (with `--add-include`) or keeps its copy.

Units clang fails on keep the declarations it parsed (clangast.py prints its errors); a
declaration clang lost is not seen.
"""
import argparse
import hashlib
import json
import re
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import clangast  # noqa: E402

ROOT = clangast.ROOT
CACHE = ROOT / "build" / "protocheck"
VERSION = 4
SCALAR = {"char": (1, 0), "signed char": (1, 1), "unsigned char": (1, 2), "bool": (1, 2), "_Bool": (1, 2),
          "short": (2, 1), "unsigned short": (2, 2), "int": (4, 1), "unsigned int": (4, 2),
          "long": (4, 1), "unsigned long": (4, 2), "long long": (8, 1), "unsigned long long": (8, 2),
          "float": (4, 3), "double": (8, 3), "__int128": (16, 1), "unsigned __int128": (16, 2)}


# ---------------------------------------------------------------- clang side

def raw_ast(src):
    raw, errs = clangast.run(src)
    heads = sorted({m.group(1) for e in errs for m in [re.match(
        r"(include/[\w/.]+\.h):\d+:\d+: error: templates must have C\+\+ linkage", e)] if m})
    if heads:
        raw, errs = clangast.run(src, [a for h in heads for a in ("-include", h[len("include/"):])])
    return json.loads(raw), errs


def collect(ast):
    """Declarations (C linkage), typedefs and record definitions, with file and line."""
    last = {"file": None, "line": None}
    decls, typedefs, records = [], {}, {}

    def loc(l):
        if not l:
            return None
        if "spellingLoc" in l:
            loc(l["spellingLoc"])
            return loc(l["expansionLoc"])
        if "offset" not in l:
            return None
        if "file" in l:
            last["file"] = clangast.norm(l["file"])
        if "line" in l:
            last["line"] = l["line"]
        return (last["file"], last["line"])

    def walk(n, infunc, nobrace=False):
        here = None
        for k, v in n.items():
            if k == "loc":
                here = loc(v)
            elif k == "range":
                loc(v.get("begin"))
                loc(v.get("end"))
            elif k == "inner":
                break
        kind = n.get("kind")
        inner = n.get("inner", [])
        if kind == "TypedefDecl" and here:
            typedefs.setdefault(n["name"], n.get("type", {}).get("qualType", ""))
        elif kind in ("RecordDecl", "CXXRecordDecl") and n.get("completeDefinition") and n.get("name") and here:
            records.setdefault(n["name"], here[0])
        elif kind in ("FunctionDecl", "VarDecl") and here and not n.get("isImplicit") and infunc != "skip":
            sc = n.get("storageClass")
            name = n.get("name", "")
            c_link = n.get("mangledName", name) == name
            scoped = kind == "FunctionDecl" or not infunc or sc == "extern"
            if name and c_link and scoped and sc != "static":
                body = any(c.get("kind") == "CompoundStmt" for c in inner)
                d = {"name": name, "kind": "func" if kind == "FunctionDecl" else "obj",
                     "file": here[0], "line": here[1], "type": n.get("type", {}).get("qualType", ""),
                     "block": bool(infunc)}
                if kind == "FunctionDecl":
                    d["params"] = [c.get("type", {}).get("qualType", "") for c in inner if c.get("kind") == "ParmVarDecl"]
                    d["variadic"] = bool(n.get("variadic"))
                    d["def"] = body
                else:
                    d["def"] = not infunc and sc != "extern" and (not nobrace or "init" in n)
                decls.append(d)
        if kind in ("ClassTemplateDecl", "FunctionTemplateDecl", "CXXRecordDecl", "ClassTemplateSpecializationDecl", "ClassTemplatePartialSpecializationDecl"):
            infunc = "skip"
        elif kind in clangast.FUNC_KINDS and infunc != "skip":
            infunc = "func"
        for c in inner:
            walk(c, infunc, kind == "LinkageSpecDecl" and not n.get("hasBraces"))

    walk(ast, False)
    return decls, typedefs, records


def unit_info(src):
    k = hashlib.sha1(f"p{VERSION}:{clangast.key(src)}".encode()).hexdigest()[:16]
    out = CACHE / f"{src.stem}-{k}.json"
    if out.exists():
        return json.loads(out.read_text())
    ast, errs = raw_ast(src)
    decls, typedefs, records = collect(ast)
    d = {"unit": src.stem, "src": src.relative_to(ROOT).as_posix(), "errors": errs,
         "decls": decls, "typedefs": typedefs, "records": records}
    CACHE.mkdir(parents=True, exist_ok=True)
    for old in CACHE.glob(f"{src.stem}-*.json"):
        old.unlink()
    out.write_text(json.dumps(d))
    return d


# ---------------------------------------------------------------- types

def kw(seq):
    """One spelling for a run of integer keywords (`unsigned short int` -> `unsigned short`)."""
    w = seq.split()
    u = "unsigned " if "unsigned" in w else ""
    if "char" in w:
        return u + "char" if u or "signed" not in w else "signed char"
    if "short" in w:
        return u + "short"
    n = w.count("long")
    return u + ("long long" if n >= 2 else "long" if n == 1 else "int")


def canon(t, tds, depth=0):
    """The type with this unit's typedefs resolved and tag keywords dropped."""
    t = re.sub(r"\b(struct|union|class|enum)\s+", "", t)
    t = re.sub(r"\s+", " ", t).strip()
    if depth > 12:
        return t

    def sub(m):
        w = m.group(0)
        u = tds.get(w)
        if u is None or "unnamed" in u or "anonymous" in u or u in (w, f"struct {w}", f"union {w}", f"class {w}"):
            return w
        return "(" + canon(u, tds, depth + 1) + ")" if re.search(r"[*\[(]", u) else canon(u, tds, depth + 1)
    n = re.sub(r"\b[A-Za-z_]\w*\b", sub, t)
    n = re.sub(r"\b(?:(?:unsigned|signed|short|long|int|char)\b\s*)+", lambda m: kw(m.group(0)) + " ", n)
    n = re.sub(r"\(([\w ]+)\)", r"\1", n)          # (int) from a resolved scalar typedef
    n = n.replace(" *", "*").replace("* ", "*").replace(" &", "&")
    return re.sub(r"\s+", " ", n).strip()


def strip_top_const(t):
    t = re.sub(r"^const\s+(?=[^*]*$)", "", t)          # const int x  -> int (by value)
    return re.sub(r"\*\s*const$", "*", t)              # T *const -> T *


def split_func(t):
    """'ret (params)' -> ret (the text before the last top-level parameter list)."""
    depth, i = 0, len(t) - 1
    while i >= 0:
        if t[i] == ")":
            depth += 1
        elif t[i] == "(":
            depth -= 1
            if depth == 0:
                return t[:i].strip()
        i -= 1
    return t


def sig(d, tds):
    if d["kind"] == "obj":
        c = canon(d["type"], tds)
        return {"type": c, "base": re.sub(r"\s*\[\d*\]$", "", c), "array": c.endswith("]"),
                "text": d["type"]}
    ret = canon(split_func(d["type"]), tds)
    ps = [strip_top_const(canon(p, tds)) for p in d["params"]]
    if ps == ["void"]:
        ps = []
    return {"ret": ret, "params": ps, "variadic": d["variadic"], "text": d["type"]}


def key_of(s):
    if "ret" in s:
        return (s["ret"], tuple(s["params"]), s["variadic"])
    t = re.sub(r"\[\d*\]$", "[]", s["type"])
    return (t,)


def scalar(t):
    return SCALAR.get(t)


def classify(a, b):
    """Rank of the worst difference between two signatures (lower is worse) and its words."""
    if "type" in a:
        if a["array"] != b["array"]:
            return 0, "array vs scalar"
        sa, sb = scalar(a["base"]), scalar(b["base"])
        if sa and sb and sa[0] != sb[0]:
            return 0, "object size"
        if sa and sb and sa != sb:
            return 3 if sa[1] != sb[1] and 3 not in (sa[1], sb[1]) else 0, "object sign" if 3 not in (sa[1], sb[1]) else "object float/int"
        if sa and sb:
            return 6, "object spelling"
        return 5, "object type"
    if (a["ret"] == "void") != (b["ret"] == "void"):
        return 1, "void vs value return"
    if len(a["params"]) != len(b["params"]) or a["variadic"] != b["variadic"]:
        return 2, "parameter count"
    worst = (9, "")
    pairs = [("return", a["ret"], b["ret"])] + [(f"param {i + 1}", x, y) for i, (x, y) in enumerate(zip(a["params"], b["params"]))]
    for what, x, y in pairs:
        if x == y:
            continue
        sx, sy = scalar(x), scalar(y)
        if sx and sy:
            r = (3, f"{what} width/sign") if sx != sy and (sx[0] != sy[0] or sx[1] != sy[1]) else (6, f"{what} spelling")
            if 3 in (sx[1], sy[1]) and sx[1] != sy[1]:
                r = (1, f"{what} float vs int")
        elif (x.endswith("*") or x.endswith("]")) != (y.endswith("*") or y.endswith("]")):
            r = (3, f"{what} pointer vs value")
        elif what == "return":
            r = (4, "return type")
        else:
            r = (5, f"{what} pointer target")
        worst = min(worst, r)
    return worst


# ---------------------------------------------------------------- asm side

ASM_INSN = re.compile(r"^\s*/\*[^*]*\*/\s+(\S+)\s*(.*)$")
STORES = {"sb", "sh", "sw", "sd", "sq", "swc1", "sdc1", "swl", "swr", "sdl", "sdr", "mtc1", "ctc1", "sqc2"}
BRANCH = re.compile(r"^(b\w*|j|jr|jalr)$")


def asm_functions():
    funcs = {}
    for f in (ROOT / "asm").glob("*matchings/**/*.s"):
        lines = f.read_text(errors="replace").splitlines()
        cur = None
        for l in lines:
            m = re.match(r"\s*glabel (\w+)", l)
            if m:
                cur = m.group(1)
                funcs.setdefault(cur, [])
                continue
            m = ASM_INSN.match(l)
            if m and cur:
                ops = [o.strip() for o in re.split(r",(?![^()]*\))", m.group(2))] if m.group(2) else []
                funcs[cur].append((m.group(1), ops))
    return funcs


def reg_in(op, r):
    return re.search(rf"\{r}\b", op) is not None


def ret_use(funcs, name):
    """Callers that read $v0/$f0 after `jal name` before writing it (a tail return counts)."""
    used = total = 0
    for caller, ins in funcs.items():
        for i, (mn, ops) in enumerate(ins):
            if mn != "jal" or not ops or ops[0] != name:
                continue
            total += 1
            j, verdict = i + 2, None
            while j < len(ins) and j < i + 40 and verdict is None:
                m, o = ins[j]
                for r in ("$v0", "$f0"):
                    reads = [x for x in (o if m in STORES or BRANCH.match(m) else o[1:]) if reg_in(x, r)]
                    if reads:
                        verdict = True
                    elif o and reg_in(o[0], r) and m not in STORES and not BRANCH.match(m):
                        verdict = verdict if verdict is not None else False
                if m == "jr" and o == ["$ra"] and verdict is None:
                    verdict = True              # returns the callee's value or leaves it in $v0
                if verdict is None and (BRANCH.match(m) or m == "jal"):
                    verdict = False if m == "jal" else None
                    break
                j += 1
            used += bool(verdict)
    return used, total


# ---------------------------------------------------------------- headers

def header_hints(by_sym, records, asm_owner):
    """name -> (header, why): the header declaring most of the defining unit's symbols, else one
    defining a type in the signature; and name -> defining unit."""
    hdr_syms = defaultdict(set)
    def_unit = dict(asm_owner)
    for name, ds in by_sym.items():
        for (f, l, _), (d, s, u) in ds.items():
            if f.startswith("include/"):
                hdr_syms[f].add(name)
            if d["def"] and f.startswith("src/"):
                def_unit[name] = Path(f).stem
    unit_syms = defaultdict(set)
    for n, u in def_unit.items():
        unit_syms[u].add(n)

    def hint_of(name):
        u = def_unit.get(name)
        if u:
            best = max(hdr_syms.items(), key=lambda kv: len(kv[1] & unit_syms[u]), default=(None, set()))
            if best[0] and best[1] & unit_syms[u]:
                return best[0], f"declares {len(best[1] & unit_syms[u])} of {u}'s symbols"
        s = next(iter(by_sym[name].values()))[1]
        for w in re.findall(r"[A-Za-z_]\w*", s["text"]):
            if w in records:
                return records[w], f"defines {w}"
        return None
    return hint_of, def_unit


def includes(path, seen=None):
    """Every file `path` includes with "..." (transitively), as paths relative to ROOT."""
    seen = set() if seen is None else seen
    p = ROOT / path
    if not p.exists():
        return seen
    for m in re.finditer(r'^\s*#\s*include\s+"([^"]+)"', p.read_text(errors="replace"), re.M):
        for base in ("include/", path.rsplit("/", 1)[0] + "/"):
            q = base + m.group(1)
            if (ROOT / q).exists():
                if q not in seen:
                    seen.add(q)
                    includes(q, seen)
                break
    return seen


# ---------------------------------------------------------------- source edits

class Src:
    """A unit's text, edited line by line with its line endings kept."""
    cache = {}

    @classmethod
    def get(cls, path):
        if path not in cls.cache:
            cls.cache[path] = cls(path)
        return cls.cache[path]

    def __init__(self, path):
        self.path = path
        self.lines = (ROOT / path).read_bytes().decode("utf-8", "surrogateescape").splitlines(keepends=True)
        self.dirty = False

    def code(self):
        """The text with comments and strings blanked (same offsets)."""
        t = "".join(self.lines)
        return re.sub(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"',
                      lambda m: re.sub(r"[^\n]", " ", m.group(0)), t, flags=re.S)

    def save(self):
        if self.dirty:
            (ROOT / self.path).write_bytes("".join(self.lines).encode("utf-8", "surrogateescape"))


def value_ignored(src, name, decl_lines):
    """True when every use of `name` in the unit (outside its declarations) is a call statement."""
    code = src.code()
    starts = [0]
    for l in src.lines:
        starts.append(starts[-1] + len(l))
    for m in re.finditer(rf"\b{re.escape(name)}\b", code):
        line = next(i for i in range(len(starts) - 1) if starts[i + 1] > m.start()) + 1
        if line in decl_lines:
            continue
        before = code[:m.start()].rstrip()
        if not (before == "" or before[-1] in ";{}:)" or re.search(r"\belse$", before)):
            return False
        if before.endswith(")") and re.search(r"\b(?:sizeof|return)\s*\($|\(\s*\w+\s*\*?\s*\)$", before):
            return False                        # a cast or sizeof, not the end of an if/while/for head
        i = m.end()
        while i < len(code) and code[i].isspace():
            i += 1
        if i >= len(code) or code[i] != "(":
            return False                        # the address, not a call
        depth = 0
        while i < len(code):
            depth += {"(": 1, ")": -1}.get(code[i], 0)
            i += 1
            if depth == 0:
                break
        if code[i:].lstrip()[:1] != ";":
            return False
    return True


KEYWORDS = {"const", "volatile", "unsigned", "signed", "struct", "union", "class", "enum"} | \
    {w for k in SCALAR for w in k.split()} | {"void"}


def ret_text(d):
    return re.sub(r"\s+", " ", split_func(d["type"])).strip()


def proto_ret_re(name):
    return re.compile(rf'^(\s*(?:extern\s+"C"\s+|extern\s+)?)((?:[A-Za-z_]\w*\s*)+\**\s*?)(\s*)\b{re.escape(name)}\s*\(')


def fix_returns(by_sym, infos, skip, dry):
    """Give a unit's prototype its C definition's return type where every call in the unit ignores
    the value (ruling protocheck1). A definition `s32 ()` (a placeholder) is left alone."""
    done = skipped = 0
    for name in sorted(by_sym):
        ds = by_sym[name]
        defs = [(d, s) for (f, l, k), (d, s, u) in ds.items() if d["def"] and d["kind"] == "func"]
        if not defs or len({key_of(s) for d, s in defs}) > 1:
            continue
        dd, dsig = defs[0]
        if dsig["ret"] == "int" and not dsig["params"] and not dsig["variadic"]:
            continue                            # an `s32 ()` placeholder
        new = ret_text(dd)
        for (f, l, k), (d, s, u) in sorted(ds.items(), key=lambda kv: kv[0][:2]):
            if d["def"] or s.get("ret") == dsig["ret"] or not re.match(r"src/game/\w+\.c$", f):
                continue
            why = None
            unit = Path(f).stem
            if unit in skip:
                why = "unit skipped"
            words = set(re.findall(r"[A-Za-z_]\w*", new)) - KEYWORDS
            info = infos.get(unit, {})
            if not why and any(w not in info.get("typedefs", {}) and w not in info.get("records", {}) for w in words):
                why = f"{new!r} not known in the unit"
            src = Src.get(f)
            line = src.lines[l - 1]
            m = proto_ret_re(name).match(line)
            if not why and (not m or re.search(r"\b(static|inline|typedef)\b", m.group(2))):
                why = "line not a one-line prototype"
            decl_lines = {x[1] for x in ds if x[0] == f}
            if not why and not value_ignored(src, name, decl_lines):
                why = "a use reads the value"
            if why:
                skipped += 1
                print(f"  keep {name} {unit}:{l}: {why}")
                continue
            sep = "" if new.endswith("*") else " "
            src.lines[l - 1] = m.group(1) + new + sep + line[m.end(3):]
            src.dirty = True
            done += 1
            print(f"  fix  {name} {unit}:{l}: {m.group(2).strip()} -> {new}")
    if not dry:
        for s in Src.cache.values():
            s.save()
    print(f"protocheck --fix-returns: {done} prototypes {'would change' if dry else 'changed'}, {skipped} kept")


def def_signature(d):
    """The definition's own text from its return type to the closing parenthesis, one line."""
    src = Src.get(d["file"])
    text = "".join(src.lines[d["line"] - 1:d["line"] + 8])
    m = re.search(rf'^\s*(?:extern\s+"C"\s+)?(.*?\b{re.escape(d["name"])}\s*\()', text, re.M)
    if not m:
        return None
    i, depth = m.end() - 1, 0
    while i < len(text):
        depth += {"(": 1, ")": -1}.get(text[i], 0)
        i += 1
        if depth == 0:
            break
    return re.sub(r"\s+", " ", m.group(1) + text[m.end():i]).replace("( ", "(").replace(" )", ")") + ";"


def add_header_decl(header, line):
    src = Src.get(header)
    opens = [i for i, l in enumerate(src.lines) if re.match(r'\s*extern\s+"C"\s*\{', l)]
    nl = "\r\n" if src.lines and src.lines[0].endswith("\r\n") else "\n"
    if opens:
        depth, close = 0, None
        for i in range(opens[-1], len(src.lines)):
            depth += src.lines[i].count("{") - src.lines[i].count("}")
            if depth == 0:
                close = i
                break
        if re.match(r"\s*#\s*if(def)?\s+(defined\s*\(?\s*)?__cplusplus", src.lines[close - 1]):
            close -= 1                          # the brace inside `#ifdef __cplusplus`
        while close - 1 > opens[-1] and not src.lines[close - 1].strip():
            close -= 1                          # above the blank lines before the brace
        src.lines.insert(close, line + nl)
    else:
        end = max(i for i, l in enumerate(src.lines) if l.startswith("#endif"))
        src.lines[end:end] = [f'extern "C" {{{nl}', line + nl, f"}}{nl}", nl]
    src.dirty = True


def header_declares(header, name):
    """The header's declaration lines (comments blanked) that name `name`, or []."""
    code = blank_comments(Src.get(header).lines)
    return [c.strip() for c in code if re.search(rf"\b{re.escape(name)}\b", c) and c.rstrip().endswith(";")]


def blank_comments(lines):
    """`lines` (None for a deleted line) with comments and strings blanked, one entry per line."""
    t = "".join("\n" if l is None else l for l in lines)
    t = re.sub(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"', lambda m: re.sub(r"[^\n]", " ", m.group(0)), t, flags=re.S)
    return t.split("\n")[:len(lines)]


def top_level(code):
    """For each line: True when it starts outside every `#if` block and every brace."""
    out, pp, brace = [], 0, 0
    for c in code:
        out.append(pp == 0 and brace == 0)
        s = c.strip()
        if re.match(r"#\s*if", s):
            pp += 1
        elif re.match(r"#\s*endif", s):
            pp -= 1
        elif not s.startswith("#"):
            brace += c.count("{") - c.count("}")
    return out


def first_use(src, names):
    """Index of the first line (comments blanked, deleted lines skipped) that names one of `names`."""
    pat = re.compile(r"\b(?:" + "|".join(re.escape(n) for n in names) + r")\b")
    for i, c in enumerate(blank_comments(src.lines)):
        if src.lines[i] is not None and pat.search(c):
            return i
    return len(src.lines)


def include_line(src, header):
    """Index of the unit's first `#include` that reaches `header` (directly or through others)."""
    for i, l in enumerate(src.lines):
        m = l and re.match(r'\s*#\s*include\s+"([^"]+)"', l)
        if m:
            q = "include/" + m.group(1)
            if q == header or header in includes(q):
                return i
    return None


def add_include(path, header, names):
    """Include `header` above the first use of `names` (decl1: after the unit's last include, a
    guarded draft above it broke `ninja -k 0`): after the last top-level `#include` above that
    use, or on the last top-level line before it when no include is above it."""
    src = Src.get(path)
    top = top_level(blank_comments(src.lines))
    use = first_use(src, names)
    inc = [i for i in range(min(use, len(top))) if top[i] and src.lines[i] and src.lines[i].startswith("#include")]
    if inc:
        at = inc[-1] + 1
    else:
        at = max((i for i in range(min(use + 1, len(top))) if top[i]), default=0)
    ref = next((l for l in src.lines if l), "\n")
    nl = "\r\n" if ref.endswith("\r\n") else "\n"
    src.lines.insert(at, f'#include "{header[len("include/"):]}"{nl}')
    src.dirty = True
    return at


def hoist(a, by_sym, records, asm_owner):
    """Move a repeated prototype into a header with the definition's signature; delete the
    unit-local copies that agree with it; list the ones that disagree (they stay)."""
    hint_of, def_unit = header_hints(by_sym, records, asm_owner)
    skip, noinc = set(a.skip), set(a.no_include) | set(a.skip)
    need_inc = defaultdict(set)
    # A unit that declares a name of the header (or one being hoisted) differently can't include it
    # (C++ refuses two extern "C" declarations with different types): --add-include leaves it alone.
    clash = defaultdict(set)
    for name, ds in by_sym.items():
        hk = {k[2] for k in ds if a.header and k[0] == a.header}
        dk = {k[2] for k, (d, s, u) in ds.items() if d["def"]}
        if not hk and name not in a.hoist:
            continue
        want = next(iter(hk or dk or {None}))
        for (f, l, k), (d, s, u) in ds.items():
            if want is not None and f.startswith("src/") and not d["def"] and k != want:
                clash[Path(f).stem].add(name)
    for unit in sorted(clash):
        if a.add_include and unit not in noinc:
            print(f"no include in {unit}: declares {' '.join(sorted(clash[unit]))} differently")
    noinc |= set(clash)
    for name in a.hoist:
        ds = by_sym.get(name)
        if not ds:
            print(f"{name}: not declared")
            continue
        heads = sorted({k[0] for k in ds if k[0].startswith("include/")})
        there = heads == [a.header]             # already in --header: only drop copies, add includes
        if heads and not there:
            print(f"{name}: already in a header: {heads}")
            continue
        defs = [(k, d) for k, (d, s, u) in ds.items() if d["def"]]
        if defs:
            want = defs[0][0][2]
            line = def_signature(defs[0][1])
        elif len({k[2] for k in ds}) == 1:
            want = next(iter(ds))[2]
            d0 = next(iter(ds.values()))[0]
            line = Src.get(d0["file"]).lines[d0["line"] - 1].strip()
            line = re.sub(r'^extern\s+"C"\s+', "", line)
        else:
            print(f"{name}: no C definition and the declarations disagree")
            continue
        if not line or not line.endswith(";"):
            print(f"{name}: cannot read the definition's signature")
            continue
        if ds[next(iter(ds))][0]["kind"] == "obj" and not line.startswith("extern"):
            line = "extern " + line
        header = a.header or (hint_of(name) or (None,))[0]
        if not header:
            print(f"{name}: no header suggested (give --header)")
            continue
        drop, keep, conflict = [], [], []
        for (f, l, k), (d, s, u) in sorted(ds.items(), key=lambda kv: kv[0][:2]):
            if d["def"] or not f.startswith("src/"):
                continue
            unit = Path(f).stem
            has = header in includes(f)
            if k != want:
                (conflict if has else keep).append(f"{unit}:{l}")
            elif unit in skip or d["block"]:
                keep.append(f"{unit}:{l}")
            elif has or (a.add_include and unit not in noinc):
                drop.append((f, l, has))
            else:
                keep.append(f"{unit}:{l}(no include)")
        if conflict:
            print(f"{name}: not moved; units that include {header} declare it differently: {' '.join(conflict)}")
            continue
        held = [] if there else header_declares(header, name)
        if held:                                # in the header but no unit includes it (clang never saw it)
            there = True
            if all(re.sub(r"\s+", " ", h) != line for h in held):
                print(f"{name}: {header} already declares it as `{held[0]}` (left; check it against: {line})")
        print(f"{name} -> {header}: {line}" + (" (already there)" if there else ""))
        if not there:
            add_header_decl(header, line)
        dropped = []
        for f, l, has in drop:
            src = Src.get(f)
            if not re.search(rf"\b{re.escape(name)}\b", src.lines[l - 1] or "") or not src.lines[l - 1].rstrip().endswith(";"):
                print(f"  keep {Path(f).stem}:{l}: not a one-line declaration")
                continue
            old, src.lines[l - 1] = src.lines[l - 1], None
            if has:                             # the include must come before the first use
                at, use = include_line(src, header), first_use(src, [name])
                if at is not None and at > use:
                    if not (a.add_include and Path(f).stem not in noinc):
                        src.lines[l - 1] = old
                        print(f"  keep {Path(f).stem}:{l}: {header} is included at line {at + 1}, after a use at {use + 1}")
                        continue
                    has = False
            if not has:
                need_inc[(f, header)].add(name)
            src.dirty = True
            dropped.append(f)
        print(f"  dropped {len(dropped)}: {' '.join(Path(f).stem for f in dropped)}")
        if keep:
            print(f"  kept (disagree, block scope, skipped or no include): {' '.join(keep)}")
    for (f, header), names in sorted(need_inc.items()):
        at = add_include(f, header, sorted(names))
        print(f"include {header} in {Path(f).stem} at line {at + 1}")
    for src in Src.cache.values():
        src.lines = [x for x in src.lines if x is not None]
        if not a.dry_run:
            src.save()
    return 0


# ---------------------------------------------------------------- access widths

LOADS = {"lb": (1, "s"), "lbu": (1, "u"), "lh": (2, "s"), "lhu": (2, "u"), "lw": (4, "w"), "lwu": (4, "u"),
         "lwc1": (4, "f"), "ld": (8, "w"), "ldc1": (8, "f"), "lq": (16, "w"), "lqc2": (16, "w")}
STORE_W = {"sb": 1, "sh": 2, "sw": 4, "swc1": 4, "sd": 8, "sdc1": 8, "sq": 16, "sqc2": 16}


def widths(by_sym, out):
    """For globals with no C definition: the asm's load and store widths at the symbol (offset 0
    for a scalar, any offset for an array) against each declared scalar type."""
    acc = defaultdict(lambda: defaultdict(int))     # name -> {(mnemonic, offset): count}
    pat = re.compile(r"%(?:lo|gp_rel)\((\w+)(?:\s*\+\s*(0x[0-9A-Fa-f]+|\d+))?\)\(")
    for f in (ROOT / "asm").glob("*matchings/**/*.s"):
        for l in f.read_text(errors="replace").splitlines():
            m = ASM_INSN.match(l)
            if not m or (m.group(1) not in LOADS and m.group(1) not in STORE_W):
                continue
            r = pat.search(m.group(2))
            if r:
                acc[r.group(1)][(m.group(1), int(r.group(2) or "0", 0))] += 1
    lines, checked = [], 0
    for name in sorted(by_sym):
        ds = by_sym[name]
        if any(d["def"] for d, s, u in ds.values()) or ds[next(iter(ds))][0]["kind"] != "obj" or name not in acc:
            continue
        seen = acc[name]
        checked += 1
        bad = []
        for (f, l, k), (d, s, u) in sorted(ds.items(), key=lambda kv: kv[0][:2]):
            base = s["base"]
            sc = scalar(base) or ((4, 2) if base.endswith("*") else None)
            if not sc:
                continue
            size, kind = sc

            def ok(mn, off):
                if not s["array"] and off != 0:
                    return None
                if s["array"] and off % size:
                    return None
                w = STORE_W[mn] if mn in STORE_W else LOADS[mn][0]
                if s["array"] and w > size:
                    return None                 # a block copy of the array
                if mn in STORE_W:
                    return w == size and (mn not in ("swc1", "sdc1") or kind == 3)
                k2 = LOADS[mn][1]
                if w != size:
                    return False
                if kind == 3:
                    return k2 in "fw"           # a float is copied or stored as 0 with lw/sw
                return k2 == "w" or (k2 == "s") == (kind in (0, 1))
            verdicts = [ok(mn, off) for (mn, off) in seen]
            if any(v is not None for v in verdicts) and not any(verdicts):
                bad.append(f"{Path(f).name}:{l} {s['text']}")
        if bad:
            ops = " ".join(f"{mn}{'+' + hex(off) if off else ''}x{n}" for (mn, off), n in sorted(seen.items()))
            lines.append(f"{name}: asm {ops}\n    no access agrees: " + ", ".join(bad))
    text = f"ACCESS WIDTHS ({len(lines)} of {checked} asm-only globals the asm loads or stores by name: a declaration no access agrees with)\n" + "\n".join(lines) + "\n"
    if out:
        Path(out).write_text(text)
        print(f"protocheck --widths: {len(lines)} globals -> {out}")
    else:
        sys.stdout.write(text)
    return 0


# ---------------------------------------------------------------- report

def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("units", nargs="*")
    ap.add_argument("--out")
    ap.add_argument("--sym", nargs="*", default=[])
    ap.add_argument("--min-units", type=int, default=3)
    ap.add_argument("--fix-returns", action="store_true")
    ap.add_argument("--hoist", nargs="+", metavar="NAME")
    ap.add_argument("--header", help="--hoist: this header instead of the suggested one")
    ap.add_argument("--add-include", action="store_true", help="--hoist: include the header where it is missing")
    ap.add_argument("--skip", nargs="*", default=[], metavar="UNIT", help="units the fixes leave alone")
    ap.add_argument("--no-include", nargs="*", default=[], metavar="UNIT", help="units --add-include leaves alone")
    ap.add_argument("--widths", action="store_true")
    ap.add_argument("--dry-run", action="store_true")
    a = ap.parse_args(argv)
    srcs = clangast.units() if a.fix_returns or a.hoist or a.widths or not a.units else \
        [clangast.unit_source(u) for u in a.units]

    infos = [unit_info(s) for s in srcs]
    by_sym = defaultdict(dict)            # name -> {(file, line): (decl, sig, unit)}
    records = {}
    for info in infos:
        records.update({k: v for k, v in info["records"].items() if v and v.startswith("include/")})
        for d in info["decls"]:
            if not d["file"] or not (d["file"].startswith("src/") or d["file"].startswith("include/")):
                continue
            s = sig(d, info["typedefs"])
            k = (d["file"], d["line"], key_of(s))
            by_sym[d["name"]].setdefault(k, (d, s, info["unit"]))

    asm_owner = {}
    for f in (ROOT / "src").rglob("*.c"):
        for m in re.finditer(r'INCLUDE_ASM\("asm/\w*matchings/[\w/]+/(\w+)",\s*(\w+)\)', f.read_text(errors="replace")):
            asm_owner[m.group(2)] = m.group(1)
    funcs = None
    if a.fix_returns:
        return fix_returns(by_sym, {i["unit"]: i for i in infos}, set(a.skip), a.dry_run)
    if a.hoist:
        return hoist(a, by_sym, records, asm_owner)
    if a.widths:
        return widths(by_sym, a.out)

    lines = []
    out = lines.append
    mism = []
    for name, ds in by_sym.items():
        if a.sym and name not in a.sym:
            continue
        keys = {k[2] for k in ds}
        if len(keys) < 2:
            continue
        vals = list(ds.values())
        groups = defaultdict(list)
        for d, s, u in vals:
            groups[key_of(s)].append((d, s, u))
        gl = list(groups.values())
        worst = min(classify(x[0][1], y[0][1]) for i, x in enumerate(gl) for y in gl[i + 1:])
        if worst[0] >= 9:
            continue
        mism.append((worst, name, gl))
    mism.sort(key=lambda m: (m[0][0], m[1]))
    out(f"MISMATCHES ({len(mism)})")
    for (rank, why), name, gl in mism:
        defkey = next((key_of(s) for g in gl for d, s, u in g if d["def"]), None)
        extra = ""
        if gl[0][0][1].get("ret") is not None and defkey is None:
            if funcs is None:
                funcs = asm_functions()
            if name in funcs:
                u, t = ret_use(funcs, name)
                extra = f"  ret: used {u}/{t} (asm-only{', owner ' + asm_owner[name] if name in asm_owner else ''})"
        out(f"\n[{rank}] {name}: {why}{extra}")
        for g in sorted(gl, key=lambda g: -len(g)):
            d, s, u = g[0]
            mark = "=def " if defkey is not None and key_of(s) == defkey else "     "
            locs = ", ".join(f"{x[0]['file'].split('/')[-1]}:{x[0]['line']}{'(block)' if x[0]['block'] else ''}"
                             for x in sorted(g, key=lambda x: (x[0]['file'], x[0]['line'])))
            out(f"  {mark}{s['text']:<44} [{' / '.join(map(str, key_of(s)))}]")
            out(f"         {locs}")

    # repeats
    hint_of, def_unit = header_hints(by_sym, records, asm_owner)
    rep = []
    for name, ds in by_sym.items():
        if a.sym and name not in a.sym:
            continue
        files = {k[0] for k in ds}
        if any(f.startswith("include/") for f in files):
            continue
        units = {Path(f).stem for f in files if f.startswith("src/") and not ds[next(k for k in ds if k[0] == f)][0]["def"]}
        if len(units) < a.min_units:
            continue
        h = hint_of(name)
        hint = f"{h[0]} ({h[1]})" if h else ""
        u = def_unit.get(name)
        rep.append((-len(units), name, u or "?", sorted(units), hint or "-"))
    rep.sort()
    out(f"\nREPEATS ({len(rep)}): declared in {a.min_units}+ units, in no header")
    for n, name, u, units, hint in rep:
        out(f"  {name:<36} {-n:>2} units  def {u:<12} -> {hint}")
        out(f"      {' '.join(units)}")
    errs = [(i["unit"], len(i["errors"])) for i in infos if i["errors"]]
    if errs:
        out("\nclang errors (declarations clang lost are not seen): " + ", ".join(f"{u} {n}" for u, n in errs))
    text = "\n".join(lines) + "\n"
    if a.out:
        Path(a.out).write_text(text)
        print(f"protocheck: {len(mism)} mismatches, {len(rep)} repeats -> {a.out}")
    else:
        sys.stdout.write(text)


if __name__ == "__main__":
    main(sys.argv[1:])
