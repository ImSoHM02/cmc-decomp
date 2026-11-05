#!/usr/bin/env python3
"""Check the rebuilt executable against the original's SHA-1 and print the OK line.

    python tools/check.py build/SLUS_209.40 SHA1

Deletes the marker (build/SLUS_209.40.ok) first and writes it again only on a
match, after hashing the file the link step has just written (tools/link.py
deletes the old output before it links). On a mismatch it says where the files
first differ, against orig/ when the original is there.
"""
import hashlib
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def main():
    path, want = ROOT / sys.argv[1], sys.argv[2]
    marker = path.with_name(path.name + ".ok")
    marker.unlink(missing_ok=True)
    elf = ROOT / "build" / "main.elf"
    if not path.exists() or not elf.exists() or path.stat().st_mtime < elf.stat().st_mtime:
        sys.exit(f"FAIL: {sys.argv[1]} is missing or older than its link")
    data = path.read_bytes()
    got = hashlib.sha1(data).hexdigest()
    if got == want:
        marker.write_text(got + "\n")
        print(f"OK: {sys.argv[1]} is byte-identical to the original (SHA-1 {got})")
        return
    msg = f"FAIL: {sys.argv[1]} SHA-1 {got}, expected {want}"
    orig = ROOT / "orig" / path.name
    if orig.exists():
        o = orig.read_bytes()
        diff = [i for i in range(min(len(o), len(data))) if o[i] != data[i]]
        msg += f"\n  size {len(data)} (original {len(o)}), {len(diff)} bytes differ"
        if diff:
            msg += f", first at file offset 0x{diff[0]:X} (vram 0x{diff[0] - 0x80 + 0x100000:X})"
    sys.exit(msg)


if __name__ == "__main__":
    main()
