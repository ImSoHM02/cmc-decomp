# inline1 / inline2 / ivt1 hand-off (writing `instantiateVtable` bodies)

Settings are fixed (inline2): `-inline level=8,bottomup` plus `config/alchemy_prefix.h`. Never add pragmas.

## Standard form
    void* igCamera::instantiateVtable() {
        igCamera* object = new (NULL) igCamera;
        void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
        delete object;
        return vtable;
    }

## Done (ivt1)
- 1DDC30: igTransformRecorder plus its copies `igRef<igNodeList>` 0x1DF8B0, `__dt__6igNodeFv` 0x1DF930,
  `__dt__7igGroupFv` 0x1DFA50, all linked from C (byte-identical).

## How copies link
Remove the copy's INCLUDE_ASM and name its address with the mangled name in `config/symbol_addrs.txt`; MWCC's
weak copy lands after its first C user. Works only when the original's first user of that copy is in C.

## Open targets, in order
1. 1DDC30 (34 left): igActor igActorInfo igAnimation igAnimationCombiner igAnimationDatabase igAppearance igAttrSet
   igAttrStackManager igBillboard igBlendMatrixSelect igBoundingBoxesMaker igCamera
   igCompressedTransformSequence1_5Data igGeometry igGroup igHashedUserInfo igInterpretedShader
   igInterpretedShaderData igIntersectTraversal igLightSet igLightStateSet igModelViewMatrixBoneSelect
   igMultiTextureShader igOverrideAttrSet igSceneInfo igShader igShaderData igSimpleShader igTimeTransform1_5
   igTransform igTransformSequence1_5 igTransientShaderData; igMorphBase, igIniShaderFactory need a ruling.
   Copy map (from `build/ivt1/jmap2.py`, all unique): `__dt__10igUserInfoFv` 1E3C80, `__dt__11igTraversalFv` 1EBC50,
   `__dt__12igShaderDataFv` 1DE570, `__dt__14igSimpleShaderFv` 1ECD20, `__dt__15igShaderFactoryFv` 1ED220,
   `__dt__15igTimeTransformFv` 1E0710, `__dt__17igAnimationSystemFv` 1F8900, `__dt__19igTransformSequenceFv` 1DED80,
   `__dt__21igTransientShaderDataFv` 1EC8B0, `__dt__8igShaderFv` 1E9150, `__dt__9igAttrSetFv` 1E7C60,
   `__dt__9igShader2Fv` 1E3E60.
   Do NOT add all at once: the full build overflowed GPREL16 and lost `__dt__15igShaderFactoryFv` (first user
   igIniShaderFactory stays asm, so keep 1ED220's INCLUDE_ASM and name it only). Add a few bodies at a time, in
   address order, full build after each batch.
2. 238790 (7), 1027D0 (4), 1911B0 (7; *Ext classes need the igContextExtInfoList include), 1169E0 (21): lists in
   git history of this file (inline2 version). Untouched.
3. Run `tools/unguard_loop.sh UNIT build/LANE/report.json` after each unit.

## Rows to read
`docs/hard-functions.md` "alchemy_1DDC30 | 32 instantiateVtable bodies" (ivt1); matching-log "## ivt1".
Scripts: `build/ivt1/conv.py`, `syms.py`, `jmap2.py`, `fd.sh` (copy them; build/ is not committed).
