#!/usr/bin/env python3
"""Take exact functions out of their NON_MATCHING guard in one C unit.

    python tools/unguard.py UNIT REPORT [--only NAME ...] [--exclude NAME ...] [--log BUILD_LOG]
                            [--dry-run]

UNIT is a source path under src/ without .c (alchemy/alchemy_18D5C0), REPORT an objdiff report.
A block

    #ifdef NON_MATCHING
    ...the C...
    #else
    INCLUDE_ASM("asm/nonmatchings/UNIT", name);
    #endif

loses its three preprocessor lines and its INCLUDE_ASM line when the report scores `name` 100%.
Skipped and listed: functions the compiler emits out of address order (weak out-of-line and
template copies, which come after the file's functions) and any function that would break the
ascending order of the object's text. The data they own links through tools/data_place.py.

--log reads a failed build's output: for every data section tools/cc.py could not place
("no address in the original"), the functions using it stay guarded, and for a vtable the
class's getMeta (the key function that makes MWCC emit it). Give every log so far and run it
on the guarded source again until the unit builds: `bash tools/unguard_loop.sh UNIT REPORT`
does that, then builds and checks the executable.
"""
import argparse
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "build" / "tools-shared" / "mwccgap"))
BLOCK = re.compile(r'^#ifdef NON_MATCHING\n(?P<body>(?:(?!^#(?:ifdef|else|endif)).*\n)*?)#else\n'
                   r'INCLUDE_ASM\(\s*"[^"]+"\s*,\s*(?P<name>\w+)\s*\);\n#endif\n', re.M)


def real_name(unit, stem):
    f = ROOT / "asm" / "nonmatchings" / unit / f"{stem}.s"
    if f.exists():
        with f.open(encoding="utf-8", errors="replace") as fh:
            for line in fh:
                if line.startswith("glabel "):
                    return line.split()[1].strip('"').rstrip(",")
    return stem


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("unit")
    ap.add_argument("report")
    ap.add_argument("--only", nargs="*")
    ap.add_argument("--exclude", nargs="*", default=[])
    ap.add_argument("--log", nargs="*", default=[])
    ap.add_argument("--dry-run", action="store_true")
    args = ap.parse_args()
    from mwccgap.elf import Elf

    for log in args.log:
        reguard = set()
        for line in Path(log).read_text(errors="replace").splitlines():
            m = re.match(r"cc\.py: src/(\S+)\.c: (\S+) \[(.*?)\].*no address in the original.*used by (\S+)", line)
            if not m or m.group(1) != args.unit:
                continue
            reguard |= set(m.group(4).split(",")) - {"-"}
            for name in re.findall(r"'__vt__(\w+)'", m.group(3)):
                reguard.add(f"getMeta__{name}Fv")
        # The source lost the guard of those already: put them back and leave them out.
        args.exclude = list(args.exclude) + sorted(reguard)

    report = json.loads(Path(args.report).read_text())
    funcs = next(u["functions"] for u in report["units"] if u["name"] == args.unit)
    exact = {f["name"] for f in funcs if float(f.get("fuzzy_match_percent", 0)) >= 100.0}
    order = {f["name"]: int(f.get("address", 0)) for f in funcs}
    elf = Elf((ROOT / "build" / "objdiff" / "src" / f"{args.unit}.c.o").read_bytes())
    syms = elf.symtab.symbols
    # MWCC 3.0b52's binding for an out-of-line inline or template copy is 13; 2.3's weak is 2.
    weak = {s.name for s in syms if s.type == 2 and s.st_shndx and s.bind not in (0, 1)}
    text_order = [s.name for s in sorted((s for s in syms if s.type == 2 and s.st_shndx),
                                         key=lambda s: s.st_shndx)]

    src = ROOT / "src" / f"{args.unit}.c"
    text = src.read_text(encoding="utf-8")
    taken, kept = [], []
    last = -1
    by_name = {real_name(args.unit, m.group("name")): m.group("name") for m in BLOCK.finditer(text)}
    guarded = set(by_name)
    out_of_order = set()
    for name in text_order:
        if name not in order or name in weak:
            continue
        if name in guarded and name not in exact:
            continue  # stays assembly: any address is fine
        if order[name] < last:
            out_of_order.add(name)
        else:
            last = order[name]

    def replace(m):
        name = real_name(args.unit, m.group("name"))
        why = None
        if args.only is not None and name not in args.only:
            why = "not asked"
        elif name in args.exclude:
            why = "excluded"
        elif name not in exact:
            why = "not exact"
        elif name in weak:
            why = "weak copy (emitted after the file's functions)"
        elif name in out_of_order:
            why = "out of address order"
        if why:
            kept.append((name, why))
            return m.group(0)
        taken.append(name)
        return m.group("body")

    new = BLOCK.sub(replace, text)
    if not args.dry_run:
        src.write_text(new, encoding="utf-8", newline="\n")
    print(f"{args.unit}: {len(taken)} taken out of the guard, {len(kept)} kept")
    for name, why in kept:
        print(f"  kept {name}: {why}")


if __name__ == "__main__":
    main()
