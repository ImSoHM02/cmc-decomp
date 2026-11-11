# Hand-off: chain alch279 (Alchemy volume in the smaller units)
Units: alchemy_1911B0, alchemy_1C9820, alchemy_18D5C0, alchemy_1027D0. Candidates:
`py -3 build/<lane>/cands2.py 120` (copy cands2/metamap/apply/guard/dumpasm from
worker_tools/rename10 or build/rename13, set R). "The PS2 layer" is alchemy_23DC20..261EF0
(handbook 2.9); the igPsx2* classes in alchemy_1911B0 are not in it and are fair game.

Open targets, in order
1. A rename batch (one re-split + full build, ~11 min): the bare entries below read arguments
   their `Fv` names lack. Check every override and caller first:
   igPsx2ImageConvert 0x64/0x68 (a1 data, a2 count, a3 pointer whose word is tested against
   0x64), igPsx2VisualContext 0x100 (a1 an `igVec4f*` out: four colour bytes of 0x3BC scaled),
   0x3A0 (a1 flags stored at 0x500), 0x3F0 (a1 state id, a2 value; calls 0x3F8 first),
   igPsx2ParticleArray 0x68 (a1, a2, a3 pointer, f12), igPsx2VertexStream 0x58 (a1 a record
   pointer), igTextureAttr 0x90 (a1 a name, result tested; unblocks igTextureInfo::vfunc58).
   Also igVertexArray2Helper 0xA4's `int arg` is probably `igVec4f*` (func_001DCC60 unpacks).
2. Then their bodies; then onward smallest first (func_001B3F80, func_001C5980, vfunc2AC,
   vfuncB8 of igPsx2VisualContext, func_001A19B0).
3. alchemy_1027D0 rows: `igGeometryAttr1_5::vfunc8C`/`vfunc90`, `vfuncA0`,
   `igTextureAttr::vfunc8C` (`_bColor` is `unsigned int`; try reading it through a getter or
   in another argument position). One try each; not tried yet.

What worked (rename13: 7 of 7 tried exact)
- Plain C from the asm shape. List element stores with bounds checks are `igTDataList::set`
  on `(igXList*)ref._ptr` (a plain cast of an `igRef` does not compile).
- A list pointer the target keeps in a saved register across a call: a local read before it.
- Two copy loops in one function wanting opposite registers: declare `i` before `dst` in one.
- Meta-field offsets: `(T*)((char*)obj + igMatrixObject_k_m->_offset)`. Split float
  constants: `extern const float D_004373E0[4]` indexed, as alchemy_1027D0 has it.
- The full build compiles guarded (NON_MATCHING) functions as asm: a C function calling one
  of them needs its own prototype (func_001A40D0 in igPsx2ImageConvert::vfunc54); try.sh
  does not catch this, the gates do.

Skip
- igCapabilityManager::vfunc58 (row: `.data` tables copied to the stack); func_00114110;
  igRef/igStringRef destructor copies (func_00116670..); func_00103A30; igVec*MetaField
  vfuncDC; vtable-writing ctors/dtors and instantiateVtable; func_001B0420; igVec `__as__`;
  func_001DB710/func_001DB7E0; func_001ADB90..func_001ADDC0.

Rows to read: hard-functions.md `igCapabilityManager::vfunc58`, `igGeometryAttr1_5::vfunc8C`,
`vfuncA0`, `igTextureAttr::vfunc8C`; matching-log "## rename13".
