"""Put one function's C draft in its unit bare, for a trial linked object (tools/lane/trycheck.sh).

    python tools/lane/bare.py UNIT FUNC [DRAFT]

Without DRAFT, FUNC's guarded region (`#ifdef NON_MATCHING` ... `#else` INCLUDE_ASM(FUNC)
`#endif`) becomes its draft. With DRAFT (a try.sh block file: `//== ` and `#nm` lines are
left out), FUNC's bare INCLUDE_ASM line becomes the draft. Writes src/UNIT.c in place; the
caller keeps the copy to restore."""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]


def main():
    if len(sys.argv) not in (3, 4):
        sys.exit(__doc__)
    unit, func = sys.argv[1], sys.argv[2]
    path = ROOT / "src" / f"{unit}.c"
    s = path.read_text(encoding="utf-8")
    line = f'INCLUDE_ASM("asm/nonmatchings/{unit}", {func});\n'
    if len(sys.argv) == 4:
        blk = Path(sys.argv[3]).read_text(encoding="utf-8")
        body = "\n".join(l for l in blk.split("\n") if not l.startswith("//== ") and l != "#nm")
        if s.count(line) != 1:
            sys.exit(f"bare.py: {func}'s INCLUDE_ASM line is not in {path.name} once")
        s = s.replace(line, body.rstrip("\n") + "\n")
    else:
        pat = re.compile(r"#ifdef NON_MATCHING\n((?:(?!#ifdef NON_MATCHING\n|#endif\n).)*?)#else\n"
                         + re.escape(line) + r"#endif\n", re.S)
        s, n = pat.subn(lambda m: m.group(1), s)
        if n != 1:
            sys.exit(f"bare.py: no guarded region of {func} in {path.name}")
    path.write_text(s, encoding="utf-8", newline="")
    print("bare", func)


if __name__ == "__main__":
    main()
