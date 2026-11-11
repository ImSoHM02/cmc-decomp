#!/usr/bin/env python3
"""List data objects the split cuts into several symbols where one function uses them as one.

Reads the split's output (asm/), so run it after configure.py. Three kinds of case:

- jtbl:  a jump table whose bound check (`sltiu $at, $vN, K` before the `%lo(jtbl_...)`) says
         K entries but whose label covers fewer, the rest under other labels.
- block: a `memset`/`memcpy` whose `$a0`/`$a1` is `%lo(D_...)` and whose `$a2` constant runs
         past that label into the next ones.
- run:   one function reads or writes N or more separately labelled data words or doublewords at
         a fixed stride (ld/sd, lq/sq, lw/sw copies), each label exactly one element wide.

One line per case: address, current symbols, proposed extent, the function. The fix is a size:
attribute in config/symbol_addrs.txt (docs/matching-notes.md, "Data object extents").

    python tools/split_scan.py [--min-run 6]
"""
import argparse
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
ASM = ROOT / "asm"

DLABEL = re.compile(r"^dlabel\s+(\"[^\"]+\"|\S+)")
ADDR_COMMENT = re.compile(r"/\*\s*(?:([0-9A-F]+)\s+)?([0-9A-F]{8})(?:\s+[0-9A-F]+)?\s*\*/")
GLABEL = re.compile(r"^glabel\s+(\"[^\"]+\"|\S+)")
INSN = re.compile(r"/\*\s*[0-9A-F]+\s+([0-9A-F]{8})\s+[0-9A-F]{8}\s*\*/\s+(\w+)\s+(.*)$")
LO = re.compile(r"%lo\((\"[^\"]+\"|[\w.$]+)(?:\s*\+\s*(0x[0-9A-Fa-f]+|\d+))?\)")
WIDTH = {"lb": 1, "lbu": 1, "sb": 1, "lh": 2, "lhu": 2, "sh": 2, "lw": 4, "sw": 4, "lwc1": 4,
         "swc1": 4, "ld": 8, "sd": 8, "lq": 16, "sq": 16}


def load_labels():
    """name -> (address, size), size = distance to the next label in the same file."""
    labels = {}
    for path in sorted((ASM / "data").rglob("*.s")):
        found = []
        pending = None
        for line in path.read_text(errors="replace").splitlines():
            m = DLABEL.match(line)
            if m:
                pending = m.group(1).strip('"')
                continue
            if pending is not None:
                c = ADDR_COMMENT.search(line)
                if c:
                    found.append((int(c.group(2), 16), pending))
                    pending = None
        found.sort()
        end = None
        for i, (addr, name) in enumerate(found):
            nxt = found[i + 1][0] if i + 1 < len(found) else addr
            labels[name] = (addr, nxt - addr)
    return labels


def functions():
    for path in sorted(list((ASM / "nonmatchings").rglob("*.s")) + list((ASM / "matchings").rglob("*.s"))):
        name, body = None, []
        for line in path.read_text(errors="replace").splitlines():
            m = GLABEL.match(line)
            if m:
                if name:
                    yield name, path, body
                name, body = m.group(1).strip('"'), []
                continue
            i = INSN.search(line)
            if i and name:
                body.append((int(i.group(1), 16), i.group(2), i.group(3)))
        if name:
            yield name, path, body


def covering(by_addr, start, end):
    return [n for a, n in by_addr if start <= a < end]


def scan(min_run):
    labels = load_labels()
    by_addr = sorted((a, n) for n, (a, s) in labels.items())
    cases = {}

    def add(kind, start, extent, func):
        syms = covering(by_addr, start, start + extent)
        if len(syms) < 2:
            return
        key = (start, extent)
        if key in cases:
            cases[key][3].add(func)
        else:
            cases[key] = [kind, start, syms, {func}, extent]

    for func, path, body in functions():
        # jump tables
        for k, (_, op, args) in enumerate(body):
            m = LO.search(args)
            if not m or not m.group(1).startswith("jtbl_") or op != "addiu":
                continue
            bound = None
            for _, op2, args2 in reversed(body[max(0, k - 8):k]):
                if op2 == "sltiu":
                    b = re.search(r",\s*(0x[0-9A-Fa-f]+|\d+)\s*$", args2)
                    if b:
                        bound = int(b.group(1), 0)
                    break
            name = m.group(1)
            if bound and name in labels:
                add("jtbl", labels[name][0], bound * 4, func)
        # block calls
        for k, (_, op, args) in enumerate(body):
            if op != "jal" or args.strip() not in ("memset", "memcpy", "bzero"):
                continue
            first = max(0, k - 8)
            for p in range(k - 1, first - 1, -1):
                if body[p][1] in ("jal", "jalr"):
                    first = p + 2  # past the earlier call and its delay slot
                    break
            window = body[first:k + 2]
            size, bases = None, []
            for _, op2, args2 in window:
                regs = args2.split(",")
                if op2 == "addiu" and regs[0].strip() == "$a2" and "$zero" in args2:
                    size = int(regs[-1].strip(), 0)
                m = LO.search(args2)
                if op2 == "addiu" and m and regs[0].strip() in ("$a0", "$a1") and not m.group(2):
                    bases.append(m.group(1).strip('"'))
            for b in bases:
                if size and b in labels and labels[b][1] < size:
                    add("block", labels[b][0], size, func)
        # strided runs of one-element labels
        refs = {}
        for _, op, args in body:
            w = WIDTH.get(op)
            m = LO.search(args)
            if not w or not m or m.group(2):
                continue
            n = m.group(1).strip('"')
            if n in labels and labels[n][1] == w:
                refs[labels[n][0]] = w
        addrs = sorted(refs)
        i = 0
        while i < len(addrs):
            j = i
            w = refs[addrs[i]]
            while j + 1 < len(addrs) and addrs[j + 1] - addrs[j] == w and refs[addrs[j + 1]] == w:
                j += 1
            if j - i + 1 >= min_run:
                add(f"run{w}", addrs[i], addrs[j] + w - addrs[i], func)
            i = j + 1
    return sorted(cases.values(), key=lambda c: c[1])


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--min-run", type=int, default=6, help="shortest strided run to list (default 6)")
    args = ap.parse_args()
    cases = scan(args.min_run)
    for kind, start, syms, funcs, extent in cases:
        shown = " ".join(syms[:4]) + (f" ... ({len(syms)} symbols)" if len(syms) > 4 else "")
        print(f"{start:08X} {kind:6} size:0x{extent:X}  {shown}  <- {', '.join(sorted(funcs))}")
    print(f"split_scan: {len(cases)} cases")


if __name__ == "__main__":
    main()
