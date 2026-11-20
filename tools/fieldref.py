#!/usr/bin/env python3
"""Every use of a record's field, resolved by clang (tools/clangast.py), and exact edits from it.

    python tools/fieldref.py TYPE.FIELD ...                 # list declarations and uses
    python tools/fieldref.py --rename TYPE.FIELD NEW [--apply]
    python tools/fieldref.py --path CamNode.pose=cur.pose ... [--apply] [--out FILE]
    python tools/fieldref.py --compare                      # against rename.py on renames.tsv's field rows
    python tools/fieldref.py --layout [UNIT ...]            # offset/size comments against clang's layouts

TYPE is a struct, union or class name or a typedef of one (`typedef struct A B` views too), with
`Outer::Inner` for a nested record and `Outer::member` for an anonymous struct declared with a
member name; an anonymous struct or union without a member name belongs to its parent. TYPE@unit
limits it to that unit. A use is a member expression (`x->f`, `x.f`, an implicit `this->f`), a
pointer to member, or a constructor's mem-initializer, so the object's type is clang's, through
typedefs, arrays, pointers, nested and template types. Edits are dry runs unless --apply.
"""
import re
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import clangast  # noqa: E402

ROOT = clangast.ROOT


class Index:
    """The fields, record names and uses of every parsed unit; fields keyed by their declaration
    (file, byte offset), so a header's field is one field in every unit that includes it."""

    def __init__(self, srcs=None):
        self.decl = {}                      # fkey -> {"name", "loc", "rec": rkey}
        self.rec = {}                       # rkey -> {"names": set, "parent": rkey, "transparent": bool, "units": set}
        self.uses = defaultdict(dict)       # fkey -> {(file, offset): use}
        self.errors = {}
        for s in srcs or clangast.units():
            self.add(clangast.parse(s))

    def add(self, d):
        unit = d["unit"]
        self.errors[unit] = d["errors"]
        recs, fields = d["records"], d["fields"]
        tdefs = defaultdict(set)

        def resolve(name, seen=()):
            for t in d["typedefs"].get(name, ()):
                if t.startswith("typedef:"):
                    if t[8:] not in seen:
                        yield from resolve(t[8:], (*seen, name))
                else:
                    yield t
        for name in d["typedefs"]:
            for rid in resolve(name):
                tdefs[rid].add(name)

        def rkey(rid):
            r = recs[rid]
            return (r["loc"]["file"], r["loc"]["offset"]) if r["loc"] else (unit, rid)
        member_of = {}                      # anonymous rid -> declarator name
        for f in fields.values():
            m = re.search(r"\(unnamed (?:struct|union|class) at ([^)]+)\)|\(anonymous (?:struct|union) at ([^)]+)\)", f["type"] or "")
            if m:
                member_of[(f["record"], tuple((m.group(1) or m.group(2)).rsplit(":", 2)[-2:]))] = f["name"]
        for rid, r in recs.items():
            k = rkey(rid)
            e = self.rec.setdefault(k, {"names": set(), "parent": None, "transparent": False, "units": set()})
            e["units"].add(unit)
            e["key"] = k
            e["names"] |= tdefs.get(rid, set())
            if r["name"]:
                e["names"].add(r["name"])
            if r["parent"] in recs:
                e["parent"] = rkey(r["parent"])
                pn = recs[r["parent"]]["name"] or next(iter(tdefs.get(r["parent"], ())), "")
                lc = (str(r["loc"]["line"]), str(r["loc"]["col"])) if r["loc"] else None
                dn = member_of.get((r["parent"], lc)) if lc else None
                if r["name"] and pn:
                    e["names"].add(f"{pn}::{r['name']}")
                elif not r["name"] and dn and pn:
                    e["names"].add(f"{pn}::{dn}")
                elif not r["name"] and not tdefs.get(rid) and not dn:
                    e["transparent"] = True
        fk = {}
        for fid, f in fields.items():
            if not f["loc"] or f["record"] not in recs:
                continue
            k = (f["loc"]["file"], f["loc"]["offset"])
            fk[fid] = k
            self.decl.setdefault(k, {"name": f["name"], "loc": f["loc"], "rec": rkey(f["record"])})
        for u in d["refs"]:
            if u["field"] in fk:
                l = u["loc"]
                self.uses[fk[u["field"]]].setdefault((l["file"], l["offset"]), dict(u, unit=unit))
        for i in d["inits"]:
            if i["field"] in fk and i.get("ctor"):
                l = ctor_init_loc(i["ctor"], i["name"])
                if l:
                    self.uses[fk[i["field"]]].setdefault((l["file"], l["offset"]), dict(i, loc=l, unit=unit))

    def owners(self, rk):
        """The names a field of record rk answers to (a transparent record's parents' too)."""
        out = set()
        while rk in self.rec:
            out |= self.rec[rk]["names"]
            if not self.rec[rk]["transparent"]:
                break
            rk = self.rec[rk]["parent"]
        return out

    def fields(self, spec):
        """The field keys of TYPE.FIELD (TYPE@unit.FIELD or TYPE.FIELD@unit limit it to one unit)."""
        spec, _, unit = spec.partition("@")
        tname, _, fname = spec.rpartition(".")
        if "@" in tname:
            tname, unit = tname.split("@")
        out = []
        for k, f in self.decl.items():
            if f["name"] == fname and tname in self.owners(f["rec"]):
                if unit and unit not in self.rec[f["rec"]]["units"]:
                    continue
                if unit and Path(self.rec[f["rec"]]["key"][0]).stem != unit:
                    continue                # @unit: that unit's own view (a record its source defines)
                out.append(k)
        return out


_TEXT = {}


def text(f):
    if f not in _TEXT:
        _TEXT[f] = (ROOT / f).read_bytes()
    return _TEXT[f]


def ctor_init_loc(ctor, name):
    """A mem-initializer's name: clang's JSON gives it no location, so find `name(` between the
    constructor's start and its body's brace."""
    if not ctor or not ctor.get("file"):
        return None
    t = text(ctor["file"])
    s = ctor["offset"]
    e = t.find(b"{", s)
    m = re.compile(rb"[:,]\s*(" + re.escape(name.encode()) + rb")\s*\(").search(t, s, e if e > 0 else None)
    if not m:
        return None
    o = m.start(1)
    return {"file": ctor["file"], "offset": o, "line": t.count(b"\n", 0, o) + 1,
            "col": o - t.rfind(b"\n", 0, o), "tokLen": len(name)}


def where(l):
    return f"{l['file']}:{l['line']}:{l['col']}"


def spans(ix, keys, decls=True):
    """[(file, offset, length, kind, use)] of the fields' declarations and uses, checked against the text."""
    out, bad = {}, []
    for k in keys:
        f = ix.decl[k]
        items = ([("decl", f["loc"], None)] if decls else []) + [("use", u["loc"], u) for u in ix.uses[k].values()]
        for kind, l, u in items:
            if l["file"] is None or l["file"].startswith("<"):
                bad.append((kind, l, u, "in a macro's pasted token"))
                continue
            if text(l["file"])[l["offset"]:l["offset"] + len(f["name"])] != f["name"].encode():
                bad.append((kind, l, u, "the text there is not the field's name"))
                continue
            out[(l["file"], l["offset"])] = (l["file"], l["offset"], len(f["name"]), kind, l, u)
    return sorted(out.values(), key=lambda s: (s[0], s[1])), bad


def apply(edits):
    """edits: [(file, offset, length, new)] -> writes each file once."""
    by = defaultdict(list)
    for f, o, n, new in edits:
        by[f].append((o, n, new))
    for f, es in by.items():
        t = bytearray(text(f))
        for o, n, new in sorted(set(es), reverse=True):
            t[o:o + n] = new.encode()
        (ROOT / f).write_bytes(bytes(t))
        _TEXT.pop(f, None)


def show(ix, spec):
    keys = ix.fields(spec)
    if not keys:
        print(f"{spec}: no such field")
        return 1
    for k in keys:
        f = ix.decl[k]
        print(f"{spec}: declared {where(f['loc'])} ({len(ix.uses[k])} uses)")
        for u in sorted(ix.uses[k].values(), key=lambda u: (u["loc"]["file"], u["loc"]["offset"])):
            print(f"  {where(u['loc'])}  {u.get('func') or '(file scope)'}" + ("  [macro]" if u["loc"].get("macro") else ""))
    return 0


def rename_spans(ix, spec, new, decls=True):
    sp, bad = spans(ix, ix.fields(spec), decls)
    return [(f, o, n, new) for f, o, n, _k, _l, _u in sp], sp, bad


def main(argv):
    do_apply = "--apply" in argv
    argv = [a for a in argv if a != "--apply"]
    out = None
    if "--out" in argv:
        i = argv.index("--out")
        out = Path(argv[i + 1])
        argv = argv[:i] + argv[i + 2:]
    if argv[:1] == ["--layout"]:
        return layout_check([clangast.unit_source(u) for u in argv[1:]] or clangast.units())
    if argv[:1] == ["--compare"]:
        return compare(Index())
    ix = Index()
    lines, edits = [], []
    if argv[:1] == ["--rename"]:
        es, sp, bad = rename_spans(ix, argv[1], argv[2])
        if not sp:
            print(f"{argv[1]}: no such field")
            return 1
        for f, o, n, kind, l, u in sp:
            lines.append(f"{where(l)} {kind} {(u or {}).get('func') or ''} -> {argv[2]}")
        lines += [f"REFUSED {where(l)} {kind}: {why}" for kind, l, u, why in bad]
        edits = es
    elif argv[:1] == ["--path"]:
        for a in argv[1:]:
            spec, _, path = a.partition("=")
            sp, bad = spans(ix, ix.fields(spec), decls=False)
            if not ix.fields(spec):
                lines.append(f"NOFIELD {spec}")
            for f, o, n, kind, l, u in sp:
                lines.append(f"{where(l)} {spec} -> {path}  {u.get('func') or ''}")
                edits.append((f, o, n, path))
            lines += [f"REFUSED {where(l)} {spec}: {why}" for kind, l, u, why in bad]
    else:
        return max(show(ix, s) for s in argv)
    body = "\n".join(lines) + "\n"
    (out.write_text(body) if out else sys.stdout.write(body))
    print(f"{len(edits)} edits" + (" applied" if do_apply else " (dry run; --apply writes them)"))
    if do_apply:
        apply(edits)
    return 0


OFFSET_COMMENT = re.compile(rb"/\*\s*(0x[0-9A-Fa-f]+)\s*\*/")
# "(0x80 bytes)", "(0x2868 bytes; ...", "0x2D0 bytes)", "is 0x10 bytes": a bare "(0x198)" is as often
# an address or the record's offset in its owner, so it is not read as a size.
SIZE_COMMENT = re.compile(rb"\((0x[0-9A-Fa-f]+) bytes\b|\b(0x[0-9A-Fa-f]+) bytes\)|\bis (0x[0-9A-Fa-f]+) bytes\b")


def layout_check(srcs):
    """Each field's `/* 0xNN */` comment (on its declaration's line, before it) and each record's
    size comment (`(0x88)`, `0x2D0 bytes` in the comment just above it) against clang's layout,
    for every record defined in include/game or a unit's own views."""
    seen, out = set(), []
    for src in srcs:
        d = clangast.parse(src)
        lay = clangast.layouts(src)
        by_rec = defaultdict(list)
        for f in d["fields"].values():
            by_rec[f["record"]].append(f)
        for rid, r in d["records"].items():
            if not r["loc"] or not r["name"] or (r["loc"]["file"] or "<").startswith("<"):
                continue
            rk = (r["loc"]["file"], r["loc"]["offset"])
            if rk in seen or not (r["loc"]["file"].startswith("include/game") or r["loc"]["file"].startswith("src/")):
                continue
            seen.add(rk)
            heads = [l for k, ls in lay.items() if re.sub(r"^(struct|union|class) ", "", k) == r["name"] for l in ls]
            if len(heads) != 1:
                continue
            L = heads[0]
            vptr = any("vtable pointer" in txt for _o, _d, txt in L["fields"])
            top = {}
            for off, depth, txt in L["fields"]:
                if depth == 1 and txt.split() and not txt.startswith("bitfield "):
                    top.setdefault(txt.split()[-1], off)
            t = text(r["loc"]["file"])
            bad = []
            for f in by_rec[rid]:
                l = f["loc"]
                if not l or l["file"] != r["loc"]["file"] or f["name"] not in top:
                    continue
                ls = t.rfind(b"\n", 0, l["offset"]) + 1
                m = OFFSET_COMMENT.search(t, ls, l["offset"])
                if m and int(m.group(1), 16) != top[f["name"]]:
                    bad.append((f["name"], int(m.group(1), 16), top[f["name"]], l["line"]))
            ls = t.rfind(b"\n", 0, r["loc"]["offset"]) + 1
            cs = t.rfind(b"/*", 0, ls)          # the comment right above the record, if any
            above = t[cs:ls] if cs >= 0 and t[cs:ls].rstrip().endswith(b"*/") and t[cs:ls].count(b"*/") == 1 else b""
            m = SIZE_COMMENT.search(above)
            size_bad = None
            if m and L["size"] is not None and int(next(g for g in m.groups() if g), 16) != L["size"]:
                size_bad = (int(next(g for g in m.groups() if g), 16), L["size"])
            if bad or size_bad:
                worst = max([abs(c - k) for _n, c, k, _l in bad] + [abs(size_bad[0] - size_bad[1]) if size_bad else 0])
                out.append((0 if vptr else len(bad), worst if not vptr else 0, vptr, f"{r['loc']['file']}:{r['loc']['line']}", r["name"], bad, size_bad, L["size"]))
    out.sort(key=lambda x: (-x[0], -x[1]))
    for nbad, worst, vptr, at, name, bad, size_bad, size in out:
        print(f"{at} {name} (clang size {size:#x}): {len(bad)} offset comment(s) differ"
              + (" (polymorphic: clang puts the vtable pointer first, MWCC after the members)" if vptr else f", worst by {worst:#x}")
              + (f"; size comment {size_bad[0]:#x}" if size_bad else ""))
        for fname, c, k, line in bad[:6]:
            print(f"    line {line} {fname}: comment {c:#x}, clang {k:#x}")
        if len(bad) > 6:
            print(f"    ... {len(bad) - 6} more")
    print(f"{len(out)} records disagree with clang")
    return 0


def compare(ix):
    """rename.py's field_edits() and this tool on every field row of config/renames.tsv. The rows are
    applied, so both rename each row's new name (Type.new) to a scratch name and the spans are compared."""
    import rename
    rows = [r for r in rename.load_rows() if r["kind"] == "field"]
    texts = {p: rename.rd(p) for p in rename.files()}
    syn = []
    for r in rows:
        tname = rename.FIELD_OLD.match(r["old"]).group(1)
        syn.append(dict(r, old=f"{tname}.{r['new']}", new=f"zzcmp_{r['new']}", bad=None))
    ed, left, refused = rename.field_edits(syn, texts)
    total = agree = 0
    for r in syn:
        spec = r["old"] + (f"@{r['unit']}" if r.get("unit") else "")
        theirs = set()
        for p, s, e, _new in ed.get(r["line"], ()):
            rel = p.relative_to(ROOT).as_posix()
            theirs.add((rel, len(texts[p][:s].encode("utf-8", "surrogateescape"))))
        _es, sp, bad = rename_spans(ix, spec, r["new"])
        ours = {(f, o) for f, o, *_ in sp}
        total += 1
        why = r.get("bad") or refused.get(r["line"])
        if not ours and not theirs:
            print(f"gone  {spec}: no such field now ({why or 'none'})")
            agree += 1
            continue
        if ours == theirs and not why:
            agree += 1
            print(f"same  {spec}: {len(ours)} spans")
            continue
        print(f"DIFF  {spec}: ours {len(ours)}, rename.py {len(theirs)}" + (f" (rename.py: {why})" if why else ""))
        for f, o in sorted(ours - theirs):
            print(f"  only fieldref  {f}:{text(f).count(b'\n', 0, o) + 1}")
        for f, o in sorted(theirs - ours):
            print(f"  only rename.py {f}:{text(f).count(b'\n', 0, o) + 1}")
        for kind, l, u, w in bad:
            print(f"  fieldref refused {where(l)}: {w}")
    print(f"{agree}/{total} rows agree")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
