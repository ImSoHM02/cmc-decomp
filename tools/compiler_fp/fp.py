#!/usr/bin/env python3
"""Compiler fingerprint: compile C with many MWCC PS2 builds and flag sets,
compare each function against the original executable with relocation
fields masked, and rank the builds.

Subcommands (see README.md):
  compile  compile one source with every build x flag set
  locate   find where an object's functions sit in the original ELF
  rank     score compiled objects against a symbol -> address map
"""
import argparse
import concurrent.futures as cf
import difflib
import glob
import json
import os
import re
import shlex
import struct
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import elfmin  # noqa: E402


# ---------------------------------------------------------------- helpers

def tag(s):
    t = re.sub(r"[^A-Za-z0-9]+", "_", s).strip("_")
    return t or "default"


def read_flagsets(path, inline):
    sets = []
    if path:
        for line in open(path):
            line = line.split("#", 1)[0].strip()
            if line:
                sets.append(line)
    sets.extend(inline or [])
    return sets or ["-O4,p"]


def builds_in(root, pattern):
    out = []
    for d in sorted(glob.glob(os.path.join(root, pattern))):
        exe = os.path.abspath(os.path.join(d, "mwccps2.exe"))
        if os.path.isfile(exe):
            out.append((os.path.basename(d), exe))
    return out


def words(b):
    return list(struct.unpack("<%dI" % (len(b) // 4), b[:len(b) // 4 * 4]))


def is_move(w):
    """daddu/addu/or rd,rs,$zero or paddub/por rd,rs,$zero -> (rd, rs) else None."""
    op = w >> 26
    rs, rt, rd = (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
    sa, fn = (w >> 6) & 31, w & 63
    if op == 0 and sa == 0 and fn in (0x2D, 0x21, 0x25) and rt == 0:
        return rd, rs
    if op == 0x1C and fn == 0x28 and sa == 0x18 and rt == 0:   # paddub
        return rd, rs
    if op == 0x1C and fn == 0x29 and sa == 0x12 and rt == 0:   # por
        return rd, rs
    return None


def normalize(w, norms):
    if "moves" in norms:
        m = is_move(w)
        if m:
            return ("move",) + m
    if "ra" in norms:
        op = w >> 26
        rt = (w >> 16) & 31
        if rt == 31 and op in (0x3F, 0x1F, 0x37, 0x1E):   # sd/sq/ld/lq $ra
            return ("ra", "st" if op in (0x3F, 0x1F) else "ld", w & 0x03E0FFFF)
    return w


# ---------------------------------------------------------------- objects

def obj_functions(path):
    """Return {name: (masked_words, mask_list, size)} plus the whole .text."""
    e = elfmin.Elf(path)
    funcs = {}
    texts = []
    for sec in e.sections:
        if sec.type != 1 or not (sec.flags & 4):   # PROGBITS + EXECINSTR
            continue
        masks = [0xFFFFFFFF] * (sec.size // 4)
        for r in e.relocs_for(sec):
            if r.offset // 4 < len(masks):
                masks[r.offset // 4] &= ~elfmin.reloc_mask(r.type) & 0xFFFFFFFF
        texts.append((sec, masks))
        syms = [y for y in e.symbols if y.shndx == sec.idx and y.type == 2]
        syms.sort(key=lambda y: y.value)
        for i, y in enumerate(syms):
            size = y.size or ((syms[i + 1].value if i + 1 < len(syms) else sec.size) - y.value)
            ws = words(sec.data[y.value:y.value + size])
            ms = masks[y.value // 4:(y.value + size) // 4]
            funcs[y.name] = (ws, ms, size, sec.name, y.value)
    return funcs, texts


def compare(obj_ws, masks, orig_ws, norms):
    a = [normalize(w & m, norms) for w, m in zip(obj_ws, masks)]
    b = [normalize(w & m, norms) for w, m in zip(orig_ws, masks)]
    if len(orig_ws) > len(masks):
        b += [normalize(w, norms) for w in orig_ws[len(masks):]]
    diff = sum(1 for x, y in zip(a, b) if x != y) + abs(len(a) - len(b))
    return diff, a, b


# ---------------------------------------------------------------- compile

def compile_one(exe, flags, src, incs, out, extra):
    os.makedirs(os.path.dirname(out), exist_ok=True)
    incf = sum((["-I" + i] for i in incs), [])
    cmd = [exe, "-c", "-nostdinc"] + incf + ["-I-"] + incf + shlex.split(flags) + extra + ["-o", out, src]
    p = subprocess.run(cmd, capture_output=True, text=True, errors="replace",
                       cwd=os.path.dirname(exe), timeout=300)
    ok = p.returncode == 0 and os.path.isfile(out)
    return ok, (p.stdout + p.stderr)[-2000:]


def cmd_compile(a):
    builds = builds_in(a.cc_root, a.builds)
    flagsets = read_flagsets(a.flags_file, a.flags)
    jobs = []
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        for src in a.src:
            stem = os.path.splitext(os.path.basename(src))[0]
            for bname, exe in builds:
                for fl in flagsets:
                    out = os.path.abspath(os.path.join(a.out, bname, tag(fl), stem + ".o"))
                    if os.path.exists(out) and not a.force:
                        continue
                    jobs.append((bname, fl, src, ex.submit(compile_one, exe, fl, os.path.abspath(src),
                                                           [os.path.abspath(i) for i in a.I], out,
                                                           a.extra.split())))
        fails = 0
        for bname, fl, src, fu in jobs:
            ok, log = fu.result()
            if not ok:
                fails += 1
                if a.verbose or fails <= 3:
                    print("FAIL %s [%s] %s\n%s" % (bname, fl, src, log), file=sys.stderr)
    print("compiled %d jobs, %d failed" % (len(jobs), fails))


# ---------------------------------------------------------------- locate

def coarse(w):
    """Token that ignores immediates and jump targets (for locating only)."""
    op = w >> 26
    if op in (2, 3):
        return op << 26
    if op in (0, 0x1C):          # SPECIAL, MMI: keep the whole word
        return w
    return w & 0xFFFF0000        # I-type: opcode + registers


def cmd_locate(a):
    """Best-matching original function start for each object function.

    Compares coarse tokens (immediates dropped) with difflib over the
    function starts in --starts; with several objects the best wins.
    """
    e = elfmin.Elf(a.elf)
    lo, hi = (int(x, 16) for x in a.range.split("-"))
    region = words(e.read_vaddr(lo, hi - lo))
    starts = sorted(s for s in json.load(open(a.starts))["starts"] if lo <= s < hi) + [hi]
    otoks = [[coarse(w) for w in region[(s - lo) // 4:(t - lo) // 4]] for s, t in zip(starts, starts[1:])]
    best = {}
    for obj in a.obj:
        funcs, _ = obj_functions(obj)
        for name, (ws, ms, size, _, off) in funcs.items():
            if not ws:
                continue
            t = [coarse(w) for w in ws]
            sm = difflib.SequenceMatcher(None, autojunk=False)
            sm.set_seq2(t)
            for i, ot in enumerate(otoks):
                if not (0.5 * len(t) <= len(ot) <= 2 * len(t)):
                    continue
                sm.set_seq1(ot)
                cur = best.get(name, (0,))[0]
                if sm.real_quick_ratio() <= cur or sm.quick_ratio() <= cur:
                    continue
                r = sm.ratio()
                if r > cur:
                    best[name] = (r, starts[i], len(ot) * 4, size)
    for name, (r, addr, osz, size) in sorted(best.items(), key=lambda kv: kv[1][1]):
        flag = "" if r >= a.min_ratio else "  # weak"
        print("%s 0x%08x %d  # ratio %.3f, obj size %d%s" % (name, addr, osz, r, size, flag))


# ---------------------------------------------------------------- rank

def load_map(path):
    out = []
    for line in open(path):
        line = line.split("#", 1)[0].split()
        if len(line) >= 2:
            out.append((line[0], int(line[1], 16), int(line[2]) if len(line) > 2 else None))
    return out


def find_func(funcs, name):
    """The object's symbol for `name`: the name itself, or a C++ mangled `name__...`."""
    if name in funcs:
        return name
    hits = [k for k in funcs if k.startswith(name + "__")]
    return hits[0] if len(hits) == 1 else name


def cmd_rank(a):
    e = elfmin.Elf(a.elf)
    norms = set(a.norm.split(",")) if a.norm else set()
    fmap = load_map(a.map)
    results = []   # (build, flagtag, nexact, nfuncs, totaldiff, unit_ok, missing, per)
    stem = a.stem
    for bdir in sorted(glob.glob(os.path.join(a.objs, "*"))):
        for fdir in sorted(glob.glob(os.path.join(bdir, "*"))):
            objs = sorted(glob.glob(os.path.join(fdir, (stem or "*") + ".o")))
            if not objs:
                continue
            funcs = {}
            for o in objs:
                try:
                    f, _ = obj_functions(o)
                except Exception as ex:   # noqa: BLE001
                    print("bad object %s: %s" % (o, ex), file=sys.stderr)
                    continue
                funcs.update(f)
            nex = tot = miss = 0
            per = {}
            for name, addr, _ in fmap:
                sym = find_func(funcs, name)
                if sym not in funcs:
                    miss += 1
                    per[name] = None
                    continue
                ws, ms, size, _, _ = funcs[sym]
                orig = words(e.read_vaddr(addr, size))
                d, _, _ = compare(ws, ms, orig, norms)
                per[name] = d
                tot += d
                nex += d == 0
            results.append((os.path.basename(bdir), os.path.basename(fdir), nex, len(fmap) - miss, tot, miss, per))
    results.sort(key=lambda r: (-r[2], r[4], r[5]))
    print("%-24s %-28s %6s %6s %7s" % ("build", "flags", "exact", "of", "wdiff"))
    for r in results[:a.top]:
        print("%-24s %-28s %6d %6d %7d%s" % (r[0], r[1], r[2], r[3], r[4], "  missing %d" % r[5] if r[5] else ""))
    if a.per and results:
        names = [n for n, _, _ in fmap]
        print("\nper-function word differences (top %d rows)" % a.top)
        print("%-30s " % "function" + " ".join("%5s" % ("#%d" % i) for i in range(min(a.top, len(results)))))
        for n in names:
            row = []
            for r in results[:a.top]:
                v = r[6].get(n)
                row.append("%5s" % ("-" if v is None else v))
            print("%-30s " % n[:30] + " ".join(row))
    if a.json:
        json.dump([dict(build=r[0], flags=r[1], exact=r[2], of=r[3], wdiff=r[4], missing=r[5], per=r[6])
                   for r in results], open(a.json, "w"), indent=1)


def cmd_show(a):
    """Side-by-side disassembly of one function: object vs original."""
    import rabbitizer   # optional dependency, only for this subcommand
    e = elfmin.Elf(a.elf)
    funcs, _ = obj_functions(a.obj)
    ws, ms, size, _, _ = funcs[find_func(funcs, a.func)]
    addr = int(a.addr, 16)
    orig = words(e.read_vaddr(addr, size))
    for i, (w, m, o) in enumerate(zip(ws, ms, orig)):
        da = rabbitizer.Instruction(w, vram=i * 4, category=rabbitizer.InstrCategory.R5900).disassemble()
        db = rabbitizer.Instruction(o, vram=addr + i * 4, category=rabbitizer.InstrCategory.R5900).disassemble()
        mark = "  " if (w & m) == (o & m) else "!!"
        print("%04x %s %-40s | %s" % (i * 4, mark, da[:40], db))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sp = ap.add_subparsers(dest="cmd", required=True)

    c = sp.add_parser("compile")
    c.add_argument("--cc-root", required=True, help="folder holding one subfolder per build (with mwccps2.exe)")
    c.add_argument("--builds", default="mwcps2-*", help="glob of build folders")
    c.add_argument("--flags-file")
    c.add_argument("--flags", action="append", help="one flag set (repeatable)")
    c.add_argument("--extra", default="", help="flags added to every set")
    c.add_argument("--src", required=True, action="append", help="repeatable")
    c.add_argument("-I", action="append", default=[])
    c.add_argument("--out", required=True)
    c.add_argument("--jobs", type=int, default=4, help="parallel compiler processes (keep at 4 or fewer)")
    c.add_argument("--force", action="store_true")
    c.add_argument("--verbose", action="store_true")
    c.set_defaults(fn=cmd_compile)

    lo = sp.add_parser("locate")
    lo.add_argument("--elf", required=True)
    lo.add_argument("--obj", required=True, action="append", help="repeatable; the best match wins")
    lo.add_argument("--range", required=True, help="hex lo-hi")
    lo.add_argument("--starts", required=True, help="JSON with a 'starts' list of function addresses")
    lo.add_argument("--min-ratio", type=float, default=0.8)
    lo.set_defaults(fn=cmd_locate)

    r = sp.add_parser("rank")
    r.add_argument("--elf", required=True)
    r.add_argument("--map", required=True, help="lines: symbol hexaddr [size]")
    r.add_argument("--objs", required=True, help="output folder of 'compile'")
    r.add_argument("--stem", help="object stem (default: all objects in each folder)")
    r.add_argument("--norm", default="", help="comma list: moves, ra (treat as equal)")
    r.add_argument("--top", type=int, default=20)
    r.add_argument("--per", action="store_true", help="per-function table")
    r.add_argument("--json")
    r.set_defaults(fn=cmd_rank)

    s = sp.add_parser("show")
    s.add_argument("--elf", required=True)
    s.add_argument("--obj", required=True)
    s.add_argument("--func", required=True)
    s.add_argument("--addr", required=True)
    s.set_defaults(fn=cmd_show)

    a = ap.parse_args()
    a.fn(a)


if __name__ == "__main__":
    main()
