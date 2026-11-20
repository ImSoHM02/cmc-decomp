"""Print a hash of everything the split reads (configure.py's split_needed; lane buildspeed1).

    python tools/split_key.py FILE...    (run with the venv's Python, which has splat)

The FILEs are the split's inputs (configure.py SPLIT_INPUTS: the yaml, config lists,
tools/split.py and the original); their bytes go into the hash, with tools/fix_asm.py and
splat's version. From src/ splat reads only, per C file, the functions it defines, its
INCLUDE_ASM names and its INCLUDE_RODATA names (splat/segtypes/common/c.py, scan(); the
same functions are called here), so those sets go in instead of the files' bytes: an edit
inside a function body or a comment leaves the key the same, and the split's output with it.
"""
import hashlib
import sys
from importlib.metadata import version
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
# Keep tools/ off the import path, as tools/split.py does.
sys.path[:] = [p for p in sys.path if Path(p or ".").resolve() != ROOT / "tools"]
from splat.segtypes.common.c import CommonSegC  # noqa: E402


def macro_calls(text, macro):
    """Each MACRO(...) call's whole text, found as splat's find_include_macro finds them
    (which picks one argument by an option; the whole call covers either choice)."""
    for pos in CommonSegC.find_all_instances(text, macro + "("):
        yield text[pos:CommonSegC.get_close_parenthesis(text, pos + len(macro) + 1)]


def main():
    h = hashlib.sha1(f"splat {version('splat64')}\n".encode())
    for name in [*sys.argv[1:], "tools/fix_asm.py"]:
        f = ROOT / name
        h.update(f"{name}\0".encode() + (f.read_bytes() if f.exists() else b"(missing)") + b"\0")
    for f in sorted((ROOT / "src").rglob("*.c")):
        text = CommonSegC.strip_c_comments(f.read_text(encoding="utf-8"))
        sets = (CommonSegC.get_funcs_defined_in_c(f), macro_calls(text, "INCLUDE_ASM"),
                macro_calls(text, "INCLUDE_RODATA"))
        h.update(f.relative_to(ROOT).as_posix().encode() + b"\0")
        for s in sets:
            h.update(("\n".join(sorted(set(s))) + "\0").encode())
    print(h.hexdigest())


if __name__ == "__main__":
    main()
