#!/usr/bin/env python3
"""Apply the name rows of config/renames.tsv to the repository.

    python tools/rename.py --apply [--lane L] [--skip-units U,U] [--dry-run]
    python tools/rename.py --check
    python tools/rename.py --list

config/renames.tsv has one row per name: old<TAB>new<TAB>kind<TAB>lane<TAB>evidence, kind
`function`, `data`, `type` or `field`; `#` lines are comments ("# LANE, DATE" opens a lane's block).
A `type` row's old name may name a unit, `UnkSlot4@game_317E20`: renamed in that unit's source only.
A `field` row renames a struct field, `BoardView.sizes<TAB>grids<TAB>field` (`@unit` as for types):
see field_edits() and docs/building.md "Renaming symbols".

--apply replaces each row's old name, as a whole word, in the files that name symbols:
config/ (symbol_addrs.txt, reloc_addrs.txt, gate_known.txt, the warm and stable unit lists and
the rest, except the generated or evidence files in KEEP), src/, include/, and the active docs
(docs/*.md and docs/hard-kinds.tsv except the logs in KEEP). A `function` or `data` row whose
old name is a splat name (func_XXXXXXXX, D_XXXXXXXX) with no line in symbol_addrs.txt gets one
there (`new = 0xXXXXXXXX; // type:func`); an existing line is renamed in place. A `type` row
also rewrites the C++ mangled forms (`__ct__8UnkStageFv` -> `__ct__5StageFv`, `P8UnkStage`,
`igRef<8UnkStage>` with its enclosing length). Logs keep the old names: docs/matching-log.md, docs/rulings.md,
docs/hard-functions-done.md, handoff/; docs/proposed-names.md gets "applied (rename.py)" in the
row instead. It then deletes build/expected/UNIT.o and build/objdiff/src/UNIT.c.o of every unit
whose asm named an old symbol, and writes docs/renamed-symbols.md from the applied rows. Run
`python configure.py` (tools6: renamed names need no full split), the build and tools/fnindex.py
after it. Text between the markers `rename: keep` and `rename: end` (an HTML comment each in
a .md file) is left as written by --apply and skipped by --check, for quoted examples (tools7).

A row counts as applied once its new name is in config/symbol_addrs.txt (function, data) or a
word in include/ or src/ (type). --apply is idempotent: it re-applies applied rows too, so code
merged later with an old name is converted, and only checks the unapplied ones. It refuses (and
prints why) an unapplied row whose new name is not a valid identifier, already exists as a
symbol or as a word in the sources, collides with another row, or whose old name is not found
anywhere; and a game `function` row whose new name starts `func_`. --lane applies one lane's
rows only; --skip-units leaves out the rows whose symbol lies in, or is named by the source of,
one of the listed units (game/game_3D3290 or game_3D3290), for units other lanes are editing.

A template instance's member is named in its mangled form, `name__35igTObjectList<6igAttr>Fv`
(rentool1). A row with nothing left to do prints as `stale:`, not `refused:`: both names of a
type row gone from the code (folded away), a field row's struct gone, a second row for a name an
earlier row applied. A field row's accesses the text resolver cannot type go to
tools/fieldref.py (clang) when clang is available (RENAME_NO_CLANG=1 turns it off).

A row whose old name a later change removed without the row being applied (fold15 made the
labels D_004FE966 and D_004FE96A fields of g_board_marker) is retired, not deleted, since the
table merges by union and a deleted row comes back: a sixth column `retired: why` (gatefp2).
--apply and --check skip it without a word, --list prints the reason, and an unmarked copy of the
same row (old, new and kind) that a merge brings back counts as retired too.

--check lists every applied row's old name still present in those files (exit 1 if any).
--list prints each row's state (applied, pending, refused, stale or retired, and why).
"""
import argparse
import bisect
import re
from collections import defaultdict
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TSV = ROOT / "config" / "renames.tsv"
SYMS = ROOT / "config" / "symbol_addrs.txt"
OUT_MD = ROOT / "docs" / "renamed-symbols.md"
PROPOSED = ROOT / "docs" / "proposed-names.md"
GAME = (0x2A7270, 0x3D8748)
# Generated or evidence files that keep their names (and the TSV itself).
KEEP = {"config/renames.tsv", "config/functions_seed.txt", "config/sdk_names.txt",
        "config/alchemy_names.txt", "config/main.yaml", "config/cflags.txt",
        "config/undefined_syms_auto.txt", "config/undefined_funcs_auto.txt",  # written by the split
        "docs/matching-log.md", "docs/rulings.md", "docs/open-work.md", "docs/hard-functions-done.md", "docs/proposed-names.md",
        "docs/renamed-symbols.md", "docs/function-index.md", "docs/recon.md", "docs/recut-study.md"}
SPLAT_NAME = re.compile(r"^(func|D)_([0-9A-F]{8})$")
IDENT = re.compile(r"^[A-Za-z_][A-Za-z0-9_]*$")
SYM_LINE = re.compile(r"^\s*(\S+)\s*=\s*0x([0-9A-Fa-f]+)\s*;", re.M)


def rd(p):
    return p.read_bytes().decode("utf-8", "surrogateescape")


def wr(p, s):
    p.write_bytes(s.encode("utf-8", "surrogateescape"))


def load_rows(tsv=TSV):
    rows, lane = [], None
    for n, line in enumerate(rd(tsv).splitlines(), 1):
        if not line.strip():
            continue
        if line.startswith("#"):
            m = re.match(r"#\s*([\w.-]+),\s*\d{4}-\d\d-\d\d", line)
            if m:
                lane = m.group(1)
            continue
        parts = line.split("\t")
        if len(parts) < 3:
            rows.append({"line": n, "old": parts[0], "new": "", "kind": "", "lane": lane, "bad": "fewer than 3 fields"})
            continue
        parts += [""] * (5 - len(parts))
        old, _, unit = parts[0].strip().partition("@")      # `UnkSlot4@game_317E20`: that unit only
        # gatefp2: a last column `retired: why` retires the row (its old name is gone); any
        # other text past the fifth column is the evidence's (a tab inside it)
        status = parts[-1].strip() if len(parts) > 5 and re.match(r"retired\b", parts[-1].strip()) else None
        evidence = "\t".join(parts[4:-1] if status else parts[4:]).strip()
        rows.append({"line": n, "old": old, "new": parts[1].strip(), "kind": parts[2].strip(),
                     "lane": parts[3].strip() or lane, "block": lane, "evidence": evidence, "bad": None,
                     "unit": unit.split("/")[-1] or None, "retired": status})
        if unit and parts[2].strip() not in ("type", "field"):
            rows[-1]["bad"] = "only a type or field row may be unit-scoped (old@unit)"
    return rows


def files():
    """The repository files that name symbols (tracked or not), minus KEEP."""
    out = []
    for p in sorted((ROOT / "config").glob("*.txt")):
        out.append(p)
    for d in ("src", "include"):
        out += sorted(q for q in (ROOT / d).rglob("*") if q.suffix in (".c", ".cpp", ".h", ".inc", ".s"))
    out += sorted((ROOT / "docs").glob("*.md")) + [ROOT / "docs" / "hard-kinds.tsv"]
    return [p for p in out if p.is_file() and p.relative_to(ROOT).as_posix() not in KEEP]


COMMENT = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)


def code_words(text):
    """The identifiers of C/C++ text outside its comments."""
    return re.findall(r"[A-Za-z_][A-Za-z0-9_]*", COMMENT.sub(" ", text))


def word_re(names):
    names = sorted(names, key=len, reverse=True)
    return re.compile(r"(?<![A-Za-z0-9_])(" + "|".join(map(re.escape, names)) + r")(?![A-Za-z0-9_])")


# renamefast1: one regex alternating ~2,600 names costs a try per name at every word start, so
# the names a text holds are found first as whole tokens (a word_re match is exactly a token).
TOKEN = re.compile(r"[A-Za-z0-9_]+")
_TOKENS = {}
_REST = {}                  # {names: the names that are not one token}


def tokens(text, cache=True):
    """The set of [A-Za-z0-9_]+ runs of text (cached per text object)."""
    if not cache:
        return set(TOKEN.findall(text))
    hit = _TOKENS.get(id(text))
    if hit is None or hit[0] is not text:
        hit = _TOKENS[id(text)] = (text, set(TOKEN.findall(text)))
    return hit[1]


def words_in(text, names, cache=True):
    """The names that occur in text as whole words (what word_re(names) would find)."""
    names = frozenset(names)
    out = set(names & tokens(text, cache))
    rest = _REST.get(names)
    if rest is None:
        rest = _REST[names] = [n for n in names if not TOKEN.fullmatch(n)]
    if rest:
        out |= {m.group(1) for m in word_re(rest).finditer(text)}
    return out


def has_mangled(text, old):
    """Whether mangled_re(old) finds anything in text (a substring test first)."""
    return str(len(old)) + old in text and mangled_re(old).search(text) is not None


def mangled_re(old):
    """`<len>old` inside a mangled name (preceded by a non-digit, or by Q<n>)."""
    return re.compile(r"(?:(?<![0-9])|(?<=Q[1-9]))" + str(len(old)) + re.escape(old))


TEMPLATE = re.compile(r"(?<![0-9])(\d+)([A-Za-z_]\w*<[^<>\s]*>)")


def fix_template_lengths(text, touched):
    """Recompute `<len>name<args>` lengths in the tokens a type row changed."""
    def tok(m):
        t = m.group(0)
        return TEMPLATE.sub(lambda n: f"{len(n.group(2))}{n.group(2)}", t)
    for t in touched:
        text = re.sub(r"(?<![A-Za-z0-9_<>,*])" + re.escape(t) + r"(?![A-Za-z0-9_<>])", lambda m: tok(m), text)
    return text


def symbols():
    """{name: address} from symbol_addrs.txt; {address: [names]} too."""
    names = {}
    for m in SYM_LINE.finditer(rd(SYMS)):
        names[m.group(1).strip('"')] = int(m.group(2), 16)
    return names


def other_symbol_names():
    """{name: address} of the generated symbol lists (not symbol_addrs.txt)."""
    out = {}
    for f in ("functions_seed.txt", "vu1_symbols.txt", "sdk_names.txt", "alchemy_names.txt",
              "undefined_syms_auto.txt", "undefined_funcs_auto.txt"):
        p = ROOT / "config" / f
        if p.is_file():
            for m in SYM_LINE.finditer(rd(p)):
                out.setdefault(m.group(1).strip('"'), int(m.group(2), 16))
    return out


def unit_ranges():
    rows = []
    for line in rd(ROOT / "config" / "main.yaml").splitlines():
        m = re.match(r"\s*- \[0x([0-9A-Fa-f]+), (\w+), ([\w/]+)\]", line)
        if m:
            rows.append((int(m.group(1), 16) - 0x80 + 0x100000, m.group(3)))
    rows.sort()
    return rows


def unit_of(addr, ranges):
    best = None
    for start, name in ranges:
        if start <= addr:
            best = name
        else:
            break
    return best


def address(row, syms):
    if row["old"] in syms:
        return syms[row["old"]]
    if row["new"] in syms:
        return syms[row["new"]]
    m = SPLAT_NAME.match(row["old"])
    return int(m.group(2), 16) if m else None


def asm_units(names, types=()):
    """{old name: {unit}} for the units whose asm/ names it (asm/(non)matchings/REGION/UNIT/);
    a type in `types` counts in its mangled form too."""
    out = {n: set() for n in names}
    mangled = [(t, mangled_re(t)) for t in types]
    if not names:
        return out
    want = set(names)
    for p in (ROOT / "asm").rglob("*.s"):
        rel = p.relative_to(ROOT / "asm").parts
        if rel[0] not in ("matchings", "nonmatchings") or len(rel) < 4:
            continue
        unit = f"{rel[1]}/{rel[2]}"
        text = rd(p)
        for n in words_in(text, want, cache=False):
            out[n].add(unit)
        for t, mp in mangled:
            if str(len(t)) + t in text and mp.search(text):
                out[t].add(unit)
    return out


def unit_source(texts, unit):
    """The src/ file of a unit (game_317E20 -> src/game/game_317E20.c), else None."""
    for p in texts:
        if p.parts[len(ROOT.parts)] == "src" and p.stem == unit and p.suffix in (".c", ".cpp"):
            return p
    return None


def in_scope(r, p):
    """Whether row r renames in file p: a unit-scoped row only in its unit's source."""
    return not r.get("unit") or (p.parts[len(ROOT.parts)] == "src" and p.stem == r["unit"])


def unit_row(r, texts, words, by_new):
    """Classify a unit-scoped type row (`Old@unit`): a local type name two units use for
    different objects is renamed in that unit's source only (ruling read5)."""
    old, new = r["old"], r["new"]
    p = unit_source(texts, r["unit"])
    if p is None:
        r["bad"] = f"unit {r['unit']} has no source in src/"
        return
    here = set(code_words(texts[p]))
    r["applied"] = new in here and old not in here
    if r["applied"]:
        return
    same = [x for x in by_new[new] if x is not r]
    if not IDENT.match(new):
        r["bad"] = f"new name {new!r} is not a valid identifier"
    elif old not in here and new not in here:
        r["bad"] = (f"stale: both {old} and {new} are gone from {p.relative_to(ROOT).as_posix()} "
                    "(folded into another type or renamed by hand)")
    elif old not in here:
        r["bad"] = f"old name {old} is not a word in {p.relative_to(ROOT).as_posix()}"
    elif new in here or any(new in set(code_words(t)) for q, t in texts.items() if q.parts[len(ROOT.parts)] == "include"):
        # rentool1: another unit's own local type may carry the name (two units' views of one
        # object, ruling read4: game_337FF0's Image2DBank and game_2B7750's UnkBank)
        r["bad"] = f"new name {new} is already a word in {p.relative_to(ROOT).as_posix()} or include/"
    elif len([x for x in same if x.get("unit") == r["unit"] and x["old"] == old]) > 0:
        r["bad"] = f"{old}@{r['unit']} has another row"
    else:
        outside = [q.relative_to(ROOT).as_posix() for q, t in texts.items()
                   if q != p and has_mangled(t, old) and q.parts[len(ROOT.parts)] in ("src", "include", "config")]
        if has_mangled(texts[p], old) or outside:
            r["bad"] = (f"{old} is part of a C++ mangled name ({', '.join(outside[:2]) or 'in the unit'}): "
                        "a unit-scoped row renames plain words only; rename it by hand")
    if r["bad"] is None:
        r["addr"] = None


def classify(rows, syms, texts):
    """Mark each row applied / pending / refused (row['bad'])."""
    others = other_symbol_names()
    words = set()
    for p, t in texts.items():
        if p.parts[len(ROOT.parts)] in ("src", "include"):
            words |= set(code_words(t))
    alltext = "\n".join(texts.values())
    by_new, by_old = {}, {}
    for r in rows:
        if r["bad"] or r["kind"] == "field":
            continue
        by_new.setdefault(r["new"], []).append(r)
        by_old.setdefault(r["old"], []).append(r)

    def settled(x):
        """tools4: the row's old name is gone (no symbol, no word of code) and its new name is
        in place: the row is applied, or stale (a row deleted on main that a branch brought
        back through the table's union merge). It gives its new name to nothing live."""
        old, new = x["old"], x["new"]
        if old in syms or old in words:
            return False
        return new in words if x["kind"] == "type" else new in syms
    for r in rows:
        if r["bad"]:
            continue
        old, new, kind = r["old"], r["new"], r["kind"]
        if kind == "field":
            continue                    # classified by field_edits() (fieldren1)
        if kind not in ("function", "data", "type"):
            r["bad"] = f"kind {kind!r} is not function, data, type or field"
            continue
        if r.get("unit"):
            unit_row(r, texts, words, by_new)
            continue
        if kind == "type":
            r["applied"] = new in words
        else:  # the new name sits at the old name's address
            a = address({"old": old, "new": ""}, syms)
            r["applied"] = new in syms and old not in syms and (a is None or syms[new] == a)
            if not r["applied"] and old not in syms and "__" in new:
                # a later type row rewrote the member's mangled class (fieldren1):
                # setSpeed__13UnkTimedTrackFf is now setSpeed__10TimedTrackFf
                # (and a vtable's, __vt__13UnkTimedTrack: rentool1)
                now = replace_all(new, [x for x in rows if x["kind"] == "type" and not x["bad"] and not x.get("unit")])
                r["applied"] = now != new and now in syms and (a is None or syms[now] == a)
        if not symbol_name_ok(new):
            r["bad"] = f"new name {new!r} is not a valid identifier"
        # several type rows may fold views of one object into one name (ruling read4); a
        # settled row (applied or stale) neither blocks the others nor is refused (tools4)
        elif not settled(r) and len({x["old"] for x in by_new[new] if not settled(x)}) > 1 \
                and not all(x["kind"] == "type" for x in by_new[new]):
            r["bad"] = f"new name {new} is also given to " + ", ".join(
                sorted({x["old"] for x in by_new[new] if x["old"] != old and not settled(x)}))
        elif len({x["new"] for x in by_old[old]}) > 1:
            # rentool1: once one of the rows is applied, the others are stale duplicates
            done = [x for x in by_old[old] if x["new"] in syms and old not in syms]
            if r["applied"]:
                pass
            elif done:
                r["bad"] = f"stale: line {done[0]['line']} already renamed {old} to {done[0]['new']}"
            else:
                r["bad"] = f"old name {old} has more than one new name"
        elif new in by_old and kind != "type":
            if old not in syms and old not in words:
                r["applied"] = True  # applied earlier; a later row renamed its result again
            else:
                r["bad"] = f"new name {new} is another row's old name (chain; apply the first row alone first)"
        if r["bad"] or r["applied"]:
            continue
        addr = address(r, syms)
        if kind == "function" and addr is not None and GAME[0] <= addr < GAME[1] and new.startswith("func_"):
            r["bad"] = "a game function's new name starts func_"
        # (a generated list such as alchemy_names.txt naming the same address is no clash)
        elif new in syms or (new in others and others[new] != addr):
            r["bad"] = f"new name {new} is already a symbol"
        elif new in words:
            r["bad"] = f"new name {new} is already a word in src/ or include/"
        elif kind != "type" and addr is None:
            r["bad"] = f"old name {old} has no address (not in symbol_addrs.txt and not func_/D_XXXXXXXX)"
        elif kind == "type" and old not in words and not has_mangled(alltext, old) and not has_mangled(alltext, new):
            # rentool1: applied once, then a fold took the type into another one (the docs
            # may still name it)
            r["bad"] = f"stale: both {old} and {new} are gone from the code (folded into another type or renamed by hand)"
        elif not (old in alltext and re.search(r"(?<![A-Za-z0-9_])" + re.escape(old) + r"(?![A-Za-z0-9_])", alltext)) and \
                not r.get("in_asm") and not (kind == "type" and has_mangled(alltext, old)):
            r["bad"] = f"old name {old} is not found anywhere"
        if r["bad"] is None:
            r["addr"] = addr


# ---------------------------------------------------------------- C++ member rows

# rentool1: the class of a template instance carries its arguments in CodeWarrior's form,
# `getElementMeta__35igTNonRefCountedObjectList<6igAttr>Fv` (the length counts `<6igAttr>`)
MEMBER = re.compile(r"^([A-Za-z_]\w*?)__(\d+)([A-Za-z_][\w<>,*&]*)$")
# a field's template arguments, one nested level (`igTDataList<igRef<igNode> >* _nodes;`): the
# field is typed as the template, whose chain holds the members (tools8)
TEMPLATE_ARGS = r"(?:<(?:[^<>;{}()]|<[^<>;{}()]*>)*>\s*)?"
CLASS_HEAD = re.compile(r"^(?:template\s*<[^<>{};]*>\s*)?(?:typedef\s+)?(?:class|struct)\s+(\w+)\s*(?::\s*(?:public\s+)?(\w+)(?:<\s*(\w+)[^>]*>)?)?[^;{()]*\{", re.M)
ANON_BODY = re.compile(r"\b(?:struct|union)\s*\{")
ANON_TAIL = re.compile(r"\s*(\w+)\s*(?:\[[^\];]*\]\s*)*;")
FIELD_DECL = re.compile(r"(?:^|(?<=[;{}]))\s*(?:const\s+)?(?:class\s+|struct\s+)?(?!return\b|delete\b|goto\b)"
                        r"(?:ig\w*Ref<\s*(\w+)\s*>|(\w+)\s*[*\s])"
                        r"\s*\**\s*(\w+)\s*(?:\[[^\];]*\]\s*)*;", re.M)
FUNC_HEAD = re.compile(r"^(?:[A-Za-z_][^;{}=\n]*?[\s*&])?(?:(\w+)::)?~?(\w+)\s*\([^;{}]*\)\s*(?:const\s*)?\{", re.M)


def member_parts(name):
    """(member, class, signature) of a mangled member `member__<len>Class<sig>`, else None."""
    m = MEMBER.match(name)
    if not m or m.group(1).startswith("_"):
        return None
    n, rest = int(m.group(2)), m.group(3)
    if len(rest) < n:
        return None
    c = rest[:n]
    if c.count("<") != c.count(">") or ("<" in c and not c.endswith(">")):
        return None
    return m.group(1), c, rest[n:]


def class_base(c):
    """The class a mangled class names: the template for an instance (`igTObjectList<6igAttr>`)."""
    return c.split("<", 1)[0]


def symbol_name_ok(name):
    """A C identifier, or a C++ member mangling whose class is a template instance (rentool1)."""
    return bool(IDENT.match(name)) or (member_parts(name) is not None and "<" in name)


class Classes:
    """The classes written in src/ and include/: bases, body spans, field types."""

    def __init__(self, texts):
        self.base, self.bodies, self.fields = {}, defaultdict(list), defaultdict(dict)
        self.decl, self.words = defaultdict(set), defaultdict(set)
        self.rets = defaultdict(dict)
        self.pfields, self.cur = defaultdict(dict), None    # a file's own view of a type wins
        self.nested = defaultdict(list)                     # `Owner::field`: nested anonymous bodies
        self.tparams = {}
        heads_first = sorted(texts.items(), key=lambda kv: kv[0].parts[len(ROOT.parts)] != "include")
        for p, t in heads_first:
            if p.parts[len(ROOT.parts)] not in ("src", "include"):
                continue
            for m in CLASS_HEAD.finditer(t):
                name = m.group(1)
                depth, i = 1, m.end()
                while depth and i < len(t):
                    depth += {"{": 1, "}": -1}.get(t[i], 0)
                    i += 1
                if m.group(2):
                    self.base.setdefault(name, m.group(2))
                self.bodies[name].append((p, m.end(), i - 1))
                body = COMMENT.sub(lambda c: " " * len(c.group(0)), t[m.end():i - 1])
                self.decl[name] |= set(re.findall(r"(?<![\w.>:])([A-Za-z_]\w*)\s*\(", body))
                self.words[name] |= set(re.findall(r"[A-Za-z_]\w*", body))
                for f in re.finditer(r"(?:^|(?<=[;{}]))\s*(?:const\s+)?(?:class\s+|struct\s+)?(?!return\b|delete\b|goto\b)"
                                     r"(?:ig\w*Ref<\s*(\w+)\s*>|(\w+)\s*" + TEMPLATE_ARGS + r"[*\s])"
                                     r"\s*\**\s*(\w+)\s*(?:\[[^\];]*\]\s*)*;", body, re.M):
                    self.fields[name].setdefault(f.group(3), f.group(1) or f.group(2))
                    self.pfields[(name, id(t))][f.group(3)] = f.group(1) or f.group(2)
                # member functions' return types (namefill3: chained calls `a->f()->g(`)
                for f in re.finditer(r"(?:ig\w*Ref<\s*(\w+)\s*>|\b(\w+)\s*\*+)\s*&?\s*(\w+)\s*\(", body):
                    self.rets[name].setdefault(f.group(3), f.group(1) or f.group(2))
                self._nested(name, p, t, body, m.end())
                tp = re.match(r"template\s*<([^<>{};]*)>", m.group(0))
                if tp:                  # tools8: `template <class T>`: the parameters' names
                    self.tparams.setdefault(name, [x.split()[-1] for x in tp.group(1).split(",") if x.split()])
        self.texts = {p: t for p, t in texts.items() if p.parts[len(ROOT.parts)] in ("src", "include")}
        self._scopes = {}
        self.typedef, self.globals, self.declared = {}, {}, set()
        self.file_globals = {}          # id(text) -> the globals that file declares (namefill3)
        for p, t in heads_first:
            if p.parts[len(ROOT.parts)] in ("src", "include"):
                self.declared |= set(re.findall(r"^\s*(?:class|struct)\s+(\w+)\s*;", t, re.M))
                here = self.file_globals[id(t)] = {}
                for m in re.finditer(r"^(?:static\s+)?(?:extern\s+(?:\"C\"\s+)?)?(?:ig\w*Ref<\s*(\w+)\s*>\s*|(\w+)\s*\*\s*)(\w+)\s*[;=]",
                                     t, re.M):
                    self.globals.setdefault(m.group(3), m.group(1) or m.group(2))
                    here.setdefault(m.group(3), m.group(1) or m.group(2))
                for m in re.finditer(r"^(?:static\s+)?ig\w*Ref<\s*(\w+)\s*>\s*(\w+)\s*\(\s*NULL\s*\)\s*;", t, re.M):
                    here.setdefault(m.group(2), m.group(1))      # igRef<T> D_X(NULL);
                for m in re.finditer(r"typedef\s+ig\w*Ref<\s*(\w+)\s*>\s*(\w+)\s*;", t):
                    self.typedef.setdefault(m.group(2), m.group(1))
                for m in re.finditer(r"typedef\s+(?:class\s+|struct\s+)?(\w+)\s*\*\s*(\w+)\s*;", t):
                    self.typedef.setdefault(m.group(2), m.group(1))
                # fieldren1: struct values (`extern UnkCardMgr g_card_manager;`, `UnkX D_X[4];`)
                # and view typedefs (`typedef struct UnkA UnkB;`)
                for m in re.finditer(r"^(?:static\s+)?(?:extern\s+(?:\"C\"\s+)?)?(?:const\s+)?(?:struct\s+|class\s+)?(\w+)\s+"
                                     r"(\w+)\s*(?:\[[^\];]*\]\s*)*[;=]", t, re.M):
                    if m.group(1) in self.bodies and m.group(1) not in ("return", "typedef"):
                        self.globals.setdefault(m.group(2), m.group(1))
                        here.setdefault(m.group(2), m.group(1))
                for m in re.finditer(r"typedef\s+(?:class\s+|struct\s+)?(\w+)\s+(\w+)\s*;", t):
                    if m.group(1) != m.group(2) and m.group(1) in self.bodies:
                        self.typedef.setdefault(m.group(2), m.group(1))

    def _nested(self, owner, p, t, body, off):
        """renamefast1: the anonymous `struct {` / `union {` bodies inside owner's body. One
        that declares a member (`struct { ... } stats;`) becomes the class `Owner::stats`, the
        type of owner's field `stats` (so `tmp.stats.unk140` resolves); an unnamed one's members
        stay owner's. Kept out of `bodies`, so member rows do not see them."""
        pos = 0
        while True:
            m = ANON_BODY.search(body, pos)
            if not m:
                return
            depth, i = 1, m.end()
            while depth and i < len(body):
                depth += {"{": 1, "}": -1}.get(body[i], 0)
                i += 1
            inner = body[m.end():i - 1]
            tail = ANON_TAIL.match(body, i)
            if tail:
                syn = f"{owner}::{tail.group(1)}"
                self.nested[syn].append((p, off + m.end(), off + i - 1))
                self.fields[owner].setdefault(tail.group(1), syn)
                self.pfields[(owner, id(t))][tail.group(1)] = syn
                for f in FIELD_DECL.finditer(inner):
                    self.fields[syn].setdefault(f.group(3), f.group(1) or f.group(2))
                    self.pfields[(syn, id(t))][f.group(3)] = f.group(1) or f.group(2)
            self._nested(f"{owner}::{tail.group(1)}" if tail else owner, p, t, inner, off + m.end())
            pos = i

    def scope_typedefs(self, p):
        """tools8: {name: what it names} of the `typedef <type> NAME;` lines in p and the files
        p includes (`#include "x.h"`, followed through), as param_sig spells them."""
        if p in self._scopes:
            return self._scopes[p]
        out, seen, todo = {}, set(), [p]
        while todo:
            q = todo.pop()
            if q in seen or q not in self.texts:
                continue
            seen.add(q)
            t = COMMENT.sub(" ", self.texts[q])
            for m in re.finditer(r"^\s*typedef\s+([\w\s*&]+?)\s*\b(\w+)\s*;", t, re.M):
                out.setdefault(m.group(2), m.group(1).strip())
            for inc in re.findall(r'^\s*#\s*include\s*[<"]([^">]+)[">]', t, re.M):
                todo += [x for x in self.texts if x.as_posix().endswith("/" + inc)]
        self._scopes[p] = out
        return out

    def spans(self, c):
        """The body spans of c: a class's, or a nested anonymous struct's (`Owner::field`)."""
        return self.bodies.get(c, []) + self.nested.get(c, [])

    def chain(self, c):
        out = []
        while c and c not in out:
            out.append(c)
            c = self.base.get(c)
        return out

    def declares(self, c, member):
        return member in self.decl.get(c, ())

    def method_ret(self, c, method):
        for k in self.chain(c):
            if method in self.rets.get(k, {}):
                t = self.rets[k][method]
                return self.typedef.get(t, t)
        if method == "instantiateFromPool" and c in self.bodies:    # IG_DECLARE's static
            return c
        return None

    def field_type(self, c, field):
        for k in self.chain(c):
            own = self.pfields.get((k, self.cur), {})
            if field in own:
                return self.typedef.get(own[field], own[field])
            if field in self.fields.get(k, {}):
                return self.typedef.get(self.fields[k][field], self.fields[k][field])
        return None


_TEXTS = {}
_HEADS = {}
_CODE = {}


def rd_cache(p):
    return _TEXTS[p] if p in _TEXTS else rd(p)


def enclosing_function(text, pos):
    """(class, start of the body) of the member function definition around pos, else (None, 0)."""
    heads = _HEADS.get(id(text))
    if heads is None:
        found = list(FUNC_HEAD.finditer(text))
        heads = _HEADS[id(text)] = ([m.start() for m in found], found)
    k = bisect.bisect_left(heads[0], pos) - 1
    best = heads[1][k] if k >= 0 else None
    if not best or best.end() > pos:
        return None, 0
    depth, i = 1, best.end()
    while depth and i < pos:
        depth += {"{": 1, "}": -1}.get(text[i], 0)
        i += 1
    return (best.group(1), best.end()) if depth else (None, 0)


KEYWORDS = {"return", "if", "while", "for", "switch", "sizeof", "case", "else", "do", "new", "delete"}
CAST = re.compile(r"^\(\s*(?:const\s+)?(?:class\s+|struct\s+)?(\w+)\s*\*+\s*\)$")


def postfix_start(text, j, lo):
    """Start of the postfix expression (`a->b(c)[i].d`, `X::f(y)`, `(...)`) ending at j."""
    i, left = j, None          # left: the leftmost token so far ("id", "group", "op")
    while i > lo:
        k = i
        while k > lo and text[k - 1] in " \t\r\n":
            k -= 1
        c = text[k - 1] if k > lo else ""
        if c in ")]" and left in (None, "group", "op"):
            depth, m = 0, k - 1
            while m >= lo:
                depth += 1 if text[m] in ")]" else -1 if text[m] in "([" else 0
                if depth == 0:
                    break
                m -= 1
            if m < lo:
                return None
            if left == "group" and CAST.match(text[m:k]):
                break                                   # (T*)(x): the cast takes the whole postfix
            i, left = m, "group"
        elif (c.isalnum() or c == "_") and left in (None, "group", "op"):
            m = k
            while m > lo and (text[m - 1].isalnum() or text[m - 1] == "_"):
                m -= 1
            if text[m:k] in KEYWORDS:
                break
            i, left = m, "id"
        elif left == "id" and text[k - 2:k] in ("->", "::"):
            i, left = k - 2, "op"
        elif left == "id" and c == ".":
            i, left = k - 1, "op"
        else:
            break
    return i if left in ("id", "group") else None


def postfix_tokens(s):
    out, i = [], 0
    while i < len(s):
        c = s[i]
        if c in " \t\r\n":
            i += 1
        elif c in "([":
            depth, k = 0, i
            while k < len(s):
                depth += 1 if s[k] in "([" else -1 if s[k] in ")]" else 0
                if depth == 0:
                    break
                k += 1
            out.append(s[i:k + 1])
            i = k + 1
        elif s.startswith("->", i) or s.startswith("::", i):
            out.append(s[i:i + 2])
            i += 2
        elif c == ".":
            out.append(".")
            i += 1
        else:
            m = re.match(r"\w+", s[i:])
            if not m:
                return None
            out.append(m.group(0))
            i += m.end()
    return out


def expr_type(cl, s, var, funcs, cls, depth=0):
    """The class an expression's value points to, from declared types only; else None."""
    s = s.strip()
    if depth > 8 or not s:
        return None
    level = 0
    for i, c in enumerate(s):                # (a = b): the class of a
        level += 1 if c in "([" else -1 if c in ")]" else 0
        if c == "=" and level == 0 and s[i + 1:i + 2] != "=" and s[i - 1:i] not in ("=", "!", "<", ">"):
            return expr_type(cl, s[:i], var, funcs, cls, depth + 1)
    while s[:1] in "*&":                    # *x, &x: same class for member lookup
        s = s[1:].strip()
    m = re.match(r"\(\s*(?:const\s+)?(?:class\s+|struct\s+)?(\w+)\s*\*+\s*\)", s)
    if m:                                   # (T*)x / (T**)(x)
        return cl.typedef.get(m.group(1), m.group(1))
    toks = postfix_tokens(s)
    if not toks:
        return None
    t, k = None, 1
    first = toks[0]
    if first[0] == "(":
        t = expr_type(cl, first[1:-1], var, funcs, cls, depth + 1)
    elif first == "this":
        t = cls
    elif len(toks) > 3 and toks[1] == "::" and toks[3][:1] == "(":
        t, k = cl.method_ret(first, toks[2]), 4
    elif len(toks) > 1 and toks[1][:1] == "(":
        t = funcs.get(first) or (cl.method_ret(cls, first) if cls else None)
        t, k = cl.typedef.get(t, t), 2
    else:
        t = var(first)
    while k < len(toks) and t is not None:
        tok = toks[k]
        if tok in ("->", ".") and k + 1 < len(toks):
            name = toks[k + 1]
            if k + 2 < len(toks) and toks[k + 2][:1] == "(":
                t, k = cl.method_ret(t, name), k + 3
            else:
                t, k = cl.field_type(t, name), k + 2
        elif tok[:1] == "[":
            k += 1
        else:
            return None
    return t


def object_type(cl, text, pos, cls, fstart, funcs):
    """The class of the object expression that ends just before pos (`expr->` or `expr.`)."""
    cl.cur = id(text)
    start = postfix_start(text, pos, max(fstart, pos - 400))
    if start is not None:
        def var(name):
            return _var_type(cl, text, name, fstart, pos, cls)
        t = expr_type(cl, text[start:pos], var, funcs, cls)
        if t is not None:
            return t
    return _object_type_v1(cl, text, pos, cls, fstart, funcs)


MACRO_DEF = re.compile(r"^[ \t]*#[ \t]*define[ \t]+(\w+)(?:\(([^)]*)\))?", re.M)


def macro_object_type(cl, text, pos, funcs):
    """The class of `expr->` / `expr.` ending at pos inside a `#define` body: the expression is
    typed at every expansion of the macro in the same file (before its #undef), with the macro's
    parameters replaced by the arguments of that expansion and the variables looked up in the
    function around it. One class when every expansion agrees, else None."""
    d = None
    for m in MACRO_DEF.finditer(text, 0, pos):
        d = m
    if d is None:
        return None
    end = d.end()
    while True:                                  # the body runs to the first unescaped newline
        nl = text.find("\n", end)
        if nl < 0 or text[nl - 1:nl] != "\\" and text[nl - 2:nl] != "\\\r":
            break
        end = nl + 1
    if nl < 0 or pos > nl:
        return None
    start = postfix_start(text, pos, d.end())
    if start is None:
        return None
    expr = text[start:pos]
    name, params = d.group(1), [p.strip() for p in (d.group(2) or "").split(",") if p.strip()]
    undef = re.compile(r"^[ \t]*#[ \t]*undef[ \t]+" + re.escape(name) + r"\b", re.M).search(text, nl)
    stop = undef.start() if undef else len(text)
    types = set()
    site_re = re.compile(r"\b" + re.escape(name) + (r"\s*\(" if params else r"\b"))
    for site in site_re.finditer(text, nl, stop):
        spos = site.start()
        e = expr
        if params:                               # the arguments, split at top-level commas
            args, depth, cur, k = [], 0, "", site.end()
            while k < stop:
                c = text[k]
                if c in "([{":
                    depth += 1
                elif c in ")]}":
                    if depth == 0:
                        break
                    depth -= 1
                elif c == '"':
                    q = text.index('"', k + 1)
                    while text[q - 1] == "\\":
                        q = text.index('"', q + 1)
                    cur += text[k:q + 1]
                    k = q + 1
                    continue
                if c == "," and depth == 0:
                    args.append(cur)
                    cur = ""
                else:
                    cur += c
                k += 1
            args.append(cur)
            if len(args) != len(params):
                return None
            sub = dict(zip(params, args))
            e = re.sub(r"\b\w+\b", lambda w: "(" + sub[w.group(0)] + ")" if w.group(0) in sub else w.group(0), expr)
        scls, fs = enclosing_function(text, spos)
        if not fs:
            return None
        cl.cur = id(text)
        types.add(expr_type(cl, e, lambda v: _var_type(cl, text, v, fs, spos, scls), funcs, scls))
    return types.pop() if len(types) == 1 else None


def _var_type(cl, text, first, fstart, j, cls):
    known = lambda w: w in cl.bodies or w in cl.typedef or w in cl.declared   # noqa: E731
    t = None
    decl_re = re.compile(r"(?:ig\w*Ref<\s*(\w+)\s*>|\b(\w+))\s*[*&]*\s*\b" + re.escape(first) + r"\s*[=;,)\[(]")
    for d in decl_re.finditer(text[fstart:j]):          # the last declaration before the call
        w = d.group(1) or d.group(2)
        if d.group(1) or known(w):
            t = w
    sig_start = text.rfind("(", 0, fstart)
    if t is None and sig_start >= 0:                     # a parameter
        for d in decl_re.finditer(text[sig_start:fstart]):
            w = d.group(1) or d.group(2)
            if d.group(1) or known(w):
                t = w
    if t is None and cls:
        t = cl.field_type(cls, first)
    if t is None:                                        # this file's global, then any file's
        t = cl.file_globals.get(id(text), {}).get(first) or cl.globals.get(first)
    return cl.typedef.get(t, t)


def _object_type_v1(cl, text, pos, cls, fstart, funcs):
    j = pos
    while j > 0 and text[j - 1] in " \t":
        j -= 1
    head = text[max(fstart, j - 200):j]
    m = re.search(r"\(\s*\*\s*\(\s*(\w+)\s*\*\*\s*\)[^;]*\)$", head)            # (*(T**)(x))
    if not (m and m.group(0).count("(") == m.group(0).count(")")):
        m = re.search(r"\(\s*\(\s*(\w+)\s*\*+\s*\)[^;]*\)(?:\[[^\]]*\])?$", head)   # ((T*)x) / ((T**)x)[i]
    if m and m.group(0).count("(") == m.group(0).count(")"):
        return cl.typedef.get(m.group(1), m.group(1))
    m = re.search(r"(\w+)\s*\([^()]*\)$", head)                                   # f(...)->
    if m and m.group(1) in funcs:
        return funcs[m.group(1)]
    m = re.search(r"((?:\w+|\(\s*\*\s*\w+\s*\))(?:\s*(?:->|\.)\s*\w+)*)$", head)   # a->_b, (*a)
    if not m:
        return None
    parts = re.split(r"\s*(?:->|\.)\s*", m.group(1))
    first = re.sub(r"[()*\s]", "", parts[0])
    known = lambda w: w in cl.bodies or w in cl.typedef or w in cl.declared   # noqa: E731
    if first == "this":
        t = cls
    else:
        t = None
        decl_re = re.compile(r"(?:ig\w*Ref<\s*(\w+)\s*>|\b(\w+)\s*[*&]*)\s*\b" + re.escape(first) + r"\s*[=;,)\[(]")
        for d in decl_re.finditer(text[fstart:j]):          # the last declaration before the call
            w = d.group(1) or d.group(2)
            if d.group(1) or known(w):
                t = w
        sig_start = text.rfind("(", 0, fstart)
        if t is None and sig_start >= 0:                     # a parameter
            for d in decl_re.finditer(text[sig_start:fstart]):
                w = d.group(1) or d.group(2)
                if d.group(1) or known(w):
                    t = w
        if t is None and cls:
            t = cl.field_type(cls, first)
        if t is None:
            t = cl.globals.get(first)
        t = cl.typedef.get(t, t)
    for f in parts[1:]:
        if t is None:
            return None
        t = cl.field_type(t, f)
    return t


def _is_w(c):
    return c.isalnum() or c == "_"          # the regex \w of a str pattern


# `Class::member`, `Class<Args>::member` (tools7: `x->igTDataList<igObject*>::vfunc44()`), one
# level of nested arguments (`igTDataList<igRef<igNode> >`); group 1 is the class or template
QUAL_ARGS = r"(?:\s*<(?:[^<>;(){}]|<[^<>;(){}]*>)*>)?"


def qual_re(old_m):
    return re.compile(r"\b(\w+)" + QUAL_ARGS + r"\s*::\s*(" + re.escape(old_m) + r")\b")


def qual_starts(text, j):
    """The only start a qual_re(NAME) match with NAME at j can have."""
    k = j
    while k > 0 and text[k - 1].isspace():
        k -= 1
    if k < 2 or text[k - 2:k] != "::":
        return ()
    k -= 2
    while k > 0 and text[k - 1].isspace():
        k -= 1
    if k > 0 and text[k - 1] == ">":       # template arguments: back over the balanced <...>
        depth, i = 0, k - 1
        while i >= 0:
            depth += {">": 1, "<": -1}.get(text[i], 0)
            if depth == 0 or text[i] in ";(){}":
                break
            i -= 1
        if i < 0 or depth:
            return ()
        k = i
        while k > 0 and text[k - 1].isspace():
            k -= 1
    s = k
    while s > 0 and _is_w(text[s - 1]):
        s -= 1
    return (s,) if s < k else ()


def call_starts(text, j):
    """The starts a `(->|\\.|(?<!...))\\s*NAME\\s*\\(` match with NAME at j can have."""
    w = j
    while w > 0 and text[w - 1].isspace():
        w -= 1
    return range(max(0, w - 2), j + 1)


def finditer_near(pat, text, at, starts):
    """pat.finditer(text), found from the occurrences of `at` (a pattern with a literal prefix,
    fast to search) instead of trying pat at every position: each match of pat holds an
    occurrence of `at` at j and starts at one of starts(text, j) (renamefast1)."""
    pos, j = 0, 0
    while True:
        o = at.search(text, j)
        if not o:
            return
        j = o.start()
        if j >= pos:
            for s in starts(text, j):
                if s >= pos:
                    m = pat.match(text, s)
                    if m:
                        yield m
                        pos = m.end()
                        break
        j += 1


MANGLE_BASE = {"void": "v", "bool": "b", "char": "c", "signed char": "Sc", "unsigned char": "Uc",
               "short": "s", "unsigned short": "Us", "int": "i", "unsigned int": "Ui", "unsigned": "Ui",
               "long": "l", "unsigned long": "Ul", "long long": "x", "unsigned long long": "Ux",
               "float": "f", "double": "d", "wchar_t": "w"}


def untypedef(prm, tdefs):
    """prm with its type's typedef names replaced by what they name (tools8: `u32 n` ->
    `unsigned int n`, followed through chains), or None when a `const` meets a typedef'd
    pointer (`const igString` is `char* const`, not spelt here)."""
    for _ in range(6):
        ids = [m for m in re.finditer(r"[A-Za-z_]\w*", prm) if m.group(0) not in ("const", "struct", "class")]
        if len(ids) > 1 and " ".join(m.group(0) for m in ids) not in MANGLE_BASE:
            ids = ids[:-1]                      # the parameter's name stays
        hit = next((m for m in ids if m.group(0) in tdefs and tdefs[m.group(0)] != m.group(0)), None)
        if hit is None:
            return prm
        val = tdefs[hit.group(0)]
        if re.search(r"[*&]", val) and re.search(r"\bconst\b", prm):
            return None
        prm = prm[:hit.start()] + val + prm[hit.end():]
    return None


def param_sig(params, cl, const=False, tdefs=None, targs=None):
    """The CodeWarrior mangled signature (`FUiUs`, `CFv`) of a declaration's parameter list
    (`unsigned int size, unsigned short align`), or None for a type it cannot spell (a
    template type, a function pointer, a default argument). tdefs: the typedefs in scope
    (Classes.scope_typedefs); targs: a template class's parameters as its instance mangles
    them (`{"T": "P8igObject"}` for `igTDataList<P8igObject>`) (tools8)."""
    out = []
    params = params.strip()
    for prm in ([] if params in ("", "void") else params.split(",")):
        if "=" in prm or "(" in prm or "<" in prm or "[" in prm or "..." in prm:
            return None
        if tdefs:
            prm = untypedef(prm, tdefs)
            if prm is None or "<" in prm or "(" in prm:
                return None
        toks = re.findall(r"\w+|[*&]", prm)
        quals, words, ptr = "", [], ""
        for i, w in enumerate(toks):
            if w in "*&":
                ptr = ("P" if w == "*" else "R") + ptr
            elif w == "const":
                if words and ptr:
                    return None                 # `T* const`: not spelt here
                quals = "C"
            elif w in ("struct", "class"):
                continue
            elif not ptr:
                words.append(w)
        if len(words) > 1 and " ".join(words) not in MANGLE_BASE:
            words = words[:-1]                  # the parameter's name
        base = " ".join(words)
        if base in MANGLE_BASE:
            m = MANGLE_BASE[base]
        elif len(words) == 1 and targs and base in targs:
            m = targs[base]
        elif len(words) == 1 and base in cl.bodies:
            m = f"{len(base)}{base}"
        else:
            return None
        out.append(ptr + quals + m)
    return ("C" if const else "") + "F" + ("".join(out) or "v")


PARAM_LIST = re.compile(r"(?<![\w.>:])~?[A-Za-z_]\w*\s*\(([^(){};]*)\)\s*(?:const\b\s*)?(?=[;{:=])")


def blank_params(body, name):
    """body with the parameters called name blanked (avname5: `vfunc7C(bool wait)` beside a new
    member `wait`): the name in a declaration's or inline body's parameter list, and its uses in
    that inline body (they are the parameter's). Same length as body."""
    word = re.compile(r"\b" + re.escape(name) + r"\b")
    out = list(body)
    for m in PARAM_LIST.finditer(body):
        pieces, at = m.group(1).split(","), m.start(1)
        hit = False
        for piece in pieces:
            decl = piece.split("=", 1)[0]
            toks = re.findall(r"\w+", decl)
            if len(toks) > 1 and toks[-1] == name:
                w = list(word.finditer(decl))[-1]
                out[at + w.start():at + w.end()] = " " * len(name)
                hit = True
            at += len(piece) + 1
        if hit:
            j = m.end()
            while j < len(body) and body[j] not in ";{":
                j += 1
            if j < len(body) and body[j] == "{":     # the inline body: its uses are the parameter's
                depth, i = 1, j + 1
                while depth and i < len(body):
                    depth += {"{": 1, "}": -1}.get(body[i], 0)
                    i += 1
                for w in word.finditer(body, j, i):
                    out[w.start():w.end()] = " " * len(name)
    return "".join(out)


def overload_clash(cl, k, new_m, sigs, sym_files, insts=()):
    """Why class k's own `new_m` blocks giving a family of signatures sigs that name, or None
    when the new member is an overload (tools7): every `new_m` k's bodies hold is a member
    function declaration whose signature (spelt from its parameters, param_sig) is known and
    none of those signatures, nor of k's `new_m__<len>k<sig>` symbols, is one of sigs (the
    parameter types of the mangled names differ). A field, an inline call, a parameter type
    param_sig cannot spell or the same signature is a clash. insts: the rows' mangled classes;
    a template k's parameters are spelt from its one instance among them (tools8)."""
    targs = None
    mine = {c for c in insts if class_base(c) == k and "<" in c}
    if k in cl.tparams and len(mine) == 1:
        inner, args, depth, cur = next(iter(mine))[len(k) + 1:-1], [], 0, ""
        for ch in inner:
            depth += {"<": 1, ">": -1}.get(ch, 0)
            if ch == "," and depth == 0:
                args.append(cur)
                cur = ""
            else:
                cur += ch
        args.append(cur)
        if len(args) == len(cl.tparams[k]):
            targs = dict(zip(cl.tparams[k], args))
    have = set()
    pat = re.compile(r"(?<![\w])" + re.escape(new_m) + r"__(\d+)([\w<>,*&]+)")
    for _p, t in sym_files:
        for m in (pat.finditer(t) if new_m + "__" in t else ()):
            parts = member_parts(m.group(0))
            if parts and class_base(parts[1]) == k:
                have.add(parts[2])
    same = sorted(have & sigs)
    if same:
        return f"{k} already has a member {new_m} with the same signature ({same[0]})"
    decl = re.compile(r"(?<![\w.>:])" + re.escape(new_m) + r"\s*\(([^(){};]*)\)\s*(const\b)?\s*(?:=\s*0\s*)?;")
    word = re.compile(r"\b" + re.escape(new_m) + r"\b")
    for p, s, e in cl.bodies.get(k, ()):
        body = COMMENT.sub(lambda c: " " * len(c.group(0)), (_TEXTS[p] if p in _TEXTS else rd_cache(p))[s:e])
        body = blank_params(body, new_m)
        # declarations only outside inline bodies: there `lock();` is a call (tools8)
        flat, depth = [], 0
        for ch in body:
            depth += ch == "{"
            flat.append(ch if depth == 0 or ch in "{}" else " ")
            depth -= ch == "}" and depth > 0
        found = list(decl.finditer("".join(flat)))
        if len(found) != len(word.findall(body)):
            return f"{k} already has a member {new_m}"      # a field, an inline body, a call
        for m in found:
            sig = param_sig(m.group(1), cl, bool(m.group(2)), cl.scope_typedefs(p), targs)
            if sig is None:
                return f"{k} already has a member {new_m} ({m.group(1).strip()}: signature not known)"
            if sig in sigs:
                return f"{k} already has a member {new_m} with the same signature ({sig})"
    return None


def free_funcs(texts):
    """{function: the class its return value points to} of the free functions in src/ and include/."""
    funcs = {}
    for p, t in texts.items():
        if p.parts[len(ROOT.parts)] in ("src", "include"):
            for m in re.finditer(r"^(?:extern\s+\"C\"\s+)?(?:static\s+)?(?:ig\w*Ref<\s*(\w+)\s*>\s*|(\w+)\s*\*\s*)(\w+)\s*\([^;{)]*\)\s*[;{]",
                                 t, re.M):
                funcs.setdefault(m.group(3), m.group(1) or m.group(2))
    return funcs


def member_call_re(name):
    """`obj->name(`, `obj.name(` or a bare `name(`: group 1 the operator (empty when bare), 2 the name."""
    return re.compile(r"(->|\.|(?<![\w:>.~]))\s*(" + re.escape(name) + r")\s*\(")


def call_class(cl, p, t, code, m, funcs, inner_spans):
    """(True, class) of the object a member_call_re() match m in file p (text t, code its text
    with comments blanked) calls on: the class of `obj` in `obj->name(` / `obj.name(` (None when
    it cannot be typed), the enclosing member function's class for a bare `name(`. (False, None)
    for a bare call that is no member call (a free call, a class-body declaration, `X::name(`)."""
    if m.group(1) in ("->", "."):
        cls, fs = enclosing_function(t, m.start(1))
        if not fs:          # an inline body in a class (igSemaphoreLock's constructor)
            if p not in inner_spans:
                inner_spans[p] = [(s, e, c) for c, spans in cl.bodies.items() for (q, s, e) in spans if q == p]
            inner = [(s, c) for s, e, c in inner_spans[p] if s <= m.start(1) < e]
            if inner:
                fs, cls = max(inner)
        return True, (object_type(cl, t, m.start(1), cls, fs, funcs) if fs else
                      macro_object_type(cl, t, m.start(1), funcs))
    pos = m.start(2)
    if code[max(0, pos - 2):pos] == "::":
        return False, None
    cls, fs = enclosing_function(t, pos)
    if not fs or not cls:
        return False, None  # a declaration in a class body (handled above) or a free call
    return True, cls


def member_edits(todo, texts, skip=()):
    """Source-level renames for the rows whose old name is a C++ member (`vfunc84__11igLongTimerFv`
    -> `getResetTime__11igLongTimerFv`): {path: [(start, end, new)]} and the refused rows
    {old: why}. A virtual keeps one name across its hierarchy, so the member is renamed in every
    class that declares it below the topmost declaring base (the family): its declarations,
    `Class::member` definitions and qualified calls, and the calls `obj->member(` / `obj.member(`
    / `member(` whose object is of a family class (or derives from the topmost one)."""
    _TEXTS.clear()
    _TEXTS.update(texts)
    cl = Classes(texts)
    funcs = free_funcs(texts)
    fam = {}                      # (top, old member) -> {"new": set, "classes": set, "rows": []}
    refused = {}
    sym_files = [(p, t) for p, t in texts.items() if p.name == "symbol_addrs.txt"]
    for r in todo:
        if r["kind"] != "function":
            continue
        a, b = member_parts(r["old"]), member_parts(r["new"])
        if not a or not b or a[1:] != b[1:] or a[0] == b[0] or class_base(a[1]) not in cl.bodies:
            continue
        old_m, c, _sig = a[0], class_base(a[1]), a[2]
        top = c
        for k in cl.chain(c):
            if not r.get("applied"):
                if cl.declares(k, old_m):
                    top = k
            # an applied row: its new name, except in a base where that name is an overload
            # with other parameters, another virtual (igObject's readFilePostProcess() above
            # igDirEntry's readFilePostProcess(igIGBFile*))
            elif cl.declares(k, b[0]) and (k == c or overload_clash(cl, k, b[0], {a[2]}, sym_files, {a[1]})):
                top = k
        f = fam.setdefault((top, old_m), {"new": set(), "rows": []})
        f["new"].add(b[0])
        f["rows"].append(r)
    edits = defaultdict(list)
    all_classes = list(cl.bodies)
    inner_spans = {}
    for (top, old_m), f in fam.items():
        members = {c for c in all_classes if top in cl.chain(c) and (c == top or cl.declares(c, old_m))}
        new_m = next(iter(f["new"]))
        why = None
        if len(f["new"]) > 1:
            why = f"{top}::{old_m}'s family gets several names {sorted(f['new'])}"
        else:
            have = {r["old"] for r in f["rows"]}
            sym_pat = re.compile(r"(?<![\w])" + re.escape(old_m) + r"__(\d+)([\w<>,*&]+)")
            for p, t in sym_files:
                for m in (sym_pat.finditer(t) if old_m + "__" in t else ()):
                    c = class_base(m.group(2)[:int(m.group(1))])
                    if c in members and m.group(0) not in have:
                        why = f"{m.group(0)} (same virtual) has no row"
                        break
            # rentool1: once a row of the family is applied, the family's own classes carry
            # the new name (re-applying converts old-name code merged later); only a base
            # above the family that has it is a clash
            done = any(r.get("applied") for r in f["rows"])
            sigs = {member_parts(r["old"])[2] for r in f["rows"]}
            for c in members:
                for k in cl.chain(c):
                    if done and top in cl.chain(k):
                        continue
                    if new_m in cl.words.get(k, ()):
                        why = why or overload_clash(cl, k, new_m, sigs, sym_files,
                                                    {member_parts(r["old"])[1] for r in f["rows"]})
        hits = []
        unresolved = []
        decl_pat = re.compile(r"(?<![\w.>:])" + re.escape(old_m) + r"(?=\s*\()")
        for c in members:
            for p, s, e in cl.bodies[c]:
                code = COMMENT.sub(lambda c: " " * len(c.group(0)), texts[p][s:e])
                for m in decl_pat.finditer(code):
                    hits.append((p, s + m.start(), s + m.end()))
                for m in ():
                    hits.append((p, m.start(), m.end()))
        qual = qual_re(old_m)
        call = member_call_re(old_m)
        qual_at = re.compile(re.escape(old_m) + r"\b")
        call_at = re.compile(re.escape(old_m) + r"(?=\s*\()")
        for p, t in texts.items():
            if old_m not in tokens(t):      # (each match of qual or call is a whole token)
                continue
            for m in finditer_near(qual, t, qual_at, qual_starts):
                if m.group(1) in members or (m.group(1) in cl.bodies and top in cl.chain(m.group(1))):
                    hits.append((p, m.start(2), m.end(2)))
            if p.parts[len(ROOT.parts)] not in ("src", "include"):
                continue
            code = _CODE[p] if p in _CODE else _CODE.setdefault(p, COMMENT.sub(lambda c: " " * len(c.group(0)), t))
            for m in finditer_near(call, code, call_at, call_starts):
                pos = m.start(2)
                if any(h[0] == p and h[1] == pos for h in hits):
                    continue
                ok, ty = call_class(cl, p, t, code, m, funcs, inner_spans)
                if not ok:
                    continue
                if ty is not None and not any(cl.declares(k, old_m) for k in cl.chain(ty)):
                    ty = None           # a class that cannot have the member: the object's type is a guess
                if ty is None:
                    unresolved.append(f"{p.relative_to(ROOT).as_posix()}:{t.count(chr(10), 0, pos) + 1}")
                elif ty in members or top in cl.chain(ty):
                    hits.append((p, pos, m.end(2)))
                elif any(k in members for k in cl.chain(ty)):
                    hits.append((p, pos, m.end(2)))
        if not why and unresolved:
            # a call on an object of unknown class: safe only if no class outside the family
            # declares the member
            others = [c for c in all_classes if c not in members and cl.declares(c, old_m)]
            if others:
                why = (f"{len(unresolved)} call(s) of {old_m} on an object of unknown class "
                       f"({', '.join(unresolved[:3])}) and {len(others)} other classes declare it")
            else:
                for u in unresolved:
                    pass
        if why:
            for r in f["rows"]:
                refused[r["old"]] = why
            continue
        if unresolved:
            code_pat = member_call_re(old_m)
            for p, t in texts.items():
                if p.parts[len(ROOT.parts)] in ("src", "include") and old_m in tokens(t):
                    for m in code_pat.finditer(t):
                        hits.append((p, m.start(2), m.end(2)))
        held = sorted({h[0].stem for h in hits if h[0].stem in skip})
        if held:
            for r in f["rows"]:
                refused[r["old"]] = f"skipped: {old_m} is renamed in {', '.join(held)} (--skip-units)"
            continue
        for p, s, e in set(hits):
            edits[p].append((s, e, new_m))
    return edits, refused


# ---------------------------------------------------------------- field rows (fieldren1)

FIELD_OLD = re.compile(r"^([A-Za-z_]\w*)\.([A-Za-z_]\w*)$")
# a member declarator: `name`, `name[4]`, `name : 4`, or a function pointer's `(*name)(args)`
DECLARATOR = re.compile(r"(?<![\w.>:])(?P<fp>(?<=\(\*)|(?<=\(\*\s))?(?P<name>[A-Za-z_]\w*)"
                        r"(?(fp)\s*\)\s*\((?:[^;{}()]|\([^;{}()]*\))*\)\s*(?=[;,])"
                        r"|\s*(?:\[[^\];{}]*\]\s*)*(?::\s*\w+\s*)?(?=[;,]))")


def blanked(p):
    """The text of p with its comments blanked (same length)."""
    if p not in _CODE:
        _CODE[p] = COMMENT.sub(lambda c: " " * len(c.group(0)), _TEXTS[p])
    return _CODE[p]


def body_fields(cl, c, only=None):
    """{field: [(path, start, end)]} of the declarators in the bodies of class c (in file `only`)."""
    out = defaultdict(list)
    for p, s, e in cl.bodies.get(c, ()):
        if only is None or p == only:
            for m in DECLARATOR.finditer(blanked(p), s, e):
                out[m.group("name")].append((p, m.start("name"), m.end("name")))
    return out


_CLANG_IX = []


def clang_field_uses(texts, spec):
    """rentool1: ({(file, byte offset)} of spec's declarations and uses, {(file, byte offset)} of
    every field use clang saw) from tools/fieldref.py, or None without clang ($CLANG or clang++
    on PATH; RENAME_NO_CLANG=1 turns it off). The index is built once per run."""
    import os
    import shutil
    if os.environ.get("RENAME_NO_CLANG") or not (os.environ.get("CLANG") or shutil.which("clang++")):
        return None
    if not _CLANG_IX:
        try:
            sys.path.insert(0, str(ROOT / "tools"))
            import fieldref
            ix = fieldref.Index()
        except (Exception, SystemExit) as e:          # (clangast exits when clang fails)
            print(f"fields: clang unavailable ({e}); the text resolver alone decides")
            _CLANG_IX.append(None)
            return None
        _CLANG_IX.extend([ix, fieldref, {k for u in ix.uses.values() for k in u}])
    if _CLANG_IX[0] is None:
        return None
    ix, fieldref, seen = _CLANG_IX
    sp, _bad = fieldref.spans(ix, ix.fields(spec))
    return {(f, o) for f, o, *_ in sp}, seen


def field_edits(rows, texts, skip=()):
    """Classify the `field` rows (`Type.oldField` -> `newField`, `Type.oldField@unit` for that
    unit's view only) and find their source-level renames: the declarator in every body of Type
    (every header or unit-local view of that name; the unit's own with @unit), and each access
    `x->oldField` / `x.oldField` (and a bare `oldField` in a member function of Type or a class
    derived from it) whose object resolves to Type or a class derived from it. Marks each row
    applied, or refused (row['bad']); returns ({row line: [(path, start, end, new)]}, {line:
    leftover accesses of an applied row}, {line: why} for rows refused at their accesses)."""
    _TEXTS.clear()
    _TEXTS.update(texts)
    cl = Classes(texts)
    funcs = {}
    srcs = [p for p in texts if p.parts[len(ROOT.parts)] in ("src", "include")]
    for p in srcs:
        for m in re.finditer(r"^(?:extern\s+\"C\"\s+)?(?:static\s+)?(?:ig\w*Ref<\s*(\w+)\s*>\s*|(\w+)\s*\*\s*)(\w+)\s*\([^;{)]*\)\s*[;{]",
                             texts[p], re.M):
            funcs.setdefault(m.group(3), m.group(1) or m.group(2))
    decl = {}

    def fdecl(c):
        if c not in decl:
            decl[c] = set(body_fields(cl, c))
        return decl[c]

    edits, left, refused, seen, inner_spans = defaultdict(list), {}, {}, {}, {}
    heads = [q for q in srcs if q.suffix in (".h", ".inc")]
    heads_posix = defaultdict(list)             # {base name: [(header, its path)]}, in order
    for q in heads:
        heads_posix[q.name].append((q, q.as_posix()))
    reach_memo, view_memo = {}, {}

    def reach(p):
        """p and the files it includes, transitively (matched by the include's path suffix)."""
        if p not in reach_memo:
            out, todo = {p}, [p]
            while todo:
                for inc in re.findall(r'^[ 	]*#[ 	]*include[ 	]*[<"]([^>"]+)[>"]', texts[todo.pop()], re.M):
                    for q, qs in heads_posix.get(inc.rsplit("/", 1)[-1], ()):
                        if q not in out and qs.endswith("/" + inc):
                            out.add(q)
                            todo.append(q)
            reach_memo[p] = out
        return reach_memo[p]

    def view(c, p):
        """The field names of the definitions of c that file p sees (None: it sees none)."""
        if (c, p) not in view_memo:
            seen_here = reach(p)
            names = None
            for q, s, e in cl.spans(c):
                if q in seen_here:
                    names = (names or set()) | {m.group("name") for m in DECLARATOR.finditer(blanked(q), s, e)}
            view_memo[(c, p)] = names
        return view_memo[(c, p)]
    for r in rows:
        if r["kind"] != "field" or r["bad"]:
            continue
        m = FIELD_OLD.match(r["old"])
        if not m:
            r["bad"] = "a field row's old name is Type.field"
            continue
        tname, old = m.groups()
        new = r["new"]
        unit_p = unit_source(texts, r["unit"]) if r.get("unit") else None
        if r.get("unit") and unit_p is None:
            r["bad"] = f"unit {r['unit']} has no source in src/"
            continue
        if not any(unit_p in (None, p) for p, _s, _e in cl.bodies.get(tname, ())):
            # rentool1: a type row renamed the struct after this row was written: follow it
            later = [x["new"] for x in rows if x["kind"] == "type" and not x["bad"] and x["old"] == tname
                     and (not x.get("unit") or not r.get("unit") or x["unit"] == r["unit"])]
            later = [n for n in later if any(unit_p in (None, p) for p, _s, _e in cl.bodies.get(n, ()))]
            if len(later) == 1:
                tname = later[0]
            else:
                # (a fold took the struct into another type: its fields went with it)
                r["bad"] = (f"stale: no struct {tname}" + (f" in {r['unit']}" if unit_p else " in src/ or include/")
                            + " (folded into another type or renamed by hand)")
                continue
        fields = body_fields(cl, tname, unit_p)
        r["applied"] = new in fields and old not in fields
        key = (tname, old, r.get("unit"))
        if key in seen and seen[key] != new:
            r["bad"] = f"{r['old']} has another row ({seen[key]})"
            continue
        seen[key] = new
        if not IDENT.match(new):
            r["bad"] = f"new name {new!r} is not a valid identifier"
            continue
        if not r["applied"]:
            if old not in fields:
                r["bad"] = f"{old} is not a field of {tname}" + (f" in {r['unit']}" if unit_p else "")
                continue
            have = [k for k in cl.chain(tname)[1:] if new in fdecl(k)] + (["it"] if new in fields else [])
            if have:
                r["bad"] = f"{new} is already a field of {have[0] if have[0] != 'it' else tname}"
                continue
            per_body = defaultdict(int)
            for p, s, _e in fields[old]:
                per_body[(p, max(b for q, b, _x in cl.bodies[tname] if q == p and b <= s))] += 1
            if max(per_body.values()) > 1:
                r["bad"] = f"{old} is declared more than once in a body of {tname} (nested struct): rename it by hand"
                continue
        hits = [] if r["applied"] else list(fields[old])
        unresolved, unres_at = [], []
        visible = {}
        # a function-pointer field (`void (*old)(...)`) is called as `x->old(...)`; any other
        # name followed by `(` is a member function's call, not this field's
        fptr = any(re.search(r"\(\s*\*\s*$", blanked(p)[max(0, s - 8):s]) for p, s, _e in fields.get(old, ()))
        call = "" if fptr else r"(?!\s*\()"
        acc = re.compile(r"(->|\.)\s*(" + re.escape(old) + r")(?![\w])" + call)
        bare = re.compile(r"(?<![\w.>:])" + re.escape(old) + r"(?![\w])" + call)
        for p in srcs:
            if unit_p is not None and p != unit_p:
                continue
            t = texts[p]
            if old not in t or view(tname, p) is None:
                continue                        # (a file that cannot see the struct)
            code = blanked(p)
            if p not in inner_spans:
                inner_spans[p] = [(s, e, c) for c, spans in cl.bodies.items() for (q, s, e) in spans if q == p]
            inner_all = inner_spans[p]

            def owner(ty, p=p):
                for k in cl.chain(ty):
                    names = view(k, p) or set()
                    # this file's view of it (or of a struct nested in it, `Type::stats`) must have the field
                    if k == tname or k.split("::")[0] == tname:
                        return "hit" if (new if r["applied"] else old) in names else None
                    if old in names:
                        return "other"
                return None
            for m in acc.finditer(code):
                pos = m.start(1)
                cls, fs = enclosing_function(t, pos)
                if not fs:
                    inner = [(s, c) for s, e, c in inner_all if s <= pos < e]
                    if inner:
                        fs, cls = max(inner)
                ty = object_type(cl, t, pos, cls, fs, funcs) if fs else macro_object_type(cl, t, pos, funcs)
                v = owner(ty) if ty else None
                if v == "hit":
                    hits.append((p, m.start(2), m.end(2)))
                elif v is None:
                    if p not in visible:
                        visible[p] = [c for c in cl.bodies if c != tname and old in fdecl(c) and tname not in cl.chain(c)
                                      and old in (view(c, p) or ())]
                    if visible[p]:
                        unresolved.append(f"{p.relative_to(ROOT).as_posix()}:{t.count(chr(10), 0, pos) + 1}")
                        unres_at.append((p, m.start(2), m.end(2)))
                    else:
                        hits.append((p, m.start(2), m.end(2)))
            for m in bare.finditer(code):         # implicit this in a member function
                pos = m.start()
                k = pos - 1                     # the last non-space character before it
                while k >= 0 and code[k].isspace():
                    k -= 1
                if k >= 0 and code[k] in ".>:":
                    continue
                cls, fs = enclosing_function(t, pos)
                if not fs or not cls or owner(cls) != "hit":
                    continue
                if re.search(r"\b(?!return\b|case\b|else\b|do\b|sizeof\b)\w+\s*[*&]*\s*\b" + re.escape(old) + r"\s*[=;,)\[]", t[t.rfind("(", 0, fs):pos]):
                    continue                    # a local or parameter of that name
                hits.append((p, m.start(), m.end()))
        if unresolved and not r["applied"]:
            got = clang_field_uses(texts, f"{tname}.{old}" + (f"@{r['unit']}" if r.get("unit") else ""))
            if got is not None:
                # rentool1: clang types the accesses this resolver cannot. An access clang gives to
                # this field is renamed, one it gives to another field is not; one clang never
                # saw (an `#if 0` block) stays unresolved. A text hit clang gives to another
                # field is a disagreement: refuse the row.
                ours, seen_uses = got
                key = lambda p, s: (p.relative_to(ROOT).as_posix(), len(texts[p][:s].encode("utf-8", "surrogateescape")))
                odd = [h for h in hits if key(h[0], h[1]) in seen_uses and key(h[0], h[1]) not in ours]
                if odd:
                    refused[r["line"]] = ("clang gives these accesses to another field: "
                                          + ", ".join(f"{p.relative_to(ROOT).as_posix()}:{texts[p].count(chr(10), 0, s) + 1}"
                                                      for p, s, _e in odd[:3]))
                    continue
                left_un = []
                for (p, s, e), u in zip(unres_at, unresolved):
                    k = key(p, s)
                    if k in ours:
                        hits.append((p, s, e))
                    elif k not in seen_uses:
                        left_un.append(u)
                unresolved = left_un
        if r["applied"]:
            if hits:
                left[r["line"]] = sorted({f"{p.relative_to(ROOT).as_posix()}:{texts[p].count(chr(10), 0, s) + 1}"
                                          for p, s, _e in hits})
        elif unresolved:
            refused[r["line"]] = (f"{len(unresolved)} access(es) of {old} on an object of unknown type "
                                  f"({', '.join(unresolved[:3])}) where another struct has a field {old}")
            continue
        held = sorted({p.stem for p, _s, _e in hits if p.stem in skip})
        if held:
            refused[r["line"]] = f"skipped: {old} is renamed in {', '.join(held)} (--skip-units)"
            continue
        for p, s, e in set(hits):
            edits[r["line"]].append((p, s, e, new))
    return edits, left, refused


def qualified_left(applied, texts):
    """tools7: the qualified calls and definitions (`Class::old`, `Class<Args>::old`,
    `x->Base::old(`) in src/ and include/ code that still name an applied member row's old
    member, on a class that is a row's class or derives from one: [(where, old, new)]."""
    want = defaultdict(dict)                    # old member -> {row class: new member}
    for r in applied:
        if r["kind"] != "function":
            continue
        a, b = member_parts(r["old"]), member_parts(r["new"])
        if a and b and a[1:] == b[1:] and a[0] != b[0]:
            want[a[0]][class_base(a[1])] = b[0]
    out = []
    if not want:
        return out
    src = {p: t for p, t in texts.items() if p.parts[len(ROOT.parts)] in ("src", "include")}
    cl = None
    for old_m, by_class in sorted(want.items()):
        pat, at = qual_re(old_m), re.compile(re.escape(old_m) + r"\b")
        for p, t in src.items():
            if old_m not in tokens(t):
                continue
            code = COMMENT.sub(lambda c: " " * len(c.group(0)), t)
            for m in finditer_near(pat, code, at, qual_starts):
                if cl is None:
                    cl = Classes(texts)
                hit = [k for k in cl.chain(m.group(1)) if k in by_class]
                if hit:
                    where = f"{p.relative_to(ROOT).as_posix()}:{t.count(chr(10), 0, m.start(2)) + 1}"
                    out.append((where, f"{code[m.start():m.end()]}", by_class[hit[0]]))
    return out


def unqualified_left(applied, texts):
    """tools8: the unqualified member calls (`obj->old(`, `obj.old(`, a bare `old(` in a member
    function) in src/ and include/ code that still name an applied member row's old member, on
    an object whose class is resolved (declared variable, member or a call's return type, as
    member_edits types them) and lies in the row's family: the class's chain holds a row's
    class or a base that declares the new member, and no class of it declares the old one
    (that call is another member's): [(where, call, new)]."""
    want = defaultdict(dict)                    # old member -> {family class: new member}
    rows_of = defaultdict(list)
    for r in applied:
        if r["kind"] != "function":
            continue
        a, b = member_parts(r["old"]), member_parts(r["new"])
        if a and b and a[1:] == b[1:] and a[0] != b[0]:
            rows_of[a[0]].append((class_base(a[1]), b[0]))
    src = {p: t for p, t in texts.items() if p.parts[len(ROOT.parts)] in ("src", "include")}
    hot = [m for m in sorted(rows_of) if any(m in tokens(t) for t in src.values())]
    out = []
    if not hot:
        return out
    _TEXTS.clear()
    _TEXTS.update(texts)
    cl = Classes(texts)
    funcs, inner_spans = free_funcs(texts), {}
    for old_m in hot:
        for c, new_m in rows_of[old_m]:
            want[old_m][c] = new_m
            for k in cl.chain(c):
                if cl.declares(k, new_m):
                    want[old_m].setdefault(k, new_m)
        call, at = member_call_re(old_m), re.compile(re.escape(old_m) + r"(?=\s*\()")
        for p, t in src.items():
            if old_m not in tokens(t):
                continue
            code = COMMENT.sub(lambda c: " " * len(c.group(0)), t)
            for m in finditer_near(call, code, at, call_starts):
                ok, ty = call_class(cl, p, t, code, m, funcs, inner_spans)
                if not ok or ty is None:
                    continue
                chain = cl.chain(ty)
                if any(cl.declares(k, old_m) for k in chain):
                    continue
                hit = [k for k in chain if k in want[old_m]]
                if hit:
                    where = f"{p.relative_to(ROOT).as_posix()}:{t.count(chr(10), 0, m.start(2)) + 1}"
                    s = m.start()
                    if m.group(1):              # the object expression, from the start of its line
                        s = postfix_start(code, m.start(1), code.rfind("\n", 0, m.start(1)) + 1)
                        s = m.start() if s is None else s
                    out.append((where, f"{ty}: {code[s:m.end()].strip()}", want[old_m][hit[0]]))
    return out


# tools7: text a doc quotes on purpose (a tool's examples of old and new names) sits between
# these markers, `<!-- rename: keep -->` ... `<!-- rename: end -->` in a .md file (any comment
# syntax works: only the words are matched); --apply leaves it as written and --check skips it
KEEP_OPEN, KEEP_CLOSE = "rename: keep", "rename: end"


def kept_regions(text):
    """The (start, end) spans between keep markers; an open marker without an end keeps the rest."""
    out, pos = [], 0
    while KEEP_OPEN in text[pos:]:
        s = text.index(KEEP_OPEN, pos)
        e = text.find(KEEP_CLOSE, s)
        e = len(text) if e < 0 else e + len(KEEP_CLOSE)
        out.append((s, e))
        pos = e
    return out


def outside_kept(text, fn):
    """text with fn applied to each part outside the keep markers."""
    kept = kept_regions(text)
    if not kept:
        return fn(text)
    out, pos = [], 0
    for s, e in kept:
        out += [fn(text[pos:s]), text[s:e]]
        pos = e
    return "".join(out) + fn(text[pos:])


def blank_kept(text):
    """text with the kept regions' characters blanked (newlines stay, so line numbers hold)."""
    for s, e in kept_regions(text):
        text = text[:s] + re.sub(r"[^\n]", " ", text[s:e]) + text[e:]
    return text


def apply_edits(text, spans):
    for s, e, new in sorted(set(spans), reverse=True):
        text = text[:s] + new + text[e:]
    return text


def replace_all(text, rows):
    """Whole-word replacement of every row's old name, plus a type's mangled forms."""
    plain = {r["old"]: r["new"] for r in rows}
    hit = words_in(text, plain) if plain else ()
    if hit:
        text = word_re(hit).sub(lambda m: plain[m.group(1)], text)
    for r in rows:
        if r["kind"] != "type":
            continue
        if str(len(r["old"])) + r["old"] not in text:
            continue
        pat = mangled_re(r["old"])
        if not pat.search(text):
            continue
        touched = set()

        def sub(m, r=r):
            return f"{len(r['new'])}{r['new']}"
        # collect the changed tokens to fix enclosing template lengths
        for m in re.finditer(r"[^\s;:,()\"`|]*" + str(len(r["old"])) + re.escape(r["old"]) + r"[^\s;:,()\"`|]*", text):
            touched.add(pat.sub(sub, m.group(0)))
        text = pat.sub(sub, text)
        text = fix_template_lengths(text, touched)
    return text


def update_symbol_addrs(text, rows, syms):
    """Add a line for each renamed splat name that symbol_addrs.txt does not have yet."""
    add = []
    addrs = set(syms.values())
    olds = {x["old"] for x in rows}
    for r in rows:
        if r["new"] in olds:
            continue  # a later row renames this name again (chain)
        if r["kind"] == "type" or r["new"] in syms:
            continue
        if r["old"] in syms:
            continue  # renamed in place by replace_all
        m = SPLAT_NAME.match(r["old"])
        if not m:
            continue
        if int(m.group(2), 16) in addrs:
            continue  # the address already has a named line (renamed in place)
        kind = " // type:func" if m.group(1) == "func" else ""
        line = f"{r['new']} = 0x{m.group(2)};{kind}"
        if line not in add:  # the same row in two blocks adds one line
            add.append(line)
    if add:
        if not text.endswith("\n"):
            text += "\n"
        if "// Names from config/renames.tsv" not in text:
            text += "// Names from config/renames.tsv (tools/rename.py)\n"
        text += "\n".join(add) + "\n"
    return text


def mark_proposed(rows):
    if not PROPOSED.is_file():
        return 0
    lines, n = rd(PROPOSED).split("\n"), 0
    olds = {r["old"]: r["new"] for r in rows}
    for i, line in enumerate(lines):
        if not line.startswith("| `") or "applied (rename.py)" in line:
            continue
        cells = line.split(" | ")
        if len(cells) < 3:
            continue
        m = re.fullmatch(r"\| `([^`]+)`", cells[0])
        n2 = re.fullmatch(r"`([^`]+)`", cells[1])
        if m and n2 and olds.get(m.group(1)) == n2.group(1):
            cells[1] += "; applied (rename.py)"
            lines[i] = " | ".join(cells)
            n += 1
    if n:
        wr(PROPOSED, "\n".join(lines))
    return n


WHY_MAX = 120


def why(evidence):
    """The Why cell: the evidence's first sentence, cut to WHY_MAX characters at a word end
    (and before an unclosed backtick), `|` escaped for the table."""
    t = " ".join((evidence or "").split())
    m = re.match(r"(.+?[.!?])(?=\s+[A-Z`(]|$)", t)
    if m:
        t = m.group(1)
    if len(t) > WHY_MAX:
        t = t[:WHY_MAX].rsplit(" ", 1)[0]
        if t.count("`") % 2:
            t = t[:t.rfind("`")].rstrip()
        t = t.rstrip(" ,;:(") + " ..."
    return t.replace("|", "\\|") or "-"


def write_md(rows, syms, ranges):
    out = ["# Renamed symbols", "",
           "Written by `tools/rename.py` from the applied rows of `config/renames.tsv` (do not edit).",
           "Logs (`docs/matching-log.md`, `docs/hard-functions-done.md`, `handoff/`) keep the old names; "
           "search this table for them. Why is the first sentence of the row's evidence column, cut to "
           f"{WHY_MAX} characters; the row in `config/renames.tsv` has the rest.", "",
           "| Old | New | Kind | Unit | Lane | Why |", "|---|---|---|---|---|---|"]
    for r in rows:
        if r["kind"] in ("type", "field"):
            unit = "-"
        else:
            a = syms.get(r["new"])
            unit = unit_of(a, ranges) if a is not None else "-"
        out.append(f"| `{r['old']}` | `{r['new']}` | {r['kind']} | {unit or '-'} | {r['lane'] or '-'} "
                   f"| {why(r.get('evidence'))} |")
    wr(OUT_MD, "\n".join(out) + "\n")


def say(r, why):
    """Print a row --apply leaves out: `stale:` (both names gone, or a duplicate of an applied
    row: nothing to do, rentool1) or `refused:` (the row needs a fix)."""
    if why.startswith("stale: "):
        print(f"stale: line {r['line']} {r['old']} -> {r['new']}: {why[7:]}")
    else:
        print(f"refused: line {r['line']} {r['old']} -> {r['new']}: {why}")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    g = ap.add_mutually_exclusive_group(required=True)
    g.add_argument("--apply", action="store_true")
    g.add_argument("--check", action="store_true")
    g.add_argument("--list", action="store_true")
    ap.add_argument("--lane", help="apply this lane's rows only")
    ap.add_argument("--skip-units", default="", help="comma-separated units whose rows are left out")
    ap.add_argument("--dry-run", action="store_true", help="print what --apply would do, write nothing")
    ap.add_argument("--tsv", help="read the rows from this file instead (for tests)")
    args = ap.parse_args()

    allrows = load_rows(Path(args.tsv) if args.tsv else TSV)
    # retired rows are listed, never applied; the table's union merge can bring the unmarked
    # copy of a retired row back from an older branch, and that copy retires with it
    gone = {(r["old"], r["new"], r["kind"]): r["retired"] for r in allrows if r.get("retired")}
    for r in allrows:
        if not r.get("retired") and (r["old"], r["new"], r["kind"]) in gone:
            r["retired"] = gone[(r["old"], r["new"], r["kind"])] + f" (line {r['line']} repeats a retired row)"
    rows = [r for r in allrows if not r.get("retired")]
    syms = symbols()
    fl = files()
    texts = {p: rd(p) for p in fl}
    asm_hits = asm_units([r["old"] for r in rows if r["new"] and r["kind"] != "field"],
                         [r["old"] for r in rows if r["kind"] == "type"]) if (ROOT / "asm").is_dir() else {}
    for r in rows:
        r["in_asm"] = bool(asm_hits.get(r["old"]))
    classify(rows, syms, texts)
    ranges = unit_ranges()
    skip = {u.strip().split("/")[-1] for u in args.skip_units.split(",") if u.strip()}
    fedits, fleft, frefused = field_edits(rows, texts, skip)

    if args.check or args.list:
        texts = {p: blank_kept(t) for p, t in texts.items()}       # quoted examples keep their names
        applied = [r for r in rows if not r["bad"] and r.get("applied")]
        bad = 0
        if args.list:
            for r in allrows:
                if r.get("retired"):
                    print(f"{r['lane'] or '-'}\t{r['old']}\t{r['new']}\t{r['retired']}")
                    continue
                why = r["bad"] or frefused.get(r["line"]) if r["kind"] == "field" else r["bad"]
                state = (why if why.startswith("stale: ") else "refused: " + why) if why else ("applied" if r.get("applied") else "pending")
                print(f"{r['lane'] or '-'}\t{r['old']}\t{r['new']}\t{state}")
            return 0
        for r in applied:                   # field rows: accesses still resolving to the old field
            for where in fleft.get(r["line"], ()):
                print(f"{where}: {r['old']} (applied as {r['new']})")
                bad += 1
        nfield = sum(1 for r in applied if r["kind"] == "field")
        applied = [r for r in applied if r["kind"] != "field"]
        glob = [r for r in applied if not r.get("unit")]
        gnames = {r["old"] for r in glob}
        for p, t in texts.items():
            pats = [(gnames, glob)] if glob else []
            local = [r for r in applied if r.get("unit") and in_scope(r, p)]   # old@unit: its unit only
            if local:
                pats.append(({r["old"] for r in local}, local))
            for names, rs in pats:
                hit = words_in(t, names)
                for m in (word_re(hit).finditer(t) if hit else ()):
                    line = t.count("\n", 0, m.start()) + 1
                    print(f"{p.relative_to(ROOT).as_posix()}:{line}: {m.group(1)} (applied as "
                          f"{next(r['new'] for r in rs if r['old'] == m.group(1))})")
                    bad += 1
        for r in applied:
            if r["kind"] == "type":
                mp = mangled_re(r["old"])
                for p, t in texts.items():
                    if not in_scope(r, p) or str(len(r["old"])) + r["old"] not in t:
                        continue
                    for m in mp.finditer(t):
                        print(f"{p.relative_to(ROOT).as_posix()}:{t.count(chr(10), 0, m.start()) + 1}: mangled {r['old']}")
                        bad += 1
        for where, old, new in qualified_left(applied, texts):
            print(f"{where}: qualified {old} (member applied as {new})")
            bad += 1
        for where, call, new in unqualified_left(applied, texts):
            print(f"{where}: call {call} (member applied as {new})")
            bad += 1
        print(f"check: {len(applied) + nfield} applied rows ({nfield} field), {bad} old names still present")
        return 1 if bad else 0

    skip_src = {}
    for u in skip:
        hit = list((ROOT / "src").rglob(u + ".c"))
        skip_src[u] = rd(hit[0]) if hit else ""
    todo = []
    for r in rows:
        if args.lane and args.lane not in (r["lane"], r.get("block")):
            continue
        if r["bad"]:
            say(r, r["bad"])
            continue
        if r["kind"] == "field" and r["line"] in frefused:
            print(f"refused: line {r['line']} {r['old']} -> {r['new']}: {frefused[r['line']]}")
            continue
        if skip and r["kind"] != "field":   # field_edits() held the field rows of skipped units
            a = r.get("addr") if not r.get("applied") else syms.get(r["new"])
            u = unit_of(a, ranges) if a is not None else None
            why = None
            if u and u.split("/")[-1] in skip:
                why = f"defined in {u}"
            else:
                w = re.compile(r"(?<![A-Za-z0-9_])" + re.escape(r["old"]) + r"(?![A-Za-z0-9_])")
                for su, t in skip_src.items():
                    if r["old"] in t and w.search(t):
                        why = f"named in {su}"
                        break
                if why is None:
                    for su in sorted(asm_hits.get(r["old"], ())):
                        if su.split("/")[-1] in skip:
                            why = f"named in {su}'s asm"
                            break
            if why:
                print(f"skipped: {r['old']} -> {r['new']}: {why}")
                continue
        todo.append(r)
    edits, refused = member_edits(todo, texts, skip)
    for r in [r for r in todo if r["old"] in refused]:
        print(f"refused: line {r['line']} {r['old']} -> {r['new']}: {refused[r['old']]}")
        todo.remove(r)
    if not todo:
        print("nothing to apply")
        return 0
    if edits:
        print(f"members: {sum(len(set(v)) for v in edits.values())} source-level renames in {len(edits)} files")
    nf = set()
    for r in todo:
        for p, s_, e, new in fedits.get(r["line"], ()) if r["kind"] == "field" else ():
            edits[p].append((s_, e, new))
            nf.add(p)
    if nf:
        print(f"fields: {sum(len(fedits.get(r['line'], ())) for r in todo if r['kind'] == 'field')} "
              f"source-level renames in {len(nf)} files")
    changed = []
    for p, t in texts.items():
        spans = edits.get(p, [])
        kept = kept_regions(t)
        if kept:            # tools7: quoted examples between the keep markers stay as written
            spans = [sp for sp in spans if not any(s <= sp[0] < e for s, e in kept)]
        t2 = apply_edits(t, spans)
        here = [r for r in todo if in_scope(r, p) and r["kind"] != "field"]
        n = outside_kept(t2, lambda s: replace_all(s, here))
        if p == SYMS:
            n = update_symbol_addrs(n, todo, syms)
            # lines added for function rows may carry a renamed type in their mangled name
            n = replace_all(n, [r for r in todo if r["kind"] == "type"])
        if n != t:
            changed.append(p)
            if not args.dry_run:
                wr(p, n)
    units = set()
    for r in todo:
        units |= asm_hits.get(r["old"], set())
    print(f"apply: {len(todo)} rows ({sum(1 for r in todo if not r.get('applied'))} new), "
          f"{len(changed)} files changed, {len(units)} units' objects stale")
    for p in changed:
        print("  changed", p.relative_to(ROOT).as_posix())
    if args.dry_run:
        return 0
    for u in sorted(units):
        for o in (ROOT / "build" / "expected" / f"{u}.o",
                  *(ROOT / "build" / "objdiff" / "src").glob(f"{u}.c*.o")):
            if o.is_file():
                o.unlink()
                print("  deleted", o.relative_to(ROOT).as_posix())
    n = mark_proposed(todo)
    if n:
        print(f"  marked {n} rows of docs/proposed-names.md applied")
    syms = symbols()
    words = set()
    for p in fl:
        if p.parts[len(ROOT.parts)] in ("src", "include"):
            words |= set(code_words(rd(p)))
    done = [r for r in rows if not r["bad"] and (r["kind"] == "field" and (r.get("applied") or r in todo) or
            r["kind"] not in ("type", "field") and r["new"] in syms or r["kind"] == "type" and r["new"] in words)]
    write_md(done, syms, ranges)
    print(f"  wrote docs/renamed-symbols.md ({len(done)} rows); now run configure.py (a rename needs no --split), the build, "
          "tools/fnindex.py")
    return 0


if __name__ == "__main__":
    sys.exit(main())
