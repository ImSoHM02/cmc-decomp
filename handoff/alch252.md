# alch252 chain hand-off (after rename22)
Scripts: `build/rename22/` (apply.py, guard.py, sh.py, cands2.py, slot.py; rn22.py as the batch model;
mk_apply.py builds apply files from try blocks). Copy only the .py/.txt files; set `R` in apply.py,
guard.py and sh.py by hand (a sed over `*.py` was refused by the harness). Write block files with
the Write tool. List candidates with `py -3 build/<lane>/cands2.py 200`.

Done in rename22: batch igFile/igMediaFile 0x68 `(void*, int, int (*)(int, int), int)`, igSimpleShader
0x90 `bool (void* arg)` (igShader2's pure entry too), igStringTable 0x58 `bool (char*, int)`. Exact:
igMediaFile::vfunc68, igSimpleShader::vfunc90, igTransformSequence::vfunc84, igFile/igMemoryFile
arkRegister, igMemoryRefMetaField::vfunc74, func_00149B90 (gates 8500 -> 8507).
Levers: compound `x -= a; ... x += b;` statements for float add/sub register order (vfunc84);
a field read twice instead of a local fixed a/v register swaps (func_00149B90); `(int)` on an
unsigned field for a target `slt`; arkRegister twins with `func_001169E0()` first.

Open targets, in order
1. Drafted, not exact (blocks `build/rename22/t7.txt`): igStringTable::vfunc58 (58 diffs, first
   draft: probe loop with igIntList::set), func_0016C7D0 (45, first draft with setCapacity),
   igPluginHelper::vfunc24 (20: stack igRef's pointer re-read before the 23-bit test).
2. igTransformSequence::vfunc80 and the igTransformSequence1_5 vfunc80/vfunc84 pair (vfunc84's
   centre-of-rotation form is the model).
3. Bare candidates still untried: func_00134CD0 (core init: a 64-bit counter, igResult constants,
   a stack object with vtable D_00462520; odd), func_0018AD20, vfunc5C igEventTracker (lock guard
   on the stack), vfunc60 igCallStackTracer/igIGBFile, vfuncC8/vfuncD8 igCompoundMetaField; the
   56s: func_0011F6F0, func_00136720, func_0013A0B0, func_0013B800, func_0015D390, func_0015E580,
   func_00160850, func_00160E40, func_00166020, func_00166EC0, func_00166FA0, func_00169100,
   func_00170EE0, func_00180900, func_00185AC0, func_00185D60; 1DDC30 func_00208650,
   func_00209660, func_0020BA80, func_00219930, func_0022D800.
4. Waiting on a rename (proposed-names rename22): igSymbolTable 0x64 (eight arguments),
   igMetaField 0xD8's third argument (unblocks igMetaField::vfuncE4), igEventTracker 0x94.
5. func_0013DD90/func_0013DE50: the append inline failed (rows); pool manager; quicksort.
Skip: rename20's list (see the previous hand-off in git history: igPsx2Semaphore::vfunc54,
func_0013BA30, func_00151B50, ...), func_0016AF50/B220, func_0015FAE0 (row), the vfunc164 pair.
Rows to read: hard-functions `func_0013DD90`, `func_0013DE50`, `func_0015FAE0`.
