#!/usr/bin/env python3
"""Pull the main executable off the owner's disc image into orig/ and verify it.

    python tools/extract.py PATH/TO/DISC.(iso|zso)

Reads a plain ISO 9660 image or an LZ4 ZISO (.zso) image directly, without
decompressing the whole disc, finds SLUS_209.40 in the root directory, writes
orig/SLUS_209.40 and checks its SHA-1. Nothing is written next to the image.
"""
import hashlib
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TARGETS = {
    "SLUS_209.40": "7e40ec73e5d6c3f7712c144f50c2f37a44166cce",
}
SECTOR = 2048


def lz4_block_decompress(src, size):
    """Decode one raw LZ4 block (no frame header) of at most `size` bytes."""
    dst = bytearray()
    i, n = 0, len(src)
    while i < n:
        token = src[i]
        i += 1
        lit = token >> 4
        if lit == 15:
            while True:
                b = src[i]
                i += 1
                lit += b
                if b != 255:
                    break
        dst += src[i:i + lit]
        i += lit
        if i >= n or len(dst) >= size:
            break
        off = src[i] | (src[i + 1] << 8)
        i += 2
        mlen = token & 15
        if mlen == 15:
            while True:
                b = src[i]
                i += 1
                mlen += b
                if b != 255:
                    break
        mlen += 4
        start = len(dst) - off
        if off >= mlen:
            dst += dst[start:start + mlen]
        else:
            for k in range(mlen):
                dst.append(dst[start + k])
    return bytes(dst)


class Iso:
    def __init__(self, f):
        self.f = f

    def read(self, offset, size):
        self.f.seek(offset)
        return self.f.read(size)


class Zso:
    """Random access into an LZ4 ZISO image."""

    def __init__(self, f):
        self.f = f
        magic, hsize, self.total, self.bsize, _ver, self.align = struct.unpack("<4sIQIBB2x", f.read(24))
        if magic != b"ZISO":
            raise ValueError("not a ZISO image")
        nblocks = (self.total + self.bsize - 1) // self.bsize
        f.seek(hsize)
        self.index = struct.unpack(f"<{nblocks + 1}I", f.read(4 * (nblocks + 1)))
        self.cache = {}

    def block(self, i):
        if i not in self.cache:
            plain = self.index[i] & 0x80000000
            start = (self.index[i] & 0x7FFFFFFF) << self.align
            end = (self.index[i + 1] & 0x7FFFFFFF) << self.align
            self.f.seek(start)
            raw = self.f.read(end - start)
            want = min(self.bsize, self.total - i * self.bsize)
            data = raw[:want] if plain else lz4_block_decompress(raw, self.bsize)[:want]
            if len(data) != want:
                raise ValueError(f"ZISO block {i}: {len(data)} bytes, expected {want}")
            self.cache = {i: data}
        return self.cache[i]

    def read(self, offset, size):
        out = bytearray()
        while size > 0:
            i, o = divmod(offset, self.bsize)
            chunk = self.block(i)[o:o + size]
            if not chunk:
                break
            out += chunk
            offset += len(chunk)
            size -= len(chunk)
        return bytes(out)


def find_root_file(img, name):
    pvd = img.read(16 * SECTOR, SECTOR)
    if pvd[1:6] != b"CD001":
        sys.exit("error: no ISO 9660 volume descriptor")
    root = pvd[156:156 + 34]
    lba, size = struct.unpack_from("<I", root, 2)[0], struct.unpack_from("<I", root, 10)[0]
    data = img.read(lba * SECTOR, size)
    pos = 0
    while pos < len(data):
        rlen = data[pos]
        if rlen == 0:  # records do not cross sectors
            pos = (pos // SECTOR + 1) * SECTOR
            continue
        rec = data[pos:pos + rlen]
        flen = rec[32]
        fname = rec[33:33 + flen].decode("ascii", "replace").split(";")[0]
        if fname.upper() == name.upper():
            return struct.unpack_from("<I", rec, 2)[0], struct.unpack_from("<I", rec, 10)[0]
        pos += rlen
    sys.exit(f"error: {name} not found in the disc's root directory")


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    src = Path(sys.argv[1])
    out_dir = ROOT / "orig"
    out_dir.mkdir(exist_ok=True)
    with open(src, "rb") as f:
        is_zso = f.read(4) == b"ZISO"
        f.seek(0)
        img = Zso(f) if is_zso else Iso(f)
        ok = True
        for name, want in TARGETS.items():
            lba, size = find_root_file(img, name)
            data = img.read(lba * SECTOR, size)
            got = hashlib.sha1(data).hexdigest()
            (out_dir / name).write_bytes(data)
            if got == want:
                print(f"{name}: {size} bytes, SHA-1 {got} OK")
            else:
                print(f"{name}: SHA-1 {got}, expected {want}: not the USA v1.00 executable")
                ok = False
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
