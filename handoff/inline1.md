# inline1 / inline2 / ivt1 / ivt2 hand-off (writing `instantiateVtable` bodies)

Settings are fixed (inline2): `-inline level=8,bottomup` plus `config/alchemy_prefix.h`. Never add pragmas.
Standard form: `T* object = new (NULL) T; void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset); delete object; return vtable;`
Scripts (ivt2, copied from ivt1): `build/ivt2/conv.py UNIT CLASS... rm=func_X`, `syms.py NAME=ADDR`, `b.sh` (full build, OK line),
`mapcmp.py` (first symbols whose map address differs from symbol_addrs: finds the diverging function in seconds).

## Done
- ivt1: igTransformRecorder + copies 1DF8B0, 1DF930, 1DFA50.
- ivt2: igTransientShaderData, igTransformSequence1_5, igTransform, igTimeTransform1_5, igSimpleShader, igShaderData,
  igShader, igSceneInfo; copies 1DE470/1DE4F0 (igRef copies ~igShaderData calls; callees first, so drop their INCLUDE_ASM
  too), `__dt__12igShaderDataFv` 1DE570, `__dt__19igTransformSequenceFv` 1DED80, `__dt__15igTimeTransformFv` 1E0710,
  `__dt__9igShader2Fv` 1E3E60.

## The blocker (cause of ivt1's failure)
A copy whose original first user stays asm (or sits elsewhere) keeps its INCLUDE_ASM; any C body that also calls it makes
MWCC emit a second weak copy after that body, an unnamed 0xC0 section, shifting everything after. Seen with igOverrideAttrSet
(calls `__dt__9igAttrSetFv` 1E7C60, first user igPlanarShadowShader = asm). Same for 1E3C80 `__dt__10igUserInfoFv` (sits
before igSimpleShader, far from its only asm caller igHashedUserInfo: probably emitted with igUserInfo's vtable) and
1ED220 (igIniShaderFactory asm). ivt1's GPREL16 overflow is most likely these duplicates (not bisected; confirm).
Renaming a kept copy: also rename its INCLUDE_ASM to the new name and `touch config/symbol_addrs.txt` to force a re-split.

## Open targets, in order
1. 1DDC30, bodies whose copies are all safe: igMultiTextureShader (+rm 1E9150 `__dt__8igShaderFv`), igModelViewMatrixBoneSelect,
   igLightStateSet, igLightSet (untested as a batch), igIntersectTraversal (+1EBC50), igInterpretedShaderData (+1EC8B0),
   igInterpretedShader (+1ECD20), igGroup, igCamera, igBillboard, igAttrStackManager, igAppearance, igAnimationDatabase,
   igAnimationCombiner (+1F8900), igAnimation, igActorInfo, igActor, igCompressedTransformSequence1_5Data, igBoundingBoxesMaker.
   Blocked until the first user is in C: users of 1E7C60 (igOverrideAttrSet igGeometry igBlendMatrixSelect igAttrSet; needs
   igPlanarShadowShader), igHashedUserInfo (1E3C80), igIniShaderFactory, igMorphBase (shared copies, ivt1 ruling).
2. 238790 (7, all). 1027D0 (4): igBlendFunctionAttr igGeometryAttr1_5 igMaterialAttr igTextureAttr.
   1911B0 (7): igExternalImageEntry igFileImagePng igParticleArray igPsx2Image igPsx2ParticleArray igPsx2VertexArray2
   igVertexArray2 (*Ext classes need the igContextExtInfoList include).
   1169E0 (21): __internalObjectList igDriverDatabase igEventTracker igExternalDirEntry igExternalIndexedEntry
   igExternalInfoEntry igLocationTable igMediaFile igMemoryFile igMemoryPoolInfo igMemoryRefArrayMetaField
   igMemoryRefMetaField igObjectDirEntry igObjectRefArrayMetaField igPluginHelper igPsx2File igRawRefArrayMetaField
   igResource igStandardQueue igStringArrayMetaField igSymbolTable.
3. Before each batch, grep the asm callers of every copy (`grep -rl "jal .*func_X" asm/nonmatchings/...`) and check
   each copy's first caller by address.

## Rows to read
matching-log "## ivt2", "## ivt1"; hard-functions "alchemy_1DDC30 | 32 instantiateVtable bodies".
