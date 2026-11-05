#!/usr/bin/env python3
# The approach follows decomp-kit's templates/ps2/tools/fix_asm.py (kira-502/decomp-kit, CC0).
"""Post-split fix: write VU0 macro instructions in the per-function asm as .word.

    python tools/fix_asm.py        (configure.py runs it after every split)

mwccgap assembles each INCLUDE_ASM function on its own and renames anything with a
`$` that looks like a symbol, which breaks VU0 operands such as `$ACC` and the
broadcast fields (`$vf4x`). splat's comment on each line holds the instruction's
bytes, so the .word written in its place is exact. Only asm/nonmatchings/ is
touched; the whole-unit .s files assemble as they are. Safe to run again.
"""
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
LINE = re.compile(r"^([ \t]*/\* [0-9A-F]+ [0-9A-F]{8} ([0-9A-F]{8}) \*/[ \t]+)(v[a-z0-9.]*)([^\n]*)$", re.M)


def fix(m):
    word = int.from_bytes(bytes.fromhex(m.group(2)), "little")
    return f"{m.group(1)}.word 0x{word:08X} /* {m.group(3)}{m.group(4).rstrip()} */"


def main():
    changed = 0
    for f in (ROOT / "asm" / "nonmatchings").rglob("*.s"):
        text = f.read_text()
        new, n = LINE.subn(fix, text)
        if n:
            f.write_text(new, newline="\n")
            changed += 1
    print(f"fix_asm: VU0 macro instructions written as .word in {changed} files")


if __name__ == "__main__":
    main()
