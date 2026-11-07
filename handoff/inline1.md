# inline1 / ivt1 / ivt2 / deadcopy1 hand-off (writing `instantiateVtable` bodies)

Settings are fixed (inline2): `-inline level=8,bottomup` plus `config/alchemy_prefix.h`. Never add pragmas.
Standard form: `T* object = new (NULL) T; void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset); delete object; return vtable;`
Scripts in `build/deadcopy1/`: `conv.py UNIT CLASS... rm=func_X`, `syms.py NAME=ADDR`, `b.sh` (full build, OK line),
`mapcmp.py` (first symbol whose map address differs), `jmap.py UNIT FUNC...` (our jal targets vs the original's: names copies),
`bdiff.py` (first differing words of the image).

## Copies (deadcopy1 tool change)
- Original first user of the copy is in C: name the copy (`syms.py`), drop its INCLUDE_ASM (`rm=`), `touch config/symbol_addrs.txt`.
- First user still asm, or the copy sits in another unit: name it and keep its INCLUDE_ASM under the new name (a template
  name keeps the `func_` file name). `tools/cc.py` drops MWCC's duplicate weak copy and checks its bytes against the image.
- Callees come out first (ivt2): a copy's own copies go before it.

## Done in alchemy_1DDC30
All 58 but the 23 below: ivt1, ivt2 and deadcopy1 (26 bodies, logs "## deadcopy1").
Still asm (inline1): 15 template-base bodies (12 pools, igTransformStack, igAttrStack, igTraversalFunctionList),
igSorter, igCommonTraversal, igCompiledGraph, igMorphInstance, igPlanarShadowShader, igPsx2EnvironmentMapShader,
igFrustCullTraversal, igCompileTraversal. Lane alch32 owns the unit's other functions.

## Open targets
1. 238790 (7, all). 1027D0 (4): igBlendFunctionAttr igGeometryAttr1_5 igMaterialAttr igTextureAttr.
   1911B0 (7): igExternalImageEntry igFileImagePng igParticleArray igPsx2Image igPsx2ParticleArray igPsx2VertexArray2
   igVertexArray2 (*Ext classes need the igContextExtInfoList include).
   1169E0 (21): __internalObjectList igDriverDatabase igEventTracker igExternalDirEntry igExternalIndexedEntry
   igExternalInfoEntry igLocationTable igMediaFile igMemoryFile igMemoryPoolInfo igMemoryRefArrayMetaField
   igMemoryRefMetaField igObjectDirEntry igObjectRefArrayMetaField igPluginHelper igPsx2File igRawRefArrayMetaField
   igResource igStandardQueue igStringArrayMetaField igSymbolTable.
2. Per batch: add bodies, compile the unit, `jmap.py` to name each `func_` copy, check each copy's first caller by address
   (`grep -rl "func_X" asm/nonmatchings/...`), then a full build.
3. Gate proposals pending: `handoff/deadcopy1-gate-proposals.txt` (two game_31DE60 entries refreshed by the naming).

## Rows to read
matching-log "## deadcopy1", "## ivt2", "## ivt1"; hard-functions twins1 rows (template bases).
