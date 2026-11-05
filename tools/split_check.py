#!/usr/bin/env python3
"""Check the split's function boundaries against the original executable.

    python tools/split_check.py [--list KIND] [--region NAME]

Reads the function starts splat wrote (asm/**/*.s `glabel`) and the code bytes from
orig/SLUS_209.40, then reports, per region:

  fallthrough  a function whose last instruction before the next function is not an
               unconditional jump or return plus its delay slot: it runs into its
               neighbour, so one of the two starts is misplaced (a fragment).
  branch_out   a branch (not a call or a jump to another function's start) that leaves
               its function: the function was cut too early.
  ptr_mid      a data word that points inside a function at a place that looks like a
               function start (after a return or padding): a function reached only
               through a pointer table, still merged into its neighbour.
  jr_table     a `jr` through a table whose targets carry a stack-frame prologue: a
               dispatch through a function-pointer table that splat took for a switch.

Exit status 0 always; this is a report. --list prints the addresses of one kind.
Needs rabbitizer (in the tools venv).
"""
import argparse
import re
import struct
import sys
from bisect import bisect_right
from pathlib import Path

import rabbitizer

ROOT = Path(__file__).resolve().parent.parent
BASE, FOFF = 0x100000, 0x80
TEXT_END = 0x3D8748
DATA_START, DATA_END = 0x3EC6C0, 0x46E800
REGIONS = [
    ("cw_runtime", 0x100000, 0x1027F0),
    ("alchemy", 0x1027F0, 0x262280),
    ("png_zlib", 0x262280, 0x2790B8),
    ("sdk_libc", 0x2790B8, 0x2A7270),
    ("game", 0x2A7270, 0x3D8748),
]
GLABEL = re.compile(r"^glabel (\S+)\s*\n\s*/\* [0-9A-F]+ ([0-9A-F]{8}) ", re.M)
JTBL = re.compile(r"^(?:dlabel|jlabel) (jtbl_[0-9A-F]{8})", re.M)

rabbitizer.config.misc_omit0XOnSmallImm = False


def region_of(a):
    for name, lo, hi in REGIONS:
        if lo <= a < hi:
            return name
    return None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--list", choices=["fallthrough", "branch_out", "ptr_mid", "jr_table"])
    ap.add_argument("--region")
    args = ap.parse_args()

    elf = (ROOT / "orig" / "SLUS_209.40").read_bytes()

    def word(a):
        return struct.unpack_from("<I", elf, a - BASE + FOFF)[0]

    def ins(a):
        return rabbitizer.Instruction(word(a), vram=a, category=rabbitizer.InstrCategory.R5900)

    starts = set()
    for s in (ROOT / "asm").rglob("*.s"):
        if "nonmatchings" in s.parts or s.parent.name == "data":
            pass
        for m in GLABEL.finditer(s.read_text(errors="replace")):
            starts.add(int(m.group(2), 16))
    starts = sorted(a for a in starts if BASE <= a < TEXT_END)
    if not starts:
        sys.exit("no functions found under asm/: run the split first")
    bounds = starts + [TEXT_END]

    def func_of(a):
        i = bisect_right(starts, a) - 1
        return (starts[i], bounds[i + 1]) if i >= 0 else (None, None)

    def is_end(a):
        """True when the instruction pair ending at a (exclusive) ends a function."""
        i = ins(a - 8)
        return i.isJrRa() or i.isJrNotRa() or i.isUnconditionalBranch() or \
            (i.isJumpWithAddress() and not i.isFunctionCall()) or i.getOpcodeName() in ("eret", "syscall")

    def has_prologue(a):
        for k in range(4):
            w = word(a + 4 * k)
            if (w >> 16) == 0x27BD and (w & 0x8000):
                return True
        return False

    starts_set = set(starts)
    out = {k: [] for k in ("fallthrough", "branch_out", "ptr_mid", "jr_table")}

    # Fallthrough and branches leaving the function.
    for i, s in enumerate(starts):
        e = bounds[i + 1]
        last = e  # end of the code, the padding nops stripped
        while last - 4 > s and word(last - 4) == 0:
            last -= 4
        # The final jump is the last nonzero word (its delay slot a nop) or the one before.
        ends = is_end(last + 4) or is_end(last)
        if last - s >= 8 and not ends and region_of(s):
            out["fallthrough"].append(s)
        for a in range(s, e, 4):
            x = ins(a)
            if x.isBranch() or (x.isUnconditionalBranch()):
                t = x.getBranchVramGeneric()
                if not (s <= t < e) and t not in starts_set:
                    out["branch_out"].append(a)

    # Data words pointing inside functions.
    jtbl_targets = set()
    data_ptrs = {}
    for a in range(DATA_START, DATA_END, 4):
        v = word(a)
        if BASE <= v < TEXT_END and v % 4 == 0:
            data_ptrs.setdefault(v, a)
    for v, at in sorted(data_ptrs.items()):
        if v in starts_set:
            continue
        s, e = func_of(v)
        if s is None:
            continue
        prev_zero = word(v - 4) == 0
        if (v - s >= 8 and is_end(v)) or (prev_zero and has_prologue(v)):
            out["ptr_mid"].append(v)

    # jr through a table whose targets have prologues.
    for s in (ROOT / "asm").rglob("*.s"):
        text = s.read_text(errors="replace")
        for m in re.finditer(r"%hi\((jtbl_[0-9A-F]{8})\)", text):
            t = int(m.group(1)[5:], 16)
            if BASE <= word(t) < TEXT_END and has_prologue(word(t)):
                out["jr_table"].append(t)
    out["jr_table"] = sorted(set(out["jr_table"]))

    if args.list:
        for a in out[args.list]:
            r = region_of(a) or "data"
            if args.region in (None, r):
                print(f"{a:08X} {r}")
        return

    counts = {}
    for name, lo, hi in REGIONS:
        counts[name] = sum(1 for a in starts if lo <= a < hi)
    print(f"{'region':12} {'functions':>9} {'fallthru':>8} {'br_out':>7} {'ptr_mid':>8}")
    for name, lo, hi in REGIONS:
        row = [sum(1 for a in out[k] if lo <= a < hi) for k in ("fallthrough", "branch_out", "ptr_mid")]
        print(f"{name:12} {counts[name]:9} {row[0]:8} {row[1]:7} {row[2]:8}")
    print(f"{'total':12} {len(starts):9} {len(out['fallthrough']):8} {len(out['branch_out']):7} "
          f"{len(out['ptr_mid']):8}")
    print(f"jr through function-pointer tables: {len(out['jr_table'])}")


if __name__ == "__main__":
    main()
