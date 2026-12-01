#!/usr/bin/env python3
"""Fetch and install the build tools into build/tools-shared/ (gitignored).

    python tools/download_tools.py [--cache DIR] [--only NAME ...]

Installs:
  venv/          Python venv with splat64 0.50.1 (and its spimdisasm, rabbitizer), ninja
                 and capstone (for port_passes.py)
  binutils/      binutils-mips-ps2-decompals v0.10 (as, ld, objcopy, objdump)
  objdiff-cli.exe  objdiff-cli 3.8.3
  mwccgap/       mkst/mwccgap at a pinned commit
  mwcps2/<ver>/  the Metrowerks CodeWarrior PS2 builds published by decomp.me
                 (decompme/compilers), each with the 11 KB licence-manager stub
                 lmgr326b.dll from files.decomp.dev/compilers_20250812.zip
                 (GC/3.0a3/) so the compilers run natively on Windows.
                 2.3-991202 comes from decomp.me's ps2_compilers bundle, where it is
                 mwccmips.exe; it is installed as mwccps2.exe like the others.
  mwcps2/2.3-991202-ra_sd/  2.3-991202 with the ra_sd patch from tools/mwcc_patch
                 (docs/compiler-id.md), the reconstructed compiler before cpatch1.
  mwcps2/2.3-991202-ra_sd-k25/  ra_sd plus ra_reserved ($ra not allocatable),
                 the reconstructed compiler from cpatch1 to cpatch2.
  mwcps2/2.3-991202-ra_sd-k25-ge-hl/  ra_sd, ra_reserved, ge_vreg and hilo_nops
                 (2.3.3's rules for x >= y and for nops before mfhi/mflo), the
                 reconstructed compiler from cpatch2 to cpatch3. All three are made
                 locally by patch.py; their SHA-256 is checked below.
  mwcps2/2.3-991202-ra_sd-k25-ge-hl-df-pl/  the game's reconstructed compiler: the
                 above plus 2.3.3-000906's dividefix and padloop passes, ported by
                 tools/mwcc_patch/port_passes.py from the 2.3.3 build installed here
                 (run with the venv's Python, which has capstone). Its SHA-256 is
                 checked below.
  mwcps2/2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa/  the same plus 2.3.3's usefloatacc
                 and 2.4's fast_fptosi rule (cpatch5).
  mwcps2/2.3-991202-ra_sd-k25-ge-hl-pc/  ge-hl plus promote_cmp (patch.py), the input of
  mwcps2/2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pc/  the game's compiler since cpatch6:
                 ff-fa with 2.3.3's integer promotions on compare operands.
  mwcps2/2.3-991202-ra_sd-k25-ge-hl-pcns/, -pcnss/ and their -df-pl-ff-fa-pcns/,
                 -df-pl-ff-fa-pcnss/  the same with promote_cmp_ns (two operands of one
                 type keep it) or promote_cmp_nss (only a constant operand is promoted),
                 the two narrower variants scored by cpatch7.
  mwcps2/2.3-991202-ra_sd-k25-ge-hl-pcrel/ and -df-pl-ff-fa-pcrel/  promote_cmp_rel:
                 relational operators always promote, == and != keep the same-type
                 shortcut; the game and the runtime build with -df-pl-ff-fa-pcrel since
                 cpatch7 (pending the owner's adoption).
  mwcps2/2.3-991202-ra_sd-k25-ge-hl-pcrel-lc/ and -df-pl-ff-fa-pcrel-lc/  the same plus
                 loopinv_reset: as in 3.0-011126, the IR loop-invariant marks are cleared
                 before the IR motion, so only the back end hoists, and never out of a
                 loop that contains a call (cpatch8).
  mwcps2/2.3-991202-ra_sd-k25-ge-hl-pcrel-lc-bh/ and -df-pl-ff-fa-pcrel-lc-bh/  the same plus
                 load_hoist: as in 3.0-011126, the back end's loop-invariant pass also hoists
                 a load through a pointer out of a loop with no store (cpatch9).
  mwcps2/2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al/  the game's compiler in cpatch12:
                 -lc-bh plus alignlabel (port_passes.py): 2.3.3's 8-byte label alignment
                 in loops (a nop before a label that a loop block falls into).
  mwcps2/2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al2/  -al plus alignlabel_empty: the nop
                 also goes into an empty falling block (the one after a call, kept when a
                 branch-likely copied the label's head) (cpatch13, intermediate).
  mwcps2/2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al3/  the game's compiler in cpatch13:
                 -al2 plus alignlabel_fill (no pad after the nop fill's block-end nop) and
                 alignlabel_slot (no slot fill from the head of a marked fall-through block).
  mwcps2/2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al3-p1/  the game's compiler in
                 cpatch14: -al3 plus pipeline1 (2.3.3's second-pipeline pass: mult1, multu1, div1).
  mwcps2/2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al3-p1-cp/  the game's compiler since
                 cpatch15: -p1 plus cprop_imm16 (copy propagation gives a use with flag 0x4000
                 a constant that fits a signed 16-bit immediate; 2.3 gives it nothing).
  mwcps2/3.0.3-020716-bn/  3.0.3-020716 plus blockend_nop (patch.py): a block that ends
                 in a load gets no nop when the processor interlocks, as inside a block;
                 the compiler of Alchemy's PS2 layer since hazard2.

  gdb-16.3.90/   ssbssa/gdb 16.3.90.20250511, x86_64 with Python (tools/mwdump.py); needs a 7z
                 program on PATH to unpack
  mwccps2-debugger/  Raikaru/mwccps2-debugger at a pinned commit (tools/mwdump.py)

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
# decomp.me's MWCC PS2 builds up to the game's link date (2004-08-06): archive -> SHA-256.
# Left out on purpose: 3.0.1b119 (2004-09) and the 2005+ builds (b145, b151, b198,
# b205, b210). They postdate the game, and the 2005+ ones load the real FlexLM 8
# LMGR8C.DLL, which opens a licence dialog on the desktop.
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
    "mwcps2-3.0.3-020716.tar.gz": "63f89baae691403294724178efbcfc9e1b9ac48151536b6a321b17eb8f9970e5",
    "mwcps2-3.0b38-030307.tar.gz": "db3d0606c77d4335d2ad884a1285a4bc3b9e68cdd6161dd46d6e2a2cd3313276",
    "mwcps2-3.0b50-030527.tar.gz": "74afc8c7cc13d129d3da205ebaed749a3f5eb789a321c7a669709f11d3d7c653",
    "mwcps2-3.0b52-030722.tar.gz": "5c2f5f96c0a360cc6d4fc866226768f7ab9b290777bcd5cadeeba030b1d596a5",
}
# 2.3-991202 is published only inside decomp.me's ps2_compilers bundle (with ee-gcc builds).
# Only its mwccmips.exe is taken; the bundle's real FlexLM LMGR326B.dll is replaced by the stub.
PS2_BUNDLE = ("ps2_compilers.tar.xz", MWCPS2_URL.format("ps2_compilers.tar.xz"),
              "f337a65a4fbab5cf0e335efe266dcbc7cf69b19c665c6b3a8924736df151a02a")
BUNDLED = {  # build -> (member, SHA-256 of the exe)
    "2.3-991202": ("mwcps2-2.3-991202/mwccmips.exe",
                   "cb17a8aaa62dd423c6d8aeced465446b3802d523e36b3e9259aaab0727e3a9e7"),
}
# Patched builds made by tools/mwcc_patch/patch.py: folder -> (base, patches, SHA-256 of the result).
PATCHED = {
    "2.3-991202-ra_sd": ("2.3-991202", ["ra_sd"],
                         "f79720367e9c75b1e8ee0dbc4b564804b6829fe87599a13b50c9afd30b3bda5f"),
    "2.3-991202-ra_sd-k25": ("2.3-991202", ["ra_sd", "ra_reserved"],
                             "b597e0ef7812dd614d2d8bdf0e15a7ec93f3a01ceb8d60b06984b7556053cd63"),
    "2.3-991202-ra_sd-k25-ge-hl": ("2.3-991202", ["ra_sd", "ra_reserved", "ge_vreg", "hilo_nops"],
                                   "9f37d1f49b999f623daaf0ba5a0a83a326746f2965dacc0358f4b851a657b308"),
    "2.3-991202-ra_sd-k25-ge-hl-pc": ("2.3-991202", ["ra_sd", "ra_reserved", "ge_vreg", "hilo_nops",
                                                     "promote_cmp"],
                                      "e08fc564fe94c2d4bc019de54c3bb87d12ea8a9012b11f85da6b2f9dcb6987a6"),
    "2.3-991202-ra_sd-k25-ge-hl-pcns": ("2.3-991202", ["ra_sd", "ra_reserved", "ge_vreg", "hilo_nops",
                                                       "promote_cmp_ns"],
                                        "23e2d918098fbce49a2d35263adbb24f2d1629c0b53a731c4daef31041b099ce"),
    "2.3-991202-ra_sd-k25-ge-hl-pcnss": ("2.3-991202", ["ra_sd", "ra_reserved", "ge_vreg", "hilo_nops",
                                                        "promote_cmp_nss"],
                                         "75633174d17a618f3ff747f49ee6b5c9974359e3d8c573c23cf222d305130d6f"),
    "2.3-991202-ra_sd-k25-ge-hl-pcrel": ("2.3-991202", ["ra_sd", "ra_reserved", "ge_vreg", "hilo_nops",
                                                        "promote_cmp_rel"],
                                         "4152ab9639b5e19e7485b0a6d6c7d2756b79653b6408077ce4d4bd76c387e689"),
    "2.3-991202-ra_sd-k25-ge-hl-pcrel-lc": ("2.3-991202", ["ra_sd", "ra_reserved", "ge_vreg", "hilo_nops",
                                                           "promote_cmp_rel", "loopinv_reset"],
                                            "f6b5012db1f71ea7499c2712ed8ef8cda32584dfbf52e8c0a2d7e31cc71c502b"),
    "2.3-991202-ra_sd-k25-ge-hl-pcrel-lc-bh": ("2.3-991202", ["ra_sd", "ra_reserved", "ge_vreg", "hilo_nops",
                                                              "promote_cmp_rel", "loopinv_reset", "load_hoist"],
                                               "118f4c5c2064feba2e4fffa7c4a0985137ee8bd7cd0cdf13c3bce2ad45337e49"),
    "3.0.3-020716-bn": ("3.0.3-020716", ["blockend_nop"],
                        "4e3d1f1dc07912c3144409d6964a884b7f425cb1896fae322cfcc73a4e5eb66c"),
}
# Builds made by tools/mwcc_patch/port_passes.py, which copies passes from the user's own 2.3.3
# build into a patched one: folder -> (patched input, 2.3.3 input, passes, SHA-256 of the result).
PORTED = {
    "2.3-991202-ra_sd-k25-ge-hl-df-pl": ("2.3-991202-ra_sd-k25-ge-hl", "2.3.3-000906",
                                         ["dividefix", "padloop"],
                                         "47f4e061cd009bd0d09efa2852ef5b70022feffdf9e4ca88d1da0f5656190337"),
    "2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa": ("2.3-991202-ra_sd-k25-ge-hl", "2.3.3-000906",
                                            ["dividefix", "padloop", "usefloatacc", "fast_fptosi"],
                                            "8c1401ba290e94643eb64356e6cc5ac124561142366d7dfed5dcdc836214bcc5"),
    "2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pc": ("2.3-991202-ra_sd-k25-ge-hl-pc", "2.3.3-000906",
                                               ["dividefix", "padloop", "usefloatacc", "fast_fptosi"],
                                               "2d7b7dfbc355ffea4cbf91a2e7a509b56dd29306eb9f77944dd266c94da599e2"),
    "2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcns": ("2.3-991202-ra_sd-k25-ge-hl-pcns", "2.3.3-000906",
                                                 ["dividefix", "padloop", "usefloatacc", "fast_fptosi"],
                                                 "29aef579a8095ea5afe7b5312ac18d478755fb75e6de046387263f3fe3cec959"),
    "2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcnss": ("2.3-991202-ra_sd-k25-ge-hl-pcnss", "2.3.3-000906",
                                                  ["dividefix", "padloop", "usefloatacc", "fast_fptosi"],
                                                  "575c7a1eebeeb1d282ad5c368f6646b8acc544332ef797fe9f005a76cc2d36d4"),
    "2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel": ("2.3-991202-ra_sd-k25-ge-hl-pcrel", "2.3.3-000906",
                                                  ["dividefix", "padloop", "usefloatacc", "fast_fptosi"],
                                                  "9fe4f5362f989b421aec9d702bdb579b367e54aa6617fdffa595a7eca37eba97"),
    "2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc": ("2.3-991202-ra_sd-k25-ge-hl-pcrel-lc", "2.3.3-000906",
                                                     ["dividefix", "padloop", "usefloatacc", "fast_fptosi"],
                                                     "fc42f5feba38e7de675a6f080706040c042c36f0d8efe24b397356f114aebc85"),
    "2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh": ("2.3-991202-ra_sd-k25-ge-hl-pcrel-lc-bh", "2.3.3-000906",
                                                        ["dividefix", "padloop", "usefloatacc", "fast_fptosi"],
                                                        "24aea228b766e64a13b3cd24327cd928378449633b68302054498f2c02297302"),
    "2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al": ("2.3-991202-ra_sd-k25-ge-hl-pcrel-lc-bh", "2.3.3-000906",
                                                           ["dividefix", "padloop", "usefloatacc", "fast_fptosi",
                                                            "alignlabel"],
                                                           "ca2da00b64c43ae1184e32d04a0b695dccd0d5c3d06571e09781f3988d6dc389"),
    "2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al2": ("2.3-991202-ra_sd-k25-ge-hl-pcrel-lc-bh", "2.3.3-000906",
                                                            ["dividefix", "padloop", "usefloatacc", "fast_fptosi",
                                                             "alignlabel", "alignlabel_empty"],
                                                            "fb59e83ec8e6f74df4c5316846e2e2fd1223aa82f4f97dd9f519c4230dbf84f4"),
    "2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al3": ("2.3-991202-ra_sd-k25-ge-hl-pcrel-lc-bh", "2.3.3-000906",
                                                            ["dividefix", "padloop", "usefloatacc", "fast_fptosi",
                                                             "alignlabel", "alignlabel_empty", "alignlabel_fill",
                                                             "alignlabel_slot"],
                                                            "65a80586488fbfff6e17afd1e8b183ebf7db664295b3ddbdc9c1785823c5261a"),
    "2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al3-p1": ("2.3-991202-ra_sd-k25-ge-hl-pcrel-lc-bh", "2.3.3-000906",
                                                               ["dividefix", "padloop", "usefloatacc", "fast_fptosi",
                                                                "alignlabel", "alignlabel_empty", "alignlabel_fill",
                                                                "alignlabel_slot", "pipeline1"],
                                                               "2f79cc02e6cadb3cc72faaef3f8e8791baad5eefabeb140ea662e89300a417b0"),
    "2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al3-p1-cp": ("2.3-991202-ra_sd-k25-ge-hl-pcrel-lc-bh", "2.3.3-000906",
                                                                  ["dividefix", "padloop", "usefloatacc", "fast_fptosi",
                                                                   "alignlabel", "alignlabel_empty", "alignlabel_fill",
                                                                   "alignlabel_slot", "pipeline1", "cprop_imm16"],
                                                                  "aa20a68b1dfe19a264f56c4e9fcdbd05740d4cbc64d4ca1af56880b12d6aecd3"),
}
MWCPS2_233_SHA256 = "6375fd27814a1cb7eddbc229ecbd15b57d83562f95be23804f0a06ad4814e2df"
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
GDB = ("gdb-16.3.90.20250511-x86_64-python.7z",
       GH + "/ssbssa/gdb/releases/download/gdb-16.3.90.20250511/gdb-16.3.90.20250511-x86_64-python.7z",
       "9fd8203bd34e92d8ffee723962bebfd584aafcc97741968a43555cc379908082")
MWDEBUGGER_COMMIT = "5ea1631d07e62d1aa48cf28b373a1c6315be665b"
MWDEBUGGER = (f"mwccps2-debugger-{MWDEBUGGER_COMMIT[:12]}.tar.gz",
              f"https://codeload.github.com/Raikaru/mwccps2-debugger/tar.gz/{MWDEBUGGER_COMMIT}",
              "750a2989ffd6806706496d41c59b3c1a1f88c41bd817b12a621623e737466f0d")
PIP_PACKAGES = ["splat64[mips]==0.50.1", "ninja==1.13.0", "capstone==5.0.7"]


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


def venv_python():
    return TOOLS / "venv" / ("Scripts/python.exe" if os.name == "nt" else "bin/python")


def install_venv(args):
    # The marker holds the package list, so a venv made before a package was added gets it.
    venv = TOOLS / "venv"
    want = "\n".join(PIP_PACKAGES) + "\n"
    if done(venv) and (venv / ".installed").read_text() == want:
        return
    py = venv_python()
    if not py.is_file():
        subprocess.run([sys.executable, "-m", "venv", str(venv)], check=True)
        subprocess.run([str(py), "-m", "pip", "install", "-q", "--upgrade", "pip"], check=True)
    subprocess.run([str(py), "-m", "pip", "install", "-q", *PIP_PACKAGES], check=True)
    (venv / ".installed").write_text(want)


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


def licence_stub(args):
    z = fetch(*STUB_ZIP, args.cache)
    with zipfile.ZipFile(z) as zf:
        stub = zf.read(STUB_MEMBER)
    if hashlib.sha1(stub).hexdigest() != STUB_SHA1:
        sys.exit("error: licence stub has an unexpected SHA-1")
    return stub


def fresh_dir(d):
    if d.exists():  # a half-finished earlier install
        for f in d.iterdir():
            f.chmod(0o666)
        shutil.rmtree(d)
    d.mkdir(parents=True)


def install_mwcps2(args):
    base = TOOLS / "mwcps2"
    stub = None
    for name, want in MWCPS2.items():
        ver = name[len("mwcps2-"):-len(".tar.gz")]
        d = base / ver
        if done(d):
            continue
        if stub is None:
            stub = licence_stub(args)
        p = fetch(name, MWCPS2_URL.format(name), want, args.cache)
        fresh_dir(d)
        with tarfile.open(p) as tf:
            tf.extractall(d, members=list(safe_members(tf, d)))
        # Replace the shipped licence manager (any case) with the stub. The 2005+
        # builds use LMGR8C.DLL instead and are left as shipped.
        for f in [f for f in d.iterdir() if f.name.lower() == "lmgr326b.dll"]:
            if f.exists():
                f.chmod(0o666)  # tar members can arrive read-only
            f.write_bytes(stub)
        mark(d)

    for ver, (member, want) in BUNDLED.items():
        d = base / ver
        if done(d):
            continue
        if stub is None:
            stub = licence_stub(args)
        p = fetch(*PS2_BUNDLE, args.cache)
        with tarfile.open(p) as tf:
            exe = tf.extractfile(tf.getmember(member)).read()
        if hashlib.sha256(exe).hexdigest() != want:
            sys.exit(f"error: {member}: unexpected SHA-256")
        fresh_dir(d)
        (d / "mwccps2.exe").write_bytes(exe)
        (d / "lmgr326b.dll").write_bytes(stub)
        mark(d)

    # Patched builds: the base must be installed first (it is, by the loop above).
    patcher = ROOT / "tools" / "mwcc_patch" / "patch.py"
    for ver, (src, patches, want) in PATCHED.items():
        d = base / ver
        if done(d):
            continue
        if stub is None:
            stub = licence_stub(args)
        fresh_dir(d)
        out = d / "mwccps2.exe"
        subprocess.run([sys.executable, "-I", str(patcher), "--base", src, "--in",
                        str(base / src / "mwccps2.exe"), "--out", str(out), *patches], check=True)
        if sha256(out) != want:
            sys.exit(f"error: {out}: SHA-256 {sha256(out)}, expected {want}")
        (d / "lmgr326b.dll").write_bytes(stub)
        mark(d)

    # Ported builds: both inputs are installed by now and checked here, as is the result.
    porter = ROOT / "tools" / "mwcc_patch" / "port_passes.py"
    for ver, (src, src233, passes, want) in PORTED.items():
        d = base / ver
        if done(d):
            continue
        if stub is None:  # a lane's copied tools have the stub but no downloads/
            have = base / src / "lmgr326b.dll"
            if have.is_file() and hashlib.sha1(have.read_bytes()).hexdigest() == STUB_SHA1:
                stub = have.read_bytes()
            else:
                stub = licence_stub(args)
        inp, inp233 = base / src / "mwccps2.exe", base / src233 / "mwccps2.exe"
        if sha256(inp) != PATCHED[src][2]:
            sys.exit(f"error: {inp}: unexpected SHA-256")
        if sha256(inp233) != MWCPS2_233_SHA256:
            sys.exit(f"error: {inp233}: unexpected SHA-256")
        if not venv_python().is_file():
            sys.exit("error: no venv: run with --only venv first")
        fresh_dir(d)
        out = d / "mwccps2.exe"
        subprocess.run([str(venv_python()), "-I", str(porter), str(inp233), str(inp), str(out), *passes],
                       check=True, stdout=subprocess.DEVNULL)
        if sha256(out) != want:
            sys.exit(f"error: {out}: SHA-256 {sha256(out)}, expected {want}")
        (d / "lmgr326b.dll").write_bytes(stub)
        mark(d)


def install_mwdump(args):
    """GDB and the debugger's scripts for tools/mwdump.py. Nothing runs from the archives here."""
    d = TOOLS / "gdb-16.3.90"
    if not done(d):
        p = fetch(*GDB, args.cache)
        seven = shutil.which("7z")
        if not seven:
            sys.exit(f"error: unpack {p} into {d} with 7-Zip: no 7z on PATH")
        d.mkdir(parents=True, exist_ok=True)
        subprocess.run([seven, "x", "-y", "-bso0", "-bsp0", f"-o{d}", str(p)], check=True, stdin=subprocess.DEVNULL)
        mark(d)
    d = TOOLS / "mwccps2-debugger"
    if not done(d):
        p = fetch(*MWDEBUGGER, args.cache)
        if d.exists():
            shutil.rmtree(d)
        tmp = TOOLS / "mwccps2-debugger.tmp"
        if tmp.exists():
            shutil.rmtree(tmp)
        tmp.mkdir(parents=True)
        with tarfile.open(p) as tf:
            tf.extractall(tmp, members=list(safe_members(tf, tmp)))
        (top,) = list(tmp.iterdir())
        top.rename(d)
        tmp.rmdir()
        mark(d)


STEPS = {
    "venv": install_venv,
    "binutils": install_binutils,
    "objdiff": install_objdiff,
    "mwccgap": install_mwccgap,
    "mwcps2": install_mwcps2,
    "mwdump": install_mwdump,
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
