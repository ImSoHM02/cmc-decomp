# alch252 chain hand-off (after rename20)
Scripts: `build/rename20/` (alch289's apply.py, guard.py, sh.py, cands2.py, slot.py with paths set;
rn20.py as the model for a rename batch, docs20b.py for doc edits). Copy only the .py/.txt files;
set `R`. Write block files with the Write tool. List candidates with `py -3 build/<lane>/cands2.py 400`.

Done in rename20: the signature batch (igThread 0x8C, igThread/igPsx2Thread 0x9C `(bool, void**)`,
shader processor 0x58 `(igSimpleShader*, void*)`, igTransformSequence(1_5) 0x80/0x84, igFolder 0x54)
and, bare in place: igFolder::vfunc54, igPsx2Thread::vfunc9C, igThread::vfunc8C,
igTransformSequence::vfunc70, func_0015D2C0, func_0015D850, func_001461B0, func_0022B3D0.
Levers: register order follows declaration order (first declared -> highest s register; func_0022B3D0
needed `low, high, mid, count`); one return after `if (count != 0) {...}`; the branch the target lays
out first (igThread::vfunc8C nested in `if (!vfunc78())`); `igObjectRef::release(object)` for a
dropped creation reference; `igRef<igStringObj> v(func_0011A840(NULL), igTakeReference())` when the
target stores the tag byte, `igTakeOver` when it does not.

Open targets, in order
1. Bodies the batch unblocked but not written: igTransformSequence::vfunc80 (set: translation, scale
   rows via sqrt, sign flip on a negative determinant `func_001DB640`, quaternion) and vfunc84 (get),
   and the igTransformSequence1_5 pair; igSimpleShader::vfunc90 needs a rename first (takes an arg).
2. Bare candidates of 52 words and up not yet looked at: 1169E0 arkRegister__6igFileFv, func_00134CD0,
   func_00149B90 (buffered reader: fields 0x4C/0x50/0x54/0x64/0x100/0x104 of an unnamed class; name the
   class first), func_0015B0B0, func_0015DBF0, func_0015DF00, func_0015E1E0, func_0015F6C0,
   func_0015F8E0, func_0015FAE0, func_001671A0, func_0016C7D0, func_0018AD20, vfunc24 igPluginHelper,
   vfunc5C igEventTracker, vfunc60 igCallStackTracer/igIGBFile, vfunc64 igSymbolTable; 1DDC30 the 56s
   (func_002017F0, func_002078B0, func_00208650, func_00209660).
3. igInterpretedShaderProcessor::vfunc58: 19 diffs, the release's register shape (row).
4. `func_0013DD90`/`func_0013DE50`: the append as an inline igStringObj member (header edit; full rebuild
   at -j1, about 10 minutes); not tried in rename20.
5. vfunc164 pair (row); pool manager (vtable D_00460A00), func_00154050/func_00154220; quicksort
   func_00228840.
Waiting on a ruling: igMediaFile 0x68's callback type (igFile calls `(read, arg)`, igMediaFile
`(arg, read)`; `int (*)(int, int)` with an `int arg` fits both without casts).
Skip: dtors __dt__10igGeometryFv/__dt__10igUserInfoFv (vtable-writing dtors); alch288's Skip list
(igPsx2Semaphore::vfunc54, func_0013BA30, func_00151B50, igVec*MetaField vfuncDC, func_0013F490,
func_00153F90, func_00153EF0, func_001B0420, igVec `__as__`, igObjectDirEntry vfunc58/64,
igStringTable::vfunc54, func_0013A690, func_00165FC0, func_0013E110, func_00205670, func_0022B160,
func_0015BE60, func_00161F10, func_00156E70, func_001DB710/7E0, func_0013A970,
igMemoryDirEntry::vfunc78, igMediaFile::vfunc7C, igBoolMetaField vfuncDC, func_0016AF50/func_0016B220).
Rows to read: hard-functions `vfunc58__28igInterpretedShaderProcessor...`, `vfunc164__18igMallocMemoryPoolFPv`, `func_0013DD90`.
