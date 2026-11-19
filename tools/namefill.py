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
               g_script_step and indexes a table of code pointers with it (`jtbl_X[step]()`,
               or a local copy of a template table). A `func_XXXXXXXX` whose only reference in
               the whole image is one entry of such a table becomes
               `script_op_<table address>_<index>` (index in decimal): what it is and which
               step, not yet what it does.
  3 accessors  A C function whose whole body is `return p->field;` or `p->field = v;` on a
               named type with a named field becomes `<type>_get_<field>`/`<type>_set_<field>`
               (snake_case).
  4 forwards   (report only) a function whose body is only a tail jump to one named function,
               passing its arguments on.

Rows of the units other lanes are naming by hand (SKIP_UNITS), names that already have a row in
config/renames.tsv and new names that would collide are left out. --sample K prints K random
proposals of the pass (seeded) for the precision check. --write appends the pass's rows to
config/renames.tsv as a `# namefill1, DATE` block (only after its sample was checked); run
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
LANE = "namefill1"
SKIP_UNITS = {"game/game_2A7270", "game/game_2AB7A0", "game/game_35A5E0", "game/game_36DCC0"}
PASSES = {1: "slots", 2: "ops", 3: "accessors", 4: "forwards"}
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


def pass_slots(asm, syms, texts, verbose=False):
    model = alchemy_model()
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
        if "%lo(g_script_step)" not in text or ("jalr" not in text and not re.search(r"\bjr\s+\$(?!ra)", text)):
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
            ev = f"only reference: entry {i} of {t}, indexed by g_script_step in {', '.join(sorted(ds))}"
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
    r"^[A-Za-z_][\w \*]*?\b(func_[0-9A-F]{8})\(\s*(?:const\s+)?(\w+)\s*\*\s*(\w+)\s*(?:,\s*([\w ]+?)\s*(\w+)\s*)?\)\s*\{\s*\n"
    r"\s*(?:return\s+\3->(\w+)\s*;|\3->(\w+)\s*=\s*\5\s*;)\s*\n\}", re.M)
UNNAMED = re.compile(r"^(unk|pad|field|f)_?[0-9A-Fa-f]*$|^unk", re.I)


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
            new = f"{snake(typ)}_{'get' if get else 'set'}_{snake(field)}"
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


# ---------------------------------------------------------------- driver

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
    a = ap.parse_args()
    passes = a.passes or [1, 2, 3, 4]
    if a.write and (len(passes) != 1 or passes[0] == 4):
        ap.error("--write takes exactly one of passes 1-3")
    syms = rename.symbols()
    texts = src_text()
    asm = Asm()
    done_old, done_new = existing_rows()
    fns = {1: pass_slots, 2: pass_ops, 3: pass_accessors, 4: pass_forwards}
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
