#!/usr/bin/env python3
"""Parse the units with clang's front end, for the readability tools (never a build step).

    python tools/clangast.py [UNIT ...]       # parse (default: every game and CW unit), print errors
    python tools/clangast.py --layout UNIT    # print clang's record layouts for a unit

Each unit is parsed with `clang++ -fsyntax-only -Xclang -ast-dump=json` for the PS2's sizes
(--target=mips64el-unknown-elf -mabi=n32: 32-bit pointers and long, 8-byte long long, a 16-byte
__int128 for the runtime's quadwords), as C or C++ by config/cflags.txt, with -DNON_MATCHING (the
guarded bodies are C, their #else is only INCLUDE_ASM), -Iinclude -Isrc and tools/clang_shim.h
by -include. The JSON is distilled to the records, fields and member references the tools need
and cached in build/clangast/<unit>-<hash>.json, keyed by the source, the shim and every header.
clang comes from $CLANG, else clang++ on PATH.
"""
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CACHE = ROOT / "build" / "clangast"
SHIM = ROOT / "tools" / "clang_shim.h"
VERSION = 4                 # of the distilled format
TARGET = ["--target=mips64el-unknown-elf", "-mabi=n32"]
RECORD_KINDS = ("RecordDecl", "CXXRecordDecl", "ClassTemplateSpecializationDecl")
FUNC_KINDS = ("FunctionDecl", "CXXMethodDecl", "CXXConstructorDecl", "CXXDestructorDecl", "CXXConversionDecl")


def clang():
    c = os.environ.get("CLANG") or shutil.which("clang++")
    if not c:
        sys.exit("clangast: clang++ not found: set CLANG to clang++ (18.x) or put it on PATH")
    return c


def units():
    return sorted(p for d in ("game", "cw") for p in (ROOT / "src" / d).glob("*.c"))


def unit_source(u):
    p = Path(u)
    if p.suffix == ".c" and (ROOT / p).exists():
        return (ROOT / p).resolve()
    hits = [s for s in units() if s.stem == p.name or s.stem == p.name.split("/")[-1]]
    if not hits:
        sys.exit(f"clangast: no unit {u}")
    return hits[0]


def cflags(src):
    rel = src.relative_to(ROOT).as_posix()
    for line in (ROOT / "config" / "cflags.txt").read_text().splitlines():
        f = line.split()
        if f and f[0] == rel:
            return f[2:]
    return []


def command(src, extra=()):
    fl = cflags(src)
    lang = "c" if "-lang" in fl and fl[fl.index("-lang") + 1] == "c" else "c++"
    cmd = [clang(), *TARGET, "-x", lang, "-std=gnu99" if lang == "c" else "-std=gnu++14",
           "-fsyntax-only", "-w", "-ferror-limit=0", "-fno-color-diagnostics",
           "-Iinclude", "-Isrc", "-DNON_MATCHING", "-include", SHIM.relative_to(ROOT).as_posix()]
    cmd += [f for f in fl if f.startswith("-D")]
    cmd += list(extra)
    return cmd + [src.relative_to(ROOT).as_posix()]


_HEADS = None


def key(src):
    global _HEADS
    if _HEADS is None:
        h = hashlib.sha1(f"v{VERSION}".encode())
        for p in sorted((ROOT / "include").rglob("*.h")) + [SHIM, Path(__file__)]:
            h.update(p.as_posix().encode() + p.read_bytes())
        _HEADS = h.hexdigest()
    return hashlib.sha1(_HEADS.encode() + src.read_bytes() + " ".join(cflags(src)).encode()).hexdigest()[:16]


def run(src, extra=()):
    r = subprocess.run(command(src, extra) [:-1] + ["-Xclang", "-ast-dump=json", command(src)[-1]],
                       cwd=ROOT, capture_output=True)
    errs = [l for l in r.stderr.decode(errors="replace").splitlines() if ": error:" in l or "fatal error:" in l]
    return r.stdout, errs


def parse(src):
    """The distilled AST of one unit (cached)."""
    k = key(src)
    out = CACHE / f"{src.stem}-{k}.json"
    if out.exists():
        return json.loads(out.read_text())
    raw, errs = run(src)
    extra = []
    # MWCC accepts templates inside extern "C" { }; clang refuses. A header that clang refuses
    # for that is included first, by -include, so its guard skips the later include.
    heads = sorted({m.group(1) for e in errs for m in [re.match(r"(include/[\w/.]+\.h):\d+:\d+: error: templates must have C\+\+ linkage", e)] if m})
    if heads:
        extra = [a for h in heads for a in ("-include", h[len("include/"):])]
        raw, errs = run(src, extra)
    d = distill(json.loads(raw))
    d.update(unit=src.stem, src=src.relative_to(ROOT).as_posix(), errors=errs, preinclude=extra)
    CACHE.mkdir(parents=True, exist_ok=True)
    for old in CACHE.glob(f"{src.stem}-*.json"):
        old.unlink()
    out.write_text(json.dumps(d))
    return d


def norm(f):
    return Path(f).as_posix() if f else f


def distill(ast):
    """Walk the JSON in its own order (file and line are written only when they change)."""
    last = {"file": None, "line": None}
    records, fields, refs, typedefs, inits = {}, {}, [], {}, []

    def loc(l):
        if not l:
            return None
        if "spellingLoc" in l:
            s = loc(l["spellingLoc"])
            e = loc(l["expansionLoc"])
            return dict(s, macro=True, exp=e) if s else e
        if "offset" not in l:
            return None
        if "file" in l:
            last["file"] = norm(l["file"])
        if "line" in l:
            last["line"] = l["line"]
        return {"file": last["file"], "line": last["line"], "col": l.get("col"), "offset": l["offset"],
                "tokLen": l.get("tokLen", 0)}

    def walk(n, rec, func):
        here = None
        rng = None
        for k, v in n.items():
            if k == "loc":
                here = loc(v)
            elif k == "range":
                rng = (loc(v.get("begin")), loc(v.get("end")))
            elif k == "inner":
                break
        kind = n.get("kind")
        if kind in RECORD_KINDS and not n.get("isImplicit"):
            rid = n["id"]
            if n.get("completeDefinition"):
                records[rid] = {"name": n.get("name", ""), "tag": n.get("tagUsed"), "loc": here,
                                "parent": rec, "end": rng[1] if rng else None}
            rec = rid
        elif kind == "FieldDecl" and rec is not None:
            fields[n["id"]] = {"name": n.get("name", ""), "record": rec, "loc": here,
                               "type": n.get("type", {}).get("qualType")}
        elif kind == "TypedefDecl" or kind == "TypeAliasDecl":
            t = n.get("inner", [{}])[0]
            while t.get("kind") in ("ElaboratedType", "QualType"):
                t = (t.get("inner") or [{}])[0]
            if t.get("kind") == "RecordType":
                typedefs.setdefault(n["name"], []).append(t["decl"]["id"])
            elif t.get("kind") == "TypedefType":
                typedefs.setdefault(n["name"], []).append("typedef:" + t["decl"]["name"])
        elif kind in FUNC_KINDS and "inner" in n:
            func = n.get("name")
            if kind != "FunctionDecl" and rec in records and records[rec]["name"]:
                func = records[rec]["name"] + "::" + func
        elif kind == "MemberExpr" and rng and rng[1] and n.get("name"):
            here = rng[1]
            refs.append({"field": n.get("referencedMemberDecl"), "loc": here, "func": func,
                         "arrow": n.get("isArrow", False), "name": n.get("name", ""),
                         "implicit": bool(n.get("inner") and n["inner"][0].get("isImplicit")
                                          and n["inner"][0].get("kind") == "CXXThisExpr")})
        elif kind == "DeclRefExpr" and n.get("referencedDecl", {}).get("kind") == "FieldDecl" and here:
            refs.append({"field": n["referencedDecl"]["id"], "loc": here, "func": func, "arrow": False,
                         "name": n["referencedDecl"].get("name", ""), "implicit": False})
        elif kind == "CXXCtorInitializer" and "anyInit" in n:
            inits.append({"field": n["anyInit"]["id"], "func": func, "name": n["anyInit"].get("name", "")})
        if kind in FUNC_KINDS and kind == "CXXConstructorDecl":
            func_loc = rng[0] if rng else here
            for i in n.get("inner", []):
                if i.get("kind") == "CXXCtorInitializer" and "anyInit" in i:
                    inits.append({"field": i["anyInit"]["id"], "func": func, "ctor": func_loc,
                                  "name": i["anyInit"].get("name", "")})
        for c in n.get("inner", []):
            if c.get("kind") == "CXXCtorInitializer":
                walk_tail(c, rec, func)
                continue
            walk(c, rec, func)

    def walk_tail(n, rec, func):
        for c in n.get("inner", []):
            walk(c, rec, func)

    walk(ast, None, None)
    inits = [i for i in inits if "ctor" in i]
    return {"version": VERSION, "records": records, "fields": fields, "refs": refs,
            "typedefs": typedefs, "inits": inits}


def layouts(src):
    """clang's record layouts for a unit: {record name: {"size": n, "fields": [(offset, depth, text)]}}."""
    # -fdump-record-layouts-complete crashes clang 18 on a class template's pattern (igRef<T>), so
    # a probe file includes the unit and takes the sizeof of each named record, which makes plain
    # -fdump-record-layouts lay out (and dump) every one of them.
    d = parse(src)
    recs = d["records"]
    names = set()
    for r in recs.values():
        if not r["name"] or r["tag"] not in ("struct", "class", "union"):
            continue
        p, q = r["parent"], r["name"]
        while p in recs and recs[p]["name"]:
            q = recs[p]["name"] + "::" + q
            p = recs[p]["parent"]
        if p is None or p not in recs:
            names.add((r["tag"], q))
    probe = CACHE / "probe" / f"{src.stem}.cpp"
    probe.parent.mkdir(parents=True, exist_ok=True)
    rel = os.path.relpath(src, probe.parent).replace("\\", "/")
    probe.write_text(f'#include "{rel}"\n' + "".join(
        f"char clangast_probe_{i}[sizeof({t} {n})];\n" for i, (t, n) in enumerate(sorted(names))))
    cmd = command(src, d.get("preinclude", []))
    r = subprocess.run(cmd[:-1] + ["-Xclang", "-fdump-record-layouts", probe.as_posix()], cwd=ROOT,
                       capture_output=True)
    out, cur = {}, None
    for line in r.stdout.decode(errors="replace").splitlines():
        if line.startswith("*** Dumping AST Record Layout"):
            cur = None
            continue
        m = re.match(r"\s*(\d+)(:\d+-\d+)? \| (\s*)(.*)$", line)
        if m and cur is None:
            cur = {"size": None, "fields": [], "head": m.group(4)}
            out.setdefault(m.group(4), []).append(cur)
        elif m:
            # a bit-field's offset is the byte holding its first bit, not its storage unit's
            cur["fields"].append((int(m.group(1)), len(m.group(3)) // 2, ("bitfield " if m.group(2) else "") + m.group(4)))
        else:
            m = re.search(r"\[sizeof=(\d+)", line)
            if m and cur is not None:
                cur["size"] = int(m.group(1))
    return out


def main(argv):
    if argv[:1] == ["--layout"]:
        for name, ls in layouts(unit_source(argv[1])).items():
            for l in ls:
                print(f"{name} size {l['size']:#x}")
                for off, depth, text in l["fields"]:
                    print(f"  {off:#06x} {'  ' * depth}{text}")
        return 0
    todo = [unit_source(u) for u in argv] or units()
    bad = 0
    for s in todo:
        d = parse(s)
        print(f"{s.stem}: {len(d['refs'])} member refs, {len(d['records'])} records, {len(d['errors'])} errors"
              + (f" (pre-included {' '.join(d['preinclude'][1::2])})" if d["preinclude"] else ""))
        for e in d["errors"]:
            print("  " + e)
        bad += bool(d["errors"])
    print(f"{len(todo)} units, {bad} with errors")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
