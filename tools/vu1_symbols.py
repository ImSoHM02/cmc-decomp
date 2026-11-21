#!/usr/bin/env python3
"""Label the VU1 microcode's entry points from the game's own entry table.

    python tools/vu1_symbols.py        (writes config/vu1_symbols.txt)

Alchemy keeps a text table of its VU1 programs, `name;offset;` pairs from
vu1_entry_UCODE_BEGIN to vu1_end_UCODE_END, with byte offsets from the start of the
microcode block. This turns each distinct vu1_entry_* offset into a splat data
symbol so the block splits at every program. The microcode stays a data block
(the owner keeps it in assembly). Every entry is can_reference:False: the words are VU
instructions, so a value that equals a data address is not a reference (lane relocscan2).
"""
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
UCODE = 0x3D8780  # start of the microcode block (vram)
UCODE_END = 0x3EC6C0
OUT = ROOT / "config" / "vu1_symbols.txt"


def main():
    elf = (ROOT / "orig" / "SLUS_209.40").read_bytes()
    start = elf.find(b"vu1_entry_UCODE_BEGIN;0;")
    if start < 0:
        raise SystemExit("VU1 entry table not found")
    end = elf.index(b"\0", start)
    table = elf[start:end].decode("ascii")
    pairs = re.findall(r"(vu1_(?:entry|end)_\w+);(\d+);", table)
    total = int(dict(pairs)["vu1_end_UCODE_END"])
    if UCODE + total != UCODE_END:
        raise SystemExit(f"microcode size {total:#x} does not end at {UCODE_END:#x}")
    seen = {}
    for name, off in pairs:
        off = int(off)
        if name.startswith("vu1_entry_") and off not in seen and UCODE + off < UCODE_END:
            seen[off] = name
    lines = ["// VU1 microcode entry points, from the game's own entry table (tools/vu1_symbols.py).",
             "// Where several entries share an offset, the first in the table names it.",
             "// can_reference:False: the words are VU instructions, never addresses."]
    for off, name in sorted(seen.items()):
        lines.append(f"{name} = 0x{UCODE + off:08X}; // type:VuMicrocode can_reference:False")
    OUT.write_text("\n".join(lines) + "\n", newline="\n")
    print(f"{OUT.relative_to(ROOT).as_posix()}: {len(seen)} entry points "
          f"({sum(1 for n, _ in pairs if n.startswith('vu1_entry_'))} names)")


if __name__ == "__main__":
    main()
