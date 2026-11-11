# alch252 chain hand-off (after alch288)
Scripts: `build/alch288/` (copied from worker_tools/rename18, paths set): apply.py (bare
INCLUDE_ASM -> body), guard.py, sh.py (`sh.py alchemy_UNIT NAME...`: asm without address
columns), cands2.py, docs288.py (docs edits, model for the next). Copy only the .py/.txt files;
set `R`. Write block files with the Write tool.

Done in alch288 (all bare, in place): func_00166100, func_0016B5C0, igDirectory::vfunc2C,
igMediaFile::vfunc58 (1169E0); func_00201E30, func_0020AA80 (1DDC30). Guarded:
igArenaMemoryPool::vfunc164 (row, same puzzle as igMallocMemoryPool::vfunc164's row).
Levers that worked: `bool found` for `daddiu s0,zero,1`; `int c = *p` scan char in an `&&` loop
test; `int last = count - 1;` local keeps the explicit `(n-1)<<2`; `int i;` declared before the
initialised `count` swaps s0/s1; `while (--count >= 0)` for a reverse loop.

Open targets, in order
1. 1DDC30 `func_0020A9C0` (igCommonTraversal + node with 0x20 list; `_sorter` 0x44 and
   `_attrStack` 0x34 into func_002281D0, then func_0020EF40(node, traversal): 0 -> func_0013A8E0
   (sorter->0x8->0xC, list count, list data), 4 or 1 -> 0, else func_0022ED40 == 2 -> 2),
   `func_00224870`, then onward from `py -3 build/alch288/cands2.py 200` (48 and up), leaving
   out rows and the Skip list.
2. `func_0013DD90` (1169E0): 4 diffs with `int c` (rename18 `c3.txt`), raw/length in s2/s3
   swapped; next: the append as an inline igStringObj member (same pair as func_0013DE50's row).
3. The pool manager (vtable D_00460A00, 40 records of 0x90 at 0x14, memset 0x1680 in
   func_00153F90) as a struct local to alchemy_1169E0.c, then func_00154050/func_00154220.
4. igSorter quicksort `func_00228840` (swap written out in place; ruling alch284) and
   `func_00228D00` (row).

Skip (adds to rename18's list): vfunc54__8igFolderFv and vfunc68__11igMediaFile (signatures,
in proposed-names alch288); igPsx2Semaphore::vfunc54 not looked at. rename18's Skip list:
igRef<T> copies (func_0013BA30), func_00151B50, igVec*MetaField vfuncDC, vtable-writing
ctors/dtors (func_0013F490, func_00153F90), func_00153EF0, func_001B0420, igVec `__as__`,
igObjectDirEntry vfunc58/vfunc64, igStringTable::vfunc54, igMallocMemoryPool::vfunc164,
func_0013A690, func_00165FC0, func_0013E110, func_00205670, func_0022B160, func_0015BE60,
func_00161F10, func_00156E70, func_001DB710/func_001DB7E0, func_0013A970,
igMemoryDirEntry::vfunc78, igMediaFile::vfunc7C, igBoolMetaField vfuncDC,
func_0016AF50/func_0016B220, igArenaMemoryPool::vfunc164.
Rows to read: hard-functions `vfunc164__18igMallocMemoryPoolFPv` and the arena row after it.
