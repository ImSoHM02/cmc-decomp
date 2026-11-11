# alch252 chain hand-off (after alch286)
Scripts: `build/alch286/` (copied from worker_tools/alch284, paths set): apply.py (bare INCLUDE_ASM ->
body), guard.py, sh.py (asm without the address columns), cands2.py, vdiff.py, docs286.py.
Copy only the .py/.txt files; set `R`. Write block files with the Write tool.

Done in alch286 (all bare, applied in place): func_00224A60 (1DDC30), func_0013C390,
func_0014CDB0, func_00159850, func_0015F110 (1169E0).
Levers that worked:
- A cast local for a parameter (`UnkTransformNode* node = (UnkTransformNode*)a;`) put it in the
  wrong saved register; typing the parameter itself (prototype changed, caller casts) fixed it.
- Loop index and count swapped: `int i;` declared before `int count = ...;`.
- `sltu` loop compare: unsigned count and index.
- A length passed to a call loaded before a `strlen` in the same call: read it into a local first.

Open targets, in order
1. `func_00162150` (1169E0): 2 diffs, row in docs/hard-functions.md (block `build/alch286/c7a.txt`).
2. `func_0013DD90` (1169E0): 37 diffs, row (char re-extension before the compare).
3. The igSorter swap (ruling alch284): `func_00228D00`/`func_00228840`, row; not reached this lane.
   A header member rebuilds every objdiff object (about 5 minutes at -j1): budget for it.
4. Bare candidates from `py -3 build/alch286/cands2.py 200`, 48 and up, not yet tried:
   func_00166100, func_0016B5C0, vfunc164 igArenaMemoryPool, igDirectory::vfunc2C,
   igPsx2Semaphore/igFolder vfunc54, igMediaFile vfunc58/vfunc68, then the 1DDC30 ones
   (func_00201E30, func_0020A9C0, func_0020AA80, func_00224870, func_00226B50..).
5. `func_00134F50` (igArkCore initialiser, 48 stores): needs igArkCore fields 0x14..0x8C in
   include/alchemy/igArkCore.h; do it in one batched header edit.
6. func_00154050/func_00154220: need the pool manager class (vtable D_00460A00, 40 records of
   0x90 at 0x14, memset 0x1680 in func_00153F90).

Skip: igRef<T> copies (func_0013BA30), func_00151B50 (igRef local with no tag byte and no
addRef), igVec*MetaField vfuncDC, vtable-writing ctors/dtors (func_0013F490, func_00153F90),
func_00153EF0, func_001B0420, igVec `__as__`, igObjectDirEntry vfunc58/vfunc64,
igStringTable::vfunc54, igMallocMemoryPool::vfunc164, func_0013A690, func_00165FC0,
func_0013E110, func_00205670, func_0022B160, func_0015BE60, func_00161F10, func_00156E70,
func_001DB710/func_001DB7E0, func_0013A970, igMemoryDirEntry::vfunc78, igMediaFile::vfunc7C,
igBoolMetaField vfuncDC.
Note: unguard_loop.sh takes the unit as `alchemy/alchemy_1169E0` (with the folder).
