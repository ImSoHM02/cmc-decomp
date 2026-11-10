#!/usr/bin/env python3
"""Assemble the original code of one C unit into objdiff's target object.

    python tools/expected.py AS UNIT out.o

A C unit's functions sit one per file in asm/nonmatchings/UNIT/, or in asm/matchings/UNIT/
once the C defines them (splat). This joins them in address order into
build/expected/UNIT.s and assembles it, so objdiff can compare every function of the
unit, decompiled or not.
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
VRAM = re.compile(r"/\* [0-9A-F]+ ([0-9A-F]{8}) ")
# VU0 macro-mode instructions (every MIPS/EE mnemonic starting with "v"): splat writes them as
# `.word` in asm/nonmatchings/ but as mnemonics in asm/matchings/, which our assembler rejects
# (`vmulax.xyzw ACC, $vf5, $vf1x`). Emit the word from the line's own byte comment instead.
VU0 = re.compile(r"^(\s*/\* [0-9A-F]+ [0-9A-F]{8} )([0-9A-F]{8})( \*/\s+)(v[a-z0-9.]+\s.*)$", re.M)


def vu0_words(text):
    def word(m):
        b = m.group(2)
        value = b[6:8] + b[4:6] + b[2:4] + b[0:2]  # the comment holds the bytes in file order
        return f"{m.group(1)}{b}{m.group(3)}.word 0x{value} /* {m.group(4).strip()} */"
    return VU0.sub(word, text)


def main():
    as_, unit, out = sys.argv[1:4]
    files = []
    # splat writes a function that is already defined in C to asm/matchings/ instead
    for f in [*(ROOT / "asm" / "nonmatchings" / unit).glob("*.s"), *(ROOT / "asm" / "matchings" / unit).glob("*.s")]:
        text = vu0_words(f.read_text(errors="replace"))
        m = VRAM.search(text)
        if m:
            files.append((int(m.group(1), 16), text))
    files.sort()
    body = ['.include "macro.inc"', ".set noat", ".set noreorder", '.section .text, "ax"', ""]
    for _, text in files:
        body.append(text)
    s = ROOT / "build" / "expected" / f"{unit}.s"
    s.parent.mkdir(parents=True, exist_ok=True)
    s.write_text("\n".join(body) + "\n", newline="\n")
    r = subprocess.run([as_, "-EL", "-march=r5900", "-mabi=eabi", "-G", "0", "-no-pad-sections",
                        "-Iinclude", "-o", out, str(s)], cwd=ROOT)
    sys.exit(r.returncode)


if __name__ == "__main__":
    main()
