#!/usr/bin/env python3
"""Collect the proposals and open targets the lanes leave in their hand-offs and check each one
against the current tree; write docs/open-work.md.

    python tools/openwork.py [--out docs/open-work.md] [--report build/LANE/report.json] [--tsv FILE]

Sources: every `handoff/*.md` and the rulings in `docs/contributing.md` that say "waits for" or
"a later lane". A hand-off is free prose in a common shape: paragraphs or list items led by
"Done", "Open", "Left", "Next", "Proposals", "Field proposals", "Data:", "Name candidates" and so
on. Each line takes the mode of the last lead seen (done, open, proposal), and from it:
- symbol proposals: `OLD -> NEW` or `OLD could be NEW` with OLD a placeholder (func_, D_,
  script_op_<table>_<n>, vfuncXX) or any old name in an arrow pair, in open or proposal lines;
- field proposals: `Type.field -> name` anywhere outside done lines, and `0xNN ... \\`name\\``
  in proposal lines with the type taken from the last known type name on the line or paragraph;
- open targets: every placeholder named on an open line, and every named function in backticks.
Proposal lines that give none of these are kept as quoted lines with their source.

Checks: a func_/D_ name is renamed when config/symbol_addrs.txt has another name at its address;
other old names are open while they still appear in src/, include/ or symbol_addrs.txt, and
renames.tsv says what they became. A field proposal is closed when the type (or a base) declares
the proposed name, or has another non-placeholder field at that offset. A target is done when
renamed or matched (objdiff 100% and no INCLUDE_ASM line left); a placeholder that has a comment
but no name is listed apart. The report (objdiff's report.json) gives unit, size and match.
"""
import argparse
import json
import re
import sys
import time
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

PH = r"(?:func_[0-9A-F]{8}|D_[0-9A-F]{8}(?:_[0-9A-F]+)?|script_op_[0-9A-F]{6}_\d+|vfunc[0-9A-F]+(?:__\w+)?)"
PH_RE = re.compile(r"\b" + PH + r"\b")
IDENT = r"[A-Za-z_][\w:<>@]*"
ARROW = re.compile(r"`?(" + IDENT + r")`?\s+(?:->|could be|could become|should be)\s+(?:a name like\s*)?`?(" + IDENT + r")`?")
FIELD_ARROW = re.compile(r"`?([A-Z]\w*)\.(\w+)`?\s*(?:\(0x[0-9A-Fa-f]+\))?\s+->\s+`?(?:[A-Z]\w*\.)?(\w+)`?")
FIELD_OFF_ARROW = re.compile(r"\b0x([0-9A-Fa-f]{1,5})\s+`(\w+)(?:\[[^\]]*\])?`\s+->\s+`(\w+)`")
FIELD_NAMED = re.compile(r"`([A-Z]\w*)\.(\w+)`[^`]*(?:`[^`]*`[^`]*)?\bfield name\s+`(\w+)`")
NOT_NAMES = {"a", "an", "the", "it", "return", "void", "int", "bool", "igResult", "and", "or", "is", "be", "not"}
FIELD_OFF = re.compile(r"\b0x([0-9A-Fa-f]{1,4})\b(?:/0x[0-9A-Fa-f]+)?\s*(?:\([^()]*\))?\s*:?\s*(?:field name\s*|name\s*)?`(\w+)`")
BACKTICK = re.compile(r"`(\w+)`")

LEADS = [
    ("done", re.compile(r"^(#+\s*)?(done|rows?\b|exact|handbook|scripts?\b|what worked|avoid|tools\b|skip\b|read\b|gates|"
                        r"watch\b|moved by|field changes made|commented|guarded|byte-identical|check at the merge)", re.I)),
    ("prop", re.compile(r"^(#+\s*)?(proposals?|field proposals?|data\b|name candidates|names? for|symbol renames|"
                        r"renames? (for|left)|doubt|not applied)", re.I)),
    ("open", re.compile(r"^(#+\s*)?(open|left\b|next\b|functions left|not reached|not started|still open|"
                        r"targets?\b|remaining|blocked|later\b|in order)", re.I)),
]
PROP_HINT = re.compile(r"propos|candidate|not applied|not taken|for the orchestrator|could be|for later|"
                       r"waits? for|for other headers", re.I)


def lane_key(name):
    m = re.match(r"(.*?)(\d+)$", name)
    return (m.group(1), int(m.group(2))) if m else (name, 0)


# ------------------------------------------------------------------ tree

class Tree:
    def __init__(self, report_path):
        t0 = time.time()
        self.words = defaultdict(set)          # identifier -> {src unit or 'include' or 'config'}
        self.asm_lines = set()                 # names on an INCLUDE_ASM line
        self.commented = set()
        self.types = {}                        # type name -> (bases, body)
        files = sorted((ROOT / "src").rglob("*.c")) + sorted((ROOT / "src").rglob("*.cpp")) + \
            sorted((ROOT / "include").rglob("*.h"))
        tok = re.compile(r"[A-Za-z_]\w*")
        inc = re.compile(r"^\s*INCLUDE_ASM\([^)]*?,\s*([\w<>:@]+)\s*\)")
        defn = re.compile(r"^[A-Za-z_][\w\s\*&:<>,]*?\b([A-Za-z_]\w*)\s*\([^;]*$")
        for p in files:
            rel = p.relative_to(ROOT).as_posix()
            unit = rel[4:].rsplit(".", 1)[0] if rel.startswith("src/") else "include"
            text = p.read_text(encoding="utf-8", errors="replace")
            for w in set(tok.findall(text)):
                self.words[w].add(unit)
            lines = text.splitlines()
            prev = ""
            for line in lines:
                m = inc.match(line)
                if m:
                    self.asm_lines.add(m.group(1))
                name = m.group(1) if m else None
                if not name and line[:1].isalpha() and not line.startswith(("if", "else", "return", "typedef", "struct", "extern", "static const")):
                    d = defn.match(line)
                    name = d.group(1) if d else None
                if name and (prev.endswith("*/") or prev.startswith("//")):
                    self.commented.add(name)
                if line.strip():
                    prev = line.strip()
            self._types(text)
        self.addr_name = {}
        self.sym_names = set()
        for line in (ROOT / "config" / "symbol_addrs.txt").read_text(encoding="utf-8").splitlines():
            m = re.match(r"\s*([^\s=]+)\s*=\s*0x([0-9A-Fa-f]+)", line)
            if m:
                self.sym_names.add(m.group(1))
                self.addr_name.setdefault(int(m.group(2), 16), m.group(1))
        self.renames = {}                      # old -> (new, kind, lane)
        self.field_rows = {}
        for line in (ROOT / "config" / "renames.tsv").read_text(encoding="utf-8").splitlines():
            parts = line.split("\t")
            if line.startswith("#") or len(parts) < 4:
                continue
            if parts[2] == "field":
                self.field_rows[parts[0]] = (parts[1], parts[3])
            else:
                self.renames.setdefault(parts[0], (parts[1], parts[2], parts[3]))
        self.fn = {}                           # name -> (unit, size, fuzzy)
        if report_path and report_path.exists():
            rep = json.loads(report_path.read_text(encoding="utf-8"))
            for u in rep.get("units", []):
                for f in u.get("functions", []):
                    self.fn[f["name"]] = (u["name"], int(f.get("size") or 0), f.get("fuzzy_match_percent") or 0.0)
        self.load_s = time.time() - t0

    def _types(self, text):
        for m in re.finditer(r"\b(?:struct|class|union)\s+(\w+)\s*(:[^{;]*)?\{", text):
            body = self._brace(text, m.end() - 1)
            bases = re.findall(r"(\w+)\s*(?:,|$)", (m.group(2) or "").replace("public", ""))
            old = self.types.get(m.group(1))
            self.types[m.group(1)] = (bases + (old[0] if old else []), body + (old[1] if old else ""))
        for m in re.finditer(r"\btypedef\s+(?:struct|union)\s*\w*\s*\{", text):
            body = self._brace(text, m.end() - 1)
            end = m.end() - 1 + len(body)
            n = re.match(r"\s*\}?\s*(\w+)\s*;", text[end:end + 80])
            if n:
                self.types.setdefault(n.group(1), ([], body))

    @staticmethod
    def _brace(text, i):
        depth = 0
        for j in range(i, min(len(text), i + 200000)):
            c = text[j]
            if c == "{":
                depth += 1
            elif c == "}":
                depth -= 1
                if depth == 0:
                    return text[i:j + 1]
        return text[i:i + 2000]

    def exists(self, name):
        return name in self.words or name in self.sym_names or name in self.fn

    def current(self, name):
        """(state, current name, how): state 'open' when the name is still in the tree."""
        m = re.match(r"(?:func|D)_([0-9A-F]{8})$", name)
        if m:
            cur = self.addr_name.get(int(m.group(1), 16))
            if cur and cur != name:
                return "closed", cur, "renamed"
        if "@" in name:
            base, unit = name.split("@", 1)
            if any(u.endswith("/" + unit) for u in self.words.get(base, ())):
                return "open", name, ""
        elif self.exists(name):
            return "open", name, ""
        seen, cur = set(), name
        while cur in self.renames and cur not in seen:
            seen.add(cur)
            cur = self.renames[cur][0]
        if cur != name:
            return "closed", cur, "renamed"
        return "closed", None, "gone"

    def resolve_type(self, t):
        seen = set()
        while t not in self.types and t in self.renames and t not in seen:
            seen.add(t)
            t = self.renames[t][0]
        if t not in self.types and t.startswith("Unk") and t[3:] in self.types:
            t = t[3:]                          # folded into the named type (fold lanes)
        return t if t in self.types else None

    def field_at(self, t, off, depth=0):
        """(field names at offset off in t or its bases, all words of the bodies)."""
        if t not in self.types or depth > 6:
            return [], set()
        bases, body = self.types[t]
        names = []
        for line in body.splitlines():
            m = re.search(r"/\*\s*0x([0-9A-Fa-f]+)\s*\*/\s*[^;]*?\b(\w+)\s*(?:\[[^\]]*\])?\s*(?::\s*\d+)?\s*;", line)
            if m and off is not None and int(m.group(1), 16) == off:
                names.append(m.group(2))
        words = set(re.findall(r"\w+", body))
        for b in bases:
            n2, w2 = self.field_at(b, off, depth + 1)
            names += n2
            words |= w2
        return names, words


def is_placeholder_field(n):
    return bool(re.match(r"(?:unk|pad|field|f)_?[0-9A-Fa-f]+$", n)) or n.startswith("unk")


# ------------------------------------------------------------------ extraction

def sources():
    for p in sorted((ROOT / "handoff").glob("*.md"), key=lambda p: lane_key(p.stem)):
        yield p.stem, p.read_text(encoding="utf-8", errors="replace").splitlines(), "handoff/" + p.name
    text = (ROOT / "docs" / "contributing.md").read_text(encoding="utf-8").splitlines()
    for i, line in enumerate(text, 1):
        if re.search(r"waits? for|a later lane", line):
            m = re.match(r"- \(([^,)]+)", line)
            lane = "ruling " + (m.group(1) if m else "?")
            yield lane, ["Open: " + line[2:] if line.startswith("- ") else line], f"docs/contributing.md:{i}"


def extract(tree):
    props, fields, targets, quotes = [], [], [], []
    for lane, lines, src in sources():
        mode, typectx = "done", None
        for ln, raw in enumerate(lines, 1):
            line = raw.strip()
            if not line:
                typectx = None
                continue
            body = re.sub(r"^(?:[-*]|\d+[a-z]?\.)\s+", "", line)
            for kind, rx in LEADS:
                if rx.match(body):
                    mode = kind
                    break
            if mode == "done" and PROP_HINT.search(body) and not re.match(r"(?i)done", body):
                mode = "prop"
            where = f"{src}:{ln}" if src.startswith("handoff") else src
            quote = line[:220] + ("..." if len(line) > 220 else "")
            for t in BACKTICK.findall(line) + re.findall(r"\b([A-Z][a-z]\w*[A-Z]?\w*)\b", line):
                if tree.resolve_type(t):
                    typectx = t
            got = False
            if mode in ("open", "prop"):
                for m in list(FIELD_ARROW.finditer(line)) + list(FIELD_NAMED.finditer(line)):
                    fields.append(dict(lane=lane, src=where, type=m.group(1), old=m.group(2), off=None,
                                       new=m.group(3), quote=quote))
                    got = True
                for m in FIELD_OFF_ARROW.finditer(line):
                    if typectx:
                        fields.append(dict(lane=lane, src=where, type=typectx, old=m.group(2), off=int(m.group(1), 16),
                                           new=m.group(3), quote=quote))
                        got = True
                for m in ARROW.finditer(line):
                    old, new = m.group(1), m.group(2)
                    if "." in old or old == new or not re.search(r"[a-z_]", new) or new in NOT_NAMES:
                        continue
                    if re.fullmatch(r"[a-z][a-zA-Z0-9]*", old) and typectx:
                        fields.append(dict(lane=lane, src=where, type=typectx, old=old, off=None, new=new, quote=quote))
                        got = True
                        continue
                    is_type = old in tree.types or "@" in old
                    if (is_type and not re.match(r"[A-Z]", new)) or (not is_type and new in tree.types):
                        continue
                    if not (PH_RE.fullmatch(old) or old in tree.types or old in tree.fn or old in tree.sym_names
                            or old in tree.renames or old.startswith("g_") or "@" in old):
                        continue
                    props.append(dict(lane=lane, src=where, old=old, new=new, quote=quote))
                    got = True
            if mode == "prop":
                for m in FIELD_OFF.finditer(line):
                    if typectx and not PH_RE.fullmatch(m.group(2)):
                        fields.append(dict(lane=lane, src=where, type=typectx, old=None, off=int(m.group(1), 16),
                                           new=m.group(2), quote=quote))
                        got = True
                for m in re.finditer(r"(" + PH + r")\s*(?:\([^()]*\))?\s*(?:as|name|named|is)\s+`(\w+)`", line):
                    props.append(dict(lane=lane, src=where, old=m.group(1), new=m.group(2), quote=quote))
                    got = True
                if not got:
                    quotes.append(dict(lane=lane, src=where, quote=quote))
            if mode == "open":
                names = {n for n in PH_RE.findall(line) if not re.fullmatch(r"vfunc[0-9A-F]+", n)}
                names |= {b for b in BACKTICK.findall(line) if b in tree.fn}
                for n in sorted(names):
                    targets.append(dict(lane=lane, src=where, name=n, quote=quote))
    return props, fields, targets, quotes


# ------------------------------------------------------------------ checks

def check(tree, props, fields, targets):
    for p in props:
        state, cur, how = tree.current(p["old"])
        if state == "open":
            row = tree.renames.get(p["old"])
            p["state"] = "pending row" if row else "open"
            p["note"] = f"renames.tsv {row[2]} -> {row[0]}" if row else ""
        else:
            p["state"] = "closed"
            p["note"] = ("applied" if cur == p["new"] else f"now {cur}") if cur else "name gone"
    for f in fields:
        t = tree.resolve_type(f["type"])
        f["rtype"] = t or f["type"]
        if not t:
            f["state"], f["note"] = "check", "type not found (folded or renamed)"
            continue
        names, words = tree.field_at(t, f["off"])
        row = tree.field_rows.get(f"{f['type']}.{f['old']}") or tree.field_rows.get(f"{t}.{f['old']}")
        if names and f["new"] in names:
            f["state"], f["note"] = "closed", f"declared at 0x{f['off']:X}"
        elif names and all(is_placeholder_field(n) for n in names):
            f["state"], f["note"] = "open", "now " + "/".join(names)
        elif f["new"] in words:
            f["state"], f["note"] = "closed", f"declared ({f['new']})"
        elif f["old"] and f["old"] not in words:
            f["state"], f["note"] = "closed", "old field gone" + (f" (row {row[1]} -> {row[0]})" if row else "")
        elif names and not all(is_placeholder_field(n) for n in names):
            f["state"], f["note"] = "closed", "named " + "/".join(n for n in names if not is_placeholder_field(n))
        elif row:
            f["state"], f["note"] = "pending row", f"{row[1]} -> {row[0]}"
        else:
            f["state"] = "open"
            f["note"] = ("now " + "/".join(names)) if names else ("" if f["old"] else "offset not declared")
    for t in targets:
        state, cur, how = tree.current(t["name"])
        t["cur"] = cur or t["name"]
        info = tree.fn.get(cur or "")
        t["unit"], t["size"], t["fuzzy"] = (info[0], info[1], info[2]) if info else ("?", 0, 0.0)
        matched = info and info[2] >= 100.0 and cur not in tree.asm_lines
        if state == "closed" and not cur:
            t["state"], t["note"] = "closed", "name gone"
        elif PH_RE.fullmatch(t["name"]) and state == "closed" and not PH_RE.fullmatch(cur):
            t["state"], t["note"] = "closed", f"named {cur}" + (", matched" if matched else "")
        elif matched:
            t["state"], t["note"] = "closed", "matched"
        elif PH_RE.fullmatch(t["cur"]) and t["cur"] in tree.commented:
            t["state"], t["note"] = "commented", ""
        else:
            t["state"], t["note"] = "open", ""
    return props, fields, targets


# ------------------------------------------------------------------ output

def esc(s):
    return s.replace("|", "\\|")


def write(out, tree, props, fields, targets, quotes, secs):
    L = ["<!-- Generated by tools/openwork.py from handoff/*.md, docs/contributing.md and the tree; do not edit.",
         "     Regenerate: python tools/openwork.py (reads the objdiff report build/report.json; docs/building.md). -->", "",
         "# Open work from the hand-offs", "",
         "What the lanes' hand-offs proposed or left open and the tree has not taken up yet. Each entry names the "
         "hand-off line it comes from; the extraction is mechanical, so read that line before acting on it. "
         "Closed entries are only counted at the end. A placeholder that is matched but still unnamed counts "
         "as closed here; `python tools/namefill.py --report` lists those.", ""]
    quoted = set()

    def once(x):
        """The hand-off line after the first entry that comes from it; later ones point back."""
        if x["src"] in quoted:
            return " (same line)"
        quoted.add(x["src"])
        return ": " + x["quote"]

    def unit_of(name):
        info = tree.fn.get(name)
        if info:
            return info[0]
        us = sorted(u for u in tree.words.get(name, ()) if u != "include")
        return us[0] if us else "(headers)"

    openp = [p for p in props if p["state"] != "closed"]
    seen = {}
    for p in openp:
        seen.setdefault((p["old"], p["new"]), p)
    L += ["## Symbol proposals still open", "",
          "Old name, proposed name, source and note (a pending row is in `config/renames.tsv` but not applied).", ""]
    by_unit = defaultdict(list)
    for p in seen.values():
        by_unit["types" if p["old"].split("@")[0] in tree.types or re.match(r"Unk[A-Z]", p["old"]) else unit_of(p["old"])].append(p)
    for u in sorted(by_unit):
        L.append(f"### {u}")
        for p in sorted(by_unit[u], key=lambda p: p["old"]):
            note = f" ({p['state']}: {p['note']})" if p["note"] else (" (pending row)" if p["state"] == "pending row" else "")
            L.append(f"- `{p['old']}` -> `{p['new']}`, {p['src']}{note}" + once(p))
        L.append("")
    openf = {}
    for f in fields:
        if f["state"] != "closed":
            openf.setdefault((f["rtype"], f["old"] or f["off"], f["new"]), f)
    L += ["## Field proposals still open", ""]
    by_type = defaultdict(list)
    for f in openf.values():
        by_type[f["rtype"]].append(f)
    for t in sorted(by_type):
        L.append(f"### {t}")
        for f in sorted(by_type[t], key=lambda f: (f["off"] or 0, f["old"] or "")):
            what = f"`{f['old']}`" if f["old"] else f"0x{f['off']:X}"
            note = f" ({f['state']}: {f['note']})" if f["note"] else ""
            L.append(f"- {what} -> `{f['new']}`, {f['src']}{note}" + once(f))
        L.append("")
    tgt = {}
    for t in targets:
        if t["state"] in ("open", "commented"):
            e = tgt.setdefault(t["cur"], dict(t, lanes=[]))
            if t["lane"] not in e["lanes"]:
                e["lanes"].append(t["lane"])
            e["src"] = t["src"]
    L += ["## Open targets still open", "",
          "Functions an open-target list names that are neither renamed nor matched, by unit (most bytes first), "
          "then by size; the last hand-off that named it is the source. `commented` means a comment is in place "
          "but the placeholder name stays.", ""]
    units = defaultdict(list)
    for e in tgt.values():
        if not e["unit"].startswith("sdk/"):
            units[e["unit"] if e["unit"] != "?" else "data labels"].append(e)
    for u in sorted(units, key=lambda u: -sum(e["size"] for e in units[u])):
        es = sorted(units[u], key=lambda e: -e["size"])
        L.append(f"### {u} ({len(es)}, {sum(e['size'] for e in es)} bytes)")
        for e in es:
            tag = ", commented" if e["state"] == "commented" else ""
            fz = f", {e['fuzzy']:.1f}%" if e["fuzzy"] else ""
            L.append(f"- `{e['cur']}` {e['size']} B{fz}{tag}; {', '.join(e['lanes'])}; {e['src']}")
        L.append("")
    L += ["## Proposal lines not parsed", "",
          "Lines in a proposal paragraph that name no symbol or field the tool can read; most are about types or "
          "header shapes. Only lines that still name something in the tree are listed.", ""]
    nq = 0
    for q in quotes:
        ids = [w for w in re.findall(r"`(\w+)`", q["quote"])]
        if ids and any(tree.exists(w) for w in ids):
            L.append(f"- {q['src']}: {q['quote']}")
            nq += 1
    L.append("")
    count = lambda xs, s: sum(1 for x in xs if x["state"] == s)
    L += ["## Closed", "",
          f"Symbol proposals: {len(props)} lines, {count(props, 'closed')} closed (renamed, applied or gone), "
          f"{count(props, 'pending row')} with a pending row, {count(props, 'open')} open.",
          f"Field proposals: {len(fields)} lines, {count(fields, 'closed')} closed, "
          f"{count(fields, 'pending row')} with a pending row, {count(fields, 'open') + count(fields, 'check')} open or to check.",
          f"Open targets: {len(targets)} mentions, {count(targets, 'closed')} closed (renamed or matched), "
          f"{count(targets, 'commented')} commented only, {count(targets, 'open')} open; "
          f"{len(tgt)} distinct functions still open.", ""]
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text("\n".join(L), encoding="utf-8", newline="\n")
    return len(seen), len(openf), len(tgt), nq


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--out", default=str(ROOT / "docs" / "open-work.md"))
    ap.add_argument("--report", default=None, help="objdiff report.json (default: build/report.json, else the newest build/*/report.json)")
    ap.add_argument("--tsv", default=None, help="also write every extracted entry with its state as TSV")
    a = ap.parse_args()
    t0 = time.time()
    rep = Path(a.report) if a.report else ROOT / "build" / "report.json"
    if not rep.exists():
        cands = sorted((ROOT / "build").glob("*/report.json"), key=lambda p: p.stat().st_mtime)
        rep = cands[-1] if cands else None
    if not rep:
        sys.exit("no objdiff report.json found; pass --report")
    tree = Tree(rep)
    props, fields, targets, quotes = extract(tree)
    check(tree, props, fields, targets)
    n = write(Path(a.out), tree, props, fields, targets, quotes, time.time() - t0)
    if a.tsv:
        with open(a.tsv, "w", encoding="utf-8", newline="\n") as f:
            for kind, xs in (("symbol", props), ("field", fields), ("target", targets)):
                for x in xs:
                    old = x.get("old") or x.get("name") or (f"0x{x['off']:X}" if x.get("off") is not None else "")
                    if kind == "field":
                        old = f"{x['type']}.{old}"
                    f.write("\t".join([kind, x["state"], old, x.get("new", x.get("cur", "")) or "", x.get("note", ""),
                                       x["src"], x["quote"]]) + "\n")
    print(f"openwork: report {rep.relative_to(ROOT) if rep.is_relative_to(ROOT) else rep}; "
          f"open: {n[0]} symbol proposals, {n[1]} field proposals, {n[2]} targets, {n[3]} unparsed lines; "
          f"{time.time() - t0:.1f}s -> {a.out}")


if __name__ == "__main__":
    main()
