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
VERSION = 3
SCALAR = {"char": (1, 0), "signed char": (1, 1), "unsigned char": (1, 2), "bool": (1, 2), "_Bool": (1, 2),
          "short": (2, 1), "unsigned short": (2, 2), "int": (4, 1), "unsigned int": (4, 2),
          "long": (4, 1), "unsigned long": (4, 2), "long long": (8, 1), "unsigned long long": (8, 2),
          "float": (4, 3), "double": (8, 3), "__int128": (16, 1), "unsigned __int128": (16, 2)}
SPELL = {"unsigned": "unsigned int", "signed": "int", "signed int": "int", "short int": "short",
         "unsigned short int": "unsigned short", "long int": "long", "long long int": "long long",
         "unsigned long int": "unsigned long", "unsigned long long int": "unsigned long long",
         "signed short": "short", "signed long": "long"}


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

    def walk(n, infunc):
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
                    d["def"] = not infunc and sc != "extern"
                decls.append(d)
        if kind in ("ClassTemplateDecl", "FunctionTemplateDecl", "CXXRecordDecl", "ClassTemplateSpecializationDecl", "ClassTemplatePartialSpecializationDecl"):
            infunc = "skip"
        elif kind in clangast.FUNC_KINDS and infunc != "skip":
            infunc = "func"
        for c in inner:
            walk(c, infunc)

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


# ---------------------------------------------------------------- report

def main(argv):
    ap = argparse.ArgumentParser()
    ap.add_argument("units", nargs="*")
    ap.add_argument("--out")
    ap.add_argument("--sym", nargs="*", default=[])
    ap.add_argument("--min-units", type=int, default=3)
    a = ap.parse_args(argv)
    srcs = [clangast.unit_source(u) for u in a.units] if a.units else clangast.units()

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
    hdr_syms = defaultdict(set)
    for name, ds in by_sym.items():
        for (f, l, _), (d, s, u) in ds.items():
            if f.startswith("include/"):
                hdr_syms[f].add(name)
    def_unit = dict(asm_owner)
    for name, ds in by_sym.items():
        for (f, l, _), (d, s, u) in ds.items():
            if d["def"] and f.startswith("src/"):
                def_unit[name] = Path(f).stem
    unit_syms = defaultdict(set)
    for n, u in def_unit.items():
        unit_syms[u].add(n)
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
        hint = ""
        u = def_unit.get(name)
        if u:
            best = max(hdr_syms.items(), key=lambda kv: len(kv[1] & unit_syms[u]), default=(None, set()))
            if best[0] and best[1] & unit_syms[u]:
                hint = f"{best[0]} (declares {len(best[1] & unit_syms[u])} of {u}'s symbols)"
        if not hint:
            s = next(iter(ds.values()))[1]
            for w in re.findall(r"[A-Za-z_]\w*", s["text"]):
                if w in records:
                    hint = f"{records[w]} (defines {w})"
                    break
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
