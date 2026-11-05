#!/usr/bin/env python3
"""Wrap a binary blob in an object file through the assembler.

    python tools/bin_to_o.py AS in.bin out.o

Going through `as` (not `ld -b binary`) gives the object the same ABI flags as
every other object in the link.
"""
import subprocess
import sys
from pathlib import Path


def main():
    as_, src, out = sys.argv[1:4]
    s = Path(out + ".s")
    s.parent.mkdir(parents=True, exist_ok=True)
    s.write_text(f'.section .data\n.incbin "{Path(src).as_posix()}"\n')
    r = subprocess.run([as_, "-EL", "-march=r5900", "-mabi=eabi", "-G", "0", "-no-pad-sections", "-o", out, str(s)])
    sys.exit(r.returncode)


if __name__ == "__main__":
    main()
