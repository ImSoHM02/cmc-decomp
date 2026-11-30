#!/usr/bin/env python3
"""Write the progress report: objdiff's report, the README section and the SVG charts.

    python tools/progress.py OBJDIFF_CLI

Runs `objdiff-cli report generate` over objdiff.json into build/report.json, then
writes the README's progress section (between the progress markers) and
progress/*.svg from that report (and, for the readability table, the sources). The
section ends with the standards debt from `tools/standards_lint.py --count`.

Three counts per category:
  linked   functions written in C that the byte-identical build links: matched
           functions whose name has no INCLUDE_ASM line left in the unit's C file.
  matched  functions objdiff matches one by one (100%) that the build does not take
           from an INCLUDE_ASM. A body under #ifdef NON_MATCHING is never matched,
           whatever objdiff scores it, nor is a bare INCLUDE_ASM function the base
           object holds a compiled copy of (a template member other C instantiates),
           by name or by address (tools/guarded.py; fprcheck1 and count2: objdiff
           scores the base object, not what the build links). Linked and matched
           differ only for a unit without a C file.
  written  functions with C that objdiff does not match yet (0 < fuzzy < 100), and
           the INCLUDE_ASM functions at 100%.

progress/chunks.svg, the README's chart, lays each part's code over equal blocks in
address order; each block fills from the bottom with the share of its bytes per state.
"""
import json
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from guarded import asm_linked, excluded  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
REPORT = ROOT / "build" / "report.json"
README = ROOT / "README.md"
SVG_DIR = ROOT / "progress"
BEGIN, END = "<!-- progress:begin -->", "<!-- progress:end -->"
INCLUDE_ASM = re.compile(r"INCLUDE_ASM\(\s*\"[^\"]*\"\s*,\s*(\w+)\s*\)")
# Categories (configure.py CATEGORIES) compiled with the reconstructed compiler
# (configure.py RECONSTRUCTED); they are reported apart.
RECONSTRUCTED = {"game", "cw"}
COUNTS = ("code", "funcs", "linked_code", "linked_funcs", "matched_code", "matched_funcs")
UNIT_ADDR = re.compile(r"_([0-9A-Fa-f]{6})$")
CHUNK_KB = 8


def asm_names(source):
    """The functions a C file still includes as assembly: each INCLUDE_ASM file's stem and the
    name its glabel line defines (a template member's file is func_XXXXXXXX.s, named after its
    address, and defines the mangled name the report uses)."""
    p = ROOT / source
    if not p.exists():
        return set()
    stems = set(INCLUDE_ASM.findall(p.read_text(errors="replace")))
    unit = source[len("src/"):].rsplit(".", 1)[0] if source.startswith("src/") else None
    names = set(stems)
    for stem in stems if unit else ():
        for d in ("nonmatchings", "matchings"):
            f = ROOT / "asm" / d / unit / f"{stem}.s"
            if f.exists():
                with f.open(encoding="utf-8", errors="replace") as fh:
                    for line in fh:
                        if line.startswith("glabel "):
                            names.add(line.split()[1].strip('"').rstrip(","))
                            break
                break
    return names


def measure(report, config):
    units_cfg = {u["name"]: u for u in config["units"]}
    cats = {c["id"]: {"name": c["name"], "code": 0, "funcs": 0, "linked_code": 0, "linked_funcs": 0,
                      "matched_code": 0, "matched_funcs": 0, "written_code": 0, "layout": []}
            for c in config["progress_categories"]}
    for index, unit in enumerate(report["units"]):
        cfg = units_cfg.get(unit["name"], {})
        meta = cfg.get("metadata", {})
        asm = asm_names(meta["source_path"]) if "source_path" in meta else None
        guards = excluded(unit.get("functions", []), asm_linked(unit["name"], meta.get("source_path")))
        addr = UNIT_ADDR.search(unit["name"])
        base = int(addr.group(1), 16) if addr else 0
        for cid in meta.get("progress_categories", []):
            c = cats[cid]
            for f in unit.get("functions", []):
                size = int(f.get("size", 0))
                fuzzy = f.get("fuzzy_match_percent", 0)
                state = "asm"
                c["code"] += size
                c["funcs"] += 1
                if fuzzy == 100.0 and f["name"] not in guards:
                    state = "matched"
                    c["matched_code"] += size
                    c["matched_funcs"] += 1
                    if asm is not None and f["name"] not in asm:
                        state = "linked"
                        c["linked_code"] += size
                        c["linked_funcs"] += 1
                elif fuzzy > 0:
                    state = "written"
                    c["written_code"] += size
                c["layout"].append(((base, index, int(f.get("address", 0))), size, state))
    return cats


# Readability (namefill4): per region, the functions with a real name and with a comment above
# their definition (or INCLUDE_ASM line) in the unit's C file, and the named types and fields.
READ_REGIONS = (("game", "Game", ("src/game", "include/game")),
                ("alchemy", "Alchemy", ("src/alchemy", "include/alchemy")),
                ("cw", "CodeWarrior runtime", ("src/cw",)))
PLACEHOLDER = re.compile(r"^(?:func_[0-9A-Fa-f]{8}|vfunc[0-9A-Fa-f]+(?:__|$)|script_op_[0-9A-Fa-f]{6}_\d+$)")
DEF_HEAD = re.compile(r"^(?![\s#/*{}])(?:[^;(=]*?[\s*&])?((?:\w+::)?~?\w+)\s*\(")
TYPE_DEF = re.compile(r"\b(?:struct|class|union|enum)\s+(\w+)\s*(?::[^{;()]*)?\{|^\}\s*(\w+)\s*;", re.M)
FIELD = re.compile(r"^\s*(?:/\* 0x[0-9A-Fa-f]+ \*/\s*)?(?!return\b|virtual\b|static\b|typedef\b)"
                   r"[\w:<>]+[\w\s:<>*&]*?[\s*&](\w+)\s*(?:\[[^\]]*\]\s*)*;", re.M)
OFFSET = re.compile(r"/\* 0x[0-9A-Fa-f]+\b")
UNK_FIELD = re.compile(r"^_?(?:unk|field)_?[0-9A-Fa-f]*$", re.I)


def source_key(name):
    """How a report function name appears where it is defined: `name` for C, `Class::method` for
    a mangled C++ member (`__ct`/`__dt` as the constructor and destructor)."""
    m = re.match(r"^(\w+?)__(\d+)(\w+)$", name)
    if not m or name.startswith("__") and not re.match(r"^__(ct|dt)__\d", name):
        return name
    method, n, rest = m.groups()
    cls = rest[:int(n)]
    if len(cls) < int(n):
        return name
    return f"{cls}::" + {"__ct": cls, "__dt": "~" + cls}.get(method, method)


def commented(source):
    """{key: True when a comment ends just above it} for every definition and INCLUDE_ASM line of
    a C file (blank and #if/#ifdef lines between are skipped); the first occurrence counts."""
    p = ROOT / source
    out = {}
    if not p.exists():
        return out
    lines = p.read_text(errors="replace").split("\n")
    text = "\n".join(lines)
    offs, o = [], 0
    for ln in lines:
        offs.append(o)
        o += len(ln) + 1
    for i, ln in enumerate(lines):
        keys = INCLUDE_ASM.findall(ln)
        if not keys:
            m = DEF_HEAD.match(ln)
            if not m or m.group(1) in ("INCLUDE_ASM", "INCLUDE_RODATA", "if", "while", "for", "switch", "sizeof"):
                continue
            b, s = text.find("{", offs[i]), text.find(";", offs[i])
            if b < 0 or 0 <= s < b:
                continue
            keys = [m.group(1)]
        j = i - 1
        while j >= 0 and (not lines[j].strip() or re.match(r"\s*#\s*if", lines[j])):
            j -= 1
        prev = lines[j].strip() if j >= 0 else ""
        for k in keys:
            out.setdefault(k, prev.endswith("*/") or prev.startswith("//"))
    return out


def readability(report, config):
    units_cfg = {u["name"]: u for u in config["units"]}
    out = {rid: {"name": nm, "funcs": 0, "named": 0, "commented": 0, "types": set(), "unk_types": set(),
                 "fields": 0, "unk_fields": 0} for rid, nm, _ in READ_REGIONS}
    for unit in report["units"]:
        meta = units_cfg.get(unit["name"], {}).get("metadata", {})
        cats = [c for c in meta.get("progress_categories", []) if c in out]
        if not cats:
            continue
        r = out[cats[0]]
        com = commented(meta["source_path"]) if "source_path" in meta else {}
        for f in unit.get("functions", []):
            name = f["name"]
            r["funcs"] += 1
            r["named"] += not PLACEHOLDER.match(name)
            r["commented"] += bool(com.get(source_key(name)) or com.get(name))
    for rid, _, dirs in READ_REGIONS:
        r = out[rid]
        for d in dirs:
            for p in sorted((ROOT / d).rglob("*")):
                if p.suffix not in (".c", ".cpp", ".h"):
                    continue
                text = p.read_text(errors="replace")
                for m in TYPE_DEF.finditer(text):
                    t = m.group(1) or m.group(2)
                    (r["unk_types"] if t.startswith("Unk") else r["types"]).add(t)
                for m in FIELD.finditer(text):
                    line_end = text.find("\n", m.end())
                    if not OFFSET.search(text, m.start(), line_end if line_end >= 0 else len(text)):
                        continue                     # fields carry their offset in a comment
                    if m.group(1).startswith(("pad", "_pad")):
                        continue
                    r["unk_fields" if UNK_FIELD.match(m.group(1)) else "fields"] += 1
    return [out[rid] for rid, _, _ in READ_REGIONS]


def readability_table(regions):
    rows = ["| Part | Functions | Named | With a comment above | Types named (Unk* left) "
            "| Fields named (unkXX left) |",
            "|---|---:|---:|---:|---:|---:|"]
    for r in regions:
        rows.append(f"| {r['name']} | {r['funcs']:,} | {pct(r['named'], r['funcs']):.2f}% | "
                    f"{pct(r['commented'], r['funcs']):.2f}% | {len(r['types']):,} ({len(r['unk_types']):,}) | "
                    f"{r['fields']:,} ({r['unk_fields']:,}) |")
    return rows


def pct(a, b):
    return 100.0 * a / b if b else 0.0


def groups(cats):
    """The parts with code, split into (original compilers, reconstructed compiler)."""
    parts = [(cid, c) for cid, c in cats.items() if c["funcs"]]
    return ([c for cid, c in parts if cid not in RECONSTRUCTED],
            [c for cid, c in parts if cid in RECONSTRUCTED])


def total(name, parts):
    t = {"name": name}
    for k in COUNTS:
        t[k] = sum(c[k] for c in parts)
    return t


def table(parts, total_name):
    rows = ["| Part | Code | Functions | Linked (in C, in the build) | Matched one by one |",
            "|---|---:|---:|---:|---:|"]
    for c in parts + [total(total_name, parts)]:
        rows.append(f"| {c['name']} | {c['code'] / 1024:,.0f} KB | {c['funcs']:,} | "
                    f"{pct(c['linked_code'], c['code']):.2f}% ({c['linked_funcs']:,}) | "
                    f"{pct(c['matched_code'], c['code']):.2f}% ({c['matched_funcs']:,}) |")
    return rows


def standards_debt():
    """The debt counts of tools/standards_lint.py --count, or None when it fails."""
    r = subprocess.run([sys.executable, str(ROOT / "tools" / "standards_lint.py"), "--count"],
                       capture_output=True, text=True)
    try:
        return json.loads(r.stdout)
    except ValueError:
        return None


DEBT_ROWS = [
    ("placeholder_names", "Placeholder names (`func_`, `D_`, `script_op_<table>_<n>`, `vfuncXX`), distinct", "S9"),
    ("unk_fields", "Fields named by offset (`unkXX`)", "S9"),
    ("offset_accesses", "Fields reached as an offset through a cast pointer", "S10"),
    ("duplicate_types", "Types defined in more than one file", "S11"),
    ("local_prototypes_of_header_functions", "Local prototypes of functions a header declares", "S11"),
    ("prototypes_in_several_units", "Functions whose prototype is repeated in several units", "S11"),
    ("names_without_source", "Names in `config/symbol_addrs.txt` without a source", "S13"),
    ("libraries_without_upstream", "Imported libraries without an `UPSTREAM` file", "S16"),
]


def debt_table(debt):
    refused = ", ".join(f"{rule} {n:,}" for rule, n in debt.get("refuse", {}).items()) or "none"
    rows = ["Standards debt, counted by `tools/standards_lint.py --count` (rules in",
            "`docs/contributing.md`). Constructs the standards refuse that are still in the tree: "
            f"{refused}.", "",
            "| Debt | Rule | Count |", "|---|---|---:|"]
    for key, what, rule in DEBT_ROWS:
        if key in debt:
            rows.append(f"| {what} | {rule} | {debt[key]:,} |")
    return rows


def readme_section(cats, regions=None, debt=None):
    original, recon = groups(cats)
    t = total("All code", original + recon)
    text = [BEGIN, "",
            f"![Each part of the executable as rows of {CHUNK_KB} KB blocks of code, filled by how much "
            f"of each block is in C. {pct(t['linked_code'], t['code']):.2f}% of all code is linked from C.]"
            "(progress/chunks.svg)", "",
            "Percentages are of code bytes; function counts in brackets. Written by the build",
            "(`tools/progress.py`) from objdiff's report.", "",
            "zlib, libpng and Alchemy are compiled with the CodeWarrior build their code was made with",
            "(`docs/compiler-id.md`); the Sony SDK and libc stay in assembly.", ""]
    text += table(original, "Total")
    text += ["",
             "The game and the CodeWarrior runtime were built with a CodeWarrior build that is not",
             "public. Their functions are matched with the reconstructed compiler, the public",
             "2.3-991202 build with four byte patches and two passes ported from 2.3.3-000906",
             "(`tools/mwcc_patch`), so they are counted apart.", ""]
    text += table(recon, "Total")
    text += ["",
             f"All code: {t['code'] / 1024:,.0f} KB in {t['funcs']:,} functions, "
             f"{pct(t['linked_code'], t['code']):.2f}% linked ({t['linked_funcs']:,}) and "
             f"{pct(t['matched_code'], t['code']):.2f}% matched one by one ({t['matched_funcs']:,}).", ""]
    if regions:
        text += ["Readability: a function counts as named unless it still has a placeholder name",
                 "(`func_`, `vfuncXX`, `script_op_<table>_<n>`), and as commented when a comment ends",
                 "just above its definition or `INCLUDE_ASM` line. Types and fields are counted in the",
                 "part's `src/` and `include/` folders; fields are the declarations with an offset comment",
                 "(pads left out).", ""]
        text += readability_table(regions)
        text += [""]
    if debt:
        text += debt_table(debt) + [""]
    text += [END]
    return "\n".join(text)


def chunks(layout):
    """A part's functions in address order, laid over blocks of CHUNK_KB of code. A block is
    a dict of bytes per state; a function that crosses a boundary is split across it."""
    size_of_chunk = CHUNK_KB * 1024
    out, cur, room = [], {}, size_of_chunk
    for _, size, state in sorted(layout, key=lambda f: f[0]):
        while size:
            n = min(size, room)
            cur[state] = cur.get(state, 0) + n
            size -= n
            room -= n
            if not room:
                out.append(cur)
                cur, room = {}, size_of_chunk
    if cur:
        out.append(cur)
    return out


def chunk_blocks(blocks, x0, y0, per_row, pitch, side):
    """One block per chunk. Fills stack from the bottom in the legend's order; the rest of
    the block is the assembly track. Only the last block of a part can be short."""
    out = []
    for i, block in enumerate(blocks):
        used = sum(block.values())
        w = side if used == CHUNK_KB * 1024 else max(3, round(side * used / (CHUNK_KB * 1024)))
        x, y = x0 + (i % per_row) * pitch, y0 + (i // per_row) * pitch
        states = [s for s in ("linked", "matched", "written") if block.get(s)]
        if not states:
            out.append(f'<rect class="asm" x="{x}" y="{y}" width="{w}" height="{side}" rx="2"/>')
        elif block.get("asm", 0) == 0 and len(states) == 1:
            out.append(f'<rect class="{states[0]}" x="{x}" y="{y}" width="{w}" height="{side}" rx="2"/>')
        else:
            clip = ' clip-path="url(#block)"' if w == side else ""
            inner = [f'<rect class="asm" width="{w}" height="{side}"/>']
            level = float(side)
            for s in states:
                h = side * block[s] / used
                level -= h
                inner.append(f'<rect class="{s}" y="{level:.2f}" width="{w}" height="{h:.2f}"/>')
            out.append(f'<g transform="translate({x} {y})"{clip}>{"".join(inner)}</g>')
    return out


def chunk_svg(cats):
    """The README's chart: a row of blocks per part, the reconstructed compiler's parts first
    and labelled as such. Light and dark colours are the same ramp stepped for each surface."""
    original, recon = groups(cats)
    every = original + recon
    code = sum(c["code"] for c in every)
    linked = sum(c["linked_code"] for c in every)
    matched = sum(c["matched_code"] for c in every)
    written = matched + sum(c["written_code"] for c in every)
    width, margin, grid_x, pitch, side = 840, 16, 248, 14, 12
    per_row = (width - margin - grid_x + pitch - side) // pitch

    body = [f'<text class="ink" x="{margin}" y="32" font-size="20" font-weight="700">'
            f'{pct(linked, code):.2f}% of all code is linked from C</text>',
            f'<text class="sub" x="{margin}" y="53" font-size="12.5">{pct(matched, code):.2f}% matched one by '
            f'one, {pct(written, code):.2f}% written in C. Each block is {CHUNK_KB} KB of code, in address '
            'order.</text>']
    x = margin
    for state, label in (("linked", "Linked (in C, in the build)"), ("matched", "Matched one by one, not linked yet"),
                         ("written", "In C, not matching yet"), ("asm", "Assembly")):
        body.append(f'<rect class="{state}" x="{x}" y="67" width="{side}" height="{side}" rx="2"/>')
        body.append(f'<text class="sub" x="{x + side + 6}" y="78" font-size="12.5">{label}</text>')
        x += round(side + 6 + len(label) * 6.6 + 18)

    y = 96
    for title, parts in (("Game and CodeWarrior runtime, matched with the reconstructed compiler", recon),
                         ("Libraries, matched with the compilers they were built with", original)):
        body.append(f'<line class="rule" x1="{margin}" y1="{y}" x2="{width - margin}" y2="{y}"/>')
        body.append(f'<text class="sub" x="{margin}" y="{y + 20}" font-size="12.5" font-weight="600">{title}</text>')
        y += 32
        for c in parts:
            name, _, note = c["name"].partition(" (")
            line3 = note.rstrip(")") if note else (f'{pct(c["linked_code"], c["code"]):.2f}% linked, '
                                                   f'{pct(c["matched_code"], c["code"]):.2f}% matched')
            body.append(f'<text class="ink" x="{margin}" y="{y + 12}" font-size="14" font-weight="600">{name}</text>')
            body.append(f'<text class="sub" x="{margin}" y="{y + 29}" font-size="12">'
                        f'{c["code"] / 1024:,.0f} KB, {c["funcs"]:,} functions</text>')
            body.append(f'<text class="sub" x="{margin}" y="{y + 45}" font-size="12">{line3}</text>')
            blocks = chunks(c["layout"])
            body += chunk_blocks(blocks, grid_x, y, per_row, pitch, side)
            rows = -(-len(blocks) // per_row)
            y += max(50, rows * pitch - (pitch - side)) + 14
    height = y + 2

    head = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}" '
            f'viewBox="0 0 {width} {height}" font-family="\'Segoe UI\', Helvetica, Arial, \'DejaVu Sans\', sans-serif">',
            '<style>',
            '.bg{fill:#fcfcfb}.ink{fill:#0b0b0b}.sub{fill:#52514e}.rule{stroke:#e1e0d9}',
            '.linked{fill:#104281}.matched{fill:#3987e5}.written{fill:#86b6ef}.asm{fill:#e1e0d9}',
            '@media (prefers-color-scheme:dark){',
            '.bg{fill:#1a1a19}.ink{fill:#f0efec}.sub{fill:#c3c2b7}.rule{stroke:#383835}',
            '.linked{fill:#b7d3f6}.matched{fill:#3987e5}.written{fill:#184f95}.asm{fill:#383835}',
            '}',
            '</style>',
            f'<clipPath id="block"><rect width="{side}" height="{side}" rx="2"/></clipPath>',
            f'<rect class="bg" width="{width}" height="{height}"/>']
    return "\n".join(head + body + ["</svg>"]) + "\n"


def svg(cats):
    """A plain bar per part: linked in dark, matched-only in light, the rest empty.
    Parts built with the reconstructed compiler come last and say so in their label."""
    original, recon = groups(cats)
    parts = original + [dict(c, name=c["name"] + " (reconstructed compiler)") for c in recon]
    width, bar_x, bar_w, row_h = 740, 330, 330, 26
    h = row_h * len(parts) + 16
    out = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{h}" viewBox="0 0 {width} {h}" '
           'font-family="Verdana, DejaVu Sans, sans-serif" font-size="12">',
           f'<rect width="{width}" height="{h}" fill="#ffffff"/>']
    for i, c in enumerate(parts):
        y = 8 + i * row_h
        lw = bar_w * pct(c["linked_code"], c["code"]) / 100
        mw = bar_w * pct(c["matched_code"], c["code"]) / 100
        out.append(f'<text x="8" y="{y + 15}" fill="#222222">{c["name"]}</text>')
        out.append(f'<rect x="{bar_x}" y="{y + 3}" width="{bar_w}" height="16" fill="#e4e4e4"/>')
        out.append(f'<rect x="{bar_x}" y="{y + 3}" width="{mw:.1f}" height="16" fill="#9cc3a4"/>')
        out.append(f'<rect x="{bar_x}" y="{y + 3}" width="{lw:.1f}" height="16" fill="#2f6b3a"/>')
        out.append(f'<text x="{bar_x + bar_w + 8}" y="{y + 15}" fill="#222222">'
                   f'{pct(c["linked_code"], c["code"]):.1f}%</text>')
    out.append("</svg>")
    return "\n".join(out) + "\n"


def write_if_changed(path, text):
    if not path.exists() or path.read_text() != text:
        path.write_text(text, newline="\n")


def main():
    objdiff = sys.argv[1]
    r = subprocess.run([objdiff, "report", "generate", "-p", str(ROOT), "-o", str(REPORT), "-f", "json"],
                       capture_output=True, text=True)
    if r.returncode:
        sys.exit(r.stderr or r.stdout)
    report = json.loads(REPORT.read_text())
    config = json.loads((ROOT / "objdiff.json").read_text())
    cats = measure(report, config)

    readme = README.read_text()
    section = readme_section(cats, readability(report, config), standards_debt())
    if BEGIN in readme and END in readme:
        readme = readme[:readme.index(BEGIN)] + section + readme[readme.index(END) + len(END):]
    else:
        readme = readme.rstrip("\n") + "\n\n## Progress\n\n" + section + "\n"
    write_if_changed(README, readme)
    SVG_DIR.mkdir(exist_ok=True)
    write_if_changed(SVG_DIR / "chunks.svg", chunk_svg(cats))
    write_if_changed(SVG_DIR / "all.svg", svg(cats))
    for cid, c in cats.items():
        if c["funcs"]:
            write_if_changed(SVG_DIR / f"{cid}.svg", svg({cid: c}))
    tot_code = sum(c["code"] for c in cats.values())
    tot_linked = sum(c["linked_code"] for c in cats.values())
    print(f"progress: {pct(tot_linked, tot_code):.2f}% of {tot_code:,} code bytes linked from C; "
          f"README.md and progress/*.svg updated")


if __name__ == "__main__":
    main()
