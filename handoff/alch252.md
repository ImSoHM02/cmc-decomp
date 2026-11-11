# alch252 chain hand-off (after rename18)
Scripts: `build/rename18/` (copied from worker_tools/alch286 and rename14, paths set): apply.py
(bare INCLUDE_ASM -> body), guard.py, sh.py (asm without the address columns), cands2.py,
vdiff.py, rn18.py (the batch, model for the next), docs18.py. Copy only the .py/.txt files;
set `R`. Write block files with the Write tool.

Done in rename18: batch (igFile 0x88 -> `gets`; igref1 comment qualifier in igObject.h;
igArkCore fields 0x14..0x8C), one re-split and full build; `func_00134F50` exact (bare, in
place).

Dropped from the batch: the igSorter swap. `igTDataList<T>::swap` with `T get(int) const` for
the first read: 23 diffs on func_00228D00; with `T& get(int)`: 13 (no change). Don't retry
the accessor; decompile func_00228840 (the quicksort) first and see what its six sites need.

Open targets, in order
1. `func_00162150` (1169E0): 2 diffs, row (block `build/rename18/c7a.txt`; `c1.txt` is the
   twin func_00116490's `return low + 1; return low;` ending, see the log for its score).
2. `func_0013DD90` (1169E0): row (`c2.txt`; `c3.txt` has `int c`, see the log).
3. The pool manager (vtable D_00460A00, 40 records of 0x90 at 0x14, memset 0x1680 in
   func_00153F90) for func_00154050/func_00154220: needs a header batch; not reached.
4. Bare candidates from `py -3 build/rename18/cands2.py 200`, 48 and up, not yet tried:
   func_00166100, func_0016B5C0, vfunc164 igArenaMemoryPool, igDirectory::vfunc2C,
   igPsx2Semaphore/igFolder vfunc54, igMediaFile vfunc58/vfunc68, then the 1DDC30 ones
   (func_00201E30, func_0020A9C0, func_0020AA80, func_00224870, func_00226B50..).
5. igSorter quicksort `func_00228840` and `func_00228D00` (row).

Skip: igRef<T> copies (func_0013BA30), func_00151B50, igVec*MetaField vfuncDC,
vtable-writing ctors/dtors (func_0013F490, func_00153F90), func_00153EF0, func_001B0420,
igVec `__as__`, igObjectDirEntry vfunc58/vfunc64, igStringTable::vfunc54,
igMallocMemoryPool::vfunc164, func_0013A690, func_00165FC0, func_0013E110, func_00205670,
func_0022B160, func_0015BE60, func_00161F10, func_00156E70, func_001DB710/func_001DB7E0,
func_0013A970, igMemoryDirEntry::vfunc78, igMediaFile::vfunc7C, igBoolMetaField vfuncDC,
func_0016AF50/func_0016B220.
Note: unguard_loop.sh takes the unit as `alchemy/alchemy_1169E0` (with the folder).
