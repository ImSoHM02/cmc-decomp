#!/usr/bin/env python3
"""Find function starts that splat cannot see, and write them as splat symbols.

    python tools/find_functions.py            (writes config/functions_seed.txt)

splat (spimdisasm) finds functions from calls and from the code that follows a
return. It misses functions reached only through pointers (vtables, handler
tables) when they sit right after code it merges them into, for example after a
`jr $v0` dispatch that it takes for a switch. This scans every word of the data
area (and the code area, for literal pools) for pointers into the code, and keeps
a target as a function start when

  * its first instructions build a stack frame (`addiu $sp, $sp, -N`), or
  * the code before it ends with `jr $ra` or a `j`, with only nops between,

which leaves out switch cases (they follow a branch or a `jr $reg`). Calls (`jal`)
add their targets too, and so do code addresses the code itself builds with
`lui`/`addiu` (`code_ref`: function pointers stored at run time, such as the field
invariance callbacks at 0x114250, which follow a `jr $t9` and which splat labels `D_`),
under the same tests. Only addresses go into the output, no code bytes.
"""
import struct
from bisect import bisect_right
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BASE, FOFF = 0x100000, 0x80
TEXT_END = 0x3D8748
IMAGE_END = 0x46E800
DATA_START = 0x3EC6C0
# The .vtables section (docs/units.md "Data"): every code pointer in it is a function
# start, even right after a `jr $reg` tail call with no padding (0x1C0050).
VTABLES = (0x45BC20, 0x46E620)
SONY_START, SONY_END = 0x2790B8, 0x2A7270  # Sony's SDK and libc, built with ee-gcc
OUT = ROOT / "config" / "functions_seed.txt"


def main():
    elf = (ROOT / "orig" / "SLUS_209.40").read_bytes()

    def word(a):
        return struct.unpack_from("<I", elf, a - BASE + FOFF)[0]

    def has_prologue(a):
        for k in range(4):
            w = word(a + 4 * k)
            if w == 0 or w == 0x03E00008:  # padding or a return: no frame here
                return False
            if (w >> 16) == 0x27BD and w & 0x8000:
                return True
        return False

    def is_return_or_jump(w):
        return w == 0x03E00008 or (w >> 26) == 2  # jr $ra, j

    def after_return(a):
        p = a - 4
        while p >= BASE and word(p) == 0:
            p -= 4
        # p is the last nonzero word: the return itself (nop delay slot) or its delay slot.
        if p < BASE + 4 or is_return_or_jump(word(a - 4)) or is_any_jump(word(a - 4)):  # a delay slot
            return False
        if (is_return_or_jump(word(p)) and p + 4 < a) or is_return_or_jump(word(p - 4)):
            return True
        # After a `jr $reg` or a branch only with alignment padding in between, and only
        # where Metrowerks aligns every function to 16 bytes: switch cases follow those
        # too, and GCC pads them to 8.
        if is_gcc(a) or a % 16:
            return False
        return (is_any_jump(word(p)) and p + 8 < a) or (is_any_jump(word(p - 4)) and p + 4 < a)

    def is_gcc(a):
        return SONY_START <= a < SONY_END

    def is_any_jump(w):
        return (w & 0xFC1FFFFF) == 0x00000008 or (w >> 16) == 0x1000  # jr $reg, b

    seeds = {}
    for a in range(BASE, TEXT_END, 4):
        w = word(a)
        if (w >> 26) == 3:  # jal
            t = (a & 0xF0000000) | ((w & 0x03FFFFFF) << 2)
            if BASE <= t < TEXT_END:
                seeds.setdefault(t, "call")
    # A frame-building prologue right after a `jr $reg` (a tail call through a vtable or a
    # function pointer), with only padding between: splat merges these into the caller.
    for a in range(BASE, TEXT_END - 8, 4):
        w = word(a)
        if (w & 0xFC1FFFFF) == 0x00000008 and w != 0x03E00008:  # jr $reg, not $ra
            p = a + 8
            while p < TEXT_END and word(p) == 0:
                p += 4
            if p < TEXT_END and has_prologue(p):
                seeds.setdefault(p, "after_jr")
    # Switch tables: data addresses the code builds with lui/addiu (or lui/lw) shortly
    # after a bounds check (sltiu). Their entries are case labels, never functions.
    # A dispatch through a function-pointer table (state machines) has no bounds check.
    # Code addresses the code builds with lui/addiu are function pointers stored at run
    # time (field metadata callbacks such as 0x114250): collect them as pointer targets too.
    referenced, switch_tables, code_literals = set(), set(), set()
    hi = {}
    for a in range(BASE, TEXT_END, 4):
        w = word(a)
        op, rs, rt, imm = w >> 26, (w >> 21) & 31, (w >> 16) & 31, w & 0xFFFF
        if op == 0x0F:  # lui
            hi[rt] = (imm << 16, a)
        elif op in (0x09, 0x23) and rs in hi and a - hi[rs][1] <= 24:  # addiu, lw
            t = (hi[rs][0] + (imm - 0x10000 if imm & 0x8000 else imm)) & 0xFFFFFFFF
            if op == 0x09 and BASE <= t < TEXT_END:
                code_literals.add(t)
            if DATA_START <= t < IMAGE_END:
                referenced.add(t)
                if any((word(b) >> 26) == 0x0B for b in range(a - 40, a, 4)):  # sltiu nearby
                    switch_tables.add(t)
    tables = sorted(referenced)

    def in_switch_table(at):
        i = bisect_right(tables, at) - 1
        return i >= 0 and tables[i] in switch_tables

    for a in range(DATA_START, IMAGE_END, 4):
        v = word(a)
        aligned = v % 4 == 0 if is_gcc(v) else v % 16 == 0  # Metrowerks: every function 16-aligned
        if BASE <= v < TEXT_END and aligned and word(v) != 0 and v not in seeds:
            if (has_prologue(v) or (after_return(v) and not in_switch_table(a))
                    or VTABLES[0] <= a < VTABLES[1]):
                seeds[v] = "pointer"
    for v in sorted(code_literals):
        aligned = v % 8 == 0 if is_gcc(v) else v % 16 == 0
        if aligned and word(v) != 0 and v not in seeds and (has_prologue(v) or after_return(v)):
            seeds[v] = "code_ref"

    lines = ["// Function starts for splat, written by tools/find_functions.py from the original.",
             "// call = jal target; pointer = reached only through data (vtables, handler tables);",
             "// after_jr = follows a tail call through a register; code_ref = address built in code (lui/addiu)."]
    for v in sorted(seeds):
        lines.append(f"func_{v:08X} = 0x{v:08X}; // type:func  {seeds[v]}")
    OUT.write_text("\n".join(lines) + "\n", newline="\n")
    kinds = {k: sum(1 for x in seeds.values() if x == k) for k in ("call", "pointer", "after_jr", "code_ref")}
    print(f"{OUT.relative_to(ROOT).as_posix()}: {len(seeds)} starts {kinds}")


if __name__ == "__main__":
    main()
