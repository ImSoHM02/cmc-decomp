#!/usr/bin/env python3
"""Fetch and verify the portable PCSX2 for tools/emu/launch.ps1.

    py -3 -I tools/emu/fetch_pcsx2.py

Downloads the official PCSX2 v2.8.2 Windows Qt build (the portable 7z) from
github.com/PCSX2/pcsx2 into build/tools-shared/downloads/pcsx2-v2.8.2/, checks its
SHA-256 against the release page digest, unpacks it into
build/tools-shared/emu/pcsx2-v2.8.2/ with 7-Zip, and copies launch.ps1,
PCSX2.ini.template and README.md next to it. Only the emulator is fetched:
never a BIOS or game files. Separate from tools/download_tools.py on purpose.
"""
import hashlib
import shutil
import subprocess
import sys
import urllib.request
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent.parent
TOOLS = ROOT / "build" / "tools-shared"
VERSION = "v2.8.2"
NAME = f"pcsx2-{VERSION}-windows-x64-Qt.7z"
URL = f"https://github.com/PCSX2/pcsx2/releases/download/{VERSION}/{NAME}"
SHA256 = "7dfc829ca1994cc1045ac49f05e39b6cf968b72e6a374c40e05c2a2b4ac200b4"
SIZE = 25670075


def sha256(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for block in iter(lambda: f.read(1 << 20), b""):
            h.update(block)
    return h.hexdigest()


def main():
    cache = TOOLS / "downloads" / f"pcsx2-{VERSION}"
    cache.mkdir(parents=True, exist_ok=True)
    archive = cache / NAME
    if not archive.exists() or sha256(archive) != SHA256:
        print(f"fetching {URL}")
        part = archive.with_suffix(".part")
        with urllib.request.urlopen(URL) as r, open(part, "wb") as f:
            shutil.copyfileobj(r, f)
        part.replace(archive)
    got = sha256(archive)
    if got != SHA256 or archive.stat().st_size != SIZE:
        archive.unlink()
        sys.exit(f"error: {NAME} SHA-256 {got} does not match the release digest {SHA256}")
    print(f"{NAME} sha256 {got} OK")

    emu = TOOLS / "emu"
    dest = emu / f"pcsx2-{VERSION}"
    if not (dest / "pcsx2-qt.exe").exists():
        seven = shutil.which("7z") or shutil.which("7za")
        if not seven:
            sys.exit(f"error: unpack {archive} into {dest} with 7-Zip: no 7z on PATH")
        dest.mkdir(parents=True, exist_ok=True)
        subprocess.run([seven, "x", "-y", f"-o{dest}", str(archive)], check=True,
                       stdout=subprocess.DEVNULL)
    for marker in ("portable.ini", "portable.txt"):
        if (dest / marker).exists():
            sys.exit(f"error: {dest / marker} would override -datapath; remove it")
    for f in ("launch.ps1", "PCSX2.ini.template", "README.md"):
        shutil.copy2(HERE / f, emu / f)
    print(f"installed {dest / 'pcsx2-qt.exe'} and the launcher in {emu}")


if __name__ == "__main__":
    main()
