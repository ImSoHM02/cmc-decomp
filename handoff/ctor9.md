# ctor9 hand-off (2026-11-09)

Read: `docs/matching-log.md` "## ctor9"; `handoff/ctor8.md` for the recipe and scripts.

## Done (each byte-identical on a full build)
- igPsx2VertexArray1_1 (1911B0): ivt in C. 0x19B390 named `__dt__16igVertexArray1_1Fv` (the base dtor
  copy) and dropped with func_0019B430's stub (both now emitted by C). igVertexArray1_1 needed a
  constructor, `igVertexArray1_1() { _vertexFormat = 0; }` (`/* hand: ctor9 */`), and its header now
  includes igMemoryPool.h (the inline ctor instantiates ~igRef<igMemoryPool>).
- 1169E0 ivts in C, no copies after them: igPsx2File, igExternalInfoEntry, igExternalIndexedEntry,
  igExternalDirEntry, igLocationTable, igEventTracker, __internalObjectList.

## Left
1. igTraversalFunctionList (1DDC30): the original stores three vtables (igDataList, D_0046C570,
   igTraversalFunctionList); the header derives straight from igDataList. The middle class (vtable
   0x46C570) must be identified and put in the hierarchy first.
2. igAlias/Arena/Stack/MallocMemoryPool (1169E0): they allocate with func_001520F0(size, 0,
   D_00470AA0) and free with func_00152100, i.e. igMemoryPool's own operator new(size_t, int,
   igMemoryPool*) and operator delete (proposed `__nw__12igMemoryPoolFUiiP12igMemoryPool`,
   `__dl__12igMemoryPoolFPv`; orchestrator ruling needed). `new (0) T` would also need an igMemoryPool
   2-arg overload passing D_00470AA0, which is not proven. func_00155C00/E00/FA0 call it the same way.
3. 0x109260 / igVertexArray2 / igDataPump: rewriting all 67 1027D0 arkRegisters as
   `return func_0015E830(...)` (no `igObjectRef list` local) breaks the link (GPREL16 overflows in
   1027D0, even without the rename): cc.py fell back to mwccgap's code and the layout moved. Not
   settled; next step is to rewrite only the first arkRegister (line 266), build, and see with
   `bdiff.py` whether the igRef<igObject> copy moves.

## Scripts (build/ctor9/)
`fb.sh`, `ivt_src.py`, `syms.py`, `jals.py`, `batch.sh`, `bdiff.py`, `retdirect.py` (the 1027D0 rewrite).
