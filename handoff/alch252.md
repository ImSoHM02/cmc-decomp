# alch252 chain hand-off (after rename12)

Scripts: `F:/Projects/DC/decomp/build/tools-shared/worker_tools/rename12/` if saved there, else
rename11's (apply.py, guard.py, sh.py, cands2.py; fix the hard-coded worktree path `R`). `slot.py ASMROOT OFF` lists every vtable entry at one offset
(override check before a slot rename). Bare INCLUDE_ASM: `apply.py alchemy/UNIT BLOCKS`.

rename12 applied igObject 0x10/0x14 `(igObject* source)` (copy hooks, no overrides), the
igMemoryPoolArray destructor and `operator delete` (`delete` in func_00153D40), and made exact
func_001604D0, func_001605A0, func_00168110, func_00186B40 (1169E0) and func_0022D5C0 (1DDC30).

Open targets, in order
1. Renames for the next batch (docs/proposed-names.md, rename12 line): igThreadManager 0x5C
   `(igThread*)` (unblocks func_0016DB50: vfunc54, vfunc5C(thread), release thread with no null
   test, release D_00470B30, clear it); igFile 0x88 `char* gets(char* buffer, int size)`
   (unblocks igMediaFile/igPsx2File 0x88).
2. `func_0016AF50` (t/T/f/F bool parse) and `func_0016B220` (extension test): the target re-runs
   `_buffer ? _buffer : D_003F0408` per test with `_buffer` read once. An igStringObj
   `getString()` inline gave 45 vs 41 / 45 vs 43 (blocks `build/rename12/t3.txt`, `t4.txt`;
   header edit reverted). Next: look at the extra words first; maybe the original's test is
   `const char* s = ...` re-assigned, or a local `char c` per branch.
3. igLocationTable/igSymbolTable vfunc6C rows (rename12 note: `getCount()` gets the reload).
4. 1DDC30 `func_00224A60` (traversal 0x68/0xC8 fields, class unknown), `func_00228D00`
   (igSorter: quicksort for >2, an inlined checked swap for 2), func_0016DAA0 (an igRef<igThread>
   local stored and re-read with no zero-byte tag; igRef rules in igObject.h), then 48 words up.
5. igBoolMetaField vfuncDC: same null test on the buffer as the guarded igIntMetaField one; skip
   until that row is solved.

Skip: as before (igRef<T> copies, igVec*MetaField vfuncDC, vtable-writing ctors/dtors,
func_00153EF0, func_001B0420, igVec `__as__`, igObjectDirEntry vfunc58/vfunc64,
igStringTable::vfunc54, igMallocMemoryPool::vfunc164, func_0013A690, func_00165FC0,
func_0013E110, func_00205670, func_0022B160, func_0015BE60, func_00161F10, func_00156E70,
func_001DB710/func_001DB7E0, func_0013A970, igMemoryDirEntry::vfunc78, igMediaFile::vfunc7C).

What worked: plain C from the asm shape; func_00160430 as the template for both copies; a
function returning `igRef<T>` by value from a pointer (`return ptr;` through igRef(T*)).
