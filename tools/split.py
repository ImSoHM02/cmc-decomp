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


def _define_segment_ends(all_segments):
    """A config/symbol_addrs.txt line with `defined:True` at the end of a top-level segment's
    .bss (crt0's `_end`, which `_start` clears .bss up to and InitHeap starts at) is assigned
    in linker/main.ld right after that segment's `SEG_BSS_END = .;`, as GNU ld's own script
    assigns `_end` after .bss; `defined:True` keeps splat from also writing it as an absolute
    in undefined_syms_auto.txt. Any other `defined:True` data line stops the split."""
    from splat.util import options
    ends = {seg.vram_end: seg.name for seg in all_segments if seg.vram_end is not None}
    wanted = sorted((s.vram_start, s.name) for s in symbols.all_symbols
                    if s.user_declared and s.defined and s.type not in {"func", "label", "jtbl_label", "alabel"}
                    and not any(seg.contains_vram(s.vram_start) for seg in all_segments))
    path = Path(options.opts.ld_script_path)
    text = path.read_text(encoding="utf-8")
    for addr, name in wanted:
        seg = ends.get(addr)
        mark = f"        {seg}_BSS_END = .;\n"
        if seg is None or text.count(mark) != 1:
            sys.exit(f"tools/split.py: {name} (0x{addr:X}) is `defined:True` but not at the end of a "
                     "segment's .bss: nothing would define it in the link")
        text = text.replace(mark, mark + f"        {name} = .;\n")
    path.write_text(text, encoding="utf-8", newline="\n")  # splat writes LF line ends


if __name__ == "__main__":
    from splat.scripts import split as _split
    _write_linker_script = _split.write_linker_script

    def _write_linker_script_ends(all_segments):
        writer = _write_linker_script(all_segments)
        _define_segment_ends(all_segments)
        return writer

    _split.write_linker_script = _write_linker_script_ends
    from splat.__main__ import splat_main
    sys.argv = ["splat", "split", *sys.argv[1:]]
    splat_main()
