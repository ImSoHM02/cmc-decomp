"""Print a hash of everything the split reads (configure.py's split_needed; lane buildspeed1).

    python tools/split_key.py [--dump JSON] FILE...    (run with the venv's Python, which has splat)

The FILEs are the split's inputs (configure.py SPLIT_INPUTS: the yaml, config lists,
tools/split.py and the original); their bytes go into the hash, with tools/fix_asm.py and
splat's version. From src/ splat reads only, per C file, the functions it defines, its
INCLUDE_ASM names and its INCLUDE_RODATA names (splat/segtypes/common/c.py, scan(); the
same functions are called here), so those sets go in instead of the files' bytes: an edit
inside a function body or a comment leaves the key the same, and the split's output with it.

--dump also writes those inputs to JSON (each file's sha1, the text of config/symbol_addrs.txt
and the per-file sets), for tools/split_rename.py to tell a pure rename from a new split
(lane tools6).
"""
import hashlib
import json
import sys
from importlib.metadata import version
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
# Keep tools/ off the import path, as tools/split.py does.
sys.path[:] = [p for p in sys.path if Path(p or ".").resolve() != ROOT / "tools"]
from splat.segtypes.common.c import CommonSegC  # noqa: E402

SYMBOLS = "config/symbol_addrs.txt"


def macro_calls(text, macro):
    """Each MACRO(...) call's whole text, found as splat's find_include_macro finds them
    (which picks one argument by an option; the whole call covers either choice)."""
    for pos in CommonSegC.find_all_instances(text, macro + "("):
        yield text[pos:CommonSegC.get_close_parenthesis(text, pos + len(macro) + 1)]


def main():
    args = sys.argv[1:]
    dump = None
    if args[:1] == ["--dump"]:
        dump, args = args[1], args[2:]
    st = {"splat": version("splat64"), "files": {}, "symbols": None, "src": {}}
    h = hashlib.sha1(f"splat {version('splat64')}\n".encode())
    for name in [*args, "tools/fix_asm.py"]:
        f = ROOT / name
        data = f.read_bytes() if f.exists() else None
        h.update(f"{name}\0".encode() + (data if data is not None else b"(missing)") + b"\0")
        st["files"][name] = hashlib.sha1(data).hexdigest() if data is not None else None
        if name == SYMBOLS and data is not None:
            st["symbols"] = data.decode("utf-8")
    for f in sorted((ROOT / "src").rglob("*.c")):
        text = CommonSegC.strip_c_comments(f.read_text(encoding="utf-8"))
        sets = (CommonSegC.get_funcs_defined_in_c(f), macro_calls(text, "INCLUDE_ASM"),
                macro_calls(text, "INCLUDE_RODATA"))
        h.update(f.relative_to(ROOT).as_posix().encode() + b"\0")
        st["src"][f.relative_to(ROOT).as_posix()] = [sorted(set(s)) for s in sets]
        for s in st["src"][f.relative_to(ROOT).as_posix()]:
            h.update(("\n".join(s) + "\0").encode())
    if dump:
        Path(dump).write_text(json.dumps(st), encoding="utf-8")
    print(h.hexdigest())


if __name__ == "__main__":
    main()
