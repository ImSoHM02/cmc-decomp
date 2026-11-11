# alch252 chain hand-off (after alch284)
Scripts: `build/alch284/` (copied from worker_tools/alch283, paths set): apply.py (bare INCLUDE_ASM ->
body), guard.py, sh.py, cands2.py, vdiff.py, docs284.py. Copy only the .py/.txt files; set `R`.
Write block files with the Write tool; sed with `-e '3d' -e '5a...'` in one command was refused.

Done in alch284: igLocationTable::vfunc6C and igSymbolTable::vfunc6C exact (both in 1169E0).
Levers that worked:
- Grow test as `if (list->getCount() + 5 > list->getCapacity()) list->setCapacity(list->getCapacity() * 2, 4);`
  (count loaded first, `sll a1` in the delay slot). The `getCapacity() < getCount() + 5` form misses.
- Declaration order: `int nameIndex = -1; int fileIndex = -1; int index = ...;` (index in s0).
- try.sh `--keep` replaces a guarded body in place; then gates, then unguard_loop.sh.

Open targets, in order
1. `func_00228D00` (1DDC30, igSorter): row in docs/hard-functions.md (updated). Best 13 diffs,
   block `build/alch284/s5.txt` (outer `int* indices` local + test-only TestSwap inline). Second
   call site for the swap ruling exists: func_00228840 has six swaps of the same shape. The open
   puzzle: MWCC CSEs the outer `d[0]` into the swap's temporary; the target re-loads it. Tried and
   no help: refs in swap (22), byte arithmetic, unsigned temp, reversed body, single-expression
   compare (17). Next: the first read through a `T& operator[]`/`get` inline, or a comparator inline;
   or decompile func_00228840 with the swap to test the shape at six sites.
2. `func_00224A60` (1DDC30, traversal 0x68/0xC8 fields), then 48 words and up
   (`py -3 build/alch284/cands2.py 60`), smallest first.
3. `func_0016AF50`/`func_0016B220` only with a new idea (rename12's rows in the log).

Skip: igRef<T> copies, igVec*MetaField vfuncDC, vtable-writing ctors/dtors,
func_00153EF0, func_001B0420, igVec `__as__`, igObjectDirEntry vfunc58/vfunc64,
igStringTable::vfunc54, igMallocMemoryPool::vfunc164, func_0013A690, func_00165FC0,
func_0013E110, func_00205670, func_0022B160, func_0015BE60, func_00161F10, func_00156E70,
func_001DB710/func_001DB7E0, func_0013A970, igMemoryDirEntry::vfunc78, igMediaFile::vfunc7C,
igBoolMetaField vfuncDC.
Note: unguard_loop.sh takes the unit as `alchemy/alchemy_1169E0` (with the folder).
