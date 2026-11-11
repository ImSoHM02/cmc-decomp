# alch252 chain hand-off (after rename27)
Scripts: `build/rename27/` (rn27.py batch model, apply.py, mv3.py, blocks t3, t6a/t6c, t8, t9;
docs27.py/rows27.py); set `R` with Edit.
Done in rename27 (one re-split, byte-identical): igFile 0x84 `putc(int c)`, 0x8C
`puts(const char* s)` (igMediaFile, igPsx2File, igMemoryFile), igDirEntry 0x94
`void (igIGBFile*)` (igMemoryDirEntry overrides), igThread 0x94 `igResult (unsigned int)`.
Exact and bare: igMediaFile/igPsx2File putc/puts, igThread::vfunc94, igIGBFile::vfunc80
(alchemy_1169E0); func_0020BA80 (1DDC30: `int result;` assigned in if/else, one return).
Still asm: igMemoryDirEntry::vfunc94 (0x1510D0, long chunked copy through the file's 0x6C
write and the memory pool's 0xC0/0xC8; not tried).
Open targets, in order
1. func_00209660 (15 diff, t8.txt): use func_00201C10's shape, `int last = stack->_count - 1;`
   and `igMatrix44f* matrix = &top->_m;` before the slot 0x60 call. Row in hard-functions.md.
2. func_0020CB10 (6 diff, s0/s1 swap only; t6c.txt): node typed `igTransform*`, or `_target`
   re-read with no local. Row in hard-functions.md.
3. func_00136720: run mv3.py (moves igNamedPoolTable above it, declarations only, alch298),
   then try t3.txt.
4. func_00208650: its class comes from the traversal table D_003F6750, which func_00207370
   fills next to a list of _Meta values (igNode, igActor, igEnvironmentMapShader2, ...): map
   the table index of func_00208650 to its meta. Bit mask at node 0x20 (`_data` 0x10).
5. func_00204AB0/func_00204CE0 (unnamed class: lists at 0x90, objects at 0xB0/0xB4, the
   `char* object` helpers func_00204B50..func_00204BE0), func_00219930 (func_0021C130 returns
   a counted ref through a0; func_002196D0, func_0013DC60 untyped).
Later renames (not applied): the igRef<T> destructors and vtable ctors (ruling rename25);
`igGroup();` stays refused.
Skip: as alch298's hand-off (git show 1d25e610:handoff/alch252.md), plus func_0016AF50,
func_0016B220, func_0013DD90, func_0013DE50, func_0015FAE0, func_00134CD0, the vfunc164/vfunc140
rows, the pool manager, the quicksort, the igTransformSequence1_5 rows.
Read: hard-functions rows func_0020CB10, func_00209660; matching-log "## rename27".
