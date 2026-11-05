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
add their targets too. Only addresses go into the output, no code bytes.
"""
import struct
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
BASE, FOFF = 0x100000, 0x80
TEXT_END = 0x3D8748
IMAGE_END = 0x46E800
DATA_START = 0x3EC6C0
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
        if p < BASE + 4 or is_return_or_jump(word(a - 4)):  # a is a delay slot
            return False
        return (is_return_or_jump(word(p)) and p + 4 < a) or is_return_or_jump(word(p - 4))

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
    for a in range(DATA_START, IMAGE_END, 4):
        v = word(a)
        if BASE <= v < TEXT_END and v % 4 == 0 and word(v) != 0 and v not in seeds:
            if has_prologue(v) or after_return(v):
                seeds[v] = "pointer"

    lines = ["// Function starts for splat, written by tools/find_functions.py from the original.",
             "// `pointer` = reached only through data (vtables, handler tables); `call` = jal target."]
    for v in sorted(seeds):
        lines.append(f"func_{v:08X} = 0x{v:08X}; // type:func  {seeds[v]}")
    OUT.write_text("\n".join(lines) + "\n")
    n = sum(1 for k in seeds.values() if k == "pointer")
    print(f"{OUT.relative_to(ROOT)}: {len(seeds)} starts ({len(seeds) - n} called, {n} only through pointers)")


if __name__ == "__main__":
    main()
