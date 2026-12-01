#!/usr/bin/env python3
"""Writes docs/function-index.md: one row per function of the code that is in scope for C.

    python tools/fnindex.py [--report build/report.json] [--out docs/function-index.md]

The scope is the CodeWarrior runtime, Alchemy, libpng, zlib (and the asm piece after zlib)
and the game code; the Sony SDK and libc are left out. Rows are sorted by address and
grouped by unit (the units of config/main.yaml). Columns:

- Address, Name: the first glabel of each asm/{matchings,nonmatchings}/UNIT/*.s file (the
  split's output, so the names are the current symbols), deduplicated by address.
- State: "C" when the unit's C file compiles it (the build's byte check confirms every
  compiled body), "guarded" for #ifdef NON_MATCHING / #else / INCLUDE_ASM, "asm" for a bare
  INCLUDE_ASM or an asm-only unit (tools/guarded.py reads the source). With a report file
  (default build/report.json, if present) a non-C function also gets objdiff's percentage.
- Proposed: the Proposed cell of the docs/proposed-names.md row whose Old cell names the
  function or its address, unless that row says it was applied. A row for a name the
  symbols no longer have is an applied rename and never matches.
- Purpose: the first sentence of the comment block right above the function in its C
  file; else the proposed-names evidence; else the first handbook sentence that names the
  function. Empty when none of them has one.
- Handbook: the docs/game-engine.md sections whose text names the function, by its symbol,
  its demangled Class::method, func_XXXXXXXX or its address (0x...).

The totals also split the guarded functions by the equivalence level their
docs/hard-functions.md row names (tools/hardkind.py's level(): runtime, static, or none),
and a warning names each row that gives a level while none of its functions is guarded.
A second warning names each Open row all of whose known functions are C (exact): such a row
belongs in docs/hard-functions-done.md.

Standard library only, deterministic (no dates, sorted output), a few seconds.
"""
import json
import re
import sys
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import guarded  # noqa: E402
import hardkind  # noqa: E402

CODE_END = 0x3D8748
SDK_START, SDK_END = 0x2790B8, 0x2A7270
PURPOSE_MAX = 160

_SUBSEG = re.compile(r'^\s*- \[0x([0-9A-Fa-f]+),\s*(c|asm),\s*([\w/]+)\]')
_GLABEL = re.compile(r'^glabel "?([^"\s,]+?)"?,?\s*$')
_VRAM = re.compile(r'^\s*/\*\s*[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\s')
_HEADING = re.compile(r'^(#{2,4})\s+(.*)$')
_SECNUM = re.compile(r'^(\d+(?:\.\d+)*)\.?\s')
_TOKEN = re.compile(r'~?[A-Za-z_]\w*(?:::~?\w+)?|0x[0-9A-Fa-f]+')
_DEF = re.compile(r'^[A-Za-z_][^;=()]*?(~?[A-Za-z_][\w]*(?:<[^()]*>)?(?:::~?[A-Za-z_]\w*)?)\s*\(')
_MANGLED = re.compile(r'^(.+?)__(\d+)(.*)$')


def units():
    """[(unit, start vram, is_c)] for the in-scope code units of config/main.yaml."""
    out = []
    for line in (ROOT / "config" / "main.yaml").read_text(encoding="utf-8").splitlines():
        m = _SUBSEG.match(line)
        if not m:
            continue
        vram = int(m.group(1), 16) - 0x80 + 0x100000
        name = m.group(3)
        if name.startswith("sdk/") or SDK_START <= vram < SDK_END or vram >= CODE_END:
            continue
        out.append((name, vram, m.group(2) == "c"))
    return out


def _glabels(path):
    """[(name, vram)] for each glabel of an .s file, with the vram of its first instruction."""
    out, pending = [], None
    for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
        m = _GLABEL.match(line)
        if m:
            pending = m.group(1)
            continue
        if pending:
            v = _VRAM.match(line)
            if v:
                out.append((pending, int(v.group(1), 16)))
                pending = None
    return out


def functions(unit, is_c):
    """{vram: name} for the unit."""
    found = {}
    if is_c:
        for d in ("matchings", "nonmatchings"):
            folder = ROOT / "asm" / d / unit
            if not folder.is_dir():
                continue
            for s in sorted(folder.glob("*.s")):
                labels = _glabels(s)
                if labels:
                    name, vram = labels[0]
                    found.setdefault(vram, name)
    else:
        s = ROOT / "asm" / f"{unit}.s"
        if s.is_file():
            for name, vram in _glabels(s):
                found.setdefault(vram, name)
    return {v: n for v, n in found.items() if v < CODE_END and not (SDK_START <= v < SDK_END)}


def demangle(name):
    """'Class::method' for a simple CodeWarrior mangled member name, else None."""
    m = _MANGLED.match(name)
    if not m:
        return None
    method, n, rest = m.group(1), int(m.group(2)), m.group(3)
    cls = rest[:n]
    if len(cls) < n or not re.fullmatch(r'\w+', cls) or not rest[n:].startswith("F"):
        return None
    if method == "__ct":
        method = cls
    elif method == "__dt":
        method = "~" + cls
    return f"{cls}::{method}"


def _first_sentence(text):
    text = " ".join(text.split())
    m = re.search(r'(?<![.\w]\w)\.(\s|$)', text)
    if m:
        text = text[:m.start() + 1]
    return text


def _clip(text):
    text = text.strip()
    if len(text) > PURPOSE_MAX:
        text = text[:PURPOSE_MAX].rstrip() + "..."
    if text.count("`") % 2:
        text = text.replace("`", "")
    return re.sub(r'(?<!\\)\|', r'\\|', text)


class Source:
    """A C file: definition and INCLUDE_ASM lines by name, and the comment above a line."""

    def __init__(self, path):
        self.lines = path.read_text(encoding="utf-8", errors="replace").splitlines() if path.is_file() else []
        self.defs, self.asm = {}, {}
        for i, line in enumerate(self.lines):
            m = guarded._INCLUDE_ASM.match(line.strip())
            if m:
                self.asm.setdefault(m.group(1), i)
                continue
            if line.rstrip().endswith(";") or line[:1] in " \t#/*}{":
                continue
            m = _DEF.match(line)
            if m:
                self.defs.setdefault(m.group(1), i)
                short = re.sub(r'<[^()]*>', '', m.group(1))
                self.defs.setdefault(short, i)

    def line_of(self, name):
        if name in self.defs:
            return self.defs[name]
        cpp = demangle(name)
        if cpp and cpp in self.defs:
            return self.defs[cpp]
        return self.asm.get(name)

    def comment_above(self, i):
        j = i - 1
        skipped = 0
        while j >= 0 and skipped < 3:
            s = self.lines[j].strip()
            if s.startswith(("#ifdef NON_MATCHING", "#if ", "#ifndef")) or (
                    s and not s.startswith(("//", "/*", "*", "#")) and "(" not in s and ";" not in s
                    and "}" not in s):
                j -= 1
                skipped += 1
                continue
            break
        if j < 0:
            return ""
        s = self.lines[j].strip()
        parts = []
        if s.startswith("//"):
            while j >= 0 and self.lines[j].strip().startswith("//"):
                parts.append(self.lines[j].strip()[2:].strip())
                j -= 1
            parts.reverse()
        elif s.endswith("*/"):
            block = []
            while j >= 0:
                block.append(self.lines[j])
                if "/*" in self.lines[j]:
                    break
                j -= 1
            block.reverse()
            text = "\n".join(block)
            text = text[text.find("/*") + 2:text.rfind("*/")]
            parts = [re.sub(r'^\s*\*\s?', '', ln) for ln in text.splitlines()]
        text = " ".join(p for p in parts if p and not re.fullmatch(r'[-=*/ ]+', p))
        return _first_sentence(text) if text else ""


def equivalence_levels():
    """{function name: "static" or "runtime"} from the Status cells of docs/hard-functions.md
    (tools/hardkind.py reads the rows and the tag); runtime wins when two rows name a function."""
    out = {}
    for _, _, c, _ in hardkind.rows():
        lv = hardkind.level(c[-1])
        if not lv:
            continue
        for f in hardkind.functions(c[1]):
            if out.get(f) != "runtime":
                out[f] = lv[0]
    return out


def proposed_names():
    """({old name: (proposed, evidence)}, {address: (proposed, evidence)}) of unapplied rows."""
    by_name, by_addr = {}, {}
    path = ROOT / "docs" / "proposed-names.md"
    if not path.is_file():
        return by_name, by_addr
    for line in path.read_text(encoding="utf-8").splitlines():
        if not line.startswith("| ") or line.startswith("| Old") or line.startswith("|---"):
            continue
        cells = [c.strip() for c in re.split(r'(?<!\\)\|', line)[1:-1]]
        if len(cells) < 4:
            continue
        old, new, evidence = cells[0], cells[1], cells[3]
        if re.search(r'\bapplied\b', new, re.I):
            continue
        m = re.search(r'`([^`]+)`', new)
        prop = m.group(1) if m else new
        entry = (prop, evidence)
        for tok in re.findall(r'`([^`]+)`', old):
            by_name.setdefault(tok, entry)
            f = re.fullmatch(r'func_([0-9A-Fa-f]{8})', tok)
            if f:
                by_addr.setdefault(int(f.group(1), 16), entry)
        for a in re.findall(r'\b0x([0-9A-Fa-f]{5,8})\b', old):
            by_addr.setdefault(int(a, 16), entry)
    return by_name, by_addr


def handbook():
    """({token: [section, ...]}, {token: (line, pos)}, lines): sections in file order."""
    path = ROOT / "docs" / "game-engine.md"
    lines = path.read_text(encoding="utf-8").splitlines()
    where, first = {}, {}
    section = "0"
    for n, line in enumerate(lines):
        h = _HEADING.match(line)
        if h:
            m = _SECNUM.match(h.group(2) + " ")
            section = m.group(1) if m else h.group(2)[:40]
            continue
        for m in _TOKEN.finditer(line):
            tok = m.group(0)
            # An address that bounds a range (0x100-0x200) names a region, not a function.
            if tok.startswith("0x") and re.match(r'[`]?\s*(-|–|\.\.)', line[m.end():m.end() + 3]):
                continue
            if tok.startswith("0x") and re.search(r'(-|–|\.\.)[`]?$', line[max(0, m.start() - 3):m.start()]):
                continue
            if tok.startswith("0x"):
                tok = int(tok, 16)
            elif tok.startswith("func_") and re.fullmatch(r'func_[0-9A-Fa-f]{8}', tok):
                tok = int(tok[5:], 16)
            secs = where.setdefault(tok, [])
            if not secs or secs[-1] != section:
                if section not in secs:
                    secs.append(section)
            first.setdefault(tok, (n, m.start()))
    return where, first, lines


def _sentence_at(line, pos):
    start = 0
    for m in re.finditer(r'\.\s', line[:pos]):
        start = m.end()
    text = line[start:]
    text = re.sub(r'^\s*[-*]\s+', '', text)
    text = re.sub(r'^\*\*[^*]+\*\*:?\s*', '', text)
    text = re.sub(r'^\([^)]*\)\s*', '', text)
    return _first_sentence(text)


def report_scores(path):
    if not path or not path.is_file():
        return {}
    rep = json.loads(path.read_text(encoding="utf-8"))
    out = {}
    for u in rep.get("units", []):
        for f in u.get("functions", []):
            if "fuzzy_match_percent" in f:
                out[(u["name"], f["name"])] = f["fuzzy_match_percent"]
    return out


def main(argv):
    t0 = time.time()
    report = ROOT / "build" / "report.json"
    out_path = ROOT / "docs" / "function-index.md"
    if "--report" in argv:
        report = Path(argv[argv.index("--report") + 1])
    if "--out" in argv:
        out_path = Path(argv[argv.index("--out") + 1])
    scores = report_scores(report)
    prop_name, prop_addr = proposed_names()
    hb_where, hb_first, hb_lines = handbook()
    src_paths = {u["name"]: u.get("metadata", {}).get("source_path")
                 for u in json.loads((ROOT / "objdiff.json").read_text())["units"]}

    rows_by_unit = []
    levels = equivalence_levels()
    counts = dict(functions=0, purpose=0, proposed=0, handbook=0, C=0, guarded=0, asm=0,
                  static=0, runtime=0, unchecked=0)
    states = {}
    for unit, start, is_c in units():
        funcs = functions(unit, is_c)
        if not funcs:
            continue
        src_rel = src_paths.get(unit) or f"src/{unit}.c"
        src = Source(ROOT / src_rel) if is_c else None
        linked = guarded.asm_linked(unit, src_rel) if is_c else {}
        guards = guarded.guarded(unit, src_rel) if is_c else set()
        asm_vrams = {v for v in linked.values() if v is not None}
        guard_vrams = {linked[n] for n in guards if linked.get(n) is not None}
        rows = []
        for vram in sorted(funcs):
            name = funcs[vram]
            if not is_c:
                state = "asm"
            elif name in guards or vram in guard_vrams:
                state = "guarded"
            elif name in linked or vram in asm_vrams:
                state = "asm"
            else:
                state = "C"
            counts[state] += 1
            for k in (name, f"func_{vram:08X}", demangle(name)):
                if k:
                    states.setdefault(k, state)
            if state == "guarded":
                # The row may name the function by its label, its INCLUDE_ASM name or its address.
                lv = levels.get(name) or levels.get(f"func_{vram:08X}") or next(
                    (levels[g] for g in guards if linked.get(g) == vram and g in levels), "unchecked")
                counts[lv] += 1
            if state != "C" and (unit, name) in scores:
                state += f" {scores[(unit, name)]:.1f}%"
            prop = prop_name.get(name) or prop_addr.get(vram)
            cpp = demangle(name)
            keys = [name, vram] + ([cpp] if cpp else [])
            secs = []
            for k in keys:
                for s in hb_where.get(k, []):
                    if s not in secs:
                        secs.append(s)
            purpose = ""
            if src is not None:
                i = src.line_of(name)
                if i is not None:
                    purpose = src.comment_above(i)
            if not purpose and prop:
                purpose = _first_sentence(prop[1])
            if not purpose:
                hits = sorted(hb_first[k] for k in keys if k in hb_first)
                if hits:
                    n, pos = hits[0]
                    purpose = _sentence_at(hb_lines[n], pos)
            counts["functions"] += 1
            counts["purpose"] += bool(purpose)
            counts["proposed"] += bool(prop)
            counts["handbook"] += bool(secs)
            rows.append("| `0x{:06X}` | `{}` | {} | {} | {} | {} |".format(
                vram, name.replace("|", "\\|"), state,
                f"`{prop[0]}`" if prop and "`" not in prop[0] and len(prop[0]) < 60
                else _clip(prop[0]) if prop else "",
                _clip(purpose), ", ".join(secs)))
        rows_by_unit.append((unit, start, rows))

    out = ["# Function index", "",
           "Generated by `tools/fnindex.py`; rerun it instead of editing this file. One row per "
           "function of the code in scope for C (the Sony SDK and libc are left out), in address "
           "order by unit. State is C (compiled, so the build's byte check covers it), guarded "
           "(a C body behind NON_MATCHING, assembly linked) or asm. Proposed is an unapplied row "
           "of `docs/proposed-names.md`. Purpose is the first sentence of the comment above the "
           "function in `src/`, else the proposed-name evidence, else the first sentence of "
           "`docs/game-engine.md` that names it. Handbook lists the handbook sections that name "
           "the function or its address.", "",
           "Totals: {functions} functions ({C} C, {guarded} guarded, {asm} asm); {purpose} with a "
           "purpose, {proposed} with a proposed name, {handbook} named in the handbook. Guarded "
           "bodies by equivalence level (`docs/hard-functions.md`): {runtime} runtime, {static} "
           "static, {unchecked} without a level.".format(**counts),
           ""]
    for unit, start, rows in rows_by_unit:
        out += [f"## {unit} (0x{start:06X})", "",
                "| Address | Name | State | Proposed | Purpose | Handbook |",
                "|---|---|---|---|---|---|"] + rows + [""]
    out_path.write_text("\n".join(out), encoding="utf-8", newline="\n")
    print(f"wrote {out_path.relative_to(ROOT) if out_path.is_relative_to(ROOT) else out_path}"
          f" in {time.time() - t0:.1f}s")
    print("functions {functions}  C {C}  guarded {guarded}  asm {asm}  with a purpose {purpose}  "
          "with a proposed name {proposed}  documented in the handbook {handbook}".format(**counts))
    print("guarded by equivalence level: runtime {runtime}  static {static}  "
          "without a level {unchecked}".format(**counts))
    for line, level, names in level_mismatches(states):
        print(f"warning: docs/hard-functions.md line {line} gives `equivalence: {level}` but "
              f"none of its functions is guarded ({names})")
    for line, names in solved_rows(states):
        print(f"warning: docs/hard-functions.md line {line} is an Open row whose functions are "
              f"all exact ({names}): move it to docs/hard-functions-done.md")


def level_mismatches(states):
    """(line, level, "name state, ...") for each docs/hard-functions.md row that names an
    equivalence level while none of its functions is a guarded body: a level belongs only to
    a NonMatching C body, so a bare INCLUDE_ASM or an unwritten function has none. `states`
    maps a symbol, func_XXXXXXXX or Class::method to C, guarded or asm; a row none of whose
    names is known is left out."""
    out = []
    for n, _, c, _ in hardkind.rows():
        lv = hardkind.level(c[-1])
        if not lv:
            continue
        names = hardkind.functions(c[1])
        known = [(f, states[f]) for f in names if f in states]
        if known and not any(s == "guarded" for _, s in known):
            out.append((n, lv[0], ", ".join(f"{f} {s}" for f, s in known)))
    return out


def solved_rows(states):
    """(line, "name, ...") for each row of the Open section of docs/hard-functions.md whose
    known functions are all C (compiled, so exact); a row none of whose names is known is
    left out."""
    out = []
    for n, section, c, _ in hardkind.rows():
        if section != "Open" or len(c) < 2:
            continue
        known = [f for f in hardkind.functions(c[1]) if f in states]
        if known and all(states[f] == "C" for f in known):
            out.append((n, ", ".join(known)))
    return out


if __name__ == "__main__":
    main(sys.argv[1:])
