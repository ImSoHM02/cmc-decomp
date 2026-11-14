#!/usr/bin/env python3
"""Check that a unit's full-build object has its functions in the original's address order.

    python tools/emit_order.py UNIT ...      (UNIT: source path under src/ without .c)
    python tools/emit_order.py --all         (every unit with both objects built)

The linker lays a unit's .text sections out in section-index order (one section per function in
MWCC's objects), so a function MWCC holds back (matching-notes "Emission order": an igRef user
under 2.3 until the next releasing declaration, game55/game81) lands after its neighbour and
shifts the image, while every function still compares exact by symbol. This reads the
full-build object (build/src/UNIT.c.o) and the expected object (build/expected/UNIT.o, the
original's code in address order) and prints, for every function emitted after one with a
higher address,

    OUT OF ORDER: func_X emitted after func_Y (held back; ...)

and nothing when the order is right. Left out: symbols the expected object does not have (dead-
stripped copies). Weak and MWCC 3.0b52 binding-13 copies (template and out-of-line inline
copies) are checked like the rest: the linker places those tools/cc.py keeps by section order
too, and over the byte-identical build of order1 (178 units) none is out of order. Exit status 1
when some unit is out of order. tools/lane/try.py calls out_of_order() on the full-build object it builds.
"""
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
EXE = ".exe" if sys.platform == "win32" else ""
READELF = str(ROOT / "build" / "tools-shared" / "binutils" / f"mips-ps2-decompals-readelf{EXE}")
HINT = ('held back; matching-notes "Emission order": put a releasing declaration '
        '(a braced extern "C" { } prototype) right after it')


def text_funcs(path):
    """[(section index, value, name)] of the object's defined functions in executable sections,
    any binding (readelf prints binding 13 as two words, so Ndx and Name are read from the end)."""
    out = subprocess.run([READELF, "-SsW", str(path)], capture_output=True, text=True).stdout
    execs, res = set(), []
    for line in out.splitlines():
        s = line.strip()
        if s.startswith("[") and "]" in s:
            idx, rest = s[1:].split("]", 1)
            f = rest.split()
            # name type addr off size es flags ...
            if idx.strip().isdigit() and len(f) >= 7 and "X" in f[6]:
                execs.add(int(idx))
            continue
        f = s.split()
        if len(f) >= 8 and f[0].endswith(":") and f[3] == "FUNC" and f[-2].isdigit():
            if int(f[-2]) in execs:
                res.append((int(f[-2]), int(f[1], 16), f[-1]))
    return res


def out_of_order(full, exp):
    """[(name, after)]: each function of the full-build object emitted after `after`, a function
    with a higher address in the original."""
    addr = {n: (s, v) for s, v, n in text_funcs(exp)}
    hi, hi_name, bad = None, None, []
    for _, _, n in sorted(text_funcs(full)):
        a = addr.get(n)
        if a is None:
            continue
        if hi is not None and a < hi:
            bad.append((n, hi_name))
        else:
            hi, hi_name = a, n
    return bad


def line(name, after):
    return f"OUT OF ORDER: {name} emitted after {after} ({HINT})"


def main():
    args = sys.argv[1:]
    if not args:
        print(__doc__.strip().splitlines()[2])
        return 2
    if args == ["--all"]:
        args = sorted(str(p.relative_to(ROOT / "build" / "src"))[:-4].replace("\\", "/")
                      for p in (ROOT / "build" / "src").rglob("*.c.o"))
    nbad = nunits = 0
    for unit in args:
        full = ROOT / "build" / "src" / f"{unit}.c.o"
        exp = ROOT / "build" / "expected" / f"{unit}.o"
        if not (full.exists() and exp.exists()):
            print(f"{unit}: skipped ({'full-build' if not full.exists() else 'expected'} object missing)")
            continue
        nunits += 1
        bad = out_of_order(full, exp)
        nbad += bool(bad)
        for n, after in bad:
            print(f"{unit}: {line(n, after)}")
    print(f"emit_order: {nunits} units checked, {nbad} out of order")
    return 1 if nbad else 0


if __name__ == "__main__":
    sys.exit(main())
