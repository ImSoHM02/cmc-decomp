# alch252 chain hand-off (after alch289)
Scripts: `build/alch289/` (alch288's apply.py, guard.py, sh.py, cands2.py with paths set;
docs289.py as the model for doc edits). Copy only the .py/.txt files; set `R`. Write block
files with the Write tool. List candidates with `py -3 build/alchNNN/cands2.py 400` and filter
to the two units by size (the script prints every unit).

Done in alch289 (all bare, in place): 1DDC30 func_00224870, func_00226B50/C10/CD0,
func_001FCAC0, igCommonTraversal::vfunc74, func_00202A00, igPsx2EnvironmentMapShader::vfuncC8;
1169E0 func_00161F90, func_001641A0, igEnumMetaField::vfuncD8.
Levers that worked: a class whose constructor makes the call (igMatrix44f's identity): declare
the local where the call sits; `int i;` before the initialised `count` (s1/s2 swap again); an
`igResult result` local compared as `D_0042B270 == result` (the order of the two loads);
`igRef field = NULL;` for release-and-clear.

Open targets, in order
1. Bare candidates of 52 words and up not yet looked at: 1169E0 arkRegister__6igFileFv,
   func_00134CD0, func_00149B90, func_0015B0B0, func_0015DBF0, func_0015DF00, func_0015E1E0,
   func_0015F6C0, func_0015F8E0, func_0015FAE0, func_001671A0, func_0016C7D0, func_0018AD20,
   vfunc24 igPluginHelper, vfunc5C igEventTracker, vfunc60 igCallStackTracer/igIGBFile,
   vfunc64 igSymbolTable; 1DDC30 func_0022B3D0 (binary search on doubles), then the 56s
   (func_002017F0, func_002078B0, func_00208650, func_00209660).
2. Looked at, not written: func_001461B0 (igArkCore 0x38 registry, an igRef local with a tag
   byte), func_0015D2C0 (igRef temp copy), func_0015D850 (meta-object parent set, loop).
3. `func_0013DD90`/`func_0013DE50`: the append as an inline igStringObj member needs a header
   edit (full rebuild at -j1); budget for it at the lane start.
4. vfunc164 pair: alch289's `int index` per arm gave 13 diffs; next per the row.
5. Pool manager struct (vtable D_00460A00), func_00154050/func_00154220; quicksort func_00228840.

Skip (signatures, proposed-names alch289): igThread::vfunc8C, igPsx2Thread::vfunc9C,
igInterpretedShaderProcessor::vfunc58, igTransformSequence::vfunc70 (needs vfunc80/84
signatures). Dtors __dt__10igGeometryFv/__dt__10igUserInfoFv (vtable-writing dtors).
Plus alch288's Skip list: vfunc54 igFolder, vfunc68 igMediaFile, igPsx2Semaphore::vfunc54,
func_0013BA30, func_00151B50, igVec*MetaField vfuncDC, func_0013F490, func_00153F90,
func_00153EF0, func_001B0420, igVec `__as__`, igObjectDirEntry vfunc58/64,
igStringTable::vfunc54, func_0013A690, func_00165FC0, func_0013E110, func_00205670,
func_0022B160, func_0015BE60, func_00161F10, func_00156E70, func_001DB710/7E0, func_0013A970,
igMemoryDirEntry::vfunc78, igMediaFile::vfunc7C, igBoolMetaField vfuncDC,
func_0016AF50/func_0016B220.
Rows to read: hard-functions `vfunc164__18igMallocMemoryPoolFPv`, `func_0013DD90`.
