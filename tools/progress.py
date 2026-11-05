#!/usr/bin/env python3
"""Write the progress report: objdiff's report, the README section and the SVG bars.

    python tools/progress.py OBJDIFF_CLI

Runs `objdiff-cli report generate` over objdiff.json into build/report.json, then
writes the README's progress section (between the progress markers) and
progress/*.svg from that report alone, so the output depends on nothing else.

Two counts per category:
  linked   functions written in C that the byte-identical build links: matched
           functions whose name has no INCLUDE_ASM line left in the unit's C file.
  matched  functions objdiff matches one by one (100%), linked or not; those not
           linked are written in C but still kept as assembly in the build
           (for example behind NON_MATCHING).
"""
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
REPORT = ROOT / "build" / "report.json"
README = ROOT / "README.md"
SVG_DIR = ROOT / "progress"
BEGIN, END = "<!-- progress:begin -->", "<!-- progress:end -->"
INCLUDE_ASM = re.compile(r"INCLUDE_ASM\(\s*\"[^\"]*\"\s*,\s*(\w+)\s*\)")


def asm_names(source):
    p = ROOT / source
    return set(INCLUDE_ASM.findall(p.read_text(errors="replace"))) if p.exists() else set()


def measure(report, config):
    units_cfg = {u["name"]: u for u in config["units"]}
    cats = {c["id"]: {"name": c["name"], "code": 0, "funcs": 0, "linked_code": 0, "linked_funcs": 0,
                      "matched_code": 0, "matched_funcs": 0} for c in config["progress_categories"]}
    for unit in report["units"]:
        cfg = units_cfg.get(unit["name"], {})
        meta = cfg.get("metadata", {})
        asm = asm_names(meta["source_path"]) if "source_path" in meta else None
        for cid in meta.get("progress_categories", []):
            c = cats[cid]
            for f in unit.get("functions", []):
                size = int(f.get("size", 0))
                c["code"] += size
                c["funcs"] += 1
                if f.get("fuzzy_match_percent", 0) == 100.0:
                    c["matched_code"] += size
                    c["matched_funcs"] += 1
                    if asm is not None and f["name"] not in asm:
                        c["linked_code"] += size
                        c["linked_funcs"] += 1
    return cats


def pct(a, b):
    return 100.0 * a / b if b else 0.0


def readme_section(cats):
    rows = ["| Part | Code | Functions | Linked (in C, in the build) | Matched one by one |",
            "|---|---:|---:|---:|---:|"]
    tot = {k: 0 for k in ("code", "funcs", "linked_code", "linked_funcs", "matched_code", "matched_funcs")}
    for c in cats.values():
        if not c["funcs"]:
            continue
        for k in tot:
            tot[k] += c[k]
        rows.append(f"| {c['name']} | {c['code'] / 1024:,.0f} KB | {c['funcs']:,} | "
                    f"{pct(c['linked_code'], c['code']):.2f}% ({c['linked_funcs']:,}) | "
                    f"{pct(c['matched_code'], c['code']):.2f}% ({c['matched_funcs']:,}) |")
    rows.append(f"| All code | {tot['code'] / 1024:,.0f} KB | {tot['funcs']:,} | "
                f"{pct(tot['linked_code'], tot['code']):.2f}% ({tot['linked_funcs']:,}) | "
                f"{pct(tot['matched_code'], tot['code']):.2f}% ({tot['matched_funcs']:,}) |")
    text = [BEGIN, "",
            "Percentages are of code bytes; function counts in brackets. Written by the build",
            "(`tools/progress.py`) from objdiff's report.", ""]
    text += rows
    text += ["", "![progress](progress/all.svg)", "", END]
    return "\n".join(text)


def svg(cats):
    """A plain bar per part: linked in dark, matched-only in light, the rest empty."""
    parts = [c for c in cats.values() if c["funcs"]]
    width, bar_x, bar_w, row_h = 700, 290, 330, 26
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
    section = readme_section(cats)
    if BEGIN in readme and END in readme:
        readme = readme[:readme.index(BEGIN)] + section + readme[readme.index(END) + len(END):]
    else:
        readme = readme.rstrip("\n") + "\n\n## Progress\n\n" + section + "\n"
    write_if_changed(README, readme)
    SVG_DIR.mkdir(exist_ok=True)
    write_if_changed(SVG_DIR / "all.svg", svg(cats))
    for cid, c in cats.items():
        if c["funcs"]:
            write_if_changed(SVG_DIR / f"{cid}.svg", svg({cid: c}))
    tot_code = sum(c["code"] for c in cats.values())
    tot_linked = sum(c["linked_code"] for c in cats.values())
    print(f"progress: {pct(tot_linked, tot_code):.2f}% of {tot_code:,} code bytes linked from C; "
          f"README.md and progress/all.svg updated")


if __name__ == "__main__":
    main()
