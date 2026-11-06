"""Run splat's split on config/main.yaml (configure.py calls this; run it with the venv's Python).

Two changes to splat 0.50.1 for symbol names that cannot be file names, such as the mangled
names of C++ template members (`getMeta__29igTObjectList<12igController>Fv`):

- A name with a character Windows forbids in file names (`<>:"/\\|?*`) or longer than 253
  bytes no longer needs a `filename:` attribute in config/symbol_addrs.txt: its file is named
  after its address, `func_XXXXXXXX.s` for a function and `D_XXXXXXXX.s` otherwise. An explicit
  `filename:` still wins.
- splat sorts a C unit's functions into asm/nonmatchings/ (an `INCLUDE_ASM` line names it) and
  asm/matchings/ (it is in C) by comparing the `INCLUDE_ASM` line's second argument, which is
  the file name, with the symbol's name. For a symbol whose file name differs from its name it
  would always say "in C"; here the `INCLUDE_ASM` line counts for the name too.

spimdisasm already writes a name with `<`, `@`, `-`, `+`, `\\` or a space quoted in every
.s file (`glabel "a<b>"`, `.word "a<b>"`, `%hi("a<b>")`), which GNU as accepts.
"""
import sys
from pathlib import Path

# Keep tools/ off the import path: its scripts must not shadow modules splat imports.
sys.path[:] = [p for p in sys.path if Path(p or ".").resolve() != Path(__file__).resolve().parent]

from splat.util import symbols
from splat.segtypes.common import c as seg_c

ILLEGAL = set(symbols.ILLEGAL_FILENAME_CHARS)


def _filename(self):
    if self.given_filename is not None:
        return self.given_filename
    if len(self.name) > 253 or any(c in ILLEGAL for c in self.name):
        prefix = "func_" if self.type == "func" else "D_"
        return f"{prefix}{self.vram_start:08X}"
    return self.name


symbols.Symbol.filename = property(_filename)

_global_asm_funcs = seg_c.CommonSegC.get_global_asm_funcs


def _get_global_asm_funcs(c_file):
    found = _global_asm_funcs(c_file)
    renamed = {s.name for s in symbols.all_symbols if s.name != s.filename and s.filename in found}
    return found | renamed


seg_c.CommonSegC.get_global_asm_funcs = staticmethod(_get_global_asm_funcs)

if __name__ == "__main__":
    from splat.__main__ import splat_main
    sys.argv = ["splat", "split", *sys.argv[1:]]
    splat_main()
