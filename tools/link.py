#!/usr/bin/env python3
"""Link the executable: GNU ld from splat's linker script, then objcopy to the raw file.

    python tools/link.py LD OBJCOPY OUT

The executable's ELF header and section-header tail are binary blobs in the link
(segments elf_header and elf_tail in config/main.yaml), so `objcopy -O binary`
gives the whole file. The success marker and any old output are deleted first,
so a failed link can never leave a stale file to check.
"""
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import data_place  # noqa: E402


def main():
    ld, objcopy, out = sys.argv[1:4]
    out = ROOT / out
    elf = ROOT / "build" / "main.elf"
    for stale in (out.with_name(out.name + ".ok"), out, elf):
        stale.unlink(missing_ok=True)
    # tools/data_place.py: C data objects placed inside the assembly data pieces.
    script = ROOT / "linker" / "main.ld"
    text = script.read_text()
    carved = data_place.carve(text)
    if carved != text:
        script = ROOT / "build" / "main.carved.ld"
        script.write_text(carved)
    r = subprocess.run([ld, "-EL", "-T", script.relative_to(ROOT).as_posix(),
                        "-T", "config/undefined_syms_auto.txt", "-T", "config/undefined_funcs_auto.txt",
                        "-Map", "build/main.map", "--no-check-sections", "-o", str(elf)], cwd=ROOT)
    if r.returncode:
        sys.exit(r.returncode)
    r = subprocess.run([objcopy, "-O", "binary", str(elf), str(out)], cwd=ROOT)
    if r.returncode:
        out.unlink(missing_ok=True)
        sys.exit(r.returncode)


if __name__ == "__main__":
    main()
