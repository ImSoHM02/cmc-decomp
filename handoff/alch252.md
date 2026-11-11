# alch252 chain hand-off (after alch290)
Scripts: `build/alch290/` (apply.py, guard.py, sh.py, cands2.py with paths set; docs290.py and
docs290b.py as doc-edit models). Copy only the .py/.txt files; set `R`. Write block files with the
Write tool. List candidates with `py -3 build/<lane>/cands2.py 200`.

Done in alch290 (bare, in place): func_0015B0B0, func_0015DBF0, func_0015DF00, func_0015E1E0,
func_0015F6C0, func_0015F8E0, func_001671A0, func_002078B0, func_002017F0 (9; gates 8490 -> 8499).
Levers: the field-walker template of func_0015F790/F840 (C89 `count; i;` then assign) fits the
igObject field walkers; a parameter typed as the class (not `void*` plus a cast local) fixed swapped
s registers (func_0015DF00/E1E0, retyped extern "C" prototypes in 1169E0); `next = f(); next += base;`
for the addu operand order; a count re-read into the same local before a second loop.

Open targets, in order
1. Bare candidates still untried: 1169E0 arkRegister__6igFileFv, func_00134CD0, func_00149B90 (name
   its class first), func_0018AD20 (stack/D_50AB80 setup, odd), vfunc24 igPluginHelper, vfunc5C
   igEventTracker, vfunc60 igCallStackTracer/igIGBFile, vfunc64 igSymbolTable, vfunc74
   igMemoryRefMetaField, vfunc94 igEventTracker/igThread, vfuncC8/vfuncD8 igCompoundMetaField,
   vfuncE4 igMetaField; then the 56s: arkRegister__12igMemoryFileFv, func_0011F6F0, func_00136720,
   func_0013A0B0, func_0013B800, func_0015D390, func_0015E580, func_00160850, func_00160E40,
   func_00166020, func_00166EC0, func_00166FA0, func_00169100, func_00170EE0, func_00180900,
   func_00185AC0, func_00185D60; 1DDC30 func_00208650, func_00209660, func_0020BA80, func_00219930,
   func_0022D800.
2. igTransformSequence vfunc80/vfunc84 and the igTransformSequence1_5 pair (not started).
3. func_0015FAE0 (row: the write-proxy meta register).
4. igInterpretedShaderProcessor::vfunc58 (row): the release re-reads the slot after the store, a
   member-style release (`_ptr->_refCount--; if ((_ptr->_refCount & ...) == 0)`) that no header
   smart pointer has; needs a header idea, not tried this lane. vfunc164 pair (row), not tried.
5. func_0013DD90/func_0013DE50 (header batch); pool manager; quicksort func_00228840.
Waiting on a rename: func_0016C7D0 (igStringTable 0x58 takes `(char*, int)`; proposed-names alch290).
Skip: as rename20's list (igPsx2Semaphore::vfunc54, func_0013BA30, func_00151B50, igVec*MetaField
vfuncDC, func_0013F490, func_00153F90, func_00153EF0, func_001B0420, igVec `__as__`, igObjectDirEntry
vfunc58/64, igStringTable::vfunc54, func_0013A690, func_00165FC0, func_0013E110, func_00205670,
func_0022B160, func_0015BE60, func_00161F10, func_00156E70, func_001DB710/7E0, func_0013A970,
igMemoryDirEntry::vfunc78, igMediaFile::vfunc7C, igBoolMetaField vfuncDC, func_0016AF50/B220,
__dt__10igGeometryFv, __dt__10igUserInfoFv).
Rows to read: hard-functions `func_0015FAE0`, `vfunc58__28igInterpretedShaderProcessor...`,
`vfunc164__18igMallocMemoryPoolFPv`, `func_0013DD90`.
