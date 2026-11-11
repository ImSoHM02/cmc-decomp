# alch1169lo chain hand-off (alchemy_1169E0 below 0x160000; after alch349)
Scripts: `build/alch349/` (apply.py, guard.py, combine.py with R set; alch345's blocks in
`build/alch349/a345/`). One try of the unit took about 30 to 40 s this lane.
Candidates: `py -3 F:/Projects/DC/decomp/build/tools-shared/worker_tools/orchestrator/cands_range.py
alchemy/alchemy_1169E0 116A00 160000 100 256` (smallest first).

Done in alch349 (exact, bare): igCompoundMetaField::vfuncDC (660 bytes), func_00139D80 (712),
func_00148BB0 (684), func_0014A9B0 (584). See matching-log "## alch349".

What worked: a plain pointer plus `igObjectRef::release(p)` where the target releases a fresh
instance with no null test (an `igRef` take-over local gets a stack slot); a field assigned from
`instantiateFromPool` then `igObjectRef::release(field)`; `strcpy(buffer, open); buffer[3] = ' ';
char* place = buffer + 4;`; a unit-local header struct with an anonymous union for a word read
both by `lhu` and `lw` (needs a ruling); C89 `bool found; __internalObjectList* list;` at the
top for the fp/s7 order (in place, or the other order, swapped them).

Open targets, in order
1. Untried: igExternalDirEntry vfunc9C (func_00168110 returns an igRef<igDirectory> by value into
   a stack slot, then slot 0x5C, 0xA0, the callback, a field via func_00160A90),
   igAliasMemoryPool vfunc180, igMediaFile vfunc70, func_00147CC0, func_0015BF90.
2. Rows, one try each: func_001475F0 (6), func_00147840 (10), igCallStackTable vfunc68 (34);
   func_0015DCC0 (open ruling question on the dead `size`).
Skip: func_0013D250, func_00135590, func_00147B10, func_0015F2C0, func_0012B170,
func_0013E300/func_0013E5B0, func_0013BD80, igAliasMemoryPool vfunc80, func_001575E0,
igMemoryDirEntry vfunc6C, func_0015D390, func_00158190/func_00157810, the igDriverDatabaseEntry
family, every hard-functions row not named.
