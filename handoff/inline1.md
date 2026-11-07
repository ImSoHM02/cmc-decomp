# inline1 / inline2 hand-off (writing `instantiateVtable` bodies)

The settings are in (lane inline2): every 3.0b52 Alchemy unit builds with `-inline level=8,bottomup`
and `-prefix config/alchemy_prefix.h` (`#pragma inline_max_size(240)`; window 232 to 245). Nothing
to add per unit or per function: never put the pragma in a unit or a header.

## Standard form (exact with jal targets masked; name the callees for full matches)
    void* igCamera::instantiateVtable() {
        igCamera* object = new (NULL) igCamera;
        void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
        delete object;
        return vtable;
    }

## Bodies that match in this form (`build/inline2/ivtsweep.py UNIT off`, LIST=1 names them)
- alchemy_1DDC30 (35 + 2 destructor copies): igActor igActorInfo igAnimation igAnimationCombiner igAnimationDatabase igAppearance igAttrSet igAttrStackManager igBillboard igBlendMatrixSelect igBoundingBoxesMaker igCamera igCompressedTransformSequence1_5Data igGeometry igGroup igHashedUserInfo igIniShaderFactory igInterpretedShader igInterpretedShaderData igIntersectTraversal igLightSet igLightStateSet igModelViewMatrixBoneSelect igMorphBase igMultiTextureShader igOverrideAttrSet igSceneInfo igShader igShaderData igSimpleShader igTimeTransform1_5 igTransform igTransformRecorder igTransformSequence1_5 igTransientShaderData.
  Name the copies: `__dt__6igNodeFv = 0x1DF930`, `__dt__7igGroupFv = 0x1DFA50`
  (`igRef<igNodeList>` 0x1DF8B0 is named). They come out weak after igTransformRecorder's body.
- alchemy_1169E0 (21): __internalObjectList igDriverDatabase igEventTracker igExternalDirEntry
  igExternalIndexedEntry igExternalInfoEntry igLocationTable igMediaFile igMemoryFile
  igMemoryPoolInfo igMemoryRefArrayMetaField igMemoryRefMetaField igObjectDirEntry
  igObjectRefArrayMetaField igPluginHelper igPsx2File igRawRefArrayMetaField igResource
  igStandardQueue igStringArrayMetaField igSymbolTable.
- alchemy_1027D0 (4): igBlendFunctionAttr igGeometryAttr1_5 igMaterialAttr igTextureAttr.
- alchemy_1911B0 (7): igExternalImageEntry igFileImagePng igParticleArray igPsx2Image
  igPsx2ParticleArray igPsx2VertexArray2 igVertexArray2.
- alchemy_238790 (7, all). Name each new out-of-line copy from the original's address.

## Still missing
- 1DDC30 (23): 15 template bases (pools, igTransformStack, igAttrStack, igTraversalFunctionList),
  igSorter igCommonTraversal igCompiledGraph igMorphInstance igPlanarShadowShader
  igPsx2EnvironmentMapShader (the original inlines more), igFrustCullTraversal igCompileTraversal.
- 1169E0: igAliasMemoryPool igArenaMemoryPool igDirectory igIGBFile igMallocMemoryPool
  igStackMemoryPool. 1027D0: igTextureCubeAttr. 1911B0: igCustomStateCollection, igPsx2VertexArray1_1;
  its eight *Ext classes and igPsx2VisualContext don't compile in this form yet (igContext's
  `igRef<igContextExtInfoList>` destructor needs the list's header in the unit; untested after that).
