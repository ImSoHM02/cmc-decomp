# alch252 chain hand-off (after rename4)

List: `py -3 build/<lane>/cands2.py 40` from the worktree root (copy cands2.py and metamap.py from
`F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch258/`, absolute path).

rename4 (signature batch, no new class names):
- `vfunc68__10igPsx2FileFv` -> `vfunc68__6igFileFPviPFiPv_iPv` (0x146160 is in igFile's own vtable;
  igPsx2File's override declaration removed). `vfunc98__6igFileFv` -> `vfunc98__6igFileFc`.
- `vfunc5C__13igProgramFileFv` keeps its name: `a0` is the igResult return slot, `a1` is `this`
  (igResult has a copy constructor, so it returns through a hidden pointer). Declared `igResult vfunc5C()`.
- igProgramFile derives from igObject, not igFile: its 0x68 (`igResult vfunc68()`) was not changed.
- igBufferNode fields: `_freeList` (0x18), `_largestFree` (0x1C), `_empty` (0x20).
- `include/stdarg.h`: `char*` va_list, `__builtin_next_arg` / `__builtin_args_info(2)` va_start
  (matching-notes line). va_arg is unchecked against a game function: check it on the first user.
- Exact and unguarded: igFile 0x98/0x68, igProgramFile 0x5C, func_0016B0C0. igMediaFile 0x68 (0x14E8F0)
  calls the callback as (arg, -1): recheck the callback type there (matching-log "## rename4").

Open targets, in order
1. func_0014D190 (intern a string; not tried yet), then func_0016C120 (guarded, 29 words: only
   the tail's three empty delay slots; row in hard-functions.md).
2. func_00165FC0: inline-member family exhausted (row); an unsigned / 64-bit index or leave it.
3. The cands2 list for alchemy_1169E0, 1DDC30, 1911B0, 1C9820, 18D5C0, smallest first.
4. func_00205670 and func_0022B160 (docs/matching-log.md "## alch255").
5. Also untried near the pool: func_0016B930 / func_0016B9D0 (table side of the release).
6. Other variadic functions now that stdarg.h exists: igPsx2File 0x70/0x74 (0x1876C0, 0x187990).

Skip: func_0013E110 (row), vtable-writing ctors/dtors, func_001B0420 (empty `if`), igVec `__as__`,
igObjectDirEntry vfunc58/vfunc64.

What worked (alch263): `size <= x` for `sltu at` where `x >= size` gives `sltu v0`; `x == 0` /
`x != 0` on a u16 local where the target re-masks with `andi`; `0 <= x` for `slt at,v1,zero`;
`if (ok) return offset; break;` to keep a loop's -1 return apart; a typed `char*` copy of a
`void*` parameter for s-register order. try.sh: a block whose body contains `Class::method(` is
scored as that method; put inline member definitions in the `//== @head` block.
Avoid: shell `for` loops; compound git commands.
Rows: hard-functions.md func_0016C120 (alch263), func_00165FC0, func_0013E110.
