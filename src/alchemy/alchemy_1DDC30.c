#include "common.h"
/* tools/alchemy_twins.py: begin */
#include "alchemy/igArkCore.h"
#include "alchemy/igIntMetaField.h" /* hand: alch17 */
#include "alchemy/igAABox.h"
#include "alchemy/igActor.h"
#include "alchemy/igActorInfo.h"
#include "alchemy/igActorList.h"
#include "alchemy/igAnimation.h"
#include "alchemy/igAnimationBinding.h"
#include "alchemy/igAnimationBindingList.h"
#include "alchemy/igAnimationCombiner.h"
#include "alchemy/igAnimationCombinerBoneInfo.h"
#include "alchemy/igAnimationCombinerBoneInfoList.h"
#include "alchemy/igAnimationCombinerBoneInfoListList.h"
#include "alchemy/igAnimationCombinerBoneInfoPool.h"
#include "alchemy/igAnimationCombinerList.h"
#include "alchemy/igAnimationDatabase.h"
#include "alchemy/igAnimationHierarchy.h"
#include "alchemy/igAnimationList.h"
#include "alchemy/igAnimationModifier.h"
#include "alchemy/igAnimationModifierList.h"
#include "alchemy/igAnimationState.h"
#include "alchemy/igAnimationStateList.h"
#include "alchemy/igAnimationStatePool.h"
#include "alchemy/igAnimationSystem.h"
#include "alchemy/igAnimationTrack.h"
#include "alchemy/igAnimationTrackList.h"
#include "alchemy/igAnimationTransitionDefinition.h"
#include "alchemy/igAnimationTransitionDefinitionList.h"
#include "alchemy/igAnimationTransitionParams.h"
#include "alchemy/igAnimationTransitionPoint.h"
#include "alchemy/igAnimationTransitionPointList.h"
#include "alchemy/igAppearance.h"
#include "alchemy/igAppearanceList.h"
#include "alchemy/igAttr.h"
#include "alchemy/igAttrDefaultManager.h"
#include "alchemy/igAttrList.h"
#include "alchemy/igAttrListList.h"
#include "alchemy/igAttrSet.h"
#include "alchemy/igAttrStack.h"
#include "alchemy/igAttrStackList.h"
#include "alchemy/igAttrStackManager.h"
#include "alchemy/igBillboard.h"
#include "alchemy/igBitMask.h"
#include "alchemy/igBlendFunctionAttr.h"
#include "alchemy/igBlendListRecord.h"
#include "alchemy/igBlendListRecordList.h"
#include "alchemy/igBlendMatricesAttr.h"
#include "alchemy/igBlendMatricesAttrPool.h"
#include "alchemy/igBlendMatrixPaletteAttr.h"
#include "alchemy/igBlendMatrixPaletteAttrList.h"
#include "alchemy/igBlendMatrixSelect.h"
#include "alchemy/igBlendStateAttr.h"
#include "alchemy/igBoundingBoxesMaker.h"
#include "alchemy/igCapabilityManager.h"
#include "alchemy/igClippingStateAttr.h"
#include "alchemy/igColorAttr.h"
#include "alchemy/igCommonTraversal.h"
#include "alchemy/igCompileTraversal.h"
#include "alchemy/igCompiledGraph.h"
#include "alchemy/igCompiledTransform.h"
#include "alchemy/igCompiledTransformList.h"
#include "alchemy/igCompressedTransformSequence1_5Data.h"
#include "alchemy/igCullFaceAttr.h"
#include "alchemy/igDataList.h"
#include "alchemy/igDataPumpInfo.h"
#include "alchemy/igDataPumpManager.h"
#include "alchemy/igDepthWriteStateAttr.h"
#include "alchemy/igDisplayListAttr.h"
#include "alchemy/igDoubleList.h"
#include "alchemy/igEnvironmentMapShader2.h"
#include "alchemy/igEnvironmentMapShader2List.h"
#include "alchemy/igFloatList.h"
#include "alchemy/igFrustCullTraversal.h"
#include "alchemy/igGeometry.h"
#include "alchemy/igGeometryList.h"
#include "alchemy/igGraphPath.h"
#include "alchemy/igGraphPathList.h"
#include "alchemy/igHashedUserInfo.h"
#include "alchemy/igIndexArray.h"
#include "alchemy/igInfo.h"
#include "alchemy/igIniShaderFactory.h"
#include "alchemy/igIntList.h"
#include "alchemy/igIntListList.h"
#include "alchemy/igInterpretedShader.h"
#include "alchemy/igInterpretedShaderData.h"
#include "alchemy/igInterpretedShaderProcessor.h"
#include "alchemy/igIntersectTraversal.h"
#include "alchemy/igLightList.h"
#include "alchemy/igLightStateAttr.h"
#include "alchemy/igLightStateAttrPool.h"
#include "alchemy/igLongList.h"
#include "alchemy/igLongStack.h"
#include "alchemy/igMatrix44fList.h"
#include "alchemy/igMatrixObject.h"
#include "alchemy/igMatrixObjectPool.h"
#include "alchemy/igMatrixOptStateAttr.h"
#include "alchemy/igMatrixStack.h"
#include "alchemy/igMetaObjectList.h"
#include "alchemy/igModelViewMatrixAttr.h"
#include "alchemy/igModelViewMatrixAttrList.h"
#include "alchemy/igModelViewMatrixAttrPool.h"
#include "alchemy/igModelViewMatrixBoneSelect.h"
#include "alchemy/igModelViewMatrixBoneSelectList.h"
#include "alchemy/igMorphBase.h"
#include "alchemy/igMorphInstance.h"
#include "alchemy/igMorphSequence.h"
#include "alchemy/igMorphSequenceData.h"
#include "alchemy/igMorphSequenceDataList.h"
#include "alchemy/igMultiPassStateAttr.h"
#include "alchemy/igMultiTextureShader.h"
#include "alchemy/igNamedObject.h"
#include "alchemy/igNamedObjectList.h"
#include "alchemy/igNode.h"
#include "alchemy/igNodeList.h"
#include "alchemy/igNodeListList.h"
#include "alchemy/igNonRefCountedAttrList.h"
#include "alchemy/igNonRefCountedAttrStackManagerList.h"
#include "alchemy/igNonRefCountedMatrixObjectList.h"
#include "alchemy/igNonRefCountedNodeList.h"
#include "alchemy/igNonRefCountedObjectList.h"
#include "alchemy/igNonRefCountedObjectStack.h"
#include "alchemy/igNonRefCountedTransformList.h"
#include "alchemy/igNormalizeNormalsStateAttr.h"
#include "alchemy/igObject.h"
#include "alchemy/igObjectPool.h"
#include "alchemy/igObjectStringMap.h"
#include "alchemy/igOverrideAttrSet.h"
#include "alchemy/igPlanarShadowShader.h"
#include "alchemy/igPrimLengthArray.h"
#include "alchemy/igProbe.h"
#include "alchemy/igProjectionMatrixAttr.h"
#include "alchemy/igProjectionMatrixAttrPool.h"
#include "alchemy/igProperty.h"
#include "alchemy/igPropertyKey.h"
#include "alchemy/igPropertyList.h"
#include "alchemy/igPropertyValue.h"
#include "alchemy/igPsx2EnvironmentMapShader.h"
#include "alchemy/igQuaternionfList.h"
#include "alchemy/igRay.h"
#include "alchemy/igRayList.h"
#include "alchemy/igRegistry.h"
#include "alchemy/igRenderPackage.h"
#include "alchemy/igRenderPackageList.h"
#include "alchemy/igRenderPackagePool.h"
#include "alchemy/igShader.h"
#include "alchemy/igShader2.h"
#include "alchemy/igShaderData.h"
#include "alchemy/igShaderFactory.h"
#include "alchemy/igShaderFactoryList.h"
#include "alchemy/igShaderInfo.h"
#include "alchemy/igShaderProcessor.h"
#include "alchemy/igSimpleShader.h"
#include "alchemy/igSkeleton.h"
#include "alchemy/igSkeletonBoneInfo.h"
#include "alchemy/igSkeletonBoneInfoList.h"
#include "alchemy/igSkeletonList.h"
#include "alchemy/igSkin.h"
#include "alchemy/igSkinList.h"
#include "alchemy/igSorter.h"
#include "alchemy/igStencilStateAttr.h"
#include "alchemy/igStringKey.h"
#include "alchemy/igStringObj.h"
#include "alchemy/igStringObjList.h"
#include "alchemy/igStringValue.h"
#include "alchemy/igTexGenMatrixAttr.h"
#include "alchemy/igTextureAttr.h"
#include "alchemy/igTextureBindAttr.h"
#include "alchemy/igTextureCoordSourceAttr.h"
#include "alchemy/igTextureCubeAttr.h"
#include "alchemy/igTextureFunctionAttr.h"
#include "alchemy/igTextureMatrixAttr.h"
#include "alchemy/igTextureMatrixAttrPool.h"
#include "alchemy/igTimeAttr.h"
#include "alchemy/igTimeAttrPool.h"
#include "alchemy/igTimeTransform.h"
#include "alchemy/igTimeTransform1_5.h"
#include "alchemy/igTransform.h"
#include "alchemy/igTransformRecorder.h"
#include "alchemy/igTransformSequence.h"
#include "alchemy/igTransformSequence1_5.h"
#include "alchemy/igTransformSource.h"
#include "alchemy/igTransformStack.h"
#include "alchemy/igTransientShaderData.h"
#include "alchemy/igTraversal.h"
#include "alchemy/igTraversalFunctionList.h"
#include "alchemy/igUnsignedCharList.h"
#include "alchemy/igUnsignedIntList.h"
#include "alchemy/igUnsignedShortList.h"
#include "alchemy/igUserInfo.h"
#include "alchemy/igVec3fList.h"
#include "alchemy/igVec3fListList.h"
#include "alchemy/igVertexArray.h"
#include "alchemy/igVertexArrayHelper.h"
#include "alchemy/igVertexBlendMatrixAttr.h"
#include "alchemy/igVertexBlendMatrixAttrPool.h"
#include "alchemy/igVertexBlendMatrixListAttr.h"
#include "alchemy/igVertexBlendMatrixListAttrPool.h"
#include "alchemy/igVisualAttribute.h"
#include "alchemy/igVolume.h"
#include "alchemy/igVolumeList.h"

/* Functions another file names by address, and the module-init function. */
extern "C" igMetaObject* func_00103700();
extern "C" igMetaObject* func_00107F30();
extern "C" igObjectRef func_0011F6F0();
extern "C" igObjectRef func_0015F280();
extern "C" void func_00191EC0();
extern "C" void func_001DDC30();
extern "C" void func_001DE380();
extern "C" void func_001DF3F0();
extern "C" void func_001E48D0();
extern "C" igMetaObject* func_001E9670();
extern "C" void func_001EC180();
extern "C" igObjectRef func_001EE610();
extern "C" void func_001EFED0();
extern "C" void func_001F2050();
extern "C" void func_001F36F0();
extern "C" void func_001F5080();
/* tools/alchemy_twins.py: end */
#include "alchemy/igGroup.h" /* hand: alch19 */
/* hand: alch22. Module functions of this unit named by address; signatures read from the code. */
extern "C" void func_00224A60(igObject* a, igObject* b);
extern "C" void func_0020FF70(igObject* a, igObject* b);
extern "C" igObject* func_00208A10(igObject* a, igObject* b);
extern "C" void func_00209080(igObject* a, igObject* b, igObject* c);
extern "C" igObject* func_0020C600(igObject* a, igObject* b);
extern "C" void func_0020CB10(igObject* a, igObject* b, igObject* c);
extern "C" void func_0020DC60(igCompiledGraph* graph);
extern "C" void func_00163AB0(void* map);
extern "C" void func_00161B00(void* list, igObject* item);
extern igObject* D_00473BF8;
extern "C" void func_00200570(igMetaObject* meta);
#include "alchemy/igLightAttr.h"
extern "C" bool func_00160B00(igObject* object, igMetaObject* meta);
extern "C" int strcmp(const char* a, const char* b);
extern "C" void func_00213D90(igNode* node, int flags, int on);
extern "C" void func_00201D50(igAttrStackManager* stack, igMatrixOptStateAttr* attr);
extern "C" void func_00201E30(igAttrStackManager* stack, igMatrixOptStateAttr* attr);
extern "C" void func_00201A90(igAttrStackManager* stack, igMatrixOptStateAttr* attr);
extern "C" void func_00201B60(igAttrStackManager* stack, igMatrixOptStateAttr* attr);
extern "C" void func_00204AB0(igNode* node, igCommonTraversal* traversal);
extern "C" void func_00205700(igNode* node, igCommonTraversal* traversal);
extern "C" void func_00223150(igNode* node, igCommonTraversal* traversal);
/* hand: alch22 end */
#include "alchemy/igMetaEnum.h" /* hand: alch16 */
#include "alchemy/igUnsignedCharMetaField.h" /* hand: alch16 */
#include "alchemy/igUnsignedCharArrayMetaField.h" /* hand: alch16 */
#include "alchemy/igRenderListAttr.h" /* hand: alch16 */
#include "alchemy/__internalObjectList.h" /* hand: alch16 */
#include "alchemy/igVisualContext.h" /* hand: alch16 */
#include "alchemy/igMetaObject.h" /* hand: alch16 */
#include "alchemy/igMetaField.h" /* hand: alch16 */
#include "alchemy/igMemoryRefMetaField.h" /* hand: alch16 */
#include "alchemy/igMemoryPool.h" /* hand: alch16 */
#include "alchemy/igEnumMetaField.h" /* hand: alch16 */
#include "alchemy/igDoubleMetaField.h" /* hand: alch16 */
#include "alchemy/igVec4fMetaField.h" /* hand: alch14 */
#include "alchemy/igVec3fMetaField.h" /* hand: alch14 */
#include "alchemy/igMatrix44fMetaField.h" /* hand: alch14 */
#include "alchemy/igLongMetaField.h" /* hand: alch14 */
#include "alchemy/igObjectRefMetaField.h" /* hand: alch14 */
#include "alchemy/igTimer.h" /* hand: alch9 */
#include "alchemy/igSceneInfo.h" /* hand: names2 */
#include "alchemy/igRenderListAttr.h" /* hand: names2 */
#include "alchemy/igCamera.h" /* hand: names2 */
#include "alchemy/igLightSet.h" /* hand: names2 */
#include "alchemy/igLightStateSet.h" /* hand: names2 */
#include "alchemy/igLightStateAttrList.h" /* hand: names2 */
#include "alchemy/igTextureList.h" /* hand: names2 */

/* hand: alch14. Module functions of this unit named by address; signatures read from the code. */
extern "C" void func_0015E090(void (*function)(igMetaObject*));
extern "C" igMemoryPool* func_001523F0();
extern "C" void func_0022E9B0();
extern "C" void func_001DE3B0();
extern "C" void func_0022EA10();
extern "C" void func_0022C600();
extern "C" igTransform* func_001E0130(igMemoryPool* pool);
extern "C" void func_00226F10();
extern "C" void func_001E48E0();
extern "C" void func_00226FE0();
extern "C" igNodeList* func_001E8A50(igMemoryPool* pool);
extern "C" void func_0021CED0();
extern "C" void func_001EC1B0();
extern "C" void func_0021CF00();
extern "C" void func_001EE8A0();
extern "C" void func_002138D0();
extern "C" void func_00212C20();
extern "C" void func_001EFF00();
extern "C" void func_00212C50();
extern "C" void func_0020BCD0();
extern "C" void func_001F2080();
extern "C" void func_0020BD00();
extern "C" igCommonTraversal* func_001F2690(igMemoryPool* pool);
extern "C" void func_002076C0();
extern "C" void func_001F3720();
extern "C" void func_00207720();
extern "C" void func_001F5090();
extern "C" void func_00200510();
extern "C" igAnimationModifier* func_001F7270(igMemoryPool* pool);
extern "C" void func_001F8ED0();
extern "C" void func_001FCAC0();
extern "C" void func_001F8EE0();
extern "C" void func_001FCB80();
extern "C" igAnimation* func_001F9710(igMemoryPool* pool);
extern "C" void func_00207360(igMetaObject* meta);
extern "C" void func_00207370(igTraversalFunctionList* list, igMetaObject* meta);
extern "C" void func_0020BCC0(igMetaObject* meta);
extern "C" void func_0020C020(igTraversalFunctionList* list, igMetaObject* meta);
extern "C" void func_00212C10(igMetaObject* meta);
extern "C" void func_00212D80(igTraversalFunctionList* list, igMetaObject* meta);
extern "C" void func_0021CE20(igMetaObject* meta);
extern "C" void func_0021CF50(igTraversalFunctionList* list, igMetaObject* meta);
extern "C" void func_0022E830(igMetaObject* meta);
extern "C" void func_0022E840(igTraversalFunctionList* list, igMetaObject* meta);
extern igTraversalFunctionList* D_00473CB0;
extern igTraversalFunctionList* D_00473CB8;
extern igTraversalFunctionList* D_00473D70;
extern igTraversalFunctionList* D_00473DA0;
extern igTraversalFunctionList* D_00473FF8;
extern "C" igMetaField* func_0011EDB0();
extern "C" igMetaField* func_0011AAF0();
extern "C" igMetaField* func_001252B0();
extern "C" igMetaField* func_0012FF10();
extern "C" igMetaField* func_00127010();
extern "C" igMetaField* func_00117A90();
extern "C" void func_0014CB20(igMetaField* field, int value);
extern "C" void func_0015E080(void (*function)());
extern "C" void func_001375E0(igMetaField* field, bool value);
extern "C" void func_0016A420(igMetaField* field, const char* value);
extern "C" void func_0016E2D0(igMetaField* field, unsigned short value);
extern "C" igMetaField* func_0011D500();
extern "C" void func_0014DDE0(igMetaField* field, long value);
extern "C" igMatrix44f func_00103A30(const igVec4f& row0, const igVec4f& row1, const igVec4f& row2, const igVec4f& row3);
extern "C" void func_001D5D70(igMetaField* field, const igMatrix44f& value);
extern "C" void func_001465F0(igMetaField* field, float value);
extern "C" void func_0013C700(igMetaField* field, double value);
extern igMetaField* D_00472648;
extern "C" igMetaField* func_00121250();
extern "C" void func_0013F9F0(igMetaField* field, int* value);
extern "C" igMetaEnum* func_001E4AD0();
extern "C" igMetaField* func_00128E30();
extern "C" igMetaEnum* func_00134EA0();
extern "C" void func_001D7E90(igMetaField* field, const igVec4f* value);
extern "C" igMetaField* func_00116CD0();
extern "C" igMetaEnum* func_001E96E0();
extern "C" igMetaEnum* func_001E9680();
extern "C" igMetaEnum* func_00191870();
extern "C" void func_001D7C70(igMetaField* field, const igVec3f* value);
extern "C" igMetaEnum* func_001F0B40();
extern "C" igMetaEnum* func_001F0AE0();
extern igMetaField* D_0046FCC8;
extern "C" igMetaEnum* func_001F6850();
extern "C" igMetaEnum* func_001F67F0();
extern "C" igMetaEnum* func_001F6790();
extern "C" igMetaField* func_001173B0();
extern igMetaField* D_004725C8;
extern "C" igMetaEnum* func_001F7210();
extern "C" void func_00163120(igMetaField* field, const char* value);
extern igMetaObject* D_0046F1D8;
extern "C" igMetaField* func_0015DB50(igMetaObject* meta, const char* name);
extern "C" igMetaField* func_00160A90(igMetaField* field, bool deep);
extern "C" void func_0015DAA0(igMetaObject* meta, int index, igMetaField* field);
extern "C" void func_0016DD70(igMetaField* field, unsigned char value);
extern "C" igMetaField* func_00118480();
extern "C" igMetaEnum* func_001F39F0();
extern igMetaField* D_004725A0;
extern "C" igMetaEnum* func_0015BF90(const char* name, const char** names, int* values, int count);
/* hand: alch14 end */

/* hand: alch9. Unnamed non-virtual routines of this unit, called on the object they take. */
extern "C" {
void func_001FECE0(igAnimationCombiner* combiner);
void func_00200290(igAttrStack* stack);
void func_002017F0(igAttrStackManager* manager);
void func_00222830(igNode* node, int flags);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001DDC30);

igVertexArrayHelper* igVertexArrayHelper::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVertexArrayHelper*)func_0015D620(_Meta, pool);
}

void* igVertexArrayHelper::instantiateVtable() {
    igVertexArrayHelper* object = new (NULL) igVertexArrayHelper;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igVertexArrayHelper::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVertexArrayHelper::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igVertexArrayHelper", 0x8, instantiateVtable, NULL, NULL,
                                     NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__19igVertexArrayHelperFv);
#endif

igMetaObject* igVertexArrayHelper::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void igUserInfo::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igUserInfo::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igPropertyList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(true, &_Meta, igGroup::arkRegister, igGroup::getStaticMeta, getClassMeta,
                                     "igUserInfo", 0x24, NULL, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__10igUserInfoFv);
#endif

igMetaObject* igUserInfo::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igGroup::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igUserInfo_k_propertyList;

void igUserInfo::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_propertyList"};
    static igMetaField** slots[] = {&igUserInfo_k_propertyList};
    static int offsets[] = {0x20};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igPropertyList::_Meta) {
        igPropertyList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igPropertyList::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__10igUserInfoFv);
#endif

igTraversal* igTraversal::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTraversal*)func_0015D620(_Meta, pool);
}

void* igTraversal::instantiateVtable() {
    igTraversal* object = new (NULL) igTraversal;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igTraversal::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igTraversal::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igTraversalFunctionList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igTraversal", 0x20, instantiateVtable, NULL,
                                     arkRegisterFields, func_001DE380, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__11igTraversalFv);
#endif

igMetaObject* igTraversal::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igTraversal_k_nodeSelectProcEnabled;
igMetaField* igTraversal_k_nodeSelectProc;
igMetaField* igTraversal_k_timeLong;
igMetaField* igTraversal_k_userTimeState;
igMetaField* igTraversal_k_travProcs;

void igTraversal::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10, func_0011D500, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, func_0012FF10, func_0011EDB0};
    static const char* names[] = {"_nodeSelectProcEnabled", "_nodeSelectProc", "_timeLong", "_userTimeState", "_travProcs"};
    static igMetaField** slots[] = {&igTraversal_k_nodeSelectProcEnabled, &igTraversal_k_nodeSelectProc, &igTraversal_k_timeLong, &igTraversal_k_userTimeState, &igTraversal_k_travProcs};
    static int offsets[] = {0x8, 0xC, 0x10, 0x18, 0x1C};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 5);
    func_0014DDE0(func_0015DB30(meta, first + 2), -1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 4);
    if (!igTraversalFunctionList::_Meta) {
        igTraversalFunctionList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igTraversalFunctionList::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
    func_0015E080(func_001DE3B0);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__11igTraversalFv);
#endif

void func_001DE380() {
    func_0022E9B0();
    func_0015E090(func_0022E830);
}

void func_001DE3B0() {
    func_0022EA10();
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__21igTransientShaderDataFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001DE470);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001DE4F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001DE570);

void igTransientShaderData::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igTransientShaderData::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAttrListList::registerClass, igDataPumpInfo::registerClass, igNodeListList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igShaderData::arkRegister,
                                     igShaderData::getStaticMeta, getClassMeta,
                                     "igTransientShaderData", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__21igTransientShaderDataFv);
#endif

igMetaObject* igTransientShaderData::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igShaderData::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* D_00472808;
igMetaField* D_00472810;
igMetaField* D_00472818;
igMetaField* D_00472820;
void igTransientShaderData::arkRegisterFields() {
    igMetaObject* meta = _Meta;

    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB50(meta, "_attrPushLists");
    int index = meta->_metaFields->indexOf(field);
    field = (igObjectRefMetaField*)func_00160A90(field, true);
    if (!igAttrListList::_Meta) {
        igAttrListList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAttrListList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    field->_externalEnumStorage = &D_00472808;
    func_0015DAA0(meta, index, field);
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB50(meta, "_attrPopLists");
    int index = meta->_metaFields->indexOf(field);
    field = (igObjectRefMetaField*)func_00160A90(field, true);
    if (!igAttrListList::_Meta) {
        igAttrListList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAttrListList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    field->_externalEnumStorage = &D_00472810;
    func_0015DAA0(meta, index, field);
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB50(meta, "_dataPumps");
    int index = meta->_metaFields->indexOf(field);
    field = (igObjectRefMetaField*)func_00160A90(field, true);
    if (!igDataPumpInfo::_Meta) {
        igDataPumpInfo::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igDataPumpInfo::_Meta;
    func_00163120(field, NULL);
    field->_persistent = false;
    field->_externalEnumStorage = &D_00472818;
    func_0015DAA0(meta, index, field);
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB50(meta, "_childLists");
    int index = meta->_metaFields->indexOf(field);
    field = (igObjectRefMetaField*)func_00160A90(field, true);
    if (!igNodeListList::_Meta) {
        igNodeListList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNodeListList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    field->_externalEnumStorage = &D_00472820;
    func_0015DAA0(meta, index, field);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__21igTransientShaderDataFv);
#endif

void igTransformSource::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igTransformSource::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igTransformSource", 0x8, NULL, NULL, NULL, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__17igTransformSourceFv);
#endif

igMetaObject* igTransformSource::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__22igTransformSequence1_5Fv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001DED80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001DEEE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001DEF60);

void igTransformSequence1_5::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igTransformSequence1_5::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igLongList::registerClass, igVec3fList::registerClass, igCompressedTransformSequence1_5Data::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igTransformSequence::arkRegister,
                                     igTransformSequence::getStaticMeta, getClassMeta,
                                     "igTransformSequence1_5", 0x68, instantiateVtable, NULL,
                                     arkRegisterFields, func_001DF3F0, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__22igTransformSequence1_5Fv);
#endif

igMetaObject* igTransformSequence1_5::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igTransformSequence::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igTransformSequence1_5_k_timeListLong;
igMetaField* igTransformSequence1_5_k_interpolationDataTranslation;
igMetaField* igTransformSequence1_5_k_interpolationDataRotation;
igMetaField* igTransformSequence1_5_k_interpolationDataScale;
igMetaField* igTransformSequence1_5_k_drivenChannels;
igMetaField* igTransformSequence1_5_k_interpolationMethod;
igMetaField* igTransformSequence1_5_k_keyframeTimeOffset;
igMetaField* igTransformSequence1_5_k_animationDuration;
igMetaField* igTransformSequence1_5_k_compressedDataObject;

igMetaField* D_00472840;
void igTransformSequence1_5::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, (igMetaFieldFactory)igUnsignedCharMetaField::instantiateFromPool, func_00118480, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, func_0011EDB0};
    static const char* names[] = {"_timeListLong", "_interpolationDataTranslation", "_interpolationDataRotation", "_interpolationDataScale", "_drivenChannels", "_interpolationMethod", "_keyframeTimeOffset", "_animationDuration", "_compressedDataObject"};
    static igMetaField** slots[] = {&igTransformSequence1_5_k_timeListLong, &igTransformSequence1_5_k_interpolationDataTranslation, &igTransformSequence1_5_k_interpolationDataRotation, &igTransformSequence1_5_k_interpolationDataScale, &igTransformSequence1_5_k_drivenChannels, &igTransformSequence1_5_k_interpolationMethod, &igTransformSequence1_5_k_keyframeTimeOffset, &igTransformSequence1_5_k_animationDuration, &igTransformSequence1_5_k_compressedDataObject};
    static int offsets[] = {0x38, 0x3C, 0x40, 0x44, 0x48, 0x49, 0x50, 0x58, 0x60};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 9);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igLongList::_Meta) {
        igLongList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igLongList::_Meta;
    field->_construct = true;
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB50(meta, "_timeList");
    int index = meta->_metaFields->indexOf(field);
    field = (igObjectRefMetaField*)func_00160A90(field, true);
    func_00163120(field, NULL);
    field->_construct = false;
    field->_externalEnumStorage = &D_00472840;
    func_0015DAA0(meta, index, field);
    }
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igVec3fList::_Meta) {
        igVec3fList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVec3fList::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igVec3fList::_Meta) {
        igVec3fList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVec3fList::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 3);
    if (!igVec3fList::_Meta) {
        igVec3fList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVec3fList::_Meta;
    func_0016DD70(func_0015DB30(meta, first + 4), 11);
    {
    igUnsignedCharArrayMetaField* arrayField = (igUnsignedCharArrayMetaField*)func_0015DB30(meta, first + 5);
    arrayField->_num = 3;
    }
    func_0014DDE0(func_0015DB30(meta, first + 7), -1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 8);
    if (!igCompressedTransformSequence1_5Data::_Meta) {
        igCompressedTransformSequence1_5Data::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igCompressedTransformSequence1_5Data::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__22igTransformSequence1_5Fv);
#endif

void func_001DF3F0() {
    func_0022C600();
}

void igTransformSequence::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igTransformSequence::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVec3fList::registerClass, igQuaternionfList::registerClass, igDoubleList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(true, &_Meta, igTransformSource::arkRegister,
                                     igTransformSource::getStaticMeta, getClassMeta,
                                     "igTransformSequence", 0x38, NULL, NULL, arkRegisterFields,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__19igTransformSequenceFv);
#endif

igMetaObject* igTransformSequence::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igTransformSource::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igTransformSequence_k_xlateList;
igMetaField* igTransformSequence_k_quatList;
igMetaField* igTransformSequence_k_scaleList;
igMetaField* igTransformSequence_k_timeList;
igMetaField* igTransformSequence_k_startTime;
igMetaField* igTransformSequence_k_uniformTimeEnabled;
igMetaField* igTransformSequence_k_playMode;
igMetaField* igTransformSequence_k_lastTime;
igMetaField* igTransformSequence_k_centerOfRotation;

void igTransformSequence::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, (igMetaFieldFactory)igDoubleMetaField::instantiateFromPool, func_0012FF10, func_00128E30, func_001252B0, (igMetaFieldFactory)igVec3fMetaField::instantiateFromPool};
    static const char* names[] = {"_xlateList", "_quatList", "_scaleList", "_timeList", "_startTime", "_uniformTimeEnabled", "_playMode", "_lastTime", "_centerOfRotation"};
    static igMetaField** slots[] = {&igTransformSequence_k_xlateList, &igTransformSequence_k_quatList, &igTransformSequence_k_scaleList, &igTransformSequence_k_timeList, &igTransformSequence_k_startTime, &igTransformSequence_k_uniformTimeEnabled, &igTransformSequence_k_playMode, &igTransformSequence_k_lastTime, &igTransformSequence_k_centerOfRotation};
    static int offsets[] = {0x8, 0xC, 0x10, 0x14, 0x18, 0x20, 0x24, 0x28, 0x2C};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 9);
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igVec3fList::_Meta) {
        igVec3fList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVec3fList::_Meta;
    field->_construct = true;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igQuaternionfList::_Meta) {
        igQuaternionfList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igQuaternionfList::_Meta;
    field->_construct = true;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igVec3fList::_Meta) {
        igVec3fList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVec3fList::_Meta;
    field->_construct = true;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 3);
    if (!igDoubleList::_Meta) {
        igDoubleList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igDoubleList::_Meta;
    field->_construct = true;
    func_0013C700(func_0015DB30(meta, first + 4), -1.0);
    }
    {
    igEnumMetaField* enumField = (igEnumMetaField*)func_0015DB30(meta, first + 6);
    static int defaultValue1 = 0;
    func_0013F9F0(enumField, &defaultValue1);
    enumField->_getMetaEnumFunction = func_00134EA0;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 7);
    func_0014CB20(baseField, 1);
    baseField->_persistent = false;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 8);
    igVec3f defaultValue2;
    defaultValue2.x = 0.0f;
    defaultValue2.y = 0.0f;
    defaultValue2.z = 0.0f;
    func_001D7C70(baseField, &defaultValue2);
    }
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igTransformSequence1_5::getClassMeta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__19igTransformSequenceFv);
#endif

igTransformRecorder* igTransformRecorder::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTransformRecorder*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__19igTransformRecorderFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001DF8B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001DF930);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001DFA50);

void igTransformRecorder::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igTransformRecorder::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igGroup::arkRegister, igGroup::getStaticMeta, getClassMeta,
                                     "igTransformRecorder", 0xA0, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__19igTransformRecorderFv);
#endif

igMetaObject* igTransformRecorder::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igTransformRecorder_k_m;
igMetaField* igTransformRecorder_k_mvm;

void igTransformRecorder::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool, (igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool};
    static const char* names[] = {"_m", "_mvm"};
    static igMetaField** slots[] = {&igTransformRecorder_k_m, &igTransformRecorder_k_mvm};
    static int offsets[] = {0x20, 0x60};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 2);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__19igTransformRecorderFv);
#endif

void* igNonRefCountedTransformList::instantiateVtable() {
    igNonRefCountedTransformList* object = new (NULL) igNonRefCountedTransformList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igNonRefCountedTransformList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igNonRefCountedTransformList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igTransform::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igNonRefCountedObjectList::arkRegister,
                                     igNonRefCountedObjectList::getStaticMeta, getClassMeta,
                                     "igNonRefCountedTransformList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__28igNonRefCountedTransformListFv);
#endif

igMetaObject* igNonRefCountedTransformList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__16igTransformStackFv);

void igTransformStack::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igTransformStack::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igTransform::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igNonRefCountedObjectStack::arkRegister,
                                     igNonRefCountedObjectStack::getStaticMeta, getClassMeta,
                                     "igTransformStack", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__16igTransformStackFv);
#endif

igMetaObject* igTransformStack::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igTransform* func_001E0130(igMemoryPool* pool) {
    igTransform::registerClass();
    return (igTransform*)func_0015D620(igTransform::_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__11igTransformFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E0260);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E02E0);

void igTransform::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igTransform::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVisualAttribute::registerClass, igTransformSource::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igGroup::arkRegister, igGroup::getStaticMeta, getClassMeta,
                                     "igTransform", 0x6C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__11igTransformFv);
#endif

igMetaObject* igTransform::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igTransform_k_m;
igMetaField* igTransform_k_target;
igMetaField* igTransform_k_mvm;
igMetaField* igTransform_k_transformInput;

void igTransform::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool, func_001252B0, func_0011EDB0, func_0011EDB0};
    static const char* names[] = {"_m", "_target", "_mvm", "_transformInput"};
    static igMetaField** slots[] = {&igTransform_k_m, &igTransform_k_target, &igTransform_k_mvm, &igTransform_k_transformInput};
    static int offsets[] = {0x20, 0x60, 0x64, 0x68};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igMetaField* baseField;
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 4);
    baseField = func_0015DB30(meta, first);
    {
    {
    func_001D5D70(baseField, func_00103A30(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f), igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    }
    func_0014CB20(func_0015DB30(meta, first + 1), 0);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igVisualAttribute::_Meta) {
        igVisualAttribute::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVisualAttribute::_Meta;
    field->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 3);
    if (!igTransformSource::_Meta) {
        igTransformSource::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igTransformSource::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__11igTransformFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__18igTimeTransform1_5Fv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E0710);

void igTimeTransform1_5::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igTimeTransform1_5::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igTimeTransform::arkRegister,
                                     igTimeTransform::getStaticMeta, getClassMeta,
                                     "igTimeTransform1_5", 0x40, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__18igTimeTransform1_5Fv);
#endif

igMetaObject* igTimeTransform1_5::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igTimeTransform::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igTimeTransform1_5_k_scaleFloat;
igMetaField* igTimeTransform1_5_k_biasLong;

void igTimeTransform1_5::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00127010, (igMetaFieldFactory)igLongMetaField::instantiateFromPool};
    static const char* names[] = {"_scaleFloat", "_biasLong"};
    static igMetaField** slots[] = {&igTimeTransform1_5_k_scaleFloat, &igTimeTransform1_5_k_biasLong};
    static int offsets[] = {0x30, 0x38};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 2);
    func_001465F0(func_0015DB30(meta, first), 1.0f);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__18igTimeTransform1_5Fv);
#endif

igTimeTransform* igTimeTransform::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTimeTransform*)func_0015D620(_Meta, pool);
}

void igTimeTransform::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igTimeTransform::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(true, &_Meta, igGroup::arkRegister, igGroup::getStaticMeta, getClassMeta,
                                     "igTimeTransform", 0x30, NULL, NULL, arkRegisterFields, NULL,
                                     NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__15igTimeTransformFv);
#endif

igMetaObject* igTimeTransform::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igTimeTransform_k_scale;
igMetaField* igTimeTransform_k_bias;

void igTimeTransform::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)igDoubleMetaField::instantiateFromPool, (igMetaFieldFactory)igDoubleMetaField::instantiateFromPool};
    static const char* names[] = {"_scale", "_bias"};
    static igMetaField** slots[] = {&igTimeTransform_k_scale, &igTimeTransform_k_bias};
    static int offsets[] = {0x20, 0x28};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 2);
    func_0013C700(func_0015DB30(meta, first), 1.0);
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igTimeTransform1_5::getClassMeta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__15igTimeTransformFv);
#endif

igMetaObject* igShaderProcessor::getStaticMeta() {
    return _Meta;
}

void* igObjectPool::instantiateVtable() {
    igObjectPool* object = new (NULL) igObjectPool;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igObjectPool::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igObjectPool::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igObjectPool", 0x20, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__12igObjectPoolFv);
#endif

igMetaObject* igObjectPool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igObjectPool_k_freeIndex;
igMetaField* igObjectPool_k_capabilityIncrease;
igMetaField* igObjectPool_k_resetMode;

void igObjectPool::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0, func_001252B0, func_0012FF10};
    static const char* names[] = {"_freeIndex", "_capabilityIncrease", "_resetMode"};
    static igMetaField** slots[] = {&igObjectPool_k_freeIndex, &igObjectPool_k_capabilityIncrease, &igObjectPool_k_resetMode};
    static int offsets[] = {0x14, 0x18, 0x1C};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 3);
    func_0014CB20(func_0015DB30(meta, first + 1), 50);
    func_001375E0(func_0015DB30(meta, first + 2), true);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__12igObjectPoolFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E0E00);

void* igStringValue::instantiateVtable() {
    igStringValue* object = new (NULL) igStringValue;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igStringValue::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igStringValue::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igPropertyValue::arkRegister,
                                     igPropertyValue::getStaticMeta, getClassMeta, "igStringValue",
                                     0xC, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__13igStringValueFv);
#endif

igMetaObject* igStringValue::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igPropertyValue::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igStringValue_k_value;

void igStringValue::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011AAF0};
    static const char* names[] = {"_value"};
    static igMetaField** slots[] = {&igStringValue_k_value};
    static int offsets[] = {0x8};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__13igStringValueFv);
#endif

void* igStringKey::instantiateVtable() {
    igStringKey* object = new (NULL) igStringKey;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igStringKey::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igStringKey::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igPropertyKey::arkRegister,
                                     igPropertyKey::getStaticMeta, getClassMeta, "igStringKey",
                                     0xC, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__11igStringKeyFv);
#endif

igMetaObject* igStringKey::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igPropertyKey::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igStringKey_k_value;

void igStringKey::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011AAF0};
    static const char* names[] = {"_value"};
    static igMetaField** slots[] = {&igStringKey_k_value};
    static int offsets[] = {0x8};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__11igStringKeyFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__8igSorterFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E15F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E1670);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E16F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E1770);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E17F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E1870);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E18F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E1970);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E1980);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E1990);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E19A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E19B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E19C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E19D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E19E0);

void igSorter::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igSorter::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDisplayListAttr::registerClass, igRenderPackagePool::registerClass, igNonRefCountedAttrList::registerClass, igRenderPackageList::registerClass, igIntList::registerClass, igDepthWriteStateAttr::registerClass, igCullFaceAttr::registerClass, igRenderPackage::registerClass, igGeometry::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igSorter", 0x84, instantiateVtable, NULL, arkRegisterFields,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__8igSorterFv);
#endif

igMetaObject* igSorter::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igSorter_k_dlist;
igMetaField* igSorter_k_mode;
igMetaField* igSorter_k_renderPackagePool;
igMetaField* igSorter_k_tmpAttrs;
igMetaField* igSorter_k_transpPackages;
igMetaField* igSorter_k_opaquePackages;
igMetaField* igSorter_k_firstPackages;
igMetaField* igSorter_k_lightAttrs;
igMetaField* igSorter_k_firstAttrs;
igMetaField* igSorter_k_transpAttrs;
igMetaField* igSorter_k_opaqueAttrs;
igMetaField* igSorter_k_firstPackageIndices;
igMetaField* igSorter_k_transpPackageIndices;
igMetaField* igSorter_k_opaquePackageIndices;
igMetaField* igSorter_k_depthWriteDisable;
igMetaField* igSorter_k_cullFaceFront;
igMetaField* igSorter_k_cullFaceBack;
igMetaField* igSorter_k_transparencyDrawMode;
igMetaField* igSorter_k_emptyRenderPackage;
igMetaField* igSorter_k_emptyRenderPackageList;
igMetaField* igSorter_k_emptyRenderPackageIndices;
igMetaField* igSorter_k_lastEmptyRenderPackageAttrs;
igMetaField* igSorter_k_firstEmptyRenderPackageAttrs;
igMetaField* igSorter_k_emptyGeometry;
igMetaField* igSorter_k_curList;
igMetaField* igSorter_k_prevList;
igMetaField* igSorter_k_isCompoundPackageOpen;
igMetaField* igSorter_k_isCompoundPackageTransparent;
igMetaField* igSorter_k_isCompoundPackageFirst;
igMetaField* igSorter_k_compoundPackage;
igMetaField* igSorter_k_compoundPackageNestCount;
igMetaField* igSorter_k_cachedPackage;
igMetaField* igSorter_k_outputCreated;
igMetaField* igSorter_k_useZSort;
igMetaField* igSorter_k_forceNoSeparate;
igMetaField* igSorter_k_printOutputState;

void igSorter::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_001252B0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_001252B0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0012FF10, func_0012FF10, func_0012FF10, func_0011EDB0, func_001252B0, func_0011EDB0, func_0012FF10, func_0012FF10, func_0012FF10, func_0012FF10};
    static const char* names[] = {"_dlist", "_mode", "_renderPackagePool", "_tmpAttrs", "_transpPackages", "_opaquePackages", "_firstPackages", "_lightAttrs", "_firstAttrs", "_transpAttrs", "_opaqueAttrs", "_firstPackageIndices", "_transpPackageIndices", "_opaquePackageIndices", "_depthWriteDisable", "_cullFaceFront", "_cullFaceBack", "_transparencyDrawMode", "_emptyRenderPackage", "_emptyRenderPackageList", "_emptyRenderPackageIndices", "_lastEmptyRenderPackageAttrs", "_firstEmptyRenderPackageAttrs", "_emptyGeometry", "_curList", "_prevList", "_isCompoundPackageOpen", "_isCompoundPackageTransparent", "_isCompoundPackageFirst", "_compoundPackage", "_compoundPackageNestCount", "_cachedPackage", "_outputCreated", "_useZSort", "_forceNoSeparate", "_printOutputState"};
    static igMetaField** slots[] = {&igSorter_k_dlist, &igSorter_k_mode, &igSorter_k_renderPackagePool, &igSorter_k_tmpAttrs, &igSorter_k_transpPackages, &igSorter_k_opaquePackages, &igSorter_k_firstPackages, &igSorter_k_lightAttrs, &igSorter_k_firstAttrs, &igSorter_k_transpAttrs, &igSorter_k_opaqueAttrs, &igSorter_k_firstPackageIndices, &igSorter_k_transpPackageIndices, &igSorter_k_opaquePackageIndices, &igSorter_k_depthWriteDisable, &igSorter_k_cullFaceFront, &igSorter_k_cullFaceBack, &igSorter_k_transparencyDrawMode, &igSorter_k_emptyRenderPackage, &igSorter_k_emptyRenderPackageList, &igSorter_k_emptyRenderPackageIndices, &igSorter_k_lastEmptyRenderPackageAttrs, &igSorter_k_firstEmptyRenderPackageAttrs, &igSorter_k_emptyGeometry, &igSorter_k_curList, &igSorter_k_prevList, &igSorter_k_isCompoundPackageOpen, &igSorter_k_isCompoundPackageTransparent, &igSorter_k_isCompoundPackageFirst, &igSorter_k_compoundPackage, &igSorter_k_compoundPackageNestCount, &igSorter_k_cachedPackage, &igSorter_k_outputCreated, &igSorter_k_useZSort, &igSorter_k_forceNoSeparate, &igSorter_k_printOutputState};
    static int offsets[] = {0x8, 0xC, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38, 0x3C, 0x40, 0x44, 0x48, 0x4C, 0x50, 0x54, 0x58, 0x5C, 0x60, 0x64, 0x68, 0x6C, 0x70, 0x71, 0x72, 0x74, 0x78, 0x7C, 0x80, 0x81, 0x82, 0x83};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 36);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igDisplayListAttr::_Meta) {
        igDisplayListAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igDisplayListAttr::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igRenderPackagePool::_Meta) {
        igRenderPackagePool::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igRenderPackagePool::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 3);
    if (!igNonRefCountedAttrList::_Meta) {
        igNonRefCountedAttrList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNonRefCountedAttrList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 4);
    if (!igRenderPackageList::_Meta) {
        igRenderPackageList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igRenderPackageList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 5);
    if (!igRenderPackageList::_Meta) {
        igRenderPackageList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igRenderPackageList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 6);
    if (!igRenderPackageList::_Meta) {
        igRenderPackageList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igRenderPackageList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 7);
    if (!igDisplayListAttr::_Meta) {
        igDisplayListAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igDisplayListAttr::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 8);
    if (!igDisplayListAttr::_Meta) {
        igDisplayListAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igDisplayListAttr::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 9);
    if (!igDisplayListAttr::_Meta) {
        igDisplayListAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igDisplayListAttr::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 10);
    if (!igDisplayListAttr::_Meta) {
        igDisplayListAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igDisplayListAttr::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 11);
    if (!igIntList::_Meta) {
        igIntList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igIntList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 12);
    if (!igIntList::_Meta) {
        igIntList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igIntList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 13);
    if (!igIntList::_Meta) {
        igIntList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igIntList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 14);
    if (!igDepthWriteStateAttr::_Meta) {
        igDepthWriteStateAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igDepthWriteStateAttr::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 15);
    if (!igCullFaceAttr::_Meta) {
        igCullFaceAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igCullFaceAttr::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 16);
    if (!igCullFaceAttr::_Meta) {
        igCullFaceAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igCullFaceAttr::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 18);
    if (!igRenderPackage::_Meta) {
        igRenderPackage::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igRenderPackage::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 19);
    if (!igRenderPackageList::_Meta) {
        igRenderPackageList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igRenderPackageList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 20);
    if (!igIntList::_Meta) {
        igIntList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igIntList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 21);
    if (!igDisplayListAttr::_Meta) {
        igDisplayListAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igDisplayListAttr::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 22);
    if (!igDisplayListAttr::_Meta) {
        igDisplayListAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igDisplayListAttr::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 23);
    if (!igGeometry::_Meta) {
        igGeometry::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igGeometry::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 24);
    if (!igIntList::_Meta) {
        igIntList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igIntList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 25);
    if (!igIntList::_Meta) {
        igIntList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igIntList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 29);
    if (!igRenderPackage::_Meta) {
        igRenderPackage::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igRenderPackage::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 31);
    if (!igRenderPackage::_Meta) {
        igRenderPackage::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igRenderPackage::_Meta;
    field->_refCounted = false;
    func_0015DB30(meta, first + 35)->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__8igSorterFv);
#endif

void* igRenderPackageList::instantiateVtable() {
    igRenderPackageList* object = new (NULL) igRenderPackageList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igRenderPackageList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igRenderPackageList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igRenderPackage::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igNonRefCountedObjectList::arkRegister,
                                     igNonRefCountedObjectList::getStaticMeta, getClassMeta,
                                     "igRenderPackageList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__19igRenderPackageListFv);
#endif

igMetaObject* igRenderPackageList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__19igRenderPackagePoolFv);

void igRenderPackagePool::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igRenderPackagePool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igRenderPackage::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igObjectPool::arkRegister,
                                     igObjectPool::getStaticMeta, getClassMeta,
                                     "igRenderPackagePool", 0x20, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__19igRenderPackagePoolFv);
#endif

igMetaObject* igRenderPackagePool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igObjectPool::getStaticMeta() {
    return _Meta;
}

igRenderPackage* igRenderPackage::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igRenderPackage*)func_0015D620(_Meta, pool);
}

void* igRenderPackage::instantiateVtable() {
    igRenderPackage* object = new (NULL) igRenderPackage;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igRenderPackage::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igRenderPackage::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igNonRefCountedAttrList::registerClass, igRenderPackageList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igRenderPackage", 0x20, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__15igRenderPackageFv);
#endif

igMetaObject* igRenderPackage::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igRenderPackage_k_stateAttrs;
igMetaField* igRenderPackage_k_cachedStateAttrs;
igMetaField* igRenderPackage_k_geomAttrs;
igMetaField* igRenderPackage_k_sortingCache;
igMetaField* igRenderPackage_k_distance;
igMetaField* igRenderPackage_k_theMass;

void igRenderPackage::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011D500, func_00127010, func_0011EDB0};
    static const char* names[] = {"_stateAttrs", "_cachedStateAttrs", "_geomAttrs", "_sortingCache", "_distance", "_theMass"};
    static igMetaField** slots[] = {&igRenderPackage_k_stateAttrs, &igRenderPackage_k_cachedStateAttrs, &igRenderPackage_k_geomAttrs, &igRenderPackage_k_sortingCache, &igRenderPackage_k_distance, &igRenderPackage_k_theMass};
    static int offsets[] = {0x8, 0xC, 0x10, 0x14, 0x18, 0x1C};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 6);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igNonRefCountedAttrList::_Meta) {
        igNonRefCountedAttrList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNonRefCountedAttrList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igNonRefCountedAttrList::_Meta) {
        igNonRefCountedAttrList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNonRefCountedAttrList::_Meta;
    field->_refCounted = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igNonRefCountedAttrList::_Meta) {
        igNonRefCountedAttrList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNonRefCountedAttrList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 5);
    if (!igRenderPackageList::_Meta) {
        igRenderPackageList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igRenderPackageList::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__15igRenderPackageFv);
#endif

void* igSkinList::instantiateVtable() {
    igSkinList* object = new (NULL) igSkinList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igSkinList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igSkinList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igSkin::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igSkinList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__10igSkinListFv);
#endif

igMetaObject* igSkinList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igSkin* igSkin::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igSkin*)func_0015D620(_Meta, pool);
}

void* igSkin::instantiateVtable() {
    igSkin* object = new (NULL) igSkin;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igSkin::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igSkin::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igNode::registerClass, igAABox::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta, "igSkin", 0x14,
                                     instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__6igSkinFv);
#endif

igMetaObject* igSkin::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igSkin_k_skinnedGraph;
igMetaField* igSkin_k_bound;

void igSkin::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0};
    static const char* names[] = {"_skinnedGraph", "_bound"};
    static igMetaField** slots[] = {&igSkin_k_skinnedGraph, &igSkin_k_bound};
    static int offsets[] = {0xC, 0x10};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;
    igObjectRefMetaField* field2;

    func_0015DB70(meta, factories, 2);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igNode::_Meta) {
        igNode::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNode::_Meta;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igAABox::_Meta) {
        igAABox::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igAABox::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__6igSkinFv);
#endif

void* igSkeletonList::instantiateVtable() {
    igSkeletonList* object = new (NULL) igSkeletonList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igSkeletonList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igSkeletonList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igSkeleton::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igSkeletonList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__14igSkeletonListFv);
#endif

igMetaObject* igSkeletonList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igSkeleton::instantiateVtable() {
    igSkeleton* object = new (NULL) igSkeleton;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igSkeleton::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igSkeleton::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igSkeletonBoneInfoList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igAnimationHierarchy::arkRegister,
                                     igAnimationHierarchy::getStaticMeta, getClassMeta,
                                     "igSkeleton", 0x1C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__10igSkeletonFv);
#endif

igMetaObject* igSkeleton::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igAnimationHierarchy::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igSkeleton_k_boneInfoList;
igMetaField* igSkeleton_k_invJointArray;
igMetaField* igSkeleton_k_jointCount;

void igSkeleton::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_00121250, func_001252B0};
    static const char* names[] = {"_boneInfoList", "_invJointArray", "_jointCount"};
    static igMetaField** slots[] = {&igSkeleton_k_boneInfoList, &igSkeleton_k_invJointArray, &igSkeleton_k_jointCount};
    static int offsets[] = {0x10, 0x14, 0x18};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;
    igMemoryRefMetaField* memField;

    func_0015DB70(meta, factories, 3);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igSkeletonBoneInfoList::_Meta) {
        igSkeletonBoneInfoList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igSkeletonBoneInfoList::_Meta;
    field->_construct = true;
    memField = (igMemoryRefMetaField*)func_0015DB30(meta, first + 1);
    if (!D_00472648) {
        igMatrix44fMetaField::registerClass();
    }
    memField->_memType = D_00472648;
    memField->_destruct = true;
    memField->_releaseOnCopy = true;
    memField->_releaseOnReset = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__10igSkeletonFv);
#endif

void* igSkeletonBoneInfoList::instantiateVtable() {
    igSkeletonBoneInfoList* object = new (NULL) igSkeletonBoneInfoList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igSkeletonBoneInfoList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igSkeletonBoneInfoList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igSkeletonBoneInfo::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igSkeletonBoneInfoList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__22igSkeletonBoneInfoListFv);
#endif

igMetaObject* igSkeletonBoneInfoList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igSkeletonBoneInfo::instantiateVtable() {
    igSkeletonBoneInfo* object = new (NULL) igSkeletonBoneInfo;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igSkeletonBoneInfo::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igSkeletonBoneInfo::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta,
                                     "igSkeletonBoneInfo", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__18igSkeletonBoneInfoFv);
#endif

igMetaObject* igSkeletonBoneInfo::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igSkeletonBoneInfo_k_parentIdx;
igMetaField* igSkeletonBoneInfo_k_bmIdx;
igMetaField* igSkeletonBoneInfo_k_flags;

void igSkeletonBoneInfo::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0, func_001252B0, func_001252B0};
    static const char* names[] = {"_parentIdx", "_bmIdx", "_flags"};
    static igMetaField** slots[] = {&igSkeletonBoneInfo_k_parentIdx, &igSkeletonBoneInfo_k_bmIdx, &igSkeletonBoneInfo_k_flags};
    static int offsets[] = {0xC, 0x10, 0x14};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 3);
    func_0014CB20(func_0015DB30(meta, first + 1), -1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__18igSkeletonBoneInfoFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E3C80);

igMetaObject* igUserInfo::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__14igSimpleShaderFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E3E60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E3EE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E3F60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E3FE0);

void igSimpleShader::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igSimpleShader::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igShaderData::registerClass, igShaderProcessor::registerClass, igBitMask::registerClass, igDataPumpManager::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igShader2::arkRegister,
                                     igShader2::getStaticMeta, getClassMeta, "igSimpleShader",
                                     0x34, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__14igSimpleShaderFv);
#endif

igMetaObject* igSimpleShader::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igShader2::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igSimpleShader_k_shaderData;
igMetaField* igSimpleShader_k_processor;
igMetaField* igSimpleShader_k_passMask;
igMetaField* igSimpleShader_k_dataPumpManager;

void igSimpleShader::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0};
    static const char* names[] = {"_shaderData", "_processor", "_passMask", "_dataPumpManager"};
    static igMetaField** slots[] = {&igSimpleShader_k_shaderData, &igSimpleShader_k_processor, &igSimpleShader_k_passMask, &igSimpleShader_k_dataPumpManager};
    static int offsets[] = {0x24, 0x28, 0x2C, 0x30};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 4);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igShaderData::_Meta) {
        igShaderData::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igShaderData::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igShaderProcessor::_Meta) {
        igShaderProcessor::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igShaderProcessor::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igBitMask::_Meta) {
        igBitMask::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igBitMask::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 3);
    if (!igDataPumpManager::_Meta) {
        igDataPumpManager::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igDataPumpManager::_Meta;
    field->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__14igSimpleShaderFv);
#endif

igShaderProcessor* igShaderProcessor::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igShaderProcessor*)func_0015D620(_Meta, pool);
}

void* igShaderProcessor::instantiateVtable() {
    igShaderProcessor* object = new (NULL) igShaderProcessor;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igShaderProcessor::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igShaderProcessor::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igShaderProcessor", 0x8, instantiateVtable, NULL, NULL, NULL,
                                     NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__17igShaderProcessorFv);
#endif

igMetaObject* igShaderProcessor::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igShaderInfo* igShaderInfo::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igShaderInfo*)func_0015D620(_Meta, pool);
}

void* igShaderInfo::instantiateVtable() {
    igShaderInfo* object = new (NULL) igShaderInfo;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igShaderInfo::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igShaderInfo::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igShaderFactoryList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igInfo::arkRegister, igInfo::getStaticMeta,
                                     getClassMeta, "igShaderInfo", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, func_001E48D0, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__12igShaderInfoFv);
#endif

igMetaObject* igShaderInfo::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igShaderInfo_k_factoryList;

void igShaderInfo::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_factoryList"};
    static igMetaField** slots[] = {&igShaderInfo_k_factoryList};
    static int offsets[] = {0x14};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igShaderFactoryList::_Meta) {
        igShaderFactoryList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igShaderFactoryList::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
    func_0015E080(func_001E48E0);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__12igShaderInfoFv);
#endif

void func_001E48D0() {
    func_00226F10();
}

void func_001E48E0() {
    func_00226FE0();
}

void* igShaderFactoryList::instantiateVtable() {
    igShaderFactoryList* object = new (NULL) igShaderFactoryList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igShaderFactoryList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igShaderFactoryList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igShaderFactory::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igShaderFactoryList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__19igShaderFactoryListFv);
#endif

igMetaObject* igShaderFactoryList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
static igMetaEnum* sFileCachingModeMetaEnum;

/* getMetaEnum of FILE_CACHING_MODE. */
extern "C" igMetaEnum* func_001E4AD0() {
    static const char* names[] = {
        "NO_CACHING",
        "NON_PERSISTENT_CACHE",
        "PERSISTENT_CACHE",
        "GLOBAL_CACHE",
    };
    static int values[] = {
        igShaderFactory::NO_CACHING,
        igShaderFactory::NON_PERSISTENT_CACHE,
        igShaderFactory::PERSISTENT_CACHE,
        igShaderFactory::GLOBAL_CACHE,
    };
    if (!sFileCachingModeMetaEnum) {
        sFileCachingModeMetaEnum = func_0015BF90("FILE_CACHING_MODE", names, values, 4);
    }
    return sFileCachingModeMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E4AD0);
#endif

void* igShaderFactory::instantiateVtable() {
    igShaderFactory* object = new (NULL) igShaderFactory;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igShaderFactory::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igShaderFactory::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igNamedObjectList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta, "igShaderFactory",
                                     0x18, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__15igShaderFactoryFv);
#endif

igMetaObject* igShaderFactory::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igShaderFactory_k_attrNames;
igMetaField* igShaderFactory_k_attrTypes;
igMetaField* igShaderFactory_k_fileCachingMode;

void igShaderFactory::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_00128E30};
    static const char* names[] = {"_attrNames", "_attrTypes", "_fileCachingMode"};
    static igMetaField** slots[] = {&igShaderFactory_k_attrNames, &igShaderFactory_k_attrTypes, &igShaderFactory_k_fileCachingMode};
    static int offsets[] = {0xC, 0x10, 0x14};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;
    igEnumMetaField* enumField;

    func_0015DB70(meta, factories, 3);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igNamedObjectList::_Meta) {
        igNamedObjectList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNamedObjectList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igNamedObjectList::_Meta) {
        igNamedObjectList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNamedObjectList::_Meta;
    field->_construct = true;
    enumField = (igEnumMetaField*)func_0015DB30(meta, first + 2);
    static int defaultValue1 = 3;
    func_0013F9F0(enumField, &defaultValue1);
    enumField->_getMetaEnumFunction = func_001E4AD0;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__15igShaderFactoryFv);
#endif

igShaderData* igShaderData::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igShaderData*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__12igShaderDataFv);

void igShaderData::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igShaderData::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAttrListList::registerClass, igDataPumpInfo::registerClass, igNodeListList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igShaderData", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__12igShaderDataFv);
#endif

igMetaObject* igShaderData::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igShaderData_k_attrPushLists;
igMetaField* igShaderData_k_attrPopLists;
igMetaField* igShaderData_k_dataPumps;
igMetaField* igShaderData_k_childLists;

void igShaderData::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0};
    static const char* names[] = {"_attrPushLists", "_attrPopLists", "_dataPumps", "_childLists"};
    static igMetaField** slots[] = {&igShaderData_k_attrPushLists, &igShaderData_k_attrPopLists, &igShaderData_k_dataPumps, &igShaderData_k_childLists};
    static int offsets[] = {0x8, 0xC, 0x10, 0x14};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 4);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igAttrListList::_Meta) {
        igAttrListList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAttrListList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igAttrListList::_Meta) {
        igAttrListList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAttrListList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igDataPumpInfo::_Meta) {
        igDataPumpInfo::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igDataPumpInfo::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 3);
    if (!igNodeListList::_Meta) {
        igNodeListList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNodeListList::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__12igShaderDataFv);
#endif

void igShader2::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igShader2::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(true, &_Meta, igGroup::arkRegister, igGroup::getStaticMeta, getClassMeta,
                                     "igShader2", 0x24, NULL, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__9igShader2Fv);
#endif

igMetaObject* igShader2::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igShader2_k_isTransparent;
igMetaField* igShader2_k_configured;
igMetaField* igShader2_k_useRenderPackage;

void igShader2::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10, func_0012FF10, func_0012FF10};
    static const char* names[] = {"_isTransparent", "_configured", "_useRenderPackage"};
    static igMetaField** slots[] = {&igShader2_k_isTransparent, &igShader2_k_configured, &igShader2_k_useRenderPackage};
    static int offsets[] = {0x20, 0x21, 0x22};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 3);
    func_0015DB30(meta, first + 1)->_persistent = false;
    func_0015DB30(meta, first + 2)->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__9igShader2Fv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__8igShaderFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E55B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E5630);

void igShader::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igShader::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAttrListList::registerClass, igMatrix44fList::registerClass, igModelViewMatrixAttrList::registerClass, igBitMask::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igGroup::arkRegister, igGroup::getStaticMeta, getClassMeta,
                                     "igShader", 0x3C, instantiateVtable, NULL, arkRegisterFields,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__8igShaderFv);
#endif

igMetaObject* igShader::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igShader_k_attrLists;
igMetaField* igShader_k_defaultPass;
igMetaField* igShader_k_passInherit;
igMetaField* igShader_k_transformList;
igMetaField* igShader_k_mvmList;
igMetaField* igShader_k_passMask;
igMetaField* igShader_k_childMode;

void igShader::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_001252B0, func_0012FF10, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_00128E30};
    static const char* names[] = {"_attrLists", "_defaultPass", "_passInherit", "_transformList", "_mvmList", "_passMask", "_childMode"};
    static igMetaField** slots[] = {&igShader_k_attrLists, &igShader_k_defaultPass, &igShader_k_passInherit, &igShader_k_transformList, &igShader_k_mvmList, &igShader_k_passMask, &igShader_k_childMode};
    static int offsets[] = {0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;
    igEnumMetaField* enumField;

    func_0015DB70(meta, factories, 7);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igAttrListList::_Meta) {
        igAttrListList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAttrListList::_Meta;
    field->_construct = true;
    func_0014CB20(func_0015DB30(meta, first + 1), -1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 3);
    if (!igMatrix44fList::_Meta) {
        igMatrix44fList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igMatrix44fList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 4);
    if (!igModelViewMatrixAttrList::_Meta) {
        igModelViewMatrixAttrList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igModelViewMatrixAttrList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 5);
    if (!igBitMask::_Meta) {
        igBitMask::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igBitMask::_Meta;
    field->_construct = true;
    enumField = (igEnumMetaField*)func_0015DB30(meta, first + 6);
    static int defaultValue1 = 0;
    func_0013F9F0(enumField, &defaultValue1);
    enumField->_getMetaEnumFunction = func_00134EA0;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__8igShaderFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__23igBlendMatricesAttrPoolFv);

void igBlendMatricesAttrPool::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igBlendMatricesAttrPool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igBlendMatricesAttr::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igObjectPool::arkRegister,
                                     igObjectPool::getStaticMeta, getClassMeta,
                                     "igBlendMatricesAttrPool", 0x20, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__23igBlendMatricesAttrPoolFv);
#endif

igMetaObject* igBlendMatricesAttrPool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__23igTextureMatrixAttrPoolFv);

void igTextureMatrixAttrPool::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igTextureMatrixAttrPool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igTextureMatrixAttr::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igObjectPool::arkRegister,
                                     igObjectPool::getStaticMeta, getClassMeta,
                                     "igTextureMatrixAttrPool", 0x20, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__23igTextureMatrixAttrPoolFv);
#endif

igMetaObject* igTextureMatrixAttrPool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__18igMatrixObjectPoolFv);

void igMatrixObjectPool::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMatrixObjectPool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMatrixObject::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igObjectPool::arkRegister,
                                     igObjectPool::getStaticMeta, getClassMeta,
                                     "igMatrixObjectPool", 0x20, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__18igMatrixObjectPoolFv);
#endif

igMetaObject* igMatrixObjectPool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__31igVertexBlendMatrixListAttrPoolFv);

void igVertexBlendMatrixListAttrPool::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVertexBlendMatrixListAttrPool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVertexBlendMatrixListAttr::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igObjectPool::arkRegister,
                                     igObjectPool::getStaticMeta, getClassMeta,
                                     "igVertexBlendMatrixListAttrPool", 0x20, instantiateVtable,
                                     NULL, NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__31igVertexBlendMatrixListAttrPoolFv);
#endif

igMetaObject* igVertexBlendMatrixListAttrPool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__27igVertexBlendMatrixAttrPoolFv);

void igVertexBlendMatrixAttrPool::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVertexBlendMatrixAttrPool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVertexBlendMatrixAttr::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igObjectPool::arkRegister,
                                     igObjectPool::getStaticMeta, getClassMeta,
                                     "igVertexBlendMatrixAttrPool", 0x20, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__27igVertexBlendMatrixAttrPoolFv);
#endif

igMetaObject* igVertexBlendMatrixAttrPool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__26igProjectionMatrixAttrPoolFv);

void igProjectionMatrixAttrPool::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igProjectionMatrixAttrPool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igProjectionMatrixAttr::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igObjectPool::arkRegister,
                                     igObjectPool::getStaticMeta, getClassMeta,
                                     "igProjectionMatrixAttrPool", 0x20, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__26igProjectionMatrixAttrPoolFv);
#endif

igMetaObject* igProjectionMatrixAttrPool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__14igTimeAttrPoolFv);

void igTimeAttrPool::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igTimeAttrPool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igTimeAttr::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igObjectPool::arkRegister,
                                     igObjectPool::getStaticMeta, getClassMeta, "igTimeAttrPool",
                                     0x20, instantiateVtable, NULL, NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__14igTimeAttrPoolFv);
#endif

igMetaObject* igTimeAttrPool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__25igModelViewMatrixAttrPoolFv);

void igModelViewMatrixAttrPool::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igModelViewMatrixAttrPool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igModelViewMatrixAttr::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igObjectPool::arkRegister,
                                     igObjectPool::getStaticMeta, getClassMeta,
                                     "igModelViewMatrixAttrPool", 0x20, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__25igModelViewMatrixAttrPoolFv);
#endif

igMetaObject* igModelViewMatrixAttrPool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__20igLightStateAttrPoolFv);

void igLightStateAttrPool::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igLightStateAttrPool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igLightStateAttr::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igObjectPool::arkRegister,
                                     igObjectPool::getStaticMeta, getClassMeta,
                                     "igLightStateAttrPool", 0x20, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__20igLightStateAttrPoolFv);
#endif

igMetaObject* igLightStateAttrPool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igTraversalFunctionList* igTraversalFunctionList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTraversalFunctionList*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__23igTraversalFunctionListFv);

void igTraversalFunctionList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igTraversalFunctionList::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igTraversalFunctionList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__23igTraversalFunctionListFv);
#endif

igMetaObject* igTraversalFunctionList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E6D40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E6DC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E6E40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E6E50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E6E60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__11igSceneInfoFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E6FB0);

void igSceneInfo::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igSceneInfo::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igNode::registerClass, igTextureList::registerClass, igGraphPathList::registerClass, igNodeList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igInfo::arkRegister, igInfo::getStaticMeta, getClassMeta,
                                     "igSceneInfo", 0x40, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__11igSceneInfoFv);
#endif

igMetaObject* igSceneInfo::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igSceneInfo_k_sceneGraph;
igMetaField* igSceneInfo_k_textures;
igMetaField* igSceneInfo_k_cameras;
igMetaField* igSceneInfo_k_animationBegin;
igMetaField* igSceneInfo_k_animationEnd;
igMetaField* igSceneInfo_k_upVector;
igMetaField* igSceneInfo_k_sceneGraphList;

void igSceneInfo::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_0011EDB0, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, (igMetaFieldFactory)igVec3fMetaField::instantiateFromPool, func_0011EDB0};
    static const char* names[] = {"_sceneGraph", "_textures", "_cameras", "_animationBegin", "_animationEnd", "_upVector", "_sceneGraphList"};
    static igMetaField** slots[] = {&igSceneInfo_k_sceneGraph, &igSceneInfo_k_textures, &igSceneInfo_k_cameras, &igSceneInfo_k_animationBegin, &igSceneInfo_k_animationEnd, &igSceneInfo_k_upVector, &igSceneInfo_k_sceneGraphList};
    static int offsets[] = {0x14, 0x18, 0x1C, 0x20, 0x28, 0x30, 0x3C};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 7);
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igNode::_Meta) {
        igNode::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNode::_Meta;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igTextureList::_Meta) {
        igTextureList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igTextureList::_Meta;
    field->_construct = true;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igGraphPathList::_Meta) {
        igGraphPathList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igGraphPathList::_Meta;
    field->_construct = true;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 5);
    igVec3f defaultValue1;
    defaultValue1.x = 0.0f;
    defaultValue1.y = 1.0f;
    defaultValue1.z = 0.0f;
    func_001D7C70(baseField, &defaultValue1);
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 6);
    if (!igNodeList::_Meta) {
        igNodeList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNodeList::_Meta;
    field->_construct = true;
    }
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__11igSceneInfoFv);
#endif

void igPropertyValue::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPropertyValue::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igPropertyValue", 0x8, NULL, NULL, NULL, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__15igPropertyValueFv);
#endif

igMetaObject* igPropertyValue::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void igPropertyKey::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPropertyKey::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igPropertyKey", 0x8, NULL, NULL, NULL, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__13igPropertyKeyFv);
#endif

igMetaObject* igPropertyKey::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igPropertyList::instantiateVtable() {
    igPropertyList* object = new (NULL) igPropertyList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPropertyList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPropertyList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igProperty::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igPropertyList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__14igPropertyListFv);
#endif

igMetaObject* igPropertyList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igProperty* igProperty::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igProperty*)func_0015D620(_Meta, pool);
}

void* igProperty::instantiateVtable() {
    igProperty* object = new (NULL) igProperty;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igProperty::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igProperty::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igPropertyKey::registerClass, igPropertyValue::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igProperty", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__10igPropertyFv);
#endif

igMetaObject* igProperty::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igProperty_k_key;
igMetaField* igProperty_k_value;

void igProperty::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0};
    static const char* names[] = {"_key", "_value"};
    static igMetaField** slots[] = {&igProperty_k_key, &igProperty_k_value};
    static int offsets[] = {0x8, 0xC};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;
    igObjectRefMetaField* field2;

    func_0015DB70(meta, factories, 2);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igPropertyKey::_Meta) {
        igPropertyKey::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igPropertyKey::_Meta;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igPropertyValue::_Meta) {
        igPropertyValue::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igPropertyValue::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__10igPropertyFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__20igPlanarShadowShaderFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E7C60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E7D20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E7DA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E7E20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E7EA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E7EB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E7EC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E7ED0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E7EE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E7EF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E7F00);

void igPlanarShadowShader::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPlanarShadowShader::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igLightList::registerClass, igModelViewMatrixAttrList::registerClass, igGeometryList::registerClass, igAttrList::registerClass, igVolume::registerClass, igColorAttr::registerClass, igStencilStateAttr::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igAttrSet::arkRegister,
                                     igAttrSet::getStaticMeta, getClassMeta,
                                     "igPlanarShadowShader", 0x70, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__20igPlanarShadowShaderFv);
#endif

igMetaObject* igPlanarShadowShader::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igAttrSet::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igPlanarShadowShader_k_lights;
igMetaField* igPlanarShadowShader_k_mvmList;
igMetaField* igPlanarShadowShader_k_shadowPlane;
igMetaField* igPlanarShadowShader_k_shadowColor;
igMetaField* igPlanarShadowShader_k_shadowUseBlend;
igMetaField* igPlanarShadowShader_k_shadowUseStencil;
igMetaField* igPlanarShadowShader_k_mats;
igMetaField* igPlanarShadowShader_k_geoms;
igMetaField* igPlanarShadowShader_k_blendmats;
igMetaField* igPlanarShadowShader_k_savedBounds;
igMetaField* igPlanarShadowShader_k_unused;
igMetaField* igPlanarShadowShader_k_shadowColorAttr;
igMetaField* igPlanarShadowShader_k_stencilState;

void igPlanarShadowShader::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, (igMetaFieldFactory)igVec4fMetaField::instantiateFromPool, (igMetaFieldFactory)igVec4fMetaField::instantiateFromPool, func_0012FF10, func_0012FF10, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0};
    static const char* names[] = {"_lights", "_mvmList", "_shadowPlane", "_shadowColor", "_shadowUseBlend", "_shadowUseStencil", "_mats", "_geoms", "_blendmats", "_savedBounds", "_unused", "_shadowColorAttr", "_stencilState"};
    static igMetaField** slots[] = {&igPlanarShadowShader_k_lights, &igPlanarShadowShader_k_mvmList, &igPlanarShadowShader_k_shadowPlane, &igPlanarShadowShader_k_shadowColor, &igPlanarShadowShader_k_shadowUseBlend, &igPlanarShadowShader_k_shadowUseStencil, &igPlanarShadowShader_k_mats, &igPlanarShadowShader_k_geoms, &igPlanarShadowShader_k_blendmats, &igPlanarShadowShader_k_savedBounds, &igPlanarShadowShader_k_unused, &igPlanarShadowShader_k_shadowColorAttr, &igPlanarShadowShader_k_stencilState};
    static int offsets[] = {0x28, 0x2C, 0x30, 0x40, 0x6C, 0x6D, 0x50, 0x54, 0x58, 0x5C, 0x60, 0x64, 0x68};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 13);
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igLightList::_Meta) {
        igLightList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igLightList::_Meta;
    field->_construct = true;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igModelViewMatrixAttrList::_Meta) {
        igModelViewMatrixAttrList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igModelViewMatrixAttrList::_Meta;
    field->_construct = true;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 2);
    igVec4f defaultValue1;
    defaultValue1.x = 0.0f;
    defaultValue1.y = 1.0f;
    defaultValue1.z = 0.0f;
    defaultValue1.w = 0.0f;
    func_001D7E90(baseField, &defaultValue1);
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 3);
    igVec4f defaultValue2;
    defaultValue2.x = 0.0f;
    defaultValue2.y = 0.0f;
    defaultValue2.z = 0.0f;
    defaultValue2.w = 1.0f;
    func_001D7E90(baseField, &defaultValue2);
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 6);
    if (!igModelViewMatrixAttrList::_Meta) {
        igModelViewMatrixAttrList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igModelViewMatrixAttrList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 7);
    if (!igGeometryList::_Meta) {
        igGeometryList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igGeometryList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 8);
    if (!igAttrList::_Meta) {
        igAttrList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAttrList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 9);
    if (!igVolume::_Meta) {
        igVolume::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVolume::_Meta;
    field->_persistent = false;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 10);
    if (!igVolume::_Meta) {
        igVolume::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVolume::_Meta;
    field->_persistent = false;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 11);
    if (!igColorAttr::_Meta) {
        igColorAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igColorAttr::_Meta;
    field->_construct = true;
    field->_persistent = false;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 12);
    if (!igStencilStateAttr::_Meta) {
        igStencilStateAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igStencilStateAttr::_Meta;
    field->_construct = true;
    field->_persistent = false;
    }
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__20igPlanarShadowShaderFv);
#endif

igOverrideAttrSet* igOverrideAttrSet::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igOverrideAttrSet*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__17igOverrideAttrSetFv);

void igOverrideAttrSet::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igOverrideAttrSet::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igAttrSet::arkRegister,
                                     igAttrSet::getStaticMeta, getClassMeta, "igOverrideAttrSet",
                                     0x28, instantiateVtable, NULL, NULL, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__17igOverrideAttrSetFv);
#endif

igMetaObject* igOverrideAttrSet::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igNonRefCountedNodeList::instantiateVtable() {
    igNonRefCountedNodeList* object = new (NULL) igNonRefCountedNodeList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igNonRefCountedNodeList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igNonRefCountedNodeList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igNode::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igNonRefCountedObjectList::arkRegister,
                                     igNonRefCountedObjectList::getStaticMeta, getClassMeta,
                                     "igNonRefCountedNodeList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__23igNonRefCountedNodeListFv);
#endif

igMetaObject* igNonRefCountedNodeList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igNodeListList::instantiateVtable() {
    igNodeListList* object = new (NULL) igNodeListList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igNodeListList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igNodeListList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igNodeList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igNodeListList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__14igNodeListListFv);
#endif

igMetaObject* igNodeListList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igNodeList* func_001E8A50(igMemoryPool* pool) {
    igNodeList::registerClass();
    return (igNodeList*)func_0015D620(igNodeList::_Meta, pool);
}

void* igNodeList::instantiateVtable() {
    igNodeList* object = new (NULL) igNodeList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igNodeList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igNodeList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igNode::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igNodeList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__10igNodeListFv);
#endif

igMetaObject* igNodeList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igNode::instantiateVtable() {
    igNode* object = new (NULL) igNode;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igNode::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igNode::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVolume::registerClass, igNonRefCountedNodeList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta, "igNode", 0x1C,
                                     instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__6igNodeFv);
#endif

igMetaObject* igNode::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igNode_k_bound;
igMetaField* igNode_k_parentList;
igMetaField* igNode_k_flags;
igMetaField* igNode_k_handle;

void igNode::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_001252B0, func_001252B0};
    static const char* names[] = {"_bound", "_parentList", "_flags", "_handle"};
    static igMetaField** slots[] = {&igNode_k_bound, &igNode_k_parentList, &igNode_k_flags, &igNode_k_handle};
    static int offsets[] = {0xC, 0x10, 0x14, 0x18};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 4);
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igVolume::_Meta) {
        igVolume::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVolume::_Meta;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igNonRefCountedNodeList::_Meta) {
        igNonRefCountedNodeList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNonRefCountedNodeList::_Meta;
    field->_resetMethod = 3;
    field->_construct = true;
    field->_persistent = false;
    field->_deepCopyMethod = 4;
    field->_shallowCopyMethod = 4;
    field->_constructCopyMethod = 4;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 3);
    func_0014CB20(baseField, -1);
    baseField->_persistent = false;
    }
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__6igNodeFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__20igMultiTextureShaderFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E9150);

void igMultiTextureShader::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMultiTextureShader::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAttrListList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igShader::arkRegister, igShader::getStaticMeta,
                                     getClassMeta, "igMultiTextureShader", 0x48, instantiateVtable,
                                     NULL, arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__20igMultiTextureShaderFv);
#endif

igMetaObject* igMultiTextureShader::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igShader::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igMultiTextureShader_k_numTextureStages;
igMetaField* igMultiTextureShader_k_numTotalPasses;
igMetaField* igMultiTextureShader_k_isOptimized;
igMetaField* igMultiTextureShader_k_platformAttrLists;

void igMultiTextureShader::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00116CD0, func_00116CD0, func_0012FF10, func_0011EDB0};
    static const char* names[] = {"_numTextureStages", "_numTotalPasses", "_isOptimized", "_platformAttrLists"};
    static igMetaField** slots[] = {&igMultiTextureShader_k_numTextureStages, &igMultiTextureShader_k_numTotalPasses, &igMultiTextureShader_k_isOptimized, &igMultiTextureShader_k_platformAttrLists};
    static int offsets[] = {0x3C, 0x3E, 0x40, 0x44};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igMetaField* baseField;
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 4);
    baseField = func_0015DB30(meta, first);
    func_0016E2D0(baseField, 0x1);
    baseField->_persistent = false;
    func_0015DB30(meta, first + 1)->_persistent = false;
    func_0015DB30(meta, first + 2)->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 3);
    if (!igAttrListList::_Meta) {
        igAttrListList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAttrListList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__20igMultiTextureShaderFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E9530);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E95B0);

igMetaObject* func_001E9670() {
    return igGeometry::_Meta;
}

#ifdef NON_MATCHING
static igMetaEnum* sInterpolationMethodMetaEnum;

/* getMetaEnum of INTERPOLATION_METHOD. */
extern "C" igMetaEnum* func_001E9680() {
    static const char* names[] = {
        "NONE",
        "LINEAR",
        "BEZIER",
    };
    static int values[] = {
        igMorphSequence::NONE,
        igMorphSequence::LINEAR,
        igMorphSequence::BEZIER,
    };
    if (!sInterpolationMethodMetaEnum) {
        sInterpolationMethodMetaEnum = func_0015BF90("INTERPOLATION_METHOD", names, values, 3);
    }
    return sInterpolationMethodMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E9680);
#endif

#ifdef NON_MATCHING
static igMetaEnum* sPlayModeMetaEnum;

/* getMetaEnum of PLAY_MODE. */
extern "C" igMetaEnum* func_001E96E0() {
    static const char* names[] = {
        "REPEAT",
        "CLAMP",
        "BOUNCE",
        "LOOP",
        "BOUNCEONCE",
    };
    static int values[] = {
        igMorphSequence::REPEAT,
        igMorphSequence::CLAMP,
        igMorphSequence::BOUNCE,
        igMorphSequence::LOOP,
        igMorphSequence::BOUNCEONCE,
    };
    if (!sPlayModeMetaEnum) {
        sPlayModeMetaEnum = func_0015BF90("PLAY_MODE", names, values, 5);
    }
    return sPlayModeMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E96E0);
#endif

void* igMorphSequence::instantiateVtable() {
    igMorphSequence* object = new (NULL) igMorphSequence;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMorphSequence::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMorphSequence::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMorphSequenceDataList::registerClass, igUnsignedIntList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igMorphSequence", 0x40, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__15igMorphSequenceFv);
#endif

igMetaObject* igMorphSequence::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igMorphSequence_k_playMode;
igMetaField* igMorphSequence_k_interpolationMethod;
igMetaField* igMorphSequence_k_coefCount;
igMetaField* igMorphSequence_k_coefList;
igMetaField* igMorphSequence_k_keyCount;
igMetaField* igMorphSequence_k_timeList;
igMetaField* igMorphSequence_k_lastKey;
igMetaField* igMorphSequence_k_unifTime;
igMetaField* igMorphSequence_k_startTime;
igMetaField* igMorphSequence_k_keyFrameTimeOffset;
igMetaField* igMorphSequence_k_animationDuration;

void igMorphSequence::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00128E30, func_00128E30, func_001252B0, func_0011EDB0, func_001252B0, func_0011EDB0, func_001252B0, func_0012FF10, func_00127010, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, func_00117A90};
    static const char* names[] = {"_playMode", "_interpolationMethod", "_coefCount", "_coefList", "_keyCount", "_timeList", "_lastKey", "_unifTime", "_startTime", "_keyFrameTimeOffset", "_animationDuration"};
    static igMetaField** slots[] = {&igMorphSequence_k_playMode, &igMorphSequence_k_interpolationMethod, &igMorphSequence_k_coefCount, &igMorphSequence_k_coefList, &igMorphSequence_k_keyCount, &igMorphSequence_k_timeList, &igMorphSequence_k_lastKey, &igMorphSequence_k_unifTime, &igMorphSequence_k_startTime, &igMorphSequence_k_keyFrameTimeOffset, &igMorphSequence_k_animationDuration};
    static int offsets[] = {0x18, 0x1C, 0x20, 0x24, 0x8, 0xC, 0x10, 0x14, 0x28, 0x30, 0x38};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igEnumMetaField* enumField;
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 11);
    enumField = (igEnumMetaField*)func_0015DB30(meta, first);
    static int defaultValue1 = 0;
    func_0013F9F0(enumField, &defaultValue1);
    enumField->_getMetaEnumFunction = func_001E96E0;
    enumField = (igEnumMetaField*)func_0015DB30(meta, first + 1);
    static int defaultValue2 = 1;
    func_0013F9F0(enumField, &defaultValue2);
    enumField->_getMetaEnumFunction = func_001E9680;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 3);
    if (!igMorphSequenceDataList::_Meta) {
        igMorphSequenceDataList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igMorphSequenceDataList::_Meta;
    field->_construct = true;
    func_0014CB20(func_0015DB30(meta, first + 4), -1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 5);
    if (!igUnsignedIntList::_Meta) {
        igUnsignedIntList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igUnsignedIntList::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__15igMorphSequenceFv);
#endif

void* igMorphSequenceDataList::instantiateVtable() {
    igMorphSequenceDataList* object = new (NULL) igMorphSequenceDataList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMorphSequenceDataList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMorphSequenceDataList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMorphSequenceData::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igMorphSequenceDataList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__23igMorphSequenceDataListFv);
#endif

igMetaObject* igMorphSequenceDataList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igMorphSequenceData::instantiateVtable() {
    igMorphSequenceData* object = new (NULL) igMorphSequenceData;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMorphSequenceData::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMorphSequenceData::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igUnsignedIntList::registerClass, igFloatList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igMorphSequenceData", 0x20, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__19igMorphSequenceDataFv);
#endif

igMetaObject* igMorphSequenceData::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igMorphSequenceData_k_keyCount;
igMetaField* igMorphSequenceData_k_timeList;
igMetaField* igMorphSequenceData_k_dataList;
igMetaField* igMorphSequenceData_k_interpList;
igMetaField* igMorphSequenceData_k_lastKey;
igMetaField* igMorphSequenceData_k_unifTime;

void igMorphSequenceData::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_001252B0, func_0012FF10};
    static const char* names[] = {"_keyCount", "_timeList", "_dataList", "_interpList", "_lastKey", "_unifTime"};
    static igMetaField** slots[] = {&igMorphSequenceData_k_keyCount, &igMorphSequenceData_k_timeList, &igMorphSequenceData_k_dataList, &igMorphSequenceData_k_interpList, &igMorphSequenceData_k_lastKey, &igMorphSequenceData_k_unifTime};
    static int offsets[] = {0x8, 0xC, 0x10, 0x14, 0x18, 0x1C};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 6);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igUnsignedIntList::_Meta) {
        igUnsignedIntList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igUnsignedIntList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igFloatList::_Meta) {
        igFloatList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igFloatList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 3);
    if (!igFloatList::_Meta) {
        igFloatList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igFloatList::_Meta;
    field->_construct = true;
    func_0014CB20(func_0015DB30(meta, first + 4), -1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__19igMorphSequenceDataFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EA100);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__15igMorphInstanceFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EA2C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EA340);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EA350);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EA360);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EA370);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EA380);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EA390);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EA3A0);

void igMorphInstance::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMorphInstance::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMorphBase::registerClass, igFloatList::registerClass, igUnsignedCharList::registerClass, igBitMask::registerClass, igVertexArray::registerClass, igMorphSequence::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_001EE610, func_001E9670, getClassMeta,
                                     "igMorphInstance", 0x50, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__15igMorphInstanceFv);
#endif

igMetaObject* igMorphInstance::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igMorphInstance_k_base;
igMetaField* igMorphInstance_k_coef;
igMetaField* igMorphInstance_k_oldCoef;
igMetaField* igMorphInstance_k_coefSource;
igMetaField* igMorphInstance_k_dirty;
igMetaField* igMorphInstance_k_morphVa;
igMetaField* igMorphInstance_k_morphSeq;
igMetaField* igMorphInstance_k_privateBase;
igMetaField* igMorphInstance_k_dirtyNormal;

void igMorphInstance::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0};
    static const char* names[] = {"_base", "_coef", "_oldCoef", "_coefSource", "_dirty", "_morphVa", "_morphSeq", "_privateBase", "_dirtyNormal"};
    static igMetaField** slots[] = {&igMorphInstance_k_base, &igMorphInstance_k_coef, &igMorphInstance_k_oldCoef, &igMorphInstance_k_coefSource, &igMorphInstance_k_dirty, &igMorphInstance_k_morphVa, &igMorphInstance_k_morphSeq, &igMorphInstance_k_privateBase, &igMorphInstance_k_dirtyNormal};
    static int offsets[] = {0x2C, 0x30, 0x34, 0x38, 0x3C, 0x40, 0x44, 0x48, 0x4C};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 9);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igMorphBase::_Meta) {
        igMorphBase::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igMorphBase::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igFloatList::_Meta) {
        igFloatList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igFloatList::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igFloatList::_Meta) {
        igFloatList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igFloatList::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 3);
    if (!igUnsignedCharList::_Meta) {
        igUnsignedCharList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igUnsignedCharList::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 4);
    if (!igBitMask::_Meta) {
        igBitMask::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igBitMask::_Meta;
    field->_construct = true;
    field->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 5);
    if (!igVertexArray::_Meta) {
        igVertexArray::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVertexArray::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 6);
    if (!igMorphSequence::_Meta) {
        igMorphSequence::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igMorphSequence::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 7);
    if (!igMorphBase::_Meta) {
        igMorphBase::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igMorphBase::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 8);
    if (!igBitMask::_Meta) {
        igBitMask::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igBitMask::_Meta;
    field->_construct = true;
    field->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__15igMorphInstanceFv);
#endif

igMorphBase* igMorphBase::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMorphBase*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__11igMorphBaseFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EA9A0);

void igMorphBase::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMorphBase::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVertexArray::registerClass, igIndexArray::registerClass, igVec3fListList::registerClass, igIntListList::registerClass, igUnsignedIntList::registerClass, igPrimLengthArray::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igMorphBase", 0x3C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__11igMorphBaseFv);
#endif

igMetaObject* igMorphBase::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igMorphBase_k_vertexArray;
igMetaField* igMorphBase_k_indexArray;
igMetaField* igMorphBase_k_vertCount;
igMetaField* igMorphBase_k_coefCount;
igMetaField* igMorphBase_k_posDispList;
igMetaField* igMorphBase_k_posIndexList;
igMetaField* igMorphBase_k_normDispList;
igMetaField* igMorphBase_k_normIndexList;
igMetaField* igMorphBase_k_primType;
igMetaField* igMorphBase_k_numPrims;
igMetaField* igMorphBase_k_offset;
igMetaField* igMorphBase_k_primLengths;
igMetaField* igMorphBase_k_stripLengths;

void igMorphBase::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_001252B0, func_001252B0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_00128E30, func_00117A90, func_00117A90, func_0011EDB0, func_0011EDB0};
    static const char* names[] = {"_vertexArray", "_indexArray", "_vertCount", "_coefCount", "_posDispList", "_posIndexList", "_normDispList", "_normIndexList", "_primType", "_numPrims", "_offset", "_primLengths", "_stripLengths"};
    static igMetaField** slots[] = {&igMorphBase_k_vertexArray, &igMorphBase_k_indexArray, &igMorphBase_k_vertCount, &igMorphBase_k_coefCount, &igMorphBase_k_posDispList, &igMorphBase_k_posIndexList, &igMorphBase_k_normDispList, &igMorphBase_k_normIndexList, &igMorphBase_k_primType, &igMorphBase_k_numPrims, &igMorphBase_k_offset, &igMorphBase_k_primLengths, &igMorphBase_k_stripLengths};
    static int offsets[] = {0x8, 0xC, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;
    igEnumMetaField* enumField;

    func_0015DB70(meta, factories, 13);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igVertexArray::_Meta) {
        igVertexArray::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVertexArray::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igIndexArray::_Meta) {
        igIndexArray::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igIndexArray::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 4);
    if (!igVec3fListList::_Meta) {
        igVec3fListList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVec3fListList::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 5);
    if (!igIntListList::_Meta) {
        igIntListList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igIntListList::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 6);
    if (!igVec3fListList::_Meta) {
        igVec3fListList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVec3fListList::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 7);
    if (!igIntListList::_Meta) {
        igIntListList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igIntListList::_Meta;
    enumField = (igEnumMetaField*)func_0015DB30(meta, first + 8);
    static int defaultValue1 = 0;
    func_0013F9F0(enumField, &defaultValue1);
    enumField->_getMetaEnumFunction = func_00191870;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 11);
    if (!igUnsignedIntList::_Meta) {
        igUnsignedIntList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igUnsignedIntList::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 12);
    if (!igPrimLengthArray::_Meta) {
        igPrimLengthArray::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igPrimLengthArray::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__11igMorphBaseFv);
#endif

void* igModelViewMatrixBoneSelectList::instantiateVtable() {
    igModelViewMatrixBoneSelectList* object = new (NULL) igModelViewMatrixBoneSelectList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igModelViewMatrixBoneSelectList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igModelViewMatrixBoneSelectList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igModelViewMatrixBoneSelect::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igModelViewMatrixBoneSelectList", 0x14, instantiateVtable,
                                     NULL, NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__31igModelViewMatrixBoneSelectListFv);
#endif

igMetaObject* igModelViewMatrixBoneSelectList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igModelViewMatrixBoneSelect* igModelViewMatrixBoneSelect::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igModelViewMatrixBoneSelect*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__27igModelViewMatrixBoneSelectFv);

void igModelViewMatrixBoneSelect::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igModelViewMatrixBoneSelect::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igGroup::arkRegister, igGroup::getStaticMeta, getClassMeta,
                                     "igModelViewMatrixBoneSelect", 0x24, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__27igModelViewMatrixBoneSelectFv);
#endif

igMetaObject* igModelViewMatrixBoneSelect::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igModelViewMatrixBoneSelect_k_matrixIndex;

void igModelViewMatrixBoneSelect::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0};
    static const char* names[] = {"_matrixIndex"};
    static igMetaField** slots[] = {&igModelViewMatrixBoneSelect_k_matrixIndex};
    static int offsets[] = {0x20};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014CB20(func_0015DB30(meta, first), -1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__27igModelViewMatrixBoneSelectFv);
#endif

igLightStateSet* igLightStateSet::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igLightStateSet*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__15igLightStateSetFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EB3F0);

void igLightStateSet::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igLightStateSet::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igLightStateAttrList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igGroup::arkRegister, igGroup::getStaticMeta, getClassMeta,
                                     "igLightStateSet", 0x24, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__15igLightStateSetFv);
#endif

igMetaObject* igLightStateSet::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igLightStateSet_k_lightEnables;

void igLightStateSet::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_lightEnables"};
    static igMetaField** slots[] = {&igLightStateSet_k_lightEnables};
    static int offsets[] = {0x20};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igLightStateAttrList::_Meta) {
        igLightStateAttrList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igLightStateAttrList::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__15igLightStateSetFv);
#endif

igLightSet* igLightSet::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igLightSet*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__10igLightSetFv);

void igLightSet::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igLightSet::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igLightList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igNode::arkRegister, igNode::getStaticMeta, getClassMeta,
                                     "igLightSet", 0x20, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__10igLightSetFv);
#endif

igMetaObject* igLightSet::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igNode::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igLightSet_k_lights;

void igLightSet::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_lights"};
    static igMetaField** slots[] = {&igLightSet_k_lights};
    static int offsets[] = {0x1C};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igLightList::_Meta) {
        igLightList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igLightList::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__10igLightSetFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EB9A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EBA20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EBAA0);

igIntersectTraversal* igIntersectTraversal::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igIntersectTraversal*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__20igIntersectTraversalFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EBC50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EBCF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EBD70);

void igIntersectTraversal::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igIntersectTraversal::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMatrixStack::registerClass, igNodeList::registerClass, igProbe::registerClass, igVolumeList::registerClass, igRay::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igTraversal::arkRegister,
                                     igTraversal::getStaticMeta, getClassMeta,
                                     "igIntersectTraversal", 0x40, instantiateVtable, NULL,
                                     arkRegisterFields, func_001EC180, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__20igIntersectTraversalFv);
#endif

igMetaObject* igIntersectTraversal::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igTraversal::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igIntersectTraversal_k_matStack;
igMetaField* igIntersectTraversal_k_nodeStack;
igMetaField* igIntersectTraversal_k_probe;
igMetaField* igIntersectTraversal_k_mode;
igMetaField* igIntersectTraversal_k_hitProc;
igMetaField* igIntersectTraversal_k_volumes;
igMetaField* igIntersectTraversal_k_ray;

void igIntersectTraversal::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_0011EDB0, func_001252B0, func_0011D500, func_0011EDB0, func_0011EDB0};
    static const char* names[] = {"_matStack", "_nodeStack", "_probe", "_mode", "_hitProc", "_volumes", "_ray"};
    static igMetaField** slots[] = {&igIntersectTraversal_k_matStack, &igIntersectTraversal_k_nodeStack, &igIntersectTraversal_k_probe, &igIntersectTraversal_k_mode, &igIntersectTraversal_k_hitProc, &igIntersectTraversal_k_volumes, &igIntersectTraversal_k_ray};
    static int offsets[] = {0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 7);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igMatrixStack::_Meta) {
        igMatrixStack::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igMatrixStack::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igNodeList::_Meta) {
        igNodeList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNodeList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igProbe::_Meta) {
        igProbe::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igProbe::_Meta;
    field->_construct = true;
    func_0014CB20(func_0015DB30(meta, first + 3), 5);
    func_0015DB30(meta, first + 4)->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 5);
    if (!igVolumeList::_Meta) {
        igVolumeList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVolumeList::_Meta;
    field->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 6);
    if (!igRay::_Meta) {
        igRay::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igRay::_Meta;
    field->_construct = true;
    field->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
    func_0015E080(func_001EC1B0);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__20igIntersectTraversalFv);
#endif

void func_001EC180() {
    func_0021CED0();
    func_0015E090(func_0021CE20);
}

void func_001EC1B0() {
    func_0021CF00();
}

igProbe* igProbe::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igProbe*)func_0015D620(_Meta, pool);
}

void* igProbe::instantiateVtable() {
    igProbe* object = new (NULL) igProbe;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igProbe::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igProbe::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVolume::registerClass, igRayList::registerClass, igIntList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igProbe", 0x14, instantiateVtable, NULL, arkRegisterFields,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__7igProbeFv);
#endif

igMetaObject* igProbe::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igProbe_k_volume;
igMetaField* igProbe_k_rays;
igMetaField* igProbe_k_intersectFaceType;

void igProbe::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_0011EDB0};
    static const char* names[] = {"_volume", "_rays", "_intersectFaceType"};
    static igMetaField** slots[] = {&igProbe_k_volume, &igProbe_k_rays, &igProbe_k_intersectFaceType};
    static int offsets[] = {0x8, 0xC, 0x10};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 3);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igVolume::_Meta) {
        igVolume::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVolume::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igRayList::_Meta) {
        igRayList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igRayList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igIntList::_Meta) {
        igIntList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igIntList::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__7igProbeFv);
#endif

igInterpretedShaderProcessor* igInterpretedShaderProcessor::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igInterpretedShaderProcessor*)func_0015D620(_Meta, pool);
}

void* igInterpretedShaderProcessor::instantiateVtable() {
    igInterpretedShaderProcessor* object = new (NULL) igInterpretedShaderProcessor;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igInterpretedShaderProcessor::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igInterpretedShaderProcessor::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igShaderProcessor::arkRegister,
                                     igShaderProcessor::getStaticMeta, getClassMeta,
                                     "igInterpretedShaderProcessor", 0x8, instantiateVtable, NULL,
                                     NULL, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__28igInterpretedShaderProcessorFv);
#endif

igMetaObject* igInterpretedShaderProcessor::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__23igInterpretedShaderDataFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EC8B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EC950);

void igInterpretedShaderData::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igInterpretedShaderData::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igShaderFactory::registerClass, igObjectStringMap::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igTransientShaderData::arkRegister,
                                     igTransientShaderData::getStaticMeta, getClassMeta,
                                     "igInterpretedShaderData", 0x20, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__23igInterpretedShaderDataFv);
#endif

igMetaObject* igInterpretedShaderData::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igTransientShaderData::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igInterpretedShaderData_k_factory;
igMetaField* igInterpretedShaderData_k_objectMappings;

void igInterpretedShaderData::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0};
    static const char* names[] = {"_factory", "_objectMappings"};
    static igMetaField** slots[] = {&igInterpretedShaderData_k_factory, &igInterpretedShaderData_k_objectMappings};
    static int offsets[] = {0x18, 0x1C};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;
    igObjectRefMetaField* field2;

    func_0015DB70(meta, factories, 2);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igShaderFactory::_Meta) {
        igShaderFactory::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igShaderFactory::_Meta;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igObjectStringMap::_Meta) {
        igObjectStringMap::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igObjectStringMap::_Meta;
    field2->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__23igInterpretedShaderDataFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__19igInterpretedShaderFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001ECD20);

void igInterpretedShader::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igInterpretedShader::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igShaderProcessor::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igSimpleShader::arkRegister,
                                     igSimpleShader::getStaticMeta, getClassMeta,
                                     "igInterpretedShader", 0x34, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__19igInterpretedShaderFv);
#endif

igMetaObject* igInterpretedShader::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igSimpleShader::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* D_004730C0;
void igInterpretedShader::arkRegisterFields() {
    igMetaObject* meta = _Meta;

    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB50(meta, "_processor");
    int index = meta->_metaFields->indexOf(field);
    field = (igObjectRefMetaField*)func_00160A90(field, true);
    if (!igShaderProcessor::_Meta) {
        igShaderProcessor::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igShaderProcessor::_Meta;
    func_00163120(field, NULL);
    field->_construct = false;
    field->_persistent = false;
    field->_externalEnumStorage = &D_004730C0;
    func_0015DAA0(meta, index, field);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__19igInterpretedShaderFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__18igIniShaderFactoryFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001ED220);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001ED340);

void igIniShaderFactory::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igIniShaderFactory::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igObjectStringMap::registerClass, igRegistry::registerClass, igInterpretedShaderData::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igShaderFactory::arkRegister,
                                     igShaderFactory::getStaticMeta, getClassMeta,
                                     "igIniShaderFactory", 0x3C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__18igIniShaderFactoryFv);
#endif

igMetaObject* igIniShaderFactory::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igShaderFactory::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igIniShaderFactory_k_implementationName;
igMetaField* igIniShaderFactory_k_fileCache;
igMetaField* igIniShaderFactory_k_implementation;
igMetaField* igIniShaderFactory_k_interface;
igMetaField* igIniShaderFactory_k_interfaceFileName;
igMetaField* igIniShaderFactory_k_interfaceSection;
igMetaField* igIniShaderFactory_k_mp;
igMetaField* igIniShaderFactory_k_data;
igMetaField* igIniShaderFactory_k_cachedObjects;

void igIniShaderFactory::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011AAF0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011AAF0, func_001252B0, func_0011EDB0, func_0011EDB0, func_0011EDB0};
    static const char* names[] = {"_implementationName", "_fileCache", "_implementation", "_interface", "_interfaceFileName", "_interfaceSection", "_mp", "_data", "_cachedObjects"};
    static igMetaField** slots[] = {&igIniShaderFactory_k_implementationName, &igIniShaderFactory_k_fileCache, &igIniShaderFactory_k_implementation, &igIniShaderFactory_k_interface, &igIniShaderFactory_k_interfaceFileName, &igIniShaderFactory_k_interfaceSection, &igIniShaderFactory_k_mp, &igIniShaderFactory_k_data, &igIniShaderFactory_k_cachedObjects};
    static int offsets[] = {0x18, 0x38, 0x1C, 0x20, 0x24, 0x28, 0x2C, 0x30, 0x34};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;
    igMetaField* baseField;

    func_0015DB70(meta, factories, 9);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igObjectStringMap::_Meta) {
        igObjectStringMap::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igObjectStringMap::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igRegistry::_Meta) {
        igRegistry::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igRegistry::_Meta;
    field->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 3);
    if (!igRegistry::_Meta) {
        igRegistry::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igRegistry::_Meta;
    field->_persistent = false;
    baseField = func_0015DB30(meta, first + 4);
    func_0016A420(baseField, NULL);
    baseField->_persistent = false;
    baseField = func_0015DB30(meta, first + 5);
    func_0014CB20(baseField, -1);
    baseField->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 6);
    field->_metaObject = igMemoryPool::_Meta;
    field->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 7);
    if (!igInterpretedShaderData::_Meta) {
        igInterpretedShaderData::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igInterpretedShaderData::_Meta;
    field->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 8);
    if (!igObjectStringMap::_Meta) {
        igObjectStringMap::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igObjectStringMap::_Meta;
    field->_construct = true;
    field->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__18igIniShaderFactoryFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__16igHashedUserInfoFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001ED840);

void igHashedUserInfo::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igHashedUserInfo::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igProperty::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igUserInfo::arkRegister,
                                     igUserInfo::getStaticMeta, getClassMeta, "igHashedUserInfo",
                                     0x28, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__16igHashedUserInfoFv);
#endif

igMetaObject* igHashedUserInfo::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igHashedUserInfo_k_searchProperty;

void igHashedUserInfo::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_searchProperty"};
    static igMetaField** slots[] = {&igHashedUserInfo_k_searchProperty};
    static int offsets[] = {0x24};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igProperty::_Meta) {
        igProperty::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igProperty::_Meta;
    field->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__16igHashedUserInfoFv);
#endif

igGroup* igGroup::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igGroup*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__7igGroupFv);

void igGroup::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igGroup::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igNodeList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igNode::arkRegister, igNode::getStaticMeta, getClassMeta,
                                     "igGroup", 0x20, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__7igGroupFv);
#endif

igMetaObject* igGroup::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igGroup_k_childList;

void igGroup::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_childList"};
    static igMetaField** slots[] = {&igGroup_k_childList};
    static int offsets[] = {0x1C};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igNodeList::_Meta) {
        igNodeList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNodeList::_Meta;
    field->_resetMethod = 3;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__7igGroupFv);
#endif

void* igGraphPathList::instantiateVtable() {
    igGraphPathList* object = new (NULL) igGraphPathList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igGraphPathList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igGraphPathList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igGraphPath::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igGraphPathList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__15igGraphPathListFv);
#endif

igMetaObject* igGraphPathList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igGraphPath::instantiateVtable() {
    igGraphPath* object = new (NULL) igGraphPath;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igGraphPath::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igGraphPath::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igNodeList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igGraphPath", 0x1C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__11igGraphPathFv);
#endif

igMetaObject* igGraphPath::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igGraphPath_k_path;
igMetaField* igGraphPath_k_center;
igMetaField* igGraphPath_k_length;

void igGraphPath::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, (igMetaFieldFactory)igVec3fMetaField::instantiateFromPool, func_00127010};
    static const char* names[] = {"_path", "_center", "_length"};
    static igMetaField** slots[] = {&igGraphPath_k_path, &igGraphPath_k_center, &igGraphPath_k_length};
    static int offsets[] = {0x8, 0xC, 0x18};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;
    igMetaField* baseField;

    func_0015DB70(meta, factories, 3);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igNodeList::_Meta) {
        igNodeList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNodeList::_Meta;
    field->_resetMethod = 3;
    field->_construct = true;
    baseField = func_0015DB30(meta, first + 1);
    igVec3f defaultValue1;
    defaultValue1.x = 0.0f;
    defaultValue1.y = 0.0f;
    defaultValue1.z = 0.0f;
    func_001D7C70(baseField, &defaultValue1);
    func_001465F0(func_0015DB30(meta, first + 2), 1.0f);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__11igGraphPathFv);
#endif

igGeometryList* igGeometryList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igGeometryList*)func_0015D620(_Meta, pool);
}

void* igGeometryList::instantiateVtable() {
    igGeometryList* object = new (NULL) igGeometryList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igGeometryList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igGeometryList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igGeometry::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igGeometryList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__14igGeometryListFv);
#endif

igMetaObject* igGeometryList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igGeometry* igGeometry::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igGeometry*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__10igGeometryFv);

void igGeometry::registerClass() {
    func_0015E780(func_001EE610);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EE610);

igMetaObject* igGeometry::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igGeometry_k_renderList;

igMetaField* D_00473170;
void igGeometry::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_renderList"};
    static igMetaField** slots[] = {&igGeometry_k_renderList};
    static int offsets[] = {0x28};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 1);
    {
    igMemoryRefMetaField* field = (igMemoryRefMetaField*)func_0015DB50(meta, "_trigger");
    int index = meta->_metaFields->indexOf(field);
    field = (igMemoryRefMetaField*)func_00160A90(field, true);
    func_001375E0(field, true);
    field->_externalEnumStorage = &D_00473170;
    func_0015DAA0(meta, index, field);
    }
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igRenderListAttr::_Meta) {
        igRenderListAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igRenderListAttr::_Meta;
    field->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__10igGeometryFv);
#endif

void func_001EE8A0() {
    func_002138D0();
}

igFrustCullTraversal* igFrustCullTraversal::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igFrustCullTraversal*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__20igFrustCullTraversalFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EE9B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EF0A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EF120);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EF130);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EF140);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EF210);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EF290);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EF310);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EF390);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EF410);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EF490);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EF510);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EF590);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EF610);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EF690);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EF710);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EF790);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EF810);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EF890);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EF910);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EF990);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EFA10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EFA90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EFB10);

void igFrustCullTraversal::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igFrustCullTraversal::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igClippingStateAttr::registerClass, igAABox::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igCommonTraversal::arkRegister,
                                     igCommonTraversal::getStaticMeta, getClassMeta,
                                     "igFrustCullTraversal", 0x230, instantiateVtable, NULL,
                                     arkRegisterFields, func_001EFED0, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__20igFrustCullTraversalFv);
#endif

igMetaObject* igFrustCullTraversal::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igCommonTraversal::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igFrustCullTraversal_k_compMat;
igMetaField* igFrustCullTraversal_k_curMVMat;
igMetaField* igFrustCullTraversal_k_curProjectionMat;
igMetaField* igFrustCullTraversal_k_cd;
igMetaField* igFrustCullTraversal_k_outerFrustCullScale;
igMetaField* igFrustCullTraversal_k_outerScissorWindowScale;
igMetaField* igFrustCullTraversal_k_boundingBox;

void igFrustCullTraversal::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool, func_0011D500, func_0011D500, func_0011EDB0, func_00127010, func_00127010, func_0011EDB0};
    static const char* names[] = {"_compMat", "_curMVMat", "_curProjectionMat", "_cd", "_outerFrustCullScale", "_outerScissorWindowScale", "_boundingBox"};
    static igMetaField** slots[] = {&igFrustCullTraversal_k_compMat, &igFrustCullTraversal_k_curMVMat, &igFrustCullTraversal_k_curProjectionMat, &igFrustCullTraversal_k_cd, &igFrustCullTraversal_k_outerFrustCullScale, &igFrustCullTraversal_k_outerScissorWindowScale, &igFrustCullTraversal_k_boundingBox};
    static int offsets[] = {0x1DC, 0x21C, 0x220, 0x224, 0x228, 0x22C, 0x1D8};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igMetaField* baseField;
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 7);
    baseField = func_0015DB30(meta, first);
    {
    {
    func_001D5D70(baseField, func_00103A30(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f), igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    }
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 3);
    if (!igClippingStateAttr::_Meta) {
        igClippingStateAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igClippingStateAttr::_Meta;
    field->_construct = true;
    func_001465F0(func_0015DB30(meta, first + 4), 1.0f);
    func_001465F0(func_0015DB30(meta, first + 5), 2.0f);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 6);
    if (!igAABox::_Meta) {
        igAABox::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAABox::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
    func_0015E080(func_001EFF00);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__20igFrustCullTraversalFv);
#endif

void func_001EFED0() {
    func_00212C20();
    func_0015E090(func_00212C10);
}

void func_001EFF00() {
    func_00212C50();
}

void* igEnvironmentMapShader2List::instantiateVtable() {
    igEnvironmentMapShader2List* object = new (NULL) igEnvironmentMapShader2List;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igEnvironmentMapShader2List::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igEnvironmentMapShader2List::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igEnvironmentMapShader2::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igEnvironmentMapShader2List", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__27igEnvironmentMapShader2ListFv);
#endif

igMetaObject* igEnvironmentMapShader2List::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void igEnvironmentMapShader2::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igEnvironmentMapShader2::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igTextureCubeAttr::registerClass, igTextureBindAttr::registerClass, igTextureAttr::registerClass, igAttrListList::registerClass, igTextureBindAttr::registerClass, igTextureCoordSourceAttr::registerClass, igTextureFunctionAttr::registerClass, igBlendStateAttr::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(true, &_Meta, igGroup::arkRegister, igGroup::getStaticMeta, getClassMeta,
                                     "igEnvironmentMapShader2", 0x70, NULL, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__23igEnvironmentMapShader2Fv);
#endif

igMetaObject* igEnvironmentMapShader2::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igEnvironmentMapShader2_k_envMapTexture;
igMetaField* igEnvironmentMapShader2_k_diffuseTextureBind;
igMetaField* igEnvironmentMapShader2_k_diffuseTextureCoordIndex;
igMetaField* igEnvironmentMapShader2_k_reflectionAmount;
igMetaField* igEnvironmentMapShader2_k_isTransparent;
igMetaField* igEnvironmentMapShader2_k_glossMapTexture;
igMetaField* igEnvironmentMapShader2_k_glossTextureCoordIndex;
igMetaField* igEnvironmentMapShader2_k_configured;
igMetaField* igEnvironmentMapShader2_k_attrPushLists;
igMetaField* igEnvironmentMapShader2_k_attrPopLists;
igMetaField* igEnvironmentMapShader2_k_useRenderPackage;
igMetaField* igEnvironmentMapShader2_k_discardUnusedImages;
igMetaField* igEnvironmentMapShader2_k_envMapTextureBind;
igMetaField* igEnvironmentMapShader2_k_envMapCoordSource;
igMetaField* igEnvironmentMapShader2_k_envMapTextureFunc;
igMetaField* igEnvironmentMapShader2_k_diffuseCoordSource;
igMetaField* igEnvironmentMapShader2_k_diffuseTextureFunc;
igMetaField* igEnvironmentMapShader2_k_diffuseBlendState;
igMetaField* igEnvironmentMapShader2_k_glossMapTextureBind;
igMetaField* igEnvironmentMapShader2_k_glossMapCoordSource;
igMetaField* igEnvironmentMapShader2_k_glossMapTextureFunc;

void igEnvironmentMapShader2::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_001252B0, func_00127010, func_0012FF10, func_0011EDB0, func_001252B0, func_0012FF10, func_0011EDB0, func_0011EDB0, func_0012FF10, func_0012FF10, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0};
    static const char* names[] = {"_envMapTexture", "_diffuseTextureBind", "_diffuseTextureCoordIndex", "_reflectionAmount", "_isTransparent", "_glossMapTexture", "_glossTextureCoordIndex", "_configured", "_attrPushLists", "_attrPopLists", "_useRenderPackage", "_discardUnusedImages", "_envMapTextureBind", "_envMapCoordSource", "_envMapTextureFunc", "_diffuseCoordSource", "_diffuseTextureFunc", "_diffuseBlendState", "_glossMapTextureBind", "_glossMapCoordSource", "_glossMapTextureFunc"};
    static igMetaField** slots[] = {&igEnvironmentMapShader2_k_envMapTexture, &igEnvironmentMapShader2_k_diffuseTextureBind, &igEnvironmentMapShader2_k_diffuseTextureCoordIndex, &igEnvironmentMapShader2_k_reflectionAmount, &igEnvironmentMapShader2_k_isTransparent, &igEnvironmentMapShader2_k_glossMapTexture, &igEnvironmentMapShader2_k_glossTextureCoordIndex, &igEnvironmentMapShader2_k_configured, &igEnvironmentMapShader2_k_attrPushLists, &igEnvironmentMapShader2_k_attrPopLists, &igEnvironmentMapShader2_k_useRenderPackage, &igEnvironmentMapShader2_k_discardUnusedImages, &igEnvironmentMapShader2_k_envMapTextureBind, &igEnvironmentMapShader2_k_envMapCoordSource, &igEnvironmentMapShader2_k_envMapTextureFunc, &igEnvironmentMapShader2_k_diffuseCoordSource, &igEnvironmentMapShader2_k_diffuseTextureFunc, &igEnvironmentMapShader2_k_diffuseBlendState, &igEnvironmentMapShader2_k_glossMapTextureBind, &igEnvironmentMapShader2_k_glossMapCoordSource, &igEnvironmentMapShader2_k_glossMapTextureFunc};
    static int offsets[] = {0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38, 0x3C, 0x40, 0x44, 0x48, 0x49, 0x4C, 0x50, 0x54, 0x58, 0x5C, 0x60, 0x64, 0x68, 0x6C};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 21);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igTextureCubeAttr::_Meta) {
        igTextureCubeAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igTextureCubeAttr::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igTextureBindAttr::_Meta) {
        igTextureBindAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igTextureBindAttr::_Meta;
    func_001465F0(func_0015DB30(meta, first + 3), 1.0f);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 5);
    if (!igTextureAttr::_Meta) {
        igTextureAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igTextureAttr::_Meta;
    func_0015DB30(meta, first + 7)->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 8);
    if (!igAttrListList::_Meta) {
        igAttrListList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAttrListList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 9);
    if (!igAttrListList::_Meta) {
        igAttrListList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAttrListList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    func_0015DB30(meta, first + 10)->_persistent = false;
    func_0015DB30(meta, first + 11)->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 12);
    if (!igTextureBindAttr::_Meta) {
        igTextureBindAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igTextureBindAttr::_Meta;
    field->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 13);
    if (!igTextureCoordSourceAttr::_Meta) {
        igTextureCoordSourceAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igTextureCoordSourceAttr::_Meta;
    field->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 14);
    if (!igTextureFunctionAttr::_Meta) {
        igTextureFunctionAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igTextureFunctionAttr::_Meta;
    field->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 15);
    if (!igTextureCoordSourceAttr::_Meta) {
        igTextureCoordSourceAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igTextureCoordSourceAttr::_Meta;
    field->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 16);
    if (!igTextureFunctionAttr::_Meta) {
        igTextureFunctionAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igTextureFunctionAttr::_Meta;
    field->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 17);
    if (!igBlendStateAttr::_Meta) {
        igBlendStateAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igBlendStateAttr::_Meta;
    field->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 18);
    if (!igTextureBindAttr::_Meta) {
        igTextureBindAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igTextureBindAttr::_Meta;
    field->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 19);
    if (!igTextureCoordSourceAttr::_Meta) {
        igTextureCoordSourceAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igTextureCoordSourceAttr::_Meta;
    field->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 20);
    if (!igTextureFunctionAttr::_Meta) {
        igTextureFunctionAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igTextureFunctionAttr::_Meta;
    field->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igPsx2EnvironmentMapShader::getClassMeta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__23igEnvironmentMapShader2Fv);
#endif

igMetaObject* igPsx2EnvironmentMapShader::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__36igCompressedTransformSequence1_5DataFv);

void igCompressedTransformSequence1_5Data::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igCompressedTransformSequence1_5Data::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igUnsignedShortList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igCompressedTransformSequence1_5Data", 0x30,
                                     instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__36igCompressedTransformSequence1_5DataFv);
#endif

igMetaObject* igCompressedTransformSequence1_5Data::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igCompressedTransformSequence1_5Data_k_compressedTranslationList;
igMetaField* igCompressedTransformSequence1_5Data_k_compressedQuatList;
igMetaField* igCompressedTransformSequence1_5Data_k_compressedScaleList;
igMetaField* igCompressedTransformSequence1_5Data_k_compressedTimeList;
igMetaField* igCompressedTransformSequence1_5Data_k_translationBase;
igMetaField* igCompressedTransformSequence1_5Data_k_translationRange;
igMetaField* igCompressedTransformSequence1_5Data_k_quatBase;
igMetaField* igCompressedTransformSequence1_5Data_k_quatRange;
igMetaField* igCompressedTransformSequence1_5Data_k_scaleBase;
igMetaField* igCompressedTransformSequence1_5Data_k_scaleRange;

void igCompressedTransformSequence1_5Data::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_00127010, func_00127010, func_00127010, func_00127010, func_00127010, func_00127010};
    static const char* names[] = {"_compressedTranslationList", "_compressedQuatList", "_compressedScaleList", "_compressedTimeList", "_translationBase", "_translationRange", "_quatBase", "_quatRange", "_scaleBase", "_scaleRange"};
    static igMetaField** slots[] = {&igCompressedTransformSequence1_5Data_k_compressedTranslationList, &igCompressedTransformSequence1_5Data_k_compressedQuatList, &igCompressedTransformSequence1_5Data_k_compressedScaleList, &igCompressedTransformSequence1_5Data_k_compressedTimeList, &igCompressedTransformSequence1_5Data_k_translationBase, &igCompressedTransformSequence1_5Data_k_translationRange, &igCompressedTransformSequence1_5Data_k_quatBase, &igCompressedTransformSequence1_5Data_k_quatRange, &igCompressedTransformSequence1_5Data_k_scaleBase, &igCompressedTransformSequence1_5Data_k_scaleRange};
    static int offsets[] = {0x8, 0xC, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 10);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igUnsignedShortList::_Meta) {
        igUnsignedShortList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igUnsignedShortList::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igUnsignedShortList::_Meta) {
        igUnsignedShortList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igUnsignedShortList::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igUnsignedShortList::_Meta) {
        igUnsignedShortList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igUnsignedShortList::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 3);
    if (!igUnsignedShortList::_Meta) {
        igUnsignedShortList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igUnsignedShortList::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__36igCompressedTransformSequence1_5DataFv);
#endif

#ifdef NON_MATCHING
static igMetaEnum* sIgcompileerrorMetaEnum;

/* getMetaEnum of igCompileError. */
extern "C" igMetaEnum* func_001F0AE0() {
    static const char* names[] = {
        "kNone",
        "kNothingToCompile",
        "kVertexBlendMatrixListUnknownMatrixObject",
        "kShaderEncountered",
        "kNoOutputGenerated",
        "kSkinGraphEncountered",
    };
    static int values[] = {
        igCompiledGraph::kNone,
        igCompiledGraph::kNothingToCompile,
        igCompiledGraph::kVertexBlendMatrixListUnknownMatrixObject,
        igCompiledGraph::kShaderEncountered,
        igCompiledGraph::kNoOutputGenerated,
        igCompiledGraph::kSkinGraphEncountered,
    };
    if (!sIgcompileerrorMetaEnum) {
        sIgcompileerrorMetaEnum = func_0015BF90("igCompileError", names, values, 6);
    }
    return sIgcompileerrorMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F0AE0);
#endif

#ifdef NON_MATCHING
static igMetaEnum* sPriorstateusageMetaEnum;

/* getMetaEnum of PriorStateUsage. */
extern "C" igMetaEnum* func_001F0B40() {
    static const char* names[] = {
        "kNotUsed",
        "kUsed",
        "kUsedAndRestored",
    };
    static int values[] = {
        igCompiledGraph::kNotUsed,
        igCompiledGraph::kUsed,
        igCompiledGraph::kUsedAndRestored,
    };
    if (!sPriorstateusageMetaEnum) {
        sPriorstateusageMetaEnum = func_0015BF90("PriorStateUsage", names, values, 3);
    }
    return sPriorstateusageMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F0B40);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__15igCompiledGraphFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F0D20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F0DA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F0E20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F0EA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F0EB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F0EC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F0ED0);

void igCompiledGraph::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igCompiledGraph::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igNonRefCountedAttrList::registerClass, igIntList::registerClass, igBlendListRecordList::registerClass, igAttrList::registerClass, igModelViewMatrixAttrList::registerClass, igCompiledTransformList::registerClass, igMatrixOptStateAttr::registerClass, igEnvironmentMapShader2List::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igGroup::arkRegister, igGroup::getStaticMeta, getClassMeta,
                                     "igCompiledGraph", 0x5C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__15igCompiledGraphFv);
#endif

igMetaObject* igCompiledGraph::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igCompiledGraph_k_compiledList;
igMetaField* igCompiledGraph_k_srcMvmAttrIdx;
igMetaField* igCompiledGraph_k_destMvmAttrPtr;
igMetaField* igCompiledGraph_k_instMvmAttrPtr;
igMetaField* igCompiledGraph_k_bRecList;
igMetaField* igCompiledGraph_k_priorStateUsage;
igMetaField* igCompiledGraph_k_destRestoreAttrPtr;
igMetaField* igCompiledGraph_k_restoreAttrs;
igMetaField* igCompiledGraph_k_dupDefaultAttrs;
igMetaField* igCompiledGraph_k_mvmList;
igMetaField* igCompiledGraph_k_xformInfoList;
igMetaField* igCompiledGraph_k_moCount;
igMetaField* igCompiledGraph_k_lastCompileResult;
igMetaField* igCompiledGraph_k_matOptStateAttr;
igMetaField* igCompiledGraph_k_environmentShader2List;

void igCompiledGraph::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_00128E30, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_001252B0, func_00128E30, func_0011EDB0, func_0011EDB0};
    static const char* names[] = {"_compiledList", "_srcMvmAttrIdx", "_destMvmAttrPtr", "_instMvmAttrPtr", "_bRecList", "_priorStateUsage", "_destRestoreAttrPtr", "_restoreAttrs", "_dupDefaultAttrs", "_mvmList", "_xformInfoList", "_moCount", "_lastCompileResult", "_matOptStateAttr", "_environmentShader2List"};
    static igMetaField** slots[] = {&igCompiledGraph_k_compiledList, &igCompiledGraph_k_srcMvmAttrIdx, &igCompiledGraph_k_destMvmAttrPtr, &igCompiledGraph_k_instMvmAttrPtr, &igCompiledGraph_k_bRecList, &igCompiledGraph_k_priorStateUsage, &igCompiledGraph_k_destRestoreAttrPtr, &igCompiledGraph_k_restoreAttrs, &igCompiledGraph_k_dupDefaultAttrs, &igCompiledGraph_k_mvmList, &igCompiledGraph_k_xformInfoList, &igCompiledGraph_k_moCount, &igCompiledGraph_k_lastCompileResult, &igCompiledGraph_k_matOptStateAttr, &igCompiledGraph_k_environmentShader2List};
    static int offsets[] = {0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38, 0x3C, 0x40, 0x44, 0x48, 0x4C, 0x50, 0x54, 0x58};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;
    igEnumMetaField* enumField;

    func_0015DB70(meta, factories, 15);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igNonRefCountedAttrList::_Meta) {
        igNonRefCountedAttrList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNonRefCountedAttrList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igIntList::_Meta) {
        igIntList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igIntList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igNonRefCountedAttrList::_Meta) {
        igNonRefCountedAttrList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNonRefCountedAttrList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 3);
    if (!igNonRefCountedAttrList::_Meta) {
        igNonRefCountedAttrList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNonRefCountedAttrList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 4);
    if (!igBlendListRecordList::_Meta) {
        igBlendListRecordList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igBlendListRecordList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    enumField = (igEnumMetaField*)func_0015DB30(meta, first + 5);
    static int defaultValue1 = 2;
    func_0013F9F0(enumField, &defaultValue1);
    enumField->_getMetaEnumFunction = func_001F0B40;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 6);
    if (!igNonRefCountedAttrList::_Meta) {
        igNonRefCountedAttrList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNonRefCountedAttrList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 7);
    if (!igNonRefCountedAttrList::_Meta) {
        igNonRefCountedAttrList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNonRefCountedAttrList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 8);
    if (!igAttrList::_Meta) {
        igAttrList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAttrList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 9);
    if (!igModelViewMatrixAttrList::_Meta) {
        igModelViewMatrixAttrList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igModelViewMatrixAttrList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 10);
    if (!igCompiledTransformList::_Meta) {
        igCompiledTransformList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igCompiledTransformList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    func_0015DB30(meta, first + 11)->_persistent = false;
    enumField = (igEnumMetaField*)func_0015DB30(meta, first + 12);
    static int defaultValue2 = 0;
    func_0013F9F0(enumField, &defaultValue2);
    enumField->_persistent = false;
    enumField->_getMetaEnumFunction = func_001F0AE0;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 13);
    if (!igMatrixOptStateAttr::_Meta) {
        igMatrixOptStateAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igMatrixOptStateAttr::_Meta;
    field->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 14);
    if (!igEnvironmentMapShader2List::_Meta) {
        igEnvironmentMapShader2List::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igEnvironmentMapShader2List::_Meta;
    field->_construct = true;
    field->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__15igCompiledGraphFv);
#endif

void* igBlendListRecordList::instantiateVtable() {
    igBlendListRecordList* object = new (NULL) igBlendListRecordList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igBlendListRecordList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igBlendListRecordList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igBlendListRecord::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igBlendListRecordList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__21igBlendListRecordListFv);
#endif

igMetaObject* igBlendListRecordList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igBlendListRecord* igBlendListRecord::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igBlendListRecord*)func_0015D620(_Meta, pool);
}

void* igBlendListRecord::instantiateVtable() {
    igBlendListRecord* object = new (NULL) igBlendListRecord;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igBlendListRecord::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igBlendListRecord::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igBlendMatrixPaletteAttr::registerClass, igAttr::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igBlendListRecord", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__17igBlendListRecordFv);
#endif

igMetaObject* igBlendListRecord::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igBlendListRecord_k_attr;
igMetaField* igBlendListRecord_k_fwdPtr;

void igBlendListRecord::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0};
    static const char* names[] = {"_attr", "_fwdPtr"};
    static igMetaField** slots[] = {&igBlendListRecord_k_attr, &igBlendListRecord_k_fwdPtr};
    static int offsets[] = {0x8, 0xC};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;
    igObjectRefMetaField* field2;

    func_0015DB70(meta, factories, 2);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igBlendMatrixPaletteAttr::_Meta) {
        igBlendMatrixPaletteAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igBlendMatrixPaletteAttr::_Meta;
    field->_persistent = false;
    field2 = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igAttr::_Meta) {
        igAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field2->_metaObject = igAttr::_Meta;
    field2->_refCounted = false;
    field2->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__17igBlendListRecordFv);
#endif

igCompileTraversal* igCompileTraversal::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igCompileTraversal*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__18igCompileTraversalFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F1B50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F1BD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F1BE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F1BF0);

void igCompileTraversal::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igCompileTraversal::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igModelViewMatrixAttrList::registerClass, igCompiledTransformList::registerClass, igNonRefCountedMatrixObjectList::registerClass, igAABox::registerClass, igNonRefCountedTransformList::registerClass, igEnvironmentMapShader2List::registerClass, igBlendMatrixPaletteAttrList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igCommonTraversal::arkRegister,
                                     igCommonTraversal::getStaticMeta, getClassMeta,
                                     "igCompileTraversal", 0x208, instantiateVtable, NULL,
                                     arkRegisterFields, func_001F2050, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__18igCompileTraversalFv);
#endif

igMetaObject* igCompileTraversal::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igCompileTraversal_k_mvmList;
igMetaField* igCompileTraversal_k_xformInfoList;
igMetaField* igCompileTraversal_k_moList;
igMetaField* igCompileTraversal_k_containsShader;
igMetaField* igCompileTraversal_k_bound;
igMetaField* igCompileTraversal_k_transformList;
igMetaField* igCompileTraversal_k_isSkin;
igMetaField* igCompileTraversal_k_environmentShader2List;
igMetaField* igCompileTraversal_k_bmpaList;
igMetaField* igCompileTraversal_k_jointChainCount;
igMetaField* igCompileTraversal_k_jointBaseMvmIndex;
igMetaField* igCompileTraversal_k_currentBoneIndex;

void igCompileTraversal::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0012FF10, func_0011EDB0, func_0011EDB0, func_0012FF10, func_0011EDB0, func_0011EDB0, func_001252B0, func_001252B0, func_001252B0};
    static const char* names[] = {"_mvmList", "_xformInfoList", "_moList", "_containsShader", "_bound", "_transformList", "_isSkin", "_environmentShader2List", "_bmpaList", "_jointChainCount", "_jointBaseMvmIndex", "_currentBoneIndex"};
    static igMetaField** slots[] = {&igCompileTraversal_k_mvmList, &igCompileTraversal_k_xformInfoList, &igCompileTraversal_k_moList, &igCompileTraversal_k_containsShader, &igCompileTraversal_k_bound, &igCompileTraversal_k_transformList, &igCompileTraversal_k_isSkin, &igCompileTraversal_k_environmentShader2List, &igCompileTraversal_k_bmpaList, &igCompileTraversal_k_jointChainCount, &igCompileTraversal_k_jointBaseMvmIndex, &igCompileTraversal_k_currentBoneIndex};
    static int offsets[] = {0x1D8, 0x1DC, 0x1E0, 0x1E4, 0x1E8, 0x1EC, 0x1F0, 0x1F4, 0x1F8, 0x1FC, 0x200, 0x204};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 12);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igModelViewMatrixAttrList::_Meta) {
        igModelViewMatrixAttrList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igModelViewMatrixAttrList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igCompiledTransformList::_Meta) {
        igCompiledTransformList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igCompiledTransformList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igNonRefCountedMatrixObjectList::_Meta) {
        igNonRefCountedMatrixObjectList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNonRefCountedMatrixObjectList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    func_0015DB30(meta, first + 3)->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 4);
    if (!igAABox::_Meta) {
        igAABox::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAABox::_Meta;
    field->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 5);
    if (!igNonRefCountedTransformList::_Meta) {
        igNonRefCountedTransformList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNonRefCountedTransformList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    func_0015DB30(meta, first + 6)->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 7);
    if (!igEnvironmentMapShader2List::_Meta) {
        igEnvironmentMapShader2List::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igEnvironmentMapShader2List::_Meta;
    field->_construct = true;
    field->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 8);
    if (!igBlendMatrixPaletteAttrList::_Meta) {
        igBlendMatrixPaletteAttrList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igBlendMatrixPaletteAttrList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    func_0015DB30(meta, first + 9)->_persistent = false;
    func_0015DB30(meta, first + 10)->_persistent = false;
    func_0015DB30(meta, first + 11)->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
    func_0015E080(func_001F2080);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__18igCompileTraversalFv);
#endif

void func_001F2050() {
    func_0020BCD0();
    func_0015E090(func_0020BCC0);
}

void func_001F2080() {
    func_0020BD00();
}

void* igCompiledTransformList::instantiateVtable() {
    igCompiledTransformList* object = new (NULL) igCompiledTransformList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igCompiledTransformList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igCompiledTransformList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igCompiledTransform::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igCompiledTransformList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__23igCompiledTransformListFv);
#endif

igMetaObject* igCompiledTransformList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igCompiledTransform* igCompiledTransform::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igCompiledTransform*)func_0015D620(_Meta, pool);
}

void* igCompiledTransform::instantiateVtable() {
    igCompiledTransform* object = new (NULL) igCompiledTransform;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igCompiledTransform::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igCompiledTransform::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igTransformSource::registerClass, igStringObj::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igCompiledTransform", 0x24, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__19igCompiledTransformFv);
#endif

igMetaObject* igCompiledTransform::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igCompiledTransform_k_parentIdx;
igMetaField* igCompiledTransform_k_source;
igMetaField* igCompiledTransform_k_moIdx;
igMetaField* igCompiledTransform_k_invJoint;
igMetaField* igCompiledTransform_k_name;
igMetaField* igCompiledTransform_k_isNode;
igMetaField* igCompiledTransform_k_isJointChainStart;
igMetaField* igCompiledTransform_k_boneIndex;

void igCompiledTransform::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0, func_0011EDB0, func_001252B0, func_0011D500, func_0011EDB0, func_0012FF10, func_0012FF10, func_001252B0};
    static const char* names[] = {"_parentIdx", "_source", "_moIdx", "_invJoint", "_name", "_isNode", "_isJointChainStart", "_boneIndex"};
    static igMetaField** slots[] = {&igCompiledTransform_k_parentIdx, &igCompiledTransform_k_source, &igCompiledTransform_k_moIdx, &igCompiledTransform_k_invJoint, &igCompiledTransform_k_name, &igCompiledTransform_k_isNode, &igCompiledTransform_k_isJointChainStart, &igCompiledTransform_k_boneIndex};
    static int offsets[] = {0x8, 0xC, 0x10, 0x14, 0x18, 0x1C, 0x1D, 0x20};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;
    igMetaField* baseField;

    func_0015DB70(meta, factories, 8);
    func_0015DB30(meta, first)->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igTransformSource::_Meta) {
        igTransformSource::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igTransformSource::_Meta;
    field->_persistent = false;
    baseField = func_0015DB30(meta, first + 2);
    func_0014CB20(baseField, -1);
    baseField->_persistent = false;
    func_0015DB30(meta, first + 3)->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 4);
    if (!igStringObj::_Meta) {
        igStringObj::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igStringObj::_Meta;
    field->_construct = true;
    field->_persistent = false;
    baseField = func_0015DB30(meta, first + 5);
    func_001375E0(baseField, true);
    baseField->_persistent = false;
    func_0015DB30(meta, first + 6)->_persistent = false;
    func_0015DB30(meta, first + 7)->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__19igCompiledTransformFv);
#endif

igCommonTraversal* func_001F2690(igMemoryPool* pool) {
    igCommonTraversal::registerClass();
    return (igCommonTraversal*)func_0015D620(igCommonTraversal::_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__17igCommonTraversalFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F2980);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F2990);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F29A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F29B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F29C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F29D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F29E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F29F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F2A00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F2A10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F2A20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F2A30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F2A40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F2A50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F2A60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F2A70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F2A80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F2A90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F2AA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F2AB0);

void igCommonTraversal::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igCommonTraversal::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAttrStackManager::registerClass, igTransformStack::registerClass, func_00191EC0, igCapabilityManager::registerClass, igAttrDefaultManager::registerClass, igNonRefCountedAttrList::registerClass, igSorter::registerClass, igModelViewMatrixAttrPool::registerClass, igTimeAttrPool::registerClass, igVertexBlendMatrixAttrPool::registerClass, igTextureMatrixAttrPool::registerClass, igVertexBlendMatrixListAttrPool::registerClass, igMatrixObjectPool::registerClass, igProjectionMatrixAttrPool::registerClass, igMatrixOptStateAttr::registerClass, igNormalizeNormalsStateAttr::registerClass, igLongStack::registerClass, igNonRefCountedMatrixObjectList::registerClass, igNonRefCountedTransformList::registerClass, igIntList::registerClass, igStringObjList::registerClass, igNodeListList::registerClass, igBlendMatricesAttrPool::registerClass, igTimeAttr::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igTraversal::arkRegister,
                                     igTraversal::getStaticMeta, getClassMeta, "igCommonTraversal",
                                     0x1D8, instantiateVtable, NULL, arkRegisterFields,
                                     func_001F36F0, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__17igCommonTraversalFv);
#endif

igMetaObject* igCommonTraversal::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igCommonTraversal_k_attrStack;
igMetaField* igCommonTraversal_k_transformStack;
igMetaField* igCommonTraversal_k_vc;
igMetaField* igCommonTraversal_k_capabilityManager;
igMetaField* igCommonTraversal_k_defaultManager;
igMetaField* igCommonTraversal_k_flushedAttrs;
igMetaField* igCommonTraversal_k_sorter;
igMetaField* igCommonTraversal_k_matrixPool;
igMetaField* igCommonTraversal_k_timePool;
igMetaField* igCommonTraversal_k_blendMatrixPool;
igMetaField* igCommonTraversal_k_texMatPool;
igMetaField* igCommonTraversal_k_vertexBlendMatListPool;
igMetaField* igCommonTraversal_k_matrixObjectPool;
igMetaField* igCommonTraversal_k_projectionMatrixPool;
igMetaField* igCommonTraversal_k_viewMat;
igMetaField* igCommonTraversal_k_viewMatInv;
igMetaField* igCommonTraversal_k_modeMask;
igMetaField* igCommonTraversal_k_matrixOptimization;
igMetaField* igCommonTraversal_k_normalizeNormalsEnable;
igMetaField* igCommonTraversal_k_timeStack;
igMetaField* igCommonTraversal_k_matrixObjectList;
igMetaField* igCommonTraversal_k_timeLongBuf;
igMetaField* igCommonTraversal_k_timeBuffered;
igMetaField* igCommonTraversal_k_boneMatrixPaletteList;
igMetaField* igCommonTraversal_k_blendMatrixPaletteList;
igMetaField* igCommonTraversal_k_blendMatrixPaletteLengths;
igMetaField* igCommonTraversal_k_segmentOverrideNames;
igMetaField* igCommonTraversal_k_segmentOverrideStacks;
igMetaField* igCommonTraversal_k_blendMatricesAttrPool;
igMetaField* igCommonTraversal_k_projMat;
igMetaField* igCommonTraversal_k_defaultTimeAttr;
igMetaField* igCommonTraversal_k_jointChainCount;
igMetaField* igCommonTraversal_k_jointMvmBase;
igMetaField* igCommonTraversal_k_jointMvmInverseBase;
igMetaField* igCommonTraversal_k_jointGraphRootTraversed;

void igCommonTraversal::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, (igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool, (igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool, func_001252B0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, func_0012FF10, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, (igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool, func_0011EDB0, func_001252B0, (igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool, (igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool, func_0012FF10};
    static const char* names[] = {"_attrStack", "_transformStack", "_vc", "_capabilityManager", "_defaultManager", "_flushedAttrs", "_sorter", "_matrixPool", "_timePool", "_blendMatrixPool", "_texMatPool", "_vertexBlendMatListPool", "_matrixObjectPool", "_projectionMatrixPool", "_viewMat", "_viewMatInv", "_modeMask", "_matrixOptimization", "_normalizeNormalsEnable", "_timeStack", "_matrixObjectList", "_timeLongBuf", "_timeBuffered", "_boneMatrixPaletteList", "_blendMatrixPaletteList", "_blendMatrixPaletteLengths", "_segmentOverrideNames", "_segmentOverrideStacks", "_blendMatricesAttrPool", "_projMat", "_defaultTimeAttr", "_jointChainCount", "_jointMvmBase", "_jointMvmInverseBase", "_jointGraphRootTraversed"};
    static igMetaField** slots[] = {&igCommonTraversal_k_attrStack, &igCommonTraversal_k_transformStack, &igCommonTraversal_k_vc, &igCommonTraversal_k_capabilityManager, &igCommonTraversal_k_defaultManager, &igCommonTraversal_k_flushedAttrs, &igCommonTraversal_k_sorter, &igCommonTraversal_k_matrixPool, &igCommonTraversal_k_timePool, &igCommonTraversal_k_blendMatrixPool, &igCommonTraversal_k_texMatPool, &igCommonTraversal_k_vertexBlendMatListPool, &igCommonTraversal_k_matrixObjectPool, &igCommonTraversal_k_projectionMatrixPool, &igCommonTraversal_k_viewMat, &igCommonTraversal_k_viewMatInv, &igCommonTraversal_k_modeMask, &igCommonTraversal_k_matrixOptimization, &igCommonTraversal_k_normalizeNormalsEnable, &igCommonTraversal_k_timeStack, &igCommonTraversal_k_matrixObjectList, &igCommonTraversal_k_timeLongBuf, &igCommonTraversal_k_timeBuffered, &igCommonTraversal_k_boneMatrixPaletteList, &igCommonTraversal_k_blendMatrixPaletteList, &igCommonTraversal_k_blendMatrixPaletteLengths, &igCommonTraversal_k_segmentOverrideNames, &igCommonTraversal_k_segmentOverrideStacks, &igCommonTraversal_k_blendMatricesAttrPool, &igCommonTraversal_k_projMat, &igCommonTraversal_k_defaultTimeAttr, &igCommonTraversal_k_jointChainCount, &igCommonTraversal_k_jointMvmBase, &igCommonTraversal_k_jointMvmInverseBase, &igCommonTraversal_k_jointGraphRootTraversed};
    static int offsets[] = {0x34, 0x38, 0x3C, 0x20, 0x24, 0x40, 0x44, 0x48, 0x4C, 0x50, 0x54, 0x58, 0x5C, 0x60, 0x64, 0xA4, 0xE4, 0xE8, 0xEC, 0xF0, 0xF4, 0x28, 0x30, 0xF8, 0xFC, 0x100, 0x104, 0x108, 0x10C, 0x110, 0x150, 0x154, 0x158, 0x198, 0x31};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 35);
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igAttrStackManager::_Meta) {
        igAttrStackManager::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAttrStackManager::_Meta;
    field->_construct = true;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igTransformStack::_Meta) {
        igTransformStack::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igTransformStack::_Meta;
    field->_construct = true;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igVisualContext::_Meta) {
        igVisualContext::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVisualContext::_Meta;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 3);
    if (!igCapabilityManager::_Meta) {
        igCapabilityManager::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igCapabilityManager::_Meta;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 4);
    if (!igAttrDefaultManager::_Meta) {
        igAttrDefaultManager::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAttrDefaultManager::_Meta;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 5);
    if (!igNonRefCountedAttrList::_Meta) {
        igNonRefCountedAttrList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNonRefCountedAttrList::_Meta;
    field->_construct = true;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 6);
    if (!igSorter::_Meta) {
        igSorter::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igSorter::_Meta;
    field->_construct = true;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 7);
    if (!igModelViewMatrixAttrPool::_Meta) {
        igModelViewMatrixAttrPool::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igModelViewMatrixAttrPool::_Meta;
    field->_construct = true;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 8);
    if (!igTimeAttrPool::_Meta) {
        igTimeAttrPool::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igTimeAttrPool::_Meta;
    field->_construct = true;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 9);
    if (!igVertexBlendMatrixAttrPool::_Meta) {
        igVertexBlendMatrixAttrPool::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVertexBlendMatrixAttrPool::_Meta;
    field->_construct = true;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 10);
    if (!igTextureMatrixAttrPool::_Meta) {
        igTextureMatrixAttrPool::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igTextureMatrixAttrPool::_Meta;
    field->_construct = true;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 11);
    if (!igVertexBlendMatrixListAttrPool::_Meta) {
        igVertexBlendMatrixListAttrPool::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVertexBlendMatrixListAttrPool::_Meta;
    field->_construct = true;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 12);
    if (!igMatrixObjectPool::_Meta) {
        igMatrixObjectPool::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igMatrixObjectPool::_Meta;
    field->_construct = true;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 13);
    if (!igProjectionMatrixAttrPool::_Meta) {
        igProjectionMatrixAttrPool::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igProjectionMatrixAttrPool::_Meta;
    field->_construct = true;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 14);
    {
    {
    func_001D5D70(baseField, func_00103A30(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f), igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    }
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 15);
    {
    {
    func_001D5D70(baseField, func_00103A30(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f), igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    }
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 17);
    if (!igMatrixOptStateAttr::_Meta) {
        igMatrixOptStateAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igMatrixOptStateAttr::_Meta;
    field->_construct = true;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 18);
    if (!igNormalizeNormalsStateAttr::_Meta) {
        igNormalizeNormalsStateAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNormalizeNormalsStateAttr::_Meta;
    field->_construct = true;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 19);
    if (!igLongStack::_Meta) {
        igLongStack::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igLongStack::_Meta;
    field->_construct = true;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 20);
    if (!igNonRefCountedMatrixObjectList::_Meta) {
        igNonRefCountedMatrixObjectList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNonRefCountedMatrixObjectList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 21);
    func_0014DDE0(baseField, -1);
    baseField->_persistent = false;
    func_0015DB30(meta, first + 22)->_persistent = false;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 23);
    if (!igNonRefCountedTransformList::_Meta) {
        igNonRefCountedTransformList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNonRefCountedTransformList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 24);
    if (!igNonRefCountedTransformList::_Meta) {
        igNonRefCountedTransformList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNonRefCountedTransformList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 25);
    if (!igIntList::_Meta) {
        igIntList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igIntList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 26);
    if (!igStringObjList::_Meta) {
        igStringObjList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igStringObjList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 27);
    if (!igNodeListList::_Meta) {
        igNodeListList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNodeListList::_Meta;
    field->_construct = true;
    field->_persistent = false;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 28);
    if (!igBlendMatricesAttrPool::_Meta) {
        igBlendMatricesAttrPool::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igBlendMatricesAttrPool::_Meta;
    field->_construct = true;
    field->_persistent = false;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 29);
    {
    {
    func_001D5D70(baseField, func_00103A30(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f), igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    }
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 30);
    if (!igTimeAttr::_Meta) {
        igTimeAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igTimeAttr::_Meta;
    field->_construct = true;
    func_0015DB30(meta, first + 31)->_persistent = false;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 32);
    {
    {
    func_001D5D70(baseField, func_00103A30(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f), igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    }
    baseField->_persistent = false;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 33);
    {
    {
    func_001D5D70(baseField, func_00103A30(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f), igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    }
    baseField->_persistent = false;
    func_0015DB30(meta, first + 34)->_persistent = false;
    }
    func_0015DBF0(meta, names, slots, offsets, first);
    func_0015E080(func_001F3720);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__17igCommonTraversalFv);
#endif

void func_001F36F0() {
    func_002076C0();
    func_0015E090(func_00207360);
}

void func_001F3720() {
    func_00207720();
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__8igCameraFv);

void igCamera::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igCamera::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igNode::arkRegister, igNode::getStaticMeta, getClassMeta,
                                     "igCamera", 0x38, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__8igCameraFv);
#endif

igMetaObject* igCamera::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igCamera_k_cameraType;
igMetaField* igCamera_k_horizontalFieldOfView;
igMetaField* igCamera_k_nearPlane;
igMetaField* igCamera_k_farPlane;
igMetaField* igCamera_k_deadfield1;
igMetaField* igCamera_k_deadfield2;
igMetaField* igCamera_k_deadfield3;

void igCamera::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00128E30, func_00127010, func_00127010, func_00127010, func_0012FF10, func_00127010, func_00127010};
    static const char* names[] = {"_cameraType", "_horizontalFieldOfView", "_nearPlane", "_farPlane", "_deadfield1", "_deadfield2", "_deadfield3"};
    static igMetaField** slots[] = {&igCamera_k_cameraType, &igCamera_k_horizontalFieldOfView, &igCamera_k_nearPlane, &igCamera_k_farPlane, &igCamera_k_deadfield1, &igCamera_k_deadfield2, &igCamera_k_deadfield3};
    static int offsets[] = {0x1C, 0x2C, 0x30, 0x34, 0x20, 0x24, 0x28};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igEnumMetaField* enumField;

    func_0015DB70(meta, factories, 7);
    enumField = (igEnumMetaField*)func_0015DB30(meta, first);
    static int defaultValue1 = 0;
    func_0013F9F0(enumField, &defaultValue1);
    enumField->_getMetaEnumFunction = func_001F39F0;
    func_001465F0(func_0015DB30(meta, first + 1), 45.0f);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__8igCameraFv);
#endif

#ifdef NON_MATCHING
static igMetaEnum* sCameratypeMetaEnum;

/* getMetaEnum of CameraType. */
extern "C" igMetaEnum* func_001F39F0() {
    static const char* names[] = {
        "CameraPoint",
        "CameraTarget",
    };
    static int values[] = {
        igCamera::CameraPoint,
        igCamera::CameraTarget,
    };
    if (!sCameratypeMetaEnum) {
        sCameratypeMetaEnum = func_0015BF90("CameraType", names, values, 2);
    }
    return sCameratypeMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F39F0);
#endif

igBoundingBoxesMaker* igBoundingBoxesMaker::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igBoundingBoxesMaker*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__20igBoundingBoxesMakerFv);

void igBoundingBoxesMaker::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igBoundingBoxesMaker::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAABox::registerClass, igObjectStringMap::registerClass, igStringObj::registerClass, igMetaObjectList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igBoundingBoxesMaker", 0x28, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__20igBoundingBoxesMakerFv);
#endif

igMetaObject* igBoundingBoxesMaker::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igBoundingBoxesMaker_k_time;
igMetaField* igBoundingBoxesMaker_k_useWholeAnimation;
igMetaField* igBoundingBoxesMaker_k_setBoundingBoxes;
igMetaField* igBoundingBoxesMaker_k_skinnedBox;
igMetaField* igBoundingBoxesMaker_k_bboxList;
igMetaField* igBoundingBoxesMaker_k_preserveActorBoxes;
igMetaField* igBoundingBoxesMaker_k_exclusionList;
igMetaField* igBoundingBoxesMaker_k_metaObjectList;

void igBoundingBoxesMaker::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)igLongMetaField::instantiateFromPool, func_0012FF10, func_0012FF10, func_0011EDB0, func_0011EDB0, func_0012FF10, func_0011EDB0, func_0011EDB0};
    static const char* names[] = {"_time", "_useWholeAnimation", "_setBoundingBoxes", "_skinnedBox", "_bboxList", "_preserveActorBoxes", "_exclusionList", "_metaObjectList"};
    static igMetaField** slots[] = {&igBoundingBoxesMaker_k_time, &igBoundingBoxesMaker_k_useWholeAnimation, &igBoundingBoxesMaker_k_setBoundingBoxes, &igBoundingBoxesMaker_k_skinnedBox, &igBoundingBoxesMaker_k_bboxList, &igBoundingBoxesMaker_k_preserveActorBoxes, &igBoundingBoxesMaker_k_exclusionList, &igBoundingBoxesMaker_k_metaObjectList};
    static int offsets[] = {0x8, 0x10, 0x11, 0x14, 0x18, 0x1C, 0x20, 0x24};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 8);
    func_0014DDE0(func_0015DB30(meta, first), -1);
    func_001375E0(func_0015DB30(meta, first + 1), true);
    func_001375E0(func_0015DB30(meta, first + 2), true);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 3);
    if (!igAABox::_Meta) {
        igAABox::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAABox::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 4);
    if (!igObjectStringMap::_Meta) {
        igObjectStringMap::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igObjectStringMap::_Meta;
    func_001375E0(func_0015DB30(meta, first + 5), true);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 6);
    if (!igStringObj::_Meta) {
        igStringObj::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igStringObj::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 7);
    if (!igMetaObjectList::_Meta) {
        igMetaObjectList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igMetaObjectList::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__20igBoundingBoxesMakerFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__19igBlendMatrixSelectFv);

void igBlendMatrixSelect::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igBlendMatrixSelect::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igIntList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igAttrSet::arkRegister,
                                     igAttrSet::getStaticMeta, getClassMeta, "igBlendMatrixSelect",
                                     0xAC, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__19igBlendMatrixSelectFv);
#endif

igMetaObject* igBlendMatrixSelect::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igBlendMatrixSelect_k_blendMatrixIndices;
igMetaField* igBlendMatrixSelect_k_skeletonTransform;
igMetaField* igBlendMatrixSelect_k_skeletonInverseTransform;

void igBlendMatrixSelect::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, (igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool, (igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool};
    static const char* names[] = {"_blendMatrixIndices", "_skeletonTransform", "_skeletonInverseTransform"};
    static igMetaField** slots[] = {&igBlendMatrixSelect_k_blendMatrixIndices, &igBlendMatrixSelect_k_skeletonTransform, &igBlendMatrixSelect_k_skeletonInverseTransform};
    static int offsets[] = {0x28, 0x2C, 0x6C};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 3);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igIntList::_Meta) {
        igIntList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igIntList::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__19igBlendMatrixSelectFv);
#endif

void* igBitMask::instantiateVtable() {
    igBitMask* object = new (NULL) igBitMask;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igBitMask::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igBitMask::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igUnsignedIntList::arkRegister,
                                     igUnsignedIntList::getStaticMeta, getClassMeta, "igBitMask",
                                     0x18, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__9igBitMaskFv);
#endif

igMetaObject* igBitMask::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igBitMask_k_bitCount;

void igBitMask::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00117A90};
    static const char* names[] = {"_bitCount"};
    static igMetaField** slots[] = {&igBitMask_k_bitCount};
    static int offsets[] = {0x14};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__9igBitMaskFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__11igBillboardFv);

void igBillboard::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igBillboard::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igModelViewMatrixAttr::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igGroup::arkRegister, igGroup::getStaticMeta, getClassMeta,
                                     "igBillboard", 0x40, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__11igBillboardFv);
#endif

igMetaObject* igBillboard::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igBillboard_k_mode;
igMetaField* igBillboard_k_axis;
igMetaField* igBillboard_k_origin;
igMetaField* igBillboard_k_mvm;

void igBillboard::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0, (igMetaFieldFactory)igVec3fMetaField::instantiateFromPool, (igMetaFieldFactory)igVec3fMetaField::instantiateFromPool, func_0011EDB0};
    static const char* names[] = {"_mode", "_axis", "_origin", "_mvm"};
    static igMetaField** slots[] = {&igBillboard_k_mode, &igBillboard_k_axis, &igBillboard_k_origin, &igBillboard_k_mvm};
    static int offsets[] = {0x20, 0x24, 0x30, 0x3C};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igMetaField* baseField;
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 4);
    baseField = func_0015DB30(meta, first + 1);
    igVec3f defaultValue1;
    defaultValue1.x = 0.0f;
    defaultValue1.y = 0.0f;
    defaultValue1.z = 1.0f;
    func_001D7C70(baseField, &defaultValue1);
    baseField = func_0015DB30(meta, first + 2);
    igVec3f defaultValue2;
    defaultValue2.x = 0.0f;
    defaultValue2.y = 0.0f;
    defaultValue2.z = 0.0f;
    func_001D7C70(baseField, &defaultValue2);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 3);
    if (!igModelViewMatrixAttr::_Meta) {
        igModelViewMatrixAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igModelViewMatrixAttr::_Meta;
    field->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__11igBillboardFv);
#endif

igNonRefCountedAttrStackManagerList* igNonRefCountedAttrStackManagerList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igNonRefCountedAttrStackManagerList*)func_0015D620(_Meta, pool);
}

void* igNonRefCountedAttrStackManagerList::instantiateVtable() {
    igNonRefCountedAttrStackManagerList* object = new (NULL) igNonRefCountedAttrStackManagerList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igNonRefCountedAttrStackManagerList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igNonRefCountedAttrStackManagerList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAttrStackManager::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igNonRefCountedObjectList::arkRegister,
                                     igNonRefCountedObjectList::getStaticMeta, getClassMeta,
                                     "igNonRefCountedAttrStackManagerList", 0x14,
                                     instantiateVtable, NULL, NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__35igNonRefCountedAttrStackManagerListFv);
#endif

igMetaObject* igNonRefCountedAttrStackManagerList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__18igAttrStackManagerFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F4A30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F4AB0);

void igAttrStackManager::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAttrStackManager::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAttrStackList::registerClass, igAttrList::registerClass, igIntList::registerClass, igNonRefCountedAttrList::registerClass, igIntList::registerClass, igCapabilityManager::registerClass, igAttrDefaultManager::registerClass, igLightStateAttrPool::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igAttrStackManager", 0x4C, instantiateVtable, NULL,
                                     arkRegisterFields, func_001F5080, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__18igAttrStackManagerFv);
#endif

igMetaObject* igAttrStackManager::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igAttrStackManager_k_numAttrStacks;
igMetaField* igAttrStackManager_k_attrStacks;
igMetaField* igAttrStackManager_k_attrDefaults;
igMetaField* igAttrStackManager_k_attrIncrementalUpdateList;
igMetaField* igAttrStackManager_k_attrRootUpdateList;
igMetaField* igAttrStackManager_k_nextAttrUpdateList;
igMetaField* igAttrStackManager_k_lightAttrAddrs;
igMetaField* igAttrStackManager_k_lightAttrStackAddrs;
igMetaField* igAttrStackManager_k_updateLightAttrs;
igMetaField* igAttrStackManager_k_popProcData;
igMetaField* igAttrStackManager_k_capabilityManager;
igMetaField* igAttrStackManager_k_defaultManager;
igMetaField* igAttrStackManager_k_simpleLightMgr;
igMetaField* igAttrStackManager_k_lightDisableAttrPool;
igMetaField* igAttrStackManager_k_stackChanged;
igMetaField* igAttrStackManager_k_attrStackIndexTable;
igMetaField* igAttrStackManager_k_attrStackIndexTableSize;

void igAttrStackManager::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011D500, func_0011EDB0, func_0011EDB0, func_0012FF10, func_0011EDB0, func_0012FF10, func_00121250, func_001252B0};
    static const char* names[] = {"_numAttrStacks", "_attrStacks", "_attrDefaults", "_attrIncrementalUpdateList", "_attrRootUpdateList", "_nextAttrUpdateList", "_lightAttrAddrs", "_lightAttrStackAddrs", "_updateLightAttrs", "_popProcData", "_capabilityManager", "_defaultManager", "_simpleLightMgr", "_lightDisableAttrPool", "_stackChanged", "_attrStackIndexTable", "_attrStackIndexTableSize"};
    static igMetaField** slots[] = {&igAttrStackManager_k_numAttrStacks, &igAttrStackManager_k_attrStacks, &igAttrStackManager_k_attrDefaults, &igAttrStackManager_k_attrIncrementalUpdateList, &igAttrStackManager_k_attrRootUpdateList, &igAttrStackManager_k_nextAttrUpdateList, &igAttrStackManager_k_lightAttrAddrs, &igAttrStackManager_k_lightAttrStackAddrs, &igAttrStackManager_k_updateLightAttrs, &igAttrStackManager_k_popProcData, &igAttrStackManager_k_capabilityManager, &igAttrStackManager_k_defaultManager, &igAttrStackManager_k_simpleLightMgr, &igAttrStackManager_k_lightDisableAttrPool, &igAttrStackManager_k_stackChanged, &igAttrStackManager_k_attrStackIndexTable, &igAttrStackManager_k_attrStackIndexTableSize};
    static int offsets[] = {0xC, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38, 0x3C, 0x40, 0x8, 0x44, 0x48};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;
    igMemoryRefMetaField* memField;

    func_0015DB70(meta, factories, 17);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igAttrStackList::_Meta) {
        igAttrStackList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAttrStackList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igAttrList::_Meta) {
        igAttrList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAttrList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 3);
    if (!igIntList::_Meta) {
        igIntList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igIntList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 4);
    if (!igIntList::_Meta) {
        igIntList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igIntList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 5);
    if (!igIntList::_Meta) {
        igIntList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igIntList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 6);
    if (!igNonRefCountedAttrList::_Meta) {
        igNonRefCountedAttrList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNonRefCountedAttrList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 7);
    if (!igIntList::_Meta) {
        igIntList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igIntList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 8);
    if (!igNonRefCountedAttrList::_Meta) {
        igNonRefCountedAttrList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNonRefCountedAttrList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 10);
    if (!igCapabilityManager::_Meta) {
        igCapabilityManager::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igCapabilityManager::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 11);
    if (!igAttrDefaultManager::_Meta) {
        igAttrDefaultManager::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAttrDefaultManager::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 13);
    if (!igLightStateAttrPool::_Meta) {
        igLightStateAttrPool::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igLightStateAttrPool::_Meta;
    field->_construct = true;
    memField = (igMemoryRefMetaField*)func_0015DB30(meta, first + 15);
    if (!D_0046FCC8) {
        igIntMetaField::registerClass();
    }
    memField->_memType = D_0046FCC8;
    memField->_destruct = true;
    memField->_releaseOnCopy = true;
    memField->_releaseOnReset = true;
    func_0015DBF0(meta, names, slots, offsets, first);
    func_0015E080(func_001F5090);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__18igAttrStackManagerFv);
#endif

extern "C" void func_001F5080() {
    func_0015E090(func_00200570);
}

void func_001F5090() {
    func_00200510();
}

void* igAttrStackList::instantiateVtable() {
    igAttrStackList* object = new (NULL) igAttrStackList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igAttrStackList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAttrStackList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAttrStack::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igAttrStackList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__15igAttrStackListFv);
#endif

igMetaObject* igAttrStackList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igAttrStack* igAttrStack::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAttrStack*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__11igAttrStackFv);

void igAttrStack::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAttrStack::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAttr::registerClass, igAttr::registerClass, igRenderPackage::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igNonRefCountedObjectStack::arkRegister,
                                     igNonRefCountedObjectStack::getStaticMeta, getClassMeta,
                                     "igAttrStack", 0x34, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__11igAttrStackFv);
#endif

igMetaObject* igAttrStack::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igAttrStack_k_default;
igMetaField* igAttrStack_k_cachedOverride;
igMetaField* igAttrStack_k_popProc;
igMetaField* igAttrStack_k_hasChangedFromLastIncrementalFlush;
igMetaField* igAttrStack_k_lastIncrementalFlushedAttr;
igMetaField* igAttrStack_k_hasChangedFromRoot;
igMetaField* igAttrStack_k_lastFlushedAttr;
igMetaField* igAttrStack_k_cachedRenderPackage;

void igAttrStack::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_001252B0, func_0011D500, func_0012FF10, func_0011EDB0, func_0012FF10, func_0011EDB0, func_0011EDB0};
    static const char* names[] = {"_default", "_cachedOverride", "_popProc", "_hasChangedFromLastIncrementalFlush", "_lastIncrementalFlushedAttr", "_hasChangedFromRoot", "_lastFlushedAttr", "_cachedRenderPackage"};
    static igMetaField** slots[] = {&igAttrStack_k_default, &igAttrStack_k_cachedOverride, &igAttrStack_k_popProc, &igAttrStack_k_hasChangedFromLastIncrementalFlush, &igAttrStack_k_lastIncrementalFlushedAttr, &igAttrStack_k_hasChangedFromRoot, &igAttrStack_k_lastFlushedAttr, &igAttrStack_k_cachedRenderPackage};
    static int offsets[] = {0x14, 0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C, 0x30};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 8);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igAttr::_Meta) {
        igAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAttr::_Meta;
    func_0014CB20(func_0015DB30(meta, first + 1), -1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 4);
    if (!igAttr::_Meta) {
        igAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAttr::_Meta;
    field->_refCounted = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 6);
    if (!igAttr::_Meta) {
        igAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAttr::_Meta;
    field->_refCounted = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 7);
    if (!igRenderPackage::_Meta) {
        igRenderPackage::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igRenderPackage::_Meta;
    field->_refCounted = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__11igAttrStackFv);
#endif

igAttrSet* igAttrSet::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAttrSet*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__9igAttrSetFv);

void igAttrSet::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAttrSet::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAttrList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igGroup::arkRegister, igGroup::getStaticMeta, getClassMeta,
                                     "igAttrSet", 0x28, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__9igAttrSetFv);
#endif

igMetaObject* igAttrSet::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igAttrSet_k_attributes;
igMetaField* igAttrSet_k_trigger;

void igAttrSet::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0012FF10};
    static const char* names[] = {"_attributes", "_trigger"};
    static igMetaField** slots[] = {&igAttrSet_k_attributes, &igAttrSet_k_trigger};
    static int offsets[] = {0x20, 0x24};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 2);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igAttrList::_Meta) {
        igAttrList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAttrList::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__9igAttrSetFv);
#endif

void* igAppearanceList::instantiateVtable() {
    igAppearanceList* object = new (NULL) igAppearanceList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igAppearanceList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAppearanceList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAppearance::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igAppearanceList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__16igAppearanceListFv);
#endif

igMetaObject* igAppearanceList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igAppearance* igAppearance::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAppearance*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__12igAppearanceFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F5CD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F5D50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F5DD0);

void igAppearance::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAppearance::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igSkin::registerClass, igSkinList::registerClass, igModelViewMatrixBoneSelectList::registerClass, igStringObjList::registerClass, igNodeList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta, "igAppearance",
                                     0x20, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__12igAppearanceFv);
#endif

igMetaObject* igAppearance::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igAppearance_k_skin;
igMetaField* igAppearance_k_attachedSkins;
igMetaField* igAppearance_k_attachedGraphs;
igMetaField* igAppearance_k_segmentOverrideNameList;
igMetaField* igAppearance_k_segmentOverrideGraphList;

void igAppearance::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0};
    static const char* names[] = {"_skin", "_attachedSkins", "_attachedGraphs", "_segmentOverrideNameList", "_segmentOverrideGraphList"};
    static igMetaField** slots[] = {&igAppearance_k_skin, &igAppearance_k_attachedSkins, &igAppearance_k_attachedGraphs, &igAppearance_k_segmentOverrideNameList, &igAppearance_k_segmentOverrideGraphList};
    static int offsets[] = {0xC, 0x10, 0x14, 0x18, 0x1C};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 5);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igSkin::_Meta) {
        igSkin::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igSkin::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igSkinList::_Meta) {
        igSkinList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igSkinList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igModelViewMatrixBoneSelectList::_Meta) {
        igModelViewMatrixBoneSelectList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igModelViewMatrixBoneSelectList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 3);
    if (!igStringObjList::_Meta) {
        igStringObjList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igStringObjList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 4);
    if (!igNodeList::_Meta) {
        igNodeList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNodeList::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__12igAppearanceFv);
#endif

void igAnimationSystem::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAnimationSystem::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationHierarchy::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(true, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta,
                                     "igAnimationSystem", 0x10, NULL, NULL, arkRegisterFields,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__17igAnimationSystemFv);
#endif

igMetaObject* igAnimationSystem::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igAnimationSystem_k_animHierarchy;

void igAnimationSystem::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_animHierarchy"};
    static igMetaField** slots[] = {&igAnimationSystem_k_animHierarchy};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igAnimationHierarchy::_Meta) {
        igAnimationHierarchy::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAnimationHierarchy::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__17igAnimationSystemFv);
#endif

igAnimationStatePool* igAnimationStatePool::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAnimationStatePool*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__20igAnimationStatePoolFv);

void igAnimationStatePool::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAnimationStatePool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationState::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igObjectPool::arkRegister,
                                     igObjectPool::getStaticMeta, getClassMeta,
                                     "igAnimationStatePool", 0x20, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__20igAnimationStatePoolFv);
#endif

igMetaObject* igAnimationStatePool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igAnimationStateList::instantiateVtable() {
    igAnimationStateList* object = new (NULL) igAnimationStateList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igAnimationStateList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAnimationStateList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationState::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igAnimationStateList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__20igAnimationStateListFv);
#endif

igMetaObject* igAnimationStateList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
static igMetaEnum* sStatusMetaEnum;

/* getMetaEnum of Status. */
extern "C" igMetaEnum* func_001F6790() {
    static const char* names[] = {
        "kPlaying",
        "kPaused",
        "kAwaitingTransitionPoint",
        "kFinished",
    };
    static int values[] = {
        igAnimationState::kPlaying,
        igAnimationState::kPaused,
        igAnimationState::kAwaitingTransitionPoint,
        igAnimationState::kFinished,
    };
    if (!sStatusMetaEnum) {
        sStatusMetaEnum = func_0015BF90("Status", names, values, 4);
    }
    return sStatusMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F6790);
#endif

#ifdef NON_MATCHING
static igMetaEnum* sTransitionmodeMetaEnum;

/* getMetaEnum of TransitionMode. */
extern "C" igMetaEnum* func_001F67F0() {
    static const char* names[] = {
        "kEaseIn",
        "kEaseInReplace",
        "kEaseOut",
        "kManual",
        "kNone",
        "kEaseInReplaceAll",
    };
    static int values[] = {
        igAnimationState::kEaseIn,
        igAnimationState::kEaseInReplace,
        igAnimationState::kEaseOut,
        igAnimationState::kManual,
        igAnimationState::kNone,
        igAnimationState::kEaseInReplaceAll,
    };
    if (!sTransitionmodeMetaEnum) {
        sTransitionmodeMetaEnum = func_0015BF90("TransitionMode", names, values, 6);
    }
    return sTransitionmodeMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F67F0);
#endif

#ifdef NON_MATCHING
static igMetaEnum* sCombinemodeMetaEnum;

/* getMetaEnum of CombineMode. */
extern "C" igMetaEnum* func_001F6850() {
    static const char* names[] = {
        "kOverride",
        "kBlend",
        "kTween",
    };
    static int values[] = {
        igAnimationState::kOverride,
        igAnimationState::kBlend,
        igAnimationState::kTween,
    };
    if (!sCombinemodeMetaEnum) {
        sCombinemodeMetaEnum = func_0015BF90("CombineMode", names, values, 3);
    }
    return sCombinemodeMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F6850);
#endif

igAnimationState* igAnimationState::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAnimationState*)func_0015D620(_Meta, pool);
}

void* igAnimationState::instantiateVtable() {
    igAnimationState* object = new (NULL) igAnimationState;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F6A40);

void igAnimationState::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAnimationState::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimation::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igAnimationState", 0x98, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__16igAnimationStateFv);
#endif

igMetaObject* igAnimationState::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igAnimationState_k_animation;
igMetaField* igAnimationState_k_combineMode;
igMetaField* igAnimationState_k_transitionMode;
igMetaField* igAnimationState_k_status;
igMetaField* igAnimationState_k_baseState;
igMetaField* igAnimationState_k_new;
igMetaField* igAnimationState_k_currentBlendRatio;
igMetaField* igAnimationState_k_localTime;
igMetaField* igAnimationState_k_baseTransitionTime;
igMetaField* igAnimationState_k_timeScale;
igMetaField* igAnimationState_k_timeBias;
igMetaField* igAnimationState_k_blendStartTime;
igMetaField* igAnimationState_k_blendStartRatio;
igMetaField* igAnimationState_k_blendRatioRange;
igMetaField* igAnimationState_k_blendDuration;
igMetaField* igAnimationState_k_animationStartTime;
igMetaField* igAnimationState_k_cachedCycleTime;
igMetaField* igAnimationState_k_cachedCycleNumber;
igMetaField* igAnimationState_k_cycleMatchTargetState;
igMetaField* igAnimationState_k_isCycleMatchTarget;
igMetaField* igAnimationState_k_cycleMatchDisable;
igMetaField* igAnimationState_k_manualCycleMatch;
igMetaField* igAnimationState_k_cycleMatchBaseDuration;
igMetaField* igAnimationState_k_cycleMatchDurationRange;
igMetaField* igAnimationState_k_cycleMatchTargetDuration;

void igAnimationState::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_00128E30, func_00128E30, func_00128E30, func_0011EDB0, func_0012FF10, func_00127010, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, func_00127010, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, func_00127010, func_00127010, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, func_001173B0, func_0011EDB0, func_0012FF10, func_0012FF10, func_0012FF10, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, (igMetaFieldFactory)igLongMetaField::instantiateFromPool};
    static const char* names[] = {"_animation", "_combineMode", "_transitionMode", "_status", "_baseState", "_new", "_currentBlendRatio", "_localTime", "_baseTransitionTime", "_timeScale", "_timeBias", "_blendStartTime", "_blendStartRatio", "_blendRatioRange", "_blendDuration", "_animationStartTime", "_cachedCycleTime", "_cachedCycleNumber", "_cycleMatchTargetState", "_isCycleMatchTarget", "_cycleMatchDisable", "_manualCycleMatch", "_cycleMatchBaseDuration", "_cycleMatchDurationRange", "_cycleMatchTargetDuration"};
    static igMetaField** slots[] = {&igAnimationState_k_animation, &igAnimationState_k_combineMode, &igAnimationState_k_transitionMode, &igAnimationState_k_status, &igAnimationState_k_baseState, &igAnimationState_k_new, &igAnimationState_k_currentBlendRatio, &igAnimationState_k_localTime, &igAnimationState_k_baseTransitionTime, &igAnimationState_k_timeScale, &igAnimationState_k_timeBias, &igAnimationState_k_blendStartTime, &igAnimationState_k_blendStartRatio, &igAnimationState_k_blendRatioRange, &igAnimationState_k_blendDuration, &igAnimationState_k_animationStartTime, &igAnimationState_k_cachedCycleTime, &igAnimationState_k_cachedCycleNumber, &igAnimationState_k_cycleMatchTargetState, &igAnimationState_k_isCycleMatchTarget, &igAnimationState_k_cycleMatchDisable, &igAnimationState_k_manualCycleMatch, &igAnimationState_k_cycleMatchBaseDuration, &igAnimationState_k_cycleMatchDurationRange, &igAnimationState_k_cycleMatchTargetDuration};
    static int offsets[] = {0x8, 0xC, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x28, 0x30, 0x38, 0x40, 0x48, 0x50, 0x54, 0x58, 0x60, 0x68, 0x70, 0x78, 0x7C, 0x7D, 0x7E, 0x80, 0x88, 0x90};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;
    igEnumMetaField* enumField;

    func_0015DB70(meta, factories, 25);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igAnimation::_Meta) {
        igAnimation::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAnimation::_Meta;
    field->_resetMethod = 2;
    enumField = (igEnumMetaField*)func_0015DB30(meta, first + 1);
    static int defaultValue1 = 0;
    func_0013F9F0(enumField, &defaultValue1);
    enumField->_getMetaEnumFunction = func_001F6850;
    enumField = (igEnumMetaField*)func_0015DB30(meta, first + 2);
    static int defaultValue2 = 0;
    func_0013F9F0(enumField, &defaultValue2);
    enumField->_getMetaEnumFunction = func_001F67F0;
    enumField = (igEnumMetaField*)func_0015DB30(meta, first + 3);
    static int defaultValue3 = 0;
    func_0013F9F0(enumField, &defaultValue3);
    enumField->_getMetaEnumFunction = func_001F6790;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 4);
    if (!igAnimationState::_Meta) {
        igAnimationState::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAnimationState::_Meta;
    field->_resetMethod = 2;
    func_001375E0(func_0015DB30(meta, first + 5), true);
    func_001465F0(func_0015DB30(meta, first + 9), 1.0f);
    func_0015DB30(meta, first + 16)->_persistent = false;
    func_0015DB30(meta, first + 17)->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 18);
    if (!igAnimationState::_Meta) {
        igAnimationState::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAnimationState::_Meta;
    field->_resetMethod = 2;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__16igAnimationStateFv);
#endif

void igAnimationHierarchy::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAnimationHierarchy::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(true, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta,
                                     "igAnimationHierarchy", 0x10, NULL, NULL, arkRegisterFields,
                                     NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__20igAnimationHierarchyFv);
#endif

igMetaObject* igAnimationHierarchy::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igAnimationHierarchy_k_boneTranslationArray;

void igAnimationHierarchy::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00121250};
    static const char* names[] = {"_boneTranslationArray"};
    static igMetaField** slots[] = {&igAnimationHierarchy_k_boneTranslationArray};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igMemoryRefMetaField* memField;

    func_0015DB70(meta, factories, 1);
    memField = (igMemoryRefMetaField*)func_0015DB30(meta, first);
    if (!D_004725C8) {
        igVec3fMetaField::registerClass();
    }
    memField->_memType = D_004725C8;
    memField->_destruct = true;
    memField->_releaseOnCopy = true;
    memField->_releaseOnReset = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__20igAnimationHierarchyFv);
#endif

void* igAnimationModifierList::instantiateVtable() {
    igAnimationModifierList* object = new (NULL) igAnimationModifierList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igAnimationModifierList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAnimationModifierList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationModifier::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igAnimationModifierList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__23igAnimationModifierListFv);
#endif

igMetaObject* igAnimationModifierList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
static igMetaEnum* sModifiertypeMetaEnum;

/* getMetaEnum of ModifierType. */
extern "C" igMetaEnum* func_001F7210() {
    static const char* names[] = {
        "kPre",
        "kPost",
        "kOverride",
        "kOverrideOrientation",
    };
    static int values[] = {
        igAnimationModifier::kPre,
        igAnimationModifier::kPost,
        igAnimationModifier::kOverride,
        igAnimationModifier::kOverrideOrientation,
    };
    if (!sModifiertypeMetaEnum) {
        sModifiertypeMetaEnum = func_0015BF90("ModifierType", names, values, 4);
    }
    return sModifiertypeMetaEnum;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F7210);
#endif

igAnimationModifier* func_001F7270(igMemoryPool* pool) {
    igAnimationModifier::registerClass();
    return (igAnimationModifier*)func_0015D620(igAnimationModifier::_Meta, pool);
}

void* igAnimationModifier::instantiateVtable() {
    igAnimationModifier* object = new (NULL) igAnimationModifier;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igAnimationModifier::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAnimationModifier::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igTransform::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igAnimationModifier", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__19igAnimationModifierFv);
#endif

igMetaObject* igAnimationModifier::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igAnimationModifier_k_boneIndex;
igMetaField* igAnimationModifier_k_transform;
igMetaField* igAnimationModifier_k_type;

void igAnimationModifier::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0, func_0011EDB0, func_00128E30};
    static const char* names[] = {"_boneIndex", "_transform", "_type"};
    static igMetaField** slots[] = {&igAnimationModifier_k_boneIndex, &igAnimationModifier_k_transform, &igAnimationModifier_k_type};
    static int offsets[] = {0x8, 0xC, 0x10};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;
    igEnumMetaField* enumField;

    func_0015DB70(meta, factories, 3);
    func_0014CB20(func_0015DB30(meta, first), -1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igTransform::_Meta) {
        igTransform::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igTransform::_Meta;
    enumField = (igEnumMetaField*)func_0015DB30(meta, first + 2);
    static int defaultValue1 = 2;
    func_0013F9F0(enumField, &defaultValue1);
    enumField->_getMetaEnumFunction = func_001F7210;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__19igAnimationModifierFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__19igAnimationDatabaseFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F76B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F7730);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F77B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F7830);

void igAnimationDatabase::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAnimationDatabase::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igSkeletonList::registerClass, igAnimationList::registerClass, igSkinList::registerClass, igAppearanceList::registerClass, igAnimationCombinerList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igInfo::arkRegister, igInfo::getStaticMeta,
                                     getClassMeta, "igAnimationDatabase", 0x28, instantiateVtable,
                                     NULL, arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__19igAnimationDatabaseFv);
#endif

igMetaObject* igAnimationDatabase::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igAnimationDatabase_k_skeletonList;
igMetaField* igAnimationDatabase_k_animationList;
igMetaField* igAnimationDatabase_k_skinList;
igMetaField* igAnimationDatabase_k_appearanceList;
igMetaField* igAnimationDatabase_k_combinerList;

void igAnimationDatabase::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0};
    static const char* names[] = {"_skeletonList", "_animationList", "_skinList", "_appearanceList", "_combinerList"};
    static igMetaField** slots[] = {&igAnimationDatabase_k_skeletonList, &igAnimationDatabase_k_animationList, &igAnimationDatabase_k_skinList, &igAnimationDatabase_k_appearanceList, &igAnimationDatabase_k_combinerList};
    static int offsets[] = {0x14, 0x18, 0x1C, 0x20, 0x24};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 5);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igSkeletonList::_Meta) {
        igSkeletonList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igSkeletonList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igAnimationList::_Meta) {
        igAnimationList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAnimationList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igSkinList::_Meta) {
        igSkinList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igSkinList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 3);
    if (!igAppearanceList::_Meta) {
        igAppearanceList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAppearanceList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 4);
    if (!igAnimationCombinerList::_Meta) {
        igAnimationCombinerList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAnimationCombinerList::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__19igAnimationDatabaseFv);
#endif

igAnimationCombinerBoneInfoPool* igAnimationCombinerBoneInfoPool::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAnimationCombinerBoneInfoPool*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__31igAnimationCombinerBoneInfoPoolFv);

void igAnimationCombinerBoneInfoPool::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAnimationCombinerBoneInfoPool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationCombinerBoneInfo::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igObjectPool::arkRegister,
                                     igObjectPool::getStaticMeta, getClassMeta,
                                     "igAnimationCombinerBoneInfoPool", 0x20, instantiateVtable,
                                     NULL, NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__31igAnimationCombinerBoneInfoPoolFv);
#endif

igMetaObject* igAnimationCombinerBoneInfoPool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igAnimationCombinerBoneInfoListList::instantiateVtable() {
    igAnimationCombinerBoneInfoListList* object = new (NULL) igAnimationCombinerBoneInfoListList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igAnimationCombinerBoneInfoListList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAnimationCombinerBoneInfoListList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationCombinerBoneInfoList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igAnimationCombinerBoneInfoListList", 0x14,
                                     instantiateVtable, NULL, NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__35igAnimationCombinerBoneInfoListListFv);
#endif

igMetaObject* igAnimationCombinerBoneInfoListList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igAnimationCombinerBoneInfoList* igAnimationCombinerBoneInfoList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAnimationCombinerBoneInfoList*)func_0015D620(_Meta, pool);
}

void* igAnimationCombinerBoneInfoList::instantiateVtable() {
    igAnimationCombinerBoneInfoList* object = new (NULL) igAnimationCombinerBoneInfoList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igAnimationCombinerBoneInfoList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAnimationCombinerBoneInfoList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationCombinerBoneInfo::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igAnimationCombinerBoneInfoList", 0x14, instantiateVtable,
                                     NULL, NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__31igAnimationCombinerBoneInfoListFv);
#endif

igMetaObject* igAnimationCombinerBoneInfoList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igAnimationCombinerBoneInfo* igAnimationCombinerBoneInfo::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAnimationCombinerBoneInfo*)func_0015D620(_Meta, pool);
}

void* igAnimationCombinerBoneInfo::instantiateVtable() {
    igAnimationCombinerBoneInfo* object = new (NULL) igAnimationCombinerBoneInfo;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igAnimationCombinerBoneInfo::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAnimationCombinerBoneInfo::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationState::registerClass, igTransformSource::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igAnimationCombinerBoneInfo", 0x3C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__27igAnimationCombinerBoneInfoFv);
#endif

igMetaObject* igAnimationCombinerBoneInfo::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igAnimationCombinerBoneInfo_k_animationState;
igMetaField* igAnimationCombinerBoneInfo_k_transformSource;
igMetaField* igAnimationCombinerBoneInfo_k_constantQuaternion;
igMetaField* igAnimationCombinerBoneInfo_k_constantTranslation;
igMetaField* igAnimationCombinerBoneInfo_k_priority;
igMetaField* igAnimationCombinerBoneInfo_k_useAnimationTranslation;
igMetaField* igAnimationCombinerBoneInfo_k_lastKeyframe;
igMetaField* igAnimationCombinerBoneInfo_k_reflect;

void igAnimationCombinerBoneInfo::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, (igMetaFieldFactory)igVec4fMetaField::instantiateFromPool, (igMetaFieldFactory)igVec3fMetaField::instantiateFromPool, func_001252B0, func_0012FF10, func_001252B0, func_001252B0};
    static const char* names[] = {"_animationState", "_transformSource", "_constantQuaternion", "_constantTranslation", "_priority", "_useAnimationTranslation", "_lastKeyframe", "_reflect"};
    static igMetaField** slots[] = {&igAnimationCombinerBoneInfo_k_animationState, &igAnimationCombinerBoneInfo_k_transformSource, &igAnimationCombinerBoneInfo_k_constantQuaternion, &igAnimationCombinerBoneInfo_k_constantTranslation, &igAnimationCombinerBoneInfo_k_priority, &igAnimationCombinerBoneInfo_k_useAnimationTranslation, &igAnimationCombinerBoneInfo_k_lastKeyframe, &igAnimationCombinerBoneInfo_k_reflect};
    static int offsets[] = {0xC, 0x10, 0x14, 0x24, 0x30, 0x34, 0x8, 0x38};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;
    igMetaField* baseField;

    func_0015DB70(meta, factories, 8);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igAnimationState::_Meta) {
        igAnimationState::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAnimationState::_Meta;
    field->_resetMethod = 2;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igTransformSource::_Meta) {
        igTransformSource::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igTransformSource::_Meta;
    field->_resetMethod = 2;
    baseField = func_0015DB30(meta, first + 6);
    func_0014CB20(baseField, 1);
    baseField->_persistent = false;
    func_0014CB20(func_0015DB30(meta, first + 7), -1);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__27igAnimationCombinerBoneInfoFv);
#endif

void* igAnimationCombinerList::instantiateVtable() {
    igAnimationCombinerList* object = new (NULL) igAnimationCombinerList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igAnimationCombinerList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAnimationCombinerList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationCombiner::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igAnimationCombinerList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__23igAnimationCombinerListFv);
#endif

igMetaObject* igAnimationCombinerList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igAnimationCombiner* igAnimationCombiner::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAnimationCombiner*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__19igAnimationCombinerFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F8900);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F89E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001F8A60);

void igAnimationCombiner::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAnimationCombiner::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationCombinerBoneInfoListList::registerClass, igIntList::registerClass, igAnimationStateList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igAnimationSystem::arkRegister, igAnimationSystem::getStaticMeta, getClassMeta,
                                     "igAnimationCombiner", 0x40, instantiateVtable, NULL, arkRegisterFields, func_001F8ED0,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__19igAnimationCombinerFv);
#endif

igMetaObject* igAnimationCombiner::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igAnimationSystem::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igAnimationCombiner_k_boneInfoListList;
igMetaField* igAnimationCombiner_k_boneInfoListBase;
igMetaField* igAnimationCombiner_k_animationStateList;
igMetaField* igAnimationCombiner_k_resultQuaternionArray;
igMetaField* igAnimationCombiner_k_animationCacheMatrixArray;
igMetaField* igAnimationCombiner_k_cacheTime;
igMetaField* igAnimationCombiner_k_cacheValid;
igMetaField* igAnimationCombiner_k_hierarchyUpdated;
igMetaField* igAnimationCombiner_k_boneMatrixArray;
igMetaField* igAnimationCombiner_k_blendMatrixArray;

void igAnimationCombiner::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_0011EDB0, func_00121250, func_00121250, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, func_0012FF10, func_0012FF10, func_00121250, func_00121250};
    static const char* names[] = {"_boneInfoListList", "_boneInfoListBase", "_animationStateList", "_resultQuaternionArray", "_animationCacheMatrixArray", "_cacheTime", "_cacheValid", "_hierarchyUpdated", "_boneMatrixArray", "_blendMatrixArray"};
    static igMetaField** slots[] = {&igAnimationCombiner_k_boneInfoListList, &igAnimationCombiner_k_boneInfoListBase, &igAnimationCombiner_k_animationStateList, &igAnimationCombiner_k_resultQuaternionArray, &igAnimationCombiner_k_animationCacheMatrixArray, &igAnimationCombiner_k_cacheTime, &igAnimationCombiner_k_cacheValid, &igAnimationCombiner_k_hierarchyUpdated, &igAnimationCombiner_k_boneMatrixArray, &igAnimationCombiner_k_blendMatrixArray};
    static int offsets[] = {0x10, 0x14, 0x18, 0x1C, 0x20, 0x28, 0x30, 0x31, 0x34, 0x38};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;
    igMemoryRefMetaField* memField;

    func_0015DB70(meta, factories, 10);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igAnimationCombinerBoneInfoListList::_Meta) {
        igAnimationCombinerBoneInfoListList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAnimationCombinerBoneInfoListList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igIntList::_Meta) {
        igIntList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igIntList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igAnimationStateList::_Meta) {
        igAnimationStateList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAnimationStateList::_Meta;
    field->_construct = true;
    memField = (igMemoryRefMetaField*)func_0015DB30(meta, first + 3);
    if (!D_004725A0) {
        igVec4fMetaField::registerClass();
    }
    memField->_memType = D_004725A0;
    memField->_destruct = true;
    memField->_releaseOnCopy = true;
    memField->_releaseOnReset = true;
    memField = (igMemoryRefMetaField*)func_0015DB30(meta, first + 4);
    if (!D_00472648) {
        igMatrix44fMetaField::registerClass();
    }
    memField->_memType = D_00472648;
    memField->_destruct = true;
    memField->_releaseOnCopy = true;
    memField->_releaseOnReset = true;
    func_0015DB30(meta, first + 7)->_persistent = false;
    memField = (igMemoryRefMetaField*)func_0015DB30(meta, first + 8);
    if (!D_00472648) {
        igMatrix44fMetaField::registerClass();
    }
    memField->_memType = D_00472648;
    memField->_destruct = true;
    memField->_releaseOnCopy = true;
    memField->_releaseOnReset = true;
    memField = (igMemoryRefMetaField*)func_0015DB30(meta, first + 9);
    if (!D_00472648) {
        igMatrix44fMetaField::registerClass();
    }
    memField->_memType = D_00472648;
    memField->_destruct = true;
    memField->_releaseOnCopy = true;
    memField->_releaseOnReset = true;
    func_0015DBF0(meta, names, slots, offsets, first);
    func_0015E080(func_001F8EE0);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__19igAnimationCombinerFv);
#endif

void func_001F8ED0() {
    func_001FCAC0();
}

void func_001F8EE0() {
    func_001FCB80();
}

void* igAnimationBindingList::instantiateVtable() {
    igAnimationBindingList* object = new (NULL) igAnimationBindingList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igAnimationBindingList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAnimationBindingList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationBinding::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igAnimationBindingList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__22igAnimationBindingListFv);
#endif

igMetaObject* igAnimationBindingList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igAnimationBinding* igAnimationBinding::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAnimationBinding*)func_0015D620(_Meta, pool);
}

void* igAnimationBinding::instantiateVtable() {
    igAnimationBinding* object = new (NULL) igAnimationBinding;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igAnimationBinding::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAnimationBinding::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationHierarchy::registerClass, igIntList::registerClass, igBitMask::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igAnimationBinding", 0x1C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__18igAnimationBindingFv);
#endif

igMetaObject* igAnimationBinding::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igAnimationBinding_k_hierarchy;
igMetaField* igAnimationBinding_k_boneTrackIdxArray;
igMetaField* igAnimationBinding_k_bindCount;
igMetaField* igAnimationBinding_k_chainSwapList;
igMetaField* igAnimationBinding_k_reflectTrack;

void igAnimationBinding::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_00121250, func_001252B0, func_0011EDB0, func_0011EDB0};
    static const char* names[] = {"_hierarchy", "_boneTrackIdxArray", "_bindCount", "_chainSwapList", "_reflectTrack"};
    static igMetaField** slots[] = {&igAnimationBinding_k_hierarchy, &igAnimationBinding_k_boneTrackIdxArray, &igAnimationBinding_k_bindCount, &igAnimationBinding_k_chainSwapList, &igAnimationBinding_k_reflectTrack};
    static int offsets[] = {0x8, 0xC, 0x10, 0x14, 0x18};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;
    igMemoryRefMetaField* memField;

    func_0015DB70(meta, factories, 5);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igAnimationHierarchy::_Meta) {
        igAnimationHierarchy::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAnimationHierarchy::_Meta;
    memField = (igMemoryRefMetaField*)func_0015DB30(meta, first + 1);
    if (!D_0046FCC8) {
        igIntMetaField::registerClass();
    }
    memField->_memType = D_0046FCC8;
    memField->_destruct = true;
    memField->_releaseOnCopy = true;
    memField->_releaseOnReset = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 3);
    if (!igIntList::_Meta) {
        igIntList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igIntList::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 4);
    if (!igBitMask::_Meta) {
        igBitMask::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igBitMask::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__18igAnimationBindingFv);
#endif

void* igAnimationList::instantiateVtable() {
    igAnimationList* object = new (NULL) igAnimationList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igAnimationList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAnimationList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimation::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igAnimationList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__15igAnimationListFv);
#endif

igMetaObject* igAnimationList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igAnimation* func_001F9710(igMemoryPool* pool) {
    igAnimation::registerClass();
    return (igAnimation*)func_0015D620(igAnimation::_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__11igAnimationFv);

void igAnimation::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAnimation::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationBindingList::registerClass, igAnimationTrackList::registerClass, igAnimationTransitionDefinitionList::registerClass, igBitMask::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta, "igAnimation",
                                     0x40, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__11igAnimationFv);
#endif

igMetaObject* igAnimation::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igAnimation_k_priority;
igMetaField* igAnimation_k_bindingList;
igMetaField* igAnimation_k_trackList;
igMetaField* igAnimation_k_transitionList;
igMetaField* igAnimation_k_keyFrameTimeOffset;
igMetaField* igAnimation_k_startTime;
igMetaField* igAnimation_k_duration;
igMetaField* igAnimation_k_useAnimationTransBoolArray;

void igAnimation::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0, func_0011EDB0, func_0011EDB0, func_0011EDB0, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, func_0011EDB0};
    static const char* names[] = {"_priority", "_bindingList", "_trackList", "_transitionList", "_keyFrameTimeOffset", "_startTime", "_duration", "_useAnimationTransBoolArray"};
    static igMetaField** slots[] = {&igAnimation_k_priority, &igAnimation_k_bindingList, &igAnimation_k_trackList, &igAnimation_k_transitionList, &igAnimation_k_keyFrameTimeOffset, &igAnimation_k_startTime, &igAnimation_k_duration, &igAnimation_k_useAnimationTransBoolArray};
    static int offsets[] = {0xC, 0x10, 0x14, 0x18, 0x20, 0x28, 0x30, 0x38};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 8);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igAnimationBindingList::_Meta) {
        igAnimationBindingList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAnimationBindingList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igAnimationTrackList::_Meta) {
        igAnimationTrackList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAnimationTrackList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 3);
    if (!igAnimationTransitionDefinitionList::_Meta) {
        igAnimationTransitionDefinitionList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAnimationTransitionDefinitionList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 7);
    if (!igBitMask::_Meta) {
        igBitMask::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igBitMask::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__11igAnimationFv);
#endif

void* igAnimationTransitionDefinitionList::instantiateVtable() {
    igAnimationTransitionDefinitionList* object = new (NULL) igAnimationTransitionDefinitionList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igAnimationTransitionDefinitionList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAnimationTransitionDefinitionList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationTransitionDefinition::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igAnimationTransitionDefinitionList", 0x14,
                                     instantiateVtable, NULL, NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__35igAnimationTransitionDefinitionListFv);
#endif

igMetaObject* igAnimationTransitionDefinitionList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igAnimationTransitionDefinition::instantiateVtable() {
    igAnimationTransitionDefinition* object = new (NULL) igAnimationTransitionDefinition;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igAnimationTransitionDefinition::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAnimationTransitionDefinition::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimation::registerClass, igAnimationTransitionPointList::registerClass, igAnimationTransitionParams::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igAnimationTransitionDefinition", 0x14, instantiateVtable,
                                     NULL, arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__31igAnimationTransitionDefinitionFv);
#endif

igMetaObject* igAnimationTransitionDefinition::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igAnimationTransitionDefinition_k_baseAnimation;
igMetaField* igAnimationTransitionDefinition_k_transitionPointList;
igMetaField* igAnimationTransitionDefinition_k_params;

void igAnimationTransitionDefinition::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_0011EDB0};
    static const char* names[] = {"_baseAnimation", "_transitionPointList", "_params"};
    static igMetaField** slots[] = {&igAnimationTransitionDefinition_k_baseAnimation, &igAnimationTransitionDefinition_k_transitionPointList, &igAnimationTransitionDefinition_k_params};
    static int offsets[] = {0x8, 0xC, 0x10};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 3);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igAnimation::_Meta) {
        igAnimation::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAnimation::_Meta;
    field->_refCounted = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igAnimationTransitionPointList::_Meta) {
        igAnimationTransitionPointList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAnimationTransitionPointList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igAnimationTransitionParams::_Meta) {
        igAnimationTransitionParams::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAnimationTransitionParams::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__31igAnimationTransitionDefinitionFv);
#endif

void* igAnimationTransitionPointList::instantiateVtable() {
    igAnimationTransitionPointList* object = new (NULL) igAnimationTransitionPointList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igAnimationTransitionPointList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAnimationTransitionPointList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationTransitionPoint::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igAnimationTransitionPointList", 0x14, instantiateVtable,
                                     NULL, NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__30igAnimationTransitionPointListFv);
#endif

igMetaObject* igAnimationTransitionPointList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igAnimationTransitionPoint::instantiateVtable() {
    igAnimationTransitionPoint* object = new (NULL) igAnimationTransitionPoint;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igAnimationTransitionPoint::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAnimationTransitionPoint::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationTransitionParams::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igAnimationTransitionPoint", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__26igAnimationTransitionPointFv);
#endif

igMetaObject* igAnimationTransitionPoint::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igAnimationTransitionPoint_k_transitionTime;
igMetaField* igAnimationTransitionPoint_k_transitionParams;

void igAnimationTransitionPoint::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)igLongMetaField::instantiateFromPool, func_0011EDB0};
    static const char* names[] = {"_transitionTime", "_transitionParams"};
    static igMetaField** slots[] = {&igAnimationTransitionPoint_k_transitionTime, &igAnimationTransitionPoint_k_transitionParams};
    static int offsets[] = {0x8, 0x10};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 2);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igAnimationTransitionParams::_Meta) {
        igAnimationTransitionParams::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAnimationTransitionParams::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__26igAnimationTransitionPointFv);
#endif

void* igAnimationTransitionParams::instantiateVtable() {
    igAnimationTransitionParams* object = new (NULL) igAnimationTransitionParams;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igAnimationTransitionParams::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAnimationTransitionParams::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igAnimationTransitionParams", 0x20, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__27igAnimationTransitionParamsFv);
#endif

igMetaObject* igAnimationTransitionParams::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igAnimationTransitionParams_k_startRatio;
igMetaField* igAnimationTransitionParams_k_endRatio;
igMetaField* igAnimationTransitionParams_k_duration;
igMetaField* igAnimationTransitionParams_k_targetStartTime;

void igAnimationTransitionParams::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00127010, func_00127010, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, (igMetaFieldFactory)igLongMetaField::instantiateFromPool};
    static const char* names[] = {"_startRatio", "_endRatio", "_duration", "_targetStartTime"};
    static igMetaField** slots[] = {&igAnimationTransitionParams_k_startRatio, &igAnimationTransitionParams_k_endRatio, &igAnimationTransitionParams_k_duration, &igAnimationTransitionParams_k_targetStartTime};
    static int offsets[] = {0x8, 0xC, 0x10, 0x18};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 4);
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__27igAnimationTransitionParamsFv);
#endif

void* igAnimationTrackList::instantiateVtable() {
    igAnimationTrackList* object = new (NULL) igAnimationTrackList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igAnimationTrackList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAnimationTrackList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationTrack::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igAnimationTrackList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__20igAnimationTrackListFv);
#endif

igMetaObject* igAnimationTrackList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igAnimationTrack::instantiateVtable() {
    igAnimationTrack* object = new (NULL) igAnimationTrack;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igAnimationTrack::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAnimationTrack::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igTransformSource::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta,
                                     "igAnimationTrack", 0x2C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__16igAnimationTrackFv);
#endif

igMetaObject* igAnimationTrack::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igAnimationTrack_k_source;
igMetaField* igAnimationTrack_k_constantQuaternion;
igMetaField* igAnimationTrack_k_constantTranslation;

void igAnimationTrack::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, (igMetaFieldFactory)igVec4fMetaField::instantiateFromPool, (igMetaFieldFactory)igVec3fMetaField::instantiateFromPool};
    static const char* names[] = {"_source", "_constantQuaternion", "_constantTranslation"};
    static igMetaField** slots[] = {&igAnimationTrack_k_source, &igAnimationTrack_k_constantQuaternion, &igAnimationTrack_k_constantTranslation};
    static int offsets[] = {0xC, 0x10, 0x20};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 3);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igTransformSource::_Meta) {
        igTransformSource::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igTransformSource::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__16igAnimationTrackFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__11igActorInfoFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FAD50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FADD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FAE50);

void igActorInfo::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igActorInfo::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igActor::registerClass, igActorList::registerClass, igAnimationDatabase::registerClass, igAnimationCombinerList::registerClass, igAppearanceList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igInfo::arkRegister, igInfo::getStaticMeta,
                                     getClassMeta, "igActorInfo", 0x28, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__11igActorInfoFv);
#endif

igMetaObject* igActorInfo::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igActorInfo_k_actor;
igMetaField* igActorInfo_k_actorList;
igMetaField* igActorInfo_k_animationDatabase;
igMetaField* igActorInfo_k_combinerList;
igMetaField* igActorInfo_k_appearanceList;

void igActorInfo::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0};
    static const char* names[] = {"_actor", "_actorList", "_animationDatabase", "_combinerList", "_appearanceList"};
    static igMetaField** slots[] = {&igActorInfo_k_actor, &igActorInfo_k_actorList, &igActorInfo_k_animationDatabase, &igActorInfo_k_combinerList, &igActorInfo_k_appearanceList};
    static int offsets[] = {0x14, 0x18, 0x1C, 0x20, 0x24};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 5);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igActor::_Meta) {
        igActor::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igActor::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igActorList::_Meta) {
        igActorList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igActorList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igAnimationDatabase::_Meta) {
        igAnimationDatabase::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAnimationDatabase::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 3);
    if (!igAnimationCombinerList::_Meta) {
        igAnimationCombinerList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAnimationCombinerList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 4);
    if (!igAppearanceList::_Meta) {
        igAppearanceList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAppearanceList::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__11igActorInfoFv);
#endif

void* igActorList::instantiateVtable() {
    igActorList* object = new (NULL) igActorList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igActorList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igActorList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igActor::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igActorList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__11igActorListFv);
#endif

igMetaObject* igActorList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igActor* igActor::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igActor*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__7igActorFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FB540);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FB5C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FB640);

void igActor::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igActor::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationSystem::registerClass, igAppearance::registerClass, igAnimationDatabase::registerClass, igAnimationModifierList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igGroup::arkRegister, igGroup::getStaticMeta, getClassMeta,
                                     "igActor", 0x100, instantiateVtable, NULL, arkRegisterFields,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__7igActorFv);
#endif

igMetaObject* igActor::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igActor_k_animationSystem;
igMetaField* D_00473B30;
igMetaField* D_00473B38;
igMetaField* igActor_k_appearance;
igMetaField* igActor_k_animationDatabase;
igMetaField* igActor_k_modifierList;
igMetaField* igActor_k_transform;
igMetaField* igActor_k_forceActorCacheUse;
igMetaField* igActor_k_actorCacheUsed;
igMetaField* igActor_k_mvmWhenTraversed;
igMetaField* igActor_k_inverseViewWhenTraversed;
igMetaField* igActor_k_update;
igMetaField* igActor_k_render;

void igActor::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_00121250, func_00121250, func_0011EDB0, func_0011EDB0, func_0011EDB0, (igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool, func_0012FF10, func_0012FF10, (igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool, (igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool, func_0012FF10, func_0012FF10};
    static const char* names[] = {"_animationSystem", "_boneMatrixCacheArray", "_blendMatrixCacheArray", "_appearance", "_animationDatabase", "_modifierList", "_transform", "_forceActorCacheUse", "_actorCacheUsed", "_mvmWhenTraversed", "_inverseViewWhenTraversed", "_update", "_render"};
    static igMetaField** slots[] = {&igActor_k_animationSystem, &D_00473B30, &D_00473B38, &igActor_k_appearance, &igActor_k_animationDatabase, &igActor_k_modifierList, &igActor_k_transform, &igActor_k_forceActorCacheUse, &igActor_k_actorCacheUsed, &igActor_k_mvmWhenTraversed, &igActor_k_inverseViewWhenTraversed, &igActor_k_update, &igActor_k_render};
    static int offsets[] = {0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38, 0x78, 0x79, 0x7C, 0xBC, 0xFC, 0xFD};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 13);
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igAnimationSystem::_Meta) {
        igAnimationSystem::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAnimationSystem::_Meta;
    }
    {
    igMemoryRefMetaField* memField = (igMemoryRefMetaField*)func_0015DB30(meta, first + 1);
    if (!D_00472648) {
        igMatrix44fMetaField::registerClass();
    }
    memField->_memType = D_00472648;
    memField->_destruct = true;
    memField->_releaseOnCopy = true;
    memField->_releaseOnReset = true;
    }
    {
    igMemoryRefMetaField* memField = (igMemoryRefMetaField*)func_0015DB30(meta, first + 2);
    if (!D_00472648) {
        igMatrix44fMetaField::registerClass();
    }
    memField->_memType = D_00472648;
    memField->_destruct = true;
    memField->_releaseOnCopy = true;
    memField->_releaseOnReset = true;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 3);
    if (!igAppearance::_Meta) {
        igAppearance::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAppearance::_Meta;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 4);
    if (!igAnimationDatabase::_Meta) {
        igAnimationDatabase::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAnimationDatabase::_Meta;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 5);
    if (!igAnimationModifierList::_Meta) {
        igAnimationModifierList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAnimationModifierList::_Meta;
    field->_construct = true;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 6);
    {
    {
    func_001D5D70(baseField, func_00103A30(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f), igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    }
    func_0015DB30(meta, first + 7)->_persistent = false;
    func_0015DB30(meta, first + 8)->_persistent = false;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 9);
    {
    {
    func_001D5D70(baseField, func_00103A30(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f), igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    }
    baseField->_persistent = false;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 10);
    {
    {
    func_001D5D70(baseField, func_00103A30(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f), igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    }
    baseField->_persistent = false;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 11);
    func_001375E0(baseField, true);
    baseField->_persistent = false;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 12);
    func_001375E0(baseField, true);
    baseField->_persistent = false;
    }
    func_0015DBF0(meta, names, slots, offsets, first);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__7igActorFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", instantiateVtable__26igPsx2EnvironmentMapShaderFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FBCC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FC0C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FC140);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FC1C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FC1D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", __ct__23igEnvironmentMapShader2Fv);

void igPsx2EnvironmentMapShader::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPsx2EnvironmentMapShader::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igBlendFunctionAttr::registerClass, igTexGenMatrixAttr::registerClass, igMultiPassStateAttr::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igEnvironmentMapShader2::arkRegister,
                                     igEnvironmentMapShader2::getStaticMeta, getClassMeta,
                                     "igPsx2EnvironmentMapShader", 0x7C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegister__26igPsx2EnvironmentMapShaderFv);
#endif

igMetaObject* igEnvironmentMapShader2::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
igMetaField* igPsx2EnvironmentMapShader_k_envMapBlendFunc;
igMetaField* igPsx2EnvironmentMapShader_k_envMapTexGenMatrix;
igMetaField* igPsx2EnvironmentMapShader_k_multiPassEnable;

void igPsx2EnvironmentMapShader::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_0011EDB0};
    static const char* names[] = {"_envMapBlendFunc", "_envMapTexGenMatrix", "_multiPassEnable"};
    static igMetaField** slots[] = {&igPsx2EnvironmentMapShader_k_envMapBlendFunc, &igPsx2EnvironmentMapShader_k_envMapTexGenMatrix, &igPsx2EnvironmentMapShader_k_multiPassEnable};
    static int offsets[] = {0x70, 0x74, 0x78};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 3);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igBlendFunctionAttr::_Meta) {
        igBlendFunctionAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igBlendFunctionAttr::_Meta;
    field->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igTexGenMatrixAttr::_Meta) {
        igTexGenMatrixAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igTexGenMatrixAttr::_Meta;
    field->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igMultiPassStateAttr::_Meta) {
        igMultiPassStateAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igMultiPassStateAttr::_Meta;
    field->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_writeProxy = igEnvironmentMapShader2::getClassMeta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", arkRegisterFields__26igPsx2EnvironmentMapShaderFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FC4F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FC5A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FC6D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FC740);

void igTransformSequence1_5::vfunc108() {
    _drivenChannels &= ~8;
    _scaleList = NULL;
}

igVec3f* igTransformSequence1_5::vfuncC0(int index) {
    if (_drivenChannels & 8) {
        return &((igVec3f*)_scaleList->_data)[index];
    }
    return NULL;
}

void igTransformSequence1_5::vfunc104() {
    _drivenChannels &= ~1;
    _xlateList = NULL;
}

long igTransformSequence1_5::vfuncFC() {
    return _animationDuration;
}

long igTransformSequence1_5::vfuncD8(int index) {
    return ((long*)_timeListLong->_data)[index];
}

igVec3f* igTransformSequence1_5::vfuncA0(int index) {
    if (_drivenChannels & 1) {
        return &((igVec3f*)_xlateList->_data)[index];
    }
    return NULL;
}

int igTransformSequence1_5::vfunc9C() {
    if (_drivenChannels & 1) {
        return _xlateList->_count;
    }
    return 0;
}

int igTransformSequence1_5::vfunc10C() {
    if (_drivenChannels & 8) {
        return _scaleList->_count;
    }
    return 0;
}

unsigned char igTransformSequence1_5::vfuncE8() {
    return _drivenChannels;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FC970);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FCA40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FCAC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FCB80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FCC20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FCD90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FCE90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FD860);

void igAnimationCombiner::setHierarchyUpdated(bool hierarchyUpdated) {
    _hierarchyUpdated = hierarchyUpdated;
}

/* igTransformSource's quaternion getters (slots 0x5C..0x68). The matrix local has no identity
   call, so it is raw storage and not a default-constructed igMatrix44f. */
extern "C" void func_001DBAC0(igQuaternionf* q, const igMatrix44f* m);
extern "C" void func_001DA0D0(const igMatrix44f* matrix, igVec3f* translation);

extern "C" bool func_001FDDE0(igTransformSource* self, igQuaternionf* q, igVec3f* t, long time) {
    float m[4][4];
    bool ok = self->vfunc54(*(igMatrix44f*)m, time);
    func_001DBAC0(q, (const igMatrix44f*)m);
    func_001DA0D0((const igMatrix44f*)m, t);
    return ok;
}

extern "C" bool func_001FDE50(igTransformSource* self, igQuaternionf* q, long time) {
    float m[4][4];
    bool ok = self->vfunc54(*(igMatrix44f*)m, time);
    func_001DBAC0(q, (const igMatrix44f*)m);
    return ok;
}

extern "C" bool func_001FDEA0(igTransformSource* self, igQuaternionf* q, igVec3f* t, long time, int extra, int extra2) {
    float m[4][4];
    bool ok = self->vfunc58(*(igMatrix44f*)m, time, extra, extra2);
    func_001DBAC0(q, (const igMatrix44f*)m);
    func_001DA0D0((const igMatrix44f*)m, t);
    return ok;
}

bool igTransformSource::vfunc58(igMatrix44f& m, long time, int extra, int extra2) {
    return vfunc54(m, time);
}

extern "C" bool func_001FDF20(igTransformSource* self, igQuaternionf* q, long time, int extra, int extra2) {
    float m[4][4];
    bool ok = self->vfunc58(*(igMatrix44f*)m, time, extra, extra2);
    func_001DBAC0(q, (const igMatrix44f*)m);
    return ok;
}

long igTraversal::vfunc60() {
    if (_userTimeState) {
        return _timeLong;
    }
    return D_00470B38->vfunc60();
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FDFB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FE1D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FE350);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FE500);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FE5F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FE720);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FEC30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FECE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FEF00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FEF10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FEF30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FEFB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FF030);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FF3B0);

void igAnimationCombiner::vfunc24() {
    if (vfunc54()) {
        func_001FECE0(this);
        igObject::vfunc24();
    }
}

bool igAnimationCombiner::vfunc54() {
    return _animationCacheMatrixArray != NULL;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FF4A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FF4D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FF840);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FFA50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FFF80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00200050);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002001D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002001E0);

void igAttrSet::vfunc74() {
    unsigned int count = _attributes->_count;
    unsigned int i;
    for (i = 0; i < count; i++) {
        ((igAttr**)_attributes->_data)[i]->vfunc68();
    }
}

extern "C" void func_00200290(igAttrStack* stack) {
    stack->_count = 0;
    stack->_cachedOverride = -1;
    stack->_lastIncrementalFlushedAttr = stack->_default;
    stack->_hasChangedFromLastIncrementalFlush = false;
    stack->_hasChangedFromRoot = false;
    stack->_cachedRenderPackage = NULL;
}

void igAttrStackManager::vfunc54() {
    if (_numAttrStacks > 0) {
        for (int i = 0; i < _numAttrStacks; i++) {
            func_00200290(((igAttrStack**)_attrStacks->_data)[i]);
        }
        _attrIncrementalUpdateList->_count = 0;
        _attrRootUpdateList->_count = 0;
        func_002017F0(this);
        _updateLightAttrs->_count = 0;
        _lightDisableAttrPool->_freeIndex = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00200350);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00200440);

extern "C" void func_00200510() {
    if (D_00473BF8) {
        igObjectRef::release(D_00473BF8);
    }
    D_00473BF8 = NULL;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00200570);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002006C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00200A30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00200C80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00200E70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00200E80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00201120);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002014D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002017F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002018D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00201A90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00201B60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00201C10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00201CB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00201D50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00201E30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00201EF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00201FF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00202500);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00202750);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00202820);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002028B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00202A00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00202AD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00202C60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00202E40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00202E70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00202F60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00203090);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00203180);

void igTransform::vfunc94(long time) {
    if (_transformInput) {
        _transformInput->vfunc54(_m, time);
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00203220);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00203400);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00203960);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002039C0);

#ifdef NON_MATCHING
long igCommonTraversal::vfunc60() {
    if (_timeStack->_count == 0) {
        if (!_timeBuffered) {
            if (_userTimeState) {
                _timeLongBuf = _timeLong;
            } else {
                _timeLongBuf = D_00470B38->vfunc60();
            }
            _timeBuffered = true;
        }
        return _timeLongBuf;
    }
    return ((long*)_timeStack->_data)[_timeStack->_count - 1];
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc60__17igCommonTraversalFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00203AC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00204560);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00204750);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00204AB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00204B50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00204BB0);

extern "C" int func_00204BE0(char* object) {
    return *(unsigned char*)(object + 0x40);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00204BF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00204CE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00204D80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00204FC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00205030);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00205670);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00205700);

void func_00207360(igMetaObject* meta) {
    func_00207370(D_00473CB0, meta);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00207370);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00207610);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002076C0);

void func_00207720() {
    if (D_00473CB0) {
        igObjectRef::release(D_00473CB0);
    }
}

void igCommonTraversal::vfunc24() {
    igTraversal::vfunc24();
}

void igCommonTraversal::vfunc70() {
    _sorter->vfunc54(_attrStack);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc74__17igCommonTraversalFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00207860);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002078B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00207990);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00207CB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00207D50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00207D60);

#ifdef NON_MATCHING
void igCommonTraversal::vfunc78(long time) {
    igLongStack* stack = _timeStack;
    int index = stack->_count;
    if (stack->_count < stack->_capacity) {
        stack->_count++;
    } else {
        func_0013A480(stack, stack->_count + 1, sizeof(long));
    }
    ((long*)stack->_data)[index] = time;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc78__17igCommonTraversalFl);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc58__17igCommonTraversalFv);

void igCommonTraversal::vfunc7C() {
    _timeStack->_count--;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00208110);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00208140);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002082C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002084F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00208650);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00208730);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002087A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00208830);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00208A10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00209080);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002091E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00209200);

extern "C" void func_00209470(int unused, igCommonTraversal* traversal) {
    func_0013AA20(traversal->_boneMatrixPaletteList, traversal->_boneMatrixPaletteList->_count - 1);
    func_0013AA20(traversal->_blendMatrixPaletteList, traversal->_blendMatrixPaletteList->_count - 1);
    func_0013AA20(traversal->_blendMatrixPaletteLengths, traversal->_blendMatrixPaletteLengths->_count - 1);
}

extern "C" int func_002094C0(int* value) {
    return *value;
}

extern "C" int func_002094D0(int* value) {
    return *value;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002094E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00209660);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00209740);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002097B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002098A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002099E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00209BA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00209DE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00209FF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020A490);

extern "C" void func_0020A800(igObject* a, igObject* b) {
    func_00209080(func_00208A10(b, a), b, a);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020A850);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020A9C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020AA80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020AB40);

extern "C" int func_0020AC60(igTraversal* t, igObject* o) {
    igCommonTraversal* traversal = (igCommonTraversal*)t;
    igNode* node = (igNode*)o;
    func_00201D50(traversal->_attrStack, traversal->_matrixOptimization);
    func_00204AB0(node, traversal);
    func_00201E30(traversal->_attrStack, traversal->_matrixOptimization);
    return 0;
}

extern "C" int func_0020ACC0(igTraversal* t, igObject* o) {
    igCommonTraversal* traversal = (igCommonTraversal*)t;
    igNode* node = (igNode*)o;
    func_00201A90(traversal->_attrStack, traversal->_matrixOptimization);
    func_00205700(node, traversal);
    func_00201B60(traversal->_attrStack, traversal->_matrixOptimization);
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020AD20);

extern "C" int func_0020B110(igTraversal* t, igObject* o) {
    igCommonTraversal* traversal = (igCommonTraversal*)t;
    igNode* node = (igNode*)o;
    func_00201A90(traversal->_attrStack, traversal->_matrixOptimization);
    func_00223150(node, traversal);
    func_00201B60(traversal->_attrStack, traversal->_matrixOptimization);
    return 0;
}

extern "C" int func_0020B170(igObject* a, igObject* b) {
    func_00224A60(b, a);
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020B1A0);

extern "C" int func_0020B310(igObject* a, igObject* b) {
    func_0020FF70(b, a);
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020B340);

void igTransformRecorder::setMvm(const igMatrix44f& mvm) {
    _mvm = mvm;
}

void igTransformRecorder::setM(const igMatrix44f& m) {
    _m = m;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020B4D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020B5F0);

void igShader2::vfunc94(igTraversal* traversal) {
}

extern "C" int func_0020B700(igCompileTraversal* traversal, igEnvironmentMapShader2* shader) {
    shader->vfuncB0(0);
    shader->vfuncA8(traversal);
    return 0;
}

extern "C" int func_0020B760(igCompileTraversal* traversal, igEnvironmentMapShader2* shader) {
    shader->vfuncB0(1);
    shader->vfuncA8(traversal);
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020B7C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020B8F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020BA80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020BB60);

void func_0020BCC0(igMetaObject* meta) {
    func_0020C020(D_00473CB8, meta);
}

void func_0020BCD0() {
    D_00473CB8 = igTraversalFunctionList::instantiateFromPool(func_001523F0());
}

void func_0020BD00() {
    if (D_00473CB8) {
        igObjectRef::release(D_00473CB8);
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020BD50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020BDE0);

void igCompileTraversal::vfunc24() {
    igCommonTraversal::vfunc24();
    vfunc74();
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020C020);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020C350);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020C540);

extern "C" void func_0020C5B0(igObject* a, igObject* b) {
    func_0020CB10(func_0020C600(b, a), b, a);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020C600);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020CB10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020CBA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020CCA0);

extern "C" float* func_0020D810(float* values, int index) {
    return &values[index];
}

extern "C" float func_0020D820(float* values, int index) {
    return values[index];
}

extern "C" int func_0020D830(igCompileTraversal* traversal) {
    traversal->_containsShader = true;
    return 2;
}

extern "C" int func_0020D840(igCompileTraversal* traversal) {
    traversal->_containsShader = true;
    return 2;
}

extern "C" int func_0020D850(igCompileTraversal* traversal) {
    traversal->_containsShader = true;
    return 2;
}

extern "C" int func_0020D860(igCompileTraversal* traversal) {
    traversal->_containsShader = true;
    return 2;
}

extern "C" int func_0020D870(igCompileTraversal* traversal) {
    traversal->_containsShader = true;
    return 2;
}

extern "C" int func_0020D880(igCompileTraversal* traversal) {
    traversal->_containsShader = true;
    return 2;
}

extern "C" int func_0020D890(igCompileTraversal* traversal) {
    traversal->_containsShader = true;
    return 2;
}

extern "C" int func_0020D8A0(igCompileTraversal* traversal, igEnvironmentMapShader2* shader) {
    func_00161B00(traversal->_environmentShader2List, shader);
    shader->vfuncA8(traversal);
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020D8F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020DA10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020DB70);

extern "C" int func_0020DBE0() {
    return 0;
}

extern "C" int func_0020DBF0() {
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020DC00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020DC60);

void igCompiledGraph::vfunc74() {
    func_0020DC60(this);
    _restoreAttrs->_count = 0;
    _srcMvmAttrIdx->_count = 0;
    _destMvmAttrPtr->_count = 0;
    _instMvmAttrPtr->_count = 0;
    _compiledList->_count = 0;
    _moCount = 0;
    _lastCompileResult = (igCompileError)0;
}

void igCompiledGraph::vfunc24() {
    func_0020DC60(this);
    igGroup::vfunc24();
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020DF70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020E070);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020E4A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020E680);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020EA50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020EF40);

void igEnvironmentMapShader2::vfuncAC() {
}

igQuaternionfList* igTransformSequence1_5::vfuncB0() {
    return _quatList;
}

igVec3fList* igTransformSequence1_5::vfuncA4() {
    return _xlateList;
}

int igTransformSequence1_5::vfunc94() {
    return _timeListLong->_count;
}

igVec3fList* igTransformSequence1_5::vfuncC4() {
    return _scaleList;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020FE20);

extern "C" int func_0020FF60() {
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020FF70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002103A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002103B0);

#ifdef NON_MATCHING
igMetaObject* igEnvironmentMapShader2::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__23igEnvironmentMapShader2Fv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00210560);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002106D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002107F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00210FC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00211320);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002115F0);

void igEnvironmentMapShader2::setDiffuseTextureBind(igTextureBindAttr* diffuseTextureBind) {
    _diffuseTextureBind = diffuseTextureBind;
    _configured = false;
}

void igEnvironmentMapShader2::setDiffuseTextureCoordIndex(int diffuseTextureCoordIndex) {
    _diffuseTextureCoordIndex = diffuseTextureCoordIndex;
    _configured = false;
}

void igEnvironmentMapShader2::setGlossMapTexture(igTextureAttr* glossMapTexture) {
    _glossMapTexture = glossMapTexture;
    _configured = false;
}

void igEnvironmentMapShader2::setGlossTextureCoordIndex(int glossTextureCoordIndex) {
    _glossTextureCoordIndex = glossTextureCoordIndex;
    _configured = false;
}

void igEnvironmentMapShader2::setReflectionAmount(float reflectionAmount) {
    _reflectionAmount = reflectionAmount;
    _configured = false;
}

void igEnvironmentMapShader2::setIsTransparent(bool isTransparent) {
    _isTransparent = isTransparent;
    _configured = false;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002117D0);

void igEnvironmentMapShader2::vfuncB0(int mode) {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00211920);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00212190);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00212650);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002127C0);

void func_00212C10(igMetaObject* meta) {
    func_00212D80(D_00473D70, meta);
}

void func_00212C20() {
    D_00473D70 = igTraversalFunctionList::instantiateFromPool(func_001523F0());
}

void func_00212C50() {
    if (D_00473D70) {
        igObjectRef::release(D_00473D70);
    }
}

void igFrustCullTraversal::vfunc74() {
    igCommonTraversal::vfunc74();
    _curMVMat = NULL;
    _curProjectionMat = NULL;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00212CD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00212D80);

void igFrustCullTraversal::vfunc58() {
    igCommonTraversal::vfunc58();
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00212E70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00212EC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00213190);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002132F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00213700);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00213800);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00213830);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00213880);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002138D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc40__10igGeometryFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00213AB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00213B00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00213B80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00213C50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00213CF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00213D90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00213E60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00213E80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00213EF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00213F20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00213F30);

#ifdef NON_MATCHING
igMetaObject* igNode::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__6igNodeFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00214070);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002140C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00214250);

bool igGroup::vfunc84(int index, igNode* child) {
    if (child == NULL) {
        return false;
    }
    if (child->vfunc7C(this)) {
        _childList->insert(index, child);
        func_00222830(this, child->_flags);
        return true;
    }
    return false;
}

void igGroup::vfunc24() {
    unsigned int count = _childList ? _childList->_count : 0;
    for (unsigned int i = 0; i < count; i++) {
        ((igNode**)_childList->_data)[i]->vfunc80(this);
    }
    igNode::vfunc24();
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002143F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00214590);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00214650);

void igNode::vfunc68(int flags, bool on) {
    if (on) {
        _flags |= flags;
    } else {
        _flags &= ~flags;
    }
}

bool igGroup::vfunc60() {
    if (vfunc54() > 1) {
        return false;
    }
    unsigned int count = 0;
    if (_childList) {
        count = _childList->_count;
    }
    for (unsigned int i = 0; i < count; i++) {
        if (!((igNode**)_childList->_data)[i]->vfunc60()) {
            return false;
        }
    }
    return true;
}

bool igNode::vfunc60() {
    return vfunc54() < 2;
}

void igGroup::vfunc64(const igMatrix44f* m) {
    unsigned int count = _childList ? _childList->_count : 0;
    for (unsigned int i = 0; i < count; i++) {
        ((igNode**)_childList->_data)[i]->vfunc64(m);
    }
}

void igNode::vfunc64(const igMatrix44f* m) {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00214920);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00214940);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002149C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00214A90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00214BD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00214CC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00214D40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00214EE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002157C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002158F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00215A90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00215E20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00215EA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00217420);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00218DC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00218DD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002194F0);

#ifdef NON_MATCHING
igMetaObject* igShaderProcessor::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__17igShaderProcessorFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002196D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00219930);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00219A10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00219A80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021B260);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021B290);

void igIniShaderFactory::vfunc60() {
    func_00163AB0(_fileCache);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021B450);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021B5A0);

void igIniShaderFactory::vfunc40() {
    igObject::vfunc40();
    if (_fileCachingMode != 2) {
        vfunc60();
    }
}

void igIniShaderFactory::vfunc44() {
    if (_fileCachingMode != 2) {
        vfunc60();
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021B890);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021C130);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021C2F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021CA90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021CC90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021CD30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021CE00);

void func_0021CE20(igMetaObject* meta) {
    func_0021CF50(D_00473DA0, meta);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021CE30);

void igIntersectTraversal::vfunc24() {
    igTraversal::vfunc24();
}

void func_0021CED0() {
    D_00473DA0 = igTraversalFunctionList::instantiateFromPool(func_001523F0());
}

void func_0021CF00() {
    if (D_00473DA0) {
        igObjectRef::release(D_00473DA0);
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021CF50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021D0F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021D1D0);

void igIntersectTraversal::vfunc54() {
    igTraversal::vfunc54();
}

void igIntersectTraversal::vfunc58() {
    igTraversal::vfunc58();
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021D310);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021D7D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021E160);

extern "C" int func_0021E190() {
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021E1A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021E2B0);

#ifdef NON_MATCHING
igMetaObject* igTransform::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__11igTransformFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021E480);

#ifdef NON_MATCHING
igMetaObject* igGeometry::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__10igGeometryFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021E930);

int igLightSet::vfunc70() {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021EAE0);

void igLightSet::vfunc74() {
    unsigned int count = _lights->_count;
    unsigned int i;
    for (i = 0; i < count; i++) {
        ((igLightAttr**)_lights->_data)[i]->vfunc68();
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021EBB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021EC90);

void igLightStateSet::vfunc74() {
    unsigned int count = _lightEnables->_count;
    unsigned int i;
    for (i = 0; i < count; i++) {
        ((igLightStateAttr**)_lightEnables->_data)[i]->vfunc68();
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021ED20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021EFE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021F110);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021F4D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021FD90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021FDE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002204E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00220500);

void igMorphInstance::vfunc40() {
    igGeometry::vfunc40();
    func_00213D90(this, 4, 1);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002209F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00220BB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00220BF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00220CF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00220ED0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00220EE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002211F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00221600);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00221680);

void igMultiTextureShader::vfunc3C() {
    _numTextureStages = 1;
    _isOptimized = false;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00221800);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002218E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002225D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00222650);

int igNode::vfunc54() {
    if (_parentList) {
        return _parentList->_count;
    }
    return 0;
}

igNode* igNode::vfunc58(int index) {
    return ((igNode**)_parentList->_data)[index];
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00222710);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00222790);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00222830);

void igNode::vfunc24() {
    igNamedObject::vfunc24();
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002228E0);

int igNode::vfunc70() {
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00222950);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00222A90);

void igNode::vfunc40() {
    igObject::vfunc40();
    _handle = getMeta()->_id;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00222B10);

#ifdef NON_MATCHING
igMetaObject* igPlanarShadowShader::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__20igPlanarShadowShaderFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00222CE0);

void igPlanarShadowShader::vfunc94(igObject* geom, igObject* mat, igObject* blendMat) {
    func_00161B00(_geoms, geom);
    func_00161B00(_mats, mat);
    func_00161B00(_blendmats, blendMat);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00222F90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00223150);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002234B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002239D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00223E80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00224380);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00224540);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00224700);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00224760);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002247F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00224870);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00224930);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00224A60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00224B10);

long igTransformSource::vfunc78() {
    return 0;
}

long igTransformSource::vfunc74() {
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00224B80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00224CF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002253A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002258B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00225B90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00225D90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00225DF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00226460);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002264F0);

#ifdef NON_MATCHING
igMetaObject* igTransformSource::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__17igTransformSourceFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00226550);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00226590);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002265C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002265E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00226600);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00226630);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00226730);

bool igShader2::vfunc9C() {
    return _isTransparent;
}

void igShader2::setUseRenderPackage(bool useRenderPackage) {
    _useRenderPackage = useRenderPackage;
}

bool igShader2::vfuncA4() {
    return _useRenderPackage;
}

void igShader2::vfunc74() {
    _configured = false;
}

bool igShader2::vfunc8C() {
    return !_configured;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002267C0);

void igShaderData::vfunc58(igObject* push, igObject* pop, igObject* child) {
    func_00161B00(_attrPushLists, push);
    func_00161B00(_attrPopLists, pop);
    func_00161B00(_childLists, child);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00226930);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00226B50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00226C10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00226CD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00226D90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00226DE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00226E90);

void igShaderFactory::vfunc5C(FILE_CACHING_MODE mode) {
    if (mode != _fileCachingMode) {
        _fileCachingMode = mode;
        if (_fileCachingMode == 0) {
            vfunc60();
        }
    }
}

void igShaderFactory::vfunc60() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00226F10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00226FE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00227060);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00227140);

bool igShaderProcessor::vfunc58(igSimpleShader* shader) {
    return shader->_shaderData->_attrPushLists->_count > 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002271C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002274D0);

void igSimpleShader::vfunc94(igTraversal* traversal) {
    igDataPumpManager* manager = _dataPumpManager;
    if (manager) {
        manager->update(traversal->vfunc60());
    }
    _processor->vfunc5C(this, traversal);
}

void igShaderProcessor::vfunc5C(igSimpleShader* shader, igTraversal* traversal) {
}

void igSimpleShader::vfunc98(igTraversal* traversal) {
    _processor->vfunc60(this, traversal);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002276B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00227730);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002277B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00227920);

int igSkeleton::vfunc58() {
    return _boneInfoList->_count;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00227C20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00227CC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00227D60);

int igSkeleton::vfunc70(int index) {
    int iterator = 0;
    int count = 0;
    int result;
    do {
        result = vfunc6C(index, &iterator);
        if (result != -1) {
            count++;
        }
    } while (result != -1);
    return count;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00227E60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00227E90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00227F10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00227F90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00227FF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00228050);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002280E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002281D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002281E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00228840);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00228D00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00228DB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00228ED0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00229020);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00229AA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00229B70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00229CC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022A750);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022AA20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022AB20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022AC30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022AE40);

#ifdef NON_MATCHING
igMetaObject* igStringKey::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__11igStringKeyFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022AEC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022AF20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022B060);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022B160);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022B1E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022B3D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022B4A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022B500);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022B570);

bool igTransform::vfunc60() {
    if (vfunc54() > 1) {
        return false;
    }
    if (_transformInput == NULL) {
        return true;
    } else {
        return _transformInput->vfunc6C();
    }
}

bool igTransformSource::vfunc6C() {
    return false;
}

void igTransform::vfunc64(const igMatrix44f* m) {
    if (!_transformInput) {
        func_001D9B90(&_m, &_m, m);
    } else {
        _transformInput->vfunc70(m);
    }
}

void igTransformSource::vfunc70(const igMatrix44f* m) {
}

int igTransform::vfunc70() {
    return 2;
}

void igTransform::vfunc74() {
    if (_transformInput) {
        _transformInput->vfunc7C();
        func_001D9A20(&_m);
    }
}

void igTransformSource::vfunc7C() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022B710);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022B880);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022B9A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022BA10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022BAE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022BBA0);

igQuaternionf* igTransformSequence1_5::vfuncAC(int index) {
    if (_drivenChannels & 2) {
        return &((igQuaternionf*)_quatList->_data)[index];
    }
    return NULL;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022BCF0);

void igTransformSequence1_5::vfuncF0(long offset) {
    _keyframeTimeOffset = offset;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022BE60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022C0C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022C410);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022C600);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022C670);

int igTransformSequence1_5::vfuncE4(int channel) {
    if (!(_drivenChannels & channel)) {
        return -1;
    }
    switch (channel) {
    case 1:
        return _interpolationMethod[0];
    case 2:
    case 4:
        return _interpolationMethod[1];
    case 8:
        return _interpolationMethod[2];
    default:
        return -1;
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022CB10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022CFF0);

igQuaternionf* igTransformSequence1_5::vfuncB8(int index) {
    if (_drivenChannels & 4) {
        return &((igQuaternionf*)_quatList->_data)[index];
    }
    return NULL;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022D180);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022D270);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022D5C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022D670);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022D800);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022D8E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc74__22igTransformSequence1_5Fv);

long igTransformSequence1_5::vfunc78() {
    return _keyframeTimeOffset + (vfunc94() ? _animationDuration + vfunc74() : 0);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022DDD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022DDF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022E2B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022E2D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022E790);

void func_0022E830(igMetaObject* meta) {
    func_0022E840(D_00473FF8, meta);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022E840);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022E920);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022E9B0);

void func_0022EA10() {
    if (D_00473FF8) {
        igObjectRef::release(D_00473FF8);
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022EA60);

void igTraversal::vfunc54() {
}

void igTraversal::vfunc58() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022EB50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022EC60);

extern "C" int func_0022ED30() {
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022ED40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022EDD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022EEF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022EF10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022F380);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022F440);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022F5F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022FB20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022FED0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002301E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00230430);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00230700);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00230D40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00231080);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00231760);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002317C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00231980);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00231A20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00231AE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00231CC0);

void igVertexArrayHelper::vfunc58(int arg) {
    vfunc54(arg, 0x7FFFFFFF);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002320A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00232410);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00232640);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00232730);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002332B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002333A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002338A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00233B80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00233E00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00234B40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00234ED0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00234F60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002350B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00235180);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00235190);

#ifdef NON_MATCHING
igMetaObject* igPsx2EnvironmentMapShader::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__26igPsx2EnvironmentMapShaderFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00235200);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00235850);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00235B40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00235D20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00235DF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00235EA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00235FC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002363E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00236790);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00236BE0);

void igPsx2EnvironmentMapShader::vfuncB0(int mode) {
}

int igEnvironmentMapShader2::vfuncB4() {
    return 0;
}

void igEnvironmentMapShader2::vfunc74() {
    _configured = false;
}

bool igEnvironmentMapShader2::vfunc60() {
    return false;
}

bool igGroup::vfunc5C() {
    int count = _childList ? _childList->_count : 0;
    return count > 0;
}

int igGroup::vfunc88() {
    return 0;
}

void igNode::vfunc6C(int arg) {
    _flags = arg;
}

#ifdef NON_MATCHING
igMetaObject* igVertexArrayHelper::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__19igVertexArrayHelperFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igTraversal::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__11igTraversalFv);
#endif

void igTraversal::vfunc64(long time) {
    _timeLong = time;
}

#ifdef NON_MATCHING
igMetaObject* igTransformSequence1_5::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__22igTransformSequence1_5Fv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002371E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002371F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00237200);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002372A0);

void igTransformSequence1_5::vfuncD4(int index, long time) {
    igLongList* list = _timeListLong;
    if (list->_count && index >= 0 && index < list->_count) {
        ((long*)list->_data)[index] = time;
    }
}

void igTransformSequence1_5::vfunc98(int index, const igVec3f& value) {
    if (_drivenChannels & 1) {
        igVec3fList* list = _xlateList;
        if (list->_count && index >= 0 && index < list->_count) {
            ((igVec3f*)list->_data)[index] = value;
        }
    }
}

void igTransformSequence1_5::vfuncA8(int index, const igQuaternionf& value) {
    if (_drivenChannels & 2) {
        igQuaternionfList* list = _quatList;
        if (list->_count && index >= 0 && index < list->_count) {
            ((igQuaternionf*)list->_data)[index] = value;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002374D0);

void igTransformSequence1_5::vfuncBC(int index, const igVec3f& value) {
    if (_drivenChannels & 8) {
        igVec3fList* list = _scaleList;
        if (list->_count && index >= 0 && index < list->_count) {
            ((igVec3f*)list->_data)[index] = value;
        }
    }
}

long igTransformSequence1_5::vfuncF4() {
    return _keyframeTimeOffset;
}

void igTransformSequence1_5::vfuncF8(long duration) {
    _animationDuration = duration;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002375B0);

bool igTransformSequence1_5::vfunc58(igMatrix44f& m, long time, int extra, int extra2) {
    return vfunc54(m, time);
}

void igTransformSequence1_5::setUniformTimeEnabled(bool uniformTimeEnabled) {
    _uniformTimeEnabled = uniformTimeEnabled;
}

void igTransformSequence1_5::vfunc7C() {
    _lastTime = 1;
}

#ifdef NON_MATCHING
igMetaObject* igTransformSequence::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__19igTransformSequenceFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00237630);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00237680);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00237690);

void igTransform::setM(const igMatrix44f& m) {
    _m = m;
}

void igTransform::setTarget(int target) {
    _target = target;
}

#ifdef NON_MATCHING
igMetaObject* igTimeTransform1_5::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__18igTimeTransform1_5Fv);
#endif

void igTimeTransform1_5::vfunc94(long bias) {
    _biasLong = bias;
}

long igTimeTransform1_5::vfunc98() {
    return _biasLong;
}

void igTimeTransform1_5::vfunc8C(float scale) {
    _scaleFloat = scale;
}

float igTimeTransform1_5::vfunc90() {
    return _scaleFloat;
}

void igNode::vfunc74() {
}

int igShaderProcessor::vfunc54(igSimpleShader* shader) {
    return 0;
}

#ifdef NON_MATCHING
igMetaObject* igSorter::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__8igSorterFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igSkeleton::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__10igSkeletonFv);
#endif

int igSkeleton::vfunc5C() {
    return _jointCount;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00237760);

int igSkeleton::vfunc68(int index) {
    return ((igSkeletonBoneInfo**)_boneInfoList->_data)[index]->_parentIdx;
}

#ifdef NON_MATCHING
igMetaObject* igSimpleShader::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__14igSimpleShaderFv);
#endif

bool igSimpleShader::vfunc8C() {
    return igShader2::vfunc8C() || _processor->vfunc54(this);
}

#ifdef NON_MATCHING
igMetaObject* igShaderInfo::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__12igShaderInfoFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igShaderFactory::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__15igShaderFactoryFv);
#endif

void igShaderFactory::vfunc64() {
}

#ifdef NON_MATCHING
igMetaObject* igShaderData::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__12igShaderDataFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igShader2::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__9igShader2Fv);
#endif

#ifdef NON_MATCHING
igMetaObject* igShader::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__8igShaderFv);
#endif

int igShader::vfunc88() {
    return 1;
}

#ifdef NON_MATCHING
igMetaObject* igSceneInfo::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__11igSceneInfoFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002378A0);

void igAttrSet::setTrigger(bool trigger) {
    _trigger = trigger;
}

bool igNode::vfunc5C() {
    return false;
}

#ifdef NON_MATCHING
igMetaObject* igMultiTextureShader::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__20igMultiTextureShaderFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igMorphInstance::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__15igMorphInstanceFv);
#endif

int igGeometry::vfunc88() {
    return 1;
}

#ifdef NON_MATCHING
igMetaObject* igMorphBase::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__11igMorphBaseFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00237B60);

#ifdef NON_MATCHING
igMetaObject* igLightStateSet::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__15igLightStateSetFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igLightSet::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__10igLightSetFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igIntersectTraversal::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__20igIntersectTraversalFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igInterpretedShaderProcessor::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__28igInterpretedShaderProcessorFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igInterpretedShader::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__19igInterpretedShaderFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igIniShaderFactory::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__18igIniShaderFactoryFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igHashedUserInfo::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__16igHashedUserInfoFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igGroup::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__7igGroupFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igFrustCullTraversal::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__20igFrustCullTraversalFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00237C10);

#ifdef NON_MATCHING
void igCommonTraversal::vfunc64(long time) {
    igLongStack* stack = _timeStack;
    if (stack->_count == 0) {
        _timeBuffered = false;
        _timeLong = time;
    } else {
        ((long*)stack->_data)[stack->_count - 1] = time;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc64__17igCommonTraversalFl);
#endif

#ifdef NON_MATCHING
igMetaObject* igCompiledGraph::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__15igCompiledGraphFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igCompileTraversal::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__18igCompileTraversalFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igCommonTraversal::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__17igCommonTraversalFv);
#endif

bool igCamera::vfunc60() {
    return false;
}

#ifdef NON_MATCHING
igMetaObject* igAttrStackManager::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__18igAttrStackManagerFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAttrSet::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__9igAttrSetFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAnimationDatabase::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__19igAnimationDatabaseFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAnimationCombiner::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__19igAnimationCombinerFv);
#endif

bool igAnimationCombiner::vfunc5C() {
    return _hierarchyUpdated;
}

igMatrix44f* igAnimationCombiner::vfunc64() {
    return _boneMatrixArray;
}

igMatrix44f* igAnimationCombiner::vfunc68(int index) {
    return &_boneMatrixArray[index];
}

igMatrix44f* igAnimationCombiner::vfunc6C() {
    return _blendMatrixArray;
}

igMatrix44f* igAnimationCombiner::vfunc70(int index) {
    return &_blendMatrixArray[index];
}

#ifdef NON_MATCHING
igMetaObject* igActor::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__7igActorFv);
#endif

bool igActor::vfunc60() {
    return false;
}

#ifdef NON_MATCHING
igMetaObject* igActorList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__11igActorListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igActorInfo::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__11igActorInfoFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAnimationTrack::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__16igAnimationTrackFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAnimationTrackList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__20igAnimationTrackListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAnimationTransitionParams::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__27igAnimationTransitionParamsFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAnimationTransitionPoint::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__26igAnimationTransitionPointFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAnimationTransitionPointList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__30igAnimationTransitionPointListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAnimationTransitionDefinition::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__31igAnimationTransitionDefinitionFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAnimationTransitionDefinitionList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__35igAnimationTransitionDefinitionListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAnimationList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__15igAnimationListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAnimationBinding::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__18igAnimationBindingFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAnimationBindingList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__22igAnimationBindingListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAnimationSystem::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__17igAnimationSystemFv);
#endif

bool igAnimationSystem::vfunc54() {
    return _animHierarchy != NULL;
}

#ifdef NON_MATCHING
igMetaObject* igAnimationCombinerList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__23igAnimationCombinerListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAnimationCombinerBoneInfo::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__27igAnimationCombinerBoneInfoFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAnimationCombinerBoneInfoList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__31igAnimationCombinerBoneInfoListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAnimationCombinerBoneInfoListList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__35igAnimationCombinerBoneInfoListListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAnimationCombinerBoneInfoPool::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__31igAnimationCombinerBoneInfoPoolFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igObjectPool::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__12igObjectPoolFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAnimationModifier::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__19igAnimationModifierFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAnimationModifierList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__23igAnimationModifierListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAnimationState::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__16igAnimationStateFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAnimationStateList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__20igAnimationStateListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAnimationStatePool::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__20igAnimationStatePoolFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAppearance::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__12igAppearanceFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAppearanceList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__16igAppearanceListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAttrStack::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__11igAttrStackFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAttrStackList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__15igAttrStackListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igNonRefCountedAttrStackManagerList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__35igNonRefCountedAttrStackManagerListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igBillboard::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__11igBillboardFv);
#endif

bool igBillboard::vfunc60() {
    return false;
}

#ifdef NON_MATCHING
igMetaObject* igBitMask::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__9igBitMaskFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igBlendMatrixSelect::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__19igBlendMatrixSelectFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igBoundingBoxesMaker::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__20igBoundingBoxesMakerFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igCamera::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__8igCameraFv);
#endif

void igCamera::vfunc84() {
}

void igCamera::vfunc88() {
}

#ifdef NON_MATCHING
igMetaObject* igCompiledTransform::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__19igCompiledTransformFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igCompiledTransformList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__23igCompiledTransformListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igBlendListRecord::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__17igBlendListRecordFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igBlendListRecordList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__21igBlendListRecordListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igCompressedTransformSequence1_5Data::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__36igCompressedTransformSequence1_5DataFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igEnvironmentMapShader2List::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__27igEnvironmentMapShader2ListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igGeometryList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__14igGeometryListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igGraphPath::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__11igGraphPathFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igGraphPathList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__15igGraphPathListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igInterpretedShaderData::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__23igInterpretedShaderDataFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igProbe::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__7igProbeFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAnimation::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__11igAnimationFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igModelViewMatrixBoneSelect::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__27igModelViewMatrixBoneSelectFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igModelViewMatrixBoneSelectList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__31igModelViewMatrixBoneSelectListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igMorphSequenceData::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__19igMorphSequenceDataFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igMorphSequenceDataList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__23igMorphSequenceDataListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igMorphSequence::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__15igMorphSequenceFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igNodeList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__10igNodeListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igNodeListList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__14igNodeListListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igNonRefCountedNodeList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__23igNonRefCountedNodeListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igOverrideAttrSet::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__17igOverrideAttrSetFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igProperty::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__10igPropertyFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igPropertyList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__14igPropertyListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igTraversalFunctionList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__23igTraversalFunctionListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igLightStateAttrPool::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__20igLightStateAttrPoolFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igModelViewMatrixAttrPool::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__25igModelViewMatrixAttrPoolFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igTimeAttrPool::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__14igTimeAttrPoolFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igProjectionMatrixAttrPool::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__26igProjectionMatrixAttrPoolFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igVertexBlendMatrixAttrPool::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__27igVertexBlendMatrixAttrPoolFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igVertexBlendMatrixListAttrPool::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__31igVertexBlendMatrixListAttrPoolFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igMatrixObjectPool::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__18igMatrixObjectPoolFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igTextureMatrixAttrPool::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__23igTextureMatrixAttrPoolFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igBlendMatricesAttrPool::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__23igBlendMatricesAttrPoolFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igShaderFactoryList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__19igShaderFactoryListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igUserInfo::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__10igUserInfoFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igSkeletonBoneInfo::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__18igSkeletonBoneInfoFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igSkeletonBoneInfoList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__22igSkeletonBoneInfoListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAnimationHierarchy::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__20igAnimationHierarchyFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igSkeletonList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__14igSkeletonListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igSkin::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__6igSkinFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igSkinList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__10igSkinListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igRenderPackage::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__15igRenderPackageFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igRenderPackagePool::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__19igRenderPackagePoolFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igRenderPackageList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__19igRenderPackageListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igPropertyKey::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__13igPropertyKeyFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igStringValue::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__13igStringValueFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igPropertyValue::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__15igPropertyValueFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igTimeTransform::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__15igTimeTransformFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igTransformStack::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__16igTransformStackFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igNonRefCountedTransformList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__28igNonRefCountedTransformListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igTransformRecorder::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__19igTransformRecorderFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igTransientShaderData::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", getMeta__21igTransientShaderDataFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00238360);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00238370);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00238380);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00238390);

extern "C" int func_002383A0() {
    return 4;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002383B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002383C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002383D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002383E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002383F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00238400);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00238410);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00238420);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00238430);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00238440);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00238450);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00238460);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00238470);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00238480);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00238490);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002384A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002384B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002384C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002384D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002384E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002384F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00238500);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00238510);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00238520);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00238530);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00238540);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00238550);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00238560);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00238590);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00238610);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00238690);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00238710);
