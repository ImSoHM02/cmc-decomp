#!/usr/bin/env python3
"""Byte gate: the functions the objdiff report counts at 100%, compared byte for byte.

    python tools/bytes_check.py [--report PATH] [--unit U] [--function F] [--full] [-v]
    python tools/bytes_check.py --obj OURS.o --target EXPECTED.o [--function F] [-v]

For every function at 100% in the objdiff report (default: the newest build/*/report.json),
bare or guarded, this reads the function from the object the report scored (the unit's
objdiff base object, objdiff.json base_path) and from the original's expected object, and
compares the instruction words with the relocation fields masked out (the 26-bit target of
R_MIPS_26, the 16-bit immediate of HI16/LO16/GPREL16/LITERAL/PC16, the whole word of
R_MIPS_32). A 100% score should mean the bytes match; one line per function where they do
not:

    BYTES unit function size: N words differ (first at +OFS: ours | original)

--full reads the full build's objects (build/src/UNIT.c.o, INCLUDE_ASM bodies spliced in)
instead of the objdiff base objects: there a guarded draft is the original's assembly, so
this checks the bare bodies as the linked image has them. --obj/--target compare every
function two objects share (or --function), for experiments. --guarded lists the functions at
100% whose body is still under #ifdef NON_MATCHING (the summary counts them): the base object's
code for those is not what the full build makes of them once bare (fprcheck1), so try them with
tools/lane/try.sh, which scores bare blocks in both objects. -v prints the differing words
of each mismatch. The last line is the summary; the exit code is 1 if any function differs.
"""
import argparse
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import mipsfn  # noqa: E402

ROOT = mipsfn.ROOT

# Bits of the instruction word a relocation of each type rewrites.
FIELD = {mipsfn.R_MIPS_26: 0x03FFFFFF, mipsfn.R_MIPS_HI16: 0xFFFF, mipsfn.R_MIPS_LO16: 0xFFFF,
         mipsfn.R_MIPS_GPREL16: 0xFFFF, mipsfn.R_MIPS_LITERAL: 0xFFFF,
         mipsfn.R_MIPS_PC16: 0xFFFF, mipsfn.R_MIPS_32: 0xFFFFFFFF}


def masks(f):
    """{word index: mask of the bits no relocation touches} for a mipsfn.Func."""
    out = {}
    for off, rels in f.relocs.items():
        m = 0xFFFFFFFF
        for typ, _sym, _add in rels:
            m &= ~FIELD.get(typ, 0xFFFFFFFF) & 0xFFFFFFFF
        out[off // 4] = m
    return out


def disasm(w):
    """A short text of one word for -v (objdump is not needed: the raw word and its fields)."""
    op = w >> 26
    return f"{w:08x} op{op:02x} rs{(w >> 21) & 31} rt{(w >> 16) & 31} rd{(w >> 11) & 31} sa{(w >> 6) & 31} fn{w & 63:02x}"


def compare(ours, orig):
    """(differing word indices, size note) for two mipsfn.Func."""
    mo, mt = masks(ours), masks(orig)
    n = min(len(ours.words), len(orig.words))
    bad = []
    for i in range(n):
        m = mo.get(i, 0xFFFFFFFF) & mt.get(i, 0xFFFFFFFF)
        if (ours.words[i] ^ orig.words[i]) & m:
            bad.append(i)
    # Words past the shorter function that are all nops are alignment padding (a placeholder or
    # an object's last function), not code.
    longer = ours if len(ours.words) > len(orig.words) else orig
    tail = range(n, len(longer.words))
    pad = all(longer.words[i] == 0 and i * 4 not in longer.relocs for i in tail)
    size = "" if pad else f"{len(ours.words) * 4} vs {len(orig.words) * 4} bytes"
    return bad, size


def report_line(label, ours, orig, verbose):
    bad, size = compare(ours, orig)
    if not bad and not size:
        return None
    parts = []
    if bad:
        i = bad[0]
        parts.append(f"{len(bad)} words differ (first at +{i * 4:#x}: {ours.words[i]:08x} | {orig.words[i]:08x})")
    if size:
        parts.append(size)
    lines = [f"BYTES {label} {len(orig.words) * 4}: " + "; ".join(parts)]
    if verbose:
        for i in bad:
            lines.append(f"    +{i * 4:#06x} {disasm(ours.words[i])} | {disasm(orig.words[i])}")
    return "\n".join(lines)


def find_ours(funcs, name):
    if name in funcs:
        return funcs[name]
    for n, f in funcs.items():
        if mipsfn.demangle_base(n) == name:
            return f
    return None


def guarded(uname):
    """Names (INCLUDE_ASM name and its .s label) of the unit's functions in the
    #ifdef NON_MATCHING / body / #else / INCLUDE_ASM / #endif form."""
    src = ROOT / "src" / f"{uname}.c"
    out = set()
    if not src.is_file():
        return out
    lines = src.read_text(encoding="utf-8", errors="replace").splitlines()
    for i, line in enumerate(lines):
        m = re.match(r'INCLUDE_ASM\("[^"]*",\s*(\w+)\);', line.strip())
        if m and i and lines[i - 1].strip() == "#else":
            out.add(m.group(1))
            s = ROOT / "asm" / "nonmatchings" / uname / f"{m.group(1)}.s"
            if s.is_file():
                g = re.search(r'^glabel "?([^"\n]+?)"?$', s.read_text(errors="replace"), re.M)
                if g:
                    out.add(g.group(1))
    return out


def newest_report():
    reps = sorted(ROOT.glob("build/*/report.json"), key=lambda p: p.stat().st_mtime, reverse=True)
    return reps[0] if reps else None


def run_pair(args):
    ours_f = mipsfn.load_functions(Path(args.obj), "ours")
    orig_f = mipsfn.load_functions(Path(args.target), "orig")
    bad = same = 0
    for name in sorted(orig_f, key=lambda n: orig_f[n].start):
        if args.function and args.function != name:
            continue
        mine = find_ours(ours_f, name)
        if mine is None:
            continue
        line = report_line(name, mine, orig_f[name], args.v)
        if line:
            bad += 1
            print(line)
        else:
            same += 1
    print(f"bytes_check: {same + bad} compared, {same} same, {bad} differ ({args.obj})")
    return 1 if bad else 0


def run(args):
    report = Path(args.report).resolve() if args.report else newest_report()
    if not report or not report.exists():
        print("bytes_check: no report (build/*/report.json); run the gates or name one with --report")
        return 2
    rep = json.loads(report.read_text())
    units = {u["name"]: u for u in json.loads((ROOT / "objdiff.json").read_text())["units"]}
    checked = bad = missing = nguard = 0
    for ru in sorted(rep.get("units", []), key=lambda u: u["name"]):
        uname = ru["name"]
        if args.unit and args.unit not in (uname, uname.split("/")[-1]):
            continue
        exact = [f["name"] for f in ru.get("functions", [])
                 if float(f.get("fuzzy_match_percent", 0.0)) >= 100.0
                 and (not args.function or f["name"] == args.function)]
        u = units.get(uname)
        if not exact or not u or not u.get("target_path"):
            continue
        base = u.get("base_path")
        if args.full and base:
            base = base.replace("build/objdiff/", "build/", 1)
        bp, tp = ROOT / (base or ""), ROOT / u["target_path"]
        if not base or not bp.is_file() or not tp.is_file():
            missing += len(exact)
            continue
        ours_f = mipsfn.load_functions(bp, "ours")
        orig_f = mipsfn.load_functions(tp, "orig")
        guards = guarded(uname)
        for name in exact:
            mine, orig = find_ours(ours_f, name), orig_f.get(name)
            if mine is None or orig is None:
                missing += 1
                continue
            if name in guards:
                nguard += 1
                if args.guarded:
                    print(f"GUARDED {uname} {name} {len(orig.words) * 4}: 100% in objdiff, "
                          "body under #ifdef NON_MATCHING")
            checked += 1
            line = report_line(f"{uname} {name}", mine, orig, args.v)
            if line:
                bad += 1
                print(line)
    kind = "full build" if args.full else "objdiff base"
    print(f"bytes_check: {checked} functions at 100% checked ({kind} objects), {checked - bad} same bytes, "
          f"{bad} differ, {missing} not found; {nguard} of them guarded (report {report.relative_to(ROOT).as_posix() if report.is_relative_to(ROOT) else report})")
    return 1 if bad else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--report")
    ap.add_argument("--unit")
    ap.add_argument("--function")
    ap.add_argument("--full", action="store_true")
    ap.add_argument("--guarded", action="store_true")
    ap.add_argument("--obj")
    ap.add_argument("--target")
    ap.add_argument("-v", action="store_true")
    args = ap.parse_args()
    if args.obj or args.target:
        if not (args.obj and args.target):
            ap.error("--obj and --target go together")
        return run_pair(args)
    return run(args)


if __name__ == "__main__":
    sys.exit(main())
