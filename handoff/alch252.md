# alch252 chain hand-off (after rename14)

Scripts: `build/rename14/` (worker_tools/rename14/ if saved): rn14.py (batch model), apply.py, guard.py,
sh.py, slot.py (`slot.py ASMROOT OFF`: vtable entries at one offset); fix `R` in apply/guard/sh.py.

rename14 applied igThreadManager/igPsx2ThreadManager 0x5C `void (igThread* thread)` and igFile 0x88
`char* vfunc88(char* buffer, int size)` (signature only: igMemoryFile's override is a NULL stub,
so the `gets` name waits for a ruling). No body came out exact on the first try; all are back in
INCLUDE_ASM under the new names. Blocks: `build/rename14/t2.txt` (igMediaFile/igPsx2File 0x88:
differs from the copy loop on, the `lw _bufPos` vs `addu buffer + i`/`li 10` order),
`build/rename14/t3.txt` (0x5C pair through `list->find(thread)`: differs from the `sw` of the
item at sp+0x34 on: igThreadManager 4 diffs, igPsx2ThreadManager 46 (47 vs 45 words)).
func_0016DB50 is EXACT and guarded (`igObjectRef::release` twice): unguard it first
(`tools/unguard_loop.sh alchemy_1169E0 build/<lane>/report.json` after the gates).
Start with `try.sh -v` on t3 then t2 (they are first in the list below).

Open targets, in order
0. t3.txt, then t2.txt (above).
1. `func_00228D00` (1DDC30, igSorter*): sorts `_opaquePackageIndices` (0x3C): count > 2 calls the
   quicksort `func_00228840(sorter, 0, count - 1)`; count == 2 compares
   `((igRenderPackage**)D_00473FB8->_data)[d[1]]->key(0x14) < [d[0]]` unsigned, then a checked swap
   of 0 and 1 (count re-read: `count && 0 < count && 1 < count`). Look at func_00228840 for the
   same swap first; an inline igTDataList `swap(i, j)` would need a ruling.
2. `func_0016DAA0` (1169E0): D_00470B30 = igThreadManager::instantiateFromPool(func_001523F0());
   an igThread from the pool kept in a stack slot (0x1C, stored and re-read: an igRef<igThread>
   local), `_x2C = 1` (byte), slot 0xD4, D_00470B30->vfunc58(thread), then the igRef destructor
   (null test, release). igRef rules in igObject.h.
3. igLocationTable/igSymbolTable vfunc6C: block `build/rename14/t1.txt` (getCapacity() and
   getCount() in the grow test) if it was not tried (see the rows).
4. `func_00224A60` (1DDC30, traversal 0x68/0xC8 fields), then 48 words and up.
5. `func_0016AF50`/`func_0016B220` only with a new idea (rename12's rows in the log).

Skip: as before (igRef<T> copies, igVec*MetaField vfuncDC, vtable-writing ctors/dtors,
func_00153EF0, func_001B0420, igVec `__as__`, igObjectDirEntry vfunc58/vfunc64,
igStringTable::vfunc54, igMallocMemoryPool::vfunc164, func_0013A690, func_00165FC0,
func_0013E110, func_00205670, func_0022B160, func_0015BE60, func_00161F10, func_00156E70,
func_001DB710/func_001DB7E0, func_0013A970, igMemoryDirEntry::vfunc78, igMediaFile::vfunc7C,
igBoolMetaField vfuncDC).

Note: a body put in place before the re-split moves its asm to asm/matchings; taking it out again
needs `python configure.py --split` (a plain configure does not notice).
