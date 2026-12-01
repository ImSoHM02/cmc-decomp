#!/usr/bin/env python3
"""Every use of a record's field across the game: the C units and the assembly-only functions.

    python tools/fieldxref.py TYPE.FIELD ...        # a field by name
    python tools/fieldxref.py TYPE+0xOFF ...        # every field at that offset, or m2c's unkOFF
    python tools/fieldxref.py --no-c TYPE.FIELD     # the drafts only (no clang run)

One line per use: `unit function line read|write|address source` (the line is `file:line` for C,
the draft's own line number for a draft), where `source` is
- `c`: a member expression in a C unit, from clang (tools/fieldref.py; guarded bodies included);
- `draft`: a member access in a typed m2c draft of a function still in assembly (or guarded),
  from build/tools-shared/m2c-typed/ (python tools/m2c_drafts.py --context), whose object
  resolves to TYPE (or a class derived from it) through the draft's declarations, casts and the
  context's field types;
- `draft?`: the same, where the object's type could not be resolved but no other record in the
  context has a field of that name (never for m2c's own `unkXX` names, which every record has).

Read or write is read from the text: an assignment, a compound assignment or ++/-- on the access
(or on a part of it, `x->pos.y = ...`) is a write, `&x->f` an address, anything else a read.

The drafts' field names come from the context (tools/m2c_context.py, which writes
build/m2c_context/fields.json beside it); a draft is m2c's reading of the assembly, so a `draft`
line says where the field is used, never what the original source called it (CLAUDE.md).
"""
import argparse
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
ROOT = Path(__file__).resolve().parent.parent
FIELDS = ROOT / "build" / "m2c_context" / "fields.json"
CONTEXT = ROOT / "build" / "m2c_context" / "context.c"
DRAFTS = ROOT / "build" / "tools-shared" / "m2c-typed"
WRITE_AFTER = re.compile(r"(?:\[[^\]]*\]|\.\w+|->\w+)*\s*(?:=(?!=)|\+=|-=|\*=|/=|%=|\|=|&=|\^=|<<=|>>=|\+\+|--)")
DECL = re.compile(r"^\s*(?:extern\s+)?(?:struct\s+|union\s+)?(\w+)\s*((?:\*\s*)*)(\w+)\s*((?:\[[^\]]*\])*)\s*[;,)=]")
CAST = re.compile(r"^\(\s*(?:struct\s+|union\s+)?(\w+)\s*(\*+)\s*\)")


class Ctx:
    def __init__(self):
        if not FIELDS.is_file():
            sys.exit(f"no {FIELDS.relative_to(ROOT).as_posix()}: run tools/m2c_context.py first")
        self.fields = {r: [tuple(f) for f in fs] for r, fs in json.loads(FIELDS.read_text()).items()}
        self.byname = {r: {f[0]: f for f in fs} for r, fs in self.fields.items()}
        self.globals = {}
        if CONTEXT.is_file():
            for line in CONTEXT.read_text().splitlines():
                if line.startswith("extern "):
                    t = vartype(line)
                    if t:
                        self.globals[t[0]] = t[1:]

    def family(self, rec):
        """rec and the records that hold it flattened at offset 0 (derived classes)."""
        base = set((f[0], f[1]) for f in self.fields.get(rec, ()))
        out = {rec}
        if base:
            for r, fs in self.fields.items():
                if base <= {(f[0], f[1]) for f in fs}:
                    out.add(r)
        return out

    def field_type(self, rec, name):
        """(type name, pointer depth, array?) of rec's field `name`, from its C declaration."""
        f = self.byname.get(rec, {}).get(name)
        if not f or not f[2]:
            return None
        t = vartype(f[2] + ";")
        return t[1:] if t else None


def vartype(decl):
    """`T **x[4];` -> (x, T, 2, True)."""
    m = DECL.match(decl.replace("(*", "*").replace(")[", "["))
    if not m:
        return None
    return m.group(3), m.group(1), m.group(2).count("*"), bool(m.group(4))


def scan_back(s, i):
    """The start of the postfix expression ending at s[i-1] (identifiers, [..], (..), ->, .)."""
    j = i
    while j > 0:
        c = s[j - 1]
        if c in "])":
            depth, k = 0, j - 1
            while k >= 0:
                if s[k] in "])":
                    depth += 1
                elif s[k] in "[(":
                    depth -= 1
                    if depth == 0:
                        break
                k -= 1
            j = k
            if c == ")" and j > 0 and (s[j - 1].isalnum() or s[j - 1] == "_"):
                continue    # a call: keep the callee name
            continue
        if c.isalnum() or c == "_":
            while j > 0 and (s[j - 1].isalnum() or s[j - 1] == "_"):
                j -= 1
            continue
        if c == ">" and j > 1 and s[j - 2] == "-":
            j -= 2
            continue
        if c == ".":
            j -= 1
            continue
        break
    return j


def resolve(ctx, env, expr):
    """(record, pointer depth, array?) of a draft expression, or None."""
    expr = expr.strip()
    if expr.endswith("]"):
        depth = 0
        for m in range(len(expr) - 1, -1, -1):
            if expr[m] == "]":
                depth += 1
            elif expr[m] == "[":
                depth -= 1
                if depth == 0:
                    break
        t = resolve(ctx, env, expr[:m])
        if not t:
            return None
        rec, ptr, arr = t if len(t) == 3 else (*t, False)
        return (rec, ptr if arr else ptr - 1, False)
    if expr.startswith("(") and expr.endswith(")"):
        inner = expr[1:-1].strip()
        m = CAST.match(inner)
        if m:
            return (m.group(1), len(m.group(2)), False)
        return resolve(ctx, env, inner)
    if expr.startswith("&"):
        t = resolve(ctx, env, expr[1:])
        return (t[0], t[1] + 1, False) if t else None
    m = re.match(r"^(.*?)(->|\.)(\w+)$", expr, re.S)
    if m and m.group(1):
        t = resolve(ctx, env, m.group(1))
        if not t:
            return None
        ft = ctx.field_type(t[0], m.group(3))
        return ft
    if re.fullmatch(r"\w+", expr):
        return env.get(expr) or ctx.globals.get(expr)
    return None


def draft_env(lines):
    env, start = {}, None
    for i, ln in enumerate(lines):
        if re.match(r"^[A-Za-z_].*\)\s*\{\s*$", ln) and start is None:
            start = i
            sig = ln[ln.index("(") + 1:ln.rindex(")")]
            for p in sig.split(","):
                t = vartype(p.strip() + ";")
                if t:
                    env[t[0]] = t[1:]
        elif ln.startswith("extern "):
            t = vartype(ln)
            if t:
                env[t[0]] = t[1:]
        elif start is not None:
            t = vartype(ln)
            if t and not ln.strip().startswith("return"):
                env[t[0]] = t[1:]
    return env, start or 0


def access_kind(text, start, end):
    if WRITE_AFTER.match(text, end):
        return "write"
    before = text[:start].rstrip()
    if before.endswith(("++", "--")):
        return "write"
    if before.endswith("&") and not before.endswith("&&"):
        return "address"
    return "read"


def draft_uses(ctx, rec, names, out):
    fam = ctx.family(rec)
    others = {r for r, fs in ctx.byname.items() if r not in fam and any(n in fs for n in names)}
    pat = re.compile(r"(->|\.)(" + "|".join(re.escape(n) for n in names) + r")\b")
    for p in sorted(DRAFTS.rglob("*.c")):
        text = p.read_text(encoding="utf-8", errors="replace")
        if not any(n in text for n in names):
            continue
        lines = text.split("\n")
        env, start = draft_env(lines)
        unit = p.parent.relative_to(DRAFTS).as_posix()
        for i in range(start, len(lines)):
            ln = lines[i]
            for m in pat.finditer(ln):
                b = scan_back(ln, m.start())
                t = resolve(ctx, env, ln[b:m.start()])
                if t and t[0] in fam:
                    src = "draft"
                elif t is None and not others and not re.fullmatch(r"unk[0-9A-F]+", m.group(2)):
                    src = "draft?"
                else:
                    continue
                out.append((unit, p.stem, str(i + 1),
                            access_kind(ln, b, m.end()), src))


def c_uses(spec, out):
    import fieldref
    ix = fieldref.Index()
    for key in ix.fields(spec):
        n = len(ix.decl[key]["name"])
        for u in ix.uses[key].values():
            l = u["loc"]
            if not l.get("file"):
                continue
            t = fieldref.text(l["file"]).decode("latin-1")
            s = t.rfind("\n", 0, l["offset"]) + 1
            ln = t[s:t.find("\n", l["offset"]) if t.find("\n", l["offset"]) >= 0 else len(t)]
            k = l["offset"] - s
            op = k - 2 if ln[max(k - 2, 0):k] == "->" else k - 1 if ln[k - 1:k] == "." else k
            b = scan_back(ln, op) if op < k else k
            out.append((u.get("unit", ""), u.get("func") or "(file scope)", f"{l['file']}:{l['line']}",
                        access_kind(ln, b, k + n), "c"))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("spec", nargs="+", help="TYPE.FIELD or TYPE+0xOFF")
    ap.add_argument("--no-c", action="store_true", help="drafts only (no clang)")
    args = ap.parse_args()
    ctx = Ctx()
    rc = 0
    for spec in args.spec:
        m = re.fullmatch(r"(\w+)\+(0x[0-9A-Fa-f]+|\d+)", spec)
        if m:
            rec, off = m.group(1), int(m.group(2), 0)
            names = [f[0] for f in ctx.fields.get(rec, ()) if f[1] == off] + [f"unk{off:X}"]
        else:
            rec, _, fname = spec.rpartition(".")
            names = [fname]
        if rec not in ctx.fields:
            print(f"{spec}: no record {rec} in the context")
            rc = 1
            continue
        out = []
        if not args.no_c:
            for n in names:
                if not n.startswith("unk") or n in ctx.byname[rec]:
                    c_uses(f"{rec}.{n}", out)
        draft_uses(ctx, rec, names, out)
        offs = sorted({f[1] for f in ctx.fields[rec] if f[0] in names})
        print(f"{spec}: {', '.join(names)}" + (f" at {', '.join(hex(o) for o in offs)}" if offs else "")
              + f"; {len(out)} uses")
        for row in sorted(set(out), key=lambda r: (r[0], r[1], r[4], int(r[2].rsplit(":", 1)[-1]))):
            print("  " + "  ".join(row))
    return rc


if __name__ == "__main__":
    sys.exit(main())
