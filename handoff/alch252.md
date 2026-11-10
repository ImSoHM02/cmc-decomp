# alch252 chain hand-off (after alch262)

List: `py -3 build/<lane>/cands2.py 40` from the worktree root (copy cands2.py and metamap.py from
`F:/Projects/DC/decomp/build/tools-shared/worker_tools/alch258/`, absolute path).

alch262 made exact and unguarded (alchemy_1169E0), all around the counted-string pool:
func_0014D040 (the pool's constructor, `void*` parameter kept for igObject.h, typed copy inside),
func_0016B680 (its 0x18-byte table's constructor), func_0016BD10 / func_0016BD70 (the block node's
constructor and deleting destructor written out as extern "C"), func_0016BF50 (the node takes its
block; an `unsigned short* end` local fixed the load order), func_0016C4E0 (igStringTable:
`_strings->setCapacity(_capacity, 1)` then `vfunc5C(_hashCapacity)`). New unit-local structs
`UnkStringPool`, `UnkStringPoolTable`; `igBufferNode` now has `_table`, `_size` and fields to 0x20.

Open targets, in order
1. The rest of the string pool: func_0016BDD0 (allocate from the node chain; uses func_0016BFE0,
   func_0016C280, func_0016BD10), func_0016BFE0, func_0016C120, func_0016BEE0, func_0014D190.
   `UnkStringChunk` (alch255) is the same node as igBufferNode: merge when touching func_0016C0D0.
2. func_00165FC0: 4 diffs, now six more tries (row in hard-functions.md). Next: a real member
   on igRegistryValueList in the header, or `count > i`.
3. func_0016CA40 (string-list scan for the next NUL from an offset, -1 when out of range).
4. The cands2 list for alchemy_1169E0, 1DDC30, 1911B0, 1C9820, 18D5C0, smallest first.
5. func_00205670 and func_0022B160 (docs/matching-log.md "## alch255").

Skip: vfunc68__10igPsx2FileFv, vfunc98__6igFileFv (takes a char in a1) and
vfunc5C__13igProgramFileFv (takes a1): all need mangled names with parameters (rename batch).
func_0016B0C0 (stdarg), func_0013E110 (row), vtable-writing ctors/dtors (func_0018AC40 too),
func_001B0420 (empty `if`), igVec `__as__`, igObjectDirEntry vfunc58/vfunc64.

What worked: written-out ctor/dtor as extern "C" for classes with no vtable; a load-order local
for a pointer read after another field; inline `setCapacity` for a `>=` capacity test.
Avoid: shell `for` loops over variables (guard refuses them); compound git commands.
Rows: hard-functions.md func_00165FC0 (alch262), func_0013E110.
