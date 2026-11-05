#!/usr/bin/env python3
"""Fetch and install the build tools into build/tools-shared/ (gitignored).

    python tools/download_tools.py [--cache DIR] [--only NAME ...]

Installs:
  venv/          Python venv with splat64 0.50.1 (and its spimdisasm, rabbitizer) and ninja
  binutils/      binutils-mips-ps2-decompals v0.10 (as, ld, objcopy, objdump)
  objdiff-cli.exe  objdiff-cli 3.8.3
  mwccgap/       mkst/mwccgap at a pinned commit
  mwcps2/<ver>/  the Metrowerks CodeWarrior PS2 builds published by decomp.me
                 (decompme/compilers), each with the 11 KB licence-manager stub
                 lmgr326b.dll from files.decomp.dev/compilers_20250812.zip
                 (GC/3.0a3/) so the compilers run natively on Windows.

Every archive is checked against its SHA-256 below. Archives are kept in
build/tools-shared/downloads/; --cache DIR is searched first (by file name), so
a machine that already holds the archives does not download them again.
Re-running is safe: an installed tool (marked by a .installed file) is skipped.
"""
import argparse
import hashlib
import io
import os
import shutil
import subprocess
import sys
import tarfile
import urllib.request
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TOOLS = ROOT / "build" / "tools-shared"
DOWNLOADS = TOOLS / "downloads"

GH = "https://github.com"
MWCPS2_URL = GH + "/decompme/compilers/releases/download/compilers/{}"
# decomp.me's MWCC PS2 builds: archive name -> SHA-256
MWCPS2 = {
    "mwcps2-2.3.3-000906.tar.gz": "c2a4e463f8f7b324350d6bfb26d6daed83f4d5cb46df8b20dcfec8617b22ad5d",
    "mwcps2-2.4-001213.tar.gz": "0ebe09436b4163c3a109b0431517281501d2de1bd5a0b049d33057710a943e3e",
    "mwcps2-3.0-011126.tar.gz": "b83fef398fd765aaeb48576dae0fa0751bf9c1496036d0d878e7a2a0e71c2a7f",
    "mwcps2-3.0.1-020123.tar.gz": "72d823d85943c92ca13378e93d56ac1870298ccbfda0ef8a2efb9650692e968c",
    "mwcps2-3.0.1b44-030325.tar.gz": "90d99e3e6272369215b317548fe2626694aa1ead57cec0251f7343d266d9b0ed",
    "mwcps2-3.0.1b51-030512.tar.gz": "985fce55737848ce46c145cd357df247a3cd12d1c944d8cc325cfe46cde5a124",
    "mwcps2-3.0.1b74-030811.tar.gz": "5c14bea69f68cf46498a4eab3e18ea89aff289e6e12c613c55ff2d05b06dd23c",
    "mwcps2-3.0.1b75-030916.tar.gz": "f665dc6ce76f3551097a87cd1c36672d93cd23b10021ca412fbd23d38e3444d8",
    "mwcps2-3.0.1b87-031208.tar.gz": "3718581319518c9a3cece4ded2951a5e7828123c069c9bbc4d854e8b1c46b718",
    "mwcps2-3.0.1b95-040309.tar.gz": "6f9357a1e74b48e43466c8bcb7af9b1b3d69fa870eb9b37269708cd579351bbc",
    "mwcps2-3.0.1b103-040528.tar.gz": "a6db36760445e18da840bda70f3e7b97dc563ba421d13651c121e8867013c0c9",
    "mwcps2-3.0.1b119-040914.tar.gz": "5c6984d5d52f21b62b6bc9161749bde7bb14e136fbee41f0f4df7fcee7b06c13",
    "mwcps2-3.0.1b145-050209.tar.gz": "d021f7d02ab63da770c13dc246637276141321ca08221ee2333a7acadf82482b",
    "mwcps2-3.0.1b151-050317.tar.gz": "5050a211954f0828cf1c0f56333943407d20f7e85bc68b23e3c539bb5d8ee947",
    "mwcps2-3.0.1b198-051011.tar.gz": "436af8060249e7ea0aa2dfa98a86b4667ee3716b3384cca577c52c5b68e4934a",
    "mwcps2-3.0.1b205-051227.tar.gz": "456cdfc1894f20bcaecc627ff674222888f093c3ec37c91e4f0fe6baae3b5a9d",
    "mwcps2-3.0.1b210-060308.tar.gz": "456746b70862a744a0be75585a4e163a142111843661cbb7e483230dd85502c5",
    "mwcps2-3.0.3-020716.tar.gz": "63f89baae691403294724178efbcfc9e1b9ac48151536b6a321b17eb8f9970e5",
    "mwcps2-3.0b38-030307.tar.gz": "db3d0606c77d4335d2ad884a1285a4bc3b9e68cdd6161dd46d6e2a2cd3313276",
    "mwcps2-3.0b50-030527.tar.gz": "74afc8c7cc13d129d3da205ebaed749a3f5eb789a321c7a669709f11d3d7c653",
    "mwcps2-3.0b52-030722.tar.gz": "5c2f5f96c0a360cc6d4fc866226768f7ab9b290777bcd5cadeeba030b1d596a5",
}
STUB_ZIP = ("compilers_20250812.zip", "https://files.decomp.dev/compilers_20250812.zip",
            "f7fdc6f47d61f2e1728ba6b8dd28f13b0d510405b300d2b107e7cedd4242e706")
STUB_MEMBER = "GC/3.0a3/lmgr326b.dll"
STUB_SHA1 = "0d2130e34e1651a7823ec57dc69cdf46fec563bd"

BINUTILS = ("binutils-mips-ps2-decompals-windows-x86-64.zip",
            GH + "/decompals/binutils-mips-ps2-decompals/releases/download/v0.10/"
            "binutils-mips-ps2-decompals-windows-x86-64.zip",
            "2bb5904ee174e04f1600cc70ffdb3dc36b0efa4d1892ea446be588ba8dc6198c")
OBJDIFF = ("objdiff-cli-windows-x86_64.exe",
           GH + "/encounter/objdiff/releases/download/v3.8.3/objdiff-cli-windows-x86_64.exe",
           "dd12dfb5e9e94a7f6c949a37e1815963cf2cffe4c87b4999b7ebc8c15b398a1f")
# GitHub may regenerate source tarballs, so mwccgap is pinned by its commit (checked
# against the tarball's pax header) rather than by a hash.
MWCCGAP_COMMIT = "147598b36b198f267e80adbe04dd5804d070dbb3"
MWCCGAP = (f"mwccgap-{MWCCGAP_COMMIT[:12]}.tar.gz",
           f"https://codeload.github.com/mkst/mwccgap/tar.gz/{MWCCGAP_COMMIT}",
           None)
PIP_PACKAGES = ["splat64[mips]==0.50.1", "ninja==1.13.0"]


def sha256(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def fetch(name, url, want, cache):
    """Return the path of a verified archive, from the cache, downloads/ or the network."""
    for d in [Path(c) for c in cache or []] + [DOWNLOADS]:
        p = d / name
        if p.is_file() and (want is None or sha256(p) == want):
            return p
    DOWNLOADS.mkdir(parents=True, exist_ok=True)
    dst = DOWNLOADS / name
    print(f"download {url}")
    tmp = dst.with_suffix(dst.suffix + ".part")
    with urllib.request.urlopen(url) as r, open(tmp, "wb") as f:
        shutil.copyfileobj(r, f)
    got = sha256(tmp)
    if want is not None and got != want:
        tmp.unlink()
        sys.exit(f"error: {name}: SHA-256 {got}, expected {want}")
    tmp.replace(dst)
    if want is None:
        print(f"  {name} sha256 {got} (not pinned)")
    return dst


def done(d):
    return (d / ".installed").is_file()


def mark(d):
    (d / ".installed").write_text("ok\n")


def safe_members(tf, dest):
    dest = dest.resolve()
    for m in tf.getmembers():
        target = (dest / m.name).resolve()
        if not str(target).startswith(str(dest)) or m.issym() or m.islnk():
            sys.exit(f"error: unsafe archive member {m.name}")
        yield m


def install_venv(args):
    venv = TOOLS / "venv"
    if done(venv):
        return
    subprocess.run([sys.executable, "-m", "venv", str(venv)], check=True)
    py = venv / ("Scripts/python.exe" if os.name == "nt" else "bin/python")
    subprocess.run([str(py), "-m", "pip", "install", "-q", "--upgrade", "pip"], check=True)
    subprocess.run([str(py), "-m", "pip", "install", "-q", *PIP_PACKAGES], check=True)
    mark(venv)


def install_binutils(args):
    d = TOOLS / "binutils"
    if done(d):
        return
    p = fetch(*BINUTILS, args.cache)
    d.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(p) as z:
        for info in z.infolist():
            if info.is_dir():
                continue
            out = d / Path(info.filename).name  # flatten: the tools sit in the zip's top folder
            out.write_bytes(z.read(info))
    if not (d / "mips-ps2-decompals-as.exe").is_file():
        sys.exit("error: binutils archive has no mips-ps2-decompals-as.exe")
    mark(d)


def install_objdiff(args):
    out = TOOLS / "objdiff-cli.exe"
    if out.is_file():
        return
    p = fetch(*OBJDIFF, args.cache)
    shutil.copyfile(p, out)


def install_mwccgap(args):
    d = TOOLS / "mwccgap"
    if done(d):
        return
    p = fetch(*MWCCGAP, args.cache)
    if d.exists():
        shutil.rmtree(d)
    tmp = TOOLS / "mwccgap.tmp"
    if tmp.exists():
        shutil.rmtree(tmp)
    tmp.mkdir(parents=True)
    with tarfile.open(p) as tf:
        if tf.pax_headers.get("comment") != MWCCGAP_COMMIT:
            sys.exit(f"error: {p.name} is not mwccgap commit {MWCCGAP_COMMIT}")
        tf.extractall(tmp, members=list(safe_members(tf, tmp)))
    (top,) = list(tmp.iterdir())
    top.rename(d)
    tmp.rmdir()
    mark(d)


def install_mwcps2(args):
    base = TOOLS / "mwcps2"
    stub = None
    for name, want in MWCPS2.items():
        ver = name[len("mwcps2-"):-len(".tar.gz")]
        d = base / ver
        if done(d):
            continue
        if stub is None:
            z = fetch(*STUB_ZIP, args.cache)
            with zipfile.ZipFile(z) as zf:
                stub = zf.read(STUB_MEMBER)
            if hashlib.sha1(stub).hexdigest() != STUB_SHA1:
                sys.exit("error: licence stub has an unexpected SHA-1")
        p = fetch(name, MWCPS2_URL.format(name), want, args.cache)
        if d.exists():  # a half-finished earlier install
            for f in d.iterdir():
                f.chmod(0o666)
            shutil.rmtree(d)
        d.mkdir(parents=True)
        with tarfile.open(p) as tf:
            tf.extractall(d, members=list(safe_members(tf, d)))
        # Replace the shipped licence manager (any case) with the stub. The 2005+
        # builds use LMGR8C.DLL instead and are left as shipped.
        for f in [f for f in d.iterdir() if f.name.lower() == "lmgr326b.dll"]:
            if f.exists():
                f.chmod(0o666)  # tar members can arrive read-only
            f.write_bytes(stub)
        mark(d)


STEPS = {
    "venv": install_venv,
    "binutils": install_binutils,
    "objdiff": install_objdiff,
    "mwccgap": install_mwccgap,
    "mwcps2": install_mwcps2,
}


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--cache", action="append", help="folder to look in for already downloaded archives (repeatable)")
    ap.add_argument("--only", nargs="*", choices=list(STEPS), help="install only these")
    args = ap.parse_args()
    TOOLS.mkdir(parents=True, exist_ok=True)
    for name in args.only or STEPS:
        print(f"[{name}]")
        STEPS[name](args)
    print("tools ready in", TOOLS)


if __name__ == "__main__":
    main()
