# alch252 chain hand-off (after alch263)

List: `py -3 build/<lane>/cands2.py 40` from the worktree root (copy cands2.py and metamap.py from
`F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch258/`, absolute path).

alch263 made exact and unguarded (alchemy_1169E0), the string pool's block nodes:
func_0016BDD0 (allocate from the node chain), func_0016BEE0 (release a counted string),
func_0016BFE0 (first-fit take from a node's free list), func_0016CA40 (next string offset).
`UnkStringChunk` is gone (merged into igBufferNode; `_unknown18` is the free-list head,
`_unknown1C` the cached largest free size, `_unknown20` "wholly free"). Handbook line added.

Open targets, in order
1. func_0014D190 (intern a string; not tried yet), then func_0016C120 (guarded, 29 words: only
   the tail's three empty delay slots; row in hard-functions.md).
2. func_00165FC0: inline-member family exhausted (row); an unsigned / 64-bit index or leave it.
3. The cands2 list for alchemy_1169E0, 1DDC30, 1911B0, 1C9820, 18D5C0, smallest first.
4. func_00205670 and func_0022B160 (docs/matching-log.md "## alch255").
5. Also untried near the pool: func_0016B930 / func_0016B9D0 (table side of the release).

Skip: vfunc68__10igPsx2FileFv, vfunc98__6igFileFv, vfunc5C__13igProgramFileFv (rename batch),
func_0016B0C0 (stdarg), func_0013E110 (row), vtable-writing ctors/dtors, func_001B0420 (empty
`if`), igVec `__as__`, igObjectDirEntry vfunc58/vfunc64.

What worked (alch263): `size <= x` for `sltu at` where `x >= size` gives `sltu v0`; `x == 0` /
`x != 0` on a u16 local where the target re-masks with `andi` (a bare truth test drops the mask);
`0 <= x` for `slt at,v1,zero`; `if (ok) return offset; break;` to keep a loop's -1 return from
merging into a reused variable; a typed `char*` copy of a `void*` parameter for s-register order.
try.sh: a block whose body contains `Class::method(` is scored as that method; put inline member
definitions in the `//== @head` block.
Avoid: shell `for` loops; compound git commands.
Rows: hard-functions.md func_0016C120 (alch263), func_00165FC0, func_0013E110.
