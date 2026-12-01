#!/usr/bin/env python3
"""Write build.ninja for SLUS_209.40 (and objdiff.json), splitting first if needed.

    python configure.py            split if asm/ is missing or what the split reads changed
                                   (tools/split_key.py), then write build.ninja
    python configure.py --split    split again even if asm/ looks current
    ninja                          build, check the SHA-1, write the progress report

Layout: config/main.yaml is the splat config; tools live in build/tools-shared/
(python tools/download_tools.py); the original goes in orig/ (python tools/extract.py).
The build assembles every asm file (and, later, compiles src/ C through mwccgap),
links with GNU ld from splat's linker script, and turns the ELF into the raw file
with objcopy: the ELF header and the section-header tail are kept as binary blobs,
so the output is the whole executable, byte for byte.
"""
import argparse
import hashlib
import json
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
TOOLS = ROOT / "build" / "tools-shared"
VENV_PY = TOOLS / "venv" / ("Scripts/python.exe" if os.name == "nt" else "bin/python")
EXE = ".exe" if os.name == "nt" else ""
BINUTILS = TOOLS / "binutils" / "mips-ps2-decompals-"
SPLAT_CFG = "config/main.yaml"
TARGET = "SLUS_209.40"
TARGET_SHA1 = "7e40ec73e5d6c3f7712c144f50c2f37a44166cce"
SPLIT_INPUTS = [SPLAT_CFG, "config/symbol_addrs.txt", "config/functions_seed.txt", "config/vu1_symbols.txt",
                "config/ignored_addrs.txt", "config/reloc_addrs.txt", "tools/split.py", "orig/" + TARGET]
SPLIT_STAMP = ROOT / "build" / "split.stamp"
SPLIT_KEY = ROOT / "build" / "split.key"  # split_key() at the last split
# tools/split_key.py --dump of the inputs the last split (or in-place rename) saw, and of the
# current ones; tools/split_rename.py compares them.
SPLIT_INPUTS_OLD = ROOT / "build" / "split.inputs.json"
SPLIT_INPUTS_NEW = ROOT / "build" / "split.inputs.new.json"
# What the split writes. A split again keeps the mtime of every file whose bytes are the same
# as before (keep_split_mtimes), so ninja rebuilds only what the new split changed.
SPLIT_OUTPUTS = ["asm", "assets", "linker", "config/undefined_funcs_auto.txt", "config/undefined_syms_auto.txt"]
# A C unit's compile, objdiff base and expected object read the split only through the unit's
# own asm (asm/nonmatchings/UNIT, asm/matchings/UNIT, asm/data/UNIT_*) and these files
# (tools/cc.py, tools/expected.py). build/split/UNIT.stamp holds a hash of them and is
# rewritten only when it changes (write_unit_stamps): those edges depend on it, not on
# build/split.stamp, which every split rewrites.
# config/symbol_addrs.txt is not among them (tools5): every rename edits it. tools/cc.py records
# what a compile looked up in the symbol files (OUT.syms: names, addresses and their answers)
# and the compiles depend on build/split/UNIT.syms, those lookups' current answers
# (write_sym_stamps); tools/expected.py reads only the asm. The split itself still reads the
# file, so a rename rewrites the asm of the units that name the symbol.
UNIT_STAMP_CONFIG = ["config/functions_seed.txt", "config/vu1_symbols.txt", SPLAT_CFG]
UNIT_STAMP_DIR = ROOT / "build" / "split"

AS_FLAGS = "-EL -march=r5900 -mabi=eabi -G 0 -no-pad-sections -Iinclude"
# Compiler build and flags for C units, by region (docs/compiler-id.md). None = not known yet:
# a C unit there is refused until it is filled in. config/cflags.txt overrides them per file.
# mwccgap swaps each INCLUDE_ASM line for the assembled function, whatever the compiler.
COMMON_FLAGS = "-c -Iinclude -Isrc"
# The game and the runtime were built with a CodeWarrior build that is not public. They use the
# reconstructed compiler (owner rulings 2026-11-06 and 2026-11-08): 2.3-991202 with the ra_sd,
# ra_reserved, ge_vreg, hilo_nops and promote_cmp_rel patches (cpatch7), 2.3.3's dividefix, padloop and
# usefloatacc passes and 2.4's fast_fptosi rule ported (tools/mwcc_patch), one build for the
# whole region. C++ with exceptions off: the game is C++,
# C-style code compiles to the same words as with -lang c, and exceptions on suppresses the
# game's tail calls (docs/compiler-id.md).
RECONSTRUCTED = ("2.3-991202-ra_sd-k25-ge-hl-df-pl-ff-fa-pcrel-lc-bh-al3-p1-cp", "-O4,p -sdatathreshold 0 -lang c++ -Cpp_exceptions off")
# Alchemy: exceptions off (its code has tail calls, which 3.0b38 drops with exceptions on, and
# the image has no exception tables), RTTI off (its vtables' typeinfo word is 0), strings with
# the read-only data (-str readonly: they sit in .rodata). docs/building.md "C++ sections".
ALCHEMY_FLAGS = "-O4,p -sdatathreshold 0 -str readonly -lang c++ -Cpp_exceptions off -RTTI off"
REGION_COMPILERS = [
    # (vram start, end, compiler build under build/tools-shared/mwcps2/, flags)
    (0x100000, 0x1027D0, *RECONSTRUCTED),  # CodeWarrior runtime
    (0x1027D0, 0x262280, "3.0b52-030722", ALCHEMY_FLAGS),  # Alchemy (alch1 ruling; zlib and libpng stay b38)
    (0x262280, 0x2790B8, "3.0b38-030307", "-O4,p -sdatathreshold 0 -lang c"),  # libpng, zlib
    (0x2A7270, 0x3D8748, *RECONSTRUCTED),  # game code
]
CFLAGS_FILE = ROOT / "config" / "cflags.txt"

# Progress categories: (id, name, vram ranges). Assembly-only regions are kept in asm by owner decision.
CATEGORIES = [
    ("game", "Game", [(0x2A7270, 0x3D8748)]),
    ("cw", "CodeWarrior runtime", [(0x100000, 0x1027D0)]),
    ("zlib_png", "zlib and libpng", [(0x262280, 0x2790B8)]),
    ("alchemy", "Alchemy", [(0x1027D0, 0x262280)]),
    ("sdk", "Sony SDK and libc (assembly for now)", [(0x2790B8, 0x2A7270)]),
    ("data", "Data and VU1 microcode", [(0x3D8748, 0x50AB80)]),
]


def p(path):
    return Path(path).as_posix()


def split_key():
    """tools/split_key.py's hash of what the split reads: SPLIT_INPUTS' bytes and, per src/
    file, the function, INCLUDE_ASM and INCLUDE_RODATA names splat takes from it."""
    if not VENV_PY.exists():
        return None
    SPLIT_INPUTS_NEW.parent.mkdir(parents=True, exist_ok=True)
    SPLIT_INPUTS_NEW.unlink(missing_ok=True)
    r = subprocess.run([str(VENV_PY), "-I", "tools/split_key.py", "--dump", str(SPLIT_INPUTS_NEW),
                        *SPLIT_INPUTS], cwd=ROOT, capture_output=True, text=True)
    return r.stdout.strip() if r.returncode == 0 and r.stdout.strip() else None


def rename_in_place():
    """When only symbol names changed since the last split, rewrite asm/ in place
    (tools/split_rename.py, lane tools6: about 5 s instead of the split's 70-100 s).
    False when the change is anything else, and the caller splits."""
    if not (SPLIT_INPUTS_OLD.exists() and SPLIT_INPUTS_NEW.exists() and SPLIT_STAMP.exists()
            and (ROOT / "asm").is_dir()):
        return False
    r = subprocess.run([str(VENV_PY), "-I", "tools/split_rename.py", str(SPLIT_INPUTS_OLD),
                        str(SPLIT_INPUTS_NEW)], cwd=ROOT, capture_output=True, text=True)
    print((r.stdout.strip() or r.stderr.strip()[-300:]))
    return r.returncode == 0


def split_needed(key):
    """A split is needed when the outputs are missing or the key differs from the last split's
    (build/split.key). Edits inside function bodies leave it alone (lane buildspeed1)."""
    if not SPLIT_STAMP.exists() or not (ROOT / "asm").is_dir() or key is None:
        return True
    return not SPLIT_KEY.exists() or SPLIT_KEY.read_text().strip() != key


def run_split():
    if not (ROOT / "orig" / TARGET).exists():
        sys.exit(f"orig/{TARGET} is missing: run python tools/extract.py <your disc image>")
    if not VENV_PY.exists():
        sys.exit("tools are missing: run python tools/download_tools.py")
    import shutil
    before = split_snapshot()
    for d in ("asm", "linker"):
        shutil.rmtree(ROOT / d, ignore_errors=True)
    log = ROOT / "build" / "split.log"
    log.parent.mkdir(parents=True, exist_ok=True)
    print("splitting (about a minute)...")
    with open(log, "w") as f:
        r = subprocess.run([str(VENV_PY), "tools/split.py", SPLAT_CFG], cwd=ROOT, stdout=f, stderr=subprocess.STDOUT)
    if r.returncode:
        sys.exit(f"split failed, see {p(log.relative_to(ROOT))}")
    subprocess.run([sys.executable, "tools/fix_asm.py"], cwd=ROOT, check=True)
    kept, changed = keep_split_mtimes(before)
    print(f"split: {changed} files new or changed, {kept} unchanged (mtimes kept)")
    SPLIT_STAMP.write_text("ok\n")


def split_files():
    for item in SPLIT_OUTPUTS:
        path = ROOT / item
        if path.is_file():
            yield path
        elif path.is_dir():
            yield from (f for f in path.rglob("*") if f.is_file())


def split_snapshot():
    """{path: (sha1 of the bytes, mtime_ns)} for the split's current outputs."""
    return {f: (hashlib.sha1(f.read_bytes()).digest(), f.stat().st_mtime_ns) for f in split_files()}


def keep_split_mtimes(before):
    """Give every split output with the same bytes as before the split its old mtime."""
    kept = changed = 0
    for f in split_files():
        old = before.get(f)
        if old and hashlib.sha1(f.read_bytes()).digest() == old[0]:
            os.utime(f, ns=(old[1], old[1]))
            kept += 1
        else:
            changed += 1
    return kept, changed


def unit_stamp_hash(unit, config):
    """Hash of what a C unit's edges read from the split: its asm files and UNIT_STAMP_CONFIG."""
    h = hashlib.sha1(config)
    asm = ROOT / "asm"
    files = [f for d in ("nonmatchings", "matchings") for f in (asm / d / unit).glob("*.s")]
    files += (asm / "data").glob(unit + "_*.s")
    for f in sorted(files):
        h.update(f.relative_to(ROOT).as_posix().encode() + b"\0" + f.read_bytes() + b"\0")
    return h.hexdigest()


def write_unit_stamps(units, fallback_ns):
    """Write build/split/UNIT.stamp for each C unit whose split inputs changed (or are new).

    A new stamp takes fallback_ns (the mtime build/split.stamp had before this run), so the
    first configure with unit stamps does not make every object out of date."""
    config = b"".join((ROOT / f).read_bytes() for f in UNIT_STAMP_CONFIG if (ROOT / f).exists())
    for unit in units:
        stamp = UNIT_STAMP_DIR / f"{unit}.stamp"
        text = unit_stamp_hash(unit, config) + "\n"
        if stamp.exists() and stamp.read_text() == text:
            continue
        new = not stamp.exists()
        stamp.parent.mkdir(parents=True, exist_ok=True)
        stamp.write_text(text)
        if new and fallback_ns:
            os.utime(stamp, ns=(fallback_ns, fallback_ns))


def write_sym_stamps(units, fallback_ns):
    """Write build/split/UNIT.syms: the current answers to what the unit's two compiles looked up
    in the symbol files (their OUT.syms records from tools/cc.py), or the whole symbol files'
    hash while a record is missing. Rewritten only when its text changes; when every record's
    answers are still the current ones (the objects already saw them, e.g. a record that first
    appears), the old mtime is kept so ninja does not rebuild."""
    sys.path.insert(0, str(ROOT / "tools"))
    import cc
    table, names = cc.symbol_table(), cc.symbol_addrs_names()
    whole = hashlib.sha1(b"".join((ROOT / "config" / f).read_bytes() for f in
                                  ("functions_seed.txt", "vu1_symbols.txt", "symbol_addrs.txt")
                                  if (ROOT / "config" / f).exists())).hexdigest()
    rebuilt = 0
    for unit in units:
        stamp = UNIT_STAMP_DIR / f"{unit}.syms"
        recs = [cc.read_sym_reads(ROOT / f"build/src/{unit}.c.o.syms"),
                cc.read_sym_reads(ROOT / f"build/objdiff/src/{unit}.c.o.syms")]
        if any(r is None for r in recs):
            text, current = f"whole {whole}\n", False
        else:
            reads = sorted(set().union(*recs), key=str)
            now = cc.sym_answers(reads, table, names)
            text = "".join(f"{k}\t{key}\t{now[(k, key)]}\n" for k, key in reads)
            current = all(str(now[q]) == v for r in recs for q, v in r.items())
        old = stamp.read_text() if stamp.exists() else None
        if old == text:
            continue
        keep_ns = stamp.stat().st_mtime_ns if old is not None and current else \
            fallback_ns if old is None else None
        stamp.parent.mkdir(parents=True, exist_ok=True)
        stamp.write_text(text)
        if keep_ns:
            os.utime(stamp, ns=(keep_ns, keep_ns))
        else:
            rebuilt += 1
    if rebuilt:
        print(f"symbol lookups changed for {rebuilt} unit(s) (build/split/UNIT.syms)")


def unit_ranges():
    """Each unit's name and vram start/end from config/main.yaml's subsegment list."""
    rows = []
    for line in (ROOT / SPLAT_CFG).read_text().splitlines():
        m = re.match(r"\s*- \[0x([0-9A-Fa-f]+), (\w+), ([\w/]+)\]", line)
        if m:
            rows.append((int(m.group(1), 16), m.group(2), m.group(3)))
    rows.sort()
    out = []
    for i, (off, kind, name) in enumerate(rows):
        end = rows[i + 1][0] if i + 1 < len(rows) else 0x36E880
        out.append((name, kind, off - 0x80 + 0x100000, end - 0x80 + 0x100000))
    return out


def compiler_for(src, vram):
    """(compiler build, flags) for one C file: config/cflags.txt, else its region's default."""
    if CFLAGS_FILE.exists():
        for line in CFLAGS_FILE.read_text().splitlines():
            parts = line.split("#", 1)[0].split()
            if parts and parts[0] == src:
                return parts[1], " ".join(parts[2:])
    for lo, hi, cc, flags in REGION_COMPILERS:
        if vram is not None and lo <= vram < hi:
            if cc is None:
                sys.exit(f"{src}: no compiler is known for this region yet (configure.py REGION_COMPILERS)")
            return cc, flags
    sys.exit(f"{src}: not in a region with a compiler (configure.py REGION_COMPILERS)")


def category_of(vram):
    for cid, _, ranges in CATEGORIES:
        if any(lo <= vram < hi for lo, hi in ranges):
            return cid
    return "data"


def write_ninja():
    lines = []
    w = lines.append
    w("# Generated by configure.py; do not edit.")
    w("ninja_required_version = 1.10")
    w(f"python = {p(VENV_PY)}")
    w(f"as = {p(BINUTILS)}as{EXE}")
    w(f"ld = {p(BINUTILS)}ld{EXE}")
    w(f"objcopy = {p(BINUTILS)}objcopy{EXE}")
    w(f"objdiff = {p(TOOLS / ('objdiff-cli' + EXE))}")
    w(f"asflags = {AS_FLAGS}")
    w("")
    w("rule as")
    w("  command = $as $asflags -o $out $in")
    w("  description = AS $in")
    w("rule bin")
    w("  command = $python tools/bin_to_o.py $as $in $out")
    w("  description = BIN $in")
    w("rule cc")
    w("  command = $python tools/cc.py --end $unit_end $mwcc $as $in $out $mwccflags")
    w("  description = CC $in")
    w("  depfile = $out.d")  # tools/cc.py writes the included headers (mwcc -M)
    w("  deps = gcc")
    w("rule cc_base")
    w("  command = $python tools/cc.py --base $mwcc $as $in $out $mwccflags")
    w("  description = CC (objdiff base) $in")
    w("  depfile = $out.d")
    w("  deps = gcc")
    w("rule expected")
    w("  command = $python tools/expected.py $as $unit $out")
    w("  description = EXPECTED $unit")
    w("rule link")
    w("  command = $python tools/link.py $ld $objcopy $out")
    w("  description = LINK $out")
    w("rule check")
    w(f"  command = $python tools/check.py $in {TARGET_SHA1}")
    w("  description = CHECK $in")
    w("rule progress")
    w("  command = $python tools/progress.py $objdiff")
    w("  description = PROGRESS")
    w("rule configure")
    w("  command = $python configure.py")
    w("  generator = 1")
    w("  description = CONFIGURE")
    w("")

    all_objs, objdiff_objs, c_units = [], [], []
    unit_vram = {name: lo for name, _, lo, _ in unit_ranges()}
    unit_end = {name: hi for name, _, _, hi in unit_ranges()}  # cc.py pads no further
    ld_text = (ROOT / "linker/main.ld").read_text()
    for o in sorted(set(re.findall(r"(build/\S+?\.o)\(", ld_text))):
        src = o[len("build/"):-len(".o")]
        if src.endswith(".bin"):
            w(f"build {o}: bin {src}")
        elif src.endswith(".s"):
            w(f"build {o}: as {src}")
        elif src.endswith(".c"):
            unit = src[len("src/"):-len(".c")]
            cc, flags = compiler_for(src, unit_vram.get(unit))
            mw = [f"  mwcc = {p(TOOLS / 'mwcps2' / cc / 'mwccps2.exe')}", f"  mwccflags = {COMMON_FLAGS} {flags}"]
            w(f"build {o}: cc {src} | build/split/{unit}.stamp build/split/{unit}.syms tools/cc.py config/cflags.txt config/warm_files.txt config/stable_units.txt tools/warm_up.c include/mwccgap.inc include/common.h")
            lines.extend(mw)
            w(f"  unit_end = {unit_end[unit]:#x}")
            w(f"build build/objdiff/{src}.o: cc_base {src} | build/split/{unit}.stamp build/split/{unit}.syms tools/cc.py config/cflags.txt config/warm_files.txt config/stable_units.txt tools/warm_up.c include/common.h")
            lines.extend(mw)
            w(f"build build/expected/{unit}.o: expected | build/split/{unit}.stamp tools/expected.py")
            w(f"  unit = {unit}")
            objdiff_objs.extend([f"build/objdiff/{src}.o", f"build/expected/{unit}.o"])
            c_units.append(unit)
        else:
            continue
        all_objs.append(o)
    w("")
    elf = "build/main.elf"
    out = f"build/{TARGET}"
    implicit = "linker/main.ld config/undefined_syms_auto.txt config/undefined_funcs_auto.txt tools/link.py tools/data_place.py"
    w(f"build {out} | {elf} build/main.map: link {' '.join(all_objs)} | {implicit}")
    w(f"build build/{TARGET}.ok: check {out} | always")
    w("build always: phony")
    w(f"build progress: progress build/{TARGET}.ok objdiff.json {' '.join(objdiff_objs)} | always")
    w(f"build build.ninja: configure | configure.py {' '.join(f for f in SPLIT_INPUTS if not f.startswith('orig/'))}")
    w(f"default build/{TARGET}.ok progress")
    (ROOT / "build.ninja").write_text("\n".join(lines) + "\n")
    return c_units


def write_objdiff():
    units = []
    for name, kind, lo, hi in unit_ranges():
        if kind == "bss":
            continue
        is_data = kind not in ("asm", "c", "hasm")
        target = f"build/asm/{name}.s.o" if kind in ("asm", "hasm") else \
            f"build/asm/data/{name}.data.s.o" if is_data else f"build/expected/{name}.o"
        base = f"build/objdiff/src/{name}.c.o" if kind == "c" and (ROOT / "src" / f"{name}.c").exists() else None
        unit = {
            "name": name,
            "target_path": target,
            "metadata": {
                "progress_categories": [category_of(lo)],
                "auto_generated": False,
            },
        }
        if base:
            unit["base_path"] = base
        if kind == "c":
            unit["metadata"]["source_path"] = f"src/{name}.c"
        units.append(unit)
    cfg = {
        "$schema": "https://raw.githubusercontent.com/encounter/objdiff/main/config.schema.json",
        "min_version": "3.0.0",
        "custom_make": "ninja",
        "build_target": False,
        "watch_patterns": ["*.c", "*.h", "*.s", "*.inc"],
        # Relocations are compared by target name and addend, in diffs and in the report
        # (objdiff's report ignores them by default). tools/cc.py gives a base object's data
        # the original's names where the contents match, so a wrong literal shows.
        "options": {"mips.abi": "eabi64", "mips.instrCategory": "r5900",
                    "functionRelocDiffs": "name_address"},
        "units": units,
        "progress_categories": [{"id": cid, "name": cname} for cid, cname, _ in CATEGORIES],
    }
    (ROOT / "objdiff.json").write_text(json.dumps(cfg, indent=2) + "\n")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--split", action="store_true", help="split again")
    args = ap.parse_args()
    fallback_ns = SPLIT_STAMP.stat().st_mtime_ns if SPLIT_STAMP.exists() else None
    key = split_key()
    if args.split or split_needed(key):
        SPLIT_KEY.unlink(missing_ok=True)
        if args.split or not key or not rename_in_place():
            SPLIT_INPUTS_OLD.unlink(missing_ok=True)
            run_split()
        if key:
            SPLIT_KEY.write_text(key + "\n")
            if SPLIT_INPUTS_NEW.exists():
                SPLIT_INPUTS_NEW.replace(SPLIT_INPUTS_OLD)
    else:
        print("split is current (build/split.key)")
        if SPLIT_INPUTS_NEW.exists():  # the same key: these are the inputs asm/ was split from
            SPLIT_INPUTS_NEW.replace(SPLIT_INPUTS_OLD)
    c_units = write_ninja()
    write_unit_stamps(c_units, fallback_ns)
    write_sym_stamps(c_units, fallback_ns)
    write_objdiff()
    print("wrote build.ninja and objdiff.json; now run ninja")


if __name__ == "__main__":
    main()
