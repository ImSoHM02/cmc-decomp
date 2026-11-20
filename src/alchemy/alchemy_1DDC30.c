#include "common.h"
/* First, in this order, so that the typed lists' template instances are instantiated in the
   order the original's tail shows (tmpl1: each template's members come out in reverse order
   of instantiation). The original runs from igTNonRefCountedObjectList<igRenderPackage>
   (0x238360) through <igNode>, igTDataList<igTraversalFunction>::vfunc54 (0x2383A0) and the
   igTObjectList run (0x2383B0-0x238550) to its vfunc44 (0x238560). */
#include "alchemy/igNonRefCountedNodeList.h"
#include "alchemy/igNonRefCountedTransformList.h"
#include "alchemy/igNonRefCountedAttrStackManagerList.h"
#include "alchemy/igRenderPackageList.h"
#include "alchemy/igTraversalFunctionList.h"
#include "alchemy/igNodeList.h"
#include "alchemy/igNodeListList.h"
#include "alchemy/igAttrStackList.h"
#include "alchemy/igGeometryList.h"
#include "alchemy/igCompiledTransformList.h"
#include "alchemy/igSkinList.h"
#include "alchemy/igAnimationModifierList.h"
#include "alchemy/igSkeletonBoneInfoList.h"
#include "alchemy/igSkeletonList.h"
#include "alchemy/igShaderFactoryList.h"
#include "alchemy/igPropertyList.h"
#include "alchemy/igMorphSequenceDataList.h"
#include "alchemy/igModelViewMatrixBoneSelectList.h"
#include "alchemy/igAnimationBindingList.h"
#include "alchemy/igAnimationTrackList.h"
#include "alchemy/igAnimationTransitionPointList.h"
#include "alchemy/igAnimationTransitionDefinitionList.h"
#include "alchemy/igAnimationList.h"
#include "alchemy/igGraphPathList.h"
#include "alchemy/igEnvironmentMapShader2List.h"
#include "alchemy/igBlendListRecordList.h"
#include "alchemy/igAppearanceList.h"
#include "alchemy/igAnimationCombinerBoneInfoList.h"
#include "alchemy/igAnimationCombinerBoneInfoListList.h"
#include "alchemy/igAnimationStateList.h"
#include "alchemy/igAnimationCombinerList.h"
#include "alchemy/igActorList.h"
/* tools/alchemy_twins.py: begin */
#include "alchemy/igArkCore.h"
#include "alchemy/igDriverDatabase.h" /* hand: alch321 */
#include "alchemy/igImage.h" /* hand: alch324 */
#include "alchemy/igObjectList.h" /* hand: alch321 */
#include "alchemy/igResource.h" /* hand: sig31 */
#include "alchemy/igIntMetaField.h" /* hand: alch17 */
#include "alchemy/igIntObject.h" /* hand: nulldef6 */
#include "alchemy/igFloatObject.h" /* hand: nulldef6 */
#include "alchemy/igBoolObject.h" /* hand: nulldef6 */
#include "alchemy/igRegistryValue.h" /* hand: nulldef6 */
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
#include "alchemy/igCharArrayMetaField.h"
#include "alchemy/igClearAttr.h"
#include "alchemy/igClippingStateAttr.h"
#include "alchemy/igColorAttr.h"
#include "alchemy/igColorMaskAttr.h" /* hand: alch352 */
#include "alchemy/igCommonTraversal.h"
#include "alchemy/igCompileTraversal.h"
#include "alchemy/igCompiledGraph.h"
#include "alchemy/igCompiledTransform.h"
#include "alchemy/igCompiledTransformList.h"
#include "alchemy/igCompressedTransformSequence1_5Data.h"
#include "alchemy/igCullFaceAttr.h"
#include "alchemy/igDataList.h"
#include "alchemy/igDataPumpInfo.h"
#include "alchemy/igDataPumpList.h"
#include "alchemy/igDataPumpManager.h"
#include "alchemy/igDepthStateAttr.h"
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
#include "alchemy/igLightingStateAttr.h" /* hand: alch318 */
#include "alchemy/igTextureStateAttr.h" /* hand: alch318 */
#include "alchemy/igAlphaFunctionAttr.h"
#include "alchemy/igAlphaStateAttr.h" /* hand: alch318 */
#include "alchemy/igGeometryMaskAttr.h" /* hand: alch318 */
#include "alchemy/igStencilFunctionAttr.h" /* hand: alch318 */
#include "alchemy/igMath.h" /* hand: alch318 (igFabs) */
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
#include "alchemy/igMatrixObjectList.h"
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
#include "alchemy/igPixelPipelineModeAttr.h" /* hand: alch352 */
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
#include "alchemy/igTextureMatrixStateAttr.h" /* hand: alch352 */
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
#include "alchemy/igVertexArray2.h"
#include "alchemy/igVertexData.h"
#include "alchemy/igVertexArrayHelper.h"
#include "alchemy/igVertexBlendMatrixAttr.h"
#include "alchemy/igVertexBlendMatrixAttrPool.h"
#include "alchemy/igVertexBlendMatrixListAttr.h"
#include "alchemy/igVertexBlendMatrixListAttrPool.h"
#include "alchemy/igViewportAttr.h" /* hand: type3 */
#include "alchemy/igVisualAttribute.h"
#include "alchemy/igVolume.h"
#include "alchemy/igVolumeList.h"

/* Functions another file names by address, and the module-init function. */
extern "C" igMetaObject* ig_object_list_get_static_meta();
extern "C" igMetaObject* ig_object_get_static_meta();
extern "C" igObjectRef ig_object_list_ark_register();
extern "C" igObjectRef func_0015F280();
extern "C" void ig_visual_context_register_class();
extern "C" void func_001DDC30();
extern "C" void func_001DE380();
extern "C" void func_001DF3F0();
extern "C" void func_001E48D0();
extern "C" igMetaObject* ig_geometry_get_static_meta();
extern "C" void func_001EC180();
extern "C" igObjectRef ig_geometry_ark_register();
extern "C" void func_001EFED0();
extern "C" void func_001F2050();
extern "C" void func_001F36F0();
extern "C" void func_001F5080();
/* tools/alchemy_twins.py: end */
#include "alchemy/igGeometryAttr.h" /* hand: alch121 (igGeometry::vfunc94) */
#include "alchemy/igGeometryAttr1_5.h" /* hand: alch406 (func_0021D7D0) */
#include "alchemy/igGroup.h" /* hand: alch19 */
/* hand: alch22. Module functions of this unit named by address; signatures read from the code. */
struct UnkTransformNode;
extern "C" void func_00224A60(UnkTransformNode* node, igObject* traversal);
extern "C" void func_0020FF70(igObject* a, igObject* b);
extern "C" igObject* func_00208A10(igObject* a, igObject* b);
extern "C" int func_00209080(igObject* unused, igTransform* transform, igCommonTraversal* traversal);
extern "C" int func_0022ED40(igTraversal* traversal, igNode* node);
extern "C" igObject* func_0020C600(igObject* a, igObject* b);
extern "C" int func_0020CB10(igObject* unused, igTransform* transform, igCommonTraversal* traversal);
extern "C" void func_0020DC60(igCompiledGraph* graph);
extern "C" void func_00163AB0(void* map);
extern "C" void func_00161B00(void* list, igObject* item);
extern "C" void func_00161A50(igDataList* list);
extern "C" int func_00213F20(igGraphPath* path);
extern "C" void func_00213F30(igGraphPath* path, int count, igMatrix44f* matrix, long time);
extern "C" int func_00161DD0(void* list, igObject* item, int start);
extern "C" void func_00200C80(igAttrStackManager* manager, igNonRefCountedAttrList* list);
extern "C" void func_00201C10(igAttrStackManager* manager, igMetaObject* meta);
extern "C" void func_00220EE0(igMorphSequence* sequence, igFloatList* coef, long time);
extern igMetaObjectList* D_00473BF8; /* the registered attribute metas */
extern "C" void func_00200570(igMetaObject* meta);
#include "alchemy/igLightAttr.h"
extern "C" bool ig_object_is_of_type(igObject* object, igMetaObject* meta);
extern "C" int strcmp(const char* a, const char* b);
extern "C" const char* D_003F0408; /* the string used when a counted string is empty (hand: alch47) */
extern const float D_004372C8[3]; /* the zero vector (hand: alch55, also alchemy_1C9820) */
extern const igMatrix44f D_00437160; /* the identity matrix (hand: alch206) */
extern "C" int func_0022EA60(igTraversal* traversal, igNode* node); /* hand: alch47, traverses node (0x22EA60) */
extern "C" void func_00220ED0(igMorphSequence* sequence, igMorphInstance* instance, long time);
extern "C" void func_0021F4D0(igMorphInstance* instance); /* hand: alch47 */
extern "C" int func_00226460(); /* hand: alch47, registers on first call (0x226460) */
extern "C" float D_003F6878; /* hand: alch47, 1 / igFrustCullTraversal::_outerFrustCullScale */
extern "C" float D_003F6880; /* hand: alch47, 1 / igFrustCullTraversal::_outerScissorWindowScale */
extern "C" void func_00213D90(igGeometry* geometry, unsigned int flags, int on);
extern "C" void func_00201D50(igAttrStackManager* stack, igAttr* attr);
extern "C" void func_00201E30(igAttrStackManager* manager, igAttr* attr);
extern "C" void func_00201A90(igAttrStackManager* stack, igAttr* attr); /* hand: alch278, pushes any attribute (func_00207CB0 passes a model-view matrix) */
extern "C" void func_00201B60(igAttrStackManager* stack, igAttr* attr); /* pops what func_00201A90 pushed */
extern "C" void func_00204AB0(igNode* node, igCommonTraversal* traversal);
extern "C" void func_00205700(igNode* node, igCommonTraversal* traversal);
extern "C" void func_00223150(igPlanarShadowShader* shader, igCommonTraversal* traversal);
extern "C" void func_00202750(igBitMask* mask); /* hand: alch32 */
extern igNonRefCountedAttrStackManagerList* D_00473C00; /* hand: alch32 */
extern "C" bool func_001668A0(igRegistry* registry, int section, const char* name, bool* value, bool defaultValue, int a); /* hand: alch32 */
/* hand: alch22 end */
#include "alchemy/igMetaEnum.h" /* hand: alch16 */
#include "alchemy/igUnsignedCharMetaField.h" /* hand: alch16 */
#include "alchemy/igUnsignedCharArrayMetaField.h" /* hand: alch16 */
#include "alchemy/igRenderListAttr.h" /* hand: alch16 */
#include "alchemy/__internalObjectList.h" /* hand: alch16 */
#include "alchemy/igVisualContext.h" /* hand: alch16 */
#include "alchemy/igGenericAttrDefaultManager.h" /* hand: alch370 */
#include "alchemy/igGenericCapabilityManager.h" /* hand: alch370 */
#include "alchemy/igVisualContextAttrDefaultManager.h" /* hand: alch370 */
#include "alchemy/igVisualContextCapabilityManager.h" /* hand: alch370 */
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
#include "alchemy/igVertexBlendStateAttr.h" /* hand: alch84 */
#include "alchemy/igStringRefList.h" /* hand: alch126 (func_0021B260) */
#include <stdio.h> /* dcast2 */
#include <string.h> /* hand: alch368 */
#include "alchemy/igDataPump.h" /* hand: alch368 */
#include "alchemy/igDataPumpInterface.h" /* hand: alch368 */
#include "alchemy/igAnimation.h" /* dcast2 */
#include "alchemy/igAnimationList.h" /* dcast2 */
#include "alchemy/igAnimationTrack.h" /* dcast2 */
#include "alchemy/igAnimationTrackList.h" /* dcast2 */
#include "alchemy/igDirectory.h" /* dcast2 */
#include "alchemy/igGeometrySetAttr.h"
#include "alchemy/placement.h"
extern "C" void func_0013B7C0(igDirectory* directory, const char* name);
extern "C" bool func_00213EF0(igGraphPath* path);
extern igIntList** D_00474028; /* hand: alch208. 9991 buckets of vertex indices, hashed by position (func_002317C0) */
extern "C" int func_0013A770(igDataList* list, void* item, void* compare, int start); /* hand: alch208. Index of the element compare calls equal, -1 if none */
extern "C" void* operator_new(size_t size);
extern igMetaField* D_00473D78;
extern "C" int func_0020D830(igTraversal* traversal, igNode* node);
extern "C" int func_0020D840(igTraversal* traversal, igNode* node);
extern "C" int func_0020D8A0(igTraversal* traversal, igNode* node);
extern "C" int func_0020D850(igTraversal* traversal, igNode* node);
extern "C" int func_0020D860(igTraversal* traversal, igNode* node);
extern "C" int func_0020D870(igTraversal* traversal, igNode* node);
extern "C" int func_0020D880(igTraversal* traversal, igNode* node);
extern "C" int func_0020D890(igTraversal* traversal, igNode* node);
extern "C" int func_0020CCA0(igTraversal* traversal, igNode* node);
extern "C" int func_0020CBA0(igTraversal* traversal, igNode* node);
extern "C" int func_0020C5B0(igTraversal* traversal, igNode* node);
extern "C" int func_0020DB70(igTraversal* traversal, igNode* node);
extern "C" int func_0020D8F0(igTraversal* traversal, igNode* node);
extern "C" int func_0020DA10(igTraversal* traversal, igNode* node);
extern "C" int func_0020DBE0(igTraversal* traversal, igNode* node);
extern "C" int func_0020DBF0(igTraversal* traversal, igNode* node);
extern igMetaObject* D_00472D58;
extern igMetaObject* D_00473278;
extern igMetaObject* D_00473560;
extern igMetaObject* D_004735B0;
extern igMetaObject* D_00473000;
extern igMetaObject* D_00472CE0;
extern "C" int func_0021E190(igTraversal* traversal, igNode* node);
extern "C" int func_0021E1A0(igTraversal* traversal, igNode* node);
extern "C" int func_0021E2B0(igTraversal* traversal, igNode* node);
extern "C" int func_0021E480(igTraversal* traversal, igNode* node);
extern "C" void func_0022EC60(igTraversalFunctionList* list, igMetaObject* meta, igTraversalFunction function);
extern "C" int func_0022ED30(igTraversal* traversal, igNode* node);
extern "C" int func_00213700(igTraversal* traversal, igNode* node);
extern "C" int func_00213800(igTraversal* traversal, igNode* node);
extern "C" void* memset(void* dst, int c, unsigned int n);
extern "C" const char D_0043A8C0[]; /* hand: alch195, the empty default string */
extern "C" bool func_00214EE0(igIniShaderFactory* factory, bool reload); /* hand: alch195, loads _interface unless loaded and !reload */
extern "C" bool func_001661C0(igRegistry* registry, int section, const char* name, igRef<igStringObj>* value, const char* defaultValue, int a); /* hand: alch195, as in alchemy_18D5C0 */
extern "C" bool func_001FF840(igAnimationDatabase* database, igObjectList* list, igIGBFile* file, igObject* object); /* dcast2: one list's entries against object */
extern "C" int func_0013BC80(igDirectory* directory, igMetaField* field, igObject* value); /* dcast2: index of the entry whose field holds value */
extern igMetaField* igDirEntry_k_ref;
extern "C" igMetaField* D_00473BE8; /* dcast2: igAnimation's track-list field, looked up once */
extern "C" const char D_0043A3B0[];
extern "C" const char D_0043A768[];
extern "C" const char D_0043A758[];
extern "C" bool func_00145B40(igIGBFile* file, igObject* owner, const char* name, igObject* object); /* hand: alch171 (alch165) */
extern "C" igProperty* func_00214940(igHashedUserInfo* info); /* hand: sig12, creates _searchProperty on first use and returns it */
extern igMetaField* igLightAttr_k_position; /* hand: alch155 */
extern igMetaField* igLightAttr_k_direction; /* hand: alch155 */
extern "C" void func_001DC690(igVec3f* out, const igVec3f* in, const igMatrix44f* matrix); /* hand: alch155 */
extern "C" void func_001DC620(igVec3f* out, const igVec3f* v, const igMatrix44f* matrix); /* hand: alch155 */
extern "C" igRef<igVolumeList> func_001D8EC0(igMemoryPool* pool); /* hand: alch155 */
extern "C" void func_0021D1D0(igIntersectTraversal* traversal); /* hand: alch155 */
extern "C" bool func_001FC970(igAnimationBinding* binding, igAnimationHierarchy* hierarchy); /* hand: alch155 */
extern "C" igRef<igDirectory> func_00168110(void* owner, const void* key); /* sig25: the directory named key (its result goes to func_0013B8E0) */
extern "C" const char D_0043AAD0[];
extern "C" const char D_0042B208[];
extern "C" void func_00211920(igTextureCubeAttr* texture);
extern "C" int strcasecmp(const char* a, const char* b);
extern "C" void func_0013A690(igDataList* list, int index, int elementSize);
/* hand: alch139. Reads a bool from the registry into value, defaultValue when unset. */
extern "C" bool func_0023DA30(igRegistry* registry, int section, const char* name, bool* value, bool defaultValue, int a);
extern bool D_0046E7A0; /* hand: alch139. The "generateCompileGraphBounds" registry flag */
extern "C" char D_0043A840[]; /* "generateCompileGraphBounds" (hand: alch139) */
extern igMetaField* igNamedObject_k_name; /* hand: alch139 (igShaderInfo::vfunc58) */
extern "C" char D_0043AAC8[]; /* "empty" (hand: alch139) */
/* hand: alch139. Finds the object of list whose string field equals name (0x161F90). */
extern "C" igObject* func_00161F90(igObjectList* list, igMetaField* field, const char* name);
extern "C" int func_0015D920(igMetaObject* meta, bool recursive); /* hand: alch139 */
extern "C" bool func_0015DE80(igMetaObject* meta, igMetaObject* base);
inline bool igObject::isNotOfType(igMetaObject* meta) { return !ig_object_is_of_type(this, meta); } /* hand: isof1 */
inline bool igMetaObject::isNotSubclassOf(igMetaObject* base) { return !func_0015DE80(this, base); } /* hand: alch347 */
extern "C" igMemoryPool* func_00160E30(igObject* object);
extern "C" void func_001604D0(igObject* object, igObject* source); /* hand: alch321 */
extern "C" bool func_0013D9E0(igDriverDatabase* database, char* text, const char* name); /* hand: alch321 */
extern "C" void func_001D97D0(igVolume* a, igVolume* b); /* hand: alch321 (ExtendBy through the volume class's table) */
extern "C" int func_0013AE30(igStringRefList* list, igStringRef value, int start); /* hand: alch321 (an igStringRefList find, by value) */
extern "C" igStringRef func_0013D210(igStringRefList* list, int index); /* hand: alch321 */
extern "C" igMetaField* func_0015DB50(igMetaObject* meta, const char* name); /* hand: alch321 */
extern "C" void func_00163050(igObjectRefMetaField* field, igObject* object, igObject* value); /* hand: alch321 */
extern "C" int func_002317C0(int index, igIntList* list, igVertexArray* va);
extern igMetaField* D_00473030;
extern "C" int func_00209FF0(igTraversal* traversal, igGeometry* geometry);
extern "C" void func_0021FD90(igMorphInstance* instance, long time);
extern "C" bool func_001FE720(igAnimationCombiner* combiner, igAnimation* animation, int combineMode, int transitionMode, int status, int* priorities, bool nextPriority, igAnimationBinding* binding);
extern "C" bool func_001FEC30(igAnimationCombiner* combiner, igAnimation* animation, int combineMode, int transitionMode, int status, int* priorities, bool nextPriority);
igRef<igAnimationCombinerBoneInfoPool> D_00473BC0;
igRef<igAnimationStatePool> D_00473BD8;
extern "C" void func_0022AF20(igObjectPool* pool, igObject* (*instantiate)(igMemoryPool* memoryPool));
extern "C" int func_001FCA40(igAnimationBinding* binding, int bone);
extern "C" void func_001FE350(igAnimationCombiner* combiner, igAnimationCombinerBoneInfo* info, int bone);
extern igVertexArray* D_00474018; /* hand: alch87. The vertex array func_00231080 reads the first index from */
extern igVertexArray* D_0047401C; /* hand: alch87. The vertex array func_00231080 reads the second index from */
extern igIntList* D_00474020; /* hand: alch87. The vertex index list func_00231760 maps its keys through */
extern "C" int func_00231080(const int* a, const int* b); /* hand: alch87. Compares two vertices attribute by attribute */
extern igRenderPackageList* D_00473FB8; /* hand: alch84. The list igSorter::vfunc54 sorts */
extern bool g_use_scratchpad_for_traversal; /* hand: alch84. The "useScratchPadForTraversal" registry flag */
extern "C" char D_0042F108[]; /* "" for an unnamed track (hand: alch81) */

/* hand: alch14. Module functions of this unit named by address; signatures read from the code. */
extern "C" igMemoryPool* func_001523F0();
extern "C" void func_0022E9B0();
extern "C" void func_001DE3B0();
extern "C" void func_0022EA10();
extern "C" void func_0022C600();
extern "C" igTransform* ig_transform_instantiate_from_pool(igMemoryPool* pool);
extern "C" void func_00226F10();
extern "C" void func_001E48E0();
extern "C" void func_00226FE0();
extern "C" igNodeList* ig_node_list_instantiate_from_pool(igMemoryPool* pool);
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
extern "C" igCommonTraversal* ig_common_traversal_instantiate_from_pool(igMemoryPool* pool);
extern "C" void func_002076C0();
extern "C" void func_001F3720();
extern "C" void func_00207720();
extern "C" void func_001F5090();
extern "C" void func_00200510();
extern "C" igAnimationModifier* ig_animation_modifier_instantiate_from_pool(igMemoryPool* pool);
extern "C" void func_001F8ED0();
extern "C" void func_001FCAC0();
extern "C" void func_001F8EE0();
extern "C" void func_001FCB80();
extern "C" igAnimation* ig_animation_instantiate_from_pool(igMemoryPool* pool);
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
extern "C" igMetaField* func_0011EDB0(igMemoryPool* pool);
extern "C" igMetaField* func_0011AAF0(igMemoryPool* pool);
extern "C" igMetaField* func_001252B0(igMemoryPool* pool);
extern "C" igMetaField* func_0012FF10(igMemoryPool* pool);
extern "C" igMetaField* ig_float_meta_field_instantiate_from_pool(igMemoryPool* pool);
extern "C" igMetaField* func_00117A90(igMemoryPool* pool);
extern "C" void func_0014CB20(igMetaField* field, int value);
extern "C" void func_0015E080(void (*function)());
extern "C" void func_001375E0(igMetaField* field, bool value);
extern "C" void func_0016A420(igMetaField* field, const char* value);
extern "C" void func_0016E2D0(igMetaField* field, unsigned short value);
extern "C" igMetaField* func_0011D500(igMemoryPool* pool);
extern "C" void func_0014DDE0(igMetaField* field, long value);
extern "C" igMatrix44f func_00103A30(const igVec4f& row0, const igVec4f& row1, const igVec4f& row2, const igVec4f& row3);
extern "C" void func_001465F0(igMetaField* field, float value);
extern "C" void func_0013C700(igMetaField* field, double value);
extern igMetaField* D_00472648;
extern "C" igMetaField* func_00121250(igMemoryPool* pool);
extern "C" void func_0013F9F0(igMetaField* field, int* value);
extern "C" igMetaEnum* func_001E4AD0();
extern "C" igMetaField* func_00128E30(igMemoryPool* pool);
extern "C" igMetaEnum* func_00134EA0();
extern "C" void func_001D7E90(igMetaField* field, const igVec4f* value);
extern "C" igMetaField* func_00116CD0(igMemoryPool* pool);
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
extern "C" igMetaField* func_001173B0(igMemoryPool* pool);
extern igMetaField* D_004725C8;
extern "C" igMetaEnum* func_001F7210();
extern igMetaObject* D_0046F1D8;
extern "C" igMetaField* func_0015DB50(igMetaObject* meta, const char* name);
extern "C" igObject* func_00160A90(igObject* object, int mode); /* clones object into its own pool (mode as func_00160A30) */
extern "C" void func_0015DAA0(igMetaObject* meta, int index, igMetaField* field);
extern "C" void func_0016DD70(igMetaField* field, unsigned char value);
extern "C" igMetaField* ig_unsigned_char_array_meta_field_instantiate_from_pool(igMemoryPool* pool);
extern "C" igMetaEnum* func_001F39F0();
extern igMetaField* D_004725A0;
extern "C" igMetaEnum* func_0015BF90(const char* name, const char** names, int* values, int count);
/* hand: alch14 end */

/* hand: alch9. Unnamed non-virtual routines of this unit, called on the object they take. */
extern "C" {
bool func_001FECE0(igAnimationCombiner* combiner);
void func_00200290(igAttrStack* stack);
void func_002017F0(igAttrStackManager* manager);
void func_00222830(igNode* node, int flags);
}

/* The file's module-init flag (0x46EA64, the first word of the unit's .sbss). */
static bool sModuleInitialised;

/* The file's module init, which the file's arkRegisters run first. All that is left of it is the
   flag that makes it run once. */
extern "C" void func_001DDC30() {
    if (!sModuleInitialised) {
        sModuleInitialised = true;
    }
}

/* Registers igVertexArrayHelper when needed and returns a new instance made in the given memory
   pool. */
igVertexArrayHelper* igVertexArrayHelper::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVertexArrayHelper*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igVertexArrayHelper (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igVertexArrayHelper::instantiateVtable() {
    igVertexArrayHelper* object = new (0) igVertexArrayHelper;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igVertexArrayHelper by handing its arkRegister to the meta system (0x15E780). */
void igVertexArrayHelper::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igVertexArrayHelper's meta object (base
   igObject, instance size 0x8). */
igObjectRef igVertexArrayHelper::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igVertexArrayHelper", 0x8, instantiateVtable, NULL, NULL,
                                     NULL, NULL);
    return list;
}

/* Returns igVertexArrayHelper's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igVertexArrayHelper::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igUserInfo by handing its arkRegister to the meta system (0x15E780). */
void igUserInfo::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igUserInfo's meta object (base igGroup,
   instance size 0x24, abstract; depends on igPropertyList). */
igObjectRef igUserInfo::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igPropertyList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(true, &_Meta, igGroup::arkRegister, igGroup::getStaticMeta, getClassMeta,
                                     "igUserInfo", 0x24, NULL, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

/* Returns igUserInfo's meta object, registering the class first when it is not registered yet. */
igMetaObject* igUserInfo::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igGroup's meta object as it is, without registering (for subclasses' arkRegister). */
igMetaObject* igGroup::getStaticMeta() {
    return _Meta;
}

igMetaField* igUserInfo_k_propertyList;

/* Adds igUserInfo's own meta-fields after the inherited ones, in order: `_propertyList`
   (igPropertyList reference). */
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

/* Registers igTraversal when needed and returns a new instance made in the given memory pool. */
igTraversal* igTraversal::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTraversal*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igTraversal (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igTraversal::instantiateVtable() {
    igTraversal* object = new (0) igTraversal;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igTraversal by handing its arkRegister to the meta system (0x15E780). */
void igTraversal::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igTraversal's meta object (base igObject,
   instance size 0x20; depends on igTraversalFunctionList). */
igObjectRef igTraversal::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igTraversalFunctionList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igTraversal", 0x20, instantiateVtable, NULL,
                                     arkRegisterFields, func_001DE380, dependencies);
    return list;
}

/* Returns igTraversal's meta object, registering the class first when it is not registered yet. */
igMetaObject* igTraversal::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igTraversal_k_nodeSelectProcEnabled;
igMetaField* igTraversal_k_nodeSelectProc;
igMetaField* igTraversal_k_timeLong;
igMetaField* igTraversal_k_userTimeState;
igMetaField* igTraversal_k_travProcs;

/* Adds igTraversal's own meta-fields after the inherited ones, in order: `_nodeSelectProcEnabled`
   (bool), `_nodeSelectProc` (raw pointer), `_timeLong` (long), `_userTimeState` (bool),
   `_travProcs` (igTraversalFunctionList reference). */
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

void func_001DE380() {
    func_0022E9B0();
    func_0015E090(func_0022E830);
}

void func_001DE3B0() {
    func_0022EA10();
}

/* Builds a throwaway igTransientShaderData (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igTransientShaderData::instantiateVtable() {
    igTransientShaderData* object = new (0) igTransientShaderData;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igTransientShaderData by handing its arkRegister to the meta system (0x15E780). */
void igTransientShaderData::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igTransientShaderData's meta object (base
   igShaderData, instance size 0x18; depends on igAttrListList and igDataPumpInfo and
   igNodeListList). */
igObjectRef igTransientShaderData::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAttrListList::registerClass, igDataPumpInfo::registerClass, igNodeListList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igShaderData::arkRegister,
                                     igShaderData::getStaticMeta, getClassMeta,
                                     "igTransientShaderData", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igTransientShaderData's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igTransientShaderData::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igShaderData's meta object as it is, without registering (for subclasses' arkRegister). */
igMetaObject* igShaderData::getStaticMeta() {
    return _Meta;
}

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

/* Registers igTransformSource by handing its arkRegister to the meta system (0x15E780). */
void igTransformSource::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igTransformSource's meta object (base
   igObject, instance size 0x8, abstract). */
igObjectRef igTransformSource::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igTransformSource", 0x8, NULL, NULL, NULL, NULL, NULL);
    return list;
}

/* Returns igTransformSource's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igTransformSource::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igTransformSequence1_5 (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igTransformSequence1_5::instantiateVtable() {
    igTransformSequence1_5* object = new (0) igTransformSequence1_5;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igTransformSequence1_5 by handing its arkRegister to the meta system (0x15E780). */
void igTransformSequence1_5::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igTransformSequence1_5's meta object
   (base igTransformSequence, instance size 0x68; depends on igLongList and igVec3fList and
   igCompressedTransformSequence1_5Data). */
igObjectRef igTransformSequence1_5::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igLongList::registerClass, igVec3fList::registerClass, igCompressedTransformSequence1_5Data::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igTransformSequence::arkRegister,
                                     igTransformSequence::getStaticMeta, getClassMeta,
                                     "igTransformSequence1_5", 0x68, instantiateVtable, NULL,
                                     arkRegisterFields, func_001DF3F0, dependencies);
    return list;
}

/* Returns igTransformSequence1_5's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igTransformSequence1_5::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igTransformSequence's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igTransformSequence::getStaticMeta() {
    return _Meta;
}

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
/* Adds igTransformSequence1_5's own meta-fields after the inherited ones, in order:
   `_timeListLong` (igLongList reference), `_interpolationDataTranslation` (igVec3fList
   reference), `_interpolationDataRotation` (igVec3fList reference), `_interpolationDataScale`
   (igVec3fList reference), `_drivenChannels` (unsigned char), `_interpolationMethod` (unsigned
   char array), `_keyframeTimeOffset` (long), `_animationDuration` (long), `_compressedDataObject`
   (igCompressedTransformSequence1_5Data reference). */
void igTransformSequence1_5::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, (igMetaFieldFactory)igUnsignedCharMetaField::instantiateFromPool, ig_unsigned_char_array_meta_field_instantiate_from_pool, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, func_0011EDB0};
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

void func_001DF3F0() {
    func_0022C600();
}

/* Registers igTransformSequence by handing its arkRegister to the meta system (0x15E780). */
void igTransformSequence::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igTransformSequence's meta object (base
   igTransformSource, instance size 0x38, abstract; depends on igVec3fList and igQuaternionfList
   and igDoubleList). */
igObjectRef igTransformSequence::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVec3fList::registerClass, igQuaternionfList::registerClass, igDoubleList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(true, &_Meta, igTransformSource::arkRegister,
                                     igTransformSource::getStaticMeta, getClassMeta,
                                     "igTransformSequence", 0x38, NULL, NULL, arkRegisterFields,
                                     NULL, dependencies);
    return list;
}

/* Returns igTransformSequence's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igTransformSequence::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igTransformSource's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igTransformSource::getStaticMeta() {
    return _Meta;
}

igMetaField* igTransformSequence_k_xlateList;
igMetaField* igTransformSequence_k_quatList;
igMetaField* igTransformSequence_k_scaleList;
igMetaField* igTransformSequence_k_timeList;
igMetaField* igTransformSequence_k_startTime;
igMetaField* igTransformSequence_k_uniformTimeEnabled;
igMetaField* igTransformSequence_k_playMode;
igMetaField* igTransformSequence_k_lastTime;
igMetaField* igTransformSequence_k_centerOfRotation;

/* Adds igTransformSequence's own meta-fields after the inherited ones, in order: `_xlateList`
   (igVec3fList reference), `_quatList` (igQuaternionfList reference), `_scaleList` (igVec3fList
   reference), `_timeList` (igDoubleList reference), `_startTime` (double), `_uniformTimeEnabled`
   (bool), `_playMode` (enum), `_lastTime` (int), `_centerOfRotation` (igVec3f). Sets the abstract
   proxy, so that instantiating igTransformSequence makes a igTransformSequence1_5. */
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

/* Registers igTransformRecorder when needed and returns a new instance made in the given memory
   pool. */
igTransformRecorder* igTransformRecorder::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTransformRecorder*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igTransformRecorder (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igTransformRecorder::instantiateVtable() {
    igTransformRecorder* object = new (0) igTransformRecorder;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igTransformRecorder by handing its arkRegister to the meta system (0x15E780). */
void igTransformRecorder::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igTransformRecorder's meta object (base
   igGroup, instance size 0xA0). */
igObjectRef igTransformRecorder::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igGroup::arkRegister, igGroup::getStaticMeta, getClassMeta,
                                     "igTransformRecorder", 0xA0, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igTransformRecorder's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igTransformRecorder::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igTransformRecorder_k_m;
igMetaField* igTransformRecorder_k_mvm;

/* Adds igTransformRecorder's own meta-fields after the inherited ones, in order: `_m`
   (igMatrix44f), `_mvm` (igMatrix44f). */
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

/* Builds a throwaway igNonRefCountedTransformList (no pool), reads its vtable pointer at the
   core's vtable-pointer offset, deletes the object and returns the vtable. */
void* igNonRefCountedTransformList::instantiateVtable() {
    igNonRefCountedTransformList* object = new (0) igNonRefCountedTransformList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igNonRefCountedTransformList by handing its arkRegister to the meta system
   (0x15E780). */
void igNonRefCountedTransformList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igNonRefCountedTransformList's meta
   object (base igNonRefCountedObjectList, instance size 0x14; depends on igTransform). */
igObjectRef igNonRefCountedTransformList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igTransform::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igNonRefCountedObjectList::arkRegister,
                                     igNonRefCountedObjectList::getStaticMeta, getClassMeta,
                                     "igNonRefCountedTransformList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}

/* Returns igNonRefCountedTransformList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igNonRefCountedTransformList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igTransformStack (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igTransformStack::instantiateVtable() {
    igTransformStack* object = new (0) igTransformStack;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igTransformStack by handing its arkRegister to the meta system (0x15E780). */
void igTransformStack::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igTransformStack's meta object (base
   igNonRefCountedObjectStack, instance size 0x14; depends on igTransform). */
igObjectRef igTransformStack::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igTransform::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igNonRefCountedObjectStack::arkRegister,
                                     igNonRefCountedObjectStack::getStaticMeta, getClassMeta,
                                     "igTransformStack", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

/* Returns igTransformStack's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igTransformStack::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igTransform* ig_transform_instantiate_from_pool(igMemoryPool* pool) {
    igTransform::registerClass();
    return (igTransform*)func_0015D620(igTransform::_Meta, pool);
}

/* Builds a throwaway igTransform (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igTransform::instantiateVtable() {
    igTransform* object = new (0) igTransform;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igTransform by handing its arkRegister to the meta system (0x15E780). */
void igTransform::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igTransform's meta object (base igGroup,
   instance size 0x6C; depends on igVisualAttribute and igTransformSource). */
igObjectRef igTransform::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVisualAttribute::registerClass, igTransformSource::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igGroup::arkRegister, igGroup::getStaticMeta, getClassMeta,
                                     "igTransform", 0x6C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igTransform's meta object, registering the class first when it is not registered yet. */
igMetaObject* igTransform::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igTransform_k_m;
igMetaField* igTransform_k_target;
igMetaField* igTransform_k_mvm;
igMetaField* igTransform_k_transformInput;

/* Adds igTransform's own meta-fields after the inherited ones, in order: `_m` (igMatrix44f),
   `_target` (int), `_mvm` (igVisualAttribute reference), `_transformInput` (igTransformSource
   reference). */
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

/* Builds a throwaway igTimeTransform1_5 (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igTimeTransform1_5::instantiateVtable() {
    igTimeTransform1_5* object = new (0) igTimeTransform1_5;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igTimeTransform1_5 by handing its arkRegister to the meta system (0x15E780). */
void igTimeTransform1_5::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igTimeTransform1_5's meta object (base
   igTimeTransform, instance size 0x40). */
igObjectRef igTimeTransform1_5::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igTimeTransform::arkRegister,
                                     igTimeTransform::getStaticMeta, getClassMeta,
                                     "igTimeTransform1_5", 0x40, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igTimeTransform1_5's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igTimeTransform1_5::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igTimeTransform's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igTimeTransform::getStaticMeta() {
    return _Meta;
}

igMetaField* igTimeTransform1_5_k_scaleFloat;
igMetaField* igTimeTransform1_5_k_biasLong;

/* Adds igTimeTransform1_5's own meta-fields after the inherited ones, in order: `_scaleFloat`
   (float), `_biasLong` (long). */
void igTimeTransform1_5::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {ig_float_meta_field_instantiate_from_pool, (igMetaFieldFactory)igLongMetaField::instantiateFromPool};
    static const char* names[] = {"_scaleFloat", "_biasLong"};
    static igMetaField** slots[] = {&igTimeTransform1_5_k_scaleFloat, &igTimeTransform1_5_k_biasLong};
    static int offsets[] = {0x30, 0x38};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 2);
    func_001465F0(func_0015DB30(meta, first), 1.0f);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igTimeTransform when needed and returns a new instance made in the given memory pool. */
igTimeTransform* igTimeTransform::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTimeTransform*)func_0015D620(_Meta, pool);
}

/* Registers igTimeTransform by handing its arkRegister to the meta system (0x15E780). */
void igTimeTransform::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igTimeTransform's meta object (base
   igGroup, instance size 0x30, abstract). */
igObjectRef igTimeTransform::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(true, &_Meta, igGroup::arkRegister, igGroup::getStaticMeta, getClassMeta,
                                     "igTimeTransform", 0x30, NULL, NULL, arkRegisterFields, NULL,
                                     NULL);
    return list;
}

/* Returns igTimeTransform's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igTimeTransform::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igTimeTransform_k_scale;
igMetaField* igTimeTransform_k_bias;

/* Adds igTimeTransform's own meta-fields after the inherited ones, in order: `_scale` (double),
   `_bias` (double). Sets the abstract proxy, so that instantiating igTimeTransform makes a
   igTimeTransform1_5. */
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

/* Returns igShaderProcessor's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igShaderProcessor::getStaticMeta() {
    return _Meta;
}

/* Builds a throwaway igObjectPool (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igObjectPool::instantiateVtable() {
    igObjectPool* object = new (0) igObjectPool;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igObjectPool by handing its arkRegister to the meta system (0x15E780). */
void igObjectPool::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igObjectPool's meta object (base
   igObjectList, instance size 0x20). */
igObjectRef igObjectPool::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igObjectPool", 0x20, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igObjectPool's meta object, registering the class first when it is not registered yet. */
igMetaObject* igObjectPool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igObjectPool_k_freeIndex;
igMetaField* igObjectPool_k_capabilityIncrease;
igMetaField* igObjectPool_k_resetMode;

/* Adds igObjectPool's own meta-fields after the inherited ones, in order: `_freeIndex` (int),
   `_capabilityIncrease` (int), `_resetMode` (bool). */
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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E0E00);

/* Builds a throwaway igStringValue (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igStringValue::instantiateVtable() {
    igStringValue* object = new (0) igStringValue;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igStringValue by handing its arkRegister to the meta system (0x15E780). */
void igStringValue::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igStringValue's meta object (base
   igPropertyValue, instance size 0xC). */
igObjectRef igStringValue::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igPropertyValue::arkRegister,
                                     igPropertyValue::getStaticMeta, getClassMeta, "igStringValue",
                                     0xC, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igStringValue's meta object, registering the class first when it is not registered yet. */
igMetaObject* igStringValue::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igPropertyValue's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igPropertyValue::getStaticMeta() {
    return _Meta;
}

igMetaField* igStringValue_k_value;

/* Adds igStringValue's own meta-fields after the inherited ones, in order: `_value` (string). */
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

/* Builds a throwaway igStringKey (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igStringKey::instantiateVtable() {
    igStringKey* object = new (0) igStringKey;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igStringKey by handing its arkRegister to the meta system (0x15E780). */
void igStringKey::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igStringKey's meta object (base
   igPropertyKey, instance size 0xC). */
igObjectRef igStringKey::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igPropertyKey::arkRegister,
                                     igPropertyKey::getStaticMeta, getClassMeta, "igStringKey",
                                     0xC, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igStringKey's meta object, registering the class first when it is not registered yet. */
igMetaObject* igStringKey::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igPropertyKey's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igPropertyKey::getStaticMeta() {
    return _Meta;
}

igMetaField* igStringKey_k_value;

/* Adds igStringKey's own meta-fields after the inherited ones, in order: `_value` (string). */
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

/* Builds a throwaway igSorter (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igSorter::instantiateVtable() {
    igSorter* object = new (0) igSorter;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igSorter by handing its arkRegister to the meta system (0x15E780). */
void igSorter::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igSorter's meta object (base igObject,
   instance size 0x84; depends on igDisplayListAttr and igRenderPackagePool and
   igNonRefCountedAttrList and igRenderPackageList and igIntList and igDepthWriteStateAttr and
   igCullFaceAttr and igRenderPackage and igGeometry). */
igObjectRef igSorter::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igDisplayListAttr::registerClass, igRenderPackagePool::registerClass, igNonRefCountedAttrList::registerClass, igRenderPackageList::registerClass, igIntList::registerClass, igDepthWriteStateAttr::registerClass, igCullFaceAttr::registerClass, igRenderPackage::registerClass, igGeometry::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igSorter", 0x84, instantiateVtable, NULL, arkRegisterFields,
                                     NULL, dependencies);
    return list;
}

/* Returns igSorter's meta object, registering the class first when it is not registered yet. */
igMetaObject* igSorter::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

/* Adds igSorter's own meta-fields after the inherited ones, in order: `_dlist` (igDisplayListAttr
   reference), `_mode` (int), `_renderPackagePool` (igRenderPackagePool reference), `_tmpAttrs`
   (igNonRefCountedAttrList reference), `_transpPackages` (igRenderPackageList reference),
   `_opaquePackages` (igRenderPackageList reference), `_firstPackages` (igRenderPackageList
   reference), `_lightAttrs` (igDisplayListAttr reference), `_firstAttrs` (igDisplayListAttr
   reference), `_transpAttrs` (igDisplayListAttr reference), `_opaqueAttrs` (igDisplayListAttr
   reference), `_firstPackageIndices` (igIntList reference), `_transpPackageIndices` (igIntList
   reference), `_opaquePackageIndices` (igIntList reference), `_depthWriteDisable`
   (igDepthWriteStateAttr reference), `_cullFaceFront` (igCullFaceAttr reference), `_cullFaceBack`
   (igCullFaceAttr reference), `_transparencyDrawMode` (int), `_emptyRenderPackage`
   (igRenderPackage reference), `_emptyRenderPackageList` (igRenderPackageList reference),
   `_emptyRenderPackageIndices` (igIntList reference), `_lastEmptyRenderPackageAttrs`
   (igDisplayListAttr reference), `_firstEmptyRenderPackageAttrs` (igDisplayListAttr reference),
   `_emptyGeometry` (igGeometry reference), `_curList` (igIntList reference), `_prevList`
   (igIntList reference), `_isCompoundPackageOpen` (bool), `_isCompoundPackageTransparent` (bool),
   `_isCompoundPackageFirst` (bool), `_compoundPackage` (igRenderPackage reference),
   `_compoundPackageNestCount` (int), `_cachedPackage` (igRenderPackage reference),
   `_outputCreated` (bool), `_useZSort` (bool), `_forceNoSeparate` (bool), `_printOutputState`
   (bool). */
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

/* Builds a throwaway igRenderPackageList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igRenderPackageList::instantiateVtable() {
    igRenderPackageList* object = new (0) igRenderPackageList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igRenderPackageList by handing its arkRegister to the meta system (0x15E780). */
void igRenderPackageList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igRenderPackageList's meta object (base
   igNonRefCountedObjectList, instance size 0x14; depends on igRenderPackage). */
igObjectRef igRenderPackageList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igRenderPackage::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igNonRefCountedObjectList::arkRegister,
                                     igNonRefCountedObjectList::getStaticMeta, getClassMeta,
                                     "igRenderPackageList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}

/* Returns igRenderPackageList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igRenderPackageList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igRenderPackagePool (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igRenderPackagePool::instantiateVtable() {
    igRenderPackagePool* object = new (0) igRenderPackagePool;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igRenderPackagePool by handing its arkRegister to the meta system (0x15E780). */
void igRenderPackagePool::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igRenderPackagePool's meta object (base
   igObjectPool, instance size 0x20; depends on igRenderPackage). */
igObjectRef igRenderPackagePool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igRenderPackage::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igObjectPool::arkRegister,
                                     igObjectPool::getStaticMeta, getClassMeta,
                                     "igRenderPackagePool", 0x20, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}

/* Returns igRenderPackagePool's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igRenderPackagePool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igObjectPool's meta object as it is, without registering (for subclasses' arkRegister). */
igMetaObject* igObjectPool::getStaticMeta() {
    return _Meta;
}

/* Registers igRenderPackage when needed and returns a new instance made in the given memory pool. */
igRenderPackage* igRenderPackage::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igRenderPackage*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igRenderPackage (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igRenderPackage::instantiateVtable() {
    igRenderPackage* object = new (0) igRenderPackage;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igRenderPackage by handing its arkRegister to the meta system (0x15E780). */
void igRenderPackage::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igRenderPackage's meta object (base
   igObject, instance size 0x20; depends on igNonRefCountedAttrList and igRenderPackageList). */
igObjectRef igRenderPackage::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igNonRefCountedAttrList::registerClass, igRenderPackageList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igRenderPackage", 0x20, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igRenderPackage's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igRenderPackage::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igRenderPackage_k_stateAttrs;
igMetaField* igRenderPackage_k_cachedStateAttrs;
igMetaField* igRenderPackage_k_geomAttrs;
igMetaField* igRenderPackage_k_sortingCache;
igMetaField* igRenderPackage_k_distance;
igMetaField* igRenderPackage_k_theMass;

/* Adds igRenderPackage's own meta-fields after the inherited ones, in order: `_stateAttrs`
   (igNonRefCountedAttrList reference), `_cachedStateAttrs` (igNonRefCountedAttrList reference),
   `_geomAttrs` (igNonRefCountedAttrList reference), `_sortingCache` (raw pointer), `_distance`
   (float), `_theMass` (igRenderPackageList reference). */
void igRenderPackage::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011D500, ig_float_meta_field_instantiate_from_pool, func_0011EDB0};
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

/* Builds a throwaway igSkinList (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igSkinList::instantiateVtable() {
    igSkinList* object = new (0) igSkinList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igSkinList by handing its arkRegister to the meta system (0x15E780). */
void igSkinList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igSkinList's meta object (base
   igObjectList, instance size 0x14; depends on igSkin). */
igObjectRef igSkinList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igSkin::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igSkinList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

/* Returns igSkinList's meta object, registering the class first when it is not registered yet. */
igMetaObject* igSkinList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igSkin when needed and returns a new instance made in the given memory pool. */
igSkin* igSkin::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igSkin*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igSkin (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igSkin::instantiateVtable() {
    igSkin* object = new (0) igSkin;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igSkin by handing its arkRegister to the meta system (0x15E780). */
void igSkin::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igSkin's meta object (base igNamedObject,
   instance size 0x14; depends on igNode and igAABox). */
igObjectRef igSkin::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igNode::registerClass, igAABox::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta, "igSkin", 0x14,
                                     instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

/* Returns igSkin's meta object, registering the class first when it is not registered yet. */
igMetaObject* igSkin::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igSkin_k_skinnedGraph;
igMetaField* igSkin_k_bound;

/* Adds igSkin's own meta-fields after the inherited ones, in order: `_skinnedGraph` (igNode
   reference), `_bound` (igAABox reference). */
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

/* Builds a throwaway igSkeletonList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igSkeletonList::instantiateVtable() {
    igSkeletonList* object = new (0) igSkeletonList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igSkeletonList by handing its arkRegister to the meta system (0x15E780). */
void igSkeletonList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igSkeletonList's meta object (base
   igObjectList, instance size 0x14; depends on igSkeleton). */
igObjectRef igSkeletonList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igSkeleton::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igSkeletonList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

/* Returns igSkeletonList's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igSkeletonList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igSkeleton (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igSkeleton::instantiateVtable() {
    igSkeleton* object = new (0) igSkeleton;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igSkeleton by handing its arkRegister to the meta system (0x15E780). */
void igSkeleton::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igSkeleton's meta object (base
   igAnimationHierarchy, instance size 0x1C; depends on igSkeletonBoneInfoList). */
igObjectRef igSkeleton::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igSkeletonBoneInfoList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igAnimationHierarchy::arkRegister,
                                     igAnimationHierarchy::getStaticMeta, getClassMeta,
                                     "igSkeleton", 0x1C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igSkeleton's meta object, registering the class first when it is not registered yet. */
igMetaObject* igSkeleton::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igAnimationHierarchy's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igAnimationHierarchy::getStaticMeta() {
    return _Meta;
}

igMetaField* igSkeleton_k_boneInfoList;
igMetaField* igSkeleton_k_invJointArray;
igMetaField* igSkeleton_k_jointCount;

/* Adds igSkeleton's own meta-fields after the inherited ones, in order: `_boneInfoList`
   (igSkeletonBoneInfoList reference), `_invJointArray` (memory reference), `_jointCount` (int). */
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

/* Builds a throwaway igSkeletonBoneInfoList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igSkeletonBoneInfoList::instantiateVtable() {
    igSkeletonBoneInfoList* object = new (0) igSkeletonBoneInfoList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igSkeletonBoneInfoList by handing its arkRegister to the meta system (0x15E780). */
void igSkeletonBoneInfoList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igSkeletonBoneInfoList's meta object
   (base igObjectList, instance size 0x14; depends on igSkeletonBoneInfo). */
igObjectRef igSkeletonBoneInfoList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igSkeletonBoneInfo::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igSkeletonBoneInfoList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}

/* Returns igSkeletonBoneInfoList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igSkeletonBoneInfoList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igSkeletonBoneInfo (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igSkeletonBoneInfo::instantiateVtable() {
    igSkeletonBoneInfo* object = new (0) igSkeletonBoneInfo;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igSkeletonBoneInfo by handing its arkRegister to the meta system (0x15E780). */
void igSkeletonBoneInfo::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igSkeletonBoneInfo's meta object (base
   igNamedObject, instance size 0x18). */
igObjectRef igSkeletonBoneInfo::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta,
                                     "igSkeletonBoneInfo", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igSkeletonBoneInfo's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igSkeletonBoneInfo::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igSkeletonBoneInfo_k_parentIdx;
igMetaField* igSkeletonBoneInfo_k_bmIdx;
igMetaField* igSkeletonBoneInfo_k_flags;

/* Adds igSkeletonBoneInfo's own meta-fields after the inherited ones, in order: `_parentIdx`
   (int), `_bmIdx` (int), `_flags` (int). */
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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", __dt__10igUserInfoFv);

/* Returns igUserInfo's meta object as it is, without registering (for subclasses' arkRegister). */
igMetaObject* igUserInfo::getStaticMeta() {
    return _Meta;
}

/* Builds a throwaway igSimpleShader (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igSimpleShader::instantiateVtable() {
    igSimpleShader* object = new (0) igSimpleShader;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igSimpleShader by handing its arkRegister to the meta system (0x15E780). */
void igSimpleShader::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igSimpleShader's meta object (base
   igShader2, instance size 0x34; depends on igShaderData and igShaderProcessor and igBitMask and
   igDataPumpManager). */
igObjectRef igSimpleShader::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igShaderData::registerClass, igShaderProcessor::registerClass, igBitMask::registerClass, igDataPumpManager::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igShader2::arkRegister,
                                     igShader2::getStaticMeta, getClassMeta, "igSimpleShader",
                                     0x34, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

/* Returns igSimpleShader's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igSimpleShader::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igShader2's meta object as it is, without registering (for subclasses' arkRegister). */
igMetaObject* igShader2::getStaticMeta() {
    return _Meta;
}

igMetaField* igSimpleShader_k_shaderData;
igMetaField* igSimpleShader_k_processor;
igMetaField* igSimpleShader_k_passMask;
igMetaField* igSimpleShader_k_dataPumpManager;

/* Adds igSimpleShader's own meta-fields after the inherited ones, in order: `_shaderData`
   (igShaderData reference), `_processor` (igShaderProcessor reference), `_passMask` (igBitMask
   reference), `_dataPumpManager` (igDataPumpManager reference). */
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

/* Registers igShaderProcessor when needed and returns a new instance made in the given memory
   pool. */
igShaderProcessor* igShaderProcessor::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igShaderProcessor*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igShaderProcessor (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igShaderProcessor::instantiateVtable() {
    igShaderProcessor* object = new (0) igShaderProcessor;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igShaderProcessor by handing its arkRegister to the meta system (0x15E780). */
void igShaderProcessor::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igShaderProcessor's meta object (base
   igObject, instance size 0x8). */
igObjectRef igShaderProcessor::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igShaderProcessor", 0x8, instantiateVtable, NULL, NULL, NULL,
                                     NULL);
    return list;
}

/* Returns igShaderProcessor's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igShaderProcessor::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igShaderInfo when needed and returns a new instance made in the given memory pool. */
igShaderInfo* igShaderInfo::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igShaderInfo*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igShaderInfo (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igShaderInfo::instantiateVtable() {
    igShaderInfo* object = new (0) igShaderInfo;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igShaderInfo by handing its arkRegister to the meta system (0x15E780). */
void igShaderInfo::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igShaderInfo's meta object (base igInfo,
   instance size 0x18; depends on igShaderFactoryList). */
igObjectRef igShaderInfo::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igShaderFactoryList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igInfo::arkRegister, igInfo::getStaticMeta,
                                     getClassMeta, "igShaderInfo", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, func_001E48D0, dependencies);
    return list;
}

/* Returns igShaderInfo's meta object, registering the class first when it is not registered yet. */
igMetaObject* igShaderInfo::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igShaderInfo_k_factoryList;

/* Adds igShaderInfo's own meta-fields after the inherited ones, in order: `_factoryList`
   (igShaderFactoryList reference). */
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

void func_001E48D0() {
    func_00226F10();
}

void func_001E48E0() {
    func_00226FE0();
}

/* Builds a throwaway igShaderFactoryList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igShaderFactoryList::instantiateVtable() {
    igShaderFactoryList* object = new (0) igShaderFactoryList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igShaderFactoryList by handing its arkRegister to the meta system (0x15E780). */
void igShaderFactoryList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igShaderFactoryList's meta object (base
   igObjectList, instance size 0x14; depends on igShaderFactory). */
igObjectRef igShaderFactoryList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igShaderFactory::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igShaderFactoryList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}

/* Returns igShaderFactoryList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igShaderFactoryList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

/* Builds a throwaway igShaderFactory (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igShaderFactory::instantiateVtable() {
    igShaderFactory* object = new (0) igShaderFactory;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igShaderFactory by handing its arkRegister to the meta system (0x15E780). */
void igShaderFactory::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igShaderFactory's meta object (base
   igNamedObject, instance size 0x18; depends on igNamedObjectList). */
igObjectRef igShaderFactory::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igNamedObjectList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta, "igShaderFactory",
                                     0x18, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

/* Returns igShaderFactory's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igShaderFactory::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igShaderFactory_k_attrNames;
igMetaField* igShaderFactory_k_attrTypes;
igMetaField* igShaderFactory_k_fileCachingMode;

/* Adds igShaderFactory's own meta-fields after the inherited ones, in order: `_attrNames`
   (igNamedObjectList reference), `_attrTypes` (igNamedObjectList reference), `_fileCachingMode`
   (enum). */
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

/* Registers igShaderData when needed and returns a new instance made in the given memory pool. */
igShaderData* igShaderData::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igShaderData*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igShaderData (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igShaderData::instantiateVtable() {
    igShaderData* object = new (0) igShaderData;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igShaderData by handing its arkRegister to the meta system (0x15E780). */
void igShaderData::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igShaderData's meta object (base
   igObject, instance size 0x18; depends on igAttrListList and igDataPumpInfo and igNodeListList). */
igObjectRef igShaderData::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAttrListList::registerClass, igDataPumpInfo::registerClass, igNodeListList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igShaderData", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igShaderData's meta object, registering the class first when it is not registered yet. */
igMetaObject* igShaderData::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igShaderData_k_attrPushLists;
igMetaField* igShaderData_k_attrPopLists;
igMetaField* igShaderData_k_dataPumps;
igMetaField* igShaderData_k_childLists;

/* Adds igShaderData's own meta-fields after the inherited ones, in order: `_attrPushLists`
   (igAttrListList reference), `_attrPopLists` (igAttrListList reference), `_dataPumps`
   (igDataPumpInfo reference), `_childLists` (igNodeListList reference). */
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

/* Registers igShader2 by handing its arkRegister to the meta system (0x15E780). */
void igShader2::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igShader2's meta object (base igGroup,
   instance size 0x24, abstract). */
igObjectRef igShader2::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(true, &_Meta, igGroup::arkRegister, igGroup::getStaticMeta, getClassMeta,
                                     "igShader2", 0x24, NULL, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igShader2's meta object, registering the class first when it is not registered yet. */
igMetaObject* igShader2::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igShader2_k_isTransparent;
igMetaField* igShader2_k_configured;
igMetaField* igShader2_k_useRenderPackage;

/* Adds igShader2's own meta-fields after the inherited ones, in order: `_isTransparent` (bool),
   `_configured` (bool), `_useRenderPackage` (bool). */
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

/* Builds a throwaway igShader (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igShader::instantiateVtable() {
    igShader* object = new (0) igShader;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igShader by handing its arkRegister to the meta system (0x15E780). */
void igShader::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igShader's meta object (base igGroup,
   instance size 0x3C; depends on igAttrListList and igMatrix44fList and igModelViewMatrixAttrList
   and igBitMask). */
igObjectRef igShader::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAttrListList::registerClass, igMatrix44fList::registerClass, igModelViewMatrixAttrList::registerClass, igBitMask::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igGroup::arkRegister, igGroup::getStaticMeta, getClassMeta,
                                     "igShader", 0x3C, instantiateVtable, NULL, arkRegisterFields,
                                     NULL, dependencies);
    return list;
}

/* Returns igShader's meta object, registering the class first when it is not registered yet. */
igMetaObject* igShader::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igShader_k_attrLists;
igMetaField* igShader_k_defaultPass;
igMetaField* igShader_k_passInherit;
igMetaField* igShader_k_transformList;
igMetaField* igShader_k_mvmList;
igMetaField* igShader_k_passMask;
igMetaField* igShader_k_childMode;

/* Adds igShader's own meta-fields after the inherited ones, in order: `_attrLists`
   (igAttrListList reference), `_defaultPass` (int), `_passInherit` (bool), `_transformList`
   (igMatrix44fList reference), `_mvmList` (igModelViewMatrixAttrList reference), `_passMask`
   (igBitMask reference), `_childMode` (enum). */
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

/* Builds a throwaway igBlendMatricesAttrPool (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igBlendMatricesAttrPool::instantiateVtable() {
    igBlendMatricesAttrPool* object = new (0) igBlendMatricesAttrPool;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igBlendMatricesAttrPool by handing its arkRegister to the meta system (0x15E780). */
void igBlendMatricesAttrPool::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igBlendMatricesAttrPool's meta object
   (base igObjectPool, instance size 0x20; depends on igBlendMatricesAttr). */
igObjectRef igBlendMatricesAttrPool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igBlendMatricesAttr::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igObjectPool::arkRegister,
                                     igObjectPool::getStaticMeta, getClassMeta,
                                     "igBlendMatricesAttrPool", 0x20, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}

/* Returns igBlendMatricesAttrPool's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igBlendMatricesAttrPool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igTextureMatrixAttrPool (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igTextureMatrixAttrPool::instantiateVtable() {
    igTextureMatrixAttrPool* object = new (0) igTextureMatrixAttrPool;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igTextureMatrixAttrPool by handing its arkRegister to the meta system (0x15E780). */
void igTextureMatrixAttrPool::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igTextureMatrixAttrPool's meta object
   (base igObjectPool, instance size 0x20; depends on igTextureMatrixAttr). */
igObjectRef igTextureMatrixAttrPool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igTextureMatrixAttr::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igObjectPool::arkRegister,
                                     igObjectPool::getStaticMeta, getClassMeta,
                                     "igTextureMatrixAttrPool", 0x20, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}

/* Returns igTextureMatrixAttrPool's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igTextureMatrixAttrPool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igMatrixObjectPool (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igMatrixObjectPool::instantiateVtable() {
    igMatrixObjectPool* object = new (0) igMatrixObjectPool;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igMatrixObjectPool by handing its arkRegister to the meta system (0x15E780). */
void igMatrixObjectPool::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igMatrixObjectPool's meta object (base
   igObjectPool, instance size 0x20; depends on igMatrixObject). */
igObjectRef igMatrixObjectPool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMatrixObject::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igObjectPool::arkRegister,
                                     igObjectPool::getStaticMeta, getClassMeta,
                                     "igMatrixObjectPool", 0x20, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}

/* Returns igMatrixObjectPool's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igMatrixObjectPool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igVertexBlendMatrixListAttrPool (no pool), reads its vtable pointer at the
   core's vtable-pointer offset, deletes the object and returns the vtable. */
void* igVertexBlendMatrixListAttrPool::instantiateVtable() {
    igVertexBlendMatrixListAttrPool* object = new (0) igVertexBlendMatrixListAttrPool;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igVertexBlendMatrixListAttrPool by handing its arkRegister to the meta system
   (0x15E780). */
void igVertexBlendMatrixListAttrPool::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igVertexBlendMatrixListAttrPool's meta
   object (base igObjectPool, instance size 0x20; depends on igVertexBlendMatrixListAttr). */
igObjectRef igVertexBlendMatrixListAttrPool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVertexBlendMatrixListAttr::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igObjectPool::arkRegister,
                                     igObjectPool::getStaticMeta, getClassMeta,
                                     "igVertexBlendMatrixListAttrPool", 0x20, instantiateVtable,
                                     NULL, NULL, NULL, dependencies);
    return list;
}

/* Returns igVertexBlendMatrixListAttrPool's meta object, registering the class first when it is
   not registered yet. */
igMetaObject* igVertexBlendMatrixListAttrPool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igVertexBlendMatrixAttrPool (no pool), reads its vtable pointer at the
   core's vtable-pointer offset, deletes the object and returns the vtable. */
void* igVertexBlendMatrixAttrPool::instantiateVtable() {
    igVertexBlendMatrixAttrPool* object = new (0) igVertexBlendMatrixAttrPool;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igVertexBlendMatrixAttrPool by handing its arkRegister to the meta system (0x15E780). */
void igVertexBlendMatrixAttrPool::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igVertexBlendMatrixAttrPool's meta object
   (base igObjectPool, instance size 0x20; depends on igVertexBlendMatrixAttr). */
igObjectRef igVertexBlendMatrixAttrPool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVertexBlendMatrixAttr::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igObjectPool::arkRegister,
                                     igObjectPool::getStaticMeta, getClassMeta,
                                     "igVertexBlendMatrixAttrPool", 0x20, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}

/* Returns igVertexBlendMatrixAttrPool's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igVertexBlendMatrixAttrPool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igProjectionMatrixAttrPool (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igProjectionMatrixAttrPool::instantiateVtable() {
    igProjectionMatrixAttrPool* object = new (0) igProjectionMatrixAttrPool;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igProjectionMatrixAttrPool by handing its arkRegister to the meta system (0x15E780). */
void igProjectionMatrixAttrPool::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igProjectionMatrixAttrPool's meta object
   (base igObjectPool, instance size 0x20; depends on igProjectionMatrixAttr). */
igObjectRef igProjectionMatrixAttrPool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igProjectionMatrixAttr::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igObjectPool::arkRegister,
                                     igObjectPool::getStaticMeta, getClassMeta,
                                     "igProjectionMatrixAttrPool", 0x20, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}

/* Returns igProjectionMatrixAttrPool's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igProjectionMatrixAttrPool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igTimeAttrPool (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igTimeAttrPool::instantiateVtable() {
    igTimeAttrPool* object = new (0) igTimeAttrPool;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igTimeAttrPool by handing its arkRegister to the meta system (0x15E780). */
void igTimeAttrPool::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igTimeAttrPool's meta object (base
   igObjectPool, instance size 0x20; depends on igTimeAttr). */
igObjectRef igTimeAttrPool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igTimeAttr::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igObjectPool::arkRegister,
                                     igObjectPool::getStaticMeta, getClassMeta, "igTimeAttrPool",
                                     0x20, instantiateVtable, NULL, NULL, NULL, dependencies);
    return list;
}

/* Returns igTimeAttrPool's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igTimeAttrPool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igModelViewMatrixAttrPool (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igModelViewMatrixAttrPool::instantiateVtable() {
    igModelViewMatrixAttrPool* object = new (0) igModelViewMatrixAttrPool;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igModelViewMatrixAttrPool by handing its arkRegister to the meta system (0x15E780). */
void igModelViewMatrixAttrPool::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igModelViewMatrixAttrPool's meta object
   (base igObjectPool, instance size 0x20; depends on igModelViewMatrixAttr). */
igObjectRef igModelViewMatrixAttrPool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igModelViewMatrixAttr::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igObjectPool::arkRegister,
                                     igObjectPool::getStaticMeta, getClassMeta,
                                     "igModelViewMatrixAttrPool", 0x20, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}

/* Returns igModelViewMatrixAttrPool's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igModelViewMatrixAttrPool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igLightStateAttrPool (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igLightStateAttrPool::instantiateVtable() {
    igLightStateAttrPool* object = new (0) igLightStateAttrPool;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igLightStateAttrPool by handing its arkRegister to the meta system (0x15E780). */
void igLightStateAttrPool::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igLightStateAttrPool's meta object (base
   igObjectPool, instance size 0x20; depends on igLightStateAttr). */
igObjectRef igLightStateAttrPool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igLightStateAttr::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igObjectPool::arkRegister,
                                     igObjectPool::getStaticMeta, getClassMeta,
                                     "igLightStateAttrPool", 0x20, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}

/* Returns igLightStateAttrPool's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igLightStateAttrPool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igTraversalFunctionList when needed and returns a new instance made in the given
   memory pool. */
igTraversalFunctionList* igTraversalFunctionList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTraversalFunctionList*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igTraversalFunctionList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igTraversalFunctionList::instantiateVtable() {
    igTraversalFunctionList* object = new (0) igTraversalFunctionList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igTraversalFunctionList by handing its arkRegister to the meta system (0x15E780). */
void igTraversalFunctionList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igTraversalFunctionList's meta object
   (base igDataList, instance size 0x14). */
igObjectRef igTraversalFunctionList::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igDataList::arkRegister,
                                     igDataList::getStaticMeta, getClassMeta,
                                     "igTraversalFunctionList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, NULL);
    return list;
}

/* Returns igTraversalFunctionList's meta object, registering the class first when it is not
   registered yet. */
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

/* igGroup's constructor: runs igObject's, then sets the vtables of igNamedObject, igNode and
   igGroup in turn, clearing the name (0x08), _bound, _parentList and _childList. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", __ct__7igGroupFv);

/* Builds a throwaway igSceneInfo (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igSceneInfo::instantiateVtable() {
    igSceneInfo* object = new (0) igSceneInfo;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igSceneInfo by handing its arkRegister to the meta system (0x15E780). */
void igSceneInfo::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igSceneInfo's meta object (base igInfo,
   instance size 0x40; depends on igNode and igTextureList and igGraphPathList and igNodeList). */
igObjectRef igSceneInfo::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igNode::registerClass, igTextureList::registerClass, igGraphPathList::registerClass, igNodeList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igInfo::arkRegister, igInfo::getStaticMeta, getClassMeta,
                                     "igSceneInfo", 0x40, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

/* Returns igSceneInfo's meta object, registering the class first when it is not registered yet. */
igMetaObject* igSceneInfo::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igSceneInfo_k_sceneGraph;
igMetaField* igSceneInfo_k_textures;
igMetaField* igSceneInfo_k_cameras;
igMetaField* igSceneInfo_k_animationBegin;
igMetaField* igSceneInfo_k_animationEnd;
igMetaField* igSceneInfo_k_upVector;
igMetaField* igSceneInfo_k_sceneGraphList;

/* Adds igSceneInfo's own meta-fields after the inherited ones, in order: `_sceneGraph` (igNode
   reference), `_textures` (igTextureList reference), `_cameras` (igGraphPathList reference),
   `_animationBegin` (long), `_animationEnd` (long), `_upVector` (igVec3f), `_sceneGraphList`
   (igNodeList reference). */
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

/* Registers igPropertyValue by handing its arkRegister to the meta system (0x15E780). */
void igPropertyValue::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igPropertyValue's meta object (base
   igObject, instance size 0x8, abstract). */
igObjectRef igPropertyValue::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igPropertyValue", 0x8, NULL, NULL, NULL, NULL, NULL);
    return list;
}

/* Returns igPropertyValue's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igPropertyValue::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igPropertyKey by handing its arkRegister to the meta system (0x15E780). */
void igPropertyKey::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igPropertyKey's meta object (base
   igObject, instance size 0x8, abstract). */
igObjectRef igPropertyKey::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igPropertyKey", 0x8, NULL, NULL, NULL, NULL, NULL);
    return list;
}

/* Returns igPropertyKey's meta object, registering the class first when it is not registered yet. */
igMetaObject* igPropertyKey::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igPropertyList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igPropertyList::instantiateVtable() {
    igPropertyList* object = new (0) igPropertyList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igPropertyList by handing its arkRegister to the meta system (0x15E780). */
void igPropertyList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igPropertyList's meta object (base
   igObjectList, instance size 0x14; depends on igProperty). */
igObjectRef igPropertyList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igProperty::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igPropertyList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

/* Returns igPropertyList's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igPropertyList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igProperty when needed and returns a new instance made in the given memory pool. */
igProperty* igProperty::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igProperty*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igProperty (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igProperty::instantiateVtable() {
    igProperty* object = new (0) igProperty;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igProperty by handing its arkRegister to the meta system (0x15E780). */
void igProperty::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igProperty's meta object (base igObject,
   instance size 0x10; depends on igPropertyKey and igPropertyValue). */
igObjectRef igProperty::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igPropertyKey::registerClass, igPropertyValue::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igProperty", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igProperty's meta object, registering the class first when it is not registered yet. */
igMetaObject* igProperty::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igProperty_k_key;
igMetaField* igProperty_k_value;

/* Adds igProperty's own meta-fields after the inherited ones, in order: `_key` (igPropertyKey
   reference), `_value` (igPropertyValue reference). */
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

/* Builds a throwaway igPlanarShadowShader (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igPlanarShadowShader::instantiateVtable() {
    igPlanarShadowShader* object = new (0) igPlanarShadowShader;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igPlanarShadowShader by handing its arkRegister to the meta system (0x15E780). */
void igPlanarShadowShader::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igPlanarShadowShader's meta object (base
   igAttrSet, instance size 0x70; depends on igLightList and igModelViewMatrixAttrList and
   igGeometryList and igAttrList and igVolume and igColorAttr and igStencilStateAttr). */
igObjectRef igPlanarShadowShader::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igLightList::registerClass, igModelViewMatrixAttrList::registerClass, igGeometryList::registerClass, igAttrList::registerClass, igVolume::registerClass, igColorAttr::registerClass, igStencilStateAttr::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igAttrSet::arkRegister,
                                     igAttrSet::getStaticMeta, getClassMeta,
                                     "igPlanarShadowShader", 0x70, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igPlanarShadowShader's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igPlanarShadowShader::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igAttrSet's meta object as it is, without registering (for subclasses' arkRegister). */
igMetaObject* igAttrSet::getStaticMeta() {
    return _Meta;
}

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

/* Adds igPlanarShadowShader's own meta-fields after the inherited ones, in order: `_lights`
   (igLightList reference), `_mvmList` (igModelViewMatrixAttrList reference), `_shadowPlane`
   (igVec4f), `_shadowColor` (igVec4f), `_shadowUseBlend` (bool), `_shadowUseStencil` (bool),
   `_mats` (igModelViewMatrixAttrList reference), `_geoms` (igGeometryList reference),
   `_blendmats` (igAttrList reference), `_savedBounds` (igVolume reference), `_unused` (igVolume
   reference), `_shadowColorAttr` (igColorAttr reference), `_stencilState` (igStencilStateAttr
   reference). */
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

/* Registers igOverrideAttrSet when needed and returns a new instance made in the given memory
   pool. */
igOverrideAttrSet* igOverrideAttrSet::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igOverrideAttrSet*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igOverrideAttrSet (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igOverrideAttrSet::instantiateVtable() {
    igOverrideAttrSet* object = new (0) igOverrideAttrSet;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igOverrideAttrSet by handing its arkRegister to the meta system (0x15E780). */
void igOverrideAttrSet::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igOverrideAttrSet's meta object (base
   igAttrSet, instance size 0x28). */
igObjectRef igOverrideAttrSet::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igAttrSet::arkRegister,
                                     igAttrSet::getStaticMeta, getClassMeta, "igOverrideAttrSet",
                                     0x28, instantiateVtable, NULL, NULL, NULL, NULL);
    return list;
}

/* Returns igOverrideAttrSet's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igOverrideAttrSet::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igNonRefCountedNodeList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igNonRefCountedNodeList::instantiateVtable() {
    igNonRefCountedNodeList* object = new (0) igNonRefCountedNodeList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igNonRefCountedNodeList by handing its arkRegister to the meta system (0x15E780). */
void igNonRefCountedNodeList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igNonRefCountedNodeList's meta object
   (base igNonRefCountedObjectList, instance size 0x14; depends on igNode). */
igObjectRef igNonRefCountedNodeList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igNode::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igNonRefCountedObjectList::arkRegister,
                                     igNonRefCountedObjectList::getStaticMeta, getClassMeta,
                                     "igNonRefCountedNodeList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}

/* Returns igNonRefCountedNodeList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igNonRefCountedNodeList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igNodeListList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igNodeListList::instantiateVtable() {
    igNodeListList* object = new (0) igNodeListList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igNodeListList by handing its arkRegister to the meta system (0x15E780). */
void igNodeListList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igNodeListList's meta object (base
   igObjectList, instance size 0x14; depends on igNodeList). */
igObjectRef igNodeListList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igNodeList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igNodeListList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

/* Returns igNodeListList's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igNodeListList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igNodeList* ig_node_list_instantiate_from_pool(igMemoryPool* pool) {
    igNodeList::registerClass();
    return (igNodeList*)func_0015D620(igNodeList::_Meta, pool);
}

/* Builds a throwaway igNodeList (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igNodeList::instantiateVtable() {
    igNodeList* object = new (0) igNodeList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igNodeList by handing its arkRegister to the meta system (0x15E780). */
void igNodeList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igNodeList's meta object (base
   igObjectList, instance size 0x14; depends on igNode). */
igObjectRef igNodeList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igNode::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igNodeList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

/* Returns igNodeList's meta object, registering the class first when it is not registered yet. */
igMetaObject* igNodeList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igNode (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igNode::instantiateVtable() {
    igNode* object = new (0) igNode;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igNode by handing its arkRegister to the meta system (0x15E780). */
void igNode::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igNode's meta object (base igNamedObject,
   instance size 0x1C; depends on igVolume and igNonRefCountedNodeList). */
igObjectRef igNode::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVolume::registerClass, igNonRefCountedNodeList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta, "igNode", 0x1C,
                                     instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

/* Returns igNode's meta object, registering the class first when it is not registered yet. */
igMetaObject* igNode::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igNode_k_bound;
igMetaField* igNode_k_parentList;
igMetaField* igNode_k_flags;
igMetaField* igNode_k_handle;

/* Adds igNode's own meta-fields after the inherited ones, in order: `_bound` (igVolume
   reference), `_parentList` (igNonRefCountedNodeList reference), `_flags` (int), `_handle` (int). */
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

/* Builds a throwaway igMultiTextureShader (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igMultiTextureShader::instantiateVtable() {
    igMultiTextureShader* object = new (0) igMultiTextureShader;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igMultiTextureShader by handing its arkRegister to the meta system (0x15E780). */
void igMultiTextureShader::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igMultiTextureShader's meta object (base
   igShader, instance size 0x48; depends on igAttrListList). */
igObjectRef igMultiTextureShader::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAttrListList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igShader::arkRegister, igShader::getStaticMeta,
                                     getClassMeta, "igMultiTextureShader", 0x48, instantiateVtable,
                                     NULL, arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igMultiTextureShader's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igMultiTextureShader::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igShader's meta object as it is, without registering (for subclasses' arkRegister). */
igMetaObject* igShader::getStaticMeta() {
    return _Meta;
}

igMetaField* igMultiTextureShader_k_numTextureStages;
igMetaField* igMultiTextureShader_k_numTotalPasses;
igMetaField* igMultiTextureShader_k_isOptimized;
igMetaField* igMultiTextureShader_k_platformAttrLists;

/* Adds igMultiTextureShader's own meta-fields after the inherited ones, in order:
   `_numTextureStages` (unsigned short), `_numTotalPasses` (unsigned short), `_isOptimized`
   (bool), `_platformAttrLists` (igAttrListList reference). */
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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001E9530);

/* igGeometry's destructor: drops the counted _renderList (0x28) and the igAttrSet part's
   _attributes, runs igGroup's destructor and frees the object when asked. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", __dt__10igGeometryFv);

/* igGeometry's getStaticMeta written out of line: returns its meta object as it is (an
   arkRegister passes it to 0x15E830 as the parent's meta getter). */
igMetaObject* ig_geometry_get_static_meta() {
    return igGeometry::_Meta;
}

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

/* Builds a throwaway igMorphSequence (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igMorphSequence::instantiateVtable() {
    igMorphSequence* object = new (0) igMorphSequence;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igMorphSequence by handing its arkRegister to the meta system (0x15E780). */
void igMorphSequence::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igMorphSequence's meta object (base
   igObject, instance size 0x40; depends on igMorphSequenceDataList and igUnsignedIntList). */
igObjectRef igMorphSequence::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMorphSequenceDataList::registerClass, igUnsignedIntList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igMorphSequence", 0x40, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igMorphSequence's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igMorphSequence::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

/* Adds igMorphSequence's own meta-fields after the inherited ones, in order: `_playMode` (enum),
   `_interpolationMethod` (enum), `_coefCount` (int), `_coefList` (igMorphSequenceDataList
   reference), `_keyCount` (int), `_timeList` (igUnsignedIntList reference), `_lastKey` (int),
   `_unifTime` (bool), `_startTime` (float), `_keyFrameTimeOffset` (long), `_animationDuration`
   (unsigned int). */
void igMorphSequence::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00128E30, func_00128E30, func_001252B0, func_0011EDB0, func_001252B0, func_0011EDB0, func_001252B0, func_0012FF10, ig_float_meta_field_instantiate_from_pool, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, func_00117A90};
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

/* Builds a throwaway igMorphSequenceDataList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igMorphSequenceDataList::instantiateVtable() {
    igMorphSequenceDataList* object = new (0) igMorphSequenceDataList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igMorphSequenceDataList by handing its arkRegister to the meta system (0x15E780). */
void igMorphSequenceDataList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igMorphSequenceDataList's meta object
   (base igObjectList, instance size 0x14; depends on igMorphSequenceData). */
igObjectRef igMorphSequenceDataList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMorphSequenceData::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igMorphSequenceDataList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}

/* Returns igMorphSequenceDataList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igMorphSequenceDataList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igMorphSequenceData (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igMorphSequenceData::instantiateVtable() {
    igMorphSequenceData* object = new (0) igMorphSequenceData;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igMorphSequenceData by handing its arkRegister to the meta system (0x15E780). */
void igMorphSequenceData::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igMorphSequenceData's meta object (base
   igObject, instance size 0x20; depends on igUnsignedIntList and igFloatList). */
igObjectRef igMorphSequenceData::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igUnsignedIntList::registerClass, igFloatList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igMorphSequenceData", 0x20, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igMorphSequenceData's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igMorphSequenceData::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igMorphSequenceData_k_keyCount;
igMetaField* igMorphSequenceData_k_timeList;
igMetaField* igMorphSequenceData_k_dataList;
igMetaField* igMorphSequenceData_k_interpList;
igMetaField* igMorphSequenceData_k_lastKey;
igMetaField* igMorphSequenceData_k_unifTime;

/* Adds igMorphSequenceData's own meta-fields after the inherited ones, in order: `_keyCount`
   (int), `_timeList` (igUnsignedIntList reference), `_dataList` (igFloatList reference),
   `_interpList` (igFloatList reference), `_lastKey` (int), `_unifTime` (bool). */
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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EA100);

/* Builds a throwaway igMorphInstance (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igMorphInstance::instantiateVtable() {
    igMorphInstance* object = new (0) igMorphInstance;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igMorphInstance by handing its arkRegister to the meta system (0x15E780). */
void igMorphInstance::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igMorphInstance's meta object (base
   igGeometry, instance size 0x50; depends on igMorphBase and igFloatList and igUnsignedCharList
   and igBitMask and igVertexArray and igMorphSequence). */
igObjectRef igMorphInstance::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMorphBase::registerClass, igFloatList::registerClass, igUnsignedCharList::registerClass, igBitMask::registerClass, igVertexArray::registerClass, igMorphSequence::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, ig_geometry_ark_register, ig_geometry_get_static_meta, getClassMeta,
                                     "igMorphInstance", 0x50, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igMorphInstance's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igMorphInstance::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igMorphInstance_k_base;
igMetaField* igMorphInstance_k_coef;
igMetaField* igMorphInstance_k_oldCoef;
igMetaField* igMorphInstance_k_coefSource;
igMetaField* igMorphInstance_k_dirty;
igMetaField* igMorphInstance_k_morphVa;
igMetaField* igMorphInstance_k_morphSeq;
igMetaField* igMorphInstance_k_privateBase;
igMetaField* igMorphInstance_k_dirtyNormal;

/* Adds igMorphInstance's own meta-fields after the inherited ones, in order: `_base` (igMorphBase
   reference), `_coef` (igFloatList reference), `_oldCoef` (igFloatList reference), `_coefSource`
   (igUnsignedCharList reference), `_dirty` (igBitMask reference), `_morphVa` (igVertexArray
   reference), `_morphSeq` (igMorphSequence reference), `_privateBase` (igMorphBase reference),
   `_dirtyNormal` (igBitMask reference). */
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

/* Registers igMorphBase when needed and returns a new instance made in the given memory pool. */
igMorphBase* igMorphBase::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMorphBase*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igMorphBase (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igMorphBase::instantiateVtable() {
    igMorphBase* object = new (0) igMorphBase;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igMorphBase by handing its arkRegister to the meta system (0x15E780). */
void igMorphBase::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igMorphBase's meta object (base igObject,
   instance size 0x3C; depends on igVertexArray and igIndexArray and igVec3fListList and
   igIntListList and igUnsignedIntList and igPrimLengthArray). */
igObjectRef igMorphBase::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVertexArray::registerClass, igIndexArray::registerClass, igVec3fListList::registerClass, igIntListList::registerClass, igUnsignedIntList::registerClass, igPrimLengthArray::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igMorphBase", 0x3C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igMorphBase's meta object, registering the class first when it is not registered yet. */
igMetaObject* igMorphBase::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

/* Adds igMorphBase's own meta-fields after the inherited ones, in order: `_vertexArray`
   (igVertexArray reference), `_indexArray` (igIndexArray reference), `_vertCount` (int),
   `_coefCount` (int), `_posDispList` (igVec3fListList reference), `_posIndexList` (igIntListList
   reference), `_normDispList` (igVec3fListList reference), `_normIndexList` (igIntListList
   reference), `_primType` (enum), `_numPrims` (unsigned int), `_offset` (unsigned int),
   `_primLengths` (igUnsignedIntList reference), `_stripLengths` (igPrimLengthArray reference). */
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

/* Builds a throwaway igModelViewMatrixBoneSelectList (no pool), reads its vtable pointer at the
   core's vtable-pointer offset, deletes the object and returns the vtable. */
void* igModelViewMatrixBoneSelectList::instantiateVtable() {
    igModelViewMatrixBoneSelectList* object = new (0) igModelViewMatrixBoneSelectList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igModelViewMatrixBoneSelectList by handing its arkRegister to the meta system
   (0x15E780). */
void igModelViewMatrixBoneSelectList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igModelViewMatrixBoneSelectList's meta
   object (base igObjectList, instance size 0x14; depends on igModelViewMatrixBoneSelect). */
igObjectRef igModelViewMatrixBoneSelectList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igModelViewMatrixBoneSelect::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igModelViewMatrixBoneSelectList", 0x14, instantiateVtable,
                                     NULL, NULL, NULL, dependencies);
    return list;
}

/* Returns igModelViewMatrixBoneSelectList's meta object, registering the class first when it is
   not registered yet. */
igMetaObject* igModelViewMatrixBoneSelectList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igModelViewMatrixBoneSelect when needed and returns a new instance made in the given
   memory pool. */
igModelViewMatrixBoneSelect* igModelViewMatrixBoneSelect::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igModelViewMatrixBoneSelect*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igModelViewMatrixBoneSelect (no pool), reads its vtable pointer at the
   core's vtable-pointer offset, deletes the object and returns the vtable. */
void* igModelViewMatrixBoneSelect::instantiateVtable() {
    igModelViewMatrixBoneSelect* object = new (0) igModelViewMatrixBoneSelect;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igModelViewMatrixBoneSelect by handing its arkRegister to the meta system (0x15E780). */
void igModelViewMatrixBoneSelect::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igModelViewMatrixBoneSelect's meta object
   (base igGroup, instance size 0x24). */
igObjectRef igModelViewMatrixBoneSelect::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igGroup::arkRegister, igGroup::getStaticMeta, getClassMeta,
                                     "igModelViewMatrixBoneSelect", 0x24, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igModelViewMatrixBoneSelect's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igModelViewMatrixBoneSelect::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igModelViewMatrixBoneSelect_k_matrixIndex;

/* Adds igModelViewMatrixBoneSelect's own meta-fields after the inherited ones, in order:
   `_matrixIndex` (int). */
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

/* Registers igLightStateSet when needed and returns a new instance made in the given memory pool. */
igLightStateSet* igLightStateSet::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igLightStateSet*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igLightStateSet (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igLightStateSet::instantiateVtable() {
    igLightStateSet* object = new (0) igLightStateSet;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igLightStateSet by handing its arkRegister to the meta system (0x15E780). */
void igLightStateSet::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igLightStateSet's meta object (base
   igGroup, instance size 0x24; depends on igLightStateAttrList). */
igObjectRef igLightStateSet::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igLightStateAttrList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igGroup::arkRegister, igGroup::getStaticMeta, getClassMeta,
                                     "igLightStateSet", 0x24, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

/* Returns igLightStateSet's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igLightStateSet::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igLightStateSet_k_lightEnables;

/* Adds igLightStateSet's own meta-fields after the inherited ones, in order: `_lightEnables`
   (igLightStateAttrList reference). */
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

/* Registers igLightSet when needed and returns a new instance made in the given memory pool. */
igLightSet* igLightSet::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igLightSet*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igLightSet (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igLightSet::instantiateVtable() {
    igLightSet* object = new (0) igLightSet;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igLightSet by handing its arkRegister to the meta system (0x15E780). */
void igLightSet::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igLightSet's meta object (base igNode,
   instance size 0x20; depends on igLightList). */
igObjectRef igLightSet::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igLightList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igNode::arkRegister, igNode::getStaticMeta, getClassMeta,
                                     "igLightSet", 0x20, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

/* Returns igLightSet's meta object, registering the class first when it is not registered yet. */
igMetaObject* igLightSet::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igNode's meta object as it is, without registering (for subclasses' arkRegister). */
igMetaObject* igNode::getStaticMeta() {
    return _Meta;
}

igMetaField* igLightSet_k_lights;

/* Adds igLightSet's own meta-fields after the inherited ones, in order: `_lights` (igLightList
   reference). */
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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EB9A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EBA20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001EBAA0);

/* Registers igIntersectTraversal when needed and returns a new instance made in the given memory
   pool. */
igIntersectTraversal* igIntersectTraversal::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igIntersectTraversal*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igIntersectTraversal (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igIntersectTraversal::instantiateVtable() {
    igIntersectTraversal* object = new (0) igIntersectTraversal;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igIntersectTraversal by handing its arkRegister to the meta system (0x15E780). */
void igIntersectTraversal::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igIntersectTraversal's meta object (base
   igTraversal, instance size 0x40; depends on igMatrixStack and igNodeList and igProbe and
   igVolumeList and igRay). */
igObjectRef igIntersectTraversal::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMatrixStack::registerClass, igNodeList::registerClass, igProbe::registerClass, igVolumeList::registerClass, igRay::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igTraversal::arkRegister,
                                     igTraversal::getStaticMeta, getClassMeta,
                                     "igIntersectTraversal", 0x40, instantiateVtable, NULL,
                                     arkRegisterFields, func_001EC180, dependencies);
    return list;
}

/* Returns igIntersectTraversal's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igIntersectTraversal::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igTraversal's meta object as it is, without registering (for subclasses' arkRegister). */
igMetaObject* igTraversal::getStaticMeta() {
    return _Meta;
}

igMetaField* igIntersectTraversal_k_matStack;
igMetaField* igIntersectTraversal_k_nodeStack;
igMetaField* igIntersectTraversal_k_probe;
igMetaField* igIntersectTraversal_k_mode;
igMetaField* igIntersectTraversal_k_hitProc;
igMetaField* igIntersectTraversal_k_volumes;
igMetaField* igIntersectTraversal_k_ray;

/* Adds igIntersectTraversal's own meta-fields after the inherited ones, in order: `_matStack`
   (igMatrixStack reference), `_nodeStack` (igNodeList reference), `_probe` (igProbe reference),
   `_mode` (int), `_hitProc` (raw pointer), `_volumes` (igVolumeList reference), `_ray` (igRay
   reference). */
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

void func_001EC180() {
    func_0021CED0();
    func_0015E090(func_0021CE20);
}

void func_001EC1B0() {
    func_0021CF00();
}

/* Registers igProbe when needed and returns a new instance made in the given memory pool. */
igProbe* igProbe::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igProbe*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igProbe (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igProbe::instantiateVtable() {
    igProbe* object = new (0) igProbe;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igProbe by handing its arkRegister to the meta system (0x15E780). */
void igProbe::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igProbe's meta object (base igObject,
   instance size 0x14; depends on igVolume and igRayList and igIntList). */
igObjectRef igProbe::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVolume::registerClass, igRayList::registerClass, igIntList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igProbe", 0x14, instantiateVtable, NULL, arkRegisterFields,
                                     NULL, dependencies);
    return list;
}

/* Returns igProbe's meta object, registering the class first when it is not registered yet. */
igMetaObject* igProbe::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igProbe_k_volume;
igMetaField* igProbe_k_rays;
igMetaField* igProbe_k_intersectFaceType;

/* Adds igProbe's own meta-fields after the inherited ones, in order: `_volume` (igVolume
   reference), `_rays` (igRayList reference), `_intersectFaceType` (igIntList reference). */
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

/* Registers igInterpretedShaderProcessor when needed and returns a new instance made in the given
   memory pool. */
igInterpretedShaderProcessor* igInterpretedShaderProcessor::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igInterpretedShaderProcessor*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igInterpretedShaderProcessor (no pool), reads its vtable pointer at the
   core's vtable-pointer offset, deletes the object and returns the vtable. */
void* igInterpretedShaderProcessor::instantiateVtable() {
    igInterpretedShaderProcessor* object = new (0) igInterpretedShaderProcessor;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igInterpretedShaderProcessor by handing its arkRegister to the meta system
   (0x15E780). */
void igInterpretedShaderProcessor::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igInterpretedShaderProcessor's meta
   object (base igShaderProcessor, instance size 0x8). */
igObjectRef igInterpretedShaderProcessor::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igShaderProcessor::arkRegister,
                                     igShaderProcessor::getStaticMeta, getClassMeta,
                                     "igInterpretedShaderProcessor", 0x8, instantiateVtable, NULL,
                                     NULL, NULL, NULL);
    return list;
}

/* Returns igInterpretedShaderProcessor's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igInterpretedShaderProcessor::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igInterpretedShaderData (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igInterpretedShaderData::instantiateVtable() {
    igInterpretedShaderData* object = new (0) igInterpretedShaderData;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igInterpretedShaderData by handing its arkRegister to the meta system (0x15E780). */
void igInterpretedShaderData::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igInterpretedShaderData's meta object
   (base igTransientShaderData, instance size 0x20; depends on igShaderFactory and
   igObjectStringMap). */
igObjectRef igInterpretedShaderData::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igShaderFactory::registerClass, igObjectStringMap::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igTransientShaderData::arkRegister,
                                     igTransientShaderData::getStaticMeta, getClassMeta,
                                     "igInterpretedShaderData", 0x20, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igInterpretedShaderData's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igInterpretedShaderData::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igTransientShaderData's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igTransientShaderData::getStaticMeta() {
    return _Meta;
}

igMetaField* igInterpretedShaderData_k_factory;
igMetaField* igInterpretedShaderData_k_objectMappings;

/* Adds igInterpretedShaderData's own meta-fields after the inherited ones, in order: `_factory`
   (igShaderFactory reference), `_objectMappings` (igObjectStringMap reference). */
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

/* Builds a throwaway igInterpretedShader (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igInterpretedShader::instantiateVtable() {
    igInterpretedShader* object = new (0) igInterpretedShader;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igInterpretedShader by handing its arkRegister to the meta system (0x15E780). */
void igInterpretedShader::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igInterpretedShader's meta object (base
   igSimpleShader, instance size 0x34; depends on igShaderProcessor). */
igObjectRef igInterpretedShader::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igShaderProcessor::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igSimpleShader::arkRegister,
                                     igSimpleShader::getStaticMeta, getClassMeta,
                                     "igInterpretedShader", 0x34, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igInterpretedShader's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igInterpretedShader::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igSimpleShader's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igSimpleShader::getStaticMeta() {
    return _Meta;
}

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

/* Builds a throwaway igIniShaderFactory (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igIniShaderFactory::instantiateVtable() {
    igIniShaderFactory* object = new (0) igIniShaderFactory;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igIniShaderFactory by handing its arkRegister to the meta system (0x15E780). */
void igIniShaderFactory::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igIniShaderFactory's meta object (base
   igShaderFactory, instance size 0x3C; depends on igObjectStringMap and igRegistry and
   igInterpretedShaderData). */
igObjectRef igIniShaderFactory::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igObjectStringMap::registerClass, igRegistry::registerClass, igInterpretedShaderData::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igShaderFactory::arkRegister,
                                     igShaderFactory::getStaticMeta, getClassMeta,
                                     "igIniShaderFactory", 0x3C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igIniShaderFactory's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igIniShaderFactory::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igShaderFactory's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igShaderFactory::getStaticMeta() {
    return _Meta;
}

igMetaField* igIniShaderFactory_k_implementationName;
igMetaField* igIniShaderFactory_k_fileCache;
igMetaField* igIniShaderFactory_k_implementation;
igMetaField* igIniShaderFactory_k_interface;
igMetaField* igIniShaderFactory_k_interfaceFileName;
igMetaField* igIniShaderFactory_k_interfaceSection;
igMetaField* igIniShaderFactory_k_mp;
igMetaField* igIniShaderFactory_k_data;
igMetaField* igIniShaderFactory_k_cachedObjects;

/* Adds igIniShaderFactory's own meta-fields after the inherited ones, in order:
   `_implementationName` (string), `_fileCache` (igObjectStringMap reference), `_implementation`
   (igRegistry reference), `_interface` (igRegistry reference), `_interfaceFileName` (string),
   `_interfaceSection` (int), `_mp` (igMemoryPool reference), `_data` (igInterpretedShaderData
   reference), `_cachedObjects` (igObjectStringMap reference). */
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

/* Builds a throwaway igHashedUserInfo (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igHashedUserInfo::instantiateVtable() {
    igHashedUserInfo* object = new (0) igHashedUserInfo;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igHashedUserInfo by handing its arkRegister to the meta system (0x15E780). */
void igHashedUserInfo::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igHashedUserInfo's meta object (base
   igUserInfo, instance size 0x28; depends on igProperty). */
igObjectRef igHashedUserInfo::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igProperty::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igUserInfo::arkRegister,
                                     igUserInfo::getStaticMeta, getClassMeta, "igHashedUserInfo",
                                     0x28, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

/* Returns igHashedUserInfo's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igHashedUserInfo::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igHashedUserInfo_k_searchProperty;

/* Adds igHashedUserInfo's own meta-fields after the inherited ones, in order: `_searchProperty`
   (igProperty reference). */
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

/* Registers igGroup when needed and returns a new instance made in the given memory pool. */
igGroup* igGroup::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igGroup*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igGroup (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igGroup::instantiateVtable() {
    igGroup* object = new (0) igGroup;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igGroup by handing its arkRegister to the meta system (0x15E780). */
void igGroup::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igGroup's meta object (base igNode,
   instance size 0x20; depends on igNodeList). */
igObjectRef igGroup::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igNodeList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igNode::arkRegister, igNode::getStaticMeta, getClassMeta,
                                     "igGroup", 0x20, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

/* Returns igGroup's meta object, registering the class first when it is not registered yet. */
igMetaObject* igGroup::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igGroup_k_childList;

/* Adds igGroup's own meta-fields after the inherited ones, in order: `_childList` (igNodeList
   reference). */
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

/* Builds a throwaway igGraphPathList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igGraphPathList::instantiateVtable() {
    igGraphPathList* object = new (0) igGraphPathList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igGraphPathList by handing its arkRegister to the meta system (0x15E780). */
void igGraphPathList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igGraphPathList's meta object (base
   igObjectList, instance size 0x14; depends on igGraphPath). */
igObjectRef igGraphPathList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igGraphPath::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igGraphPathList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

/* Returns igGraphPathList's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igGraphPathList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igGraphPath (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igGraphPath::instantiateVtable() {
    igGraphPath* object = new (0) igGraphPath;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igGraphPath by handing its arkRegister to the meta system (0x15E780). */
void igGraphPath::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igGraphPath's meta object (base igObject,
   instance size 0x1C; depends on igNodeList). */
igObjectRef igGraphPath::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igNodeList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igGraphPath", 0x1C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igGraphPath's meta object, registering the class first when it is not registered yet. */
igMetaObject* igGraphPath::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igGraphPath_k_path;
igMetaField* igGraphPath_k_center;
igMetaField* igGraphPath_k_length;

/* Adds igGraphPath's own meta-fields after the inherited ones, in order: `_path` (igNodeList
   reference), `_center` (igVec3f), `_length` (float). */
void igGraphPath::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, (igMetaFieldFactory)igVec3fMetaField::instantiateFromPool, ig_float_meta_field_instantiate_from_pool};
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

/* Registers igGeometryList when needed and returns a new instance made in the given memory pool. */
igGeometryList* igGeometryList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igGeometryList*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igGeometryList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igGeometryList::instantiateVtable() {
    igGeometryList* object = new (0) igGeometryList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igGeometryList by handing its arkRegister to the meta system (0x15E780). */
void igGeometryList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igGeometryList's meta object (base
   igObjectList, instance size 0x14; depends on igGeometry). */
igObjectRef igGeometryList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igGeometry::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igGeometryList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

/* Returns igGeometryList's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igGeometryList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igGeometry when needed and returns a new instance made in the given memory pool. */
igGeometry* igGeometry::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igGeometry*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igGeometry (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igGeometry::instantiateVtable() {
    igGeometry* object = new (0) igGeometry;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igGeometry by handing its arkRegister to the meta system (0x15E780). */
void igGeometry::registerClass() {
    func_0015E780(ig_geometry_ark_register);
}

extern "C" igObjectRef ig_geometry_ark_register() {
    static igRegisterClassFunction dependencies[] = {igRenderListAttr::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &igGeometry::_Meta, igAttrSet::arkRegister,
                                     igAttrSet::getStaticMeta, igGeometry::getClassMeta, "igGeometry",
                                     0x2C, igGeometry::instantiateVtable, NULL,
                                     igGeometry::arkRegisterFields, func_001EE8A0, dependencies);
    return list;
}

/* Returns igGeometry's meta object, registering the class first when it is not registered yet. */
igMetaObject* igGeometry::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igGeometry_k_renderList;

igMetaField* D_00473170;
/* Adds igGeometry's own meta-fields after the inherited ones, in order: `_renderList`
   (igRenderListAttr reference). */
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

void func_001EE8A0() {
    func_002138D0();
}

/* Registers igFrustCullTraversal when needed and returns a new instance made in the given memory
   pool. */
igFrustCullTraversal* igFrustCullTraversal::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igFrustCullTraversal*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igFrustCullTraversal (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igFrustCullTraversal::instantiateVtable() {
    igFrustCullTraversal* object = new (0) igFrustCullTraversal;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igFrustCullTraversal by handing its arkRegister to the meta system (0x15E780). */
void igFrustCullTraversal::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igFrustCullTraversal's meta object (base
   igCommonTraversal, instance size 0x230; depends on igClippingStateAttr and igAABox). */
igObjectRef igFrustCullTraversal::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igClippingStateAttr::registerClass, igAABox::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igCommonTraversal::arkRegister,
                                     igCommonTraversal::getStaticMeta, getClassMeta,
                                     "igFrustCullTraversal", 0x230, instantiateVtable, NULL,
                                     arkRegisterFields, func_001EFED0, dependencies);
    return list;
}

/* Returns igFrustCullTraversal's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igFrustCullTraversal::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igCommonTraversal's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igCommonTraversal::getStaticMeta() {
    return _Meta;
}

igMetaField* igFrustCullTraversal_k_compMat;
igMetaField* igFrustCullTraversal_k_curMVMat;
igMetaField* igFrustCullTraversal_k_curProjectionMat;
igMetaField* igFrustCullTraversal_k_cd;
igMetaField* igFrustCullTraversal_k_outerFrustCullScale;
igMetaField* igFrustCullTraversal_k_outerScissorWindowScale;
igMetaField* igFrustCullTraversal_k_boundingBox;

/* Adds igFrustCullTraversal's own meta-fields after the inherited ones, in order: `_compMat`
   (igMatrix44f), `_curMVMat` (raw pointer), `_curProjectionMat` (raw pointer), `_cd`
   (igClippingStateAttr reference), `_outerFrustCullScale` (float), `_outerScissorWindowScale`
   (float), `_boundingBox` (igAABox reference). */
void igFrustCullTraversal::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool, func_0011D500, func_0011D500, func_0011EDB0, ig_float_meta_field_instantiate_from_pool, ig_float_meta_field_instantiate_from_pool, func_0011EDB0};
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

void func_001EFED0() {
    func_00212C20();
    func_0015E090(func_00212C10);
}

void func_001EFF00() {
    func_00212C50();
}

/* Builds a throwaway igEnvironmentMapShader2List (no pool), reads its vtable pointer at the
   core's vtable-pointer offset, deletes the object and returns the vtable. */
void* igEnvironmentMapShader2List::instantiateVtable() {
    igEnvironmentMapShader2List* object = new (0) igEnvironmentMapShader2List;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igEnvironmentMapShader2List by handing its arkRegister to the meta system (0x15E780). */
void igEnvironmentMapShader2List::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igEnvironmentMapShader2List's meta object
   (base igObjectList, instance size 0x14; depends on igEnvironmentMapShader2). */
igObjectRef igEnvironmentMapShader2List::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igEnvironmentMapShader2::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igEnvironmentMapShader2List", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}

/* Returns igEnvironmentMapShader2List's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igEnvironmentMapShader2List::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igEnvironmentMapShader2 by handing its arkRegister to the meta system (0x15E780). */
void igEnvironmentMapShader2::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igEnvironmentMapShader2's meta object
   (base igGroup, instance size 0x70, abstract; depends on igTextureCubeAttr and igTextureBindAttr
   and igTextureAttr and igAttrListList and igTextureBindAttr and igTextureCoordSourceAttr and
   igTextureFunctionAttr and igBlendStateAttr). */
igObjectRef igEnvironmentMapShader2::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igTextureCubeAttr::registerClass, igTextureBindAttr::registerClass, igTextureAttr::registerClass, igAttrListList::registerClass, igTextureBindAttr::registerClass, igTextureCoordSourceAttr::registerClass, igTextureFunctionAttr::registerClass, igBlendStateAttr::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(true, &_Meta, igGroup::arkRegister, igGroup::getStaticMeta, getClassMeta,
                                     "igEnvironmentMapShader2", 0x70, NULL, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igEnvironmentMapShader2's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igEnvironmentMapShader2::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

/* Adds igEnvironmentMapShader2's own meta-fields after the inherited ones, in order:
   `_envMapTexture` (igTextureCubeAttr reference), `_diffuseTextureBind` (igTextureBindAttr
   reference), `_diffuseTextureCoordIndex` (int), `_reflectionAmount` (float), `_isTransparent`
   (bool), `_glossMapTexture` (igTextureAttr reference), `_glossTextureCoordIndex` (int),
   `_configured` (bool), `_attrPushLists` (igAttrListList reference), `_attrPopLists`
   (igAttrListList reference), `_useRenderPackage` (bool), `_discardUnusedImages` (bool),
   `_envMapTextureBind` (igTextureBindAttr reference), `_envMapCoordSource`
   (igTextureCoordSourceAttr reference), `_envMapTextureFunc` (igTextureFunctionAttr reference),
   `_diffuseCoordSource` (igTextureCoordSourceAttr reference), `_diffuseTextureFunc`
   (igTextureFunctionAttr reference), `_diffuseBlendState` (igBlendStateAttr reference),
   `_glossMapTextureBind` (igTextureBindAttr reference), `_glossMapCoordSource`
   (igTextureCoordSourceAttr reference), `_glossMapTextureFunc` (igTextureFunctionAttr reference).
   Sets the abstract proxy, so that instantiating igEnvironmentMapShader2 makes a
   igPsx2EnvironmentMapShader. */
void igEnvironmentMapShader2::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_001252B0, ig_float_meta_field_instantiate_from_pool, func_0012FF10, func_0011EDB0, func_001252B0, func_0012FF10, func_0011EDB0, func_0011EDB0, func_0012FF10, func_0012FF10, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0};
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

/* Returns igPsx2EnvironmentMapShader's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igPsx2EnvironmentMapShader::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igCompressedTransformSequence1_5Data (no pool), reads its vtable pointer at
   the core's vtable-pointer offset, deletes the object and returns the vtable. */
void* igCompressedTransformSequence1_5Data::instantiateVtable() {
    igCompressedTransformSequence1_5Data* object = new (0) igCompressedTransformSequence1_5Data;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igCompressedTransformSequence1_5Data by handing its arkRegister to the meta system
   (0x15E780). */
void igCompressedTransformSequence1_5Data::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igCompressedTransformSequence1_5Data's
   meta object (base igObject, instance size 0x30; depends on igUnsignedShortList). */
igObjectRef igCompressedTransformSequence1_5Data::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igUnsignedShortList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igCompressedTransformSequence1_5Data", 0x30,
                                     instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

/* Returns igCompressedTransformSequence1_5Data's meta object, registering the class first when it
   is not registered yet. */
igMetaObject* igCompressedTransformSequence1_5Data::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

/* Adds igCompressedTransformSequence1_5Data's own meta-fields after the inherited ones, in order:
   `_compressedTranslationList` (igUnsignedShortList reference), `_compressedQuatList`
   (igUnsignedShortList reference), `_compressedScaleList` (igUnsignedShortList reference),
   `_compressedTimeList` (igUnsignedShortList reference), `_translationBase` (float),
   `_translationRange` (float), `_quatBase` (float), `_quatRange` (float), `_scaleBase` (float),
   `_scaleRange` (float). */
void igCompressedTransformSequence1_5Data::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_0011EDB0, func_0011EDB0, ig_float_meta_field_instantiate_from_pool, ig_float_meta_field_instantiate_from_pool, ig_float_meta_field_instantiate_from_pool, ig_float_meta_field_instantiate_from_pool, ig_float_meta_field_instantiate_from_pool, ig_float_meta_field_instantiate_from_pool};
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

/* Builds a throwaway igCompiledGraph (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igCompiledGraph::instantiateVtable() {
    igCompiledGraph* object = new (0) igCompiledGraph;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igCompiledGraph by handing its arkRegister to the meta system (0x15E780). */
void igCompiledGraph::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igCompiledGraph's meta object (base
   igGroup, instance size 0x5C; depends on igNonRefCountedAttrList and igIntList and
   igBlendListRecordList and igAttrList and igModelViewMatrixAttrList and igCompiledTransformList
   and igMatrixOptStateAttr and igEnvironmentMapShader2List). */
igObjectRef igCompiledGraph::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igNonRefCountedAttrList::registerClass, igIntList::registerClass, igBlendListRecordList::registerClass, igAttrList::registerClass, igModelViewMatrixAttrList::registerClass, igCompiledTransformList::registerClass, igMatrixOptStateAttr::registerClass, igEnvironmentMapShader2List::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igGroup::arkRegister, igGroup::getStaticMeta, getClassMeta,
                                     "igCompiledGraph", 0x5C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igCompiledGraph's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igCompiledGraph::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

/* Adds igCompiledGraph's own meta-fields after the inherited ones, in order: `_compiledList`
   (igNonRefCountedAttrList reference), `_srcMvmAttrIdx` (igIntList reference), `_destMvmAttrPtr`
   (igNonRefCountedAttrList reference), `_instMvmAttrPtr` (igNonRefCountedAttrList reference),
   `_bRecList` (igBlendListRecordList reference), `_priorStateUsage` (enum), `_destRestoreAttrPtr`
   (igNonRefCountedAttrList reference), `_restoreAttrs` (igNonRefCountedAttrList reference),
   `_dupDefaultAttrs` (igAttrList reference), `_mvmList` (igModelViewMatrixAttrList reference),
   `_xformInfoList` (igCompiledTransformList reference), `_moCount` (int), `_lastCompileResult`
   (enum), `_matOptStateAttr` (igMatrixOptStateAttr reference), `_environmentShader2List`
   (igEnvironmentMapShader2List reference). */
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

/* Builds a throwaway igBlendListRecordList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igBlendListRecordList::instantiateVtable() {
    igBlendListRecordList* object = new (0) igBlendListRecordList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igBlendListRecordList by handing its arkRegister to the meta system (0x15E780). */
void igBlendListRecordList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igBlendListRecordList's meta object (base
   igObjectList, instance size 0x14; depends on igBlendListRecord). */
igObjectRef igBlendListRecordList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igBlendListRecord::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igBlendListRecordList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}

/* Returns igBlendListRecordList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igBlendListRecordList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igBlendListRecord when needed and returns a new instance made in the given memory
   pool. */
igBlendListRecord* igBlendListRecord::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igBlendListRecord*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igBlendListRecord (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igBlendListRecord::instantiateVtable() {
    igBlendListRecord* object = new (0) igBlendListRecord;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igBlendListRecord by handing its arkRegister to the meta system (0x15E780). */
void igBlendListRecord::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igBlendListRecord's meta object (base
   igObject, instance size 0x10; depends on igBlendMatrixPaletteAttr and igAttr). */
igObjectRef igBlendListRecord::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igBlendMatrixPaletteAttr::registerClass, igAttr::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igBlendListRecord", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igBlendListRecord's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igBlendListRecord::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igBlendListRecord_k_attr;
igMetaField* igBlendListRecord_k_fwdPtr;

/* Adds igBlendListRecord's own meta-fields after the inherited ones, in order: `_attr`
   (igBlendMatrixPaletteAttr reference), `_fwdPtr` (igAttr reference). */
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

/* Registers igCompileTraversal when needed and returns a new instance made in the given memory
   pool. */
igCompileTraversal* igCompileTraversal::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igCompileTraversal*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igCompileTraversal (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igCompileTraversal::instantiateVtable() {
    igCompileTraversal* object = new (0) igCompileTraversal;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igCompileTraversal by handing its arkRegister to the meta system (0x15E780). */
void igCompileTraversal::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igCompileTraversal's meta object (base
   igCommonTraversal, instance size 0x208; depends on igModelViewMatrixAttrList and
   igCompiledTransformList and igNonRefCountedMatrixObjectList and igAABox and
   igNonRefCountedTransformList and igEnvironmentMapShader2List and igBlendMatrixPaletteAttrList). */
igObjectRef igCompileTraversal::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igModelViewMatrixAttrList::registerClass, igCompiledTransformList::registerClass, igNonRefCountedMatrixObjectList::registerClass, igAABox::registerClass, igNonRefCountedTransformList::registerClass, igEnvironmentMapShader2List::registerClass, igBlendMatrixPaletteAttrList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igCommonTraversal::arkRegister,
                                     igCommonTraversal::getStaticMeta, getClassMeta,
                                     "igCompileTraversal", 0x208, instantiateVtable, NULL,
                                     arkRegisterFields, func_001F2050, dependencies);
    return list;
}

/* Returns igCompileTraversal's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igCompileTraversal::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

/* Adds igCompileTraversal's own meta-fields after the inherited ones, in order: `_mvmList`
   (igModelViewMatrixAttrList reference), `_xformInfoList` (igCompiledTransformList reference),
   `_moList` (igNonRefCountedMatrixObjectList reference), `_containsShader` (bool), `_bound`
   (igAABox reference), `_transformList` (igNonRefCountedTransformList reference), `_isSkin`
   (bool), `_environmentShader2List` (igEnvironmentMapShader2List reference), `_bmpaList`
   (igBlendMatrixPaletteAttrList reference), `_jointChainCount` (int), `_jointBaseMvmIndex` (int),
   `_currentBoneIndex` (int). */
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

void func_001F2050() {
    func_0020BCD0();
    func_0015E090(func_0020BCC0);
}

void func_001F2080() {
    func_0020BD00();
}

/* Builds a throwaway igCompiledTransformList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igCompiledTransformList::instantiateVtable() {
    igCompiledTransformList* object = new (0) igCompiledTransformList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igCompiledTransformList by handing its arkRegister to the meta system (0x15E780). */
void igCompiledTransformList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igCompiledTransformList's meta object
   (base igObjectList, instance size 0x14; depends on igCompiledTransform). */
igObjectRef igCompiledTransformList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igCompiledTransform::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igCompiledTransformList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}

/* Returns igCompiledTransformList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igCompiledTransformList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igCompiledTransform when needed and returns a new instance made in the given memory
   pool. */
igCompiledTransform* igCompiledTransform::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igCompiledTransform*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igCompiledTransform (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igCompiledTransform::instantiateVtable() {
    igCompiledTransform* object = new (0) igCompiledTransform;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igCompiledTransform by handing its arkRegister to the meta system (0x15E780). */
void igCompiledTransform::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igCompiledTransform's meta object (base
   igObject, instance size 0x24; depends on igTransformSource and igStringObj). */
igObjectRef igCompiledTransform::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igTransformSource::registerClass, igStringObj::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igCompiledTransform", 0x24, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igCompiledTransform's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igCompiledTransform::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igCompiledTransform_k_parentIdx;
igMetaField* igCompiledTransform_k_source;
igMetaField* igCompiledTransform_k_moIdx;
igMetaField* igCompiledTransform_k_invJoint;
igMetaField* igCompiledTransform_k_name;
igMetaField* igCompiledTransform_k_isNode;
igMetaField* igCompiledTransform_k_isJointChainStart;
igMetaField* igCompiledTransform_k_boneIndex;

/* Adds igCompiledTransform's own meta-fields after the inherited ones, in order: `_parentIdx`
   (int), `_source` (igTransformSource reference), `_moIdx` (int), `_invJoint` (raw pointer),
   `_name` (igStringObj reference), `_isNode` (bool), `_isJointChainStart` (bool), `_boneIndex`
   (int). */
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

igCommonTraversal* ig_common_traversal_instantiate_from_pool(igMemoryPool* pool) {
    igCommonTraversal::registerClass();
    return (igCommonTraversal*)func_0015D620(igCommonTraversal::_Meta, pool);
}

/* Builds a throwaway igCommonTraversal (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igCommonTraversal::instantiateVtable() {
    igCommonTraversal* object = new (0) igCommonTraversal;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igCommonTraversal by handing its arkRegister to the meta system (0x15E780). */
void igCommonTraversal::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igCommonTraversal's meta object (base
   igTraversal, instance size 0x1D8; depends on igAttrStackManager and igTransformStack and
   ig_visual_context_register_class and igCapabilityManager and igAttrDefaultManager and igNonRefCountedAttrList and
   igSorter and igModelViewMatrixAttrPool and igTimeAttrPool and igVertexBlendMatrixAttrPool and
   igTextureMatrixAttrPool and igVertexBlendMatrixListAttrPool and igMatrixObjectPool and
   igProjectionMatrixAttrPool and igMatrixOptStateAttr and igNormalizeNormalsStateAttr and
   igLongStack and igNonRefCountedMatrixObjectList and igNonRefCountedTransformList and igIntList
   and igStringObjList and igNodeListList and igBlendMatricesAttrPool and igTimeAttr). */
igObjectRef igCommonTraversal::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAttrStackManager::registerClass, igTransformStack::registerClass, ig_visual_context_register_class, igCapabilityManager::registerClass, igAttrDefaultManager::registerClass, igNonRefCountedAttrList::registerClass, igSorter::registerClass, igModelViewMatrixAttrPool::registerClass, igTimeAttrPool::registerClass, igVertexBlendMatrixAttrPool::registerClass, igTextureMatrixAttrPool::registerClass, igVertexBlendMatrixListAttrPool::registerClass, igMatrixObjectPool::registerClass, igProjectionMatrixAttrPool::registerClass, igMatrixOptStateAttr::registerClass, igNormalizeNormalsStateAttr::registerClass, igLongStack::registerClass, igNonRefCountedMatrixObjectList::registerClass, igNonRefCountedTransformList::registerClass, igIntList::registerClass, igStringObjList::registerClass, igNodeListList::registerClass, igBlendMatricesAttrPool::registerClass, igTimeAttr::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igTraversal::arkRegister,
                                     igTraversal::getStaticMeta, getClassMeta, "igCommonTraversal",
                                     0x1D8, instantiateVtable, NULL, arkRegisterFields,
                                     func_001F36F0, dependencies);
    return list;
}

/* Returns igCommonTraversal's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igCommonTraversal::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

/* Adds igCommonTraversal's own meta-fields after the inherited ones, in order: `_attrStack`
   (igAttrStackManager reference), `_transformStack` (igTransformStack reference), `_vc`
   (igVisualContext reference), `_capabilityManager` (igCapabilityManager reference),
   `_defaultManager` (igAttrDefaultManager reference), `_flushedAttrs` (igNonRefCountedAttrList
   reference), `_sorter` (igSorter reference), `_matrixPool` (igModelViewMatrixAttrPool
   reference), `_timePool` (igTimeAttrPool reference), `_blendMatrixPool`
   (igVertexBlendMatrixAttrPool reference), `_texMatPool` (igTextureMatrixAttrPool reference),
   `_vertexBlendMatListPool` (igVertexBlendMatrixListAttrPool reference), `_matrixObjectPool`
   (igMatrixObjectPool reference), `_projectionMatrixPool` (igProjectionMatrixAttrPool reference),
   `_viewMat` (igMatrix44f), `_viewMatInv` (igMatrix44f), `_modeMask` (int), `_matrixOptimization`
   (igMatrixOptStateAttr reference), `_normalizeNormalsEnable` (igNormalizeNormalsStateAttr
   reference), `_timeStack` (igLongStack reference), `_matrixObjectList`
   (igNonRefCountedMatrixObjectList reference), `_timeLongBuf` (long), `_timeBuffered` (bool),
   `_boneMatrixPaletteList` (igNonRefCountedTransformList reference), `_blendMatrixPaletteList`
   (igNonRefCountedTransformList reference), `_blendMatrixPaletteLengths` (igIntList reference),
   `_segmentOverrideNames` (igStringObjList reference), `_segmentOverrideStacks` (igNodeListList
   reference), `_blendMatricesAttrPool` (igBlendMatricesAttrPool reference), `_projMat`
   (igMatrix44f), `_defaultTimeAttr` (igTimeAttr reference), `_jointChainCount` (int),
   `_jointMvmBase` (igMatrix44f), `_jointMvmInverseBase` (igMatrix44f), `_jointGraphRootTraversed`
   (bool). */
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

void func_001F36F0() {
    func_002076C0();
    func_0015E090(func_00207360);
}

void func_001F3720() {
    func_00207720();
}

/* Builds a throwaway igCamera (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igCamera::instantiateVtable() {
    igCamera* object = new (0) igCamera;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igCamera by handing its arkRegister to the meta system (0x15E780). */
void igCamera::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igCamera's meta object (base igNode,
   instance size 0x38). */
igObjectRef igCamera::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igNode::arkRegister, igNode::getStaticMeta, getClassMeta,
                                     "igCamera", 0x38, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     NULL);
    return list;
}

/* Returns igCamera's meta object, registering the class first when it is not registered yet. */
igMetaObject* igCamera::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igCamera_k_cameraType;
igMetaField* igCamera_k_horizontalFieldOfView;
igMetaField* igCamera_k_nearPlane;
igMetaField* igCamera_k_farPlane;
igMetaField* igCamera_k_deadfield1;
igMetaField* igCamera_k_deadfield2;
igMetaField* igCamera_k_deadfield3;

/* Adds igCamera's own meta-fields after the inherited ones, in order: `_cameraType` (enum),
   `_horizontalFieldOfView` (float), `_nearPlane` (float), `_farPlane` (float), `_deadfield1`
   (bool), `_deadfield2` (float), `_deadfield3` (float). */
void igCamera::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00128E30, ig_float_meta_field_instantiate_from_pool, ig_float_meta_field_instantiate_from_pool, ig_float_meta_field_instantiate_from_pool, func_0012FF10, ig_float_meta_field_instantiate_from_pool, ig_float_meta_field_instantiate_from_pool};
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

/* Registers igBoundingBoxesMaker when needed and returns a new instance made in the given memory
   pool. */
igBoundingBoxesMaker* igBoundingBoxesMaker::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igBoundingBoxesMaker*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igBoundingBoxesMaker (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igBoundingBoxesMaker::instantiateVtable() {
    igBoundingBoxesMaker* object = new (0) igBoundingBoxesMaker;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igBoundingBoxesMaker by handing its arkRegister to the meta system (0x15E780). */
void igBoundingBoxesMaker::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igBoundingBoxesMaker's meta object (base
   igObject, instance size 0x28; depends on igAABox and igObjectStringMap and igStringObj and
   igMetaObjectList). */
igObjectRef igBoundingBoxesMaker::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAABox::registerClass, igObjectStringMap::registerClass, igStringObj::registerClass, igMetaObjectList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igBoundingBoxesMaker", 0x28, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igBoundingBoxesMaker's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igBoundingBoxesMaker::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igBoundingBoxesMaker_k_time;
igMetaField* igBoundingBoxesMaker_k_useWholeAnimation;
igMetaField* igBoundingBoxesMaker_k_setBoundingBoxes;
igMetaField* igBoundingBoxesMaker_k_skinnedBox;
igMetaField* igBoundingBoxesMaker_k_bboxList;
igMetaField* igBoundingBoxesMaker_k_preserveActorBoxes;
igMetaField* igBoundingBoxesMaker_k_exclusionList;
igMetaField* igBoundingBoxesMaker_k_metaObjectList;

/* Adds igBoundingBoxesMaker's own meta-fields after the inherited ones, in order: `_time` (long),
   `_useWholeAnimation` (bool), `_setBoundingBoxes` (bool), `_skinnedBox` (igAABox reference),
   `_bboxList` (igObjectStringMap reference), `_preserveActorBoxes` (bool), `_exclusionList`
   (igStringObj reference), `_metaObjectList` (igMetaObjectList reference). */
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

/* Builds a throwaway igBlendMatrixSelect (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igBlendMatrixSelect::instantiateVtable() {
    igBlendMatrixSelect* object = new (0) igBlendMatrixSelect;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igBlendMatrixSelect by handing its arkRegister to the meta system (0x15E780). */
void igBlendMatrixSelect::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igBlendMatrixSelect's meta object (base
   igAttrSet, instance size 0xAC; depends on igIntList). */
igObjectRef igBlendMatrixSelect::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igIntList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igAttrSet::arkRegister,
                                     igAttrSet::getStaticMeta, getClassMeta, "igBlendMatrixSelect",
                                     0xAC, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

/* Returns igBlendMatrixSelect's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igBlendMatrixSelect::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igBlendMatrixSelect_k_blendMatrixIndices;
igMetaField* igBlendMatrixSelect_k_skeletonTransform;
igMetaField* igBlendMatrixSelect_k_skeletonInverseTransform;

/* Adds igBlendMatrixSelect's own meta-fields after the inherited ones, in order:
   `_blendMatrixIndices` (igIntList reference), `_skeletonTransform` (igMatrix44f),
   `_skeletonInverseTransform` (igMatrix44f). */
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

/* Builds a throwaway igBitMask (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igBitMask::instantiateVtable() {
    igBitMask* object = new (0) igBitMask;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igBitMask by handing its arkRegister to the meta system (0x15E780). */
void igBitMask::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igBitMask's meta object (base
   igUnsignedIntList, instance size 0x18). */
igObjectRef igBitMask::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igUnsignedIntList::arkRegister,
                                     igUnsignedIntList::getStaticMeta, getClassMeta, "igBitMask",
                                     0x18, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igBitMask's meta object, registering the class first when it is not registered yet. */
igMetaObject* igBitMask::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igBitMask_k_bitCount;

/* Adds igBitMask's own meta-fields after the inherited ones, in order: `_bitCount` (unsigned
   int). */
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

/* Builds a throwaway igBillboard (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igBillboard::instantiateVtable() {
    igBillboard* object = new (0) igBillboard;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igBillboard by handing its arkRegister to the meta system (0x15E780). */
void igBillboard::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igBillboard's meta object (base igGroup,
   instance size 0x40; depends on igModelViewMatrixAttr). */
igObjectRef igBillboard::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igModelViewMatrixAttr::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igGroup::arkRegister, igGroup::getStaticMeta, getClassMeta,
                                     "igBillboard", 0x40, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igBillboard's meta object, registering the class first when it is not registered yet. */
igMetaObject* igBillboard::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igBillboard_k_mode;
igMetaField* igBillboard_k_axis;
igMetaField* igBillboard_k_origin;
igMetaField* igBillboard_k_mvm;

/* Adds igBillboard's own meta-fields after the inherited ones, in order: `_mode` (int), `_axis`
   (igVec3f), `_origin` (igVec3f), `_mvm` (igModelViewMatrixAttr reference). */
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

/* Registers igNonRefCountedAttrStackManagerList when needed and returns a new instance made in
   the given memory pool. */
igNonRefCountedAttrStackManagerList* igNonRefCountedAttrStackManagerList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igNonRefCountedAttrStackManagerList*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igNonRefCountedAttrStackManagerList (no pool), reads its vtable pointer at
   the core's vtable-pointer offset, deletes the object and returns the vtable. */
void* igNonRefCountedAttrStackManagerList::instantiateVtable() {
    igNonRefCountedAttrStackManagerList* object = new (0) igNonRefCountedAttrStackManagerList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igNonRefCountedAttrStackManagerList by handing its arkRegister to the meta system
   (0x15E780). */
void igNonRefCountedAttrStackManagerList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igNonRefCountedAttrStackManagerList's
   meta object (base igNonRefCountedObjectList, instance size 0x14; depends on
   igAttrStackManager). */
igObjectRef igNonRefCountedAttrStackManagerList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAttrStackManager::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igNonRefCountedObjectList::arkRegister,
                                     igNonRefCountedObjectList::getStaticMeta, getClassMeta,
                                     "igNonRefCountedAttrStackManagerList", 0x14,
                                     instantiateVtable, NULL, NULL, NULL, dependencies);
    return list;
}

/* Returns igNonRefCountedAttrStackManagerList's meta object, registering the class first when it
   is not registered yet. */
igMetaObject* igNonRefCountedAttrStackManagerList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igAttrStackManager (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igAttrStackManager::instantiateVtable() {
    igAttrStackManager* object = new (0) igAttrStackManager;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAttrStackManager by handing its arkRegister to the meta system (0x15E780). */
void igAttrStackManager::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAttrStackManager's meta object (base
   igObject, instance size 0x4C; depends on igAttrStackList and igAttrList and igIntList and
   igNonRefCountedAttrList and igIntList and igCapabilityManager and igAttrDefaultManager and
   igLightStateAttrPool). */
igObjectRef igAttrStackManager::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAttrStackList::registerClass, igAttrList::registerClass, igIntList::registerClass, igNonRefCountedAttrList::registerClass, igIntList::registerClass, igCapabilityManager::registerClass, igAttrDefaultManager::registerClass, igLightStateAttrPool::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igAttrStackManager", 0x4C, instantiateVtable, NULL,
                                     arkRegisterFields, func_001F5080, dependencies);
    return list;
}

/* Returns igAttrStackManager's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igAttrStackManager::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

/* Adds igAttrStackManager's own meta-fields after the inherited ones, in order: `_numAttrStacks`
   (int), `_attrStacks` (igAttrStackList reference), `_attrDefaults` (igAttrList reference),
   `_attrIncrementalUpdateList` (igIntList reference), `_attrRootUpdateList` (igIntList
   reference), `_nextAttrUpdateList` (igIntList reference), `_lightAttrAddrs`
   (igNonRefCountedAttrList reference), `_lightAttrStackAddrs` (igIntList reference),
   `_updateLightAttrs` (igNonRefCountedAttrList reference), `_popProcData` (raw pointer),
   `_capabilityManager` (igCapabilityManager reference), `_defaultManager` (igAttrDefaultManager
   reference), `_simpleLightMgr` (bool), `_lightDisableAttrPool` (igLightStateAttrPool reference),
   `_stackChanged` (bool), `_attrStackIndexTable` (memory reference), `_attrStackIndexTableSize`
   (int). */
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

extern "C" void func_001F5080() {
    func_0015E090(func_00200570);
}

void func_001F5090() {
    func_00200510();
}

/* Builds a throwaway igAttrStackList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igAttrStackList::instantiateVtable() {
    igAttrStackList* object = new (0) igAttrStackList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAttrStackList by handing its arkRegister to the meta system (0x15E780). */
void igAttrStackList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAttrStackList's meta object (base
   igObjectList, instance size 0x14; depends on igAttrStack). */
igObjectRef igAttrStackList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAttrStack::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igAttrStackList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

/* Returns igAttrStackList's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igAttrStackList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igAttrStack when needed and returns a new instance made in the given memory pool. */
igAttrStack* igAttrStack::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAttrStack*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igAttrStack (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igAttrStack::instantiateVtable() {
    igAttrStack* object = new (0) igAttrStack;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAttrStack by handing its arkRegister to the meta system (0x15E780). */
void igAttrStack::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAttrStack's meta object (base
   igNonRefCountedObjectStack, instance size 0x34; depends on igAttr and igAttr and
   igRenderPackage). */
igObjectRef igAttrStack::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAttr::registerClass, igAttr::registerClass, igRenderPackage::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igNonRefCountedObjectStack::arkRegister,
                                     igNonRefCountedObjectStack::getStaticMeta, getClassMeta,
                                     "igAttrStack", 0x34, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igAttrStack's meta object, registering the class first when it is not registered yet. */
igMetaObject* igAttrStack::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igAttrStack_k_default;
igMetaField* igAttrStack_k_cachedOverride;
igMetaField* igAttrStack_k_popProc;
igMetaField* igAttrStack_k_hasChangedFromLastIncrementalFlush;
igMetaField* igAttrStack_k_lastIncrementalFlushedAttr;
igMetaField* igAttrStack_k_hasChangedFromRoot;
igMetaField* igAttrStack_k_lastFlushedAttr;
igMetaField* igAttrStack_k_cachedRenderPackage;

/* Adds igAttrStack's own meta-fields after the inherited ones, in order: `_default` (igAttr
   reference), `_cachedOverride` (int), `_popProc` (raw pointer),
   `_hasChangedFromLastIncrementalFlush` (bool), `_lastIncrementalFlushedAttr` (igAttr reference),
   `_hasChangedFromRoot` (bool), `_lastFlushedAttr` (igAttr reference), `_cachedRenderPackage`
   (igRenderPackage reference). */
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

/* Registers igAttrSet when needed and returns a new instance made in the given memory pool. */
igAttrSet* igAttrSet::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAttrSet*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igAttrSet (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igAttrSet::instantiateVtable() {
    igAttrSet* object = new (0) igAttrSet;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAttrSet by handing its arkRegister to the meta system (0x15E780). */
void igAttrSet::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAttrSet's meta object (base igGroup,
   instance size 0x28; depends on igAttrList). */
igObjectRef igAttrSet::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAttrList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igGroup::arkRegister, igGroup::getStaticMeta, getClassMeta,
                                     "igAttrSet", 0x28, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

/* Returns igAttrSet's meta object, registering the class first when it is not registered yet. */
igMetaObject* igAttrSet::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igAttrSet_k_attributes;
igMetaField* igAttrSet_k_trigger;

/* Adds igAttrSet's own meta-fields after the inherited ones, in order: `_attributes` (igAttrList
   reference), `_trigger` (bool). */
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

/* Builds a throwaway igAppearanceList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igAppearanceList::instantiateVtable() {
    igAppearanceList* object = new (0) igAppearanceList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAppearanceList by handing its arkRegister to the meta system (0x15E780). */
void igAppearanceList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAppearanceList's meta object (base
   igObjectList, instance size 0x14; depends on igAppearance). */
igObjectRef igAppearanceList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAppearance::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igAppearanceList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

/* Returns igAppearanceList's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igAppearanceList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igAppearance when needed and returns a new instance made in the given memory pool. */
igAppearance* igAppearance::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAppearance*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igAppearance (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igAppearance::instantiateVtable() {
    igAppearance* object = new (0) igAppearance;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAppearance by handing its arkRegister to the meta system (0x15E780). */
void igAppearance::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAppearance's meta object (base
   igNamedObject, instance size 0x20; depends on igSkin and igSkinList and
   igModelViewMatrixBoneSelectList and igStringObjList and igNodeList). */
igObjectRef igAppearance::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igSkin::registerClass, igSkinList::registerClass, igModelViewMatrixBoneSelectList::registerClass, igStringObjList::registerClass, igNodeList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta, "igAppearance",
                                     0x20, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

/* Returns igAppearance's meta object, registering the class first when it is not registered yet. */
igMetaObject* igAppearance::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igAppearance_k_skin;
igMetaField* igAppearance_k_attachedSkins;
igMetaField* igAppearance_k_attachedGraphs;
igMetaField* igAppearance_k_segmentOverrideNameList;
igMetaField* igAppearance_k_segmentOverrideGraphList;

/* Adds igAppearance's own meta-fields after the inherited ones, in order: `_skin` (igSkin
   reference), `_attachedSkins` (igSkinList reference), `_attachedGraphs`
   (igModelViewMatrixBoneSelectList reference), `_segmentOverrideNameList` (igStringObjList
   reference), `_segmentOverrideGraphList` (igNodeList reference). */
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

/* Registers igAnimationSystem by handing its arkRegister to the meta system (0x15E780). */
void igAnimationSystem::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAnimationSystem's meta object (base
   igNamedObject, instance size 0x10, abstract; depends on igAnimationHierarchy). */
igObjectRef igAnimationSystem::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationHierarchy::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(true, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta,
                                     "igAnimationSystem", 0x10, NULL, NULL, arkRegisterFields,
                                     NULL, dependencies);
    return list;
}

/* Returns igAnimationSystem's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igAnimationSystem::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igAnimationSystem_k_animHierarchy;

/* Adds igAnimationSystem's own meta-fields after the inherited ones, in order: `_animHierarchy`
   (igAnimationHierarchy reference). */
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

/* Registers igAnimationStatePool when needed and returns a new instance made in the given memory
   pool. */
igAnimationStatePool* igAnimationStatePool::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAnimationStatePool*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igAnimationStatePool (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igAnimationStatePool::instantiateVtable() {
    igAnimationStatePool* object = new (0) igAnimationStatePool;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAnimationStatePool by handing its arkRegister to the meta system (0x15E780). */
void igAnimationStatePool::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAnimationStatePool's meta object (base
   igObjectPool, instance size 0x20; depends on igAnimationState). */
igObjectRef igAnimationStatePool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationState::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igObjectPool::arkRegister,
                                     igObjectPool::getStaticMeta, getClassMeta,
                                     "igAnimationStatePool", 0x20, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}

/* Returns igAnimationStatePool's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igAnimationStatePool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igAnimationStateList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igAnimationStateList::instantiateVtable() {
    igAnimationStateList* object = new (0) igAnimationStateList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAnimationStateList by handing its arkRegister to the meta system (0x15E780). */
void igAnimationStateList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAnimationStateList's meta object (base
   igObjectList, instance size 0x14; depends on igAnimationState). */
igObjectRef igAnimationStateList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationState::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igAnimationStateList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}

/* Returns igAnimationStateList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igAnimationStateList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

/* Registers igAnimationState when needed and returns a new instance made in the given memory
   pool. */
igAnimationState* igAnimationState::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAnimationState*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igAnimationState (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igAnimationState::instantiateVtable() {
    igAnimationState* object = new (0) igAnimationState;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAnimationState by handing its arkRegister to the meta system (0x15E780). */
void igAnimationState::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAnimationState's meta object (base
   igObject, instance size 0x98; depends on igAnimation). */
igObjectRef igAnimationState::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimation::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igAnimationState", 0x98, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igAnimationState's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igAnimationState::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

/* Adds igAnimationState's own meta-fields after the inherited ones, in order: `_animation`
   (igAnimation reference), `_combineMode` (enum), `_transitionMode` (enum), `_status` (enum),
   `_baseState` (igAnimationState reference), `_new` (bool), `_currentBlendRatio` (float),
   `_localTime` (long), `_baseTransitionTime` (long), `_timeScale` (float), `_timeBias` (long),
   `_blendStartTime` (long), `_blendStartRatio` (float), `_blendRatioRange` (float),
   `_blendDuration` (long), `_animationStartTime` (long), `_cachedCycleTime` (long),
   `_cachedCycleNumber` (unsigned long), `_cycleMatchTargetState` (igAnimationState reference),
   `_isCycleMatchTarget` (bool), `_cycleMatchDisable` (bool), `_manualCycleMatch` (bool),
   `_cycleMatchBaseDuration` (long), `_cycleMatchDurationRange` (long),
   `_cycleMatchTargetDuration` (long). */
void igAnimationState::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_00128E30, func_00128E30, func_00128E30, func_0011EDB0, func_0012FF10, ig_float_meta_field_instantiate_from_pool, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, ig_float_meta_field_instantiate_from_pool, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, ig_float_meta_field_instantiate_from_pool, ig_float_meta_field_instantiate_from_pool, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, func_001173B0, func_0011EDB0, func_0012FF10, func_0012FF10, func_0012FF10, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, (igMetaFieldFactory)igLongMetaField::instantiateFromPool};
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

/* Registers igAnimationHierarchy by handing its arkRegister to the meta system (0x15E780). */
void igAnimationHierarchy::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAnimationHierarchy's meta object (base
   igNamedObject, instance size 0x10, abstract). */
igObjectRef igAnimationHierarchy::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(true, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta,
                                     "igAnimationHierarchy", 0x10, NULL, NULL, arkRegisterFields,
                                     NULL, NULL);
    return list;
}

/* Returns igAnimationHierarchy's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igAnimationHierarchy::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igAnimationHierarchy_k_boneTranslationArray;

/* Adds igAnimationHierarchy's own meta-fields after the inherited ones, in order:
   `_boneTranslationArray` (memory reference). */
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

/* Builds a throwaway igAnimationModifierList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igAnimationModifierList::instantiateVtable() {
    igAnimationModifierList* object = new (0) igAnimationModifierList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAnimationModifierList by handing its arkRegister to the meta system (0x15E780). */
void igAnimationModifierList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAnimationModifierList's meta object
   (base igObjectList, instance size 0x14; depends on igAnimationModifier). */
igObjectRef igAnimationModifierList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationModifier::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igAnimationModifierList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}

/* Returns igAnimationModifierList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igAnimationModifierList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

igAnimationModifier* ig_animation_modifier_instantiate_from_pool(igMemoryPool* pool) {
    igAnimationModifier::registerClass();
    return (igAnimationModifier*)func_0015D620(igAnimationModifier::_Meta, pool);
}

/* Builds a throwaway igAnimationModifier (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igAnimationModifier::instantiateVtable() {
    igAnimationModifier* object = new (0) igAnimationModifier;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAnimationModifier by handing its arkRegister to the meta system (0x15E780). */
void igAnimationModifier::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAnimationModifier's meta object (base
   igObject, instance size 0x14; depends on igTransform). */
igObjectRef igAnimationModifier::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igTransform::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igAnimationModifier", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igAnimationModifier's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igAnimationModifier::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igAnimationModifier_k_boneIndex;
igMetaField* igAnimationModifier_k_transform;
igMetaField* igAnimationModifier_k_type;

/* Adds igAnimationModifier's own meta-fields after the inherited ones, in order: `_boneIndex`
   (int), `_transform` (igTransform reference), `_type` (enum). */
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

/* Builds a throwaway igAnimationDatabase (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igAnimationDatabase::instantiateVtable() {
    igAnimationDatabase* object = new (0) igAnimationDatabase;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAnimationDatabase by handing its arkRegister to the meta system (0x15E780). */
void igAnimationDatabase::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAnimationDatabase's meta object (base
   igInfo, instance size 0x28; depends on igSkeletonList and igAnimationList and igSkinList and
   igAppearanceList and igAnimationCombinerList). */
igObjectRef igAnimationDatabase::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igSkeletonList::registerClass, igAnimationList::registerClass, igSkinList::registerClass, igAppearanceList::registerClass, igAnimationCombinerList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igInfo::arkRegister, igInfo::getStaticMeta,
                                     getClassMeta, "igAnimationDatabase", 0x28, instantiateVtable,
                                     NULL, arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igAnimationDatabase's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igAnimationDatabase::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igAnimationDatabase_k_skeletonList;
igMetaField* igAnimationDatabase_k_animationList;
igMetaField* igAnimationDatabase_k_skinList;
igMetaField* igAnimationDatabase_k_appearanceList;
igMetaField* igAnimationDatabase_k_combinerList;

/* Adds igAnimationDatabase's own meta-fields after the inherited ones, in order: `_skeletonList`
   (igSkeletonList reference), `_animationList` (igAnimationList reference), `_skinList`
   (igSkinList reference), `_appearanceList` (igAppearanceList reference), `_combinerList`
   (igAnimationCombinerList reference). */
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

/* Registers igAnimationCombinerBoneInfoPool when needed and returns a new instance made in the
   given memory pool. */
igAnimationCombinerBoneInfoPool* igAnimationCombinerBoneInfoPool::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAnimationCombinerBoneInfoPool*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igAnimationCombinerBoneInfoPool (no pool), reads its vtable pointer at the
   core's vtable-pointer offset, deletes the object and returns the vtable. */
void* igAnimationCombinerBoneInfoPool::instantiateVtable() {
    igAnimationCombinerBoneInfoPool* object = new (0) igAnimationCombinerBoneInfoPool;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAnimationCombinerBoneInfoPool by handing its arkRegister to the meta system
   (0x15E780). */
void igAnimationCombinerBoneInfoPool::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAnimationCombinerBoneInfoPool's meta
   object (base igObjectPool, instance size 0x20; depends on igAnimationCombinerBoneInfo). */
igObjectRef igAnimationCombinerBoneInfoPool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationCombinerBoneInfo::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igObjectPool::arkRegister,
                                     igObjectPool::getStaticMeta, getClassMeta,
                                     "igAnimationCombinerBoneInfoPool", 0x20, instantiateVtable,
                                     NULL, NULL, NULL, dependencies);
    return list;
}

/* Returns igAnimationCombinerBoneInfoPool's meta object, registering the class first when it is
   not registered yet. */
igMetaObject* igAnimationCombinerBoneInfoPool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igAnimationCombinerBoneInfoListList (no pool), reads its vtable pointer at
   the core's vtable-pointer offset, deletes the object and returns the vtable. */
void* igAnimationCombinerBoneInfoListList::instantiateVtable() {
    igAnimationCombinerBoneInfoListList* object = new (0) igAnimationCombinerBoneInfoListList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAnimationCombinerBoneInfoListList by handing its arkRegister to the meta system
   (0x15E780). */
void igAnimationCombinerBoneInfoListList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAnimationCombinerBoneInfoListList's
   meta object (base igObjectList, instance size 0x14; depends on
   igAnimationCombinerBoneInfoList). */
igObjectRef igAnimationCombinerBoneInfoListList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationCombinerBoneInfoList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igAnimationCombinerBoneInfoListList", 0x14,
                                     instantiateVtable, NULL, NULL, NULL, dependencies);
    return list;
}

/* Returns igAnimationCombinerBoneInfoListList's meta object, registering the class first when it
   is not registered yet. */
igMetaObject* igAnimationCombinerBoneInfoListList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igAnimationCombinerBoneInfoList when needed and returns a new instance made in the
   given memory pool. */
igAnimationCombinerBoneInfoList* igAnimationCombinerBoneInfoList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAnimationCombinerBoneInfoList*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igAnimationCombinerBoneInfoList (no pool), reads its vtable pointer at the
   core's vtable-pointer offset, deletes the object and returns the vtable. */
void* igAnimationCombinerBoneInfoList::instantiateVtable() {
    igAnimationCombinerBoneInfoList* object = new (0) igAnimationCombinerBoneInfoList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAnimationCombinerBoneInfoList by handing its arkRegister to the meta system
   (0x15E780). */
void igAnimationCombinerBoneInfoList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAnimationCombinerBoneInfoList's meta
   object (base igObjectList, instance size 0x14; depends on igAnimationCombinerBoneInfo). */
igObjectRef igAnimationCombinerBoneInfoList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationCombinerBoneInfo::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igAnimationCombinerBoneInfoList", 0x14, instantiateVtable,
                                     NULL, NULL, NULL, dependencies);
    return list;
}

/* Returns igAnimationCombinerBoneInfoList's meta object, registering the class first when it is
   not registered yet. */
igMetaObject* igAnimationCombinerBoneInfoList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igAnimationCombinerBoneInfo when needed and returns a new instance made in the given
   memory pool. */
igAnimationCombinerBoneInfo* igAnimationCombinerBoneInfo::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAnimationCombinerBoneInfo*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igAnimationCombinerBoneInfo (no pool), reads its vtable pointer at the
   core's vtable-pointer offset, deletes the object and returns the vtable. */
void* igAnimationCombinerBoneInfo::instantiateVtable() {
    igAnimationCombinerBoneInfo* object = new (0) igAnimationCombinerBoneInfo;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAnimationCombinerBoneInfo by handing its arkRegister to the meta system (0x15E780). */
void igAnimationCombinerBoneInfo::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAnimationCombinerBoneInfo's meta object
   (base igObject, instance size 0x3C; depends on igAnimationState and igTransformSource). */
igObjectRef igAnimationCombinerBoneInfo::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationState::registerClass, igTransformSource::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igAnimationCombinerBoneInfo", 0x3C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igAnimationCombinerBoneInfo's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igAnimationCombinerBoneInfo::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igAnimationCombinerBoneInfo_k_animationState;
igMetaField* igAnimationCombinerBoneInfo_k_transformSource;
igMetaField* igAnimationCombinerBoneInfo_k_constantQuaternion;
igMetaField* igAnimationCombinerBoneInfo_k_constantTranslation;
igMetaField* igAnimationCombinerBoneInfo_k_priority;
igMetaField* igAnimationCombinerBoneInfo_k_useAnimationTranslation;
igMetaField* igAnimationCombinerBoneInfo_k_lastKeyframe;
igMetaField* igAnimationCombinerBoneInfo_k_reflect;

/* Adds igAnimationCombinerBoneInfo's own meta-fields after the inherited ones, in order:
   `_animationState` (igAnimationState reference), `_transformSource` (igTransformSource
   reference), `_constantQuaternion` (igVec4f), `_constantTranslation` (igVec3f), `_priority`
   (int), `_useAnimationTranslation` (bool), `_lastKeyframe` (int), `_reflect` (int). */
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

/* Builds a throwaway igAnimationCombinerList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igAnimationCombinerList::instantiateVtable() {
    igAnimationCombinerList* object = new (0) igAnimationCombinerList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAnimationCombinerList by handing its arkRegister to the meta system (0x15E780). */
void igAnimationCombinerList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAnimationCombinerList's meta object
   (base igObjectList, instance size 0x14; depends on igAnimationCombiner). */
igObjectRef igAnimationCombinerList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationCombiner::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igAnimationCombinerList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}

/* Returns igAnimationCombinerList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igAnimationCombinerList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igAnimationCombiner when needed and returns a new instance made in the given memory
   pool. */
igAnimationCombiner* igAnimationCombiner::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAnimationCombiner*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igAnimationCombiner (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igAnimationCombiner::instantiateVtable() {
    igAnimationCombiner* object = new (0) igAnimationCombiner;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAnimationCombiner by handing its arkRegister to the meta system (0x15E780). */
void igAnimationCombiner::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAnimationCombiner's meta object (base
   igAnimationSystem, instance size 0x40; depends on igAnimationCombinerBoneInfoListList and
   igIntList and igAnimationStateList). */
igObjectRef igAnimationCombiner::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationCombinerBoneInfoListList::registerClass, igIntList::registerClass, igAnimationStateList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igAnimationSystem::arkRegister, igAnimationSystem::getStaticMeta, getClassMeta,
                                     "igAnimationCombiner", 0x40, instantiateVtable, NULL, arkRegisterFields, func_001F8ED0,
                                     dependencies);
    return list;
}

/* Returns igAnimationCombiner's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igAnimationCombiner::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igAnimationSystem's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igAnimationSystem::getStaticMeta() {
    return _Meta;
}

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

/* Adds igAnimationCombiner's own meta-fields after the inherited ones, in order:
   `_boneInfoListList` (igAnimationCombinerBoneInfoListList reference), `_boneInfoListBase`
   (igIntList reference), `_animationStateList` (igAnimationStateList reference),
   `_resultQuaternionArray` (memory reference), `_animationCacheMatrixArray` (memory reference),
   `_cacheTime` (long), `_cacheValid` (bool), `_hierarchyUpdated` (bool), `_boneMatrixArray`
   (memory reference), `_blendMatrixArray` (memory reference). */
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

void func_001F8ED0() {
    func_001FCAC0();
}

void func_001F8EE0() {
    func_001FCB80();
}

/* Builds a throwaway igAnimationBindingList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igAnimationBindingList::instantiateVtable() {
    igAnimationBindingList* object = new (0) igAnimationBindingList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAnimationBindingList by handing its arkRegister to the meta system (0x15E780). */
void igAnimationBindingList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAnimationBindingList's meta object
   (base igObjectList, instance size 0x14; depends on igAnimationBinding). */
igObjectRef igAnimationBindingList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationBinding::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igAnimationBindingList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}

/* Returns igAnimationBindingList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igAnimationBindingList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igAnimationBinding when needed and returns a new instance made in the given memory
   pool. */
igAnimationBinding* igAnimationBinding::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAnimationBinding*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igAnimationBinding (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igAnimationBinding::instantiateVtable() {
    igAnimationBinding* object = new (0) igAnimationBinding;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAnimationBinding by handing its arkRegister to the meta system (0x15E780). */
void igAnimationBinding::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAnimationBinding's meta object (base
   igObject, instance size 0x1C; depends on igAnimationHierarchy and igIntList and igBitMask). */
igObjectRef igAnimationBinding::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationHierarchy::registerClass, igIntList::registerClass, igBitMask::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igAnimationBinding", 0x1C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igAnimationBinding's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igAnimationBinding::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igAnimationBinding_k_hierarchy;
igMetaField* igAnimationBinding_k_boneTrackIdxArray;
igMetaField* igAnimationBinding_k_bindCount;
igMetaField* igAnimationBinding_k_chainSwapList;
igMetaField* igAnimationBinding_k_reflectTrack;

/* Adds igAnimationBinding's own meta-fields after the inherited ones, in order: `_hierarchy`
   (igAnimationHierarchy reference), `_boneTrackIdxArray` (memory reference), `_bindCount` (int),
   `_chainSwapList` (igIntList reference), `_reflectTrack` (igBitMask reference). */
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

/* Builds a throwaway igAnimationList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igAnimationList::instantiateVtable() {
    igAnimationList* object = new (0) igAnimationList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAnimationList by handing its arkRegister to the meta system (0x15E780). */
void igAnimationList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAnimationList's meta object (base
   igObjectList, instance size 0x14; depends on igAnimation). */
igObjectRef igAnimationList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimation::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igAnimationList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

/* Returns igAnimationList's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igAnimationList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igAnimation* ig_animation_instantiate_from_pool(igMemoryPool* pool) {
    igAnimation::registerClass();
    return (igAnimation*)func_0015D620(igAnimation::_Meta, pool);
}

/* Builds a throwaway igAnimation (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igAnimation::instantiateVtable() {
    igAnimation* object = new (0) igAnimation;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAnimation by handing its arkRegister to the meta system (0x15E780). */
void igAnimation::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAnimation's meta object (base
   igNamedObject, instance size 0x40; depends on igAnimationBindingList and igAnimationTrackList
   and igAnimationTransitionDefinitionList and igBitMask). */
igObjectRef igAnimation::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationBindingList::registerClass, igAnimationTrackList::registerClass, igAnimationTransitionDefinitionList::registerClass, igBitMask::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta, "igAnimation",
                                     0x40, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

/* Returns igAnimation's meta object, registering the class first when it is not registered yet. */
igMetaObject* igAnimation::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igAnimation_k_priority;
igMetaField* igAnimation_k_bindingList;
igMetaField* igAnimation_k_trackList;
igMetaField* igAnimation_k_transitionList;
igMetaField* igAnimation_k_keyFrameTimeOffset;
igMetaField* igAnimation_k_startTime;
igMetaField* igAnimation_k_duration;
igMetaField* igAnimation_k_useAnimationTransBoolArray;

/* Adds igAnimation's own meta-fields after the inherited ones, in order: `_priority` (int),
   `_bindingList` (igAnimationBindingList reference), `_trackList` (igAnimationTrackList
   reference), `_transitionList` (igAnimationTransitionDefinitionList reference),
   `_keyFrameTimeOffset` (long), `_startTime` (long), `_duration` (long),
   `_useAnimationTransBoolArray` (igBitMask reference). */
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

/* Builds a throwaway igAnimationTransitionDefinitionList (no pool), reads its vtable pointer at
   the core's vtable-pointer offset, deletes the object and returns the vtable. */
void* igAnimationTransitionDefinitionList::instantiateVtable() {
    igAnimationTransitionDefinitionList* object = new (0) igAnimationTransitionDefinitionList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAnimationTransitionDefinitionList by handing its arkRegister to the meta system
   (0x15E780). */
void igAnimationTransitionDefinitionList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAnimationTransitionDefinitionList's
   meta object (base igObjectList, instance size 0x14; depends on
   igAnimationTransitionDefinition). */
igObjectRef igAnimationTransitionDefinitionList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationTransitionDefinition::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igAnimationTransitionDefinitionList", 0x14,
                                     instantiateVtable, NULL, NULL, NULL, dependencies);
    return list;
}

/* Returns igAnimationTransitionDefinitionList's meta object, registering the class first when it
   is not registered yet. */
igMetaObject* igAnimationTransitionDefinitionList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igAnimationTransitionDefinition (no pool), reads its vtable pointer at the
   core's vtable-pointer offset, deletes the object and returns the vtable. */
void* igAnimationTransitionDefinition::instantiateVtable() {
    igAnimationTransitionDefinition* object = new (0) igAnimationTransitionDefinition;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAnimationTransitionDefinition by handing its arkRegister to the meta system
   (0x15E780). */
void igAnimationTransitionDefinition::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAnimationTransitionDefinition's meta
   object (base igObject, instance size 0x14; depends on igAnimation and
   igAnimationTransitionPointList and igAnimationTransitionParams). */
igObjectRef igAnimationTransitionDefinition::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimation::registerClass, igAnimationTransitionPointList::registerClass, igAnimationTransitionParams::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igAnimationTransitionDefinition", 0x14, instantiateVtable,
                                     NULL, arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igAnimationTransitionDefinition's meta object, registering the class first when it is
   not registered yet. */
igMetaObject* igAnimationTransitionDefinition::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igAnimationTransitionDefinition_k_baseAnimation;
igMetaField* igAnimationTransitionDefinition_k_transitionPointList;
igMetaField* igAnimationTransitionDefinition_k_params;

/* Adds igAnimationTransitionDefinition's own meta-fields after the inherited ones, in order:
   `_baseAnimation` (igAnimation reference), `_transitionPointList`
   (igAnimationTransitionPointList reference), `_params` (igAnimationTransitionParams reference). */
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

/* Builds a throwaway igAnimationTransitionPointList (no pool), reads its vtable pointer at the
   core's vtable-pointer offset, deletes the object and returns the vtable. */
void* igAnimationTransitionPointList::instantiateVtable() {
    igAnimationTransitionPointList* object = new (0) igAnimationTransitionPointList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAnimationTransitionPointList by handing its arkRegister to the meta system
   (0x15E780). */
void igAnimationTransitionPointList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAnimationTransitionPointList's meta
   object (base igObjectList, instance size 0x14; depends on igAnimationTransitionPoint). */
igObjectRef igAnimationTransitionPointList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationTransitionPoint::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igAnimationTransitionPointList", 0x14, instantiateVtable,
                                     NULL, NULL, NULL, dependencies);
    return list;
}

/* Returns igAnimationTransitionPointList's meta object, registering the class first when it is
   not registered yet. */
igMetaObject* igAnimationTransitionPointList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igAnimationTransitionPoint (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igAnimationTransitionPoint::instantiateVtable() {
    igAnimationTransitionPoint* object = new (0) igAnimationTransitionPoint;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAnimationTransitionPoint by handing its arkRegister to the meta system (0x15E780). */
void igAnimationTransitionPoint::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAnimationTransitionPoint's meta object
   (base igObject, instance size 0x18; depends on igAnimationTransitionParams). */
igObjectRef igAnimationTransitionPoint::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationTransitionParams::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igAnimationTransitionPoint", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igAnimationTransitionPoint's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igAnimationTransitionPoint::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igAnimationTransitionPoint_k_transitionTime;
igMetaField* igAnimationTransitionPoint_k_transitionParams;

/* Adds igAnimationTransitionPoint's own meta-fields after the inherited ones, in order:
   `_transitionTime` (long), `_transitionParams` (igAnimationTransitionParams reference). */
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

/* Builds a throwaway igAnimationTransitionParams (no pool), reads its vtable pointer at the
   core's vtable-pointer offset, deletes the object and returns the vtable. */
void* igAnimationTransitionParams::instantiateVtable() {
    igAnimationTransitionParams* object = new (0) igAnimationTransitionParams;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAnimationTransitionParams by handing its arkRegister to the meta system (0x15E780). */
void igAnimationTransitionParams::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAnimationTransitionParams's meta object
   (base igObject, instance size 0x20). */
igObjectRef igAnimationTransitionParams::arkRegister() {
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igAnimationTransitionParams", 0x20, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igAnimationTransitionParams's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igAnimationTransitionParams::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igAnimationTransitionParams_k_startRatio;
igMetaField* igAnimationTransitionParams_k_endRatio;
igMetaField* igAnimationTransitionParams_k_duration;
igMetaField* igAnimationTransitionParams_k_targetStartTime;

/* Adds igAnimationTransitionParams's own meta-fields after the inherited ones, in order:
   `_startRatio` (float), `_endRatio` (float), `_duration` (long), `_targetStartTime` (long). */
void igAnimationTransitionParams::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {ig_float_meta_field_instantiate_from_pool, ig_float_meta_field_instantiate_from_pool, (igMetaFieldFactory)igLongMetaField::instantiateFromPool, (igMetaFieldFactory)igLongMetaField::instantiateFromPool};
    static const char* names[] = {"_startRatio", "_endRatio", "_duration", "_targetStartTime"};
    static igMetaField** slots[] = {&igAnimationTransitionParams_k_startRatio, &igAnimationTransitionParams_k_endRatio, &igAnimationTransitionParams_k_duration, &igAnimationTransitionParams_k_targetStartTime};
    static int offsets[] = {0x8, 0xC, 0x10, 0x18};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 4);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Builds a throwaway igAnimationTrackList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igAnimationTrackList::instantiateVtable() {
    igAnimationTrackList* object = new (0) igAnimationTrackList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAnimationTrackList by handing its arkRegister to the meta system (0x15E780). */
void igAnimationTrackList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAnimationTrackList's meta object (base
   igObjectList, instance size 0x14; depends on igAnimationTrack). */
igObjectRef igAnimationTrackList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationTrack::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igAnimationTrackList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}

/* Returns igAnimationTrackList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igAnimationTrackList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igAnimationTrack (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igAnimationTrack::instantiateVtable() {
    igAnimationTrack* object = new (0) igAnimationTrack;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAnimationTrack by handing its arkRegister to the meta system (0x15E780). */
void igAnimationTrack::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAnimationTrack's meta object (base
   igNamedObject, instance size 0x2C; depends on igTransformSource). */
igObjectRef igAnimationTrack::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igTransformSource::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igNamedObject::arkRegister,
                                     igNamedObject::getStaticMeta, getClassMeta,
                                     "igAnimationTrack", 0x2C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igAnimationTrack's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igAnimationTrack::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igAnimationTrack_k_source;
igMetaField* igAnimationTrack_k_constantQuaternion;
igMetaField* igAnimationTrack_k_constantTranslation;

/* Adds igAnimationTrack's own meta-fields after the inherited ones, in order: `_source`
   (igTransformSource reference), `_constantQuaternion` (igVec4f), `_constantTranslation`
   (igVec3f). */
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

/* Builds a throwaway igActorInfo (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igActorInfo::instantiateVtable() {
    igActorInfo* object = new (0) igActorInfo;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igActorInfo by handing its arkRegister to the meta system (0x15E780). */
void igActorInfo::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igActorInfo's meta object (base igInfo,
   instance size 0x28; depends on igActor and igActorList and igAnimationDatabase and
   igAnimationCombinerList and igAppearanceList). */
igObjectRef igActorInfo::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igActor::registerClass, igActorList::registerClass, igAnimationDatabase::registerClass, igAnimationCombinerList::registerClass, igAppearanceList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igInfo::arkRegister, igInfo::getStaticMeta,
                                     getClassMeta, "igActorInfo", 0x28, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igActorInfo's meta object, registering the class first when it is not registered yet. */
igMetaObject* igActorInfo::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igActorInfo_k_actor;
igMetaField* igActorInfo_k_actorList;
igMetaField* igActorInfo_k_animationDatabase;
igMetaField* igActorInfo_k_combinerList;
igMetaField* igActorInfo_k_appearanceList;

/* Adds igActorInfo's own meta-fields after the inherited ones, in order: `_actor` (igActor
   reference), `_actorList` (igActorList reference), `_animationDatabase` (igAnimationDatabase
   reference), `_combinerList` (igAnimationCombinerList reference), `_appearanceList`
   (igAppearanceList reference). */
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

/* Builds a throwaway igActorList (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igActorList::instantiateVtable() {
    igActorList* object = new (0) igActorList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igActorList by handing its arkRegister to the meta system (0x15E780). */
void igActorList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igActorList's meta object (base
   igObjectList, instance size 0x14; depends on igActor). */
igObjectRef igActorList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igActor::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igActorList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

/* Returns igActorList's meta object, registering the class first when it is not registered yet. */
igMetaObject* igActorList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igActor when needed and returns a new instance made in the given memory pool. */
igActor* igActor::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igActor*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igActor (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igActor::instantiateVtable() {
    igActor* object = new (0) igActor;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igActor by handing its arkRegister to the meta system (0x15E780). */
void igActor::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igActor's meta object (base igGroup,
   instance size 0x100; depends on igAnimationSystem and igAppearance and igAnimationDatabase and
   igAnimationModifierList). */
igObjectRef igActor::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAnimationSystem::registerClass, igAppearance::registerClass, igAnimationDatabase::registerClass, igAnimationModifierList::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igGroup::arkRegister, igGroup::getStaticMeta, getClassMeta,
                                     "igActor", 0x100, instantiateVtable, NULL, arkRegisterFields,
                                     NULL, dependencies);
    return list;
}

/* Returns igActor's meta object, registering the class first when it is not registered yet. */
igMetaObject* igActor::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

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

/* Adds igActor's own meta-fields after the inherited ones, in order: `_animationSystem`
   (igAnimationSystem reference), `_boneMatrixCacheArray` (memory reference),
   `_blendMatrixCacheArray` (memory reference), `_appearance` (igAppearance reference),
   `_animationDatabase` (igAnimationDatabase reference), `_modifierList` (igAnimationModifierList
   reference), `_transform` (igMatrix44f), `_forceActorCacheUse` (bool), `_actorCacheUsed` (bool),
   `_mvmWhenTraversed` (igMatrix44f), `_inverseViewWhenTraversed` (igMatrix44f), `_update` (bool),
   `_render` (bool). */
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

/* Builds a throwaway igPsx2EnvironmentMapShader (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igPsx2EnvironmentMapShader::instantiateVtable() {
    igPsx2EnvironmentMapShader* object = new (0) igPsx2EnvironmentMapShader;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igPsx2EnvironmentMapShader by handing its arkRegister to the meta system (0x15E780). */
void igPsx2EnvironmentMapShader::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igPsx2EnvironmentMapShader's meta object
   (base igEnvironmentMapShader2, instance size 0x7C; depends on igBlendFunctionAttr and
   igTexGenMatrixAttr and igMultiPassStateAttr). */
igObjectRef igPsx2EnvironmentMapShader::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igBlendFunctionAttr::registerClass, igTexGenMatrixAttr::registerClass, igMultiPassStateAttr::registerClass, NULL};
    func_001DDC30();
    igObjectRef list = func_0015E830(false, &_Meta, igEnvironmentMapShader2::arkRegister,
                                     igEnvironmentMapShader2::getStaticMeta, getClassMeta,
                                     "igPsx2EnvironmentMapShader", 0x7C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igEnvironmentMapShader2's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igEnvironmentMapShader2::getStaticMeta() {
    return _Meta;
}

igMetaField* igPsx2EnvironmentMapShader_k_envMapBlendFunc;
igMetaField* igPsx2EnvironmentMapShader_k_envMapTexGenMatrix;
igMetaField* igPsx2EnvironmentMapShader_k_multiPassEnable;

/* Adds igPsx2EnvironmentMapShader's own meta-fields after the inherited ones, in order:
   `_envMapBlendFunc` (igBlendFunctionAttr reference), `_envMapTexGenMatrix` (igTexGenMatrixAttr
   reference), `_multiPassEnable` (igMultiPassStateAttr reference). */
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

/* Returns the index of the track named name (an unnamed track compares as D_0042F108), or -1. */
int igAnimation::getTrackIndex(const char* name) {
    int i;
    int count = _trackList->_count;
    for (i = 0; i < count; i++) {
        const char* trackName = ((igAnimationTrack**)_trackList->_data)[i]->_name._string;
        if (strcmp(trackName ? trackName : D_0042F108, name) == 0) {
            return i;
        }
    }
    return -1;
}

/* Makes a binding for the hierarchy that maps each bone, by name, to a track index (-1 when
   absent); keeps it only when some bone was found, and returns the number found. */
int igAnimation::createBinding(igAnimationHierarchy* hierarchy, igAnimationBinding** binding) {
    igAnimationBinding* created = igAnimationBinding::instantiateFromPool(NULL);
    func_001FC970(created, hierarchy);
    int i;
    int count = hierarchy->vfunc58();
    int bound = 0;
    for (i = 0; i < count; i++) {
        int index = getTrackIndex(hierarchy->vfunc60(i));
        if (index != -1) {
            bound++;
        }
        created->_boneTrackIdxArray[i] = index;
    }
    if (bound) {
        created->_bindCount = bound;
        func_00161B00(_bindingList, created);
        *binding = created;
    } else {
        *binding = NULL;
    }
    igObjectRef::release(created);
    return bound;
}

/* Gives the animation's binding for the hierarchy, made on first use (createBinding), and
   returns its bound-bone count. */
int igAnimation::getBinding(igAnimationHierarchy* hierarchy, igAnimationBinding** binding) {
    igAnimationBinding* found = NULL;
    findBinding(hierarchy, &found);
    if (found) {
        *binding = found;
        return found->_bindCount;
    }
    return createBinding(hierarchy, binding);
}

/* Looks up the binding kept for the hierarchy in _bindingList, skipping bindings whose 0x18
   field is set (alch81); in assembly. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", findBinding__11igAnimationFP20igAnimationHierarchyPP18igAnimationBinding);

/* Stops driving the scale channel (bit 8) and drops its key list. */
void igTransformSequence1_5::vfunc108() {
    _drivenChannels &= ~8;
    _scaleList = NULL;
}

/* Returns scale key index, or NULL when the scale channel (bit 8) is not driven. */
igVec3f* igTransformSequence1_5::vfuncC0(int index) {
    if (_drivenChannels & 8) {
        return &((igVec3f*)_scaleList->_data)[index];
    }
    return NULL;
}

/* Stops driving the translation channel (bit 1) and drops its key list. */
void igTransformSequence1_5::vfunc104() {
    _drivenChannels &= ~1;
    _xlateList = NULL;
}

/* Returns the animation's length in nanoseconds. */
long igTransformSequence1_5::getAnimationDuration() {
    return _animationDuration;
}

/* Returns key index's time in nanoseconds, without a range check. */
long igTransformSequence1_5::vfuncD8(int index) {
    return ((long*)_timeListLong->_data)[index];
}

/* Returns translation key index, or NULL when the translation channel (bit 1) is not driven. */
igVec3f* igTransformSequence1_5::vfuncA0(int index) {
    if (_drivenChannels & 1) {
        return &((igVec3f*)_xlateList->_data)[index];
    }
    return NULL;
}

/* Returns the number of translation keys, 0 when the channel is not driven. */
int igTransformSequence1_5::vfunc9C() {
    if (_drivenChannels & 1) {
        return _xlateList->_count;
    }
    return 0;
}

/* Returns the number of scale keys, 0 when the channel is not driven. */
int igTransformSequence1_5::vfunc10C() {
    if (_drivenChannels & 8) {
        return _scaleList->_count;
    }
    return 0;
}

/* Returns the driven-channel mask (1 translation, 2 quaternion rotation, 4 Euler rotation, 8
   scale). */
unsigned char igTransformSequence1_5::getDrivenChannels() {
    return _drivenChannels;
}

#ifdef NON_MATCHING
extern "C" bool func_001FC970(igAnimationBinding* binding, igAnimationHierarchy* hierarchy) {
    int count = hierarchy->vfunc58();
    if (count == 0 || binding->_hierarchy) {
        return false;
    }
    binding->_hierarchy = hierarchy;
    binding->_boneTrackIdxArray = (int*)func_00160BA0(binding, count * 4);
    return true;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FC970);
#endif

#ifdef NON_MATCHING
/* A track's two reflect bits as a value from -1 to 2 (-1 without a reflect mask).
   Scheduling differs (see docs/hard-functions.md). */
extern "C" int func_001FCA40(igAnimationBinding* binding, int track) {
    int value;
    unsigned int index;
    unsigned int* bits;
    index = track * 2;
    igBitMask* mask = binding->_reflectTrack;
    if (!mask) {
        return -1;
    }
    bits = (unsigned int*)mask->_data;
    value = 0;
    if (bits[index >> 5] & (1 << (index & 31))) {
        value |= 1;
    }
    if (bits[(index + 1) >> 5] & (1 << ((index + 1) & 31))) {
        value |= 2;
    }
    return value - 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FCA40);
#endif

/* Creates the bone-info pool D_00473BC0 (reset mode off) and the animation-state pool
   D_00473BD8 in the module pool, releasing the previous ones. */
extern "C" void func_001FCAC0() {
    igMemoryPool* pool = func_001523F0();
    D_00473BC0.instantiate(pool);
    D_00473BC0->_resetMode = false;
    pool = func_001523F0();
    D_00473BD8.instantiate(pool);
}

extern "C" void func_001FCB80() {
    D_00473BC0 = NULL;
    D_00473BD8 = NULL;
}

#ifdef NON_MATCHING
/* hand: alch441. For each bone, walks the bone's infos from the top down to its base entry; past
   state's own info, the first info (above the best priority found so far) whose animation is
   the base animation of one of state's animation's transitions becomes the best. Returns that
   info's animation state and stores the transition in *transition. */
extern "C" igAnimationState* func_001FCC20(igAnimationCombiner* combiner, igAnimationState* state,
                                           igAnimationTransitionDefinition** transition) {
    int bone;
    int j;
    bool seen;
    igAnimationState* best;
    int bestPriority;
    bool found;
    bool matched;
    int k;
    igAnimationTransitionDefinitionList* transitions;
    igAnimationCombinerBoneInfoList* list;
    int base;
    igAnimationState* other;
    int priority;
    igAnimation* animation;
    int boneCount;

    boneCount = combiner->_animHierarchy->vfunc58();
    best = NULL;
    bestPriority = 0;
    found = false;
    transitions = state->_animation->_transitionList;
    for (bone = 0; bone < boneCount; bone++) {
        list = ((igAnimationCombinerBoneInfoList**)combiner->_boneInfoListList->_data)[bone];
        if (list->_count > 0) {
            base = ((int*)combiner->_boneInfoListBase->_data)[bone];
            seen = false;
            for (j = list->_count - 1; j >= base; j--) {
                other = ((igAnimationCombinerBoneInfo**)list->_data)[j]->_animationState;
                if (other == state) {
                    seen = true;
                } else if (seen) {
                    priority = ((igAnimationCombinerBoneInfo**)list->_data)[j]->_priority;
                    if (found && bestPriority >= priority) {
                        break;
                    }
                    animation = other->_animation;
                    matched = false;
                    for (k = 0; k < transitions->_count; k++) {
                        if (animation ==
                            ((igAnimationTransitionDefinition**)transitions->_data)[k]->_baseAnimation) {
                            matched = true;
                            *transition = ((igAnimationTransitionDefinition**)transitions->_data)[k];
                            bestPriority = priority;
                            best = other;
                            found = matched;
                            break;
                        }
                    }
                    if (matched) {
                        break;
                    }
                }
            }
        }
    }
    return best;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FCC20);
#endif

extern "C" void func_001FE500(igAnimationCombiner* combiner);

/* hand: alch459. For each bone of an igAnimationCombiner, marks finished every animation state
   below state's own info (walking the infos from the top down); then resets state's combine mode,
   drops its base state and calls func_001FE500. */
extern "C" void func_001FCD90(igAnimationCombiner* combiner, igAnimationState* state) {
    int boneCount;
    int bone;
    igAnimationCombinerBoneInfoList* list;
    int j;
    bool seen;
    igAnimationState* other;

    boneCount = combiner->_animHierarchy->vfunc58();
    for (bone = 0; bone < boneCount; bone++) {
        list = ((igAnimationCombinerBoneInfoList**)combiner->_boneInfoListList->_data)[bone];
        if (list->_count > 0) {
            seen = false;
            for (j = list->_count - 1; j >= 0; j--) {
                other = ((igAnimationCombinerBoneInfo**)list->_data)[j]->_animationState;
                if (other == state) {
                    seen = true;
                } else if (seen) {
                    other->_status = igAnimationState::kFinished;
                }
            }
        }
    }
    state->_combineMode = igAnimationState::kOverride;
    state->_baseState = NULL;
    func_001FE500(combiner);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FCE90);

#ifdef NON_MATCHING
extern "C" bool func_001FCE90(igAnimationCombiner* combiner, long time);
extern "C" void func_001DBED0(const igQuaternionf* q, igMatrix44f* m);
extern "C" void func_001DC0A0(igQuaternionf* out, const igQuaternionf* a, const igQuaternionf* b, float t);
/* The bone matrices at the traversal's time, cached: with one animation state, each bone's first
   bone info is sampled (when the state is new or playing); otherwise each bone starts from its
   base bone info and blends the later ones in by their states' blend ratios. */
igMatrix44f* igAnimationCombiner::vfunc58(igCommonTraversal* traversal, igActor* actor) {
    long time = traversal->vfunc60();
    int boneCount = _animHierarchy->vfunc58();
    if (_cacheValid && time == _cacheTime) {
        return _animationCacheMatrixArray;
    }
    if (!func_001FCE90(this, time)) {
        return _animationCacheMatrixArray;
    }
    if (_animationStateList->_count == 1) {
        int i;
        igMatrix44f* matrix;
        igAnimationState* state;
        igAnimationCombinerBoneInfo* info;
        igAnimationCombinerBoneInfoList* list;
        bool found;
        i = 0;
        do {
            list = ((igAnimationCombinerBoneInfoList**)_boneInfoListList->_data)[i];
            found = list->_count != 0;
            i++;
        } while (!found);
        state = ((igAnimationCombinerBoneInfo**)list->_data)[0]->_animationState;
        matrix = _animationCacheMatrixArray;
        if (state->_new || state->_status == igAnimationState::kPlaying) {
            for (i = 0; i < boneCount; i++, matrix++) {
                list = ((igAnimationCombinerBoneInfoList**)_boneInfoListList->_data)[i];
                if (list->_count > 0) {
                    info = ((igAnimationCombinerBoneInfo**)list->_data)[0];
                    if (info->_transformSource) {
                        int reflect;
                        if (!info->_useAnimationTranslation) {
                            info->_transformSource->vfunc60((igQuaternionf*)&info->_constantQuaternion, state->_localTime, &info->_lastKeyframe, 0);
                        } else {
                            info->_transformSource->vfunc68((igQuaternionf*)&info->_constantQuaternion, &info->_constantTranslation, state->_localTime, &info->_lastKeyframe, 0);
                        }
                        reflect = info->_reflect;
                        if (reflect != -1) {
                            info->_constantQuaternion.x = -info->_constantQuaternion.x;
                            info->_constantQuaternion.y = -info->_constantQuaternion.y;
                            info->_constantQuaternion.z = -info->_constantQuaternion.z;
                            info->_constantQuaternion[reflect] = -info->_constantQuaternion[reflect];
                        }
                    }
                    func_001DBED0((igQuaternionf*)&info->_constantQuaternion, matrix);
                    matrix->m[3][0] = info->_constantTranslation.x;
                    matrix->m[3][1] = info->_constantTranslation.y;
                    matrix->m[3][2] = info->_constantTranslation.z;
                }
            }
        }
        state->_new = false;
    } else {
        igAnimationCombinerBoneInfoList* list;
        int status;
        int j;
        igMatrix44f* matrix;
        igAnimationCombinerBoneInfo* other;
        int i;
        igAnimationCombinerBoneInfo* info;
        igAnimationState* state;
        int count;
        for (i = 0; i < boneCount; i++) {
            list = ((igAnimationCombinerBoneInfoList**)_boneInfoListList->_data)[i];
            count = list->_count;
            if (count > 0) {
                int reflect;
                j = ((int*)_boneInfoListBase->_data)[i];
                info = ((igAnimationCombinerBoneInfo**)list->_data)[j];
                state = info->_animationState;
                status = state->_status;
                state->_new = false;
                if (info->_transformSource && status == igAnimationState::kPlaying) {
                    if (!info->_useAnimationTranslation) {
                        info->_transformSource->vfunc5C((igQuaternionf*)&info->_constantQuaternion, state->_localTime);
                    } else {
                        info->_transformSource->vfunc64((igQuaternionf*)&info->_constantQuaternion, &info->_constantTranslation, state->_localTime);
                    }
                    reflect = info->_reflect;
                    if (reflect != -1) {
                        info->_constantQuaternion.x = -info->_constantQuaternion.x;
                        info->_constantQuaternion.y = -info->_constantQuaternion.y;
                        info->_constantQuaternion.z = -info->_constantQuaternion.z;
                        info->_constantQuaternion[reflect] = -info->_constantQuaternion[reflect];
                    }
                }
                j++;
                _resultQuaternionArray[i].set(info->_constantQuaternion.x, info->_constantQuaternion.y, info->_constantQuaternion.z, info->_constantQuaternion.w);
                matrix = &_animationCacheMatrixArray[i];
                matrix->m[3][0] = info->_constantTranslation.x;
                matrix->m[3][1] = info->_constantTranslation.y;
                matrix->m[3][2] = info->_constantTranslation.z;
                for (; j < count; j++) {
                    other = ((igAnimationCombinerBoneInfo**)list->_data)[j];
                    state = other->_animationState;
                    status = state->_status;
                    if (other->_transformSource) {
                        if (status == igAnimationState::kPlaying || (state->_new && status == igAnimationState::kPaused)) {
                            if (!other->_useAnimationTranslation) {
                                other->_transformSource->vfunc5C((igQuaternionf*)&other->_constantQuaternion, state->_localTime);
                            } else {
                                other->_transformSource->vfunc64((igQuaternionf*)&other->_constantQuaternion, &other->_constantTranslation, state->_localTime);
                            }
                            reflect = other->_reflect;
                            if (reflect != -1) {
                                other->_constantQuaternion.x = -other->_constantQuaternion.x;
                                other->_constantQuaternion.y = -other->_constantQuaternion.y;
                                other->_constantQuaternion.z = -other->_constantQuaternion.z;
                                other->_constantQuaternion[reflect] = -other->_constantQuaternion[reflect];
                            }
                        }
                    }
                    if (status != igAnimationState::kAwaitingTransitionPoint) {
                        float ratio = state->_currentBlendRatio;
                        float inverse;
                        func_001DC0A0((igQuaternionf*)&_resultQuaternionArray[i], (igQuaternionf*)&_resultQuaternionArray[i], (igQuaternionf*)&other->_constantQuaternion, ratio);
                        inverse = 1.0f - ratio;
                        matrix->m[3][0] = matrix->m[3][0] * inverse + ratio * other->_constantTranslation.x;
                        matrix->m[3][1] = matrix->m[3][1] * inverse + ratio * other->_constantTranslation.y;
                        matrix->m[3][2] = matrix->m[3][2] * inverse + ratio * other->_constantTranslation.z;
                    }
                    state->_new = false;
                }
                func_001DBED0((igQuaternionf*)&_resultQuaternionArray[i], matrix);
            }
        }
    }
    _cacheTime = time;
    _cacheValid = true;
    setHierarchyUpdated(false);
    return _animationCacheMatrixArray;
}
/* The update igActor's slot 0x8C runs through the animation system (slot 0x58), in assembly:
   brings the combiner to the traversal's time (func_001FCE90), then builds the bone and blend
   matrices from the result. */
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc58__19igAnimationCombinerFP17igCommonTraversalP7igActor);
#endif

/* Sets the _hierarchyUpdated flag. */
void igAnimationCombiner::setHierarchyUpdated(bool hierarchyUpdated) {
    _hierarchyUpdated = hierarchyUpdated;
}

/* igTransformSource's quaternion getters (slots 0x5C..0x68). The matrix local has no identity
   call, so it is raw storage and not a default-constructed igMatrix44f. */
extern "C" void func_001DBAC0(igQuaternionf* q, const igMatrix44f* m);
extern "C" void func_001DA0D0(const igMatrix44f* matrix, igVec3f* translation);

bool igTransformSource::vfunc64(igQuaternionf* q, igVec3f* t, long time) {
    float m[4][4];
    bool ok = vfunc54(*(igMatrix44f*)m, time);
    func_001DBAC0(q, (const igMatrix44f*)m);
    func_001DA0D0((const igMatrix44f*)m, t);
    return ok;
}

bool igTransformSource::vfunc5C(igQuaternionf* q, long time) {
    float m[4][4];
    bool ok = vfunc54(*(igMatrix44f*)m, time);
    func_001DBAC0(q, (const igMatrix44f*)m);
    return ok;
}

bool igTransformSource::vfunc68(igQuaternionf* q, igVec3f* t, long time, int* extra, int extra2) {
    float m[4][4];
    bool ok = vfunc58(*(igMatrix44f*)m, time, extra, extra2);
    func_001DBAC0(q, (const igMatrix44f*)m);
    func_001DA0D0((const igMatrix44f*)m, t);
    return ok;
}

bool igTransformSource::vfunc58(igMatrix44f& m, long time, int* extra, int extra2) {
    return vfunc54(m, time);
}

bool igTransformSource::vfunc60(igQuaternionf* q, long time, int* extra, int extra2) {
    float m[4][4];
    bool ok = vfunc58(*(igMatrix44f*)m, time, extra, extra2);
    func_001DBAC0(q, (const igMatrix44f*)m);
    return ok;
}

/* Returns the traversal's time: the user time when _userTimeState is set, else the global
   timer's elapsed time (D_00470B38 slot 0x60). */
long igTraversal::vfunc60() {
    if (_userTimeState) {
        return _timeLong;
    }
    return D_00470B38->vfunc60();
}

extern "C" igResult func_0015B640(igMemoryRefMetaField* field, igObject* object, unsigned int count,
                                  igMemoryPool* pool);
/* Sets the combiner's hierarchy: one bone info list per bone, the bone base list sized to the
   bone count, and the per-bone arrays (re)allocated; the cache matrices' last column cleared. */
extern "C" void func_001FDFB0(igAnimationCombiner* combiner, igAnimationHierarchy* hierarchy) {
    combiner->_animHierarchy = hierarchy;
    int boneCount = hierarchy->vfunc58();
    int blendCount = hierarchy->getJointCount();
    for (int i = 0; i < boneCount; i++) {
        igAnimationCombinerBoneInfoList* list = igAnimationCombinerBoneInfoList::instantiateFromPool(NULL);
        func_00161B00(combiner->_boneInfoListList, list);
        igObjectRef::release(list);
    }
    combiner->_boneInfoListBase->setCount(boneCount, sizeof(int));
    func_0015B640((igMemoryRefMetaField*)igAnimationCombiner_k_animationCacheMatrixArray, combiner, boneCount, g_default_mem_pool);
    func_0015B640((igMemoryRefMetaField*)igAnimationCombiner_k_resultQuaternionArray, combiner, boneCount, g_default_mem_pool);
    igMatrix44f* matrices = combiner->_animationCacheMatrixArray;
    for (int i = 0; i < boneCount; i++) {
        matrices->m[0][3] = 0.0f;
        matrices->m[1][3] = 0.0f;
        matrices->m[2][3] = 0.0f;
        matrices->m[3][3] = 1.0f;
        matrices++;
    }
    if (combiner->_boneMatrixArray) {
        func_00160D80(combiner, combiner->_boneMatrixArray);
        combiner->_boneMatrixArray = NULL;
    }
    if (combiner->_blendMatrixArray) {
        func_00160D80(combiner, combiner->_blendMatrixArray);
        combiner->_blendMatrixArray = NULL;
    }
    func_0015B640((igMemoryRefMetaField*)igAnimationCombiner_k_boneMatrixArray, combiner, boneCount, g_default_mem_pool);
    if (blendCount) {
        func_0015B640((igMemoryRefMetaField*)igAnimationCombiner_k_blendMatrixArray, combiner, blendCount, g_default_mem_pool);
    }
}

/* hand: alch437. After the base slot: every bone info with a transform source that does
   not use the animation's translation takes the hierarchy's bone translation as its
   constant one; then the bone and blend matrix arrays are allocated when missing. */
void igAnimationCombiner::vfunc40() {
    igObject::vfunc40();
    int boneCount = _animHierarchy->vfunc58();
    for (int i = 0; i < boneCount; i++) {
        igAnimationCombinerBoneInfoList* list = ((igAnimationCombinerBoneInfoList**)_boneInfoListList->_data)[i];
        for (int j = 0; j < list->_count; j++) {
            igAnimationCombinerBoneInfo* info = ((igAnimationCombinerBoneInfo**)list->_data)[j];
            if (info->_transformSource && !info->_useAnimationTranslation) {
                igVec3f* translation = &_animHierarchy->_boneTranslationArray[i];
                info->_constantTranslation.set(translation->x, translation->y, translation->z);
            }
        }
    }
    if (_animHierarchy) {
        int bones = _animHierarchy->vfunc58();
        int blends = _animHierarchy->getJointCount();
        if (bones) {
            if (!_boneMatrixArray) {
                func_0015B640((igMemoryRefMetaField*)igAnimationCombiner_k_boneMatrixArray, this, bones, g_default_mem_pool);
            }
            if (blends && !_blendMatrixArray) {
                func_0015B640((igMemoryRefMetaField*)igAnimationCombiner_k_blendMatrixArray, this, blends, g_default_mem_pool);
            }
        }
    }
}

void func_001FE350(igAnimationCombiner* combiner, igAnimationCombinerBoneInfo* info, int bone) {
    igAnimationCombinerBoneInfoList* list =
        ((igAnimationCombinerBoneInfoList**)combiner->_boneInfoListList->_data)[bone];
    int count = list->_count;
    int i;
    int priority;
    if (count == 0) {
        func_00161B00(list, info);
        combiner->_boneInfoListBase->set(bone, 0);
        combiner->_cacheValid = false;
        return;
    }
    priority = info->_priority;
    i = 0;
    do {
        if (((igAnimationCombinerBoneInfo**)list->_data)[i]->_priority > priority) {
            break;
        }
        i++;
    } while (i != count);
    if (i == count) {
        func_00161B00(list, info);
    } else {
        list->insert(i, info);
        igIntList* base = combiner->_boneInfoListBase;
        if (i <= ((int*)base->_data)[bone]) {
            base->set(bone, ((int*)base->_data)[bone] + 1);
            combiner->_cacheValid = false;
        }
    }
    if (info->_animationState->_combineMode == igAnimationState::kOverride) {
        igIntList* base = combiner->_boneInfoListBase;
        if (((int*)base->_data)[bone] < i) {
            base->set(bone, i);
            combiner->_cacheValid = false;
        }
    }
}

/* Rebuilds each bone's base index: the highest bone info above the first whose animation state
   overrides (combine mode kOverride), or 0 when none does; the cache is marked stale. */
extern "C" void func_001FE500(igAnimationCombiner* combiner) {
    int count = combiner->_boneInfoListList->_count;
    for (int i = 0; i < count; i++) {
        igAnimationCombinerBoneInfoList* list =
            ((igAnimationCombinerBoneInfoList**)combiner->_boneInfoListList->_data)[i];
        int j;
        bool found;
        found = false;
        for (j = list->_count - 1; j > 0; j--) {
            if (((igAnimationCombinerBoneInfo**)list->_data)[j]->_animationState->_combineMode ==
                igAnimationState::kOverride) {
                combiner->_boneInfoListBase->set(i, j);
                combiner->_cacheValid = false;
                found = true;
                break;
            }
        }
        if (!found) {
            combiner->_boneInfoListBase->set(i, 0);
            combiner->_cacheValid = false;
        }
    }
}

#ifdef NON_MATCHING
/* hand: alch443. Walks each bone's info list from the back; once the info of the given state has
   been passed, every earlier info's state that cycle-matches to it drops that target. */
extern "C" bool func_001FE5F0(igAnimationCombiner* combiner, igAnimationState* state) {
    int boneCount = combiner->_animHierarchy->vfunc58();
    for (int i = 0; i < boneCount; i++) {
        igAnimationCombinerBoneInfoList* list = ((igAnimationCombinerBoneInfoList**)combiner->_boneInfoListList->_data)[i];
        int count = list->_count;
        if (count > 0) {
            int j = count - 1;
            bool found = false;
            for (; j >= 0; j--) {
                igAnimationState* other = ((igAnimationCombinerBoneInfo**)list->_data)[j]->_animationState;
                if (other == state) {
                    found = true;
                } else if (found) {
                    igAnimationState* target = other->_cycleMatchTargetState;
                    if (target == state) {
                        other->_cycleMatchTargetState = NULL;
                    }
                }
            }
        }
    }
    return true;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FE5F0);
#endif

#ifdef NON_MATCHING
extern "C" bool func_001FE720(igAnimationCombiner* combiner, igAnimation* animation, int combineMode, int transitionMode, int status, int* priorities, bool nextPriority, igAnimationBinding* binding) {
    int priorityIndex = 0;
    int boneCount;
    igObjectPool* pool;
    igAnimationState* state;
    int i;

    combiner->_cacheValid = false;
    boneCount = combiner->_animHierarchy->vfunc58();
    if (combiner->_animationStateList->_count == 0) {
        combineMode = 0;
    }
    pool = D_00473BD8;
    if (pool->_freeIndex >= pool->_count) {
        func_0022AF20(pool, (igObject* (*)(igMemoryPool*))igAnimationState::instantiateFromPool);
    }
    state = ((igAnimationState**)pool->_data)[pool->_freeIndex++];
    state->_animation = animation;
    state->_combineMode = (igAnimationState::CombineMode)combineMode;
    state->_transitionMode = (igAnimationState::TransitionMode)transitionMode;
    state->_status = (igAnimationState::Status)status;
    state->_new = true;
    state->_blendStartTime = 0;
    func_00161B00(combiner->_animationStateList, state);
    for (i = 0; i < boneCount; i++) {
        int trackIndex = binding->_boneTrackIdxArray[i];
        igAnimationTrack* track = NULL;
        if (trackIndex != -1) {
            track = ((igAnimationTrack**)animation->_trackList->_data)[trackIndex];
        }
        if (track) {
            igObjectPool* infoPool = D_00473BC0;
            igAnimationCombinerBoneInfo* info;
            igTransformSource* source;
            if (infoPool->_freeIndex >= infoPool->_count) {
                func_0022AF20(infoPool, (igObject* (*)(igMemoryPool*))igAnimationCombinerBoneInfo::instantiateFromPool);
            }
            info = ((igAnimationCombinerBoneInfo**)infoPool->_data)[infoPool->_freeIndex++];
            source = track->_source;
            if (source) {
                unsigned int index = binding->_boneTrackIdxArray[i];
                igBitMask* mask = animation->_useAnimationTransBoolArray;
                int useTranslation;
                int priority;
                int reflect;
                if (mask) {
                    useTranslation = (((unsigned int*)mask->_data)[index >> 5] & (1 << (index & 31))) != 0;
                } else {
                    useTranslation = false;
                }
                priority = priorities[priorityIndex];
                info->_animationState = state;
                info->_transformSource = source;
                info->_priority = priority;
                info->_useAnimationTranslation = useTranslation;
                reflect = func_001FCA40(binding, i);
                if (reflect != -1) {
                    info->_reflect = reflect;
                }
                if (!useTranslation) {
                    igVec3f* translation = &combiner->_animHierarchy->_boneTranslationArray[i];
                    info->_constantTranslation.x = translation->x;
                    info->_constantTranslation.y = translation->y;
                    info->_constantTranslation.z = translation->z;
                }
            } else {
                unsigned int index = binding->_boneTrackIdxArray[i];
                igBitMask* mask = animation->_useAnimationTransBoolArray;
                igVec4f* quaternion = &track->_constantQuaternion;
                igVec3f* translation;
                bool useTranslation;
                int reflect;
                int priority;
                igVec4f reflected;
                if (mask) {
                    useTranslation = (((unsigned int*)mask->_data)[index >> 5] & (1 << (index & 31))) != 0;
                } else {
                    useTranslation = false;
                }
                if (useTranslation) {
                    translation = &((igAnimationTrack**)animation->_trackList->_data)[index]->_constantTranslation;
                } else {
                    translation = &combiner->_animHierarchy->_boneTranslationArray[i];
                }
                reflect = func_001FCA40(binding, i);
                if (reflect != -1) {
                    reflected = *quaternion;
                    quaternion = &reflected;
                    reflected.x = -reflected.x;
                    reflected.y = -reflected.y;
                    reflected.z = -reflected.z;
                    (&reflected.x)[reflect] = -(&reflected.x)[reflect];
                }
                priority = priorities[priorityIndex];
                info->_animationState = state;
                info->_constantQuaternion.x = quaternion->x;
                info->_constantQuaternion.y = quaternion->y;
                info->_constantQuaternion.z = quaternion->z;
                info->_constantQuaternion.w = quaternion->w;
                info->_constantTranslation.x = translation->x;
                info->_constantTranslation.y = translation->y;
                info->_constantTranslation.z = translation->z;
                info->_priority = priority;
            }
            if (nextPriority) {
                priorityIndex++;
            }
            func_001FE350(combiner, info, i);
        }
    }
    return true;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FE720);
#endif

extern "C" bool func_001FEC30(igAnimationCombiner* combiner, igAnimation* animation, int combineMode, int transitionMode, int status, int* priorities, bool nextPriority) {
    igAnimationBinding* binding;
    animation->getBinding(combiner->_animHierarchy, &binding);
    if (!binding) {
        return false;
    }
    return func_001FE720(combiner, animation, combineMode, transitionMode, status, priorities, nextPriority, binding);
}

extern "C" void func_0022B060(igObjectPool* pool, igObject* object);
extern "C" void func_001FEFB0(igRef<igAnimationState>* ref, igAnimationState* state);
extern "C" void func_001FEF30(igRef<igTransformSource>* ref, igTransformSource* source);
extern "C" void func_001FEF10(igQuaternionf* q, float x, float y, float z, float w);
extern "C" void func_001FEF00(igVec3f* v, float x, float y, float z);

/* Clears the combiner: every animation state goes back to its pool, and every bone's bone
   infos are reset and go back to theirs. False when no animation state is playing. */
extern "C" bool func_001FECE0(igAnimationCombiner* combiner) {
    igAnimationStateList* states = combiner->_animationStateList;
    int count = states->_count;
    int boneCount = combiner->_animHierarchy->vfunc58();
    if (count == 0) {
        return false;
    }
    combiner->_cacheValid = false;
    count = states->_count;
    for (int i = 0; i < count; i++) {
        func_0022B060(D_00473BD8, ((igAnimationState**)states->_data)[0]);
        states->removeAt(0);
    }
    for (int bone = 0; bone < boneCount; bone++) {
        igAnimationCombinerBoneInfoList* list =
            ((igAnimationCombinerBoneInfoList**)combiner->_boneInfoListList->_data)[bone];
        int infoCount = list->_count;
        igAnimationCombinerBoneInfo* info;
        int j;
        for (j = 0; j < infoCount; j++) {
            info = ((igAnimationCombinerBoneInfo**)list->_data)[0];
            func_001FEFB0(&info->_animationState, NULL);
            func_001FEF30(&info->_transformSource, NULL);
            func_001FEF10((igQuaternionf*)&info->_constantQuaternion, 0.0f, 0.0f, 0.0f, 0.0f);
            func_001FEF00(&info->_constantTranslation, 0.0f, 0.0f, 0.0f);
            info->_priority = 0;
            info->_useAnimationTranslation = false;
            info->_lastKeyframe = 1;
            info->_reflect = -1;
            func_0022B060(D_00473BC0, info);
            list->removeAt(0);
        }
    }
    return true;
}

extern "C" void func_001FEF00(igVec3f* v, float x, float y, float z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

extern "C" void func_001FEF10(igQuaternionf* q, float x, float y, float z, float w) {
    q->x = x;
    q->y = y;
    q->z = z;
    q->w = w;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FEF30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FEFB0);

#ifdef NON_MATCHING
extern "C" bool func_001FE5F0(igAnimationCombiner* combiner, igAnimationState* state);

/* Removes one animation state from the combiner: every bone info playing it is reset and goes
   back to its pool, the bone's base index moving to the nearest earlier override (or 0); then
   the state goes back to its pool. A single state left becomes an override. False when the
   state is not playing. */
extern "C" bool func_001FF030(igAnimationCombiner* combiner, igAnimationState* state) {
    igAnimationStateList* states = combiner->_animationStateList;
    int count = states->_count;
    igAnimationState* found = NULL;
    int boneCount = combiner->_animHierarchy->vfunc58();
    bool present = false;
    int index;
    for (index = 0; index < count; index++) {
        found = ((igAnimationState**)states->_data)[index];
        if (found == state) {
            present = true;
            break;
        }
    }
    if (!present) {
        return false;
    }
    if (found->_isCycleMatchTarget) {
        func_001FE5F0(combiner, found);
    }
    combiner->_cacheValid = false;
    for (int bone = 0; bone < boneCount; bone++) {
        igAnimationCombinerBoneInfoList* list =
            ((igAnimationCombinerBoneInfoList**)combiner->_boneInfoListList->_data)[bone];
        int infoCount = list->_count;
        igAnimationCombinerBoneInfo* info;
        int j;
        for (j = 0; j < infoCount; j++) {
            info = ((igAnimationCombinerBoneInfo**)list->_data)[j];
            if (info->_animationState == state) {
                func_001FEFB0(&info->_animationState, NULL);
                func_001FEF30(&info->_transformSource, NULL);
                func_001FEF10((igQuaternionf*)&info->_constantQuaternion, 0.0f, 0.0f, 0.0f, 0.0f);
                func_001FEF00(&info->_constantTranslation, 0.0f, 0.0f, 0.0f);
                info->_priority = 0;
                info->_useAnimationTranslation = false;
                info->_lastKeyframe = 1;
                info->_reflect = -1;
                func_0022B060(D_00473BC0, info);
                list->removeAt(j);
                if (infoCount - 1 > 0) {
                    bool overridden = false;
                    for (int k = infoCount - 2; k >= 0; k--) {
                        if (((igAnimationCombinerBoneInfo**)list->_data)[k]->_animationState->_combineMode ==
                            igAnimationState::kOverride) {
                            overridden = true;
                            combiner->_boneInfoListBase->set(bone, k);
                            combiner->_cacheValid = false;
                            break;
                        }
                    }
                    if (!overridden) {
                        combiner->_boneInfoListBase->set(bone, 0);
                        combiner->_cacheValid = false;
                    }
                }
                break;
            }
        }
    }
    func_0022B060(D_00473BD8, found);
    states->removeAt(index);
    if (combiner->_animationStateList->_count == 1) {
        ((igAnimationState**)states->_data)[0]->_combineMode = igAnimationState::kOverride;
    }
    return true;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_001FF030);
#endif

extern "C" bool func_001FF3B0(igAnimationCombiner* combiner, igAnimation* animation, int combineMode, int transitionMode, int status, int* priorities, bool nextPriority, long blendDuration, float startRatio, float endRatio, long startTime) {
    bool result = func_001FEC30(combiner, animation, combineMode, transitionMode, status, priorities, nextPriority);
    igAnimationStateList* list = combiner->_animationStateList;
    int last = list->_count - 1;
    igAnimationState* state = ((igAnimationState**)list->_data)[last];
    state->_animationStartTime = startTime;
    state->_blendStartRatio = startRatio;
    state->_blendRatioRange = endRatio - startRatio;
    state->_blendDuration = blendDuration;
    state->_blendStartTime = 1;
    return result;
}

/* Shutdown hook: when the combiner has its animation cache (slot 0x54), clears it
   (func_001FECE0) and runs igObject's hook; otherwise does nothing. */
void igAnimationCombiner::vfunc24() {
    if (vfunc54()) {
        func_001FECE0(this);
        igObject::vfunc24();
    }
}

bool igAnimationCombiner::vfunc54() {
    return _animationCacheMatrixArray != NULL;
}

extern "C" bool func_001FF4A0(igAnimationCombiner* combiner, igAnimation* animation, int combineMode, int transitionMode, int status) {
    int priority = animation->_priority;
    return func_001FEC30(combiner, animation, combineMode, transitionMode, status, &priority, false);
}

extern "C" int sscanf(const char* string, const char* format, ...);
extern "C" igMetaField* D_00473BE0; /* hand: alch368, igAnimation's track-list field, looked up once (vfunc58) */
extern "C" const char D_0043A760[]; /* hand: alch368, the sscanf format after the track prefix */

igObject* igAnimationDatabase::vfunc58(const char* name) {
    if (strcmp(name, _name._string ? _name._string : D_0042F108) == 0) {
        return this;
    }
    igObject* found = func_00161F90(_skeletonList, igNamedObject_k_name, name);
    if (!found) {
        found = func_00161F90(_skinList, igNamedObject_k_name, name);
    }
    if (!found) {
        found = func_00161F90(_animationList, igNamedObject_k_name, name);
    }
    if (!found) {
        found = func_00161F90(_appearanceList, igNamedObject_k_name, name);
    }
    if (!found) {
        found = func_00161F90(_combinerList, igNamedObject_k_name, name);
    }
    if (strncmp(name, D_0043A758, strlen(D_0043A758)) == 0) {
        if (D_00473BE0 == NULL) {
            igMetaField* field = func_0015DB50(igAnimation::_Meta, D_0043A3B0);
            D_00473BE0 = igDynamicCast<igObjectRefMetaField>(field);
        }
        char animationName[0x1000];
        int index;
        sscanf(name + strlen(D_0043A758), D_0043A760, animationName, &index);
        igRef<igObject> animation(func_00161F90(_animationList, igNamedObject_k_name, animationName));
        if (animation) {
            igObject* list = *(igObject**)((char*)(igObject*)animation + D_00473BE0->_offset);
            igRef<igAnimationTrackList> tracks(igDynamicCast<igAnimationTrackList>(list));
            if (tracks) {
                igRef<igAnimationTrack> track(((igAnimationTrack**)tracks->_data)[index]);
                if (track) {
                    found = track->_source;
                }
            }
        }
    }
    /* the game counts the result in a temporary reference (an addRef and a release) before
       returning the plain pointer */
    (void)igObjectRef(found);
    return found;
}

/* When the list holds object and it is a named object, saves it to the file under its name
   ("" for none) as the database's entry; false otherwise. */
extern "C" bool func_001FF840(igAnimationDatabase* database, igObjectList* list, igIGBFile* file, igObject* object) {
    igObjectRef ref(object);
    if (((igTObjectList<igObject>*)list)->find(ref) != -1) {
        igRef<igNamedObject> named(igDynamicCast<igNamedObject>(ref));
        if (named) {
            return func_00145B40(file, database, named->_name._string ? named->_name._string : D_0042F108, object);
        }
    }
    return false;
}

#ifdef NON_MATCHING
bool igAnimationDatabase::vfunc54(igIGBFile* file, igObject* object) {
    if (object == this) {
        return func_00145B40(file, this, _name._string ? _name._string : D_0042F108, object);
    }
    if (func_001FF840(this, _animationList, file, object) == true) {
        return true;
    }
    if (func_001FF840(this, _skeletonList, file, object) == true) {
        return true;
    }
    if (func_001FF840(this, _skinList, file, object) == true) {
        return true;
    }
    if (func_001FF840(this, _appearanceList, file, object) == true) {
        return true;
    }
    if (func_001FF840(this, _combinerList, file, object) == true) {
        return true;
    }
    igRef<igObject> ref(object);
    igRef<igTransformSource> source(igDynamicCast<igTransformSource>(ref));
    if (source && func_0013BC80(_directory, igDirEntry_k_ref, object) < _directory->_count) {
        if (D_00473BE8 == NULL) {
            igMetaField* field = func_0015DB50(igAnimation::_Meta, D_0043A3B0);
            D_00473BE8 = igDynamicCast<igObjectRefMetaField>(field);
        }
        int i;
        int count = _animationList->_count;
        for (i = 0; i < count; i++) {
            igRef<igAnimation> animation(((igAnimation**)_animationList->_data)[i]);
            igObject* list = *(igObject**)((char*)(igAnimation*)animation + D_00473BE8->_offset);
            igRef<igAnimationTrackList> tracks(igDynamicCast<igAnimationTrackList>(list));
            int j;
            int trackCount = tracks->_count;
            for (j = 0; j < trackCount; j++) {
                if (((igAnimationTrack**)tracks->_data)[j]->_source == (igTransformSource*)source) {
                    char name[0x1000];
                    sprintf(name, D_0043A768, D_0043A758, animation->_name._string ? animation->_name._string : D_0042F108);
                    return func_00145B40(file, this, name, object);
                }
            }
        }
    }
    return false;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc54__19igAnimationDatabaseFP9igIGBFileP8igObject);
#endif

extern "C" long D_003F6730; /* hand: alch292, the time of the last conversion */
extern "C" float D_003F6738; /* hand: alch292, the time scale of the last conversion */
extern "C" long D_00473BF0; /* hand: alch292, the last converted time */

/* Sets the state's local time from a global time: the time scaled by _timeScale (in units of
   2^18), cached for the last time and scale, plus _timeBias. */
extern "C" void func_001FFF80(igAnimationState* state, long time) {
    if (D_003F6730 != time || D_003F6738 != state->_timeScale) {
        float scaled = (unsigned int)(time >> 18);
        scaled *= state->_timeScale;
        D_00473BF0 = scaled;
        D_003F6730 = time;
        D_003F6738 = state->_timeScale;
    }
    long localTime = D_00473BF0 << 18;
    localTime += state->_timeBias;
    state->_localTime = localTime;
}

extern "C" void func_00208140(igCommonTraversal* traversal, const char* name, igNode* graph);
extern "C" igNode* func_002082C0(igTraversal* traversal, const char* name);
extern "C" int func_00227E60(igSkin* skin, igTraversal* traversal);

/* Traverses the appearance: each segment override graph pushed under its name, the skin, the
   attached skins and graphs, then the overrides popped; returns the skin's result. */
extern "C" int func_00200050(igAppearance* appearance, igTraversal* traversal) {

    int i;
    int result = 0;
    int count = appearance->_segmentOverrideNameList->_count;
    for (i = 0; i < count; i++) {
        igNode* graph = ((igNode**)appearance->_segmentOverrideGraphList->_data)[i];
        const char* text = ((igStringObj**)appearance->_segmentOverrideNameList->_data)[i]->_buffer;
        func_00208140((igCommonTraversal*)traversal, text == NULL ? D_003F0408 : text, graph);
    }
    if (appearance->_skin) {
        result = func_00227E60(appearance->_skin, traversal);
    }
    for (i = 0; i < appearance->_attachedSkins->_count; i++) {
        func_00227E60(((igSkin**)appearance->_attachedSkins->_data)[i], traversal);
    }
    for (i = 0; i < appearance->_attachedGraphs->_count; i++) {
        func_0022EA60(traversal, ((igNode**)appearance->_attachedGraphs->_data)[i]);
    }
    for (i = 0; i < count; i++) {
        const char* text = ((igStringObj**)appearance->_segmentOverrideNameList->_data)[i]->_buffer;
        func_002082C0(traversal, text == NULL ? D_003F0408 : text);
    }
    return result;
}

/* Adds a skeleton to the database's skeleton list. */
extern "C" void func_002001D0(igAnimationDatabase* database, igSkeleton* skeleton) {
    func_00161B00(database->_skeletonList, skeleton);
}

extern "C" bool func_002001E0(igAnimationDatabase* database, igSkeleton* skeleton) {
    return func_00161DD0(database->_skeletonList, skeleton, 0) > 0;
}

/* Frees what each attribute of the set keeps in the visual context (attribute slot 0x68). */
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

/* Empties every attribute stack (func_00200290), the incremental and root update lists and the
   light updates, and gives every light-disable attribute back to its pool; nothing when the
   manager has no stacks. */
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

/* Set-up hook: a new manager joins the global manager list D_00473C00 (made on first use) and
   reads the registry's "simpleLightManagementState" into _simpleLightMgr. */
void igAttrStackManager::vfunc20(int arg) {
    igObject::vfunc20(arg);
    if (!arg) {
        if (!D_00473C00) {
            D_00473C00 = igNonRefCountedAttrStackManagerList::instantiateFromPool(func_001523F0());
        }
        igNonRefCountedAttrStackManagerList* list = D_00473C00;
        int index = list->getCount();
        if (index < list->getCapacity()) {
            list->_count++;
        } else {
            func_0013A480(list, index + 1, sizeof(igAttrStackManager*));
        }
        ((igAttrStackManager**)list->_data)[index] = this;
        igRegistry* registry = D_00470908->_registry;
        bool simple = _simpleLightMgr;
        func_001668A0(registry, 7, "simpleLightManagementState", &simple, false, 0);
        _simpleLightMgr = simple;
    }
}

/* Shutdown hook: leaves the global manager list D_00473C00, frees the list when it is left
   empty, then runs igObject's hook. */
void igAttrStackManager::vfunc24() {
    int index = D_00473C00->find(this);
    if (index >= 0) {
        func_0013AA20(D_00473C00, index);
    }
    if (D_00473C00->_count == 0) {
        igObjectRef::release(D_00473C00);
        D_00473C00 = NULL;
    }
    igObject::vfunc24();
}

extern "C" void func_00200510() {
    if (D_00473BF8) {
        igObjectRef::release(D_00473BF8);
    }
    D_00473BF8 = NULL;
}

extern "C" void func_002006C0(igAttrStackManager* stack, igMetaObject* meta);

/* Registers an attribute type: a concrete igAttr subclass not yet in the list is appended and
   every live attribute stack manager gets its stacks. */
extern "C" void func_00200570(igMetaObject* meta) {
    if (!igAttr::_Meta || !igAttr::_Meta->isRegistered()) {
        igAttr::registerClass();
    }
    if (func_0015DE80(meta, igAttr::_Meta) && !meta->_abstractState) {
        if (!D_00473BF8) {
            D_00473BF8 = igMetaObjectList::instantiateFromPool(func_001523F0());
        }
        igMetaObjectList* list = D_00473BF8;
        if (list->find(meta) < 0) {
            func_00161B00(list, meta);
            if (D_00473C00) {
                int count = D_00473C00->_count;
                for (int i = 0; i < count; i++) {
                    func_002006C0(((igAttrStackManager**)D_00473C00->_data)[i], meta);
                }
            }
        }
    }
}

extern "C" void* func_00160C80(igObject* object, void* block, int size);
extern "C" int func_002264F0(igMetaObject* meta);

/* Adds attribute stacks for an attribute type: one per unit (the meta's own count, else what
   its default attribute's slot 0x74 asks of the capability manager, at least 1). */
extern "C" void func_002006C0(igAttrStackManager* stack, igMetaObject* meta) {
    if (stack->_defaultManager && stack->_capabilityManager) {
        int id = meta->_id;
        if (id >= stack->_attrStackIndexTableSize) {
            stack->_attrStackIndexTableSize = id + 4;
            stack->_attrStackIndexTable = (int*)func_00160C80(stack, stack->_attrStackIndexTable,
                                                               stack->_attrStackIndexTableSize * sizeof(int));
        }
        int units = func_002264F0(meta);
        if (units <= 0) {
            igRef<igAttr> attr = stack->_defaultManager->vfunc54(meta, 0);
            units = attr->vfunc74(stack->_capabilityManager);
            if (units <= 0) {
                units = 1;
            }
        }
        int first = stack->_numAttrStacks;
        int total = first + units;
        func_00161BB0((igObjectList*)(igAttrList*)stack->_attrDefaults, total);
        func_00161BB0((igObjectList*)(igAttrStackList*)stack->_attrStacks, total);
        stack->_attrStackIndexTable[id] = first;
        stack->_numAttrStacks = total;
        for (int i = 0; i < units; i++, first++) {
            igRef<igAttr> def = stack->_defaultManager->vfunc54(meta, i);
            igRef<igAttrStack> attrStack(igAttrStack::instantiateFromPool(func_00160E30(stack)), igTakeOver);
            attrStack->_default = def;
            attrStack->_popProc = NULL;
            attrStack->_lastIncrementalFlushedAttr = def;
            ((igObjectList*)(igAttrStackList*)stack->_attrStacks)->setObject(first, attrStack);
            ((igObjectList*)(igAttrList*)stack->_attrDefaults)->setObject(first, def);
        }
    }
}

extern "C" void func_002006C0(igAttrStackManager* stack, igMetaObject* meta);

/* Sets the stack's default and capability managers, resets it, releases its default and stack
   lists and rebuilds them from the registered attribute list. */
extern "C" void func_00200A30(igAttrStackManager* stack, igMetaObject* meta, igAttrDefaultManager* defaults,
                              igCapabilityManager* capabilities) {
    stack->_defaultManager = defaults;
    stack->_capabilityManager = capabilities;
    stack->vfunc54();
    {
        igObjectList* list = stack->_attrDefaults;
        int n = list->_count;
        for (int j = 0; j < n; j++) {
            igObject* item = ((igObject**)list->_data)[j];
            if (item) {
                igObjectRef::release(item);
            }
        }
        int m = list->_count;
        for (int k = 0; k < m; k++) {
            ((igObject**)list->_data)[k] = NULL;
        }
        list->_count = 0;
    }
    {
        igObjectList* list = stack->_attrStacks;
        int n = list->_count;
        for (int j = 0; j < n; j++) {
            igObject* item = ((igObject**)list->_data)[j];
            if (item) {
                igObjectRef::release(item);
            }
        }
        int m = list->_count;
        for (int k = 0; k < m; k++) {
            ((igObject**)list->_data)[k] = NULL;
        }
        list->_count = 0;
    }
    stack->_numAttrStacks = 0;
    int count = D_00473BF8->_count;
    for (int i = 0; i < count; i++) {
        func_002006C0(stack, (igMetaObject*)((igObject**)D_00473BF8->_data)[i]);
    }
}

#ifdef NON_MATCHING
/* hand: alch208. Appends to list the light attributes waiting for an update (when the manager
   has the simple light manager) and the current attribute of each stack in the incremental
   update list that changed since the last incremental flush, then empties both update lists. */
void func_00200C80(igAttrStackManager* manager, igNonRefCountedAttrList* list) {
    int base;
    int n;
    int count;
    int total;
    base = list->_count;
    n = 0;
    count = manager->_attrIncrementalUpdateList->_count;
    total = count + base;
    igAttr** out;
    int* indices;
    igAttrStack** stacks;
    int i;
    if (!manager->_simpleLightMgr) {
        list->setCount(total, sizeof(igAttr*));
        out = (igAttr**)list->_data + base;
    } else {
        int lights = manager->_updateLightAttrs->_count;
        list->setCount(total + lights, sizeof(igAttr*));
        igAttr** src = (igAttr**)manager->_updateLightAttrs->_data;
        out = (igAttr**)list->_data + base;
        while (n < lights) {
            out[n] = src[n];
            n++;
        }
        manager->_updateLightAttrs->_count = 0;
    }
    indices = (int*)manager->_attrIncrementalUpdateList->_data;
    stacks = (igAttrStack**)manager->_attrStacks->_data;
    for (i = 0; i < count; i++) {
        igAttrStack* stack = stacks[indices[i]];
        igAttr* attr;
        if (stack->_cachedOverride >= 0) {
            attr = ((igAttr**)stack->_data)[stack->_cachedOverride];
        } else if (stack->_count != 0) {
            int last = stack->_count - 1;
            attr = ((igAttr**)stack->_data)[last];
        } else {
            attr = stack->_default;
        }
        stack->_hasChangedFromLastIncrementalFlush = false;
        if (attr != stack->_lastIncrementalFlushedAttr) {
            out[n++] = attr;
            stack->_lastIncrementalFlushedAttr = attr;
        }
    }
    list->setCount(n + base, sizeof(igAttr*));
    manager->_attrIncrementalUpdateList->_count = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00200C80);
#endif

extern "C" void func_00200E70(igAttrStackManager* manager, igNonRefCountedAttrList* list) {
    list->_count = 0;
    func_00200C80(manager, list);
}

/* The root flush: the current attribute of every stack in _attrRootUpdateList that differs
   from its default goes to list, its index to _nextAttrUpdateList (a stack back at its default
   has _hasChangedFromRoot cleared); then the two index lists swap. */
extern "C" void func_00200E80(igAttrStackManager* manager, igNonRefCountedAttrList* list) {
    list->_count = 0;
    int count = manager->_attrRootUpdateList->_count;
    manager->_nextAttrUpdateList->setCount(count, sizeof(int));
    int n = 0;
    list->setCount(count, sizeof(igAttr*));
    igAttr** out = (igAttr**)list->_data;
    int* indices = (int*)manager->_attrRootUpdateList->_data;
    int* next = (int*)manager->_nextAttrUpdateList->_data;
    igAttrStack** stacks = (igAttrStack**)manager->_attrStacks->_data;
    for (int i = 0; i < count; i++) {
        int index = indices[i];
        igAttrStack* stack = stacks[index];
        igAttr* attr;
        if (stack->_cachedOverride >= 0) {
            attr = ((igAttr**)stack->_data)[stack->_cachedOverride];
        } else if (stack->_count != 0) {
            int last = stack->_count - 1;
            attr = ((igAttr**)stack->_data)[last];
        } else {
            attr = stack->_default;
        }
        if (attr != stack->_default) {
            next[n] = index;
            out[n] = attr;
            n++;
        } else {
            stack->_hasChangedFromRoot = false;
        }
    }
    list->setCount(n, sizeof(igAttr*));
    manager->_nextAttrUpdateList->setCount(n, sizeof(int));
    {
        igRef<igIntList> swap = manager->_nextAttrUpdateList;
        manager->_nextAttrUpdateList = manager->_attrRootUpdateList;
        manager->_attrRootUpdateList = swap;
    }
    manager->_stackChanged = false;
}

#ifdef NON_MATCHING
extern "C" void func_00201EF0(igAttrStackManager* manager, igAttrStack* stack, int index);
/* Pushes a light-state attribute: with the simple light manager, queues it for the light update;
   otherwise pushes it on its light's stack (found through the sorted _lightAttrAddrs). A light
   not yet in the list (while there is room for it, func_00226460) is inserted at its sorted
   place in _lightAttrAddrs, with its stack unit in _lightAttrStackAddrs, and that unit's default
   light state gets the light, disabled. With flag set, a stack with no override takes the new
   top as its override. */
extern "C" void func_00201120(igAttrStackManager* manager, igLightStateAttr* attr, int flag) {
    igLightAttr* light = attr->_light;
    if (light) {
        if (manager->_simpleLightMgr == true) {
            int count = manager->_updateLightAttrs->getCount();
            igNonRefCountedAttrList* list = manager->_updateLightAttrs;
            if (count < list->getCapacity()) {
                list->_count++;
            } else {
                func_0013A480(list, count + 1, sizeof(igAttr*));
            }
            ((igAttr**)list->_data)[count] = attr;
        } else {
            int index;
            int found = manager->_lightAttrAddrs->findSorted(light);
            if (found != -1) {
                int unit = ((int*)manager->_lightAttrStackAddrs->_data)[found];
                index = unit + manager->_attrStackIndexTable[attr->_cachedAttrIndex];
            } else {
                int count = manager->_lightAttrAddrs->_count;
                if (count >= func_00226460()) {
                    return;
                }
                int pos;
                igNonRefCountedAttrList* lights = manager->_lightAttrAddrs;
                igObject* key = light;
                pos = func_00116490(lights, key);
                func_0013A800(lights, pos, 1, &key);
                func_0013A800(manager->_lightAttrStackAddrs, pos, 1, &count);
                index = count + manager->_attrStackIndexTable[attr->_cachedAttrIndex];
                igLightStateAttr* def = (igLightStateAttr*)((igAttr**)manager->_attrDefaults->_data)[index];
                def->_light = light;
                ((igLightStateAttr*)((igAttr**)manager->_attrDefaults->_data)[index])->setEnabled(false);
            }
            if (flag) {
                igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[index];
                if (stack->_cachedOverride < 0) {
                    stack->_cachedOverride = stack->_count;
                }
                stack->push(attr);
                func_00201EF0(manager, stack, index);
            } else {
                igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[index];
                stack->push(attr);
                func_00201EF0(manager, stack, index);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00201120);
#endif

extern "C" void func_00201EF0(igAttrStackManager* manager, igAttrStack* stack, int index);
/* Pops a light-state attribute: with the simple light manager, queues a pooled light state with
   the opposite enable for the light; otherwise pops the light's stack (found through the sorted
   _lightAttrAddrs), calling the pop callback only when flag is set and the attribute is on top. */
extern "C" void func_002014D0(igAttrStackManager* manager, igLightStateAttr* attr, int flag) {
    if (attr->_light) {
        if (manager->_simpleLightMgr == true) {
            igLightStateAttrPool* pool = manager->_lightDisableAttrPool;
            if (pool->_freeIndex >= pool->_count) {
                func_0022AF20(pool, (igObject* (*)(igMemoryPool*))igLightStateAttr::instantiateFromPool);
            }
            igLightStateAttr* disable = ((igLightStateAttr**)pool->_data)[pool->_freeIndex++];
            disable->_light = attr->_light;
            disable->setEnabled(!attr->_enabled);
            int count = manager->_updateLightAttrs->getCount();
            igNonRefCountedAttrList* list = manager->_updateLightAttrs;
            if (count < list->getCapacity()) {
                list->_count++;
            } else {
                func_0013A480(list, count + 1, sizeof(igAttr*));
            }
            ((igAttr**)list->_data)[count] = disable;
        } else {
            int found = manager->_lightAttrAddrs->findSorted(attr->_light);
            if (found != -1) {
                int unit = ((int*)manager->_lightAttrStackAddrs->_data)[found];
                int index = unit + manager->_attrStackIndexTable[attr->_cachedAttrIndex];
                if (flag) {
                    igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[index];
                    int last = stack->_count - 1;
                    igAttr* top = ((igAttr**)stack->_data)[last];
                    if (stack->_popProc && top == attr) {
                        ((void (*)(igAttr*, void*))stack->_popProc)(top, manager->_popProcData);
                    }
                    stack->_count--;
                    if (stack->_count == stack->_cachedOverride) {
                        stack->_cachedOverride = -1;
                    }
                    func_00201EF0(manager, stack, index);
                } else {
                    igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[index];
                    int last = stack->_count - 1;
                    igAttr* top = ((igAttr**)stack->_data)[last];
                    if (stack->_popProc) {
                        ((void (*)(igAttr*, void*))stack->_popProc)(top, manager->_popProcData);
                    }
                    stack->_count--;
                    func_00201EF0(manager, stack, index);
                }
            }
        }
    }
}

/* Drops the light of each light-state stack's default attribute, then empties the light lists. */
extern "C" void func_002017F0(igAttrStackManager* manager) {
    int count = manager->_lightAttrAddrs->_count;
    for (int i = 0; i < count; i++) {
        igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)
            [i + manager->_attrStackIndexTable[igLightStateAttr::_Meta->_id]];
        ((igLightStateAttr*)(igAttr*)stack->_default)->_light = NULL;
    }
    manager->_lightAttrAddrs->_count = 0;
    manager->_lightAttrStackAddrs->_count = 0;
}

#ifdef NON_MATCHING
/* Whether the light attribute's stack (found through the sorted _lightAttrAddrs) has its top
   light state enabled; false for an attribute not in the list. */
extern "C" int func_002018D0(igAttrStackManager* manager, igAttr* object) {
    if (!object) {
        return 0;
    }
    int index = manager->_lightAttrAddrs->findSorted(object);
    if (index != -1) {
        int unit = ((int*)manager->_lightAttrStackAddrs->_data)[index];
        if (!igLightStateAttr::_Meta || !igLightStateAttr::_Meta->isRegistered()) {
            igLightStateAttr::registerClass();
        }
        igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)
            [unit + manager->_attrStackIndexTable[igLightStateAttr::_Meta->_id]];
        igLightStateAttr* top;
        if (stack->_cachedOverride >= 0) {
            top = ((igLightStateAttr**)stack->_data)[stack->_cachedOverride];
        } else if (stack->_count != 0) {
            int last = stack->_count - 1;
            top = ((igLightStateAttr**)stack->_data)[last];
        } else {
            top = (igLightStateAttr*)(igAttr*)stack->_default;
        }
        return top->_enabled;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002018D0);
#endif

#ifdef NON_MATCHING
extern "C" void func_00201EF0(igAttrStackManager* manager, igAttrStack* stack, int index);
extern "C" void func_00201A90(igAttrStackManager* manager, igAttr* attr) {
    int index = attr->_cachedUnitID + manager->_attrStackIndexTable[attr->_cachedAttrIndex];
    igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[index];
    stack->push(attr);
    func_00201EF0(manager, stack, index);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00201A90);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00201B60);

extern "C" void func_00201EF0(igAttrStackManager* manager, igAttrStack* stack, int index);
extern "C" void func_00201C10(igAttrStackManager* manager, igMetaObject* meta) {
    int index = manager->_attrStackIndexTable[meta->_id];
    igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[index];
    int last = stack->_count - 1;
    igAttr* top = ((igAttr**)stack->_data)[last];
    if (stack->_popProc) {
        ((void (*)(igAttr*, void*))stack->_popProc)(top, manager->_popProcData);
    }
    stack->_count--;
    func_00201EF0(manager, stack, index);
}

extern "C" void func_00201CB0(igAttrStackManager* manager, igMetaObject* meta, int unit) {
    int index = unit + manager->_attrStackIndexTable[meta->_id];
    igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[index];
    int last = stack->_count - 1;
    igAttr* top = ((igAttr**)stack->_data)[last];
    if (stack->_popProc) {
        ((void (*)(igAttr*, void*))stack->_popProc)(top, manager->_popProcData);
    }
    stack->_count--;
    func_00201EF0(manager, stack, index);
}

#ifdef NON_MATCHING
/* Pushes attr as its stack's override: the stack's cached override index is set to the
   current depth when unset, then attr is pushed and the stack refreshed. */
extern "C" void func_00201D50(igAttrStackManager* manager, igAttr* attr) {
    int index = attr->_cachedUnitID + manager->_attrStackIndexTable[attr->_cachedAttrIndex];
    igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[index];
    if (stack->_cachedOverride < 0) {
        stack->_cachedOverride = stack->_count;
    }
    stack->push(attr);
    func_00201EF0(manager, stack, index);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00201D50);
#endif

/* Pops attr's stack (calling its pop callback when attr is on top) and refreshes the stack's
   current attribute. */
extern "C" void func_00201E30(igAttrStackManager* manager, igAttr* attr) {
    int index = attr->_cachedUnitID + manager->_attrStackIndexTable[attr->_cachedAttrIndex];
    igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[index];
    int last = stack->_count - 1;
    igAttr* top = ((igAttr**)stack->_data)[last];
    if (stack->_popProc && top == attr) {
        ((void (*)(igAttr*, void*))stack->_popProc)(top, manager->_popProcData);
    }
    stack->_count--;
    if (stack->_count == stack->_cachedOverride) {
        stack->_cachedOverride = -1;
    }
    func_00201EF0(manager, stack, index);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00201EF0);

#ifdef NON_MATCHING
/* A float's bits, for an absolute value that clears the sign bit in memory (the target clears
   bit 7 of the value's high byte on the stack). */
union UnkFloatBits {
    float f;
    struct {
        unsigned int rest : 31;
        unsigned int sign : 1;
    } bits;
};
static inline float UnkAbs(float x) {
    ((UnkFloatBits*)&x)->bits.sign = 0;
    return x;
}
extern "C" void func_001DC4E0(igVec3f* out, const igVec3f* a, const igVec3f* b);
/* An orientation matrix from a direction and an up vector: the rows are the side vector
   (direction x up), the normalised direction and the corrected up (side x direction). When
   the two are parallel the side starts from the x axis, or from z when the direction is
   also along x. */
extern "C" void func_00201FF0(igMatrix44f* out, const igVec3f* direction, const igVec3f* up) {
    igVec3f side;
    igVec3f newUp;
    igVec3f dir(*direction);
    dir.normalize();
    igVec3f u(*up);
    u.normalize();
    if (UnkAbs(UnkAbs(dir.x * u.x + dir.y * u.y + dir.z * u.z) - 1.0f) < 1e-6) {
        side.set(1.0f, 0.0f, 0.0f);
        if (UnkAbs(UnkAbs(dir.x * side.x + dir.y * side.y + dir.z * side.z) - 1.0f) < 1e-6) {
            newUp.set(0.0f, 0.0f, 1.0f);
            func_001DC4E0(&side, &dir, &newUp);
            side.normalize();
            func_001DC4E0(&newUp, &side, &dir);
            newUp.normalize();
        } else {
            func_001DC4E0(&newUp, &side, &dir);
            newUp.normalize();
            func_001DC4E0(&side, &dir, &newUp);
            side.normalize();
        }
    } else {
        func_001DC4E0(&side, &dir, &u);
        side.normalize();
        func_001DC4E0(&newUp, &side, direction);
        newUp.normalize();
    }
    out->m[0][0] = side.x;
    out->m[0][1] = side.y;
    out->m[0][2] = side.z;
    out->m[0][3] = 0.0f;
    out->m[1][0] = dir.x;
    out->m[1][1] = dir.y;
    out->m[1][2] = dir.z;
    out->m[1][3] = 0.0f;
    out->m[2][0] = newUp.x;
    out->m[2][1] = newUp.y;
    out->m[2][2] = newUp.z;
    out->m[2][3] = 0.0f;
    out->m[3][0] = out->m[3][1] = out->m[3][2] = 0.0f;
    out->m[3][3] = 1.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00201FF0);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00202500);

void func_00202750(igBitMask* mask)
{
    int count = mask->_count;
    unsigned int* data = (unsigned int*)mask->_data;
    switch (count) {
    case 16: data[15] = 0xFFFFFFFF;
    case 15: data[14] = 0xFFFFFFFF;
    case 14: data[13] = 0xFFFFFFFF;
    case 13: data[12] = 0xFFFFFFFF;
    case 12: data[11] = 0xFFFFFFFF;
    case 11: data[10] = 0xFFFFFFFF;
    case 10: data[9] = 0xFFFFFFFF;
    case 9: data[8] = 0xFFFFFFFF;
    case 8: data[7] = 0xFFFFFFFF;
    case 7: data[6] = 0xFFFFFFFF;
    case 6: data[5] = 0xFFFFFFFF;
    case 5: data[4] = 0xFFFFFFFF;
    case 4: data[3] = 0xFFFFFFFF;
    case 3: data[2] = 0xFFFFFFFF;
    case 2: data[1] = 0xFFFFFFFF;
    case 1: data[0] = 0xFFFFFFFF;
    case 0: break;
    default: memset(data, 0xFF, count * 4);
    }
}

extern "C" void func_00202820(igBitMask* mask)
{
    int count = mask->_count;
    unsigned int* data = (unsigned int*)mask->_data;
    switch (count) {
    case 16: data[15] = 0;
    case 15: data[14] = 0;
    case 14: data[13] = 0;
    case 13: data[12] = 0;
    case 12: data[11] = 0;
    case 11: data[10] = 0;
    case 10: data[9] = 0;
    case 9: data[8] = 0;
    case 8: data[7] = 0;
    case 7: data[6] = 0;
    case 6: data[5] = 0;
    case 5: data[4] = 0;
    case 4: data[3] = 0;
    case 3: data[2] = 0;
    case 2: data[1] = 0;
    case 1: data[0] = 0;
    case 0: break;
    default: memset(data, 0, count * 4);
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002028B0);

extern "C" void func_002028B0(igBitMask* mask, unsigned int count);
/* Appends one bit to the mask: grows it by one (func_002028B0) and sets or clears the new
   bit. */
extern "C" void func_00202A00(igBitMask* mask, bool value) {
    unsigned int index = mask->_bitCount;
    func_002028B0(mask, index + 1);
    if (value) {
        int word = index >> 5;
        unsigned int bits = (1 << (index & 31)) | ((unsigned int*)mask->_data)[word];
        if (mask->_count != 0 && word >= 0 && word < mask->_count) {
            ((unsigned int*)mask->_data)[word] = bits;
        }
    } else {
        int word = index >> 5;
        unsigned int bits = ~(1 << (index & 31)) & ((unsigned int*)mask->_data)[word];
        if (mask->_count != 0 && word >= 0 && word < mask->_count) {
            ((unsigned int*)mask->_data)[word] = bits;
        }
    }
}

/* Computes the bounding box of the attr's vertex positions: locks component 0 from the attr's
   offset and widens min and max (starting at +-1e20) by each vertex. */
extern "C" void func_00202AD0(igGeometryAttr* attr, igVec3f* min, igVec3f* max) {
    min->x = min->y = min->z = 1e20f;
    max->x = max->y = max->z = -1e20f;
    igVertexArrayLock lock;
    func_001A6FF0(&lock);
    lock._component = 0;
    lock._access = 0;
    lock._first = attr->_offset;
    lock._count = 0;
    attr->_vertexArray->vfunc64(&lock, 0);
    for (unsigned int i = 0; i < lock._count; i++) {
        igVec3f* v = (igVec3f*)(lock._data + i * lock._stride);
        if (min->x > v->x) {
            min->x = v->x;
        }
        if (min->y > v->y) {
            min->y = v->y;
        }
        if (min->z > v->z) {
            min->z = v->z;
        }
        v = (igVec3f*)(lock._data + i * lock._stride);
        if (max->x < v->x) {
            max->x = v->x;
        }
        if (max->y < v->y) {
            max->y = v->y;
        }
        if (max->z < v->z) {
            max->z = v->z;
        }
    }
    attr->_vertexArray->vfunc68(&lock, 0);
}

/* hand: alch309. A view of the attr class with meta D_0046EFE8 (the second attr kind
   func_0020CCA0 sizes; name unknown): an igVertexArray2 at 0x0C, a first vertex at 0x20 and
   a vertex count at slot 0x88. */
struct UnkGeometryAttr2 : public igVisualAttribute {
    virtual void vfunc78(); /* 0x78 placeholder, signature unknown */
    virtual void vfunc7C(); /* 0x7C placeholder, signature unknown */
    virtual void vfunc80(); /* 0x80 placeholder, signature unknown */
    virtual void vfunc84(); /* 0x84 placeholder, signature unknown */
    virtual unsigned int vfunc88(); /* 0x88 vertex count */
    igRef<igVertexArray2> _vertexArray; /* 0x0C */
    igRef<igIndexArray> _indexArray; /* 0x10 (ig_geometry_attr_get_index_array reads it; hand: alch406) */
    unsigned char _unknown14[4];
    IG_GFX_DRAW _primType; /* 0x18 (func_0021D7D0; hand: alch406) */
    unsigned int _numPrims; /* 0x1C (func_0021D7D0; hand: alch406) */
    unsigned int _offset; /* 0x20 */
    unsigned int getOffset() { return _offset; }
};
extern "C" igRef<igVertexArray2> func_00202E40(UnkGeometryAttr2* attr);
extern "C" void* func_001A8930(igVertexArray2* array, int kind, int index);

/* Bounding box of the attr's vertex positions: widens min and max (starting at +-1e20) by each
   vertex of its position data (component kind 1, index 0) from _offset on. */
extern "C" void func_00202C60(UnkGeometryAttr2* attr, igVec3f* min, igVec3f* max) {
    min->x = min->y = min->z = 1e20f;
    max->x = max->y = max->z = -1e20f;
    igVertexData* data = (igVertexData*)func_001A8930(func_00202E40(attr), 1, 0);
    if (data) {
        unsigned int i;
        igVec3fList* list = igDynamicCast<igVec3fList>(data->_data);
        for (i = attr->getOffset(); i < attr->getOffset() + attr->vfunc88(); i++) {
            igVec3f* v = &((igVec3f*)list->_data)[i];
            if (min->x > v->x) {
                min->x = v->x;
            }
            if (min->y > v->y) {
                min->y = v->y;
            }
            if (min->z > v->z) {
                min->z = v->z;
            }
            v = &((igVec3f*)list->_data)[i];
            if (max->x < v->x) {
                max->x = v->x;
            }
            if (max->y < v->y) {
                max->y = v->y;
            }
            if (max->z < v->z) {
                max->z = v->z;
            }
        }
    }
}

/* The attr's vertex array as a counted reference (out-of-line copy of an inline getter;
   func_00202C60 passes the result to func_001A8930, which takes an igVertexArray2). */
extern "C" igRef<igVertexArray2> func_00202E40(UnkGeometryAttr2* attr) {
    return attr->_vertexArray;
}

/* hand: alch397. Extends the volume by the attr's vertex bounds; true when the vertex format's
   bits 4..7 are zero (the kind igGeometry::vfunc64 tests). */
extern "C" bool func_00202E70(igVolume* volume, igGeometryAttr* attr) {
    igNewRef<igAABox> box(NULL);
    igVec3f min;
    igVec3f max;
    func_00202AD0(attr, &min, &max);
    box->_min = min;
    box->_max = max;
    func_001D97D0(volume, box);
    unsigned char kind = (*attr->_vertexArray->vfunc5C() & 0xF0) >> 4;
    return kind <= 0;
}
/* hand: alch397, tagref1 (igNewRef). func_00202E70's twin for an igVertexArray2 attr: extends
   the volume by its vertex bounds; true when the array has no kind-5 data. */
extern "C" bool func_00202F60(igVolume* volume, UnkGeometryAttr2* attr) {
    igNewRef<igAABox> box(NULL);
    igVec3f min;
    igVec3f max;
    func_00202C60(attr, &min, &max);
    box->_min = min;
    box->_max = max;
    func_001D97D0(volume, box);
    void* data = func_001A8930(func_00202E40(attr), 5, 0);
    return !data;
}

extern igMetaObject* D_0046EFE8;
extern "C" bool func_00202F60(igVolume* volume, UnkGeometryAttr2* attr);

/* Extends volume by the bounds of every geometry attr of geometry (both kinds); false when one
   of them fails or an attr is of neither kind. */
extern "C" bool func_00203090(igVolume* volume, igGeometry* geometry) {
    igAttrList* list;
    int count;
    bool result;
    int i;
    result = true;
    list = geometry->_attributes;
    count = list->_count;
    for (i = 0; i < count; i++) {
        igAttr* attr = ((igAttr**)list->_data)[i];
        if (ig_object_is_of_type(attr, igGeometryAttr::_Meta)) {
            if (!func_00202E70(volume, (igGeometryAttr*)attr)) {
                result = false;
            }
        } else if (D_0046EFE8 == attr->getMeta()) {
            if (!func_00202F60(volume, (UnkGeometryAttr2*)attr)) {
                result = false;
            }
        } else {
            result = false;
        }
    }
    return result;
}

extern "C" void func_001D43A0(igAABox* box, const igMatrix44f* matrix);

/* Transforms a bounding box by a transform node's matrix (updated to the time first); a node with
   a target leaves the box as it is. */
extern "C" bool func_00203180(igAABox* box, igTransform* node, long time) {
    if (!node->_target) {
        node->vfunc94(time);
        func_001D43A0(box, &node->_m);
    }
    return true;
}

void igTransform::vfunc94(long time) {
    if (_transformInput) {
        _transformInput->vfunc54(_m, time);
    }
}

/* Grows a bounding box over a transform sequence's key frames: the box is moved by each key's
   matrix from its starting extent and the union of the moved boxes replaces it. False when the
   object is not a transform sequence. */
extern "C" bool func_00203220(igAABox* box, igObject* object) {
    if (ig_object_is_of_type(object, igTransformSequence::_Meta)) {
        igTransformSequence* sequence = (igTransformSequence*)object;
        igNewRef<igAABox> start(NULL);
        func_001D97D0(start, box);
        igNewRef<igAABox> total(NULL);
        total->makeEmpty();
        unsigned int count = sequence->vfunc94();
        for (unsigned int i = 0; i < count; i++) {
            igMatrix44f m;
            sequence->vfunc84(i, &m);
            func_001D43A0(box, &m);
            func_001D97D0(total, box);
            box->makeEmpty();
            func_001D97D0(box, start);
        }
        box->makeEmpty();
        func_001D97D0(box, total);
        return true;
    }
    return false;
}

#ifdef NON_MATCHING
/* igBoundingBoxesMaker's walk: a node with a bound adds it to box (a planar shadow shader's stops
   the walk); otherwise the node's own box and skinned box are built from its children, geometry,
   transform (its whole animation when asked) or actor (its skinned graph moved by the actor's
   transform), added to box and skinnedBox, and kept as the node's bound when every part was
   static and setBoundingBoxes is on (flag 0x40 off). */
extern "C" bool func_00203400(igAABox* box, igAABox* skinnedBox, igNode* node, igNode* parent, bool useWholeAnimation, bool setBoundingBoxes, long time) {
    igVolume* existing = node->_bound;
    if (existing) {
        if (ig_object_is_of_type(node, igPlanarShadowShader::_Meta)) {
            return false;
        }
        func_001D97D0(box, existing);
        return true;
    }
    igRef<igAABox> bound(igAABox::instantiateFromPool(NULL), igTakeReference());
    bound->makeEmpty();
    igRef<igAABox> skinned(igAABox::instantiateFromPool(NULL), igTakeReference());
    skinned->makeEmpty();
    bool result = (node->_flags & 0x40) == 0x40 ? false : setBoundingBoxes;
    if (ig_object_is_of_type(node, igGroup::_Meta)) {
        igGroup* group = (igGroup*)node;
        unsigned int count = 0;
        if (group->_childList) {
            count = group->_childList->_count;
        }
        for (unsigned int i = 0; i < count; i++) {
            result = func_00203400(bound, skinnedBox, ((igNode**)group->_childList->_data)[i], node, useWholeAnimation, setBoundingBoxes, time) && result;
        }
    }
    if (ig_object_is_of_type(node, igGeometry::_Meta)) {
        if (!func_00203090(bound, (igGeometry*)node)) {
            result = false;
            func_00203090(skinned, (igGeometry*)node);
        }
    } else if (ig_object_is_of_type(node, igTransform::_Meta)) {
        igTransform* transform = (igTransform*)node;
        igTransformSource* input = transform->_transformInput;
        if (!transform->_target) {
            if (input) {
                result = false;
            }
            if (useWholeAnimation) {
                if (input) {
                    bool whole = func_00203220(bound, input);
                    if (ig_object_is_of_type(node, D_00473000)) {
                        if (parent && ig_object_is_of_type(parent, D_00473000)) {
                            whole = false;
                        } else {
                            whole = false;
                        }
                    }
                    result = result && whole;
                } else if (ig_object_is_of_type(node, D_00473000)) {
                    result = false;
                } else {
                    func_00203180(bound, transform, 0);
                }
            } else if (ig_object_is_of_type(node, D_00473000)) {
                result = false;
            } else {
                func_00203180(bound, transform, time);
            }
        }
    } else if (ig_object_is_of_type(node, igPlanarShadowShader::_Meta)) {
        if (bound->_min.x <= bound->_max.x && result) {
            node->_bound = bound;
        }
        result = false;
    } else if (ig_object_is_of_type(node, igActor::_Meta)) {
        igActor* actor = (igActor*)node;
        func_00203400(bound, skinnedBox, actor->_appearance->_skin->_skinnedGraph, node, useWholeAnimation, false, time);
        if (bound->_min.x <= bound->_max.x) {
            igMatrix44f* m = (igMatrix44f*)((char*)node + igActor_k_transform->_offset);
            float w = m->m[3][3];
            bool one = w >= 0.9999995f && w <= 1.0000005f;
            if (one) {
                func_001D43A0(bound, m);
            } else if (w > 0.0f && w < 1.0f) {
                result = false;
            }
        } else {
            result = false;
        }
    }
    func_001D97D0(skinnedBox, skinned);
    func_001D97D0(box, bound);
    if (result && bound->_min.x <= bound->_max.x) {
        node->_bound = bound;
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00203400);
#endif

extern "C" void func_002039C0(igBoundingBoxesMaker* maker, igObject* b, igAABox* box);

extern "C" igAABox* func_00203960(igBoundingBoxesMaker* maker, igObject* b) {
    igAABox* box = igAABox::instantiateFromPool(NULL);
    func_002039C0(maker, b, box);
    return box;
}

/* igBoundingBoxesMaker: empties box and _skinnedBox, then fills them (func_00203400). */
extern "C" bool func_00203400(igAABox* box, igAABox* skinnedBox, igNode* node, igNode* parent, bool useWholeAnimation, bool setBoundingBoxes, long time);

extern "C" void func_002039C0(igBoundingBoxesMaker* maker, igObject* b, igAABox* box) {
    maker->_setBoundingBoxes = false;
    box->_min.x = box->_min.y = box->_min.z = 3.4028235e+38f;
    box->_max.x = box->_max.y = box->_max.z = -3.4028235e+38f;
    igAABox* skinnedBox = maker->_skinnedBox;
    skinnedBox->_min.x = skinnedBox->_min.y = skinnedBox->_min.z = 3.4028235e+38f;
    skinnedBox->_max.x = skinnedBox->_max.y = skinnedBox->_max.z = -3.4028235e+38f;
    func_00203400(box, maker->_skinnedBox, (igNode*)b, NULL, maker->_useWholeAnimation, maker->_setBoundingBoxes, maker->_time);
}

/* Returns the traversal's time: the top of _timeStack when a time is pushed, else the base time
   (the user time or the global timer's), read once and buffered until setTimeLong. */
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

#ifdef NON_MATCHING
extern "C" igResult func_001DB2E0(igMatrix44f* dst, const igMatrix44f* src);
extern "C" void func_001D9A70(igMatrix44f* matrix);
extern "C" void func_001DCC60(igVec4f* colour, int arg, unsigned int packed);
extern "C" unsigned int func_001DC8D0(const igVec4f* color, int arg);
extern "C" unsigned char func_00204BB0(char* object, int index);
extern const float D_004373F0[4];
/* hand: alch420. A view of the object at 0x0C4 of func_00203AC0's node (class unknown): slot
   0x54 fills a matrix from the traversal's slot 0x60 value. */
struct UnkLightSpace : public igObject {
    virtual void vfunc54(igMatrix44f* matrix, long arg); /* 0x54 */
};
/* Lights the vertices of every geometry attr under the node's list at 0x2C: copies texture
   coordinate set 0x30 to set 0x34, fills the colours with the grey level at 0x48, then for
   each enabled light (at most 8; the lights at 0x90 or the positions at 0x38) offsets the
   coordinates along components 8 and 7 and adds the light's colour (0x94, scaled by 0x3C)
   to each vertex colour, clamped to D_004373F0. */
extern "C" void func_00203AC0(char* object, igCommonTraversal* traversal) {
    float scale;
    float intensity;
    float d;
    float r;
    float g;
    float b;
    float a;
    float dx;
    float dy;
    float dz;
    int j;
    int type;
    int nodeCount;
    const igMatrix44f* viewMatInv;
    char* node;
    int attrCount;
    igVertexArrayLock uv0;
    igVertexArrayLock uv1;
    igVertexArrayLock positions;
    igVertexArrayLock normals;
    igVertexArrayLock colours;
    igVertexArrayLock axisV;
    igVertexArrayLock axisU;
    func_001A6FF0(&uv0);
    func_001A6FF0(&uv1);
    func_001A6FF0(&positions);
    func_001A6FF0(&normals);
    func_001A6FF0(&colours);
    func_001A6FF0(&axisV);
    func_001A6FF0(&axisU);
    uv0._access = *(int*)(object + 0x30);
    uv0._component = 3;
    uv0._first = 0;
    uv1._access = *(int*)(object + 0x34);
    uv1._component = 3;
    uv1._first = 0;
    positions._component = 0;
    positions._access = 0;
    positions._first = 0;
    normals._access = 0;
    normals._component = 1;
    normals._first = 0;
    colours._access = 0;
    colours._component = 2;
    colours._first = 0;
    axisV._access = 0;
    axisV._component = 7;
    axisV._first = 0;
    axisU._access = 0;
    axisU._component = 8;
    axisU._first = 0;
    viewMatInv = &traversal->_viewMatInv;
    nodeCount = (*(igDataList**)(object + 0x2C))->_count;
    for (int i = 0; i < nodeCount; i++) {
        node = ((char**)(*(igDataList**)(object + 0x2C))->_data)[i];
        r = D_004373F0[0];
        g = D_004373F0[1];
        b = D_004373F0[2];
        a = D_004373F0[3];
        attrCount = (*(igDataList**)(node + 0x20))->_count;
        if (!(((unsigned int*)(*(igDataList**)(object + 0xB8))->_data)[(unsigned int)i >> 5] & (1 << (i & 31)))) {
            r = *(float*)(object + 0x94);
            g = *(float*)(object + 0x98);
            b = *(float*)(object + 0x9C);
            a = 1.0f;
        }
        igMatrix44f model;
        igMatrix44f normalMatrix;
        func_001D9B90(&model, (igMatrix44f*)(((char**)(*(igDataList**)(object + 0x28))->_data)[i] + 0xC), viewMatInv);
        func_001DB2E0(&normalMatrix, &model);
        func_001D9A70(&normalMatrix);
        for (j = 0; j < attrCount; j++) {
            igObject* attr = ((igObject**)(*(igDataList**)(node + 0x20))->_data)[j];
            if (!ig_object_is_of_type(attr, igGeometryAttr::_Meta)) {
                continue;
            }
            igVertexArray* array = ((igGeometryAttr*)attr)->_vertexArray;
            int count = *(int*)((char*)array + 0xC);
            uv0._count = uv1._count = colours._count = positions._count = normals._count = axisV._count = axisU._count = count;
            array->vfunc64(&uv0, 0);
            array->vfunc64(&uv1, 1);
            array->vfunc64(&colours, 1);
            array->vfunc64(&positions, 0);
            array->vfunc64(&normals, 0);
            if (!(*array->vfunc5C() & 0x400000) || !(*array->vfunc5C() & 0x800000)) {
                return;
            }
            array->vfunc64(&axisV, 0);
            array->vfunc64(&axisU, 0);
            float level = (float)(unsigned int)*(unsigned char*)(object + 0x48) / 255.0f;
            igVec4f grey;
            grey.w = 1.0f;
            grey.x = level;
            grey.y = level;
            grey.z = level;
            unsigned int packed = func_001DC8D0(&grey, 1);
            for (int k = 0; k < count; k++) {
                float* src = (float*)(uv0._data + k * uv0._stride);
                float* dst = (float*)(uv1._data + k * uv1._stride);
                unsigned int* colour = (unsigned int*)(colours._data + k * colours._stride);
                dst[0] = src[0];
                dst[1] = src[1];
                *colour = packed;
            }
            int lightCount = (*(igDataList**)(object + 0x90))->_count;
            if (lightCount == 0) {
                lightCount = (*(igDataList**)(object + 0x38))->_count;
            }
            if (lightCount > 8) {
                lightCount = 8;
            }
            scale = *(float*)(object + 0x44) / (float)*(int*)(*(char**)(object + 0xA0) + 0x8);
            igMatrix44f lightSpace;
            if (*(UnkLightSpace**)(object + 0xC4)) {
                (*(UnkLightSpace**)(object + 0xC4))->vfunc54(&lightSpace, traversal->vfunc60());
            }
            for (int l = 0; l < lightCount; l++) {
                if (!func_00204BB0(object, l)) {
                    continue;
                }

                igVec3f position;

                igDataList* lights = *(igDataList**)(object + 0x90);
                if (lights->_count == 0) {
                    type = 1;
                    float* p = (float*)((*(igDataList**)(object + 0x38))->_data + l * 0xC);
                    position.x = p[0];
                    position.y = p[1];
                    position.z = p[2];
                } else {
                    char* light = ((char**)lights->_data)[l];
                    type = *(int*)(light + 0xC);
                    if (type != 1) {
                        dx = *(float*)(light + 0x80);
                        dy = *(float*)(light + 0x84);
                        dz = *(float*)(light + 0x88);
                        dx = -dx;
                        dy = -dy;
                        dz = -dz;
                        float inv = 1.0f / sqrtf(dx * dx + dy * dy + dz * dz);
                        dx *= inv;
                        dy *= inv;
                        dz *= inv;
                    }
                    light = ((char**)(*(igDataList**)(object + 0x90))->_data)[l];
                    position.x = *(float*)(light + 0x74);
                    position.y = *(float*)(light + 0x78);
                    position.z = *(float*)(light + 0x7C);
                }
                intensity = ((float*)(*(igDataList**)(object + 0x3C))->_data)[l];
                if (*(UnkLightSpace**)(object + 0xC4)) {
                    func_001DC690(&position, &position, &lightSpace);
                } else {
                    func_001DC690(&position, &position, (igMatrix44f*)(object + 0x50));
                }
                for (int v = 0; v < count; v++) {
                    float* uv = (float*)(uv1._data + v * uv1._stride);
                    igVec3f* normalIn = (igVec3f*)(normals._data + v * normals._stride);
                    unsigned int* colour = (unsigned int*)(colours._data + v * colours._stride);
                    float* u = (float*)(axisU._data + v * axisU._stride);
                    float* w = (float*)(axisV._data + v * axisV._stride);
                    igVec3f p;
                    igVec3f n;
                    func_001DC690(&p, (igVec3f*)(positions._data + v * positions._stride), &model);
                    func_001DC620(&n, normalIn, &normalMatrix);
                    float inv = 1.0f / sqrtf(n.x * n.x + n.y * n.y + n.z * n.z);
                    n.x *= inv;
                    n.y *= inv;
                    n.z *= inv;
                    if (type == 1) {
                        dx = position.x - p.x;
                        dy = position.y - p.y;
                        dz = position.z - p.z;
                        float len = 1.0f / sqrtf(dx * dx + dy * dy + dz * dz);
                        dx *= len;
                        dy *= len;
                        dz *= len;
                    }
                    d = dx * n.x + dy * n.y + dz * n.z;
                    if (d < 0.0f) {
                        continue;
                    }
                    float rx = dx - d * n.x;
                    float ry = dy - d * n.y;
                    float rz = dz - d * n.z;
                    float du;
                    float dv;
                    if (d < 0.5f) {
                        float s = 2.0f * d * scale;
                        du = s * (rx * u[0] + ry * u[1] + rz * u[2]);
                        dv = s * (rx * w[0] + ry * w[1] + rz * w[2]);
                    } else {
                        du = scale * (rx * u[0] + ry * u[1] + rz * u[2]);
                        dv = scale * (rx * w[0] + ry * w[1] + rz * w[2]);
                    }
                    uv[0] = uv[0] + du;
                    uv[1] = uv[1] + dv;
                    igVec4f c;
                    func_001DCC60(&c, 1, *colour);
                    float amount = d * intensity;
                    c.x = c.x + r * amount;
                    c.y = c.y + g * amount;
                    c.z = c.z + b * amount;
                    c.w = c.w + a * amount;
                    if (c.x > D_004373F0[0]) {
                        c.x = D_004373F0[0];
                    }
                    if (c.y > D_004373F0[1]) {
                        c.y = D_004373F0[1];
                    }
                    if (c.z > D_004373F0[2]) {
                        c.z = D_004373F0[2];
                    }
                    if (c.w > D_004373F0[3]) {
                        c.w = D_004373F0[3];
                    }
                    *colour = func_001DC8D0(&c, 1);
                }
            }
            array->vfunc68(&uv0, 1);
            array->vfunc68(&uv1, 0);
            array->vfunc68(&positions, 1);
            array->vfunc68(&normals, 1);
            array->vfunc68(&colours, 0);
            array->vfunc68(&axisV, 1);
            array->vfunc68(&axisU, 1);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00203AC0);
#endif

/* View of the node class whose common-traversal callbacks are func_00204AB0..func_00204D80
   (name unknown): func_00204D80 stores the node being drawn in D_00473C60 and registers
   func_00204560 for every geometry class; slot 0x9C draws one geometry under a model-view
   matrix, and 0xB8 is a bit mask with one bit per drawn geometry (set when it is textured).
   Invented names (alch328). */
struct UnkGeometryDrawNode : public igNode {
    virtual void vfunc84(); /* 0x84 placeholder, signature unknown */
    virtual void vfunc88(); /* 0x88 placeholder, signature unknown */
    virtual void vfunc8C(); /* 0x8C placeholder, signature unknown */
    virtual void vfunc90(); /* 0x90 placeholder, signature unknown */
    virtual void vfunc94(); /* 0x94 placeholder, signature unknown */
    virtual void vfunc98(); /* 0x98 placeholder, signature unknown */
    virtual void vfunc9C(igGeometry* geometry, igModelViewMatrixAttr* matrix); /* 0x9C */
    unsigned char _unknown1C[0x9C];
    igBitMask* _texturedMask; /* 0xB8 */
};
extern UnkGeometryDrawNode* D_00473C60;

/* Common-traversal callback for geometry under the node in D_00473C60: the node draws the
   geometry with the current model-view matrix (NULL on an empty stack), records in its mask
   whether a texture is bound, and the geometry gets flag 4. */
extern "C" int func_00204560(igCommonTraversal* traversal, igGeometry* geometry) {
    igAttrStackManager* manager = traversal->_attrStack._ptr;
    igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[manager->_attrStackIndexTable[igModelViewMatrixAttr::_Meta->_id]];
    igModelViewMatrixAttr* top;
    if (stack->_count == 0) {
        top = NULL;
    } else {
        int last = stack->_count - 1;
        top = ((igModelViewMatrixAttr**)stack->_data)[last];
    }
    D_00473C60->vfunc9C(geometry, top);
    if (!igTextureBindAttr::_Meta || !igTextureBindAttr::_Meta->isRegistered()) {
        igTextureBindAttr::registerClass();
    }
    manager = traversal->_attrStack._ptr;
    igAttrStack* bindStack = ((igAttrStack**)manager->_attrStacks->_data)[manager->_attrStackIndexTable[igTextureBindAttr::_Meta->_id]];
    unsigned int index;
    bool textured;
    if (bindStack) {
        textured = !(bindStack->_count == 0);
    } else {
        textured = false;
    }
    igBitMask* mask = D_00473C60->_texturedMask;
    index = mask->_bitCount;
    func_002028B0(mask, index + 1);
    mask = D_00473C60->_texturedMask;
    if (textured) {
        int word = index >> 5;
        unsigned int bits = (1 << (index & 31)) | ((unsigned int*)mask->_data)[word];
        if (mask->_count != 0 && word >= 0 && word < mask->_count) {
            ((unsigned int*)mask->_data)[word] = bits;
        }
    } else {
        int word = index >> 5;
        unsigned int bits = ~(1 << (index & 31)) & ((unsigned int*)mask->_data)[word];
        if (mask->_count != 0 && word >= 0 && word < mask->_count) {
            ((unsigned int*)mask->_data)[word] = bits;
        }
    }
    func_00213D90(geometry, 4, 1);
    return 0;
}

extern "C" void func_00203AC0(char* object, igCommonTraversal* traversal);
extern "C" bool func_001A0950(igImage* image, int format, igImage* source);
extern "C" void func_0022AB20(igSorter* sorter, bool transparent, bool first);
extern "C" void func_0022AC30(igSorter* sorter);
extern igAttr* D_00473C08;
extern igAttr* D_00473C10;
extern igAttr* D_00473C18;
extern igAttr* D_00473C20;
extern igAttr* D_00473C28;
extern igAttr* D_00473C30;
extern igAttr* D_00473C38;
extern igAttr* D_00473C40;
extern igAttr* D_00473C48;
extern igAttr* D_00473C50;
extern igAttr* D_00473C58;
/* After func_00203AC0 and converting the image at 0xA0 in place (format 1), draws the node in
   five passes inside one pair of shared attributes (0x473C50/58), each pass between pushes and
   pops of the module's shared attributes: the first with the node's attributes at 0xB0 and 0x20,
   the third with 0xB4 and 0x20. */
extern "C" void func_00204750(char* object, igCommonTraversal* traversal) {
    func_00203AC0(object, traversal);
    func_001A0950(*(igImage**)(object + 0xA0), 1, *(igImage**)(object + 0xA0));
    igAttrStackManager* stack = traversal->_attrStack;
    func_0022AB20(traversal->_sorter, 0, 0);
    func_00201D50(stack, D_00473C50);
    func_00201D50(stack, D_00473C58);
    func_00201D50(stack, D_00473C28);
    func_00201D50(stack, D_00473C38);
    func_00201D50(stack, D_00473C30);
    func_00201D50(stack, D_00473C40);
    func_00201D50(stack, *(igAttr**)(object + 0xB0));
    func_00201D50(stack, *(igAttr**)(object + 0x20));
    func_0022ED40(traversal, (igNode*)object);
    func_00201E30(stack, *(igAttr**)(object + 0x20));
    func_00201E30(stack, *(igAttr**)(object + 0xB0));
    func_00201E30(stack, D_00473C40);
    func_00201E30(stack, D_00473C30);
    func_00201E30(stack, D_00473C38);
    func_00201E30(stack, D_00473C28);
    func_00201D50(stack, D_00473C08);
    func_00201D50(stack, D_00473C40);
    func_00201D50(stack, D_00473C38);
    func_0022ED40(traversal, (igNode*)object);
    func_00201E30(stack, D_00473C38);
    func_00201E30(stack, D_00473C40);
    func_00201E30(stack, D_00473C08);
    func_00201D50(stack, D_00473C20);
    func_00201D50(stack, D_00473C38);
    func_00201D50(stack, D_00473C30);
    func_00201D50(stack, D_00473C40);
    func_00201D50(stack, *(igAttr**)(object + 0xB4));
    func_00201D50(stack, *(igAttr**)(object + 0x20));
    func_0022ED40(traversal, (igNode*)object);
    func_00201E30(stack, *(igAttr**)(object + 0x20));
    func_00201E30(stack, *(igAttr**)(object + 0xB4));
    func_00201E30(stack, D_00473C40);
    func_00201E30(stack, D_00473C30);
    func_00201E30(stack, D_00473C38);
    func_00201E30(stack, D_00473C20);
    func_00201D50(stack, D_00473C18);
    func_00201D50(stack, D_00473C40);
    func_00201D50(stack, D_00473C38);
    func_0022ED40(traversal, (igNode*)object);
    func_00201E30(stack, D_00473C38);
    func_00201E30(stack, D_00473C40);
    func_00201E30(stack, D_00473C18);
    func_00201D50(stack, D_00473C48);
    func_00201D50(stack, D_00473C38);
    func_00201D50(stack, D_00473C10);
    func_0022ED40(traversal, (igNode*)object);
    func_00201E30(stack, D_00473C10);
    func_00201E30(stack, D_00473C38);
    func_00201E30(stack, D_00473C48);
    func_00201E30(stack, D_00473C58);
    func_00201E30(stack, D_00473C50);
    func_0022AC30(traversal->_sorter);
}

extern "C" int func_00204BF0(char* object, igCommonTraversal* traversal);
extern "C" void func_00204CE0(char* object, igCommonTraversal* traversal);
extern "C" void func_00204D80(char* object, igCommonTraversal* traversal);
extern "C" void func_00204750(char* object, igCommonTraversal* traversal);
/* Traverses the node's children when func_00204BF0 refuses it; otherwise updates its flags, sets
   the two texture coordinate sources at 0xB0/0xB4 from 0x30/0x34 and draws it. */
extern "C" void func_00204AB0(igNode* node, igCommonTraversal* traversal) {
    char* object = (char*)node;
    if (!func_00204BF0(object, traversal)) {
        func_0022ED40(traversal, node);
        return;
    }
    func_00204CE0(object, traversal);
    func_00204D80(object, traversal);
    (*(igTextureCoordSourceAttr**)(object + 0xB0))->setTexCoordIndex(*(int*)(object + 0x30));
    (*(igTextureCoordSourceAttr**)(object + 0xB4))->setTexCoordIndex(*(int*)(object + 0x34));
    func_00204750(object, traversal);
}


extern "C" void func_00204B50(char* object, int index, int on) {
    if (index < 8) {
        if (on) {
            *(unsigned char*)(object + 0x40) |= (unsigned char)(1 << index);
        } else {
            *(unsigned char*)(object + 0x40) &= (unsigned char)~(1 << index);
        }
    }
}


extern "C" unsigned char func_00204BB0(char* object, int index) {
    if (index >= 8) {
        return 0;
    }
    return *(unsigned char*)(object + 0x40) & (1 << index);
}

extern "C" int func_00204BE0(char* object) {
    return *(unsigned char*)(object + 0x40);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00204BF0);

extern "C" int func_002018D0(igAttrStackManager* manager, igAttr* object);
/* Sets the object's flag bits (0x40, at most 8) from the attr stack, one per object of its
   list at 0x90. */
extern "C" void func_00204CE0(char* object, igCommonTraversal* traversal) {
    igObjectList* list = *(igObjectList**)(object + 0x90);
    igAttrStackManager* manager = traversal->_attrStack;
    int count = 0;
    if (list) {
        count = list->_count;
    }
    if (count > 8) {
        count = 8;
    }
    for (int i = 0; i < count; i++) {
        func_00204B50(object, i, func_002018D0(manager, ((igAttr**)(*(igObjectList**)(object + 0x90))->_data)[i]));
    }
}

extern "C" int func_0015DFD0(igMetaObject* meta);
extern "C" igMetaObject* func_0015DF00(igMetaObject* meta, int index);

/* Draws the node's subtree with func_00204560 as the common-traversal callback of every geometry
   class (the node in D_00473C60), after emptying its two object lists at 0x28 and 0x2C; the
   callbacks the list had are put back afterwards. */
extern "C" void func_00204D80(char* object, igCommonTraversal* traversal) {
    igTraversalFunction saved[32];
    igTraversalFunctionList* functions = D_00473CB0;
    igMetaObject* meta = igGeometry::_Meta;
    int count = func_0015DFD0(meta);
    for (int i = 0; i < count; i++) {
        igMetaObject* sub = func_0015DF00(meta, i);
        saved[i] = ((igTraversalFunction*)functions->_data)[sub->_id];
        func_0022EC60(functions, sub, (igTraversalFunction)func_00204560);
    }
    D_00473C60 = (UnkGeometryDrawNode*)object;
    {
        igObjectList* list = *(igObjectList**)(object + 0x28);
        int n = list->_count;
        for (int j = 0; j < n; j++) {
            igObject* item = ((igObject**)list->_data)[j];
            if (item) {
                igObjectRef::release(item);
            }
        }
        int m = list->_count;
        for (int k = 0; k < m; k++) {
            ((igObject**)list->_data)[k] = NULL;
        }
        list->_count = 0;
    }
    {
        igObjectList* list = *(igObjectList**)(object + 0x2C);
        int n = list->_count;
        for (int j = 0; j < n; j++) {
            igObject* item = ((igObject**)list->_data)[j];
            if (item) {
                igObjectRef::release(item);
            }
        }
        int m = list->_count;
        for (int k = 0; k < m; k++) {
            ((igObject**)list->_data)[k] = NULL;
        }
        list->_count = 0;
    }
    func_0022ED40(traversal, (igNode*)object);
    for (int l = 0; l < count; l++) {
        func_0022EC60(functions, func_0015DF00(meta, l), saved[l]);
    }
}

#ifdef NON_MATCHING
extern "C" void func_00204FC0(char* object) {
    igLightAttr* light = *(igLightAttr**)(object + 0x88);
    if (light != NULL) {
        if (light->_lightType == IG_GFX_LIGHT_TYPE_POINT) {
            *(igVec3f*)(object + 0x38) = light->_cachedPosition;
            *(float*)(object + 0x44) = 1.0f;
        } else {
            *(igVec3f*)(object + 0x38) = light->_cachedDirection;
            *(float*)(object + 0x44) = 0.0f;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00204FC0);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00205030);

/* The node func_00205700 draws (seen only through slot 0x9C, which takes the same arguments as
   UnkGeometryDrawNode's). */
extern UnkGeometryDrawNode* D_00473CA8;

/* Common-traversal callback for geometry under the node in D_00473CA8 (func_00204560's twin):
   the node draws the geometry with the current model-view matrix (NULL on an empty stack). */
extern "C" int func_00205670(igCommonTraversal* traversal, igGeometry* geometry) {
    igAttrStackManager* manager = traversal->_attrStack._ptr;
    igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[manager->_attrStackIndexTable[igModelViewMatrixAttr::_Meta->_id]];
    igModelViewMatrixAttr* top;
    if (stack->_count == 0) {
        top = NULL;
    } else {
        int last = stack->_count - 1;
        top = ((igModelViewMatrixAttr**)stack->_data)[last];
    }
    D_00473CA8->vfunc9C(geometry, top);
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00205700);

void func_00207360(igMetaObject* meta) {
    func_00207370(D_00473CB0, meta);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00207370);

/* Set-up hook: a new traversal takes the common function table D_00473CB0, turns matrix
   optimization off and normal normalization on. */
void igCommonTraversal::vfunc20(int arg) {
    igTraversal::vfunc20(arg);
    if (!arg) {
        _travProcs = D_00473CB0;
        _matrixOptimization->setEnabled(false);
        _normalizeNormalsEnable->_enabled = true;
    }
}

extern "C" void func_002076C0() {
    D_00473CB0 = igTraversalFunctionList::instantiateFromPool(func_001523F0());
    igAttr::registerClass();
    igTextureBindAttr::registerClass();
    igModelViewMatrixAttr::registerClass();
    igVertexBlendMatrixAttr::registerClass();
    igTextureMatrixAttr::registerClass();
    igVertexBlendStateAttr::registerClass();
    igVertexBlendMatrixListAttr::registerClass();
}

void func_00207720() {
    if (D_00473CB0) {
        igObjectRef::release(D_00473CB0);
    }
}

/* Passes the shutdown hook on to igTraversal. */
void igCommonTraversal::vfunc24() {
    igTraversal::vfunc24();
}

/* Returns the sorter's display list for the traversal's attribute stacks (sorter slot 0x54). */
igDisplayListAttr* igCommonTraversal::vfunc70() {
    return _sorter->vfunc54(_attrStack);
}

extern "C" void func_002281D0(igSorter* sorter, igAttrStackManager* manager);
/* Resets the traversal for a new pass: opens the sorter's output unless it is already created,
   resets the attribute stack and the sorter, and empties the attribute pools and the palette
   lists. */
void igCommonTraversal::vfunc74() {
    if (!_sorter->_outputCreated) {
        func_002281D0(_sorter, _attrStack);
    }
    _timeBuffered = false;
    _attrStack->vfunc54();
    _sorter->vfunc58();
    _matrixPool->_freeIndex = 0;
    _blendMatrixPool->_freeIndex = 0;
    _texMatPool->_freeIndex = 0;
    _vertexBlendMatListPool->_freeIndex = 0;
    _blendMatricesAttrPool->_freeIndex = 0;
    _matrixObjectPool->_freeIndex = 0;
    _projectionMatrixPool->_freeIndex = 0;
    _timePool->_freeIndex = 0;
    _boneMatrixPaletteList->_count = 0;
    _blendMatrixPaletteList->_count = 0;
}

extern "C" igResult func_001DB2E0(igMatrix44f* dst, const igMatrix44f* src);

extern "C" void func_00207860(igCommonTraversal* traversal, const igMatrix44f* viewMat) {
    func_001D9F90(&traversal->_viewMat, viewMat);
    func_001DB2E0(&traversal->_viewMatInv, viewMat);
}

extern "C" void func_00200A30(igAttrStackManager* stack, igMetaObject* meta, igAttrDefaultManager* defaults,
                              igCapabilityManager* capabilities);
/* Sets the traversal's default and capability managers and hands them to the attribute stack. */
extern "C" void func_002078B0(igCommonTraversal* traversal, igAttrDefaultManager* defaults,
                              igCapabilityManager* capabilities) {
    traversal->_capabilityManager = capabilities;
    traversal->_defaultManager = defaults;
    func_00200A30(traversal->_attrStack, igAttr::_Meta, traversal->_defaultManager, traversal->_capabilityManager);
}

/* hand: alch370. Sets the visual context; with none, holds new generic default and capability
   managers, else creates the managers still missing for that context; hands changed managers
   to the attribute stack (func_002078B0). */
void igCommonTraversal::vfunc68(igVisualContext* context) {
    bool changed;
    _vc = context;
    changed = false;
    if (!context) {
        _defaultManager.instantiateAs<igGenericAttrDefaultManager>(func_00160E30(this));
        _capabilityManager.instantiateAs<igGenericCapabilityManager>(func_00160E30(this));
        changed = true;
    } else {
        if (!_defaultManager) {
            igRef<igVisualContextAttrDefaultManager> manager(
                igVisualContextAttrDefaultManager::instantiateFromPool(func_00160E30(this)), igTakeOver);
            manager->setVisualContext(context);
            _defaultManager = manager;
            changed = true;
        }
        if (!_capabilityManager) {
            igRef<igVisualContextCapabilityManager> manager(
                igVisualContextCapabilityManager::instantiateFromPool(func_00160E30(this)), igTakeOver);
            manager->setVisualContext(context);
            _capabilityManager = manager;
            changed = true;
        }
    }
    if (changed) {
        func_002078B0(this, _defaultManager, _capabilityManager);
    }
}

extern "C" igModelViewMatrixAttr* func_00207CB0(igCommonTraversal* traversal, const igMatrix44f& m) {
    igModelViewMatrixAttrPool* pool = traversal->_matrixPool;
    if (pool->_freeIndex >= pool->_count) {
        func_0022AF20(pool, (igObject* (*)(igMemoryPool*))igModelViewMatrixAttr::instantiateFromPool);
    }
    igModelViewMatrixAttr* attr = ((igModelViewMatrixAttr**)pool->_data)[pool->_freeIndex++];
    attr->setM(m);
    func_00201A90(traversal->_attrStack, attr);
    return attr;
}

/* Pops the model-view matrix attribute off the traversal's attribute stacks. */
extern "C" void func_00207D50(igCommonTraversal* traversal) {
    func_00201C10(traversal->_attrStack, igModelViewMatrixAttr::_Meta);
}

#ifdef NON_MATCHING
/* Starts a traversal: with a visual context, applies the clear and projection-matrix
   attributes' defaults to it; pushes the view matrix, the user time when one is set, and the
   default time attribute stamped with the current time. */
void igCommonTraversal::vfunc54(igNode* node) {
    if (_vc) {
        if (!igClearAttr::_Meta || !igClearAttr::_Meta->isRegistered()) {
            igClearAttr::registerClass();
        }
        igAttrStackManager* manager = _attrStack;
        igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[manager->_attrStackIndexTable[igClearAttr::_Meta->_id]];
        stack->_default->readFromContext(_vc);
        if (!igProjectionMatrixAttr::_Meta || !igProjectionMatrixAttr::_Meta->isRegistered()) {
            igProjectionMatrixAttr::registerClass();
        }
        manager = _attrStack;
        stack = ((igAttrStack**)manager->_attrStacks->_data)[manager->_attrStackIndexTable[igProjectionMatrixAttr::_Meta->_id]];
        stack->_default->readFromContext(_vc);
    }
    func_00207CB0(this, _viewMat);
    if (_userTimeState) {
        vfunc78(_timeLong);
    }
    long time = vfunc60();
    _defaultTimeAttr->_time = time;
    igAttr* attr = _defaultTimeAttr;
    igAttrStackManager* manager = _attrStack;
    int index = attr->_cachedUnitID + manager->_attrStackIndexTable[attr->_cachedAttrIndex];
    igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[index];
    stack->push(attr);
    func_00201EF0(manager, stack, index);
    igTraversal::vfunc54(node);
}
/* Starts an apply (slot 0x54), in assembly: like igCompileTraversal's, it works from the clear
   and projection-matrix attributes, pushes a model-view matrix (func_00207CB0) and refreshes an
   attribute stack (func_00201EF0), then runs igTraversal's empty body. */
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc54__17igCommonTraversalFP6igNode);
#endif

/* Pushes a time onto _timeStack; slot 0x60 then answers with it until slot 0x7C pops it. */
void igCommonTraversal::vfunc78(long time) {
    int index = _timeStack->getCount();
    igLongStack* stack = _timeStack;
    if (index < stack->getCapacity()) {
        stack->_count++;
    } else {
        func_0013A480(stack, index + 1, sizeof(long));
    }
    ((long*)stack->_data)[index] = time;
}

#ifdef NON_MATCHING
/* Ends a traversal: pops the model-view matrix, the user time when one is set, and the default
   time attribute (the inline pop written out, as vfunc54 writes its push), then runs the base
   traversal's end. */
void igCommonTraversal::vfunc58(igNode* node) {
    igAttrStackManager* manager;
    int index;
    igAttrStack* stack;
    igAttr* attr;
    int last;
    func_00207D50(this);
    if (_userTimeState) {
        vfunc7C();
    }
    attr = _defaultTimeAttr;
    manager = _attrStack;
    index = attr->_cachedUnitID + manager->_attrStackIndexTable[attr->_cachedAttrIndex];
    stack = manager->_attrStacks->get(index);
    last = stack->_count - 1;
    attr = ((igAttr**)stack->_data)[last];
    if (stack->_popProc) {
        ((void (*)(igAttr*, void*))stack->_popProc)(attr, manager->_popProcData);
    }
    stack->_count--;
    func_00201EF0(manager, stack, index);
    igTraversal::vfunc58(node);
}
/* Ends an apply (slot 0x58), in assembly: pops the model-view matrix (func_00207D50), refreshes
   an attribute stack (func_00201EF0) and runs igTraversal's empty body. */
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc58__17igCommonTraversalFP6igNode);
#endif

/* Pops the top time off _timeStack (pushed by slot 0x78). */
void igCommonTraversal::vfunc7C() {
    _timeStack->_count--;
}


/* Orders the segment override names (igStringObj) by text, for the sorted search. */
extern "C" int func_00208110(igStringObj** a, igStringObj** b) {
    const char* nameA = (*a)->_buffer;
    if (!nameA) {
        nameA = D_003F0408;
    }
    const char* nameB = (*b)->_buffer;
    if (!nameB) {
        nameB = D_003F0408;
    }
    return strcmp(nameA, nameB);
}

#ifdef NON_MATCHING
extern "C" void func_0016ACE0(igStringObj* string, const char* value);
extern "C" void func_0016AEE0(igStringObj* string);
/* Pushes a node on the named segment override stack; a name not in the list is inserted at its
   sorted place with a new empty stack at the same index. */
extern "C" void func_00208140(igCommonTraversal* traversal, const char* name, igNode* graph) {
    igNodeList* stack;
    igStringObj* key = igStringObj::instantiateFromPool(NULL);
    func_0016ACE0(key, name);
    func_0016AEE0(key);
    igStringObjList* names = traversal->_segmentOverrideNames;
    int index = names->sortedFind(key, func_00208110);
    if (index < 0) {
        int pos = traversal->_segmentOverrideNames->insertSorted(key, func_00208110);
        stack = ig_node_list_instantiate_from_pool(NULL);
        traversal->_segmentOverrideStacks->insert(pos, stack);
        igObjectRef::release(stack);
    } else {
        stack = ((igNodeList**)traversal->_segmentOverrideStacks->_data)[index];
    }
    func_00161B00(stack, graph);
    igObjectRef::release(key);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00208140);
#endif

#ifdef NON_MATCHING
extern "C" void func_0016ACE0(igStringObj* string, const char* value);
extern "C" void func_0016AEE0(igStringObj* string);

/* Pops the top node of the named segment override stack and returns it; the name and its
   stack are dropped when the stack is left empty. NULL for a name not in the list. */
extern "C" igNode* func_002082C0(igTraversal* traversal, const char* name) {
    igCommonTraversal* common = (igCommonTraversal*)traversal;
    igStringObj* key = igStringObj::instantiateFromPool(NULL);
    func_0016ACE0(key, name);
    func_0016AEE0(key);
    igStringObjList* names = common->_segmentOverrideNames;
    int index = names->sortedFind(key, func_00208110);
    if (index < 0) {
        return NULL;
    }
    igNodeList* stack = ((igNodeList**)common->_segmentOverrideStacks->_data)[index];
    igNode* top = stack->get(stack->getCount() - 1);
    stack->removeAt(stack->_count - 1);
    if (stack->_count == 0) {
        common->_segmentOverrideNames->removeAt(index);
        common->_segmentOverrideStacks->removeAt(index);
    }
    igObjectRef::release(key);
    return top;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002082C0);
#endif

extern "C" void func_0016ACE0(igStringObj* string, const char* value);
extern "C" void func_0016AEE0(igStringObj* string);
/* Returns the top node of the named segment override stack without popping it; NULL for an
   empty name or a name not in the list. */
extern "C" igNode* func_002084F0(igTraversal* traversal, const char* name) {
    igRef<igStringObj> key(igStringObj::instantiateFromPool(func_00160E30(traversal)), igTakeOver);
    func_0016ACE0(key, name);
    func_0016AEE0(key);
    if (key->_length == 0) {
        return NULL;
    }
    igStringObjList* names = ((igCommonTraversal*)traversal)->_segmentOverrideNames;
    int index = names->sortedFind(key, func_00208110);
    if (index < 0) {
        return NULL;
    }
    igNodeList* stack = ((igNodeList**)((igCommonTraversal*)traversal)->_segmentOverrideStacks->_data)[index];
    return stack->get(stack->getCount() - 1);
}

/* A view of the group class with meta D_00472980 (traversal-table index 28; its only other
   user is game func_003147C0); the class name is unknown. */
struct UnkMaskGroup : public igGroup {
    igBitMask* _childMask; /* 0x20 */
};

/* Traverses each child whose bit is set in the group's mask; stops on 1, returns 2 on 2. */
extern "C" int func_00208650(igTraversal* traversal, igObject* object) {
    int i;
    UnkMaskGroup* group = (UnkMaskGroup*)object;
    int count;
    igBitMask* mask;
    mask = group->_childMask;
    if (group->_childList) {
        count = group->_childList->_count;
    } else {
        count = 0;
    }
    for (i = 0; i < count; i++) {
        if (((unsigned int*)mask->_data)[(unsigned int)i >> 5] & (1 << (i & 0x1F))) {
            int result = func_0022EA60(traversal, ((igNode**)group->_childList->_data)[i]);
            if (result == 1) {
                break;
            }
            if (result == 2) {
                return 2;
            }
        }
    }
    return 0;
}

extern "C" int func_00208730(igTraversal* traversal, igMorphInstance* instance) {
    if (instance->_flags & 0x20) {
        return 0;
    }
    func_0021FD90(instance, traversal->vfunc60());
    return func_00209FF0(traversal, instance);
}

struct UnkMorphNode;
extern "C" void func_00220BB0(UnkMorphNode* node, long time);

/* The morph node's traversal callback (func_00208730's twin): unless flag 0x20 is set, updates
   the morph at the traversal's time and traverses the geometry with normal normalisation
   pushed. */
extern "C" int func_002087A0(igCommonTraversal* traversal, igGeometry* node) {
    int result;
    if (node->_flags & 0x20) {
        return 0;
    }
    func_00220BB0((UnkMorphNode*)node, traversal->vfunc60());
    func_00201A90(traversal->_attrStack, traversal->_normalizeNormalsEnable);
    result = func_00209FF0(traversal, node);
    func_00201B60(traversal->_attrStack, traversal->_normalizeNormalsEnable);
    return result;
}

/* View of the geometry class whose common-traversal callback is func_00208830 (name unknown):
   a fade by the distance of its centre from the eye. Invented names (alch324, rename37). */
/* Its progressive-mesh data at 0x2C, as func_002211F0 reads it (invented names, rename37). */
struct UnkLodData {
    unsigned char _unknown00[0xC];
    igIndexArray* _indices; /* 0x0C: the full-detail triangle list */
    igUnsignedShortList* _collapseTo; /* 0x10: per vertex, the vertex it collapses into */
    igUnsignedShortList* _vertexCounts; /* 0x14: per triangle count, the vertex count it keeps */
    unsigned int _minCount; /* 0x18: triangle counts at alpha 0 and 1 */
    unsigned int _maxCount; /* 0x1C */
    unsigned short _vertexCount; /* 0x20 */
};
struct UnkFadeGeometry : public igGeometry {
    UnkLodData* _lod; /* 0x2C */
    igIndexArray* _indices; /* 0x30: the drawn triangle list */
    unsigned char _unknown34[4];
    igBitMask* _collapsed; /* 0x38: the vertices the ones restored this step had collapsed into */
    unsigned int _lastCount; /* 0x3C: triangle count drawn last */
    unsigned int _count; /* 0x40 */
    unsigned short _lastVertex; /* 0x44: highest vertex kept last */
    unsigned short _vertex; /* 0x46 */
    int _fadeMode; /* 0x48: 0 linear, 1 squared, 2 square root, 3 always opaque */
    igVec3f _center; /* 0x4C */
    float _near; /* 0x58: fully opaque at or below this distance */
    float _far; /* 0x5C: fully transparent at or beyond this distance */
};
extern "C" void func_002211F0(UnkFadeGeometry* geometry, float alpha);
/* Fades the geometry by the eye-space distance of its centre (through the current model-view
   matrix), then draws it as a geometry. */
extern "C" int func_00208830(igCommonTraversal* traversal, UnkFadeGeometry* geometry) {
    igVec3f eye;
    igVec3f center = geometry->_center;
    igAttrStackManager* manager = traversal->_attrStack._ptr;
    igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[manager->_attrStackIndexTable[igModelViewMatrixAttr::_Meta->_id]];
    igModelViewMatrixAttr* top;
    if (stack->_cachedOverride >= 0) {
        top = ((igModelViewMatrixAttr**)stack->_data)[stack->_cachedOverride];
    } else if (stack->_count != 0) {
        int last = stack->_count - 1;
        top = ((igModelViewMatrixAttr**)stack->_data)[last];
    } else {
        top = (igModelViewMatrixAttr*)(igAttr*)stack->_default;
    }
    const igMatrix44f* matrix = &top->_m;
    if (geometry->_flags & 0x20) {
        return 0;
    }
    func_001DC690(&eye, &center, matrix);
    float distance = sqrtf(eye.x * eye.x + eye.y * eye.y + eye.z * eye.z);
    float nearD = geometry->_near;
    float farD = geometry->_far;
    if (distance <= nearD || geometry->_fadeMode == 3) {
        func_002211F0(geometry, 1.0f);
    } else if (distance >= farD) {
        func_002211F0(geometry, 0.0f);
    } else {
        float t = (farD - distance) / (farD - nearD);
        if (geometry->_fadeMode == 0) {
            func_002211F0(geometry, t);
        } else if (geometry->_fadeMode == 1) {
            func_002211F0(geometry, t * t);
        } else if (geometry->_fadeMode == 2) {
            func_002211F0(geometry, sqrtf(t));
        }
    }
    return func_00209FF0(traversal, geometry);
}

#ifdef NON_MATCHING
extern igMetaField* igTextureMatrixAttr_k_m;
extern igMetaField* igVertexBlendMatrixAttr_k_m;
/* igTransform's common-traversal push: updates the transform for the traversal's time, then
   pushes a pooled matrix attribute for its target (0: model-view, 9..16: texture matrix unit
   target - 9, else vertex blend matrix target - 1) holding the transform's matrix times the
   current top of that stack (or the matrix alone on an empty stack); the transform keeps the
   attribute in _mvm. Returns the pushed matrix. */
extern "C" igObject* func_00208A10(igObject* a, igObject* b) {
    igTransform* transform = (igTransform*)a;
    igCommonTraversal* traversal = (igCommonTraversal*)b;
    transform->vfunc94(traversal->vfunc60());
    int target = transform->_target;
    igAttrStackManager* manager = traversal->_attrStack;
    igMatrix44f* prev = NULL;
    switch (target) {
    case 0: {
        igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[manager->_attrStackIndexTable[igModelViewMatrixAttr::_Meta->_id]];
        igModelViewMatrixAttr* top;
        if (stack->_count == 0) {
            top = NULL;
        } else {
            int last = stack->_count - 1;
            top = ((igModelViewMatrixAttr**)stack->_data)[last];
        }
        if (top) {
            prev = &top->_m;
        }
        igModelViewMatrixAttrPool* pool = traversal->_matrixPool;
        if (pool->_freeIndex >= pool->_count) {
            func_0022AF20(pool, (igObject* (*)(igMemoryPool*))igModelViewMatrixAttr::instantiateFromPool);
        }
        igModelViewMatrixAttr* attr = ((igModelViewMatrixAttr**)pool->_data)[pool->_freeIndex++];
        if (prev) {
            func_001D9B90(&attr->_m, &transform->_m, prev);
        } else {
            attr->setM(transform->_m);
        }
        int index = attr->_cachedUnitID + manager->_attrStackIndexTable[attr->_cachedAttrIndex];
        igAttrStack* push = ((igAttrStack**)manager->_attrStacks->_data)[index];
        push->push(attr);
        func_00201EF0(manager, push, index);
        transform->_mvm = attr;
        return (igObject*)&attr->_m;
    }
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16: {
        int unit = target - 9;
        igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[unit + manager->_attrStackIndexTable[igTextureMatrixAttr::_Meta->_id]];
        igTextureMatrixAttr* top;
        if (stack->_count == 0) {
            top = NULL;
        } else {
            int last = stack->_count - 1;
            top = ((igTextureMatrixAttr**)stack->_data)[last];
        }
        if (top) {
            prev = &top->_m;
        }
        igTextureMatrixAttrPool* pool = traversal->_texMatPool;
        if (pool->_freeIndex >= pool->_count) {
            func_0022AF20(pool, (igObject* (*)(igMemoryPool*))igTextureMatrixAttr::instantiateFromPool);
        }
        igTextureMatrixAttr* attr = ((igTextureMatrixAttr**)pool->_data)[pool->_freeIndex++];
        attr->_outputElementCount = -1;
        attr->_isProjective = false;
        attr->setCachedUnitID(unit);
        if (prev) {
            func_001D9B90((igMatrix44f*)((char*)attr + igTextureMatrixAttr_k_m->_offset), &transform->_m, prev);
        } else {
            attr->setM(transform->_m);
        }
        int index = attr->_cachedUnitID + manager->_attrStackIndexTable[attr->_cachedAttrIndex];
        igAttrStack* push = ((igAttrStack**)manager->_attrStacks->_data)[index];
        push->push(attr);
        func_00201EF0(manager, push, index);
        transform->_mvm = attr;
        return (igObject*)((char*)attr + igTextureMatrixAttr_k_m->_offset);
    }
    default: {
        int unit = target - 1;
        igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[unit + manager->_attrStackIndexTable[igVertexBlendMatrixAttr::_Meta->_id]];
        igVertexBlendMatrixAttr* top;
        if (stack->_count == 0) {
            top = NULL;
        } else {
            int last = stack->_count - 1;
            top = ((igVertexBlendMatrixAttr**)stack->_data)[last];
        }
        if (top) {
            prev = (igMatrix44f*)((char*)top + igVertexBlendMatrixAttr_k_m->_offset);
        }
        igVertexBlendMatrixAttrPool* pool = traversal->_blendMatrixPool;
        if (pool->_freeIndex >= pool->_count) {
            func_0022AF20(pool, (igObject* (*)(igMemoryPool*))igVertexBlendMatrixAttr::instantiateFromPool);
        }
        igVertexBlendMatrixAttr* attr = ((igVertexBlendMatrixAttr**)pool->_data)[pool->_freeIndex++];
        attr->setCachedUnitID(unit);
        if (prev) {
            func_001D9B90((igMatrix44f*)((char*)attr + igVertexBlendMatrixAttr_k_m->_offset), &transform->_m, prev);
        } else {
            attr->setM(transform->_m);
        }
        int index = attr->_cachedUnitID + manager->_attrStackIndexTable[attr->_cachedAttrIndex];
        igAttrStack* push = ((igAttrStack**)manager->_attrStacks->_data)[index];
        push->push(attr);
        func_00201EF0(manager, push, index);
        transform->_mvm = attr;
        return (igObject*)((char*)attr + igVertexBlendMatrixAttr_k_m->_offset);
    }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00208A10);
#endif

extern "C" void func_00201EF0(igAttrStackManager* manager, igAttrStack* stack, int index);

extern "C" int func_00209080(igObject* unused, igTransform* transform, igCommonTraversal* traversal) {
    int result;
    igAttrStackManager* manager = traversal->_attrStack._ptr; /* hand: ctor2, the held pointer read directly: operator T*() moves manager from s2 to s0 */
    int target = transform->_target;
    result = func_0022ED40(traversal, transform);
    int unit = 0;
    igMetaObject* meta;
    switch (target) {
    case 0:
        meta = igModelViewMatrixAttr::_Meta;
        break;
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        meta = igTextureMatrixAttr::_Meta;
        unit = target - 9;
        break;
    default:
        unit = target - 1;
        meta = igVertexBlendMatrixAttr::_Meta;
        break;
    }
    int index = unit + manager->_attrStackIndexTable[meta->_id];
    igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[index];
    int last = stack->_count - 1;
    igAttr* top = ((igAttr**)stack->_data)[last];
    if (stack->_popProc) {
        ((void (*)(igAttr*, void*))stack->_popProc)(top, manager->_popProcData);
    }
    stack->_count--;
    func_00201EF0(manager, stack, index);
    if (result == 2) {
        return 2;
    }
    return 0;
}

extern "C" int func_002091E0(igTraversal* traversal, igObject* object) {
    return ((igActor*)object)->vfunc8C((igCommonTraversal*)traversal);
}

#ifdef NON_MATCHING
extern "C" void func_002094E0(igActor* actor, igCommonTraversal* traversal);
extern "C" int func_002094C0(int* value);
extern "C" int func_002094D0(int* value);
extern "C" void func_00209470(int unused, igCommonTraversal* traversal);

/* hand: alch360. The hierarchy update of igActor::vfunc8C (an inline member, ruling alch357), skipped when the actor cache is off and the
   animation system reports the hierarchy up to date. */
inline void igActor::updateHierarchy(igCommonTraversal* traversal, igMatrix44f* localPose) {
    if (!_actorCacheUsed) {
        if (_animationSystem->getHierarchyUpdated()) {
            return;
        }
        _animationSystem->setHierarchyUpdated(true);
    }
    igAnimationHierarchy* hierarchy = _animationSystem->_animHierarchy;
    igAnimationModifierList* modifiers = _modifierList;
    igMatrix44f* bones = _actorCacheUsed ? _boneMatrixCacheArray : _animationSystem->getBoneMatrixArray();
    igMatrix44f* blends = _actorCacheUsed ? _blendMatrixCacheArray : _animationSystem->getBlendMatrixArray();
    hierarchy->vfunc54(traversal, this, localPose, bones, blends, modifiers);
}

int igActor::vfunc8C(igCommonTraversal* traversal) {
    if (_update) {
        igAttrStackManager* manager = traversal->_attrStack;
        igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[manager->_attrStackIndexTable[igModelViewMatrixAttr::_Meta->_id]];
        igModelViewMatrixAttr* top;
        if (stack->_count == 0) {
            top = NULL;
        } else {
            int last = stack->_count - 1;
            top = ((igModelViewMatrixAttr**)stack->_data)[last];
        }
        func_001D9F90(&_mvmWhenTraversed, &top->_m);
        func_001D9F90(&_inverseViewWhenTraversed, &traversal->_viewMatInv);
        if (_modifierList->_count == 0 && !_forceActorCacheUse) {
            _actorCacheUsed = false;
        } else {
            _actorCacheUsed = true;
        }
        igMatrix44f* mvm = &_mvmWhenTraversed;
        igMatrix44f* transform = (igMatrix44f*)((char*)this + igActor_k_transform->_offset);
        igMatrix44f* cache = _actorCacheUsed ? _boneMatrixCacheArray : _animationSystem->getBoneMatrixArray();
        func_001D9B90(cache, transform, mvm);
        updateHierarchy(traversal, _animationSystem->vfunc58(traversal, this));
    }
    if (_render) {
        func_002094E0(this, traversal);
        int result = func_002094D0((int*)&_appearance) ? func_00200050((igAppearance*)func_002094C0((int*)&_appearance), traversal) : 0;
        func_00209470((int)this, traversal);
        return result;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc8C__7igActorFP17igCommonTraversal);
#endif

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

#ifdef NON_MATCHING
/* hand: alch437. Pushes the actor's bone and blend matrix palettes and the blend palette
   length onto the traversal's palette lists (func_00209470 pops them; the lists are typed
   as transform lists but hold the matrix arrays). 32 diffs, registers only: in each append
   the target colours the count above the list (hard-functions row). */
extern "C" void func_002094E0(igActor* actor, igCommonTraversal* traversal) {
    igMatrix44f* blends;
    igMatrix44f* bones;
    int length;
    if (actor->_actorCacheUsed) {
        bones = actor->_boneMatrixCacheArray;
    } else {
        bones = actor->_animationSystem->getBoneMatrixArray();
    }
    traversal->_boneMatrixPaletteList->append((igTransform*)bones);
    length = actor->_animationSystem->_animHierarchy->getJointCount();
    if (actor->_actorCacheUsed) {
        blends = actor->_blendMatrixCacheArray;
    } else {
        blends = actor->_animationSystem->getBlendMatrixArray();
    }
    traversal->_blendMatrixPaletteList->append((igTransform*)blends);
    traversal->_blendMatrixPaletteLengths->append(length);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002094E0);
#endif

/* hand: alch312. A view of the igTransform subclass with meta D_00473000 (name unknown;
   func_0020CBA0 is its common-traversal callback): a world matrix at 0x6C and an
   igMatrixObject at 0xAC that receives it. */
struct UnkWorldTransform : public igTransform {
    igMatrix44f _world; /* 0x6C */
    igObject* _matrixObject; /* 0xAC */
};
extern "C" void func_0021E930(UnkWorldTransform* node, igCommonTraversal* traversal, igMatrix44f* matrix, long time);

extern "C" int func_00209660(igCommonTraversal* traversal, igNode* node) {
    igAttrStackManager* manager = traversal->_attrStack._ptr;
    igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[manager->_attrStackIndexTable[igModelViewMatrixAttr::_Meta->_id]];
    if (stack->_count) {
        int last = stack->_count - 1;
        igModelViewMatrixAttr* top = ((igModelViewMatrixAttr**)stack->_data)[last];
        igMatrix44f* matrix = &top->_m;
        func_0021E930((UnkWorldTransform*)node, traversal, matrix, traversal->vfunc60());
    } else {
        igMatrix44f identity;
        func_0021E930((UnkWorldTransform*)node, traversal, &identity, traversal->vfunc60());
    }
    return 0;
}

extern "C" void func_00209740(igObject* a, igObject* b) {
    igCommonTraversal* traversal = (igCommonTraversal*)a;
    igObject* result = func_00208A10(b, traversal);
    igMatrix44f* matrix = (igMatrix44f*)((char*)b + D_00473030->_offset);
    func_001D9F90(matrix, (const igMatrix44f*)result);
    func_00209080(result, (igTransform*)b, traversal);
}

extern igMetaField* D_00473020;

/* Updates the transform for the traversal's time (slot 0x94), copies the model-view stack's top
   matrix (or the identity when the stack is empty) to the object's D_00473020 field, then
   runs func_00209660 on it. */
extern "C" int func_002097B0(igCommonTraversal* traversal, igObject* object) {
    igTransform* transform = (igTransform*)object;
    transform->vfunc94(traversal->vfunc60());
    igAttrStackManager* manager = traversal->_attrStack;
    igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[manager->_attrStackIndexTable[igModelViewMatrixAttr::_Meta->_id]];
    igMatrix44f* matrix = NULL;
    igModelViewMatrixAttr* top;
    if (stack->_count == 0) {
        top = NULL;
    } else {
        int last = stack->_count - 1;
        top = ((igModelViewMatrixAttr**)stack->_data)[last];
    }
    if (top) {
        matrix = &top->_m;
    }
    igMatrix44f* dst = (igMatrix44f*)((char*)transform + D_00473020->_offset);
    if (matrix) {
        func_001D9F90(dst, matrix);
    } else {
        func_001D9A20(dst);
    }
    return func_00209660(traversal, transform);
}

extern igMetaField* D_00473020;
extern "C" int func_002097B0(igCommonTraversal* traversal, igObject* object);
struct UnkSelectNode;
extern "C" igObject* func_0021CE00(UnkSelectNode* node, int index);
/* The node class of meta D_00473010 (name unknown): an igNode with an object list at 0x1C whose
   entries are UnkSelectNode records, and a slot 0x84 that the callback below calls first.
   Invented name (nulldef4). */
struct UnkMatrixSelectNode : public igNode {
    virtual void vfunc84(); /* 0x84 placeholder, signature unknown */
    igObjectList* _list; /* 0x1C */
};

/* igCommonTraversal's callback for meta D_00473010: calls the node's slot 0x84, then for each
   entry takes its first object, pushes a pooled model-view matrix attribute set to the matrix
   at that object's D_00473020 field, runs func_002097B0 on the object and pops the attribute. */
extern "C" int func_002098A0(igTraversal* t, igObject* o) {
    igCommonTraversal* traversal = (igCommonTraversal*)t;
    UnkMatrixSelectNode* node = (UnkMatrixSelectNode*)o;
    igAttrStackManager* stack;
    int count;
    int i;
    igObject* child;
    igMatrix44f* matrix;
    igModelViewMatrixAttrPool* pool;
    igModelViewMatrixAttr* attr;
    node->vfunc84();
    count = node->_list->_count;
    stack = traversal->_attrStack;
    for (i = 0; i < count; i++) {
        child = func_0021CE00(((UnkSelectNode**)node->_list->_data)[i], 0);
        pool = traversal->_matrixPool;
        matrix = (igMatrix44f*)((char*)child + D_00473020->_offset);
        if (pool->_freeIndex >= pool->_count) {
            func_0022AF20(pool, (igObject* (*)(igMemoryPool*))igModelViewMatrixAttr::instantiateFromPool);
        }
        attr = ((igModelViewMatrixAttr**)pool->_data)[pool->_freeIndex++];
        attr->setM(*matrix);
        func_00201A90(stack, attr);
        func_002097B0(traversal, child);
        func_00201B60(stack, attr);
    }
    return 0;
}

extern "C" void func_00202500(igBillboard* billboard, igMatrix44f* out, const igMatrix44f* modelView,
                              const igMatrix44f* viewInverse);
/* igBillboard's common-traversal callback: the billboard matrix from the current model-view
   (the top of the model-view stack times the inverse view, or the identity), times the view,
   pushed as a model-view attribute the billboard keeps in _mvm; returns 2 when the children
   return 2. The matrix locals have no identity call, so they are raw storage. */
extern "C" int func_002099E0(igCommonTraversal* traversal, igBillboard* billboard) {
    igAttrStackManager* manager = traversal->_attrStack._ptr;
    igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[manager->_attrStackIndexTable[igModelViewMatrixAttr::_Meta->_id]];
    const igMatrix44f* inverse = &traversal->_viewMatInv;
    igModelViewMatrixAttr* top;
    if (stack->_count == 0) {
        top = NULL;
    } else {
        int last = stack->_count - 1;
        top = ((igModelViewMatrixAttr**)stack->_data)[last];
    }
    float m[4][4];
    float modelView[4][4];
    if (top) {
        func_001D9B90((igMatrix44f*)modelView, &top->_m, inverse);
        func_00202500(billboard, (igMatrix44f*)m, (const igMatrix44f*)modelView, inverse);
    } else {
        func_00202500(billboard, (igMatrix44f*)m, &D_00437160, inverse);
    }
    igModelViewMatrixAttrPool* pool = traversal->_matrixPool;
    if (pool->_freeIndex >= pool->_count) {
        func_0022AF20(pool, (igObject* (*)(igMemoryPool*))igModelViewMatrixAttr::instantiateFromPool);
    }
    igModelViewMatrixAttr* attr = ((igModelViewMatrixAttr**)pool->_data)[pool->_freeIndex++];
    billboard->_mvm = attr;
    func_001D9B90(&attr->_m, (const igMatrix44f*)m, &traversal->_viewMat);
    func_00201A90(traversal->_attrStack, attr);
    int result = func_0022ED40(traversal, billboard);
    func_00201B60(traversal->_attrStack, attr);
    if (result == 2) {
        return 2;
    }
    return 0;
}

#ifdef NON_MATCHING
extern "C" void func_0013A8E0(igDataList* list, int count, const int* items);

/* igAttrSet traversal: pushes the set's attributes (each stack's override mark set on its first
   push), hands the flushed attributes to the sorter's display list when the set is a trigger,
   traverses the children, then pops the attributes in reverse order. */
extern "C" int func_00209BA0(igCommonTraversal* traversal, igAttrSet* set) {
    igAttrList* list = set->_attributes;
    igAttrStackManager* manager = traversal->_attrStack;
    igAttr** it = (igAttr**)list->_data;
    igAttr** end = it + list->_count;
    for (; it < end; it++) {
        igAttr* attr = *it;
        int index = attr->_cachedUnitID + manager->_attrStackIndexTable[attr->_cachedAttrIndex];
        igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[index];
        if (stack->_cachedOverride < 0) {
            stack->_cachedOverride = stack->_count;
        }
        stack->push(attr);
        func_00201EF0(manager, stack, index);
    }
    if (set->_trigger) {
        func_00200E70(traversal->_attrStack, traversal->_flushedAttrs);
        func_0013A8E0(traversal->_sorter->_dlist->_contents, traversal->_flushedAttrs->_count, (const int*)traversal->_flushedAttrs->_data);
    }
    int result = func_0022ED40(traversal, set);
    if (it) {
        igAttr** begin = (igAttr**)list->_data;
        for (it--; it >= begin; it--) {
            igAttr* attr = *it;
            int index = attr->_cachedUnitID + manager->_attrStackIndexTable[attr->_cachedAttrIndex];
            igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[index];
            int last = stack->_count - 1;
            igAttr* top = ((igAttr**)stack->_data)[last];
            if (stack->_popProc && top == attr) {
                ((void (*)(igAttr*, void*))stack->_popProc)(top, manager->_popProcData);
            }
            stack->_count--;
            if (stack->_count == stack->_cachedOverride) {
                stack->_cachedOverride = -1;
            }
            func_00201EF0(manager, stack, index);
        }
    }
    if (result == 2) {
        return 2;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00209BA0);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00209DE0);

#ifdef NON_MATCHING
extern "C" igModelViewMatrixAttr* func_00113160();
extern "C" void func_00115310(igVertexBlendMatrixListAttr* attr, igMatrix44f* transform, igMatrix44f* inverse);
extern "C" void* func_0014F570(void* block, size_t size, unsigned short alignment);
extern igMetaField* igVertexBlendMatrixListAttr_k_skeletonTransform;
extern igMetaField* igVertexBlendMatrixListAttr_k_skeletonInverseTransform;
extern igMetaField* igMatrixObject_k_m;
extern "C" void func_00229CC0(igSorter* sorter, igGeometry* geometry, igAttrStackManager* manager);
/* Draws a geometry through the sorter: under a skinned matrix list (a non-empty blend matrix
   list stack) it pushes the identity model-view and a copy of the top list's matrices; with
   vertex blending enabled it pushes the bone palette's last matrix as the model-view. */
extern "C" int func_00209FF0(igTraversal* t, igGeometry* geometry) {
    igCommonTraversal* traversal = (igCommonTraversal*)t;
    if (!geometry->_trigger) {
        return 0;
    }
    if (geometry->_flags & 0x20) {
        return 0;
    }
    igAttrStackManager* manager = traversal->_attrStack;
    igMetaObject* meta = igVertexBlendMatrixListAttr::_Meta;
    igVertexBlendMatrixListAttr* attr = NULL;
    bool skinned;
    bool pushed = false;
    int index = manager->_attrStackIndexTable[meta->_id];
    skinned = !(((igAttrStack**)manager->_attrStacks->_data)[index]->_count == 0);
    int count;
    igModelViewMatrixAttr* mvm = NULL;
    if (skinned) {
        igAttrStack* stack;
        igVertexBlendMatrixListAttrPool* pool;
        igVertexBlendMatrixListAttr* top;
        igMatrixObjectPool* objects;
        mvm = func_00113160();
        func_00201A90(traversal->_attrStack, mvm);
        manager = traversal->_attrStack;
        index = manager->_attrStackIndexTable[meta->_id];
        stack = ((igAttrStack**)manager->_attrStacks->_data)[index];
        pool = traversal->_vertexBlendMatListPool;
        objects = traversal->_matrixObjectPool;
        if (stack->_count == 0) {
            top = NULL;
        } else {
            int last = stack->_count - 1;
            top = ((igVertexBlendMatrixListAttr**)stack->_data)[last];
        }
        if (pool->_freeIndex >= pool->_count) {
            func_0022AF20(pool, (igObject* (*)(igMemoryPool*))igVertexBlendMatrixListAttr::instantiateFromPool);
        }
        attr = ((igVertexBlendMatrixListAttr**)pool->_data)[pool->_freeIndex++];
        count = top->_matrixList->_count;
        func_00161BB0(attr->_matrixList, count);
        attr->_matrixList->igTDataList<igObject*>::vfunc44();
        if (attr->_currentMatrixCount < count) {
            attr->_matrixCache = func_0014F570(attr->_matrixCache, count * sizeof(igMatrix44f), 16);
            attr->_currentMatrixCount = count;
        }
        func_00115310(attr, (igMatrix44f*)((char*)top + igVertexBlendMatrixListAttr_k_skeletonTransform->_offset),
                      (igMatrix44f*)((char*)top + igVertexBlendMatrixListAttr_k_skeletonInverseTransform->_offset));
        for (int i = 0; i < count; i++) {
            if (objects->_freeIndex >= objects->_count) {
                func_0022AF20(objects, (igObject* (*)(igMemoryPool*))igMatrixObject::instantiateFromPool);
            }
            igMatrixObject* object = ((igMatrixObject**)objects->_data)[objects->_freeIndex++];
            func_001D9F90(&object->_m, (igMatrix44f*)((char*)((igMatrixObject**)top->_matrixList->_data)[i] + igMatrixObject_k_m->_offset));
            attr->_matrixList->setObject(i, object);
        }
        func_00201A90(traversal->_attrStack, attr);
    } else {
        igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[manager->_attrStackIndexTable[igVertexBlendStateAttr::_Meta->_id]];
        igVertexBlendStateAttr* state;
        if (stack->_cachedOverride >= 0) {
            state = ((igVertexBlendStateAttr**)stack->_data)[stack->_cachedOverride];
        } else if (stack->_count != 0) {
            int last = stack->_count - 1;
            state = ((igVertexBlendStateAttr**)stack->_data)[last];
        } else {
            state = (igVertexBlendStateAttr*)(igAttr*)stack->_default;
        }
        if (state->_enabled) {
            igNonRefCountedTransformList* list = traversal->_boneMatrixPaletteList;
            igMatrix44f* palette = NULL;
            if (list->_count > 0) {
                int last = list->_count - 1;
                palette = ((igMatrix44f**)list->_data)[last];
            }
            if (palette) {
                igModelViewMatrixAttrPool* pool = traversal->_matrixPool;
                if (pool->_freeIndex >= pool->_count) {
                    func_0022AF20(pool, (igObject* (*)(igMemoryPool*))igModelViewMatrixAttr::instantiateFromPool);
                }
                mvm = ((igModelViewMatrixAttr**)pool->_data)[pool->_freeIndex++];
                mvm->setM(*palette);
                func_00201A90(traversal->_attrStack, mvm);
                pushed = true;
            }
        }
    }
    func_00229CC0(traversal->_sorter, geometry, traversal->_attrStack);
    if (skinned) {
        func_00201B60(traversal->_attrStack, attr);
        func_00201B60(traversal->_attrStack, mvm);
    } else if (pushed) {
        func_00201B60(traversal->_attrStack, mvm);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00209FF0);
#endif

/* hand: alch376. igAttrStackManager's one-attribute push and pop (ruling alch372): the bodies
   of func_00201A90 and func_00201B60, which the compiler also emits out of line. */
inline void igAttrStackManager::push(igAttr* attr) {
    int index = attr->_cachedUnitID + _attrStackIndexTable[attr->_cachedAttrIndex];
    igAttrStack* stack = ((igAttrStack**)_attrStacks->_data)[index];
    stack->push(attr);
    func_00201EF0(this, stack, index);
}
/* Pops the top of the stack for the attribute's class and unit, running the stack's pop callback
   on it first, then lets func_00201EF0 refresh the stack's current attribute. */
inline void igAttrStackManager::pop(igAttr* attr) {
    int index = attr->_cachedUnitID + _attrStackIndexTable[attr->_cachedAttrIndex];
    igAttrStack* stack = ((igAttrStack**)_attrStacks->_data)[index];
    int last = stack->_count - 1;
    igAttr* top = ((igAttr**)stack->_data)[last];
    if (stack->_popProc) {
        ((void (*)(igAttr*, void*))stack->_popProc)(top, _popProcData);
    }
    stack->_count--;
    func_00201EF0(this, stack, index);
}

#ifdef NON_MATCHING
extern "C" igMatrix44f* func_002265C0(igShader* shader, int pass);
extern "C" igModelViewMatrixAttr* func_002265E0(igShader* shader, int pass);
extern "C" bool func_00226600(igShader* shader, unsigned int pass);
/* hand: alch368. Draws a multi-pass shader: for each enabled pass pushes the pass's model-view
   matrix (set from the pass transform times the current model-view top) and its attributes,
   traverses the children by the child mode (all of them, or the one for the pass) and pops
   them again, or after the last pass when the passes inherit. */
extern "C" int func_0020A490(igCommonTraversal* traversal, igShader* shader) {
    int count = shader->_childList ? shader->_childList->_count : 0;
    if (count == 0) {
        return 0;
    }
    igAttrStack* mvmStack = ((igAttrStack**)traversal->_attrStack->_attrStacks->_data)
        [traversal->_attrStack->_attrStackIndexTable[igModelViewMatrixAttr::_Meta->_id]];
    igModelViewMatrixAttr* top;
    if (mvmStack->_cachedOverride >= 0) {
        top = ((igModelViewMatrixAttr**)mvmStack->_data)[mvmStack->_cachedOverride];
    } else if (mvmStack->_count != 0) {
        int last = mvmStack->_count - 1;
        top = ((igModelViewMatrixAttr**)mvmStack->_data)[last];
    } else {
        top = (igModelViewMatrixAttr*)(igAttr*)mvmStack->_default;
    }
    igMatrix44f* current = &top->_m;
    func_00201A90(traversal->_attrStack, traversal->_matrixOptimization);
    int passCount = shader->_attrLists->_count;
    int i;
    for (i = 0; i < passCount; i++) {
        if (func_00226600(shader, i)) {
            igModelViewMatrixAttr* mvm = func_002265E0(shader, i);
            if (mvm) {
                igMatrix44f* transform = func_002265C0(shader, i);
                if (current) {
                    igMatrix44f m;
                    func_001D9B90(&m, transform, current);
                    mvm->setM(m);
                } else {
                    mvm->setM(*transform);
                }
                func_00201A90(traversal->_attrStack, mvm);
            }
            igAttrList* list = ((igAttrList**)shader->_attrLists->_data)[i];
            int n = list->_count;
            int j;
            for (j = 0; j < n; j++) {
                func_00201A90(traversal->_attrStack, ((igAttr**)list->_data)[j]);
            }
            switch (shader->_childMode) {
            case 0:
                func_0022EA60(traversal, ((igNode**)shader->_childList->_data)[i % count]);
                break;
            case 1:
                for (j = 0; j < count; j++) {
                    func_0022EA60(traversal, ((igNode**)shader->_childList->_data)[j]);
                }
                break;
            }
            if (!shader->_passInherit) {
                for (j = n - 1; j >= 0; j--) {
                    func_00201B60(traversal->_attrStack, ((igAttr**)list->_data)[j]);
                }
                if (mvm) {
                    func_00201B60(traversal->_attrStack, mvm);
                }
            }
        }
    }
    if (shader->_passInherit) {
        igAttrList* list;
        int k;
        int j;
        for (k = passCount - 1; k >= 0; k--) {
            if (func_00226600(shader, k)) {
                list = ((igAttrList**)shader->_attrLists->_data)[k];
                for (j = list->_count - 1; j >= 0; j--) {
                    func_00201B60(traversal->_attrStack, ((igAttr**)list->_data)[j]);
                }
                igModelViewMatrixAttr* mvm = func_002265E0(shader, k);
                if (mvm) {
                    func_00201B60(traversal->_attrStack, mvm);
                }
            }
        }
    }
    func_00201B60(traversal->_attrStack, traversal->_matrixOptimization);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020A490);
#endif

extern "C" void func_0020A800(igObject* a, igObject* b) {
    func_00209080(func_00208A10(b, a), (igTransform*)b, (igCommonTraversal*)a);
}

extern "C" void func_0022AA20(igSorter* sorter, igLightSet* set, igAttrStackManager* manager);

/* hand: alch437. igLightSet's common-traversal callback: hands the set to func_0022AA20
   with the sorter, then caches every light's position (and the direction of directional
   and spot lights) in eye space, through the model-view top times the inverse view. */
extern "C" int func_0020A850(igCommonTraversal* traversal, igLightSet* set) {
    func_0022AA20(traversal->_sorter, set, traversal->_attrStack);
    igAttrStackManager* manager = traversal->_attrStack;
    igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[manager->_attrStackIndexTable[igModelViewMatrixAttr::_Meta->_id]];
    igModelViewMatrixAttr* top;
    if (stack->_cachedOverride >= 0) {
        top = ((igModelViewMatrixAttr**)stack->_data)[stack->_cachedOverride];
    } else if (stack->_count != 0) {
        int last = stack->_count - 1;
        top = ((igModelViewMatrixAttr**)stack->_data)[last];
    } else {
        top = (igModelViewMatrixAttr*)(igAttr*)stack->_default;
    }
    float m[4][4];
    func_001D9B90((igMatrix44f*)m, &top->_m, &traversal->_viewMatInv);
    for (int i = 0; i < set->_lights->_count; i++) {
        igLightAttr* light = ((igLightAttr**)set->_lights->_data)[i];
        igVec3f position;
        func_001DC690(&position, (igVec3f*)((char*)light + igLightAttr_k_position->_offset), (igMatrix44f*)m);
        light->_cachedPosition = position;
        if (light->_lightType == IG_GFX_LIGHT_TYPE_DIRECTIONAL || light->_lightType == IG_GFX_LIGHT_TYPE_SPOT) {
            igVec3f direction;
            func_001DC620(&direction, (igVec3f*)((char*)light + igLightAttr_k_direction->_offset), (igMatrix44f*)m);
            light->_cachedDirection = direction;
        }
    }
    return 0;
}

extern "C" void func_002281D0(igSorter* sorter, igAttrStackManager* manager);
extern "C" int func_0020EF40(igAttrSet* set, igCommonTraversal* traversal);
extern "C" void func_0013A8E0(igDataList* list, int count, const int* items);

/* igAttrSet compile step: when func_0020EF40 says 0 the set's attributes go straight into the
   sorter's display list; 4 and 1 stop; otherwise the children are traversed. */
extern "C" int func_0020A9C0(igCommonTraversal* traversal, igAttrSet* set) {
    igSorter* sorter = traversal->_sorter;
    int result;
    func_002281D0(sorter, traversal->_attrStack);
    result = func_0020EF40(set, traversal);
    if (result == 0) {
        func_0013A8E0(sorter->_dlist->_contents, set->_attributes->_count, (const int*)set->_attributes->_data);
        return 0;
    }
    if (result == 4 || result == 1) {
        return 0;
    }
    if (func_0022ED40(traversal, set) == 2) {
        return 2;
    }
    return 0;
}

extern "C" void func_00201120(igAttrStackManager* manager, igLightStateAttr* attr, int flag);
extern "C" void func_002014D0(igAttrStackManager* manager, igLightStateAttr* attr, int flag);

/* igAttrSet traversal: pushes the set's attributes, traverses the children, then pops the
   attributes in reverse order. */
extern "C" int func_0020AA80(igCommonTraversal* traversal, igAttrSet* set) {
    int i;
    int count = set->_attributes->_count;
    for (i = 0; i < count; i++) {
        func_00201120(traversal->_attrStack, ((igLightStateAttr**)set->_attributes->_data)[i], 0);
    }
    func_0022ED40(traversal, set);
    while (--count >= 0) {
        func_002014D0(traversal->_attrStack, ((igLightStateAttr**)set->_attributes->_data)[count], 0);
    }
    return 0;
}

/* View of the level-of-detail group func_0020AB40 traverses (name unknown): squared switch
   distances at 0x20 (ascending), the child shown at 0x24 and its index at 0x28, the squared
   distance band it is valid for at 0x2C/0x30, and per-level hysteresis distances at 0x40.
   Invented names (alch357). */
struct UnkLodGroup : public igGroup {
    igFloatList* _ranges; /* 0x20 */
    igRef<igNode> _current; /* 0x24 */
    int _index; /* 0x28 */
    float _min; /* 0x2C */
    float _max; /* 0x30 */
    igVec3f _center; /* 0x34 (its eye-space distance picks the level, func_0020AB40) */
    igFloatList* _hysteresis; /* 0x40 */
};

extern "C" igNode* func_0021ED20(UnkLodGroup* lod, float distance);
/* Level-of-detail traversal: the squared eye-space distance of the centre (through the current
   model-view matrix) picks the child (func_0021ED20), which is traversed. */
extern "C" int func_0020AB40(igCommonTraversal* traversal, UnkLodGroup* lod) {
    igVec3f eye;
    igVec3f center = lod->_center;
    igAttrStackManager* manager = traversal->_attrStack._ptr;
    igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[manager->_attrStackIndexTable[igModelViewMatrixAttr::_Meta->_id]];
    igModelViewMatrixAttr* top;
    if (stack->_cachedOverride >= 0) {
        top = ((igModelViewMatrixAttr**)stack->_data)[stack->_cachedOverride];
    } else if (stack->_count != 0) {
        int last = stack->_count - 1;
        top = ((igModelViewMatrixAttr**)stack->_data)[last];
    } else {
        top = (igModelViewMatrixAttr*)(igAttr*)stack->_default;
    }
    func_001DC690(&eye, &center, &top->_m);
    igNode* child = func_0021ED20(lod, eye.x * eye.x + eye.y * eye.y + eye.z * eye.z);
    if (child) {
        if (func_0022EA60(traversal, child) == 2) {
            return 2;
        }
        return 0;
    }
    return 0;
}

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

#ifdef NON_MATCHING
extern "C" void func_002218E0(igMultiTextureShader* shader);
extern "C" igAttr* func_00226590(igShader* shader, int pass, int index);
/* hand: alch372. igMultiTextureShader traversal: unless optimised, sets the shader's texture
   stage count from capability 0x16 (down to 2 when a pass past the second has a texture function
   mode of 1, 4 or 2) and calls func_002218E0; then, with more than one platform pass, pushes the
   traversal's matrix optimisation attr, and for each platform pass pushes its attributes,
   traverses the children and pops them in reverse order, all inside one sorter pass; then pops the
   matrix optimisation attr. */
extern "C" int func_0020AD20(igCommonTraversal* traversal, igMultiTextureShader* shader) {
    igAttrStackManager* manager = traversal->_attrStack;
    if (!shader->_isOptimized) {
        shader->_numTextureStages = traversal->_capabilityManager->vfunc54(0x16);
        int i;
        int count = shader->_attrLists->_count;
        if (count > 2 && shader->_numTextureStages > 2) {
            for (i = 2; i < count; i++) {
                int mode = ((igTextureFunctionAttr*)func_00226590(shader, i, 1))->_mode;
                if (mode == 1 || mode == 4 || mode == 2) {
                    shader->_numTextureStages = 2;
                    break;
                }
            }
        }
        func_002218E0(shader);
    }
    int passes = shader->_platformAttrLists->_count;
    if (passes > 1) {
        traversal->_attrStack->push(traversal->_matrixOptimization);
    }
    func_0022AB20(traversal->_sorter, 0, 0);
    for (int j = 0; j < passes; j++) {
        igAttrList* list = ((igAttrList**)shader->_platformAttrLists->_data)[j];
        igAttr** attrs = (igAttr**)list->_data;
        for (int k = 0; k < list->_count; k++) {
            manager->push(attrs[k]);
        }
        func_0022ED40(traversal, shader);
        for (int m = list->_count - 1; m >= 0; m--) {
            manager->pop(attrs[m]);
        }
    }
    func_0022AC30(traversal->_sorter);
    if (passes > 1) {
        traversal->_attrStack->pop(traversal->_matrixOptimization);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020AD20);
#endif

extern "C" int func_0020B110(igTraversal* t, igObject* o) {
    igCommonTraversal* traversal = (igCommonTraversal*)t;
    igPlanarShadowShader* shader = (igPlanarShadowShader*)o;
    func_00201A90(traversal->_attrStack, traversal->_matrixOptimization);
    func_00223150(shader, traversal);
    func_00201B60(traversal->_attrStack, traversal->_matrixOptimization);
    return 0;
}

extern "C" int func_0020B170(igObject* a, igObject* b) {
    func_00224A60((UnkTransformNode*)b, a);
    return 0;
}

#ifdef NON_MATCHING
struct UnkProjectorNode;
extern "C" void func_00225DF0(UnkProjectorNode* node, igCommonTraversal* traversal);

/* The projector node's traversal callback: draws it (func_00225DF0) with the traversal's
   matrix-optimisation attribute pushed. */
extern "C" int func_0020B1A0(igCommonTraversal* traversal, UnkProjectorNode* node) {
    traversal->_attrStack->push(traversal->_matrixOptimization);
    func_00225DF0(node, traversal);
    traversal->_attrStack->pop(traversal->_matrixOptimization);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020B1A0);
#endif

extern "C" int func_0020B310(igObject* a, igObject* b) {
    func_0020FF70(b, a);
    return 0;
}

/* hand: alch437. igTransformRecorder's common-traversal callback: records the model-view
   top times the inverse view (slot 0x8C) and the model-view top itself (slot 0x90), then
   traverses the node; 2 from the traversal passes through, anything else gives 0. */
extern "C" int func_0020B340(igCommonTraversal* traversal, igTransformRecorder* recorder) {
    igAttrStackManager* manager = traversal->_attrStack;
    igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[manager->_attrStackIndexTable[igModelViewMatrixAttr::_Meta->_id]];
    igModelViewMatrixAttr* top;
    if (stack->_cachedOverride >= 0) {
        top = ((igModelViewMatrixAttr**)stack->_data)[stack->_cachedOverride];
    } else if (stack->_count != 0) {
        int last = stack->_count - 1;
        top = ((igModelViewMatrixAttr**)stack->_data)[last];
    } else {
        top = (igModelViewMatrixAttr*)(igAttr*)stack->_default;
    }
    float m[4][4];
    func_001D9B90((igMatrix44f*)m, &top->_m, &traversal->_viewMatInv);
    recorder->setM(*(igMatrix44f*)m);
    igAttrStackManager* mvmManager = traversal->_attrStack;
    igAttrStack* mvmStack = ((igAttrStack**)mvmManager->_attrStacks->_data)[mvmManager->_attrStackIndexTable[igModelViewMatrixAttr::_Meta->_id]];
    igModelViewMatrixAttr* mvm;
    if (mvmStack->_cachedOverride >= 0) {
        mvm = ((igModelViewMatrixAttr**)mvmStack->_data)[mvmStack->_cachedOverride];
    } else if (mvmStack->_count != 0) {
        int mvmLast = mvmStack->_count - 1;
        mvm = ((igModelViewMatrixAttr**)mvmStack->_data)[mvmLast];
    } else {
        mvm = (igModelViewMatrixAttr*)(igAttr*)mvmStack->_default;
    }
    recorder->setMvm(mvm->_m);
    int result = func_0022ED40(traversal, recorder);
    if (result == 2) {
        return 2;
    }
    return 0;
}

void igTransformRecorder::setMvm(const igMatrix44f& mvm) {
    _mvm = mvm;
}

void igTransformRecorder::setM(const igMatrix44f& m) {
    _m = m;
}

/* igCommonTraversal's igTimeTransform callback: takes a pooled igTimeAttr, maps the traversal's
   time through the node (slot 0x9C), sets it as the traversal's time and the attr's, traverses
   the children with the attr pushed, then restores the time; returns 2 when the children did. */
extern "C" int func_0020B4D0(igTraversal* t, igObject* o) {
    igCommonTraversal* traversal = (igCommonTraversal*)t;
    igTimeTransform* node = (igTimeTransform*)o;
    int result;
    long time;
    igTimeAttr* attr;
    igAttrStackManager* stack = traversal->_attrStack;
    igTimeAttrPool* pool = traversal->_timePool;
    if (pool->_freeIndex >= pool->_count) {
        func_0022AF20(pool, (igObject* (*)(igMemoryPool*))igTimeAttr::instantiateFromPool);
    }
    attr = ((igTimeAttr**)pool->_data)[pool->_freeIndex++];
    time = node->vfunc9C(traversal->vfunc60());
    traversal->vfunc78(time);
    attr->_time = time;
    func_00201A90(stack, attr);
    result = func_0022ED40(traversal, node);
    func_00201B60(stack, attr);
    traversal->vfunc7C();
    if (result == 2) {
        return 2;
    }
    return 0;
}

/* Traversal callback of igShader2: a shader that is configured (slot 0x8C) but can't run on the
   traversal's capability manager (slot 0x90) is passed through as a plain group; otherwise it
   is set up (slot 0x94) and drawn (slot 0x98), inside a sorter section (transparent from slot
   0x9C) when slot 0xA4 asks for one. */
extern "C" int func_0020B5F0(igTraversal* t, igObject* o) {
    igShader2* shader = (igShader2*)o;
    igCommonTraversal* traversal = (igCommonTraversal*)t;
    bool sorted;
    int result;
    if (shader->vfunc8C() && !shader->vfunc90(traversal->_capabilityManager)) {
        return func_0022ED40(traversal, shader);
    }
    shader->vfunc94(traversal);
    sorted = shader->getUseRenderPackage();
    if (sorted) {
        func_0022AB20(traversal->_sorter, shader->getIsTransparent(), false);
    }
    result = shader->vfunc98(traversal);
    if (sorted) {
        func_0022AC30(traversal->_sorter);
    }
    return result;
}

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

/* igCommonTraversal's bone-select callback: with a current bone-matrix palette (the last entry of
   the traversal's palette list) and a non-negative matrix index, pushes a pooled model-view
   matrix attribute set to that palette matrix times the palette's first, traverses the children
   and pops it; returns 2 when the children did, else 0. */
extern "C" int func_0020B7C0(igTraversal* t, igObject* o) {
    igCommonTraversal* traversal = (igCommonTraversal*)t;
    igModelViewMatrixBoneSelect* node = (igModelViewMatrixBoneSelect*)o;
    int result;
    float m[4][4];
    igModelViewMatrixAttr* attr;
    igAttrStackManager* stack = traversal->_attrStack;
    igModelViewMatrixAttrPool* pool = traversal->_matrixPool;
    if (pool->_freeIndex >= pool->_count) {
        func_0022AF20(pool, (igObject* (*)(igMemoryPool*))igModelViewMatrixAttr::instantiateFromPool);
    }
    attr = ((igModelViewMatrixAttr**)pool->_data)[pool->_freeIndex++];
    igNonRefCountedTransformList* list = traversal->_boneMatrixPaletteList;
    int index = node->_matrixIndex;
    igMatrix44f* palette;
    if (list->_count > 0) {
        int last = list->_count - 1;
        palette = ((igMatrix44f**)list->_data)[last];
    } else {
        palette = NULL;
    }
    if (palette == NULL) {
        return 0;
    }
    if (index < 0) {
        return 0;
    }
    func_001D9B90((igMatrix44f*)m, &palette[index], palette);
    attr->setM(*(igMatrix44f*)m);
    func_00201A90(stack, attr);
    result = func_0022ED40(traversal, node);
    func_00201C10(stack, igModelViewMatrixAttr::_Meta);
    if (result == 2) {
        return 2;
    }
    return 0;
}

#ifdef NON_MATCHING
extern "C" int func_00209DE0(igCommonTraversal* traversal, igNode* node);
/* Pushes a blend-matrices attribute holding the node's selection from the current palette (the
   last entry of the traversal's palette list), traverses the children, pops it; returns 2 on 2. */
extern "C" int func_0020B8F0(igTraversal* t, igObject* o) {
    igCommonTraversal* traversal = (igCommonTraversal*)t;
    igBlendMatrixSelect* node = (igBlendMatrixSelect*)o;
    igAttrStackManager* stack;
    igBlendMatricesAttrPool* pool;
    pool = traversal->_blendMatricesAttrPool;
    stack = traversal->_attrStack;
    if (pool->_freeIndex >= pool->_count) {
        func_0022AF20(pool, (igObject* (*)(igMemoryPool*))igBlendMatricesAttr::instantiateFromPool);
    }
    igBlendMatricesAttr* attr = ((igBlendMatricesAttr**)pool->_data)[pool->_freeIndex++];
    igNonRefCountedTransformList* list = traversal->_blendMatrixPaletteList;
    igMatrix44f* palette = NULL;
    if (list->_count > 0) {
        int last = list->_count - 1;
        palette = ((igMatrix44f**)list->_data)[last];
    }
    unsigned int count = node->_blendMatrixIndices->_count;
    if (attr->_matrixCacheCapacity < count) {
        if (attr->_matrixCache) {
            func_00160D80(attr, attr->_matrixCache);
        }
        attr->_matrixCache = (igMatrix44f*)func_00160BE0(attr, count * sizeof(igMatrix44f), 16);
        attr->_matrixCacheCapacity = count;
    }
    attr->_currentMatrixCount = count;
    igMatrix44f* dst = attr->_matrixCache;
    for (int i = 0; i < node->_blendMatrixIndices->_count; i++) {
        func_001D9F90(dst, &palette[((int*)node->_blendMatrixIndices->_data)[i]]);
        dst++;
    }
    func_00201A90(stack, attr);
    int result = func_00209DE0(traversal, node);
    func_00201B60(stack, attr);
    if (result == 2) {
        return 2;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020B8F0);
#endif

extern "C" void func_00208140(igCommonTraversal* traversal, const char* name, igNode* graph);
extern "C" igNode* func_002082C0(igTraversal* traversal, const char* name);
extern "C" igNode* func_002084F0(igTraversal* traversal, const char* name);
extern "C" int func_0020BA80(igTraversal* traversal, igNode* node) {
    int result;
    igNode* found = func_002084F0(traversal, node->_name._string ? node->_name._string : D_0042F108);
    if (found) {
        func_00208140((igCommonTraversal*)traversal, node->_name._string ? node->_name._string : D_0042F108, 0);
        result = func_0022EA60(traversal, found);
        func_002082C0(traversal, node->_name._string ? node->_name._string : D_0042F108);
    } else {
        result = func_0022ED40(traversal, node);
    }
    return result;
}

struct UnkTimedSwitch;
extern "C" igNode* func_0022B1E0(UnkTimedSwitch* node, double time);

/* hand: alch441. The timed group's callback: traverses the child shown at the traversal's time in
   seconds (func_0022B1E0), or returns 0 when there is none. */
extern "C" int func_0020BB60(igTraversal* traversal, UnkTimedSwitch* node) {
    long ticks = traversal->vfunc60();
    igRef<igNode> child(func_0022B1E0(node, (double)(ticks / 1000000000) + (double)(ticks % 1000000000) / 1000000000));
    if (!child) {
        return 0;
    }
    return func_0022EA60(traversal, child);
}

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

void igCompileTraversal::vfunc20(int arg) {
    igCommonTraversal::vfunc20(arg);
    if (!arg) {
        _travProcs = D_00473CB8;
    }
}

/* Resets the compile state: releases and empties the model-view, compiled-transform and
   blend-palette lists, empties the transform list and clears _containsShader and _isSkin. */
void igCompileTraversal::vfunc74() {
    {
        igObjectList* list = (igObjectList*)_mvmList._ptr;
        int count = list->_count;
        for (int i = 0; i < count; i++) {
            igObject* object = ((igObject**)list->_data)[i];
            if (object) {
                igObjectRef::release(object);
            }
        }
        int n = list->_count;
        for (int j = 0; j < n; j++) {
            ((igObject**)list->_data)[j] = NULL;
        }
        list->_count = 0;
    }
    {
        igObjectList* list = (igObjectList*)_xformInfoList._ptr;
        int count = list->_count;
        for (int i = 0; i < count; i++) {
            igObject* object = ((igObject**)list->_data)[i];
            if (object) {
                igObjectRef::release(object);
            }
        }
        int n = list->_count;
        for (int j = 0; j < n; j++) {
            ((igObject**)list->_data)[j] = NULL;
        }
        list->_count = 0;
    }
    _transformList->_count = 0;
    {
        igObjectList* list = (igObjectList*)_bmpaList._ptr;
        int count = list->_count;
        for (int i = 0; i < count; i++) {
            igObject* object = ((igObject**)list->_data)[i];
            if (object) {
                igObjectRef::release(object);
            }
        }
        int n = list->_count;
        for (int j = 0; j < n; j++) {
            ((igObject**)list->_data)[j] = NULL;
        }
        list->_count = 0;
    }
    _containsShader = false;
    _isSkin = false;
}

void igCompileTraversal::vfunc24() {
    igCommonTraversal::vfunc24();
    vfunc74();
}

extern "C" void func_0020C020(igTraversalFunctionList* list, igMetaObject* meta) {
    func_00207370(list, meta);
    if (func_0015DE80(meta, D_00472D58)) {
        func_0022EC60(list, meta, func_0020D830);
    } else if (func_0015DE80(meta, D_00473278)) {
        func_0022EC60(list, meta, func_0020D840);
    } else if (func_0015DE80(meta, igEnvironmentMapShader2::_Meta)) {
        func_0022EC60(list, meta, func_0020D8A0);
    } else if (func_0015DE80(meta, igMultiTextureShader::_Meta)) {
        func_0022EC60(list, meta, func_0020D850);
    } else if (func_0015DE80(meta, D_00473560)) {
        func_0022EC60(list, meta, func_0020D860);
    } else if (func_0015DE80(meta, D_004735B0)) {
        func_0022EC60(list, meta, func_0020D870);
    } else if (func_0015DE80(meta, igPlanarShadowShader::_Meta)) {
        func_0022EC60(list, meta, func_0020D880);
    } else if (func_0015DE80(meta, igShader::_Meta)) {
        func_0022EC60(list, meta, func_0020D890);
    } else if (func_0015DE80(meta, igGeometry::_Meta)) {
        func_0022EC60(list, meta, func_0020CCA0);
    } else if (func_0015DE80(meta, D_00473000)) {
        func_0022EC60(list, meta, func_0020CBA0);
    } else if (func_0015DE80(meta, igTransform::_Meta)) {
        func_0022EC60(list, meta, func_0020C5B0);
    } else if (func_0015DE80(meta, igCompiledGraph::_Meta)) {
        func_0022EC60(list, meta, func_0020DB70);
    } else if (func_0015DE80(meta, igModelViewMatrixBoneSelect::_Meta)) {
        func_0022EC60(list, meta, func_0020D8F0);
    } else if (func_0015DE80(meta, igBlendMatrixSelect::_Meta)) {
        func_0022EC60(list, meta, func_0020DA10);
    } else if (func_0015DE80(meta, igActor::_Meta)) {
        func_0022EC60(list, meta, func_0020DBE0);
    } else if (func_0015DE80(meta, D_00472CE0)) {
        func_0022EC60(list, meta, func_0020DBF0);
    }
}

/* Starts a compile: clears the visual context through the clear attribute's default, then
   pushes a fresh model-view matrix (the view matrix, an identity camera) with its root
   compiled-transform record (no source, no parent, bone 0) and sets the next bone index to 1. */
void igCompileTraversal::vfunc54(igNode* node) {
    if (_vc) {
        igAttrStackManager* manager = _attrStack;
        igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[manager->_attrStackIndexTable[igClearAttr::_Meta->_id]];
        stack->_default->readFromContext(_vc);
    }
    {
        igRef<igModelViewMatrixAttr> mvm(igModelViewMatrixAttr::instantiateFromPool(func_00160E30(this)), igTakeOver);
        igRef<igCompiledTransform> xform(igCompiledTransform::instantiateFromPool(func_00160E30(this)), igTakeOver);
        xform->_source = NULL;
        xform->_parentIdx = -1;
        xform->_boneIndex = 0;
        _currentBoneIndex = 1;
        igMatrix44f m;
        func_00207860(this, &m);
        mvm->setM(_viewMat);
        func_00161B00(_mvmList, mvm);
        func_00161B00(_xformInfoList, xform);
        func_00201A90(_attrStack, mvm);
    }
    if (_userTimeState) {
        vfunc78(_timeLong);
    }
    igTraversal::vfunc54(node);
}

extern "C" void func_002281D0(igSorter* sorter, igAttrStackManager* manager);

void igCompileTraversal::vfunc58(igNode* node) {
    func_00207D50(this);
    func_002281D0(_sorter, _attrStack);
    if (_userTimeState) {
        vfunc7C();
    }
    igTraversal::vfunc58(node);
}

extern "C" int func_0020C5B0(igTraversal* traversal, igNode* node) {
    return func_0020CB10(func_0020C600(node, traversal), (igTransform*)node, (igCommonTraversal*)traversal);
}

#ifdef NON_MATCHING
extern igMetaField* igVertexBlendMatrixAttr_k_m;
extern igMetaField* D_00473008; /* a field of the joint-chain node class (meta D_00473000) */
/* Unit-local view of the joint-chain node class (meta D_00473000): an igTransform with a matrix
   object at 0xAC. */
class UnkJointNode : public igTransform {
public:
    char _pad6C[0xAC - 0x6C];
    igMatrixObject* _matrixObject; /* 0xAC */
};
/* igCompileTraversal's igTransform push: updates the transform for the traversal's time; for
   target 0 records a new compiled-transform (name, source, parent model-view index, bone index;
   a joint-chain node also gets its matrix object and, at the chain start, the start flag) and
   pushes a new model-view matrix holding the transform's matrix; any other target pushes a
   pooled vertex blend matrix (target - 1) of the transform's matrix times the current top. The
   transform keeps the pushed attribute in _mvm. Returns the pushed matrix. */
extern "C" igObject* func_0020C600(igObject* a, igObject* b) {
    igTransform* transform = (igTransform*)a;
    igCompileTraversal* traversal = (igCompileTraversal*)b;
    transform->vfunc94(traversal->vfunc60());
    igModelViewMatrixAttr* mvm;
    int target = transform->_target;
    igAttrStackManager* manager = traversal->_attrStack._ptr;
    igMatrix44f* prev = NULL;
    if (target == 0) {
        igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[manager->_attrStackIndexTable[igModelViewMatrixAttr::_Meta->_id]];
        igModelViewMatrixAttr* top;
        if (stack->_count == 0) {
            top = NULL;
        } else {
            int last = stack->_count - 1;
            top = ((igModelViewMatrixAttr**)stack->_data)[last];
        }
        mvm = igModelViewMatrixAttr::instantiateFromPool(NULL);
        igCompiledTransform* xform = igCompiledTransform::instantiateFromPool(NULL);
        traversal->_transformList->append(transform);
        xform->setName(transform->getName());
        xform->_source = transform->_transformInput;
        if (!xform->_source) {
            mvm->setM(transform->_m);
        }
        igModelViewMatrixAttrList* list = traversal->_mvmList;
        xform->_parentIdx = list->find(top);
        xform->_boneIndex = traversal->_currentBoneIndex;
        traversal->_currentBoneIndex++;
        if (ig_object_is_of_type(transform, D_00473000)) {
            if (traversal->_jointChainCount == 1) {
                xform->_isJointChainStart = true;
            }
            xform->_invJoint = (char*)transform + D_00473008->_offset;
            xform->_moIdx = traversal->_moList->_count;
            traversal->_moList->append(((UnkJointNode*)transform)->_matrixObject);
        }
        func_00161B00(traversal->_mvmList, mvm);
        func_00161B00(traversal->_xformInfoList, xform);
        igObjectRef::release(mvm);
        igObjectRef::release(xform);
        func_00201A90(manager, mvm);
        transform->_mvm = mvm;
        return (igObject*)&mvm->_m;
    }
    int unit = target - 1;
    {
        igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[unit + manager->_attrStackIndexTable[igVertexBlendMatrixAttr::_Meta->_id]];
        igVertexBlendMatrixAttr* top;
        if (stack->_count == 0) {
            top = NULL;
        } else {
            int last = stack->_count - 1;
            top = ((igVertexBlendMatrixAttr**)stack->_data)[last];
        }
        if (top) {
            prev = (igMatrix44f*)((char*)top + igVertexBlendMatrixAttr_k_m->_offset);
        }
        igVertexBlendMatrixAttrPool* pool = traversal->_blendMatrixPool;
        if (pool->_freeIndex >= pool->_count) {
            func_0022AF20(pool, (igObject* (*)(igMemoryPool*))igVertexBlendMatrixAttr::instantiateFromPool);
        }
        igVertexBlendMatrixAttr* attr = ((igVertexBlendMatrixAttr**)pool->_data)[pool->_freeIndex++];
        attr->setCachedUnitID(unit);
        if (prev) {
            func_001D9B90((igMatrix44f*)((char*)attr + igVertexBlendMatrixAttr_k_m->_offset), &transform->_m, prev);
        } else {
            attr->setM(transform->_m);
        }
        func_00201A90(manager, attr);
        transform->_mvm = attr;
        return (igObject*)((char*)attr + igVertexBlendMatrixAttr_k_m->_offset);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020C600);
#endif

extern "C" int func_0020CB10(igObject* unused, igTransform* transform, igCommonTraversal* traversal) {
    int result;
    igAttrStackManager* manager;
    int target;
    manager = traversal->_attrStack._ptr;
    target = transform->_target;
    result = func_0022ED40(traversal, transform);
    if (target == 0) {
        func_00201C10(manager, igModelViewMatrixAttr::_Meta);
    } else {
        func_00201CB0(manager, igVertexBlendMatrixAttr::_Meta, target - 1);
    }
    if (result == 2) {
        return 2;
    }
    return 0;
}

/* igCompileTraversal's function for the joint-chain node class (meta D_00473000): on entering the
   outermost chain, records the index in _mvmList of the current model-view matrix as the chain's
   base, then runs the transform function. */
extern "C" int func_0020CBA0(igTraversal* t, igNode* node) {
    igCompileTraversal* traversal = (igCompileTraversal*)t;
    traversal->_jointChainCount++;
    if (traversal->_jointChainCount == 1) {
        igAttrStackManager* manager = traversal->_attrStack;
        igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)
            [manager->_attrStackIndexTable[igModelViewMatrixAttr::_Meta->_id]];
        igModelViewMatrixAttr* top;
        if (stack->_count == 0) {
            top = NULL;
        } else {
            int last = stack->_count - 1;
            top = ((igModelViewMatrixAttr**)stack->_data)[last];
        }
        igModelViewMatrixAttrList* list = traversal->_mvmList;
        traversal->_jointBaseMvmIndex = list->find(top);
    }
    int result = func_0020C5B0(t, node);
    traversal->_jointChainCount--;
    return result;
}

#ifdef NON_MATCHING
extern igMetaObject* D_0046EFE8;
extern "C" float* func_0020D810(float* values, int index);
extern "C" float func_0020D820(float* values, int index);
extern "C" igModelViewMatrixAttr* func_00113160();
extern "C" void func_00229CC0(igSorter* sorter, igGeometry* geometry, igAttrStackManager* manager);
/* igCompileTraversal's igGeometry function: widens the traversal's bound by the vertex bounds of
   the geometry's geometry attrs (the two kinds); then, unless the geometry is flagged 0x20, draws
   it through the sorter. Under a skinned blend matrix list it records a compiled transform
   (parent -2) with a pooled model-view matrix and pushes both that and the list's top; with
   vertex blending on and a bone palette it records one (parent 0) with an identity model-view
   matrix. The pushes are popped after the draw. */
extern "C" int func_0020CCA0(igTraversal* t, igNode* node) {
    bool found;
    igCompileTraversal* traversal = (igCompileTraversal*)t;
    igGeometry* geometry = (igGeometry*)node;
    if (!geometry->_trigger) {
        return 0;
    }
    found = false;
    int count = geometry->_attributes->_count;
    igVec3f min;
    igVec3f max;
    igVec3f amin;
    igVec3f amax;
    min.x = min.y = min.z = 1e20f;
    max.x = max.y = max.z = -1e20f;
    igAttrList* list = geometry->_attributes;
    for (int i = 0; i < count; i++) {
        igAttr* attr = ((igAttr**)list->_data)[i];
        if (ig_object_is_of_type(attr, igGeometryAttr::_Meta)) {
            func_00202AD0((igGeometryAttr*)attr, &amin, &amax);
            if (func_0020D820(&amin.x, 0) < *func_0020D810(&min.x, 0)) {
                *func_0020D810(&min.x, 0) = func_0020D820(&amin.x, 0);
            }
            if (func_0020D820(&amax.x, 0) > *func_0020D810(&max.x, 0)) {
                *func_0020D810(&max.x, 0) = func_0020D820(&amax.x, 0);
            }
            if (func_0020D820(&amin.x, 1) < *func_0020D810(&min.x, 1)) {
                *func_0020D810(&min.x, 1) = func_0020D820(&amin.x, 1);
            }
            if (func_0020D820(&amax.x, 1) > *func_0020D810(&max.x, 1)) {
                *func_0020D810(&max.x, 1) = func_0020D820(&amax.x, 1);
            }
            if (func_0020D820(&amin.x, 2) < *func_0020D810(&min.x, 2)) {
                *func_0020D810(&min.x, 2) = func_0020D820(&amin.x, 2);
            }
            if (func_0020D820(&amax.x, 2) > *func_0020D810(&max.x, 2)) {
                *func_0020D810(&max.x, 2) = func_0020D820(&amax.x, 2);
            }
            found = true;
        } else if (D_0046EFE8 == attr->getMeta()) {
            func_00202C60((UnkGeometryAttr2*)attr, &amin, &amax);
            if (func_0020D820(&amin.x, 0) < *func_0020D810(&min.x, 0)) {
                *func_0020D810(&min.x, 0) = func_0020D820(&amin.x, 0);
            }
            if (func_0020D820(&amax.x, 0) > *func_0020D810(&max.x, 0)) {
                *func_0020D810(&max.x, 0) = func_0020D820(&amax.x, 0);
            }
            if (func_0020D820(&amin.x, 1) < *func_0020D810(&min.x, 1)) {
                *func_0020D810(&min.x, 1) = func_0020D820(&amin.x, 1);
            }
            if (func_0020D820(&amax.x, 1) > *func_0020D810(&max.x, 1)) {
                *func_0020D810(&max.x, 1) = func_0020D820(&amax.x, 1);
            }
            if (func_0020D820(&amin.x, 2) < *func_0020D810(&min.x, 2)) {
                *func_0020D810(&min.x, 2) = func_0020D820(&amin.x, 2);
            }
            if (func_0020D820(&amax.x, 2) > *func_0020D810(&max.x, 2)) {
                *func_0020D810(&max.x, 2) = func_0020D820(&amax.x, 2);
            }
            found = true;
        }
    }
    if (found) {
        if (!traversal->_bound) {
            igAABox* box = igAABox::instantiateFromPool(NULL);
            traversal->_bound = box;
            traversal->_bound->_min = min;
            traversal->_bound->_max = max;
            igObjectRef::release(box);
        } else {
            igVec3f bmin = traversal->_bound->_min;
            igVec3f bmax = traversal->_bound->_max;
            if (func_0020D820(&min.x, 0) < *func_0020D810(&bmin.x, 0)) {
                *func_0020D810(&bmin.x, 0) = func_0020D820(&min.x, 0);
            }
            if (func_0020D820(&max.x, 0) > *func_0020D810(&bmax.x, 0)) {
                *func_0020D810(&bmax.x, 0) = func_0020D820(&max.x, 0);
            }
            if (func_0020D820(&min.x, 1) < *func_0020D810(&bmin.x, 1)) {
                *func_0020D810(&bmin.x, 1) = func_0020D820(&min.x, 1);
            }
            if (func_0020D820(&max.x, 1) > *func_0020D810(&bmax.x, 1)) {
                *func_0020D810(&bmax.x, 1) = func_0020D820(&max.x, 1);
            }
            if (func_0020D820(&min.x, 2) < *func_0020D810(&bmin.x, 2)) {
                *func_0020D810(&bmin.x, 2) = func_0020D820(&min.x, 2);
            }
            if (func_0020D820(&max.x, 2) > *func_0020D810(&bmax.x, 2)) {
                *func_0020D810(&bmax.x, 2) = func_0020D820(&max.x, 2);
            }
            traversal->_bound->_min = bmin;
            traversal->_bound->_max = bmax;
        }
    }
    if (geometry->_flags & 0x20) {
        return 0;
    }
    igAttrStackManager* manager = traversal->_attrStack;
    igMetaObject* meta = igVertexBlendMatrixListAttr::_Meta;
    igVertexBlendMatrixListAttr* top = NULL;
    bool skinned = !(((igAttrStack**)manager->_attrStacks->_data)[manager->_attrStackIndexTable[meta->_id]]->_count == 0);
    bool pushed = false;
    if (skinned) {
        igRef<igCompiledTransform> xform(igCompiledTransform::instantiateFromPool(NULL), igTakeReference());
        xform->_source = NULL;
        xform->_parentIdx = -2;
        xform->_boneIndex = -1;
        xform->_isNode = false;
        igModelViewMatrixAttr* mvm = func_00113160();
        func_00161B00(traversal->_mvmList, mvm);
        func_00161B00(traversal->_xformInfoList, xform);
        func_00201A90(traversal->_attrStack, mvm);
        igAttrStackManager* m = traversal->_attrStack;
        igAttrStack* stack = ((igAttrStack**)m->_attrStacks->_data)[m->_attrStackIndexTable[meta->_id]];
        if (stack->_count == 0) {
            top = NULL;
        } else {
            int last = stack->_count - 1;
            top = ((igVertexBlendMatrixListAttr**)stack->_data)[last];
        }
        func_00201A90(m, top);
    } else {
        igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[manager->_attrStackIndexTable[igVertexBlendStateAttr::_Meta->_id]];
        igVertexBlendStateAttr* state;
        if (stack->_cachedOverride >= 0) {
            state = ((igVertexBlendStateAttr**)stack->_data)[stack->_cachedOverride];
        } else if (stack->_count != 0) {
            int last = stack->_count - 1;
            state = ((igVertexBlendStateAttr**)stack->_data)[last];
        } else {
            state = (igVertexBlendStateAttr*)(igAttr*)stack->_default;
        }
        if (state->_enabled) {
            igNonRefCountedTransformList* list = traversal->_boneMatrixPaletteList;
            igMatrix44f* palette;
            if (list->_count > 0) {
                int last = list->_count - 1;
                palette = ((igMatrix44f**)list->_data)[last];
            } else {
                palette = NULL;
            }
            if (palette) {
                igRef<igModelViewMatrixAttr> mvm(igModelViewMatrixAttr::instantiateFromPool(NULL), igTakeReference());
                igRef<igCompiledTransform> xform(igCompiledTransform::instantiateFromPool(NULL), igTakeReference());
                xform->_source = NULL;
                xform->_parentIdx = 0;
                xform->_boneIndex = -1;
                xform->_isNode = false;
                mvm->setM(D_00437160);
                func_00161B00(traversal->_mvmList, mvm);
                func_00161B00(traversal->_xformInfoList, xform);
                func_00201A90(traversal->_attrStack, mvm);
                pushed = true;
            }
        }
    }
    func_00229CC0(traversal->_sorter, geometry, traversal->_attrStack);
    if (skinned) {
        func_00201B60(traversal->_attrStack, top);
        func_00201C10(traversal->_attrStack, igModelViewMatrixAttr::_Meta);
    } else if (pushed) {
        func_00201C10(traversal->_attrStack, igModelViewMatrixAttr::_Meta);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020CCA0);
#endif

extern "C" float* func_0020D810(float* values, int index) {
    return &values[index];
}

extern "C" float func_0020D820(float* values, int index) {
    return values[index];
}

extern "C" int func_0020D830(igTraversal* traversal, igNode* node) {
    igCompileTraversal* compile = (igCompileTraversal*)traversal;
    compile->_containsShader = true;
    return 2;
}

extern "C" int func_0020D840(igTraversal* traversal, igNode* node) {
    igCompileTraversal* compile = (igCompileTraversal*)traversal;
    compile->_containsShader = true;
    return 2;
}

extern "C" int func_0020D850(igTraversal* traversal, igNode* node) {
    igCompileTraversal* compile = (igCompileTraversal*)traversal;
    compile->_containsShader = true;
    return 2;
}

extern "C" int func_0020D860(igTraversal* traversal, igNode* node) {
    igCompileTraversal* compile = (igCompileTraversal*)traversal;
    compile->_containsShader = true;
    return 2;
}

extern "C" int func_0020D870(igTraversal* traversal, igNode* node) {
    igCompileTraversal* compile = (igCompileTraversal*)traversal;
    compile->_containsShader = true;
    return 2;
}

extern "C" int func_0020D880(igTraversal* traversal, igNode* node) {
    igCompileTraversal* compile = (igCompileTraversal*)traversal;
    compile->_containsShader = true;
    return 2;
}

extern "C" int func_0020D890(igTraversal* traversal, igNode* node) {
    igCompileTraversal* compile = (igCompileTraversal*)traversal;
    compile->_containsShader = true;
    return 2;
}

extern "C" int func_0020D8A0(igTraversal* traversal, igNode* node) {
    igCompileTraversal* compile = (igCompileTraversal*)traversal;
    igEnvironmentMapShader2* shader = (igEnvironmentMapShader2*)node;
    func_00161B00(compile->_environmentShader2List, shader);
    shader->vfuncA8(compile);
    return 0;
}

/* igCompileTraversal's igModelViewMatrixBoneSelect callback: marks the graph as skinned, appends a
   fresh model-view matrix and a compiled-transform record (parent index = the node's matrix
   index) to the traversal's lists, traverses the children with the matrix pushed and returns 2
   when the children did. */
extern "C" int func_0020D8F0(igTraversal* t, igNode* n) {
    igModelViewMatrixBoneSelect* node = (igModelViewMatrixBoneSelect*)n;
    igCompileTraversal* traversal = (igCompileTraversal*)t;
    igAttrStackManager* stack;
    igModelViewMatrixAttr* mvm;
    igCompiledTransform* xform;
    int result;
    stack = traversal->_attrStack._ptr;
    traversal->_isSkin = true;
    mvm = igModelViewMatrixAttr::instantiateFromPool(NULL);
    xform = igCompiledTransform::instantiateFromPool(NULL);
    xform->_parentIdx = node->_matrixIndex;
    func_00161B00(traversal->_mvmList, mvm);
    func_00161B00(traversal->_xformInfoList, xform);
    igObjectRef::release(mvm);
    igObjectRef::release(xform);
    func_00201A90(stack, mvm);
    result = func_0022ED40(traversal, node);
    func_00201B60(stack, mvm);
    if (result == 2) {
        return 2;
    }
    return 0;
}

extern "C" int func_00209DE0(igCommonTraversal* traversal, igNode* node);
/* igCompileTraversal's igBlendMatrixSelect callback: marks the graph as skinned, appends a fresh
   blend-matrix palette attribute to the traversal's list, copies the node's matrix indices into
   it (growing the index array when the capacity is short), traverses the children with it pushed
   and returns 2 when the children did. */
extern "C" int func_0020DA10(igTraversal* t, igNode* n) {
    igCompileTraversal* traversal = (igCompileTraversal*)t;
    igBlendMatrixSelect* node = (igBlendMatrixSelect*)n;
    igBlendMatrixPaletteAttr* attr;
    igAttrStackManager* stack;
    unsigned int count;
    int result;
    stack = traversal->_attrStack._ptr;
    traversal->_isSkin = true;
    attr = igBlendMatrixPaletteAttr::instantiateFromPool(NULL);
    func_00161B00(traversal->_bmpaList, attr);
    igObjectRef::release(attr);
    count = node->_blendMatrixIndices->_count;
    if (attr->_capacity < count) {
        if (attr->_matrixCache) {
            func_00160D80(attr, attr->_matrixCache);
        }
        if (attr->_matrixIndices) {
            func_00160D80(attr, attr->_matrixIndices);
        }
        attr->_matrixIndices = (unsigned int*)func_00160BA0(attr, count * 4);
        attr->_capacity = count;
    }
    attr->_currentMatrixCount = count;
    for (int i = 0; i < node->_blendMatrixIndices->_count; i++) {
        attr->_matrixIndices[i] = ((int*)node->_blendMatrixIndices->_data)[i];
    }
    func_00201A90(stack, attr);
    result = func_00209DE0(traversal, node);
    func_00201B60(stack, attr);
    if (result == 2) {
        return 2;
    }
    return 0;
}

/* igCompileTraversal's function for igCompiledGraph (registered by func_0020C020). */
extern "C" int func_0022ED40(igTraversal* traversal, igNode* node);

extern "C" int func_0020DB70(igTraversal* traversal, igNode* node) {
    igCompiledGraph* graph = (igCompiledGraph*)node;
    if (graph->_compiledList->_count > 0) {
        graph->vfunc74();
    }
    if (func_0022ED40(traversal, graph) == 2) {
        return 2;
    }
    return 0;
}

extern "C" int func_0020DBE0(igTraversal* traversal, igNode* node) {
    return 0;
}

extern "C" int func_0020DBF0(igTraversal* traversal, igNode* node) {
    return 0;
}

void igCompiledGraph::vfunc28() {
    igObject::vfunc28();
    igRegistry* registry = D_00470908->_registry;
    bool value = D_0046E7A0;
    func_0023DA30(registry, 4, D_0043A840, &value, value, 1);
    D_0046E7A0 = value;
}

extern "C" void func_0020DC60(igCompiledGraph* graph) {
    {
        igObjectList* list = graph->_mvmList;
        int n = list->_count;
        for (int j = 0; j < n; j++) {
            igObject* item = ((igObject**)list->_data)[j];
            if (item) {
                igObjectRef::release(item);
            }
        }
        int m = list->_count;
        for (int k = 0; k < m; k++) {
            ((igObject**)list->_data)[k] = NULL;
        }
        list->_count = 0;
    }
    {
        igObjectList* list = graph->_xformInfoList;
        int n = list->_count;
        for (int j = 0; j < n; j++) {
            igObject* item = ((igObject**)list->_data)[j];
            if (item) {
                igObjectRef::release(item);
            }
        }
        int m = list->_count;
        for (int k = 0; k < m; k++) {
            ((igObject**)list->_data)[k] = NULL;
        }
        list->_count = 0;
    }
    {
        igObjectList* list = graph->_bRecList;
        int n = list->_count;
        for (int j = 0; j < n; j++) {
            igObject* item = ((igObject**)list->_data)[j];
            if (item) {
                igObjectRef::release(item);
            }
        }
        int m = list->_count;
        for (int k = 0; k < m; k++) {
            ((igObject**)list->_data)[k] = NULL;
        }
        list->_count = 0;
    }
    graph->_destRestoreAttrPtr->_count = 0;
    {
        igObjectList* list = graph->_dupDefaultAttrs;
        int n = list->_count;
        for (int j = 0; j < n; j++) {
            igObject* item = ((igObject**)list->_data)[j];
            if (item) {
                igObjectRef::release(item);
            }
        }
        int m = list->_count;
        for (int k = 0; k < m; k++) {
            ((igObject**)list->_data)[k] = NULL;
        }
        list->_count = 0;
    }
}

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

extern "C" bool func_00160750(igObject* object1, igObject* object2);
/* Applies the graph's prior-state usage to its compiled list against the traversal's default
   attributes. kNotUsed drops every default attribute from the list. Otherwise kUsed first drops
   the trailing run of defaults; then each default left in the list gets its slot's address
   recorded in _destRestoreAttrPtr and is replaced by an equal duplicate from _dupDefaultAttrs
   (a light state attr never shares one), or by a new copy added there; the duplicate goes to
   _restoreAttrs. */
extern "C" void func_0020E070(igCompiledGraph* graph, igCompileTraversal* traversal) {
    igAttrList* defaults = traversal->_attrStack->_attrDefaults;
    int i;
    if (graph->_priorStateUsage == igCompiledGraph::kNotUsed) {
        for (i = 0; i < graph->_compiledList->_count;) {
            if (defaults->find(((igAttr**)graph->_compiledList->_data)[i]) != -1) {
                func_0013AA20(graph->_compiledList, i);
            } else {
                i++;
            }
        }
        return;
    }
    i = graph->_compiledList->_count;
    if (graph->_priorStateUsage == igCompiledGraph::kUsed) {
        while (i != 0) {
            i--;
            if (defaults->find(((igAttr**)graph->_compiledList->_data)[i]) == -1) {
                break;
            }
            func_0013AA20(graph->_compiledList, graph->_compiledList->_count - 1);
        }
    }
    int count = graph->_compiledList->_count;
    for (i = 0; i < count; i++) {
        igAttr* attr = ((igAttr**)graph->_compiledList->_data)[i];
        if (defaults->find(attr) != -1) {
            igAttr** slot = &((igAttr**)graph->_compiledList->_data)[i];
            int n = graph->_destRestoreAttrPtr->getCount();
            igNonRefCountedAttrList* slots = graph->_destRestoreAttrPtr;
            if (n < slots->getCapacity()) {
                slots->_count++;
            } else {
                func_0013A480(slots, n + 1, sizeof(igAttr*));
            }
            ((igAttr***)slots->_data)[n] = slot;
            int dupCount = graph->_dupDefaultAttrs->_count;
            bool create = true;
            if (igLightStateAttr::_Meta != attr->getMeta()) {
                for (int j = 0; j < dupCount; j++) {
                    igAttr* dup = graph->_dupDefaultAttrs->get(j);
                    if (func_00160750(dup, attr)) {
                        graph->_compiledList->set(i, dup);
                        int m = graph->_restoreAttrs->getCount();
                        igNonRefCountedAttrList* restore = graph->_restoreAttrs;
                        if (m < restore->getCapacity()) {
                            restore->_count++;
                        } else {
                            func_0013A480(restore, m + 1, sizeof(igAttr*));
                        }
                        ((igAttr**)restore->_data)[m] = dup;
                        create = false;
                        break;
                    }
                }
            }
            if (create) {
                igAttr* copy = (igAttr*)func_00160A90(attr, 0);
                graph->_compiledList->set(i, copy);
                int m = graph->_restoreAttrs->getCount();
                igNonRefCountedAttrList* restore = graph->_restoreAttrs;
                if (m < restore->getCapacity()) {
                    restore->_count++;
                } else {
                    func_0013A480(restore, m + 1, sizeof(igAttr*));
                }
                ((igAttr**)restore->_data)[m] = copy;
                func_00161B00(graph->_dupDefaultAttrs, copy);
                igObjectRef::release(copy);
            }
        }
    }
}

/* Records, for each model-view attr of the traversal's list, every place it takes in the
   graph's compiled list: the attr's index in _srcMvmAttrIdx and the slot's address in
   _destMvmAttrPtr. */
extern "C" void func_0020E4A0(igCompiledGraph* graph, igCompileTraversal* traversal) {
    int count = traversal->_mvmList->_count;
    for (int i = 0; i < count; i++) {
        int index;
        igModelViewMatrixAttr* attr = ((igModelViewMatrixAttr**)traversal->_mvmList->_data)[i];
        index = graph->_compiledList->find(attr, 0);
        while (index != -1) {
            int n = graph->_srcMvmAttrIdx->getCount();
            igIntList* indices = graph->_srcMvmAttrIdx;
            if (n < indices->getCapacity()) {
                indices->_count++;
            } else {
                func_0013A480(indices, n + 1, sizeof(int));
            }
            ((int*)indices->_data)[n] = i;
            igAttr** slot = &((igAttr**)graph->_compiledList->_data)[index];
            int m = graph->_destMvmAttrPtr->getCount();
            igNonRefCountedAttrList* slots = graph->_destMvmAttrPtr;
            if (m < slots->getCapacity()) {
                slots->_count++;
            } else {
                func_0013A480(slots, m + 1, sizeof(igAttr*));
            }
            ((igAttr***)slots->_data)[m] = slot;
            index = graph->_compiledList->find(attr, index + 1);
        }
    }
}

#ifdef NON_MATCHING
/* hand: alch372. Builds the graph's blend records: each vertex-blend matrix list attr of the
   compiled list is replaced by a new blend matrix palette attr whose indices are its matrices'
   places in the traversal's matrix object list (0 when absent), each palette attr already in the
   list gets a record of its own, and each matrix-optimisation state attr is replaced by the
   graph's own. A record holds the palette and the address of its slot in the compiled list. */
extern "C" int func_0020E680(igCompiledGraph* graph, igCompileTraversal* traversal) {
    int count = graph->_compiledList->_count;
    for (int i = 0; i < count; i++) {
        igAttr* attr = ((igAttr**)graph->_compiledList->_data)[i];
        if (ig_object_is_of_type(attr, igVertexBlendMatrixListAttr::_Meta)) {
            igBlendMatrixPaletteAttr* palette;
            igBlendListRecord* record;
            record = igBlendListRecord::instantiateFromPool(NULL);
            func_00161B00(graph->_bRecList, record);
            igObjectRef::release(record);
            palette = igBlendMatrixPaletteAttr::instantiateFromPool(NULL);
            record->_attr = palette;
            igObjectRef::release(palette);
            record->_fwdPtr = &((igAttr**)graph->_compiledList->_data)[i];
            graph->_compiledList->set(i, palette);
            int n = ((igVertexBlendMatrixListAttr*)attr)->_matrixList->_count;
            if (palette->_capacity < n) {
                if (palette->_matrixCache) {
                    func_00160D80(palette, palette->_matrixCache);
                }
                if (palette->_matrixIndices) {
                    func_00160D80(palette, palette->_matrixIndices);
                }
                palette->_matrixIndices = (unsigned int*)func_00160BA0(palette, n * 4);
                palette->_capacity = n;
            }
            palette->_currentMatrixCount = n;
            for (int j = 0; j < n; j++) {
                int index = traversal->_moList->find(((igVertexBlendMatrixListAttr*)attr)->_matrixList->get(j));
                if (index == -1) {
                    index = 0;
                }
                palette->_matrixIndices[j] = index;
            }
        } else if (ig_object_is_of_type(attr, igBlendMatrixPaletteAttr::_Meta)) {
            igBlendListRecord* record = igBlendListRecord::instantiateFromPool(NULL);
            func_00161B00(graph->_bRecList, record);
            igObjectRef::release(record);
            record->_attr = (igBlendMatrixPaletteAttr*)attr;
            record->_fwdPtr = &((igAttr**)graph->_compiledList->_data)[i];
            graph->_compiledList->set(i, attr);
        } else if (attr->getMeta() == igMatrixOptStateAttr::_Meta) {
            graph->_compiledList->set(i, graph->_matOptStateAttr);
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020E680);
#endif

#ifdef NON_MATCHING
extern "C" void func_0020DF70(igCompiledGraph* graph, igDisplayListAttr* list);
extern "C" int func_00214250(igGroup* group, igNode* child);
/* Compiles the graph's children: an igCompileTraversal for context runs over a temporary group
   holding them, its display list is flattened into the graph (func_0020DF70), and the graph takes
   the traversal's model-view attributes, transforms, matrix count, bound (with the
   generateCompileGraphBounds flag) and environment shaders. Returns the result it also stores. */
extern "C" igCompiledGraph::igCompileError func_0020EA50(igCompiledGraph* graph, igVisualContext* context) {
    if (graph->_compiledList->_count > 0) {
        graph->vfunc74();
    }
    igCompileTraversal* traversal = igCompileTraversal::instantiateFromPool(NULL);
    traversal->vfunc68(context);
    graph->_matOptStateAttr = (igMatrixOptStateAttr*)func_00160A90(traversal->_matrixOptimization, 0);
    igObjectRef::release(graph->_matOptStateAttr);
    igMatrix44f m;
    func_001D9A20(&m);
    igGroup* group = igGroup::instantiateFromPool(NULL);
    int count = 0;
    if (graph->_childList) {
        count = graph->_childList->_count;
    }
    if (count == 0) {
        igObjectRef::release(group);
        igObjectRef::release(traversal);
        graph->_lastCompileResult = igCompiledGraph::kNothingToCompile;
        return igCompiledGraph::kNothingToCompile;
    }
    for (int i = 0; i < count; i++) {
        func_00214250(group, ((igNode**)graph->_childList->_data)[i]);
    }
    func_00207860(traversal, &m);
    traversal->apply(group);
    igDisplayListAttr* list = traversal->vfunc70();
    igObjectRef::release(group);
    if (traversal->_containsShader) {
        igObjectRef::release(traversal);
        graph->_lastCompileResult = igCompiledGraph::kShaderEncountered;
        return igCompiledGraph::kShaderEncountered;
    }
    func_0020DF70(graph, list);
    if (graph->_compiledList->_count == 0) {
        igObjectRef::release(traversal);
        graph->_lastCompileResult = igCompiledGraph::kNoOutputGenerated;
        return igCompiledGraph::kNoOutputGenerated;
    }
    int n = traversal->_mvmList->_count;
    for (int i = 0; i < n; i++) {
        func_00161B00(graph->_mvmList, ((igObject**)traversal->_mvmList->_data)[i]);
    }
    n = traversal->_xformInfoList->_count;
    for (int i = 0; i < n; i++) {
        func_00161B00(graph->_xformInfoList, ((igObject**)traversal->_xformInfoList->_data)[i]);
    }
    graph->_moCount = traversal->_moList->_count;
    if (D_0046E7A0 && traversal->_bound && !graph->_bound) {
        igAABox* box = igAABox::instantiateFromPool(NULL);
        box->_min = traversal->_bound->_min;
        box->_max = traversal->_bound->_max;
        graph->_bound = box;
        igObjectRef::release(box);
    }
    n = traversal->_environmentShader2List->_count;
    for (int i = 0; i < n; i++) {
        func_00161B00(graph->_environmentShader2List, ((igObject**)traversal->_environmentShader2List->_data)[i]);
    }
    func_0020E070(graph, traversal);
    func_0020E4A0(graph, traversal);
    igCompiledGraph::igCompileError result = (igCompiledGraph::igCompileError)func_0020E680(graph, traversal);
    graph->_lastCompileResult = result;
    if (result != igCompiledGraph::kNone) {
        graph->vfunc74();
        graph->_lastCompileResult = result;
        igObjectRef::release(traversal);
        return result;
    }
    igObjectRef::release(traversal);
    return igCompiledGraph::kNone;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020EA50);
#endif

#ifdef NON_MATCHING
extern "C" igCompiledGraph::igCompileError func_0020EA50(igCompiledGraph* graph, igVisualContext* context);
extern igMetaField* igMatrixObject_k_m;
/* out = a * b on VU0 (the inline body of func_001D9B90): the lqc2 path when all three are
   16-byte aligned, else the operands read through mtsab/qfsrv and the result stored by quad
   or word by word. */
static inline void UnkVu0Multiply(igMatrix44f* out, const igMatrix44f* a, const igMatrix44f* b) {
    if ((((unsigned int)out | ((unsigned int)a | (unsigned int)b)) & 0xF) == 0) {
        asm("lqc2 $vf1, 0x0(%0)\n\tlqc2 $vf2, 0x10(%0)\n\tlqc2 $vf3, 0x20(%0)\n\tlqc2 $vf4, 0x30(%0)\n\t"
            "lqc2 $vf5, 0x0(%1)\n\tlqc2 $vf6, 0x10(%1)\n\tlqc2 $vf7, 0x20(%1)\n\tlqc2 $vf8, 0x30(%1)\n\t"
            "vmulax.xyzw ACC, $vf5, $vf1x\n\tvmadday.xyzw ACC, $vf6, $vf1y\n\tvmaddaz.xyzw ACC, $vf7, $vf1z\n\tvmaddw.xyzw $vf9, $vf8, $vf1w\n\t"
            "vmulax.xyzw ACC, $vf5, $vf2x\n\tvmadday.xyzw ACC, $vf6, $vf2y\n\tvmaddaz.xyzw ACC, $vf7, $vf2z\n\tvmaddw.xyzw $vf10, $vf8, $vf2w\n\t"
            "vmulax.xyzw ACC, $vf5, $vf3x\n\tvmadday.xyzw ACC, $vf6, $vf3y\n\tvmaddaz.xyzw ACC, $vf7, $vf3z\n\tvmaddw.xyzw $vf11, $vf8, $vf3w\n\t"
            "vmulax.xyzw ACC, $vf5, $vf4x\n\tvmadday.xyzw ACC, $vf6, $vf4y\n\tvmaddaz.xyzw ACC, $vf7, $vf4z\n\tvmaddw.xyzw $vf12, $vf8, $vf4w\n\t"
            "sqc2 $vf9, 0x0(%2)\n\tsqc2 $vf10, 0x10(%2)\n\tsqc2 $vf11, 0x20(%2)\n\tsqc2 $vf12, 0x30(%2)"
            : : "r"(a), "r"(b), "r"(out) : "memory");
    } else {
        asm("mtsab %0, 0\n\tlq $6, 0x0(%0)\n\tlq $7, 0x10(%0)\n\tqfsrv $6, $7, $6\n\tqmtc2.ni $6, $vf1\n\t"
            "lq $6, 0x20(%0)\n\tqfsrv $7, $6, $7\n\tqmtc2.ni $7, $vf2\n\t"
            "lq $7, 0x30(%0)\n\tqfsrv $6, $7, $6\n\tqmtc2.ni $6, $vf3\n\t"
            "lq $6, 0x40(%0)\n\tqfsrv $7, $6, $7\n\tqmtc2.ni $7, $vf4\n\t"
            "mtsab %1, 0\n\tlq $6, 0x0(%1)\n\tlq $7, 0x10(%1)\n\tqfsrv $6, $7, $6\n\tqmtc2.ni $6, $vf5\n\t"
            "lq $6, 0x20(%1)\n\tqfsrv $7, $6, $7\n\tqmtc2.ni $7, $vf6\n\t"
            "lq $7, 0x30(%1)\n\tqfsrv $6, $7, $6\n\tqmtc2.ni $6, $vf7\n\t"
            "lq $6, 0x40(%1)\n\tqfsrv $7, $6, $7\n\tqmtc2.ni $7, $vf8\n\t"
            "vmulax.xyzw ACC, $vf5, $vf1x\n\tvmadday.xyzw ACC, $vf6, $vf1y\n\tvmaddaz.xyzw ACC, $vf7, $vf1z\n\tvmaddw.xyzw $vf9, $vf8, $vf1w\n\t"
            "vmulax.xyzw ACC, $vf5, $vf2x\n\tvmadday.xyzw ACC, $vf6, $vf2y\n\tvmaddaz.xyzw ACC, $vf7, $vf2z\n\tvmaddw.xyzw $vf10, $vf8, $vf2w\n\t"
            "vmulax.xyzw ACC, $vf5, $vf3x\n\tvmadday.xyzw ACC, $vf6, $vf3y\n\tvmaddaz.xyzw ACC, $vf7, $vf3z\n\tvmaddw.xyzw $vf11, $vf8, $vf3w\n\t"
            "vmulax.xyzw ACC, $vf5, $vf4x\n\tvmadday.xyzw ACC, $vf6, $vf4y\n\tvmaddaz.xyzw ACC, $vf7, $vf4z\n\tvmaddw.xyzw $vf12, $vf8, $vf4w"
            : : "r"(a), "r"(b) : "$6", "$7");
        if (((unsigned int)out & 0xF) == 0) {
            asm("sqc2 $vf9, 0x0(%0)\n\tsqc2 $vf10, 0x10(%0)\n\tsqc2 $vf11, 0x20(%0)\n\tsqc2 $vf12, 0x30(%0)"
                : : "r"(out) : "memory");
        } else {
            asm("qmfc2.ni $6, $vf9\n\tsw $6, 0x0(%0)\n\tprot3w $7, $6\n\tsw $7, 0x4(%0)\n\tpcpyud $6, $6, $6\n\tsw $6, 0x8(%0)\n\tprot3w $6, $6\n\tsw $6, 0xC(%0)\n\t"
                "qmfc2.ni $6, $vf10\n\tsw $6, 0x10(%0)\n\tprot3w $7, $6\n\tsw $7, 0x14(%0)\n\tpcpyud $6, $6, $6\n\tsw $6, 0x18(%0)\n\tprot3w $6, $6\n\tsw $6, 0x1C(%0)\n\t"
                "qmfc2.ni $6, $vf11\n\tsw $6, 0x20(%0)\n\tprot3w $7, $6\n\tsw $7, 0x24(%0)\n\tpcpyud $6, $6, $6\n\tsw $6, 0x28(%0)\n\tprot3w $6, $6\n\tsw $6, 0x2C(%0)\n\t"
                "qmfc2.ni $6, $vf12\n\tsw $6, 0x30(%0)\n\tprot3w $7, $6\n\tsw $7, 0x34(%0)\n\tpcpyud $6, $6, $6\n\tsw $6, 0x38(%0)\n\tprot3w $6, $6\n\tsw $6, 0x3C(%0)"
                : : "r"(out) : "$6", "$7", "memory");
        }
    }
}

/* igCompiledGraph instantiation for a traversal: returns the last compile error if any; compiles
   (func_0020EA50) when the compiled list is empty; points every restore slot at the current
   attribute of its stack (light states through the light's own unit), lets the environment
   shaders refresh, then builds one model-view matrix attribute per transform: without a blend
   palette, matrix objects for the transforms, the root at the current model-view matrix, each
   transform at its source's matrix times its parent's, the matrix object at the inverse joint
   times it, and each blend record's attribute gathered from the matrix objects; with a palette,
   each transform at its palette matrix (times the one at _boneIndex) and each blend record from
   the blend palette. */
extern "C" int func_0020EF40(igAttrSet* set, igCommonTraversal* traversal) {
    igCompiledGraph* graph = (igCompiledGraph*)set;
    if (graph->_lastCompileResult != igCompiledGraph::kNone) {
        return graph->_lastCompileResult;
    }
    bool compiled;
    if (graph->_compiledList->_count > 0) {
        compiled = true;
    } else {
        compiled = false;
    }
    if (!compiled) {
        int error = func_0020EA50(graph, traversal->_vc);
        if (error != 0) {
            return error;
        }
    }
    igAttrStackManager* manager = traversal->_attrStack;
    igAttrStack* mvmStack = ((igAttrStack**)manager->_attrStacks->_data)[manager->_attrStackIndexTable[igModelViewMatrixAttr::_Meta->_id]];
    igModelViewMatrixAttr* top;
    if (mvmStack->_count == 0) {
        top = NULL;
    } else {
        int last = mvmStack->_count - 1;
        top = ((igModelViewMatrixAttr**)mvmStack->_data)[last];
    }
    igMatrix44f* current = &top->_m;
    long time = traversal->vfunc60();
    graph->_instMvmAttrPtr->_count = 0;
    int n = graph->_destRestoreAttrPtr->_count;
    int i;
    for (i = 0; i < n; i++) {
        igAttr* attr = ((igAttr**)graph->_restoreAttrs->_data)[i];
        if (igLightStateAttr::_Meta != attr->getMeta()) {
            igAttrStackManager* stacks = traversal->_attrStack;
            int index;
            if (igLightStateAttr::_Meta == attr->getMeta()) {
                int found = stacks->_lightAttrAddrs->findSorted(((igLightStateAttr*)attr)->_light);
                index = ((int*)stacks->_lightAttrStackAddrs->_data)[found] + stacks->_attrStackIndexTable[attr->_cachedAttrIndex];
            } else {
                index = attr->_cachedUnitID + stacks->_attrStackIndexTable[attr->_cachedAttrIndex];
            }
            igAttr** dest = ((igAttr***)graph->_destRestoreAttrPtr->_data)[i];
            igAttrStack* stack = ((igAttrStack**)traversal->_attrStack->_attrStacks->_data)[index];
            igAttr* current2;
            if (stack->_cachedOverride >= 0) {
                current2 = ((igAttr**)stack->_data)[stack->_cachedOverride];
            } else if (stack->_count != 0) {
                int last = stack->_count - 1;
                current2 = ((igAttr**)stack->_data)[last];
            } else {
                current2 = stack->_default;
            }
            *dest = current2;
        }
    }
    int count = graph->_environmentShader2List->_count;
    for (i = 0; i < count; i++) {
        ((igEnvironmentMapShader2**)graph->_environmentShader2List->_data)[i]->vfuncAC(traversal);
    }
    igNonRefCountedTransformList* palettes = traversal->_boneMatrixPaletteList;
    igMatrix44f* palette = NULL;
    if (palettes->_count > 0) {
        int last = palettes->_count - 1;
        palette = ((igMatrix44f**)palettes->_data)[last];
    }
    int k = 0;
    int srcCount = graph->_srcMvmAttrIdx->_count;
    int mvmCount = graph->_mvmList->_count;
    if (palette == NULL) {
        igNonRefCountedMatrixObjectList* objects = traversal->_matrixObjectList;
        objects->_count = 0;
        igMatrixObjectPool* objectPool = traversal->_matrixObjectPool;
        int moCount = graph->_moCount;
        for (i = 0; i < moCount; i++) {
            if (objectPool->_freeIndex >= objectPool->_count) {
                func_0022AF20(objectPool, (igObject* (*)(igMemoryPool*))igMatrixObject::instantiateFromPool);
            }
            igMatrixObject* object = ((igMatrixObject**)objectPool->_data)[objectPool->_freeIndex++];
            objects->append(object);
        }
        igModelViewMatrixAttrPool* pool = traversal->_matrixPool;
        if (pool->_freeIndex >= pool->_count) {
            func_0022AF20(pool, (igObject* (*)(igMemoryPool*))igModelViewMatrixAttr::instantiateFromPool);
        }
        igModelViewMatrixAttr* root = ((igModelViewMatrixAttr**)pool->_data)[pool->_freeIndex++];
        graph->_instMvmAttrPtr->append(root);
        func_001D9F90(&root->_m, current);
        while (k < srcCount && ((int*)graph->_srcMvmAttrIdx->_data)[k] == 0) {
            *((igAttr***)graph->_destMvmAttrPtr->_data)[k++] = root;
        }
        for (i = 1; i < mvmCount; i++) {
            igModelViewMatrixAttr* mvm = ((igModelViewMatrixAttr**)graph->_mvmList->_data)[i];
            igCompiledTransform* xform = ((igCompiledTransform**)graph->_xformInfoList->_data)[i];
            igModelViewMatrixAttrPool* attrs = traversal->_matrixPool;
            if (attrs->_freeIndex >= attrs->_count) {
                func_0022AF20(attrs, (igObject* (*)(igMemoryPool*))igModelViewMatrixAttr::instantiateFromPool);
            }
            igModelViewMatrixAttr* attr = ((igModelViewMatrixAttr**)attrs->_data)[attrs->_freeIndex++];
            graph->_instMvmAttrPtr->append(attr);
            if (xform->_source) {
                xform->_source->vfunc54(mvm->_m, time);
            }
            if (xform->_parentIdx >= 0) {
                UnkVu0Multiply(&attr->_m, &mvm->_m, &((igModelViewMatrixAttr**)graph->_instMvmAttrPtr->_data)[xform->_parentIdx]->_m);
            } else {
                func_001D9F90(&attr->_m, &mvm->_m);
            }
            while (k < srcCount && i == ((int*)graph->_srcMvmAttrIdx->_data)[k]) {
                *((igAttr***)graph->_destMvmAttrPtr->_data)[k++] = attr;
            }
            if (xform->_invJoint) {
                UnkVu0Multiply((igMatrix44f*)((char*)((igMatrixObject**)objects->_data)[xform->_moIdx] + igMatrixObject_k_m->_offset),
                               (igMatrix44f*)xform->_invJoint, &attr->_m);
            }
        }
        int records = graph->_bRecList->_count;
        for (i = 0; i < records; i++) {
            igBlendListRecord* record = ((igBlendListRecord**)graph->_bRecList->_data)[i];
            igBlendMatrixPaletteAttr* source = record->_attr;
            igBlendMatricesAttrPool* blendPool = traversal->_blendMatricesAttrPool;
            if (blendPool->_freeIndex >= blendPool->_count) {
                func_0022AF20(blendPool, (igObject* (*)(igMemoryPool*))igBlendMatricesAttr::instantiateFromPool);
            }
            igBlendMatricesAttr* blend = ((igBlendMatricesAttr**)blendPool->_data)[blendPool->_freeIndex++];
            unsigned int matrices = source->_currentMatrixCount;
            if (blend->_matrixCacheCapacity < matrices) {
                if (blend->_matrixCache) {
                    func_00160D80(blend, blend->_matrixCache);
                }
                blend->_matrixCache = (igMatrix44f*)func_00160BE0(blend, matrices * sizeof(igMatrix44f), 16);
                blend->_matrixCacheCapacity = matrices;
            }
            blend->_currentMatrixCount = matrices;
            unsigned int* indices = source->_matrixIndices;
            igMatrix44f* dst = blend->_matrixCache;
            for (unsigned int j = 0; j < source->_currentMatrixCount; j++) {
                func_001D9F90(dst, (igMatrix44f*)((char*)((igMatrixObject**)objects->_data)[*indices++] + igMatrixObject_k_m->_offset));
                dst++;
            }
            *record->_fwdPtr = blend;
        }
    } else {
        for (i = 0; i < mvmCount; i++) {
            igModelViewMatrixAttrPool* attrs = traversal->_matrixPool;
            igCompiledTransform* xform = ((igCompiledTransform**)graph->_xformInfoList->_data)[i];
            if (attrs->_freeIndex >= attrs->_count) {
                func_0022AF20(attrs, (igObject* (*)(igMemoryPool*))igModelViewMatrixAttr::instantiateFromPool);
            }
            igModelViewMatrixAttr* attr = ((igModelViewMatrixAttr**)attrs->_data)[attrs->_freeIndex++];
            graph->_instMvmAttrPtr->append(attr);
            if (xform->_boneIndex <= 0) {
                func_001D9F90(&attr->_m, palette);
            } else {
                func_001D9B90(&attr->_m, &palette[xform->_boneIndex], palette);
            }
            while (k < srcCount && i == ((int*)graph->_srcMvmAttrIdx->_data)[k]) {
                *((igAttr***)graph->_destMvmAttrPtr->_data)[k++] = attr;
            }
        }
        int records = graph->_bRecList->_count;
        igNonRefCountedTransformList* blendPalettes = traversal->_blendMatrixPaletteList;
        igMatrix44f* blendPalette = NULL;
        if (blendPalettes->_count > 0) {
            int last = blendPalettes->_count - 1;
            blendPalette = ((igMatrix44f**)blendPalettes->_data)[last];
        }
        for (i = 0; i < records; i++) {
            igBlendListRecord* record = ((igBlendListRecord**)graph->_bRecList->_data)[i];
            igBlendMatrixPaletteAttr* source = record->_attr;
            igBlendMatricesAttrPool* blendPool = traversal->_blendMatricesAttrPool;
            if (blendPool->_freeIndex >= blendPool->_count) {
                func_0022AF20(blendPool, (igObject* (*)(igMemoryPool*))igBlendMatricesAttr::instantiateFromPool);
            }
            igBlendMatricesAttr* blend = ((igBlendMatricesAttr**)blendPool->_data)[blendPool->_freeIndex++];
            unsigned int matrices = source->_currentMatrixCount;
            if (blend->_matrixCacheCapacity < matrices) {
                if (blend->_matrixCache) {
                    func_00160D80(blend, blend->_matrixCache);
                }
                blend->_matrixCache = (igMatrix44f*)func_00160BE0(blend, matrices * sizeof(igMatrix44f), 16);
                blend->_matrixCacheCapacity = matrices;
            }
            blend->_currentMatrixCount = matrices;
            unsigned int* indices = source->_matrixIndices;
            igMatrix44f* dst = blend->_matrixCache;
            for (unsigned int j = 0; j < source->_currentMatrixCount; j++) {
                func_001D9F90(dst, &blendPalette[*indices++]);
                dst++;
            }
            *record->_fwdPtr = blend;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020EF40);
#endif

void igEnvironmentMapShader2::vfuncAC(igTraversal* traversal) {
}

igQuaternionfList* igTransformSequence::getQuatList() {
    return _quatList;
}

/* Returns the translation key list. */
igVec3fList* igTransformSequence1_5::getXlateList() {
    return _xlateList;
}

/* Returns the number of key frames (the length of the time list). */
int igTransformSequence1_5::vfunc94() {
    return _timeListLong->_count;
}

igVec3fList* igTransformSequence::getScaleList() {
    return _scaleList;
}

struct UnkClearGroup : public igGroup {
    bool _enabled; /* 0x20 */
    float _scale; /* 0x24 */
    float _far; /* 0x28 */
    float _fovX; /* 0x2C, -1 when derived from _fovY */
    float _fovY; /* 0x30, -1 when derived from _fovX */
    float _near; /* 0x34 */
    float _far2; /* 0x38 */
    float _aspect; /* 0x3C */
    bool _dirty; /* 0x40 */
};
extern igProjectionMatrixAttr* D_00473D10;
extern igProjectionMatrixAttr* D_00473D18;
extern "C" void func_001DAB70(igMatrix44f* matrix, float fovX, float fovY, float aspect, float nearZ,
                              float farZ);
extern "C" void func_0020FE20(igObject* object);
#ifdef NON_MATCHING
/* hand: alch443. Fills the missing one of the two field-of-view angles from the other and the
   aspect, then builds the two perspective projections into D_00473D10 (far plane pushed out by the
   scale) and D_00473D18. */
extern "C" void func_0020FE20(igObject* object) {
    UnkClearGroup* node = (UnkClearGroup*)object;
    if (node->_fovX == -1.0f) {
        node->_fovX = node->_fovY * node->_aspect;
    } else if (node->_fovY == -1.0f) {
        node->_fovY = node->_fovX / node->_aspect;
    }
    igMatrix44f m;
    func_001DAB70(&m, 0.017453292f * node->_fovX, 0.017453292f * node->_fovY, node->_fovX / node->_fovY,
                  node->_near, node->_far + node->_scale * (0.01f * (node->_far - node->_near)));
    D_00473D10->setM(m);
    igMatrix44f m2;
    func_001DAB70(&m2, 0.017453292f * node->_fovX, 0.017453292f * node->_fovY, node->_fovX / node->_fovY,
                  node->_far, node->_far2);
    D_00473D18->setM(m2);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0020FE20);
#endif

/* Takes the node and the traversal's capability manager (func_0020FF70); always false here. */
extern "C" bool func_0020FF60(igObject* node, igCapabilityManager* caps) {
    return false;
}

extern "C" void func_00201E30(igAttrStackManager* manager, igAttr* attr);
extern "C" void func_002281D0(igSorter* sorter, igAttrStackManager* manager);
extern "C" void func_00229CC0(igSorter* sorter, igGeometry* geometry, igAttrStackManager* manager);
extern "C" unsigned int func_001DC8D0(const igVec4f* color, int arg);
extern unsigned char D_0046E7A4;
extern unsigned char D_0046EA68;
extern igClearAttr* D_00473CC0;
extern igAttr* D_00473CC8;
extern igAttr* D_00473CD0;
extern igGeometry* D_00473CD8;
extern igAttr* D_00473CE0;
extern igAttr* D_00473CE8;
extern igAttr* D_00473CF0;
extern igAttr* D_00473CF8;
extern igAttr* D_00473D00;
extern igAttr* D_00473D08;
extern igAttr* D_00473D20;
extern igAttr* D_00473D28;
extern igAttr* D_00473D30;
extern igAttr* D_00473D38;
extern "C" void func_0020FF70(igObject* a, igObject* b) {
    UnkClearGroup* node = (UnkClearGroup*)a;
    igCommonTraversal* traversal = (igCommonTraversal*)b;
    if (node->getChildCount() == 0) {
        return;
    }
    if (node->_enabled && !(node->_scale <= 1.0f)) {
        igVisualContext* vc = traversal->_vc;
        if (D_0046E7A4) {
            if (func_0020FF60(node, traversal->_capabilityManager) == true) {
                D_0046EA68 = 1;
            } else {
                D_0046EA68 = 0;
            }
            D_0046E7A4 = 0;
        }
        if (D_0046EA68) {
            igAttrStackManager* stack = traversal->_attrStack;
            if (node->_dirty) {
                func_0020FE20(node);
                node->_dirty = false;
            }
            igVec4f colour;
            vc->vfunc2C0(&colour);
            float depth = vc->getClearDepth();
            igClearAttr* clear = D_00473CC0;
            clear->_color = colour;
            clear->_colorPacked = func_001DC8D0(&colour, 1);
            D_00473CC0->_depth = depth;
            D_00473CC0->_depthF = depth;
            func_0022AB20(traversal->_sorter, 0, 0);
            func_00201D50(stack, D_00473CC8);
            func_00201D50(stack, D_00473CD0);
            func_002281D0(traversal->_sorter, stack);
            func_00201D50(stack, D_00473CC0);
            func_00201D50(stack, D_00473D18);
            func_0022ED40(traversal, node);
            func_00201E30(stack, D_00473D18);
            func_00201E30(stack, D_00473CC0);
            func_00201E30(stack, D_00473CD0);
            func_00201E30(stack, D_00473CC8);
            func_002281D0(traversal->_sorter, stack);
            func_00201D50(stack, D_00473D28);
            func_00201D50(stack, D_00473D08);
            func_00201D50(stack, D_00473D30);
            func_002281D0(traversal->_sorter, stack);
            func_00201D50(stack, D_00473CE0);
            func_00201D50(stack, D_00473CE8);
            if (vc->vfunc8C(0x10)) {
                func_00201D50(stack, D_00473D00);
            } else {
                func_00201D50(stack, D_00473CF8);
            }
            func_00201D50(stack, D_00473CF0);
            func_00201D50(stack, D_00473D20);
            func_00201D50(stack, D_00473D38);
            func_00229CC0(traversal->_sorter, D_00473CD8, stack);
            func_00201E30(stack, D_00473D38);
            func_00201E30(stack, D_00473D20);
            func_00201E30(stack, D_00473CF0);
            if (vc->vfunc8C(0x10)) {
                func_00201E30(stack, D_00473D00);
            } else {
                func_00201E30(stack, D_00473CF8);
            }
            func_00201E30(stack, D_00473CE8);
            func_00201E30(stack, D_00473CE0);
            func_00201E30(stack, D_00473D30);
            func_00201E30(stack, D_00473D08);
            func_00201E30(stack, D_00473D28);
            func_002281D0(traversal->_sorter, stack);
            func_00201D50(stack, D_00473D10);
            func_0022ED40(traversal, node);
            func_00201E30(stack, D_00473D10);
            func_002281D0(traversal->_sorter, stack);
            func_0022AC30(traversal->_sorter);
            return;
        }
    }
    func_0022AB20(traversal->_sorter, 0, 0);
    func_0022ED40(traversal, node);
    func_0022AC30(traversal->_sorter);
}

void igEnvironmentMapShader2::vfunc20(int arg) {
    igGroup::vfunc20(arg);
}

void igEnvironmentMapShader2::vfunc24() {
    igAttrListList* pushLists = _attrPushLists;
    int pushCount = pushLists->_count;
    for (int i = 0; i < pushCount; i++) {
        igObject* object = ((igObject**)pushLists->_data)[i];
        if (object) {
            igObjectRef::release(object);
        }
    }
    int n = pushLists->_count;
    for (int j = 0; j < n; j++) {
        ((igObject**)pushLists->_data)[j] = NULL;
    }
    pushLists->_count = 0;
    igAttrListList* popLists = _attrPopLists;
    int popCount = popLists->_count;
    for (int k = 0; k < popCount; k++) {
        igObject* object = ((igObject**)popLists->_data)[k];
        if (object) {
            igObjectRef::release(object);
        }
    }
    int m = popLists->_count;
    for (int l = 0; l < m; l++) {
        ((igObject**)popLists->_data)[l] = NULL;
    }
    popLists->_count = 0;
    if (!func_0015D920(getMeta(), true)) {
        vfuncC0();
    }
    igGroup::vfunc24();
}

/* Slot 0x50: returns igEnvironmentMapShader2's meta object. */
igMetaObject* igEnvironmentMapShader2::getMeta() {
    return _Meta;
}

/* hand: alch397. The attributes all environment-map shaders share, created by slot 0xBC and
   released by slot 0xC0. The first three are plain pointers (stored without a count, released
   by hand), the alpha state a counted igRef. */
extern igTextureStateAttr* D_00473D40; /* texturing enabled, unit 0 (hand: alch370, alch397) */
extern igBlendStateAttr* D_00473D48; /* blending enabled: a transparent shader's blend state */
extern igBlendStateAttr* D_00473D50; /* blending disabled: an opaque shader's blend state */
igRef<igAlphaStateAttr> D_00473D68(NULL); /* alpha test disabled */

/* hand: alch397. Creates the shared attributes on first use. */
void igEnvironmentMapShader2::vfuncBC(igCapabilityManager* manager) {
    if (!D_00473D40) {
        D_00473D40 = igTextureStateAttr::instantiateFromPool(func_00160E30(this));
        D_00473D40->setEnabled(true);
        D_00473D40->setCachedUnitID(0);
    }
    if (!D_00473D48) {
        D_00473D48 = igBlendStateAttr::instantiateFromPool(func_00160E30(this));
        D_00473D48->setEnabled(true);
    }
    if (!D_00473D50) {
        D_00473D50 = igBlendStateAttr::instantiateFromPool(func_00160E30(this));
        D_00473D50->setEnabled(false);
    }
    if (!D_00473D68) {
        D_00473D68.instantiate(func_00160E30(this));
        D_00473D68->setEnabled(false);
    }
}

/* hand: alch397. Releases the shared attributes. */
void igEnvironmentMapShader2::vfuncC0() {
    if (D_00473D40) {
        igObjectRef::release(D_00473D40);
        D_00473D40 = NULL;
    }
    if (D_00473D48) {
        igObjectRef::release(D_00473D48);
        D_00473D48 = NULL;
    }
    if (D_00473D50) {
        igObjectRef::release(D_00473D50);
        D_00473D50 = NULL;
    }
    D_00473D68 = NULL;
}

extern "C" char D_0043A860[]; /* the registry key of the discard-unused-images option (hand: alch397) */

/* hand: alch397. Configures the shader: reads the discard-unused-images option (default true)
   and creates its own attributes: the environment-map bind, coordinate source (mode 2) and
   function (mode 2) on unit 0; with a diffuse texture bind, the diffuse coordinate source (mode 0)
   and function (mode 1) and the shared blend state chosen by _isTransparent; with a gloss map,
   its bind, a coordinate source (the diffuse one when they share an index) and a function. */
void igEnvironmentMapShader2::vfuncC4(igCapabilityManager* manager) {
    igRegistry* registry = D_00470908->_registry;
    bool value = true;
    func_0023DA30(registry, 7, D_0043A860, &value, value, 1);
    _discardUnusedImages = value;
    _envMapTextureBind = igRef<igTextureBindAttr>(igTextureBindAttr::instantiateFromPool(func_00160E30(this)), igTakeOver);
    _envMapTextureBind->vfunc7C(_envMapTexture);
    _envMapTextureBind->setCachedUnitID(0);
    _envMapCoordSource = igRef<igTextureCoordSourceAttr>(igTextureCoordSourceAttr::instantiateFromPool(func_00160E30(this)), igTakeOver);
    _envMapCoordSource->setMode((IG_GFX_TEXTURE_COORD_SOURCE)2);
    _envMapCoordSource->setCachedUnitID(0);
    _envMapTextureFunc = igRef<igTextureFunctionAttr>(igTextureFunctionAttr::instantiateFromPool(func_00160E30(this)), igTakeOver);
    _envMapTextureFunc->_mode = 2;
    _envMapTextureFunc->setCachedUnitID(0);
    if (_diffuseTextureBind) {
        _diffuseTextureBind->setCachedUnitID(0);
        _diffuseCoordSource = igRef<igTextureCoordSourceAttr>(igTextureCoordSourceAttr::instantiateFromPool(func_00160E30(this)), igTakeOver);
        _diffuseCoordSource->setMode((IG_GFX_TEXTURE_COORD_SOURCE)0);
        _diffuseCoordSource->setCachedUnitID(0);
        _diffuseCoordSource->setTexCoordIndex(_diffuseTextureCoordIndex);
        _diffuseTextureFunc = igRef<igTextureFunctionAttr>(igTextureFunctionAttr::instantiateFromPool(func_00160E30(this)), igTakeOver);
        _diffuseTextureFunc->_mode = 1;
        _diffuseTextureFunc->setCachedUnitID(0);
        if (_isTransparent) {
            _diffuseBlendState = D_00473D48;
        } else {
            _diffuseBlendState = D_00473D50;
        }
    }
    if (_glossMapTexture) {
        _glossMapTextureBind = igRef<igTextureBindAttr>(igTextureBindAttr::instantiateFromPool(func_00160E30(this)), igTakeOver);
        _glossMapTextureBind->vfunc7C(_glossMapTexture);
        _glossMapTextureBind->setCachedUnitID(0);
        if (_diffuseCoordSource && _glossTextureCoordIndex == _diffuseTextureCoordIndex) {
            _glossMapCoordSource = _diffuseCoordSource;
        } else {
            _glossMapCoordSource = igRef<igTextureCoordSourceAttr>(igTextureCoordSourceAttr::instantiateFromPool(func_00160E30(this)), igTakeOver);
            _glossMapCoordSource->setMode((IG_GFX_TEXTURE_COORD_SOURCE)0);
            _glossMapCoordSource->setCachedUnitID(0);
            _glossMapCoordSource->setTexCoordIndex(_glossTextureCoordIndex);
        }
        _glossMapTextureFunc = igRef<igTextureFunctionAttr>(igTextureFunctionAttr::instantiateFromPool(func_00160E30(this)), igTakeOver);
        _glossMapTextureFunc->_mode = 0;
        _glossMapTextureFunc->setCachedUnitID(0);
    }
}

/* Empties the push and pop attribute lists and releases the configured attributes. */
void igEnvironmentMapShader2::vfuncC8(igCapabilityManager* manager) {
    {
        igObjectList* list = _attrPushLists;
        int n = list->_count;
        for (int j = 0; j < n; j++) {
            igObject* item = ((igObject**)list->_data)[j];
            if (item) {
                igObjectRef::release(item);
            }
        }
        int m = list->_count;
        for (int k = 0; k < m; k++) {
            ((igObject**)list->_data)[k] = NULL;
        }
        list->_count = 0;
    }
    {
        igObjectList* list = _attrPopLists;
        int n = list->_count;
        for (int j = 0; j < n; j++) {
            igObject* item = ((igObject**)list->_data)[j];
            if (item) {
                igObjectRef::release(item);
            }
        }
        int m = list->_count;
        for (int k = 0; k < m; k++) {
            ((igObject**)list->_data)[k] = NULL;
        }
        list->_count = 0;
    }
    _useRenderPackage = false;
    _envMapTextureBind = NULL;
    _envMapCoordSource = NULL;
    _envMapTextureFunc = NULL;
    _diffuseCoordSource = NULL;
    _diffuseTextureFunc = NULL;
    _diffuseBlendState = NULL;
    _glossMapTextureBind = NULL;
    _glossMapCoordSource = NULL;
    _glossMapTextureFunc = NULL;
}

/* Draws the shader: configures it first when needed (slot 0xB8) and sets it up (slot 0xAC);
   with no passes the children are traversed plainly, otherwise each pass pushes its attributes
   (a stack with no override takes the new top as its override), traverses the children and pops
   that pass's pop list in reverse order, inside a sorter section when _useRenderPackage is set. */
void igEnvironmentMapShader2::vfuncA8(igTraversal* t) {
    igCommonTraversal* traversal = (igCommonTraversal*)t;
    igAttrStackManager* manager = traversal->_attrStack._ptr;
    if (!_configured) {
        vfuncB8(traversal->_capabilityManager);
    }
    vfuncAC(traversal);
    int passes = _attrPushLists->_count;
    if (passes == 0) {
        func_0022ED40(traversal, this);
        return;
    }
    if (_useRenderPackage) {
        func_0022AB20(traversal->_sorter, _isTransparent, false);
    }
    for (int i = 0; i < passes; i++) {
        int j;
        igAttrList* list = ((igAttrList**)_attrPushLists->_data)[i];
        int count = list->_count;
        for (j = 0; j < count; j++) {
            igAttr* attr = ((igAttr**)list->_data)[j];
            int index = attr->_cachedUnitID + manager->_attrStackIndexTable[attr->_cachedAttrIndex];
            igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[index];
            if (stack->_cachedOverride < 0) {
                stack->_cachedOverride = stack->_count;
            }
            stack->push(attr);
            func_00201EF0(manager, stack, index);
        }
        func_0022ED40(traversal, this);
        igAttrList* popList = ((igAttrList**)_attrPopLists->_data)[i];
        for (j = popList->_count - 1; j >= 0; j--) {
            igAttr* attr = ((igAttr**)popList->_data)[j];
            int index = attr->_cachedUnitID + manager->_attrStackIndexTable[attr->_cachedAttrIndex];
            igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[index];
            int last = stack->_count - 1;
            igAttr* top = ((igAttr**)stack->_data)[last];
            if (stack->_popProc && top == attr) {
                ((void (*)(igAttr*, void*))stack->_popProc)(top, manager->_popProcData);
            }
            stack->_count--;
            if (stack->_count == stack->_cachedOverride) {
                stack->_cachedOverride = -1;
            }
            func_00201EF0(manager, stack, index);
        }
    }
    if (_useRenderPackage) {
        func_0022AC30(traversal->_sorter);
    }
}

void igEnvironmentMapShader2::setEnvMapTexture(igTextureCubeAttr* envMapTexture) {
    _envMapTexture = envMapTexture;
    _envMapTexture->_applyType = igTextureCubeAttr::NOT_SET;
    bool hasImage = _envMapTexture->getImage(0) != NULL;
    if (!hasImage) {
        func_00211920(_envMapTexture);
    }
    _configured = false;
}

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

extern "C" void func_00114410(igTextureCubeAttr* attr, int mode);

/* hand: alch423. Releases and rebuilds the shader's attributes; with an environment map, builds
   one attribute list (appended to both the push and pop lists) holding the coordinate source,
   the shared texturing state, the bind and the function, after setting the map's apply type to
   the sphere map (with no image: the map's default image, discarded when unused). */
void igEnvironmentMapShader2::vfuncB8(igCapabilityManager* manager) {
    vfuncC8(manager);
    vfuncBC(manager);
    vfuncC4(manager);
    _configured = true;
    if (_envMapTexture) {
        igAttrList* list = igAttrList::instantiateFromPool(func_00160E30(this));
        func_00161B00(_attrPushLists, list);
        func_00161B00(_attrPopLists, list);
        igObjectRef::release(list);
        _envMapTexture->_applyType = igTextureCubeAttr::SPHERE_MAP;
        bool hasImage = _envMapTexture->getImage(0) != NULL;
        if (!hasImage) {
            func_00211920(_envMapTexture);
            if (_discardUnusedImages) {
                func_00114410(_envMapTexture, 1);
            }
        }
        func_00161B00(list, _envMapCoordSource);
        func_00161B00(list, D_00473D40);
        func_00161B00(list, _envMapTextureBind);
        func_00161B00(list, _envMapTextureFunc);
    }
}

void igEnvironmentMapShader2::vfuncB0(int mode) {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00211920);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00212190);

/* hand: alch439. The dominant axis of v and its sign: 0/1 for -x/+x, 2/3 for -y/+y, 4/5 for
   -z/+z; -1 when no component is strictly largest or the largest one is zero. */
extern "C" int func_00212650(const igVec3f* v) {
    float a[3];
    int result = -1;
    int i;

    a[0] = v->x;
    a[1] = v->y;
    a[2] = v->z;
    for (i = 0; i < 3; i++) {
        if (a[i] < 0.0f) {
            a[i] *= -1.0f;
        }
    }
    if (a[0] > a[1] && a[0] > a[2]) {
        if ((*v)[0] < 0.0f) {
            result = 0;
        } else if ((*v)[0] > 0.0f) {
            result = 1;
        }
    } else if (a[1] > a[0] && a[1] > a[2]) {
        if ((*v)[1] < 0.0f) {
            result = 2;
        } else if ((*v)[1] > 0.0f) {
            result = 3;
        }
    } else if (a[2] > a[0] && a[2] > a[1]) {
        if ((*v)[2] < 0.0f) {
            result = 4;
        } else if ((*v)[2] > 0.0f) {
            result = 5;
        }
    }
    return result;
}

extern float D_003F6860;
extern float D_003F6868;
extern float D_003F6870;
/* The scale is read through the reference after each store (three loads), as the target shows;
   a by-value scale is read once. */
static inline void scaleVec3(float* v, const float& s) {
    v[0] *= s;
    v[1] *= s;
    v[2] *= s;
}
/* Reads the texel of one cube-map face image that a direction points at: the direction is
   projected onto the face (divided by minus its major component), mapped from -1..1 to 0..1
   (in place) and scaled by the image's size; _pz bytes are copied to out. */
extern "C" void func_002127C0(float* dir, igImage* image, int* face, unsigned char* out) {
    int bpp;
    int x;
    unsigned char* pixels;
    int width;
    int y;
    int height;
    pixels = image->_pImage;
    x = 0;
    width = image->_px;
    height = image->_py;
    bpp = image->_pz;
    y = 0;
    if (*face == 0 || *face == 1) {
        if (dir[0] != 0.0f) {
            float scale = -1.0f / dir[0];
            dir[0] *= scale;
            dir[1] *= scale;
            dir[2] *= scale;
        }
        dir[1] *= -1.0f;
        dir[1] += 1.0f;
        dir[2] += 1.0f;
        scaleVec3(dir, D_003F6860);
        if (*face == 1) {
            y = (1.0f - dir[1]) * height;
        } else {
            y = dir[1] * height;
        }
        x = dir[2] * width;
    } else if (*face == 4 || *face == 5) {
        if (dir[2] != 0.0f) {
            float scale = -1.0f / dir[2];
            dir[0] *= scale;
            dir[1] *= scale;
            dir[2] *= scale;
        }
        dir[1] *= -1.0f;
        dir[1] += 1.0f;
        if (*face == 5) {
            dir[0] *= -1.0f;
        }
        dir[0] += 1.0f;
        scaleVec3(dir, D_003F6868);
        if (*face == 4) {
            x = (1.0f - dir[0]) * width;
        } else {
            x = dir[0] * width;
        }
        if (*face == 5) {
            y = (1.0f - dir[1]) * height;
        } else {
            y = dir[1] * height;
        }
    } else if (*face == 2 || *face == 3) {
        if (dir[1] != 0.0f) {
            float scale = -1.0f / dir[1];
            dir[0] *= scale;
            dir[1] *= scale;
            dir[2] *= scale;
        }
        dir[2] *= -1.0f;
        dir[2] += 1.0f;
        dir[0] += 1.0f;
        scaleVec3(dir, D_003F6870);
        if (*face == 3) {
            x = (1.0f - dir[0]) * width;
        } else {
            x = dir[0] * width;
        }
        y = dir[2] * height;
    }
    unsigned char* texel = pixels + bpp * (x + y * width);
    for (int i = 0; i < bpp; i++) {
        out[i] = texel[i];
    }
}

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

void igFrustCullTraversal::vfunc20(int arg) {
    igCommonTraversal::vfunc20(arg);
    if (!arg) {
        _travProcs = D_00473D70;
        _modeMask |= 0x200;
        _cd->setEnabled(false);
    }
}

extern "C" void func_00212D80(igTraversalFunctionList* list, igMetaObject* meta) {
    func_00207370(list, meta);
    if (!igNode::_Meta || !igNode::_Meta->isRegistered()) {
        igNode::registerClass();
    }
    if (func_0015DE80(meta, igNode::_Meta)) {
        func_0022EC60(list, meta, func_00213700);
    }
    if (!igPlanarShadowShader::_Meta || !igPlanarShadowShader::_Meta->isRegistered()) {
        igPlanarShadowShader::registerClass();
    }
    if (func_0015DE80(meta, igPlanarShadowShader::_Meta)) {
        func_0022EC60(list, meta, func_00213800);
    }
}

void igFrustCullTraversal::vfunc58(igNode* node) {
    igCommonTraversal::vfunc58(node);
}


extern "C" void func_00212E70(igFrustCullTraversal* traversal, igMatrix44f* modelView, igMatrix44f* projection) {
    func_001D9B90(&traversal->_compMat, modelView, projection);
    traversal->_curMVMat = modelView;
    traversal->_curProjectionMat = projection;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00212EC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00213190);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002132F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00213700);


/* hand: alch79. igFrustCullTraversal's function for igPlanarShadowShader (registered by
   func_00212D80): runs the D_00473CB0 list's function at the node's _handle. */
extern "C" int func_00213800(igTraversal* traversal, igNode* node) {
    igPlanarShadowShader* shader = (igPlanarShadowShader*)node;
    return ((igTraversalFunction*)D_00473CB0->_data)[shader->_handle](traversal, node);
}

/* Sets _outerFrustCullScale (and its reciprocal in D_003F6878) when the scale is at least 1 and
   below _outerScissorWindowScale; returns whether it did. */
extern "C" bool ig_frust_cull_traversal_set_outer_frust_cull_scale(igFrustCullTraversal* traversal, float scale) {
    if (scale < traversal->_outerScissorWindowScale) {
        if (scale >= 1.0f) {
            traversal->_outerFrustCullScale = scale;
            D_003F6878 = 1.0f / scale;
            return true;
        }
    }
    return false;
}

/* Sets _outerScissorWindowScale (and its reciprocal in D_003F6880) when the scale is at least 1
   and above _outerFrustCullScale; returns whether it did. */
extern "C" bool ig_frust_cull_traversal_set_outer_scissor_window_scale(igFrustCullTraversal* traversal, float scale) {
    if (traversal->_outerFrustCullScale < scale) {
        if (scale >= 1.0f) {
            traversal->_outerScissorWindowScale = scale;
            D_003F6880 = 1.0f / scale;
            return true;
        }
    }
    return false;
}

extern "C" void ig_meta_field_set_field_name(igMetaField* field, igStringRef name);
extern "C" void func_0015E2B0(igMetaObject* meta, igMetaField* field);
extern "C" char D_0043A890[];

/* hand: alch441. Adds igGeometry's static igGeometrySetAttr reference field (slot D_00473D78,
   constructed with the object, not persistent), once. */
extern "C" void func_002138D0() {
    if (!D_00473D78) {
        igRef<igObjectRefMetaField> field((igObjectRefMetaField*)func_0011EDB0(func_001523F0()), igTakeOver);
        D_00473D78 = field;
        ig_meta_field_set_field_name(field, D_0043A890);
        field->_construct = true;
        field->_persistent = false;
        if (!igGeometrySetAttr::_Meta || !igGeometrySetAttr::_Meta->isRegistered()) {
            igGeometrySetAttr::registerClass();
        }
        field->_metaObject = igGeometrySetAttr::_Meta;
        func_0015E2B0(igGeometry::_Meta, field);
    }
}

/* After igGroup's hook, maps _flags to the geometry set attribute's _renderListState: bit 8
   deletes the original after making a render list, bit 4 uses a render list, else immediate. */
void igGeometry::vfunc40() {
    igGroup::vfunc40();
    igGeometrySetAttr* attr = *(igGeometrySetAttr**)((char*)this + D_00473D78->_offset);
    if (_flags & 8) {
        attr->_renderListState = igGeometrySetAttr::USE_RENDER_LIST_DELETE_ORIGINAL;
    } else if (_flags & 4) {
        attr->_renderListState = igGeometrySetAttr::USE_RENDER_LIST;
    } else {
        attr->_renderListState = igGeometrySetAttr::IMMEDIATE;
    }
}

/* Replaces _flags with arg and maps them to the geometry set attribute's _renderListState as
   slot 0x40 does. */
void igGeometry::setFlags(int arg) {
    _flags = arg;
    igGeometrySetAttr* attr = *(igGeometrySetAttr**)((char*)this + D_00473D78->_offset);
    if (arg & 8) {
        attr->_renderListState = igGeometrySetAttr::USE_RENDER_LIST_DELETE_ORIGINAL;
    } else if (arg & 4) {
        attr->_renderListState = igGeometrySetAttr::USE_RENDER_LIST;
    } else {
        attr->_renderListState = igGeometrySetAttr::IMMEDIATE;
    }
}

/* Sets or clears the given _flags bits, then maps the flags to the geometry set attribute's
   _renderListState as slot 0x40 does. */
void igGeometry::vfunc68(int flags, bool on) {
    if (on) {
        _flags |= flags;
    } else {
        _flags &= ~flags;
    }
    igGeometrySetAttr* attr = *(igGeometrySetAttr**)((char*)this + D_00473D78->_offset);
    if (_flags & 8) {
        attr->_renderListState = igGeometrySetAttr::USE_RENDER_LIST_DELETE_ORIGINAL;
    } else if (_flags & 4) {
        attr->_renderListState = igGeometrySetAttr::USE_RENDER_LIST;
    } else {
        attr->_renderListState = igGeometrySetAttr::IMMEDIATE;
    }
}

/* Bakes the matrix into the vertices of each geometry attribute whose vertex array has data kind
   0 (format bits 4-7 clear), through the attribute's slot 0x7C. */
void igGeometry::vfunc64(const igMatrix44f* m) {
    igAttrList* list = _attributes;
    unsigned int count = list->_count;
    for (unsigned int i = 0; i < count; i++) {
        igObject* item = ((igObject**)list->_data)[i];
        if (item && ig_object_is_of_type(item, igGeometryAttr::_Meta)) {
            igGeometryAttr* attr = (igGeometryAttr*)item;
            unsigned char kind = (*attr->_vertexArray->vfunc5C() & 0xF0) >> 4;
            if (!kind) {
                attr->vfunc7C(m);
            }
        }
    }
}

/* Counts the triangles of the geometry's attributes: triangle lists by _numPrims, strips by
   _numVerts - 2 * _numPrims (alch121). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc94__10igGeometryFv);

/* Frees what each attribute and the geometry set attribute keep in the visual context (attribute
   slot 0x68). */
void igGeometry::vfunc74() {
    unsigned int count = _attributes->_count;
    for (unsigned int i = 0; i < count; i++) {
        ((igAttr**)_attributes->_data)[i]->vfunc68();
    }
    igGeometrySetAttr* attr = *(igGeometrySetAttr**)((char*)this + D_00473D78->_offset);
    if (attr) {
        attr->vfunc68();
    }
}

extern "C" void func_00213D90(igGeometry* geometry, unsigned int flags, int on) {
    unsigned int count = geometry->_attributes->_count;
    for (unsigned int i = 0; i < count; i++) {
        igGeometryAttr* attr = ((igGeometryAttr**)geometry->_attributes->_data)[i];
        if (attr) {
            igVertexArray* array = attr->_vertexArray;
            if (array) {
                unsigned int usage = array->_usageFlags;
                array->setUsageFlags(on ? usage | flags : usage & ~(usage & ~flags));
            }
        }
    }
}

/* The last node of a graph path. */
extern "C" igNode* func_00213E60(igGraphPath* path) {
    igNodeList* list = path->_path;
    int index = list->_count - 1;
    return ((igNode**)list->_data)[index];
}

/* The node before the last of a graph path (NULL for a path of one node). */
extern "C" igGroup* func_00213E80(igGraphPath* path) {
    igNode* node = NULL;
    if (!func_00213EF0(path)) {
        int index = func_00213F20(path) - 2;
        node = ((igNode**)path->_path->_data)[index];
    }
    igGroup* parent;
    if (node) {
        parent = (igGroup*)node;
    } else {
        parent = NULL;
    }
    return parent;
}

extern "C" bool func_00213EF0(igGraphPath* path) {
    return func_00213F20(path) == 1;
}

extern "C" int func_00213F20(igGraphPath* path) {
    return path->_path->_count;
}

extern "C" void func_00213F30(igGraphPath* path, int count, igMatrix44f* matrix, long time) {
    func_001D9A20(matrix);
    for (int i = 0; i < count; i++) {
        igNode* node = ((igNode**)path->_path->_data)[i];
        if (func_0015DE80(node->getMeta(), igTransform::_Meta)) {
            igTransform* transform = (igTransform*)node;
            if (transform->_target == 0) {
                transform->vfunc94(time);
                func_001D9D70(matrix, &transform->_m);
            }
        } else if (func_0015DE80(node->getMeta(), igTimeTransform::_Meta)) {
            time = ((igTimeTransform*)node)->vfunc9C(time);
        }
    }
}

/* Slot 0x50: returns igNode's meta object. */
igMetaObject* igNode::getMeta() {
    return _Meta;
}

/* Accumulates the whole path's transforms. */
extern "C" void func_00214070(igGraphPath* path, igMatrix44f* matrix, long time) {
    func_00213F30(path, func_00213F20(path), matrix, time);
}

#ifdef NON_MATCHING
/* Brings each child's parent list in line with the child list: a child that appears n times
   among the children and m times among its parents is attached (slot 0x7C) or detached (slot
   0x80) until both counts agree. */
void igGroup::vfunc40() {
    igNode::vfunc40();
    int count = 0;
    if (_childList) {
        count = _childList->_count;
    }
    for (int i = 0; i < count; i++) {
        igNodeList* list = _childList;
        igNode* child = ((igNode**)list->_data)[i];
        if (child) {
            int n = 0;
            for (int j = 0; j < count; j++) {
                if (((igNode**)list->_data)[j] == child) {
                    n++;
                }
            }
            igNonRefCountedNodeList* parents = child->_parentList;
            int m = 0;
            int parentCount = parents->_count;
            for (int k = 0; k < parentCount; k++) {
                if (((igNode**)parents->_data)[k] == this) {
                    m++;
                }
            }
            for (int k = m; k < n; k++) {
                child->vfunc7C(this);
            }
            for (int k = n; k < m; k++) {
                child->vfunc80(this);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc40__7igGroupFv);
#endif

/* Appends child at the end of group's children through slot 0x84; returns the new child count,
   or -1 when the group refused it. */
extern "C" int func_00214250(igGroup* group, igNode* child) {
    int count = group->_childList ? group->_childList->_count : 0;
    if (group->vfunc84(count, child)) {
        return count + 1;
    }
    return -1;
}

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

/* Shutdown hook: removes the group from the parent list of each of its children, then runs
   igNode's hook. */
void igGroup::vfunc24() {
    unsigned int count = _childList ? _childList->_count : 0;
    for (unsigned int i = 0; i < count; i++) {
        ((igNode**)_childList->_data)[i]->vfunc80(this);
    }
    igNode::vfunc24();
}

extern "C" void func_00214650(igGroup* group, int flags);

/* Removes child index from the group: the child drops the group as its parent, leaves the
   child list and its flags are taken off the group (func_00214650); returns the child, or
   NULL when index is past the last child. */
extern "C" igRef<igNode> func_002143F0(igGroup* group, int index) {
    if (index < group->getChildCount()) {
        igRef<igNode> child = ((igNode**)group->_childList->_data)[index];
        child->vfunc80(group);
        group->_childList->removeAt(index);
        func_00214650(group, child->_flags);
        return child;
    }
    return NULL;
}

/* Removes child from the group through func_002143F0; returns its former index, or -1 when
   the group does not hold it. */
extern "C" int func_00214590(igGroup* group, igNode* child) {
    unsigned int count = group->getChildCount();
    bool found = false;
    unsigned int i;
    for (i = 0; i < count; i++) {
        if (((igNode**)group->_childList->_data)[i] == child) {
            found = true;
            break;
        }
    }
    if (found) {
        func_002143F0(group, i);
        return i;
    }
    return -1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00214650);

/* Sets the given bits of the node's _flags when on is true and clears them otherwise. */
void igNode::vfunc68(int flags, bool on) {
    if (on) {
        _flags |= flags;
    } else {
        _flags &= ~flags;
    }
}

/* True when the group has at most one parent and every child answers slot 0x60 the same way, so
   the whole subtree is unshared. */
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

/* True when the node has at most one parent, so it is not shared in the graph (groups also ask
   their children). */
bool igNode::vfunc60() {
    return vfunc54() < 2;
}

/* Passes the matrix on to each child's slot 0x64. */
void igGroup::vfunc64(const igMatrix44f* m) {
    unsigned int count = _childList ? _childList->_count : 0;
    for (unsigned int i = 0; i < count; i++) {
        ((igNode**)_childList->_data)[i]->vfunc64(m);
    }
}

/* Base body of slot 0x64 (bake a matrix into the subtree): a plain node holds nothing to
   transform. */
void igNode::vfunc64(const igMatrix44f* m) {
}

/* Sort callback: orders properties by key. */
extern "C" int func_00214920(igProperty** a, igProperty** b) {
    return (*a)->_key->vfunc58((*b)->_key);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00214940);

igProperty* igHashedUserInfo::vfunc8C(igPropertyKey* key) {
    igProperty* search = func_00214940(this);
    search->_key = key;
    igPropertyList* list = _propertyList;
    int index = list->sortedFind(search, func_00214920);
    if (index == -1) {
        return NULL;
    }
    return ((igProperty**)_propertyList->_data)[index];
}

igResult igHashedUserInfo::vfunc90(igPropertyKey* key) {
    igProperty* search = func_00214940(this);
    search->_key = key;
    igPropertyList* list = _propertyList;
    int index = list->sortedFind(search, func_00214920);
    if (index >= 0) {
        list->removeAt(index);
        return D_0042B270;
    }
    return D_0042B278;
}

#ifdef NON_MATCHING
/* sig12: near miss (35 diffs): count and index swap s0/s2, and the insert's copy is scheduled
   differently (docs/hard-functions.md). */
igResult igHashedUserInfo::vfunc94(igProperty* property) {
    igPropertyList* list = _propertyList;
    int count = list->getCount();
    list->sortedInsert(property, func_00214920);
    if (count == _propertyList->getCount()) {
        return D_0042B270;
    }
    return D_0042B278;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc94__16igHashedUserInfoFP10igProperty);
#endif

extern "C" void func_00214CC0(igObject* object, void* arg) {
    static char initialized;
    static igMetaField* field;
    if (!initialized) {
        field = func_0015DB50(igMetaField::_Meta, "_invarianceFunction");
        initialized = 1;
    }
    void (*function)(void*) = *(void (**)(void*))((char*)object + field->_offset);
    if (function) {
        function(arg);
    }
}

extern "C" igRef<igRegistry> func_0021B890(igIniShaderFactory* factory, const char* name);

/* Loads the implementation registry named by _implementationName unless one is loaded and
   reload is false; a different registry drops the interface (registry, file name and section)
   before it is stored. Returns whether an implementation is held. */
extern "C" bool func_00214D40(igIniShaderFactory* factory, bool reload) {
    if (!reload && factory->_implementation) {
        return true;
    }
    igRef<igRegistry> registry = func_0021B890(factory, factory->_implementationName._string);
    if (registry != factory->_implementation) {
        factory->_interface = NULL;
        factory->_interfaceFileName = (const char*)NULL;
        factory->_interfaceSection = -1;
        factory->_implementation = registry;
    }
    return factory->_implementation != NULL;
}

extern "C" int func_00165E70(igRegistry* registry, const char* name, int create);
extern "C" bool func_00166360(igRegistry* registry, int section, const char* name, igStringRef* value,
                             const char* defaultValue, int create);
extern "C" int func_0016B5B0(const char* a, const char* b);
extern "C" igRef<igStringObj> ig_resolve_opened_file_name(const char* name);
extern "C" char D_0043A8C8[]; /* "Interface" */
extern "C" char D_0043A8D8[]; /* "fileName" */
extern "C" char D_0043A8E8[]; /* "section" */

/* Loads the interface registry unless one is loaded and reload is false: the implementation's
   "Interface" section names the file ("fileName", the implementation's own file when absent)
   and the section ("section") to use; the implementation itself when the file is the same
   (lane alch399). Returns whether an interface is held. */
extern "C" bool func_00214EE0(igIniShaderFactory* factory, bool reload) {
    if (!reload && factory->_interface) {
        return true;
    }
    if (!func_00214D40(factory, reload)) {
        return false;
    }
    factory->_interface = NULL;
    factory->_interfaceFileName = (const char*)NULL;
    factory->_interfaceSection = -1;
    int section = func_00165E70(factory->_implementation, D_0043A8C8, 0);
    if (section < 0) {
        return false;
    }
    igStringRef fileName;
    igStringRef sectionName;
    bool hasFileName = func_00166360(factory->_implementation, section, D_0043A8D8, &fileName, D_0043A8C0, 0);
    igRef<igStringObj> filePath(NULL);
    igRef<igStringObj> implementationPath(NULL);
    if (!hasFileName) {
        fileName = factory->_implementationName;
    }
    bool hasSection = func_00166360(factory->_implementation, section, D_0043A8E8, &sectionName, D_0043A8C0, 0);
    if (!hasSection) {
        return false;
    }
    implementationPath = ig_resolve_opened_file_name(factory->_implementationName._string);
    filePath = ig_resolve_opened_file_name(fileName._string);
    if (!filePath) {
        return false;
    }
    if (!func_0016B5B0(filePath->getString(), implementationPath->getString())) {
        factory->_interface = factory->_implementation;
    } else {
        factory->_interface = func_0021B890(factory, fileName._string);
        if (!factory->_interface) {
            return false;
        }
    }
    factory->_interfaceSection = func_00165E70(factory->_interface, sectionName._string, 0);
    if (factory->_interfaceSection == -1) {
        factory->_interface = NULL;
        return false;
    }
    factory->_interfaceFileName = fileName;
    return true;
}

extern "C" char D_0043A8F0[]; /* "configuration" */

/* The "fileName" value of the implementation's "configuration" section, or a null string
   (lane alch399). */
extern "C" igStringRef func_002157C0(igIniShaderFactory* factory) {
    if (!func_00214D40(factory, false)) {
        return igStringRef();
    }
    int section = func_00165E70(factory->_implementation, D_0043A8F0, 0);
    if (section == -1) {
        return igStringRef();
    }
    igStringRef fileName;
    bool found = func_00166360(factory->_implementation, section, D_0043A8D8, &fileName, D_0043A8C0, 0);
    if (!found) {
        return igStringRef();
    }
    return fileName;
}

igRef<igStringObj> igIniShaderFactory::vfunc58(const char* name) {
    igRef<igStringObj> value = NULL;
    if (!func_00214EE0(this, false)) {
        return NULL;
    }
    if (!func_001661C0(_interface, _interfaceSection, name, &value, D_0043A8C0, 0)) {
        return NULL;
    }
    return value;
}

extern "C" void func_0015D1E0(igMetaField* field, igObject* object, igMetaField* source, char* data);
extern "C" const char D_00437958[]; /* hand: alch368, the source field's name looked up on the value's meta */
/* hand: alch368. Sets object's field from value (a reference field directly, after a type check,
   else through the value's field named D_00437958), then, given an interface, adds a data pump
   driving that field to the factory's shader data (creating its pump info on first use). */
extern "C" bool func_00215A90(igIniShaderFactory* factory, igObject* object, igMetaField* field, igObject* value,
                              igDataPumpInterface* dpi) {
    if (ig_object_is_of_type(field, igObjectRefMetaField::_Meta)) {
        if (value && !ig_object_is_of_type(value, ((igObjectRefMetaField*)field)->_metaObject)) {
            return false;
        }
        func_00163050((igObjectRefMetaField*)field, object, value);
    } else {
        igMetaField* source = func_0015DB50(value->getMeta(), D_00437958);
        if (!source) {
            return false;
        }
        if (source->isNotOfType(field->getMeta())) {
            return false;
        }
        func_0015D1E0(field, object, source, (char*)value);
    }
    if (dpi) {
        igMetaField* computed = dpi->getValueMetaField();
        igRef<igDataPump> pump(igDataPump::instantiateFromPool(func_00160E30(factory)), igTakeOver);
        if (computed->getMeta()->isNotSubclassOf(field->getMeta())) {
            return false;
        }
        pump->setInterface(dpi);
        pump->setDestination(object, field->_fieldName._string);
        if (!factory->_data->_dataPumps) {
            igRef<igDataPumpInfo> info(igDataPumpInfo::instantiateFromPool(func_00160E30(factory)), igTakeOver);
            factory->_data->setDataPumps(info);
        }
        factory->_data->_dataPumps->addDataPump(pump);
    }
    return true;
}


INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00215EA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00217420);

extern "C" igObjectStringMap* func_00218DC0(igIniShaderFactory* factory, const char* name) {
    return factory->_cachedObjects;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00218DD0);

#ifdef NON_MATCHING
/* Sets the object's reference fields from a list of values: value i's name is looked up in the
   keys, and the field named at the key's index in the field names takes the value when it is an
   instance of the field's class. */
extern "C" void func_002194F0(igObject* owner, igObject* object, igObjectList* values, igStringRefList* names,
                              igStringRefList* keys, igStringRefList* fieldNames) {
    igObject* value;
    for (int i = 0; i < values->_count; i++) {
        value = ((igObject**)values->_data)[i];
        igStringRef name = func_0013D210(names, i);
        int index = func_0013AE30(keys, name, 0);
        if (index != -1) {
            igStringRef fieldName = func_0013D210(fieldNames, index);
            igObjectRefMetaField* field =
                igDynamicCast<igObjectRefMetaField>(func_0015DB50(object->getMeta(), fieldName._string));
            if (field && ig_object_is_of_type(value, field->_metaObject)) {
                func_00163050(field, object, value);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002194F0);
#endif

/* Slot 0x50: returns igShaderProcessor's meta object. */
igMetaObject* igShaderProcessor::getMeta() {
    return _Meta;
}

extern "C" char D_0043A970[];
extern "C" char D_0043A978[];
extern "C" int func_00163A30(igObjectStringMap* map);
extern "C" igObject* func_00163A40(igObjectStringMap* map, int index);
extern "C" const char* func_00163A60(igObjectStringMap* map, int index);
extern "C" void func_0016B000(igStringObj* string, int value, const char* format);
extern "C" void func_0016B010(igStringObj* string, float value, const char* format);
extern "C" void func_0016B050(igStringObj* string, bool value, int flag);
extern "C" void func_0013C940(igDriverDatabase* database, int section, const char* name, const char* value);

/* Writes each int, float and bool object of the map into the database as text, under the
   object's name: ints in section 10, floats in 11, bools in 12. */
extern "C" void func_002196D0(igObject* owner, igDriverDatabase* database, igObjectStringMap* map) {
    igRef<igStringObj> string(igStringObj::instantiateFromPool(func_00160E30(owner)), igTakeOver);
    for (int i = 0; i < func_00163A30(map); i++) {
        igObject* value = func_00163A40(map, i);
        if (!igIntObject::_Meta || !igIntObject::_Meta->isRegistered()) {
            igIntObject::registerClass();
        }
        if (ig_object_is_of_type(value, igIntObject::_Meta)) {
            func_0016B000(string, ((igIntObject*)value)->_value, D_0043A970);
            const char* text = string->_buffer;
            func_0013C940(database, 10, func_00163A60(map, i), text == NULL ? D_003F0408 : text);
        } else {
            if (!igFloatObject::_Meta || !igFloatObject::_Meta->isRegistered()) {
                igFloatObject::registerClass();
            }
            if (ig_object_is_of_type(value, igFloatObject::_Meta)) {
                func_0016B010(string, ((igFloatObject*)value)->_value, D_0043A978);
                const char* text = string->_buffer;
                func_0013C940(database, 11, func_00163A60(map, i), text == NULL ? D_003F0408 : text);
            } else {
                if (!igBoolObject::_Meta || !igBoolObject::_Meta->isRegistered()) {
                    igBoolObject::registerClass();
                }
                if (ig_object_is_of_type(value, igBoolObject::_Meta)) {
                    func_0016B050(string, ((igBoolObject*)value)->_value, 0);
                    const char* text = string->_buffer;
                    func_0013C940(database, 12, func_00163A60(map, i), text == NULL ? D_003F0408 : text);
                }
            }
        }
    }
}

extern "C" igRef<igDriverDatabase> func_0021C130(igIniShaderFactory* object, const char* name);
extern "C" bool func_0013DC60(igDriverDatabase* database, igRegistry* registry, int section, bool overwrite);

/* Makes a driver database from the named file, has the capability manager write its values into
   it, adds the map's int, float and bool objects, then merges it into the registry's section. */
extern "C" void func_00219930(igIniShaderFactory* factory, const char* name, igRegistry* registry, int section, igCapabilityManager* manager, igObjectStringMap* map) {
    igRef<igDriverDatabase> database = func_0021C130(factory, name);
    if (database) {
        manager->vfunc58(database);
        func_002196D0(factory, database, map);
        func_0013DC60(database, registry, section, true);
    }
}

extern "C" int func_001639A0(igObjectStringMap* map, const char* name);
extern "C" void func_00163C10(igObjectStringMap* map, int index);
extern "C" void func_001638B0(igObjectStringMap* map, const char* name, igObject* object);

/* Puts a shader's child list in a string map under the name, replacing an entry of that name. */
extern "C" void func_00219A10(igIniShaderFactory* factory, igObjectStringMap* map, const char* name, igShader2* shader) {
    int index = func_001639A0(map, name);
    if (index != -1) {
        func_00163C10(map, index);
    }
    func_001638B0(map, name, shader->_childList);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00219A80);

/* The first string of a string list, counted. */
extern "C" igStringRef func_0021B260(igStringRefList* list) {
    return ((igStringRef*)list->_data)[0];
}

extern "C" bool func_00219A80(igIniShaderFactory* factory, igSimpleShader* shader, void* arg);

/* Builds the shader from the reloaded implementation with the data and the shader's pool held
   for the call; falls back to igShaderFactory's build when there is no implementation or the
   build fails. */
bool igIniShaderFactory::vfunc54(igSimpleShader* shader, igShaderData* data, void* arg) {
    bool fallback = true;
    if (func_00214D40(this, true)) {
        _data = (igInterpretedShaderData*)data;
        _mp = func_00160E30(shader);
        fallback = !func_00219A80(this, shader, arg);
    }
    if (fallback) {
        igShaderFactory::vfunc54(shader, data, arg);
    }
    _data = NULL;
    _mp = NULL;
    return !fallback;
}

void igIniShaderFactory::vfunc60() {
    func_00163AB0(_fileCache);
}

/* Driver database entries as func_0013DA50 lists them (invented names; alchemy_1169E0 has the
   classes): a section (type 0) holds a list of entries at 0x10, a settings block (type 1) a
   list of name = value pairs at 0x8. */
struct UnkDriverDatabaseEntry {
    int _type;
    void* _vtable;
    igDataList* _settingsValues;
    igStringObj* _name;
    igDataList* _sectionValues;
};

struct UnkDriverDatabaseValue {
    igStringObj* _name;
    igStringObj* _value;
};

extern "C" char D_0043A940[];
extern "C" bool func_0016B220(igStringObj* string, const char* suffix);
extern "C" igRef<igStringObj> func_0021C2F0(igIniShaderFactory* factory, const char* name);

/* Loads every file a ".file" setting names, through the sections of the database's entries. */
extern "C" void func_0021B450(igIniShaderFactory* factory, igDataList* entries) {
    int i;
    int j;
    if (entries) {
        for (i = 0; i < entries->_count; i++) {
            UnkDriverDatabaseEntry* entry = ((UnkDriverDatabaseEntry**)entries->_data)[i];
            switch (entry->_type) {
            case 0:
                func_0021B450(factory, entry->_sectionValues);
                break;
            case 1: {
                igDataList* values = entry->_settingsValues;
                for (j = 0; j < values->_count; j++) {
                    UnkDriverDatabaseValue* pair = ((UnkDriverDatabaseValue**)values->_data)[j];
                    if (func_0016B220(pair->_name, D_0043A940)) {
                        const char* text = pair->_value->_buffer;
                        func_0021C2F0(factory, text == NULL ? D_003F0408 : text);
                    }
                }
                break;
            }
            }
        }
    }
}

extern "C" igStringRef func_002157C0(igIniShaderFactory* factory);
extern "C" igRef<igDriverDatabase> func_0021C130(igIniShaderFactory* object, const char* name);
extern "C" igDataList* func_0013DA50(igDriverDatabase* database);
extern "C" void func_0013DB20(igDriverDatabase* database, igDataList* entries);
extern "C" igObject* func_00167080(igRegistry* registry, int index);
extern "C" int func_001670A0(igRegistry* registry);

/* With file caching on: loads the interface, then every ".file" the driver database and the
   implementation registry name. */
void igIniShaderFactory::vfunc64() {
    if (_fileCachingMode) {
        func_00214D40(this, false);
        func_00214EE0(this, false);
        igStringRef name = func_002157C0(this);
        if (name._string) {
            igRef<igDriverDatabase> database(NULL);
            database = func_0021C130(this, name._string);
            if (database) {
                igDataList* entries = func_0013DA50(database);
                func_0021B450(this, entries);
                func_0013DB20(database, entries);
            }
        }
        for (int i = 0; i < func_001670A0(_implementation); i++) {
            igRegistryValue* value = (igRegistryValue*)func_00167080(_implementation, i);
            if (value && value->_valueName && value->_value && func_0016B220(value->_valueName, D_0043A940)) {
                const char* text = value->_value->_buffer;
                func_0021C2F0(this, text == NULL ? D_003F0408 : text);
            }
        }
    }
}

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

extern "C" igInfo* func_001691F0(igResource* resource, const char* name, const char* typeName, int index);
extern "C" igObject* func_00163950(igObjectStringMap* map, const char* name);
extern "C" bool func_00165840(igRegistry* registry, const char* fileName, const char* path);
extern "C" bool func_00165CD0(igRegistry* registry, igRegistry* source, bool overwrite);
extern "C" void func_001638B0(igObjectStringMap* map, const char* name, igObject* object);
extern "C" igRef<igStringObj> ig_resolve_opened_file_name(const char* name);
extern "C" char D_00437EE8[];

/* The registry loaded from the file name, through the factory's file cache (the global cache
   being the cache of the igShaderInfo factory with the same implementation name); a global or
   persistent cache hands out a copy (lane alch399). */
extern "C" igRef<igRegistry> func_0021B890(igIniShaderFactory* factory, const char* name) {
    igRef<igRegistry> registry(NULL);
    igRef<igRegistry> loaded(NULL);
    igRef<igObjectStringMap> cache(NULL);
    if (!name) {
        return NULL;
    }
    if (factory->_fileCachingMode != igShaderFactory::NO_CACHING) {
        if (factory->_fileCachingMode == igShaderFactory::GLOBAL_CACHE) {
            igShaderInfo* info = (igShaderInfo*)func_001691F0(D_00470910, D_0042B208, D_00437EE8, 0);
            if (!info || !ig_object_is_of_type(info, igShaderInfo::_Meta)) {
                return registry;
            }
            igIniShaderFactory* shared = (igIniShaderFactory*)func_00161F90(info->_factoryList, igIniShaderFactory_k_implementationName, name);
            if (shared) {
                cache = shared->_fileCache;
            } else {
                cache = factory->_fileCache;
            }
        } else {
            cache = factory->_fileCache;
        }
        igRef<igRegistry> cached((igRegistry*)func_00163950(cache, name));
        if (cached && ig_object_is_of_type(cached, igRegistry::_Meta)) {
            loaded = cached;
        }
    }
    if (!loaded) {
        igRef<igStringObj> path = ig_resolve_opened_file_name(name);
        if (!path) {
            return NULL;
        }
        loaded.instantiate(func_00160E30(factory));
        if (!func_00165840(loaded, path->getString(), D_0043A8C0)) {
            return NULL;
        }
        if (factory->_fileCachingMode != igShaderFactory::NO_CACHING) {
            func_001638B0(cache, name, loaded);
        }
    }
    if (factory->_fileCachingMode == igShaderFactory::NO_CACHING) {
        registry = loaded;
    } else {
        registry.instantiate(func_00160E30(factory));
        func_00165CD0(registry, loaded, true);
    }
    return registry;
}

extern "C" igRef<igStringObj> func_0021C2F0(igIniShaderFactory* factory, const char* name);

/* Makes a driver database from the named file's text: a copy of the ark core's database that
   then reads the text; NULL when there is no text or it fails to parse. */
extern "C" igRef<igDriverDatabase> func_0021C130(igIniShaderFactory* object, const char* name) {
    igRef<igDriverDatabase> database(NULL);
    igRef<igStringObj> text = func_0021C2F0(object, name);
    if (text) {
        database.instantiate(func_00160E30(object));
        func_001604D0(database, D_00470908->_driverDatabase);
        if (!func_0013D9E0(database, text->getString(), name)) {
            database = NULL;
        }
    }
    return database;
}

#include "alchemy/igFile.h"
extern "C" void func_0016ACE0(igStringObj* string, const char* value);
extern "C" char D_0043AA08[]; /* "rb" */

/* The text of the named file, through the factory's file cache (the global cache being the
   cache of the igShaderInfo factory with the same implementation name), as func_0021B890 does
   for registries; NULL when there is no name, no file or the open fails. */
extern "C" igRef<igStringObj> func_0021C2F0(igIniShaderFactory* factory, const char* name) {
    igRef<igStringObj> text(NULL);
    igRef<igObjectStringMap> cache(NULL);
    if (!name) {
        return NULL;
    }
    if (factory->_fileCachingMode != igShaderFactory::NO_CACHING) {
        if (factory->_fileCachingMode == igShaderFactory::GLOBAL_CACHE) {
            igShaderInfo* info = (igShaderInfo*)func_001691F0(D_00470910, D_0042B208, D_00437EE8, 0);
            if (!info || !ig_object_is_of_type(info, igShaderInfo::_Meta)) {
                return NULL;
            }
            igIniShaderFactory* shared = (igIniShaderFactory*)func_00161F90(info->_factoryList, igIniShaderFactory_k_implementationName, name);
            if (shared) {
                cache = shared->_fileCache;
            } else {
                cache = factory->_fileCache;
            }
        } else {
            cache = factory->_fileCache;
        }
        igObject* cached = func_00163950(cache, name);
        if (cached && ig_object_is_of_type(cached, igStringObj::_Meta)) {
            text = (igStringObj*)cached;
        }
    }
    if (!text) {
        igRef<igStringObj> path = ig_resolve_opened_file_name(name);
        if (!path) {
            return NULL;
        }
        text.instantiate(func_00160E30(factory));
        igRef<igFile> file(igFile::instantiateFromPool(func_00160E30(factory)), igTakeOver);
        if (!file->vfunc5C(path->getString(), D_0043AA08)) {
            return NULL;
        }
        file->vfunc90(0, 2);
        int size = file->vfunc94();
        file->vfunc90(0, 0);
        char* buffer = (char*)func_00160BA0(factory, size + 1);
        file->vfunc64(buffer, size, 1);
        file->vfunc60();
        buffer[size] = 0;
        func_0016ACE0(text, buffer);
        func_00160D80(factory, buffer);
        if (factory->_fileCachingMode != igShaderFactory::NO_CACHING) {
            func_001638B0(cache, name, text);
        }
    }
    return text;
}

/* (rename30) The object at D_00473D98 (read only by ig_resolve_opened_file_name): slot 0x54 resolves a file
   name to the path to open. */
class UnkPathResolver : public igObject {
public:
    virtual igRef<igStringObj> vfunc54(const char* name);
};
igRef<UnkPathResolver> D_00473D98(NULL);
#ifdef NON_MATCHING
#include "alchemy/igFile.h"
extern "C" char D_0043AA10[];
extern "C" void func_0016ACE0(igStringObj* string, const char* value);
/* The opened name of a file: the resolver's path for name, opened with "r"; NULL when there is
   no resolver or the open fails. Draft (tagref2): igNewRef and the tagged instantiate give the
   target's frame; only the two tag bytes are swapped (row). */
extern "C" igRef<igStringObj> ig_resolve_opened_file_name(const char* name) {
    UnkPathResolver* resolver = D_00473D98;
    if (!resolver) {
        return NULL;
    }
    igNewRef<igFile> file(NULL);
    igRef<igStringObj> result(NULL);
    igFile* opened = file->vfunc5C(resolver->vfunc54(name)->getString(), D_0043AA10);
    if (opened) {
        result.instantiate(NULL, igTakeReference());
        func_0016ACE0(result, file->_fileName._string);
        file->vfunc60();
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", ig_resolve_opened_file_name);
#endif

void igInterpretedShader::vfunc74() {
    igMemoryPool* pool = func_00160E30(this);
    if (_processor) {
        igRef<igShaderProcessor>::release(_processor);
    }
    _processor._ptr = igInterpretedShaderProcessor::instantiateFromPool(pool);
    igShader2::vfunc74();
    igBitMask* mask = _passMask;
    mask->_bitCount = 0;
    mask->setCount(0, sizeof(unsigned int));
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc58__28igInterpretedShaderProcessorFP14igSimpleShaderPv);

struct UnkSelectNode {
    unsigned char _unknown00[0x74];
    igObjectList* _list; /* 0x74 */
};

/* Returns element index of the list at 0x74; func_002098A0 (callback of meta D_00473010) calls it on each child with index 0. */
extern "C" igObject* func_0021CE00(UnkSelectNode* node, int index) {
    return ((igObject**)node->_list->_data)[index];
}

void func_0021CE20(igMetaObject* meta) {
    func_0021CF50(D_00473DA0, meta);
}

void igIntersectTraversal::vfunc20(int arg) {
    igTraversal::vfunc20(arg);
    if (!arg) {
        _travProcs = D_00473DA0;
    }
}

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

extern "C" void func_0021CF50(igTraversalFunctionList* list, igMetaObject* meta) {
    func_0022E840(list, meta);
    if (!igNode::_Meta || !igNode::_Meta->isRegistered()) {
        igNode::registerClass();
    }
    if (func_0015DE80(meta, igNode::_Meta)) {
        if (!igGeometry::_Meta || !igGeometry::_Meta->isRegistered()) {
            igGeometry::registerClass();
        }
        if (func_0015DE80(meta, igGeometry::_Meta)) {
            func_0022EC60(list, meta, func_0021E480);
            return;
        }
        if (!igTransform::_Meta || !igTransform::_Meta->isRegistered()) {
            igTransform::registerClass();
        }
        if (func_0015DE80(meta, igTransform::_Meta)) {
            func_0022EC60(list, meta, func_0021E2B0);
            return;
        }
        if (!igGroup::_Meta || !igGroup::_Meta->isRegistered()) {
            igGroup::registerClass();
        }
        if (func_0015DE80(meta, igGroup::_Meta)) {
            func_0022EC60(list, meta, func_0021E1A0);
        } else {
            func_0022EC60(list, meta, func_0021E190);
        }
    }
}

void igIntersectTraversal::vfunc30(bool reset) {
    igTraversal::vfunc30(reset);
    _volumes = func_001D8EC0(func_00160E30(this));
    func_0021D1D0(this);
}

#ifdef NON_MATCHING
/* alch206: registers only, the matrix stack and the pushed index swap s1/s2; see hard-functions.md. */
extern "C" void func_0021D1D0(igIntersectTraversal* traversal) {
    traversal->_matStack->_count = 0;
    traversal->_matStack->push(&D_00437160);
    igNodeList* list = traversal->_nodeStack;
    int count = list->_count;
    for (int i = 0; i < count; i++) {
        igObject* node = ((igObject**)list->_data)[i];
        if (node) {
            igObjectRef::release(node);
        }
    }
    int n = list->_count;
    for (int j = 0; j < n; j++) {
        ((igObject**)list->_data)[j] = NULL;
    }
    list->_count = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021D1D0);
#endif

void igIntersectTraversal::vfunc54(igNode* node) {
    igTraversal::vfunc54(node);
}

void igIntersectTraversal::vfunc58(igNode* node) {
    igTraversal::vfunc58(node);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021D310);

#ifdef NON_MATCHING
class igRay;
extern "C" float func_001D5100(igRay* ray, igVec3f* v0, igVec3f* v1, igVec3f* v2, igVec3f* hit, igVec3f* normal, int cull);
extern "C" igRef<igIndexArray> ig_geometry_attr_get_index_array(igGeometryAttr* attr);
extern igMetaObject* D_0046EFE8;

/* igIntersectTraversal's ray test of one geometry attr (an igGeometryAttr1_5 through its vertex
   lock, or a D_0046EFE8 attr through its igVec3fList positions): triangles (3) or strips (4),
   through the index array when there is one; the first triangle past (*first, *count) that
   func_001D5100 hits stops the search and is returned in *first (prim) and *count (index).
   The second branch asks the (NULL) igGeometryAttr1_5 for its lengths, as the original does. */
extern "C" bool func_0021D7D0(igIntersectTraversal* traversal, igObject* attr, igRay* ray, igVec3f* point,
                              igVec3f* normal, int* first, int* count, void* cull, bool keep) {
    igGeometryAttr1_5* geom = igDynamicCast<igGeometryAttr1_5>(attr);
    UnkGeometryAttr2* attr2;
    if (geom) {
        attr2 = NULL;
    } else if (attr && ig_object_is_of_type(attr, D_0046EFE8)) {
        attr2 = (UnkGeometryAttr2*)attr;
    } else {
        attr2 = NULL;
    }
    unsigned short* indices = NULL;
    bool hit = false;
    igRef<igIndexArray> indexArray(NULL);
    igRef<igPrimLengthArray> lengths(NULL);
    igVertexArrayLock lock;
    unsigned int numPrims;
    unsigned int offset;
    IG_GFX_DRAW primType;
    unsigned char* data;
    int stride;
    func_001A6FF0(&lock);
    if (geom) {
        unsigned int format = *geom->_vertexArray->vfunc5C();
        if ((unsigned char)((format & 0xF00) >> 8) || (unsigned char)((format & 0xF0) >> 4)) {
            return false;
        }
        offset = geom->_offset;
        numPrims = geom->_numPrims;
        primType = geom->_primType;
        lock._component = 0;
        lock._access = 0;
        lock._first = 0;
        lock._count = 0;
        geom->_vertexArray->vfunc64(&lock, 0);
        data = lock._data;
        stride = lock._stride;
        if (geom->_indexArray) {
            indices = geom->_indexArray->vfunc5C(0, 0, -1);
            indexArray = geom->_indexArray;
        }
        lengths = geom->vfuncA4();
    } else if (attr2) {
        igRef<igVertexArray2> array = func_00202E40(attr2);
        if (func_001A8930(array, 6, 0) || func_001A8930(array, 5, 0)) {
            return false;
        }
        offset = attr2->_offset;
        numPrims = attr2->_numPrims;
        primType = attr2->_primType;
        attr2->_vertexArray->vfunc5C(0);
        igVec3fList* list = igDynamicCast<igVec3fList>(((igVertexData*)func_001A8930(array, 1, 0))->_data);
        data = (unsigned char*)list->_data;
        stride = sizeof(igVec3f);
        if (ig_geometry_attr_get_index_array((igGeometryAttr*)attr2)) {
            indices = ig_geometry_attr_get_index_array((igGeometryAttr*)attr2)->vfunc5C(0, 0, -1);
            indexArray = ig_geometry_attr_get_index_array((igGeometryAttr*)attr2);
        }
        lengths = geom->vfuncA4();
    } else {
        return false;
    }
    if (!keep || *first == -1 || *count == -1) {
        *first = -1;
        *count = -1;
    }
    int step = 0;
    bool valid = true;
    switch (primType) {
    case IG_GFX_DRAW_TRIANGLES:
        step = 3;
        break;
    case IG_GFX_DRAW_TRIANGLE_STRIP:
        step = 1;
        break;
    case IG_GFX_DRAW_POINTS:
    case IG_GFX_DRAW_LINES:
    case IG_GFX_DRAW_LINE_STRIP:
    case IG_GFX_DRAW_TRIANGLE_FAN:
    default:
        valid = false;
        break;
    }
    if (valid) {
        unsigned int i;
        int k;
        for (i = 0, k = 0; i < numPrims; i++) {
            int left = lengths ? (int)lengths->vfunc64(i) - 2 : 0;
            do {
                int a = offset + (indices ? indices[k] : k);
                int b = offset + (indices ? indices[k + 1] : k + 1);
                int c = offset + (indices ? indices[k + 2] : k + 2);
                if (func_001D5100(ray, (igVec3f*)(data + a * stride), (igVec3f*)(data + b * stride),
                                  (igVec3f*)(data + c * stride), point, normal, (int)cull) >= 0.0f &&
                    (*first < (int)i || (i == *first && *count < k))) {
                    *first = i;
                    hit = true;
                    *count = k;
                    break;
                }
                left -= step;
                k += step;
            } while (left > 0);
            if (hit) {
                break;
            }
            if (lengths) {
                k += 2;
            }
        }
    }
    if (geom) {
        geom->_vertexArray->vfunc68(&lock, 1);
    }
    if (indices) {
        indexArray->vfunc64(indices, 1, 0, -1);
    }
    return hit;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021D7D0);
#endif

/* igGeometryAttr's index array as a counted reference. */
extern "C" igRef<igIndexArray> ig_geometry_attr_get_index_array(igGeometryAttr* attr) {
    return attr->_indexArray;
}

extern "C" int func_0021E190(igTraversal* traversal, igNode* node) {
    return 0;
}

extern "C" int func_0021D310(igIntersectTraversal* traversal, igNode* node);
/* igIntersectTraversal's group callback: a group with children goes on the node stack, is
   tested (func_0021D310) and, when that returns 0, has its children traversed; returns 2 on 2. */
extern "C" int func_0021E1A0(igTraversal* t, igNode* node) {
    igIntersectTraversal* traversal = (igIntersectTraversal*)t;
    igGroup* group = (igGroup*)node;
    int count;
    if (group->_childList) {
        count = group->_childList->_count;
    } else {
        count = 0;
    }
    if (!count) {
        return 0;
    }
    func_00161B00(traversal->_nodeStack, group);
    int result = func_0021D310(traversal, group);
    if (!result) {
        result = func_0022ED40(traversal, group);
    }
    igNodeList* list = traversal->_nodeStack;
    list->removeAt(list->_count - 1);
    if (result == 2) {
        return 2;
    }
    return 0;
}

/* igIntersectTraversal's transform callback: the node-select procedure first (1 skips the
   node, 2 traverses a non-igNode's children only); then the transform is updated to the
   traversal time, goes on the node stack, is tested and, when that returns 0, has its
   children traversed under its matrix. */
extern "C" int func_0021E2B0(igTraversal* t, igNode* node) {
    igIntersectTraversal* traversal = (igIntersectTraversal*)t;
    igTransform* transform = (igTransform*)node;
    if (traversal->_nodeSelectProcEnabled) {
        int select = ((igTraversalFunction)traversal->_nodeSelectProc)(traversal, transform);
        if (select == 1) {
            return 0;
        }
        if (select == 2 && !transform->hasMeta(igNode::_Meta)) {
            if (func_0022ED40(traversal, transform) == 2) {
                return 2;
            }
            return 0;
        }
    }
    transform->vfunc94(traversal->vfunc60());
    func_00161B00(traversal->_nodeStack, transform);
    int result = func_0021D310(traversal, transform);
    if (!result) {
        traversal->_matStack->pushPreMultiply(&transform->_m);
        result = func_0022ED40(traversal, transform);
        traversal->_matStack->pop();
    }
    igNodeList* list = traversal->_nodeStack;
    list->removeAt(list->_count - 1);
    if (result == 2) {
        return 2;
    }
    return 0;
}

/* Slot 0x50: returns igTransform's meta object. */
igMetaObject* igTransform::getMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
extern igMetaObject* D_0046EFE8;
/* igIntersectTraversal's geometry callback: the node-select procedure first (1 skips the node,
   2 traverses a non-igNode's children only); a geometry with no bound gets an igAABox over its
   igGeometryAttr and D_0046EFE8 attrs (attrs with blend weights or indices left out); a bounded
   geometry goes on the node stack and is tested (func_0021D310); returns 2 on 2. */
extern "C" int func_0021E480(igTraversal* t, igNode* node) {
    unsigned int i;
    igIntersectTraversal* traversal = (igIntersectTraversal*)t;
    igGeometry* geometry = (igGeometry*)node;
    if (traversal->_nodeSelectProcEnabled) {
        int select = ((igTraversalFunction)traversal->_nodeSelectProc)(traversal, geometry);
        if (select == 1) {
            return 0;
        }
        if (select == 2 && !geometry->hasMeta(igNode::_Meta)) {
            if (func_0022ED40(traversal, geometry) == 2) {
                return 2;
            }
            return 0;
        }
    }
    igVolume* bound = geometry->_bound;
    if (!bound) {
        float minZ, minY, minX;
        float maxZ, maxY, maxX;
        bool found = false;
        minX = minY = minZ = 1e20f;
        maxX = maxY = maxZ = -1e20f;
        unsigned int count = geometry->_attributes->_count;
        for (i = 0; i < count; i++) {
            igObject* attr = geometry->_attributes->get(i);
            igVec3f amin;
            igVec3f amax;
            if (ig_object_is_of_type(attr, igGeometryAttr::_Meta)) {
                unsigned int format = *((igGeometryAttr*)attr)->_vertexArray->vfunc5C();
                if (!(unsigned char)((format & 0xF00) >> 8) && !(unsigned char)((format & 0xF0) >> 4)) {
                    found = true;
                    func_00202AD0((igGeometryAttr*)attr, &amin, &amax);
                    if (amin.x < minX) {
                        minX = amin.x;
                    }
                    if (amax.x > maxX) {
                        maxX = amax.x;
                    }
                    if (amin.y < minY) {
                        minY = amin.y;
                    }
                    if (amax.y > maxY) {
                        maxY = amax.y;
                    }
                    if (amin.z < minZ) {
                        minZ = amin.z;
                    }
                    if (amax.z > maxZ) {
                        maxZ = amax.z;
                    }
                }
            } else if (ig_object_is_of_type(attr, D_0046EFE8)) {
                if (func_001A8930(func_00202E40((UnkGeometryAttr2*)attr), 5, 0)) {
                    found = true;
                    func_00202C60((UnkGeometryAttr2*)attr, &amin, &amax);
                    if (amin.x < minX) {
                        minX = amin.x;
                    }
                    if (amax.x > maxX) {
                        maxX = amax.x;
                    }
                    if (amin.y < minY) {
                        minY = amin.y;
                    }
                    if (amax.y > maxY) {
                        maxY = amax.y;
                    }
                    if (amin.z < minZ) {
                        minZ = amin.z;
                    }
                    if (amax.z > maxZ) {
                        maxZ = amax.z;
                    }
                }
            }
        }
        if (found) {
            igRef<igAABox> box(igAABox::instantiateFromPool(NULL), igTakeReference());
            box->_min.set(minX, minY, minZ);
            box->_max.set(maxX, maxY, maxZ);
            geometry->_bound = box;
            bound = box;
        }
    }
    int result = 0;
    if (bound) {
        func_00161B00(traversal->_nodeStack, geometry);
        result = func_0021D310(traversal, geometry);
        igNodeList* list = traversal->_nodeStack;
        list->removeAt(list->_count - 1);
    }
    if (result == 2) {
        return 2;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021E480);
#endif

/* Slot 0x50: returns igGeometry's meta object. */
igMetaObject* igGeometry::getMeta() {
    return _Meta;
}

extern igMetaField* igMatrixObject_k_m;

/* Updates the transform at time, composes its matrix with the parent's into its world matrix
   (copied to its matrix object), then walks its children: a child of the same class
   recursively, any other child under a model-view matrix attr holding the composed matrix. */
extern "C" void func_0021E930(UnkWorldTransform* node, igCommonTraversal* traversal, igMatrix44f* matrix, long time) {
    node->vfunc94(time);
    igMatrix44f m;
    func_001D9B90(&m, &node->_m, matrix);
    func_001D9B90((igMatrix44f*)((char*)node->_matrixObject + igMatrixObject_k_m->_offset), &node->_world, &m);
    int count;
    if (node->_childList) {
        count = node->_childList->_count;
    } else {
        count = 0;
    }
    for (int i = 0; i < count; i++) {
        igModelViewMatrixAttrPool* pool;
        igModelViewMatrixAttr* attr;
        igNode* child = ((igNode**)node->_childList->_data)[i];
        if (D_00473000 == child->getMeta()) {
            func_0021E930((UnkWorldTransform*)child, traversal, &m, time);
        } else {
            pool = traversal->_matrixPool;
            if (pool->_freeIndex >= pool->_count) {
                func_0022AF20(pool, (igObject* (*)(igMemoryPool*))igModelViewMatrixAttr::instantiateFromPool);
            }
            attr = ((igModelViewMatrixAttr**)pool->_data)[pool->_freeIndex++];
            attr->setM(m);
            igAttrStackManager* stack = traversal->_attrStack;
            func_00201A90(stack, attr);
            func_0022EA60(traversal, child);
            func_00201B60(stack, attr);
        }
    }
}

/* Returns the default flag bits of a new light set: 1. */
int igLightSet::vfunc70() {
    return 1;
}

/* After igNode's set-up hook, a new light set (arg 0) turns on flag bit 1. */
void igLightSet::vfunc20(int arg) {
    igNode::vfunc20(arg);
    if (!arg) {
        vfunc68(1, true);
    }
}

/* Frees what each light of the set keeps in the visual context (light slot 0x68 gives the light
   id back). */
void igLightSet::vfunc74() {
    unsigned int count = _lights->_count;
    unsigned int i;
    for (i = 0; i < count; i++) {
        ((igLightAttr**)_lights->_data)[i]->vfunc68();
    }
}

/* Moves every light of the set by the matrix: the position as a point and the direction as a
   vector, through the light attribute's meta-field offsets. */
void igLightSet::vfunc64(const igMatrix44f* m) {
    unsigned int count = _lights->getCount();
    for (unsigned int i = 0; i < count; i++) {
        igLightAttr* light = ((igLightAttr**)_lights->_data)[i];
        igVec3f position;
        func_001DC690(&position, (igVec3f*)((char*)light + igLightAttr_k_position->_offset), m);
        light->setPosition(position);
        igVec3f direction;
        func_001DC620(&direction, (igVec3f*)((char*)light + igLightAttr_k_direction->_offset), m);
        light->setDirection(direction);
    }
}

void igLightStateSet::vfunc20(int arg) {
    igGroup::vfunc20(arg);
}

void igLightStateSet::vfunc74() {
    unsigned int count = _lightEnables->_count;
    unsigned int i;
    for (i = 0; i < count; i++) {
        ((igLightStateAttr**)_lightEnables->_data)[i]->vfunc68();
    }
}

#ifdef NON_MATCHING
/* The child for a squared distance: when it leaves the current band, the range index walks
   down or up to the band holding it, the child and band are updated, and the band is widened
   by the hysteresis distance of each level (in linear distance, so (sqrt(r) -+ h)^2). */
extern "C" igNode* func_0021ED20(UnkLodGroup* lod, float distance) {
    int lo;
    int hi;
    int count;
    float* ranges;
    int childCount;
    if (!(distance < lod->_min) && distance < lod->_max) {
        return lod->_current;
    }
    count = lod->_ranges->_count;
    childCount = lod->getChildCount();
    ranges = (float*)lod->_ranges->_data;
    if (distance < lod->_min) {
        for (lo = lod->_index; lo >= 0 && distance < ranges[lo]; lo--) {
        }
        hi = lo + 1;
    } else {
        for (hi = lod->_index + 2; hi < count && !(distance < ranges[hi]); hi++) {
        }
        lo = hi - 1;
    }
    lod->_index = lo;
    if (lo >= 0) {
        lod->_min = ranges[lo];
        if (lo < childCount) {
            lod->_current = ((igNode**)lod->_childList->_data)[lo];
        } else {
            lod->_current = NULL;
        }
    } else {
        lod->_min = 0.0f;
        lod->_current = NULL;
    }
    if (hi < count) {
        lod->_max = ranges[hi];
    } else {
        lod->_max = 3.402823466e+38f;
    }
    if (lod->_hysteresis) {
        int n = lod->_hysteresis->_count;
        if (lo < n && lo >= 0) {
            float h = ((float*)lod->_hysteresis->_data)[lo];
            lod->_min += h * h - 2.0f * h * sqrtf(lod->_min);
        }
        if (hi < n) {
            float h = ((float*)lod->_hysteresis->_data)[hi];
            lod->_max += h * h + 2.0f * h * sqrtf(lod->_max);
        }
    }
    return lod->_current;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021ED20);
#endif

bool igMorphBase::vfunc54(IG_GFX_DRAW primType, unsigned int numPrims, unsigned int offset) {
    _primType = primType;
    _numPrims = numPrims;
    _offset = offset;
    if (_primType == 4 || _primType == 5 || _primType == 2) {
        if (_stripLengths == NULL) {
            _stripLengths = igRef<igPrimLengthArray>(igPrimLengthArray::instantiateFromPool(func_00160E30(this)), igTakeOver);
        }
        _stripLengths->vfunc54(numPrims, 0x20, 0);
    }
    return true;
}

extern float D_003F6888; /* hand: alch370, a new coefficient's initial value */
extern float D_003F6890; /* hand: alch370, a new old-coefficient's initial value */
extern unsigned char D_0046E7A8; /* hand: alch370, a new coefficient source's initial value */
/* hand: alch370. Creates the morph instance's coefficient lists on first use (one entry per
   base coefficient, set to their initial values), then tells whether any of the first count
   coefficients differs from its old value. */
extern "C" bool func_0021F110(igMorphInstance* instance, int count) {
    bool changed = false;
    if (!instance->_coef) {
        int n = instance->_base->_coefCount;
        instance->_coef = igRef<igFloatList>(igFloatList::instantiateFromPool(func_00160E30(instance)), igTakeOver);
        instance->_oldCoef = igRef<igFloatList>(igFloatList::instantiateFromPool(func_00160E30(instance)), igTakeOver);
        instance->_coefSource =
            igRef<igUnsignedCharList>(igUnsignedCharList::instantiateFromPool(func_00160E30(instance)), igTakeOver);
        instance->_coef->setCount(n, 4);
        instance->_oldCoef->setCount(n, 4);
        instance->_coefSource->setCount(n, 1);
        for (int i = 0; i < n; i++) {
            instance->_coef->set(i, D_003F6888);
            instance->_oldCoef->set(i, D_003F6890);
            instance->_coefSource->set(i, D_0046E7A8);
        }
    }
    for (int i = 0; i < count; i++) {
        if (instance->_oldCoef->get(i) != instance->_coef->get(i)) {
            changed = true;
            break;
        }
    }
    return changed;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021F4D0);


extern "C" void func_0021FD90(igMorphInstance* instance, long time) {
    if (instance->_morphSeq) {
        func_00220ED0(instance->_morphSeq, instance, time);
    }
    if (instance->_morphVa) {
        func_0021F4D0(instance);
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0021FDE0);

unsigned int igMorphBase::vfunc5C(unsigned int index) {
    return _stripLengths->vfunc64(index);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc64__15igMorphInstanceFPC11igMatrix44f);

void igMorphInstance::vfunc40() {
    igGeometry::vfunc40();
    func_00213D90(this, 4, 1);
}

/* View of the node class whose meta is D_00472EF8 (no field metadata; its traversal callback is
   func_002087A0). Invented name (alch252). */
struct UnkMorphNode {
    unsigned char _unknown00[0x2C];
    igFloatList* _coef; /* 0x2C */
    igIntList* _active; /* 0x30: indices of the coefficients that are not zero (alch318) */
    igMorphSequence* _morphSeq; /* 0x34 */
    struct UnkMorphTargetSet* _targetSet; /* 0x38 (alch318) */
};

/* Views for func_002209F0 (alch318): the object at UnkMorphNode 0x38 keeps a list of targets at
   0x10; each target takes the active coefficient count (slot 0x58), then each active
   coefficient's weight (slot 0x60) and index (slot 0x68). Invented names. */
struct UnkMorphTargetSet {
    unsigned char _unknown00[0x10];
    igObjectList* _targets; /* 0x10 */
};
class UnkMorphTarget : public igObject {
public:
    virtual void vfunc54(); /* 0x54 placeholder */
    virtual void vfunc58(unsigned int count); /* 0x58 */
    virtual void vfunc5C(); /* 0x5C placeholder */
    virtual void vfunc60(unsigned int index, float weight); /* 0x60 */
    virtual void vfunc64(); /* 0x64 placeholder */
    virtual void vfunc68(unsigned int index, int coef); /* 0x68 */
};

/* Rebuilds the list of the coefficients that are not (nearly) zero, then hands each target
   of the node's set the active count and each active coefficient with its index. */
extern "C" void func_002209F0(UnkMorphNode* node) {
    node->_active->_count = 0;
    unsigned int count = node->_coef->_count;
    for (unsigned int i = 0; i < count; i++) {
        if (igFabs(((float*)node->_coef->_data)[i]) > 5e-7f) {
            int index = node->_active->getCount();
            igIntList* list = node->_active;
            if (index < list->getCapacity()) {
                list->_count++;
            } else {
                func_0013A480(list, index + 1, sizeof(int));
            }
            ((int*)list->_data)[index] = i;
        }
    }
    igObjectList* targets = node->_targetSet->_targets;
    unsigned int active = node->_active->_count;
    for (int j = 0; j < targets->_count; j++) {
        UnkMorphTarget* target = ((UnkMorphTarget**)targets->_data)[j];
        target->vfunc58(active);
        for (unsigned int k = 0; k < active; k++) {
            int coef = ((int*)node->_active->_data)[k];
            target->vfunc60(k, ((float*)node->_coef->_data)[coef]);
            target->vfunc68(k, coef);
        }
    }
}

extern "C" void func_002209F0(UnkMorphNode* node);

extern "C" void func_00220BB0(UnkMorphNode* node, long time) {
    if (node->_morphSeq) {
        func_00220EE0(node->_morphSeq, node->_coef, time);
    }
    func_002209F0(node);
}

/* Holds every channel of the sequence at one end: with last zero each channel's first value
   (channels with no values are left alone), otherwise each channel's last value. */
extern "C" void func_00220BF0(igMorphSequence* sequence, igFloatList* coef, int last) {
    int i;
    if (!last) {
        for (i = 0; i < sequence->_coefCount; i++) {
            igFloatList* data = ((igMorphSequenceData**)sequence->_coefList->_data)[i]->_dataList;
            if (data->_count > 0) {
                coef->set(i, ((float*)data->_data)[0]);
            }
        }
    } else {
        for (i = 0; i < sequence->_coefCount; i++) {
            igFloatList* data = ((igMorphSequenceData**)sequence->_coefList->_data)[i]->_dataList;
            coef->set(i, ((float*)data->_data)[data->_count - 1]);
        }
    }
}

/* Finds the key frames around time in a sorted time list: *hi is the first key at or after
   time, *lo the one before it, *t the fraction of the way from *lo to *hi. Past the last key a
   looping sequence interpolates from the last key towards the animation's end (back to key 0);
   otherwise it holds the last key. */
extern "C" void func_00220CF0(igMorphSequence* sequence, int* lo, int* hi, float* t, igUnsignedIntList* times,
                              int count, unsigned int time) {
    if (count <= 0) {
        *lo = 0;
        *hi = 0;
        *t = 0.0f;
        return;
    }
    *hi = 0;
    while (*hi < count && time > ((unsigned int*)times->_data)[*hi]) {
        (*hi)++;
    }
    if (*hi >= count) {
        if (sequence->_playMode == igMorphSequence::LOOP) {
            *lo = count - 1;
            *hi = 0;
            *t = (float)(time - ((unsigned int*)times->_data)[*lo]) /
                 (float)(sequence->_animationDuration - ((unsigned int*)times->_data)[*lo]);
        } else {
            *hi = count - 1;
            *lo = count - 1;
            *t = 0.0f;
        }
    } else if (*hi == 0) {
        *lo = *hi;
        *t = 0.0f;
    } else {
        *lo = *hi - 1;
        *t = (float)(time - ((unsigned int*)times->_data)[*lo]) /
             (float)(((unsigned int*)times->_data)[*hi] - ((unsigned int*)times->_data)[*lo]);
    }
}

extern "C" void func_00220ED0(igMorphSequence* sequence, igMorphInstance* instance, long time) {
    func_00220EE0(sequence, instance->_coef, time);
}

#ifdef NON_MATCHING
extern "C" void func_00220BF0(igMorphSequence* sequence, igFloatList* coef, int last);
/* Evaluates the sequence at time into coef: the time past _keyFrameTimeOffset (in units of
   2^18) is clamped, bounced or wrapped by the play mode, the key pair found in the sequence's
   time list (or each channel's own), and each channel's value taken at the lower key, lerped,
   or evaluated as a cubic Bezier through the two control values in its interpolation list. */
extern "C" void func_00220EE0(igMorphSequence* sequence, igFloatList* coef, long time) {
    long delta = time - sequence->_keyFrameTimeOffset;
    if (delta <= 0) {
        func_00220BF0(sequence, coef, 0);
        return;
    }
    unsigned int t = (int)(delta >> 18);
    if (sequence->_playMode == igMorphSequence::CLAMP && t > sequence->_animationDuration) {
        func_00220BF0(sequence, coef, 1);
        return;
    }
    if (sequence->_playMode == igMorphSequence::BOUNCEONCE && !(t < sequence->_animationDuration * 2)) {
        func_00220BF0(sequence, coef, 0);
        return;
    }
    if (sequence->_playMode == igMorphSequence::BOUNCE || sequence->_playMode == igMorphSequence::BOUNCEONCE) {
        unsigned int duration = sequence->_animationDuration;
        unsigned int period = duration * 2;
        t = t % period;
        if (t > duration) {
            t = period - t;
        }
    } else {
        t = t % sequence->_animationDuration;
    }
    int lo;
    int hi;
    float frac;
    func_00220CF0(sequence, &lo, &hi, &frac, sequence->_timeList, sequence->_keyCount, t);
    for (int i = 0; i < sequence->_coefCount; i++) {
        igMorphSequenceData* data = ((igMorphSequenceData**)sequence->_coefList->_data)[i];
        if (data->_dataList->_count > 0) {
            int lo2;
            int hi2;
            float frac2;
            if (data->_keyCount > 0) {
                func_00220CF0(sequence, &lo2, &hi2, &frac2, data->_timeList, data->_keyCount, t);
            } else {
                lo2 = lo;
                frac2 = frac;
                hi2 = hi;
            }
            float value;
            if (sequence->_interpolationMethod == igMorphSequence::BEZIER) {
                float c1 = data->_interpList->get(2 * lo2 + 1);
                float c0 = data->_interpList->get(2 * lo2);
                float p1 = data->_dataList->get(hi2);
                float p0 = data->_dataList->get(lo2);
                float q1 = c0 + frac2 * (c1 - c0);
                float q0 = p0 + frac2 * (c0 - p0);
                float q2 = c1 + frac2 * (p1 - c1);
                float r1 = q1 + frac2 * (q2 - q1);
                float r0 = q0 + frac2 * (q1 - q0);
                value = r0 + frac2 * (r1 - r0);
            } else if (sequence->_interpolationMethod == igMorphSequence::LINEAR) {
                float a = ((float*)data->_dataList->_data)[lo2];
                value = a + frac2 * (((float*)data->_dataList->_data)[hi2] - a);
            } else {
                value = ((float*)data->_dataList->_data)[lo2];
            }
            coef->set(i, value);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00220EE0);
#endif

#ifdef NON_MATCHING
/* Progressive-mesh LOD step of the fade geometry: alpha picks a triangle count between the data's
   minimum and maximum; the drawn index list is collapsed (count falling) or rebuilt from the
   full-detail list (count rising) and the primitive count set on attribute 0 (rename37). */
extern "C" void func_002211F0(UnkFadeGeometry* geometry, float alpha) {
    igGeometryAttr* attr = ((igGeometryAttr**)geometry->_attributes->_data)[0];
    unsigned int minCount = geometry->_lod->_minCount;
    unsigned int maxCount = geometry->_lod->_maxCount;
    igUnsignedShortList* vertexCounts = geometry->_lod->_vertexCounts;
    geometry->_count = minCount + alpha * (maxCount - minCount);
    if (geometry->_count != minCount) {
        geometry->_vertex = vertexCounts->get(geometry->_count - 1);
        if (geometry->_count < maxCount && geometry->_vertex == vertexCounts->get(geometry->_count)) {
            geometry->_count = geometry->_count + 1;
        }
    } else {
        geometry->_vertex = geometry->_lod->_vertexCount - 1;
    }
    if (geometry->_lastCount == geometry->_count) {
        return;
    }
    igIndexArray* full = geometry->_lod->_indices;
    unsigned short* indices = geometry->_indices->vfunc5C(0, 0, -1);
    unsigned short* collapseTo = (unsigned short*)geometry->_lod->_collapseTo->_data;
    if (geometry->_lastVertex > geometry->_vertex) {
        unsigned int count = geometry->_count * 3;
        for (unsigned int i = 0; i < count; i++, indices++) {
            while (*indices > geometry->_vertex) {
                *indices = collapseTo[*indices];
            }
        }
        geometry->_lastVertex = geometry->_vertex;
    } else if (geometry->_lastVertex < geometry->_vertex) {
        unsigned int added = geometry->_vertex - geometry->_lastVertex;
        unsigned short* index = indices;
        unsigned short* vertex = &collapseTo[geometry->_lastVertex];
        for (unsigned short j = 0; j <= added; j++, vertex++) {
            unsigned int v = *vertex;
            geometry->_collapsed->set(v >> 5, geometry->_collapsed->get(v >> 5) | (1 << (v & 31)));
        }
        unsigned short* source = (unsigned short*)full->_indexData;
        unsigned int start = geometry->_lastCount * 3;
        unsigned int i;
        for (i = 0; i < start; i++, index++, source++) {
            unsigned int v = *index;
            if (geometry->_collapsed->get(v >> 5) & (1 << (v & 31))) {
                unsigned short to = *source;
                while (to > geometry->_vertex) {
                    to = collapseTo[to];
                }
                *index = to;
            }
        }
        unsigned int end = geometry->_count * 3;
        memcpy(index, source, (end - start) * sizeof(unsigned short));
        for (i = start; i < end; i++, index++) {
            unsigned short to = *index;
            while (to > geometry->_vertex) {
                to = collapseTo[to];
            }
            *index = to;
        }
        func_00202820(geometry->_collapsed);
        geometry->_lastVertex = geometry->_vertex;
    }
    geometry->_indices->vfunc64(indices, 0, 0, -1);
    geometry->_lastCount = geometry->_count;
    attr->vfunc94((IG_GFX_DRAW)3, geometry->_count, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002211F0);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00221600);

/* hand: alch439. igMultiTextureShader's combine-mode test for one texture unit: copies the
   unit's mode into function, then turns the modes the platform can't combine in one pass into
   blending (function back to mode 0, blend's factors or equation set). Returns the pass kind
   (9 for a pass of its own); with query set, the kind is returned without touching anything
   for modes 1, 2 and 11. */
extern "C" int func_00221680(igMultiTextureShader* shader, igAttr* texture, igTextureFunctionAttr* function,
                             igBlendFunctionAttr* blend, bool query) {
    int result;

    function->_mode = ((igTextureFunctionAttr*)texture)->_mode;
    switch (((igTextureFunctionAttr*)texture)->_mode) {
    case 1:
        result = 2;
        if (!query) {
            function->_mode = 0;
            blend->setSrc(IG_GFX_BLENDING_FUNCTION_DESTINATION_COLOR);
            blend->setDst(IG_GFX_BLENDING_FUNCTION_ZERO);
        }
        break;
    case 2:
        result = 1;
        if (!query) {
            function->_mode = 0;
            blend->setSrc(IG_GFX_BLENDING_FUNCTION_ONE);
            blend->setDst(IG_GFX_BLENDING_FUNCTION_ONE);
        }
        break;
    case 3:
        function->_mode = 0;
        result = 9;
        blend->_eq = 1;
        break;
    case 4:
        function->_mode = 0;
        result = 9;
        blend->_eq = 2;
        break;
    case 11:
        result = 9;
        if (!query) {
            function->_mode = 0;
            blend->setSrc(IG_GFX_BLENDING_FUNCTION_SOURCE_ALPHA);
            blend->setDst(IG_GFX_BLENDING_FUNCTION_ONE_MINUS_SOURCE_ALPHA);
        }
        break;
    default:
        function->_mode = 0;
        result = 9;
        blend->setSrc(IG_GFX_BLENDING_FUNCTION_SOURCE_ALPHA);
        blend->setDst(IG_GFX_BLENDING_FUNCTION_ONE_MINUS_SOURCE_ALPHA);
        break;
    }
    return result;
}

void igMultiTextureShader::vfunc3C() {
    _numTextureStages = 1;
    _isOptimized = false;
}

void igMultiTextureShader::vfunc74() {
    _numTextureStages = 1;
    _isOptimized = false;
    igAttrListList* list = _platformAttrLists;
    int count = list->getCount();
    int i;
    for (i = 0; i < count; i++) {
        igObject* object = ((igObject**)list->_data)[i];
        if (object) {
            igObjectRef::release(object);
        }
    }
    count = list->getCount();
    for (i = 0; i < count; i++) {
        ((igObject**)list->_data)[i] = NULL;
    }
    list->_count = 0;
    igShader::vfunc74();
}

#ifdef NON_MATCHING
extern "C" void func_00161B60(void* list, void* other);
extern "C" int func_00221680(igMultiTextureShader* shader, igAttr* texture, igTextureFunctionAttr* function,
                             igBlendFunctionAttr* blend, bool query);
extern igMetaObject* D_0046EE78;
/* hand: alch428. igMultiTextureShader optimiser: gathers the attributes of every pass from the
   last pass without a texture on into one list, makes one platform attribute list per pass, and
   packs the texture units (four attributes each, plus an optional fifth of meta D_0046EE78) into
   the platform lists: as many units as the shader has texture stages into the first, then one
   more list per group of units that func_00221680 says can share a combine mode. */
void func_002218E0(igMultiTextureShader* shader) {
    int next = 0;
    int first = 0;
    igRef<igAttrList> all(igAttrList::instantiateFromPool(func_00160E30(shader)), igTakeOver);
    bool blended = false;
    int i = 0;
    shader->_numTotalPasses = shader->_attrLists->_count;
    for (; i < shader->_numTotalPasses; i++) {
        igTextureAttr* texture = ((igTextureBindAttr*)func_00226590(shader, i, 2))->_texture;
        if (texture) {
            igImage* image = texture->getImage(0);
            if (image && (int)image->_pz >= 4) {
                blended = true;
                break;
            }
        }
    }
    int passes = shader->_numTotalPasses;
    if (passes >= 2) {
        for (i = 1; i < passes; i++) {
            igAttrList* list = ((igAttrList**)shader->_attrLists->_data)[i];
            if (!((igTextureBindAttr**)list->_data)[0]->_texture) {
                first = i;
            }
        }
    }
    int start = first;
    for (; first < shader->_numTotalPasses; first++) {
        func_00161B60(all, ((igAttrList**)shader->_attrLists->_data)[first]);
    }
    func_00161BB0(shader->_platformAttrLists, shader->_numTotalPasses - start);
    int j;
    for (j = 0; j < shader->_numTotalPasses - start; j++) {
        igRef<igAttrList> list(igAttrList::instantiateFromPool(func_00160E30(shader)), igTakeOver);
        shader->_platformAttrLists->setObject(j, list);
        list = NULL;
    }
    int total = (shader->_numTotalPasses - start) * 4;
    igRef<igBlendFunctionAttr> blendFunction(igBlendFunctionAttr::instantiateFromPool(func_00160E30(shader)), igTakeOver);
    igRef<igBlendStateAttr> blendState(igBlendStateAttr::instantiateFromPool(func_00160E30(shader)), igTakeOver);
    if (blended == true) {
        blendFunction->setSrc((IG_GFX_BLENDING_FUNCTION)4);
        blendFunction->setDst((IG_GFX_BLENDING_FUNCTION)5);
    }
    igAttr* extra = NULL;
    if (shader->_numTextureStages >= 2) {
        igRef<igPixelPipelineModeAttr> mode(igPixelPipelineModeAttr::instantiateFromPool(func_00160E30(shader)), igTakeOver);
        mode->_pipelineMode = (IG_GFX_PIXEL_PIPELINE_MODE)3;
        igRef<igMultiPassStateAttr> multiPass(igMultiPassStateAttr::instantiateFromPool(func_00160E30(shader)), igTakeOver);
        multiPass->setNumPasses(shader->_numTotalPasses - start);
        func_00161B00(((igAttrList**)shader->_platformAttrLists->_data)[0], mode);
        func_00161B00(((igAttrList**)shader->_platformAttrLists->_data)[0], multiPass);
        blendState->setEnabled(true);
        if (!blended) {
            blendFunction->setSrc((IG_GFX_BLENDING_FUNCTION)1);
            blendFunction->setDst((IG_GFX_BLENDING_FUNCTION)0);
            blendFunction->setCachedUnitID(0);
            blended = true;
        }
    }
    blendState->setEnabled(blended);
    func_00161B00(((igAttrList**)shader->_platformAttrLists->_data)[0], blendState);
    if (blended == true) {
        func_00161B00(((igAttrList**)shader->_platformAttrLists->_data)[0], blendFunction);
    }
    igRef<igAlphaStateAttr> alphaState(igAlphaStateAttr::instantiateFromPool(func_00160E30(shader)), igTakeOver);
    alphaState->setEnabled(false);
    func_00161B00(((igAttrList**)shader->_platformAttrLists->_data)[0], alphaState);
    for (j = 0; j < shader->_numTextureStages; j++) {
        if (next >= total) {
            break;
        }
        int more = 0;
        igAttr** data = (igAttr**)all->_data;
        igAttr* a0 = data[next++];
        igAttr* a1 = data[next++];
        igAttr* a2 = data[next++];
        igAttr* a3 = data[next++];
        if (next < all->_count && ig_object_is_of_type(data[next], D_0046EE78)) {
            more = 1;
            total++;
            extra = ((igAttr**)all->_data)[next++];
        }
        a0->setCachedUnitID((short)j);
        func_00161B00(((igAttrList**)shader->_platformAttrLists->_data)[0], a0);
        a1->setCachedUnitID((short)j);
        func_00161B00(((igAttrList**)shader->_platformAttrLists->_data)[0], a1);
        a2->setCachedUnitID((short)j);
        func_00161B00(((igAttrList**)shader->_platformAttrLists->_data)[0], a2);
        a3->setCachedUnitID((short)j);
        func_00161B00(((igAttrList**)shader->_platformAttrLists->_data)[0], a3);
        if (more) {
            func_00161B00(((igAttrList**)shader->_platformAttrLists->_data)[0], extra);
        }
    }
    int pass = 1;
    igRef<igBlendStateAttr> passBlendState(igBlendStateAttr::instantiateFromPool(func_00160E30(shader)), igTakeOver);
    passBlendState->setEnabled(true);
    if (next < total) {
        igRef<igPixelPipelineModeAttr> mode(igPixelPipelineModeAttr::instantiateFromPool(func_00160E30(shader)), igTakeOver);
        mode->_pipelineMode = (IG_GFX_PIXEL_PIPELINE_MODE)0;
        func_00161B00(((igAttrList**)shader->_platformAttrLists->_data)[1], mode);
    }
    while (next < total) {
        int more = 0;
        igAttr** data = (igAttr**)all->_data;
        igAttr* a0 = data[next++];
        igAttr* a1 = data[next++];
        igAttr* a2 = data[next++];
        igAttr* a3 = data[next++];
        if (next < all->_count && ig_object_is_of_type(data[next], D_0046EE78)) {
            more = 1;
            total++;
            extra = ((igAttr**)all->_data)[next++];
        }
        igRef<igBlendFunctionAttr> passBlend(igBlendFunctionAttr::instantiateFromPool(func_00160E30(shader)), igTakeOver);
        igRef<igTextureFunctionAttr> function(igTextureFunctionAttr::instantiateFromPool(func_00160E30(shader)), igTakeOver);
        int kind = func_00221680(shader, a0, function, passBlend, false);
        func_00161B00(((igAttrList**)shader->_platformAttrLists->_data)[pass], passBlendState);
        func_00161B00(((igAttrList**)shader->_platformAttrLists->_data)[pass], passBlend);
        func_00161B00(((igAttrList**)shader->_platformAttrLists->_data)[pass], alphaState);
        function->setCachedUnitID(0);
        func_00161B00(((igAttrList**)shader->_platformAttrLists->_data)[pass], function);
        a1->setCachedUnitID(0);
        func_00161B00(((igAttrList**)shader->_platformAttrLists->_data)[pass], a1);
        a2->setCachedUnitID(0);
        func_00161B00(((igAttrList**)shader->_platformAttrLists->_data)[pass], a2);
        a3->setCachedUnitID(0);
        func_00161B00(((igAttrList**)shader->_platformAttrLists->_data)[pass], a3);
        if (more == 1) {
            func_00161B00(((igAttrList**)shader->_platformAttrLists->_data)[pass], extra);
        }
        if (next < total && kind != 9) {
            igAttr* texture = ((igAttr**)all->_data)[next];
            for (j = 1; j < shader->_numTextureStages && next < total &&
                           kind == func_00221680(shader, texture, NULL, NULL, true);
                 j++) {
                more = 0;
                igAttr** units = (igAttr**)all->_data;
                texture = units[next++];
                igAttr* b1 = units[next++];
                igAttr* b2 = units[next++];
                igAttr* b3 = units[next++];
                if (next < all->_count && ig_object_is_of_type(units[next], D_0046EE78)) {
                    more = 1;
                    total++;
                    extra = ((igAttr**)all->_data)[next++];
                }
                texture->setCachedUnitID((short)j);
                func_00161B00(((igAttrList**)shader->_platformAttrLists->_data)[pass], texture);
                b1->setCachedUnitID((short)j);
                func_00161B00(((igAttrList**)shader->_platformAttrLists->_data)[pass], b1);
                b2->setCachedUnitID((short)j);
                func_00161B00(((igAttrList**)shader->_platformAttrLists->_data)[pass], b2);
                b3->setCachedUnitID((short)j);
                func_00161B00(((igAttrList**)shader->_platformAttrLists->_data)[pass], b3);
                if (more == 1) {
                    func_00161B00(((igAttrList**)shader->_platformAttrLists->_data)[pass], extra);
                }
                if (next < total) {
                    texture = ((igAttr**)all->_data)[next];
                }
            }
        }
        pass++;
    }
    func_00161BB0(shader->_platformAttrLists, pass);
    shader->_isOptimized = true;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002218E0);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002225D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00222650);

/* Returns the number of parents in _parentList, 0 when the node has no parent list. */
int igNode::vfunc54() {
    if (_parentList) {
        return _parentList->_count;
    }
    return 0;
}

/* Returns parent number index from _parentList, without a range check. */
igNode* igNode::vfunc58(int index) {
    return ((igNode**)_parentList->_data)[index];
}

/* Appends parent to the node's _parentList (uncounted, growing the list when full); always true,
   and a node without a parent list ignores it. */
bool igNode::vfunc7C(igNode* parent) {
    if (_parentList) {
        int index = _parentList->getCount();
        igNonRefCountedNodeList* list = _parentList;
        if (index < list->getCapacity()) {
            list->_count++;
        } else {
            func_0013A480(list, index + 1, sizeof(igNode*));
        }
        ((igNode**)list->_data)[index] = parent;
    }
    return true;
}

/* Removes the first occurrence of parent from _parentList; true when it was there, false when
   absent or when the node has no parent list. */
bool igNode::vfunc80(igNode* parent) {
    if (_parentList) {
        igResult result;
        int index = _parentList->find(parent);
        if (index >= 0) {
            func_0013AA20(_parentList, index);
            result = D_0042B270;
        } else {
            result = D_0042B278;
        }
        return result == D_0042B270;
    }
    return false;
}

extern "C" int D_003F68B8;
void func_00222830(igNode* node, int flags) {
    flags &= D_003F68B8;
    if ((flags & node->_flags) != flags) {
        node->_flags |= flags;
        for (int i = 0; i < node->vfunc54(); i++) {
            func_00222830(node->vfunc58(i), node->_flags);
        }
    }
}

/* Passes slot 0x24 (the shutdown hook) on to igNamedObject. */
void igNode::vfunc24() {
    igNamedObject::vfunc24();
}

/* After igObject's set-up hook, a new node (arg 0) turns on the default flag bits its class
   gives through slot 0x70. */
void igNode::vfunc20(int arg) {
    igObject::vfunc20(arg);
    if (!arg) {
        vfunc68(vfunc70(), true);
    }
}

/* Returns the default flag bits a new node of this class turns on (slot 0x20): none for a plain
   node. */
int igNode::vfunc70() {
    return 0;
}

/* Puts group between the node and each of its parents: the parent's slot for the node gets
   group and the parent lets the node go, then the node becomes group's child. */
void igNode::vfunc78(igGroup* group) {
    igRef<igNode> self = this;
    int i;
    for (i = vfunc54() - 1; i >= 0; i--) {
        igGroup* parent = (igGroup*)vfunc58(i);
        igNodeList* children = parent->_childList;
        parent->vfunc84(children->find(this), group);
        func_00214590(parent, this);
    }
    func_00214250(group, this);
}

/* After igObject's hook (fields reset or read), stores the class's meta id in _handle, the index
   the traversals use to find the node's function. */
void igNode::vfunc30(bool reset) {
    igObject::vfunc30(reset);
    _handle = getMeta()->_id;
}

/* After igObject's hook, stores the class's meta id in _handle, as slot 0x30 does. */
void igNode::vfunc40() {
    igObject::vfunc40();
    _handle = getMeta()->_id;
}

/* The shared shadow-pass attrs, made by the first instance (alch318). */
extern igBlendFunctionAttr* D_00473DA8;
extern igBlendFunctionAttr* D_00473DB0;
extern igBlendStateAttr* D_00473DB8;
extern igLightingStateAttr* D_00473DC0;
extern igTextureStateAttr* D_00473DC8;
extern igGeometryMaskAttr* D_00473DD0;
extern igAlphaStateAttr* D_00473DD8;
extern igStencilFunctionAttr* D_00473DE0;
extern igCullFaceAttr* D_00473DE8;

void igPlanarShadowShader::vfunc20(int arg) {
    igNode::vfunc20(arg);
    if (!func_0015D920(getMeta(), true)) {
        D_00473DA8 = igBlendFunctionAttr::instantiateFromPool(NULL);
        igBlendFunctionAttr* blend = igBlendFunctionAttr::instantiateFromPool(NULL);
        D_00473DB0 = blend;
        blend->setSrc(IG_GFX_BLENDING_FUNCTION_ZERO);
        D_00473DB0->setDst(IG_GFX_BLENDING_FUNCTION_ZERO);
        igBlendStateAttr* blendState = igBlendStateAttr::instantiateFromPool(NULL);
        D_00473DB8 = blendState;
        blendState->setEnabled(true);
        igLightingStateAttr* lighting = igLightingStateAttr::instantiateFromPool(NULL);
        D_00473DC0 = lighting;
        lighting->setEnabled(false);
        igTextureStateAttr* texture = igTextureStateAttr::instantiateFromPool(NULL);
        D_00473DC8 = texture;
        texture->setEnabled(false);
        igAlphaStateAttr* alpha = igAlphaStateAttr::instantiateFromPool(NULL);
        D_00473DD8 = alpha;
        alpha->setEnabled(false);
        igGeometryMaskAttr* mask = igGeometryMaskAttr::instantiateFromPool(NULL);
        D_00473DD0 = mask;
        mask->_mask = 1;
        igStencilFunctionAttr* stencil = igStencilFunctionAttr::instantiateFromPool(NULL);
        D_00473DE0 = stencil;
        stencil->setRefVal(1);
        D_00473DE0->setFunc(IG_GFX_STENCIL_FUNCTION_EQUAL);
        D_00473DE0->vfunc84(IG_GFX_STENCIL_OPERATION_KEEP, IG_GFX_STENCIL_OPERATION_INCR,
                            IG_GFX_STENCIL_OPERATION_INCR);
        igCullFaceAttr* cull = igCullFaceAttr::instantiateFromPool(NULL);
        D_00473DE8 = cull;
        cull->setEnabled(false);
    }
}

/* Slot 0x50: returns igPlanarShadowShader's meta object. */
igMetaObject* igPlanarShadowShader::getMeta() {
    return _Meta;
}

/* Releases the shared shadow attributes vfunc20 made when the last instance of the class goes
   (the globals are not cleared). */
void igPlanarShadowShader::vfunc24() {
    if (!func_0015D920(getMeta(), true)) {
        if (D_00473DA8) {
            igObjectRef::release(D_00473DA8);
        }
        if (D_00473DB0) {
            igObjectRef::release(D_00473DB0);
        }
        if (D_00473DB8) {
            igObjectRef::release(D_00473DB8);
        }
        if (D_00473DC0) {
            igObjectRef::release(D_00473DC0);
        }
        if (D_00473DC8) {
            igObjectRef::release(D_00473DC8);
        }
        if (D_00473DD8) {
            igObjectRef::release(D_00473DD8);
        }
        if (D_00473DD0) {
            igObjectRef::release(D_00473DD0);
        }
        if (D_00473DE0) {
            igObjectRef::release(D_00473DE0);
        }
        if (D_00473DE8) {
            igObjectRef::release(D_00473DE8);
        }
    }
    igGroup::vfunc24();
}

void igPlanarShadowShader::vfunc94(igObject* geom, igObject* mat, igObject* blendMat) {
    func_00161B00(_geoms, geom);
    func_00161B00(_mats, mat);
    func_00161B00(_blendmats, blendMat);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00222F90);

extern "C" void func_00222F90(igPlanarShadowShader* shader, igCommonTraversal* traversal);
/* igPlanarShadowShader's draw: sets its colour and stencil attributes, pushes the shared shadow
   attributes with its own (blend on or off by _shadowUseBlend), draws the receivers
   (func_00222F90), then for each enabled light draws the children once with a projection that
   flattens them onto the plane (the light's model-view matrix between the inverse view and the
   view, times the current projection), and pops everything in reverse order. */
extern "C" void func_00223150(igPlanarShadowShader* shader, igCommonTraversal* traversal) {
    igAttrStackManager* stack = traversal->_attrStack;
    shader->_shadowColorAttr->setColor(shader->_shadowColor);
    shader->_stencilState->setEnabled(shader->_shadowUseStencil);
    func_00201D50(stack, D_00473DB8);
    func_00201D50(stack, D_00473DC0);
    func_00201D50(stack, D_00473DC8);
    func_00201D50(stack, shader->_shadowColorAttr);
    func_00201D50(stack, D_00473DD8);
    func_00201D50(stack, D_00473DD0);
    func_00201D50(stack, shader->_stencilState);
    func_00201D50(stack, D_00473DE0);
    func_00201D50(stack, D_00473DE8);
    if (shader->_shadowUseBlend) {
        func_00201D50(stack, D_00473DA8);
    } else {
        func_00201D50(stack, D_00473DB0);
    }
    func_00222F90(shader, traversal);
    for (int i = 0; i < shader->_lights->_count; i++) {
        if (func_002018D0(stack, ((igAttr**)shader->_lights->_data)[i])) {
            igModelViewMatrixAttr* mvm = ((igModelViewMatrixAttr**)shader->_mvmList->_data)[i];
            float m[4][4];
            func_001D9F90((igMatrix44f*)m, &traversal->_viewMatInv);
            func_001D9B90((igMatrix44f*)m, (const igMatrix44f*)m, &mvm->_m);
            func_001D9B90((igMatrix44f*)m, (const igMatrix44f*)m, &traversal->_viewMat);
            igAttrStack* projStack = ((igAttrStack**)stack->_attrStacks->_data)
                [stack->_attrStackIndexTable[igProjectionMatrixAttr::_Meta->_id]];
            igProjectionMatrixAttr* top;
            if (projStack->_cachedOverride >= 0) {
                top = ((igProjectionMatrixAttr**)projStack->_data)[projStack->_cachedOverride];
            } else if (projStack->_count != 0) {
                int last = projStack->_count - 1;
                top = ((igProjectionMatrixAttr**)projStack->_data)[last];
            } else {
                top = (igProjectionMatrixAttr*)(igAttr*)projStack->_default;
            }
            igProjectionMatrixAttrPool* pool = traversal->_projectionMatrixPool;
            if (pool->_freeIndex >= pool->_count) {
                func_0022AF20(pool, (igObject* (*)(igMemoryPool*))igProjectionMatrixAttr::instantiateFromPool);
            }
            igProjectionMatrixAttr* attr = ((igProjectionMatrixAttr**)pool->_data)[pool->_freeIndex++];
            func_001D9B90(&attr->_m, (const igMatrix44f*)m, &top->_m);
            func_00201A90(stack, attr);
            func_0022ED40(traversal, shader);
            func_00201B60(stack, attr);
        }
    }
    if (shader->_shadowUseBlend) {
        func_00201E30(stack, D_00473DA8);
    } else {
        func_00201E30(stack, D_00473DB0);
    }
    func_00201E30(stack, D_00473DE8);
    func_00201E30(stack, D_00473DE0);
    func_00201E30(stack, shader->_stencilState);
    func_00201E30(stack, D_00473DD0);
    func_00201E30(stack, D_00473DD8);
    func_00201E30(stack, shader->_shadowColorAttr);
    func_00201E30(stack, D_00473DC8);
    func_00201E30(stack, D_00473DC0);
    func_00201E30(stack, D_00473DB8);
}

/* The shared attributes of the transform node's passes (func_00224380 and func_00224540 push
   them). Nothing in the split stores these globals by name (their creator is not found yet), so
   each class here is one whose vtable slots and fields fit the set-up below: certain for the
   clear, alpha-function and texture-bind attributes; "slots" marks a class picked only from a
   bool slot 0x78 (and slot 0x5C's unit). */
extern igTextureStateAttr* D_00473DF0; /* slots: enabled, unit 0 */
extern igTextureStateAttr* D_00473DF8; /* slots: enabled, unit 1 */
extern igTextureStateAttr* D_00473E00; /* slots: disabled, unit 0 */
extern igBlendFunctionAttr* D_00473E08; /* (ZERO, ONE_MINUS_SOURCE_ALPHA) */
extern igBlendFunctionAttr* D_00473E10; /* (ONE, ONE) */
extern igBlendStateAttr* D_00473E18; /* slots: enabled */
extern igBlendStateAttr* D_00473E20; /* slots: disabled */
extern igLightingStateAttr* D_00473E28; /* slots: disabled */
extern igAlphaFunctionAttr* D_00473E30; /* GREATER 0.01 */
extern igAlphaStateAttr* D_00473E38; /* slots: enabled */
extern igClearAttr* D_00473E40; /* white */
extern igClearAttr* D_00473E48; /* black (sorted by func_00224380) */
extern igGeometryMaskAttr* D_00473E50; /* slots: word 1 at 0x0C */
extern igDepthWriteStateAttr* D_00473E58; /* slots: disabled */
extern igTextureMatrixStateAttr* D_00473E60; /* slots: enabled, unit 0 */
extern igTextureMatrixStateAttr* D_00473E68; /* slots: enabled, unit 1 */
extern igTextureFunctionAttr* D_00473E70; /* slots: mode 1, unit 0 */
extern igTextureFunctionAttr* D_00473E78; /* slots: mode 1, unit 1 */
extern igTextureStateAttr* D_00473E80; /* slots: enabled, unit 0 */
extern igTextureStateAttr* D_00473E88; /* slots: enabled, unit 1 */
extern igCullFaceAttr* D_00473E90; /* slots: mode 0 */
extern igTextureBindAttr* D_00473E98; /* a 1x1 white texture, unit 0 */
extern "C" void func_00113D50(igTextureAttr* texture, igImage* image, int level);
/* Sets the shared attributes up: binds a new 1x1 white RGB texture (nearest, clamped) on unit 0,
   then the units, enables, blend functions, clear colours and the alpha test of the others. */
extern "C" void func_002234B0(UnkTransformNode* node) {
    D_00473E98->setCachedUnitID(0);
    {
        igNewRef<igTextureAttr> texture(NULL);
        D_00473E98->vfunc7C(texture);
        igNewRef<igImage> image(NULL);
        func_00113D50(texture, image, 0);
        image->vfunc68(1);
        image->vfunc6C(1);
        image->vfunc70(IG_GFX_TEXTURE_FORMAT_RGB_888_24);
        image->vfunc74();
        unsigned char* pixels = image->_pImage;
        pixels[0] = 0xFF;
        pixels[1] = 0xFF;
        pixels[2] = 0xFF;
        texture->setMagFilter(IG_GFX_TEXTURE_FILTER_NEAREST);
        texture->setMinFilter(IG_GFX_TEXTURE_FILTER_NEAREST);
        texture->setWrapS(IG_GFX_TEXTURE_WRAP_CLAMP);
        texture->setWrapT(IG_GFX_TEXTURE_WRAP_CLAMP);
    }
    D_00473DF0->setCachedUnitID(0);
    D_00473DF0->setEnabled(true);
    D_00473DF8->setCachedUnitID(1);
    D_00473DF8->setEnabled(true);
    D_00473E00->setCachedUnitID(0);
    D_00473E00->setEnabled(false);
    D_00473E28->setEnabled(false);
    D_00473E58->setEnabled(false);
    D_00473E08->setSrc(IG_GFX_BLENDING_FUNCTION_ZERO);
    D_00473E08->setDst(IG_GFX_BLENDING_FUNCTION_ONE_MINUS_SOURCE_ALPHA);
    D_00473E10->setSrc(IG_GFX_BLENDING_FUNCTION_ONE);
    D_00473E10->setDst(IG_GFX_BLENDING_FUNCTION_ONE);
    D_00473E18->setEnabled(true);
    D_00473E20->setEnabled(false);
    igVec4f black(0.0f, 0.0f, 0.0f, 0.0f);
    D_00473E40->_clearMode = 1;
    D_00473E50->_mask = 1;
    igVec4f white(1.0f, 1.0f, 1.0f, 1.0f);
    igClearAttr* clear = D_00473E40;
    clear->_color = white;
    clear->_colorPacked = func_001DC8D0(&white, 1);
    clear = D_00473E48;
    clear->_color = black;
    clear->_colorPacked = func_001DC8D0(&black, 1);
    D_00473E48->_clearMode = 1;
    D_00473E60->setEnabled(true);
    D_00473E60->setCachedUnitID(0);
    D_00473E68->setEnabled(true);
    D_00473E68->setCachedUnitID(1);
    D_00473E70->_mode = 1;
    D_00473E70->setCachedUnitID(0);
    D_00473E78->_mode = 1;
    D_00473E78->setCachedUnitID(1);
    D_00473E80->setEnabled(true);
    D_00473E80->setCachedUnitID(0);
    D_00473E88->setEnabled(true);
    D_00473E88->setCachedUnitID(1);
    D_00473E30->setFunc(IG_GFX_ALPHA_FUNCTION_GREATER);
    D_00473E30->setRefValue(0.01f);
    D_00473E38->setEnabled(true);
    D_00473E90->setMode(IG_GFX_CULL_FACE_MODE_BACK);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002239D0);

/* type3. A view of an attr class not in the headers: the transform node's objects at 0x98 and
   0xA8 and D_00473EB0 (func_00224CF0) take the same set-up (words 0x0C, 0x10, 0x14, bool 0x18,
   word 0x24), a counted texture at 0x20 and the size at 0x28/0x2C; 0x98 is pushed like an attr
   (func_00224380). Probably a render-to-texture target. */
struct UnkProjectorSetup : public igAttr {
    void setSize(int width, int height) {
        _width = width;
        _height = height;
    }
    void setTexture(igTextureAttr* texture) { _texture = texture; }
    int _unknown0C; /* 0x0C (2; 1 in func_00223E80) */
    int _unknown10; /* 0x10 (0) */
    int _unknown14; /* 0x14 (-1) */
    bool _unknown18; /* 0x18 (true) */
    unsigned char _unknown19[0x7];
    igRef<igTextureAttr> _texture; /* 0x20 */
    int _unknown24; /* 0x24 (1; 2 in func_00223E80) */
    int _width; /* 0x28 */
    int _height; /* 0x2C */
    int _unknown30; /* 0x30 (0x18 in func_002253A0) */
    int _unknown34; /* 0x34 (8 in func_002253A0) */
    int _unknown38; /* 0x38 (0) */
    int _unknown3C; /* 0x3C (0) */
};
/* type3. A view of the attrs at the transform node's 0x9C and 0xAC: a counted UnkProjectorSetup
   at 0x0C; pushed around the first (func_00224380). */
struct UnkProjectorSetupAttr : public igAttr {
    void setSetup(UnkProjectorSetup* setup) { _setup = setup; }
    igRef<UnkProjectorSetup> _setup; /* 0x0C */
};
/* type3. A view of the attrs at the transform node's 0xE4 and 0xE8 (sorted by func_00224700):
   slot 0x78 takes the texture drawn into. */
struct UnkTextureTargetAttr : public igAttr {
    virtual void vfunc78(igTextureAttr* texture); /* 0x78 */
};

/* hand: alch254, alch286, alch315. A view of the node class with meta D_00472D58 (its
   traversal callback is func_0020B170) and of the object at its 0xC8 (both classes unknown);
   only the fields the functions here touch. */
struct UnkTransformSource {
    unsigned char _unknown00[0x60];
    float _scale; /* 0x60 */
    unsigned char _unknown64[0x10];
    igVec3f _position; /* 0x74 */
    igVec3f _direction; /* 0x80 */
};
struct UnkTransformNode {
    unsigned char _unknown00[0x20];
    igVec3f _position; /* 0x20 */
    igVec3f _direction; /* 0x2C */
    float _scale; /* 0x38 */
    igNodeList* _list; /* 0x3C */
    unsigned char _unknown40[0x4];
    float _alpha; /* 0x44 (the shadow colour's alpha is 1 - this) */
    int _width; /* 0x48 (the render texture's, func_00223E80) */
    int _height; /* 0x4C */
    unsigned char _unknown50[0x8];
    igModelViewMatrixAttr* _attr58; /* 0x58 (the view matrix, func_00224930) */
    igProjectionMatrixAttr* _attr5C; /* 0x5C (the projection, func_00224930) */
    igModelViewMatrixAttr* _attr60; /* 0x60 (a look-at, func_00223E80) */
    igProjectionMatrixAttr* _attr64; /* 0x64 (ortho -1..1, -8..8, func_00223E80) */
    int _initialized; /* 0x68 */
    igGeometry* _geometry; /* 0x6C (func_002239D0's attr is appended to it) */
    unsigned char _unknown70[0x4];
    igColorAttr* _color; /* 0x74 */
    bool _nearestFilter; /* 0x78 (func_00223E80 sets 0xA0's filters to NEAREST) */
    unsigned char _unknown79[0x3];
    float _near; /* 0x7C */
    float _far; /* 0x80 */
    igVec3f _up; /* 0x84 */
    igTextureMatrixAttr* _attr90; /* 0x90 (the texture projection, func_00224930) */
    bool _drawChildren; /* 0x94 */
    igRef<UnkProjectorSetup> _attr98; /* 0x98 */
    igRef<UnkProjectorSetupAttr> _attr9C; /* 0x9C */
    igRef<igTextureAttr> _textureA0; /* 0xA0 */
    igTextureBindAttr* _attrA4; /* 0xA4 (func_00224380 returns it) */
    igRef<UnkProjectorSetup> _attrA8; /* 0xA8 */
    igRef<UnkProjectorSetupAttr> _attrAC; /* 0xAC */
    igRef<igTextureAttr> _textureB0; /* 0xB0 */
    igTextureBindAttr* _attrB4; /* 0xB4 */
    unsigned char _unknownB8[0x8];
    igViewportAttr* _attrC0; /* 0xC0 */
    igViewportAttr* _attrC4; /* 0xC4 */
    UnkTransformSource* _source; /* 0xC8 */
    igAttr* _attrCC; /* 0xCC */
    bool _orthographic; /* 0xD0 */
    unsigned char _unknownD1[0x3];
    float _right; /* 0xD4 */
    float _left; /* 0xD8 */
    float _top; /* 0xDC */
    float _bottom; /* 0xE0 */
    UnkTextureTargetAttr* _attrE4; /* 0xE4 (sorted by func_00224700) */
    UnkTextureTargetAttr* _attrE8; /* 0xE8 (sorted by func_00224700) */
    bool _sortExtra; /* 0xEC */
};

/* type3. Builds the node's render-to-texture set-up: a geometry attr from func_002239D0 for the
   node's size (with a border) on its geometry, the two viewports, the ortho and look-at, then the
   two textures and their targets. */
extern "C" igRef<igGeometryAttr> func_002239D0(int width, int height, int* border);
extern "C" void func_001DACB0(igMatrix44f* m, const igVec3f* eye, const igVec3f* center, const igVec3f* up);
extern "C" void func_001DAA00(igMatrix44f* matrix, float left, float right, float bottom, float top,
                              float nearZ, float farZ);
extern "C" void func_00223E80(UnkTransformNode* node) {
    int border = 1;
    igRef<igGeometryAttr> attr = func_002239D0(node->_width, node->_height, &border);
    func_00161B00(node->_geometry->_attributes, attr);
    node->_geometry->vfunc68(4, true);
    node->_attr98->setSize(node->_width, node->_height);
    node->_attrA8->setSize(node->_width, node->_height);
    node->_attrC0->vfunc78(0, 0, node->_width, node->_height, 0.0f, 1.0f);
    node->_attrC4->vfunc78(border, border, node->_width - border * 2, node->_height - border * 2, 0.0f, 1.0f);
    if (node->_nearestFilter) {
        node->_textureA0->setMagFilter(IG_GFX_TEXTURE_FILTER_NEAREST);
        node->_textureA0->setMinFilter(IG_GFX_TEXTURE_FILTER_NEAREST);
    }
    func_001DAA00(&node->_attr64->_m, -1.0f, 1.0f, -1.0f, 1.0f, -8.0f, 8.0f);
    igVec3f eye;
    igVec3f center;
    igVec3f up;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    center.x = 0.0f;
    center.y = 0.0f;
    center.z = 0.0f;
    eye.x = 0.0f;
    eye.y = 0.0f;
    eye.z = 5.0f;
    func_001DACB0(&node->_attr60->_m, &eye, &center, &up);
    node->_attr90->_isProjective = true;
    node->_textureA0->setMagFilter(IG_GFX_TEXTURE_FILTER_LINEAR);
    node->_textureA0->setMinFilter(IG_GFX_TEXTURE_FILTER_LINEAR);
    node->_textureA0->setWrapS(IG_GFX_TEXTURE_WRAP_CLAMP);
    node->_textureA0->setWrapT(IG_GFX_TEXTURE_WRAP_CLAMP);
    node->_attrA4->setCachedUnitID(0);
    node->_attrA4->vfunc7C(node->_textureA0);
    node->_textureA0->_source = IG_GFX_TEXTURE_SOURCE_BUFFER;
    node->_textureB0->_source = IG_GFX_TEXTURE_SOURCE_BUFFER;
    node->_textureB0->setMagFilter(IG_GFX_TEXTURE_FILTER_LINEAR);
    node->_textureB0->setMinFilter(IG_GFX_TEXTURE_FILTER_LINEAR);
    node->_textureB0->setWrapS(IG_GFX_TEXTURE_WRAP_CLAMP);
    node->_textureB0->setWrapT(IG_GFX_TEXTURE_WRAP_CLAMP);
    node->_attrB4->setCachedUnitID(0);
    node->_attrB4->vfunc7C(node->_textureB0);
    node->_attr98->_unknown18 = true;
    node->_attr98->_unknown14 = -1;
    node->_attr98->_unknown24 = 2;
    node->_attr98->_unknown0C = 1;
    node->_attr98->_unknown10 = 0;
    node->_attr98->setTexture(node->_textureA0);
    node->_attrE4->vfunc78(node->_textureA0);
    node->_attr9C->setSetup(node->_attr98);
    node->_attr98->_unknown38 = 0;
    node->_attr98->_unknown3C = 0;
    node->_attrA8->_unknown18 = true;
    node->_attrA8->_unknown14 = -1;
    node->_attrA8->_unknown24 = 2;
    node->_attrA8->_unknown0C = 1;
    node->_attrA8->_unknown10 = 0;
    node->_attrA8->setTexture(node->_textureB0);
    node->_attrE8->vfunc78(node->_textureB0);
    node->_attrAC->setSetup(node->_attrA8);
    node->_attrA8->_unknown38 = 0;
    node->_attrA8->_unknown3C = 0;
    node->_attrCC->setCachedUnitID(1);
}

extern "C" void func_0022AB20(igSorter* sorter, bool transparent, bool first);
extern "C" void func_0022AC30(igSorter* sorter);
extern "C" void func_002280E0(igSorter* sorter, igAttr* attr, igAttrStackManager* manager);
extern "C" void func_002247F0(UnkTransformNode* node, igTraversal* traversal);
/* Draws the node's list (func_002247F0) between pushes and pops of its attributes and the
   module's shared ones, with its colour set to (0, 0, 0, 1 - _alpha); returns the attribute at 0xA4. */
extern "C" igAttr* func_00224380(UnkTransformNode* node, igCommonTraversal* traversal) {
    igAttrStackManager* stack = traversal->_attrStack;
    func_0022AB20(traversal->_sorter, 0, 0);
    igVec4f color(0.0f, 0.0f, 0.0f, 1.0f - node->_alpha);
    node->_color->setColor(color);
    func_00201D50(stack, D_00473E28);
    func_00201D50(stack, D_00473E58);
    func_00201D50(stack, node->_attr98);
    func_00201D50(stack, node->_attr9C);
    func_00201D50(stack, node->_attrC0);
    func_002280E0(traversal->_sorter, D_00473E48, stack);
    func_00201E30(stack, node->_attrC0);
    func_00201D50(stack, D_00473E00);
    func_00201A90(stack, node->_attr58);
    func_00201A90(stack, node->_attr5C);
    func_00201D50(stack, node->_color);
    func_00201D50(stack, node->_attrC4);
    func_002247F0(node, traversal);
    func_00201E30(stack, node->_attrC4);
    func_00201E30(stack, node->_color);
    func_00201B60(stack, node->_attr5C);
    func_00201B60(stack, node->_attr58);
    func_00201E30(stack, D_00473E00);
    func_00201E30(stack, node->_attr9C);
    func_00201E30(stack, node->_attr98);
    func_00201E30(stack, D_00473E58);
    func_00201E30(stack, D_00473E28);
    func_0022AC30(traversal->_sorter);
    return node->_attrA4;
}

extern "C" void func_00224700(UnkTransformNode* node, igCommonTraversal* traversal);
extern "C" void func_00224760(igGroup* group, igTraversal* traversal);
/* Draws the node's list through func_00224380, then (optionally) its children and its children
   again under the attribute func_00224380 returned and the module's shared attributes. */
extern "C" void func_00224540(UnkTransformNode* node, igObject* t) {
    igCommonTraversal* traversal = (igCommonTraversal*)t;
    igAttrStackManager* stack = traversal->_attrStack;
    func_0022AB20(traversal->_sorter, 0, 0);
    igAttr* attr = func_00224380(node, traversal);
    func_00201D50(stack, traversal->_matrixOptimization);
    if (node->_drawChildren) {
        func_00224760((igGroup*)node, traversal);
    }
    func_00201D50(stack, D_00473DF0);
    func_00201D50(stack, attr);
    func_00201D50(stack, D_00473E60);
    func_00201D50(stack, D_00473E70);
    func_00201D50(stack, node->_attr90);
    func_00201D50(stack, D_00473E80);
    func_00201D50(stack, D_00473E18);
    func_00201D50(stack, D_00473E08);
    func_00201D50(stack, D_00473E90);
    func_00224760((igGroup*)node, traversal);
    func_00201E30(stack, D_00473E90);
    func_00201E30(stack, D_00473E08);
    func_00201E30(stack, D_00473E18);
    func_00201E30(stack, D_00473E80);
    func_00201E30(stack, node->_attr90);
    func_00201E30(stack, D_00473E70);
    func_00201E30(stack, D_00473E60);
    func_00201E30(stack, attr);
    func_00201E30(stack, D_00473DF0);
    func_00201E30(stack, traversal->_matrixOptimization);
    func_00224700(node, traversal);
    func_0022AC30(traversal->_sorter);
}

extern "C" void func_002280E0(igSorter* sorter, igAttr* attr, igAttrStackManager* manager);

/* When the node's flag at 0xEC is set, sorts its two attributes at 0xE4 and 0xE8. */
extern "C" void func_00224700(UnkTransformNode* node, igCommonTraversal* traversal) {
    if (node->_sortExtra) {
        func_002280E0(traversal->_sorter, node->_attrE4, traversal->_attrStack);
        func_002280E0(traversal->_sorter, node->_attrE8, traversal->_attrStack);
    }
}

/* Traverses each child of a group. */
extern "C" void func_00224760(igGroup* group, igTraversal* traversal) {
    int count = group->_childList ? group->_childList->_count : 0;
    for (int i = 0; i < count; i++) {
        func_0022EA60(traversal, ((igNode**)group->_childList->_data)[i]);
    }
}

/* Traverses each node of the list at 0x3C; the list is never NULL here. */
extern "C" void func_002247F0(UnkTransformNode* node, igTraversal* traversal) {
    int count = node->_list->_count;
    for (int i = 0; i < count; i++) {
        func_0022EA60(traversal, ((igNode**)node->_list->_data)[i]);
    }
}

extern "C" void func_001DA220(igMatrix44f* matrix, const igVec3f* scale);
extern "C" void func_001DA0B0(igMatrix44f* matrix, const igVec3f* translation);
/* Builds a texture-projection matrix: out = base * a * b, then the bias that maps clip space
   to texture space (scale 0.5, -0.5, 0; translate 0.5, 0.5, 1). */
extern "C" void func_00224870(void* node, const igMatrix44f* base, const igMatrix44f* a, const igMatrix44f* b, igMatrix44f* out) {
    func_001D9F90(out, base);
    func_001D9B90(out, out, a);
    func_001D9B90(out, out, b);
    igMatrix44f bias;
    igVec3f scale;
    scale.x = 0.5f;
    scale.y = -0.5f;
    scale.z = 0.0f;
    func_001DA220(&bias, &scale);
    igVec3f translation;
    translation.x = 0.5f;
    translation.y = 0.5f;
    translation.z = 1.0f;
    func_001DA0B0(&bias, &translation);
    func_001D9B90(out, out, &bias);
}

extern "C" void func_001DACB0(igMatrix44f* m, const igVec3f* eye, const igVec3f* center, const igVec3f* up);
extern "C" void func_001DAA00(igMatrix44f* matrix, float left, float right, float bottom, float top,
                              float nearZ, float farZ);
/* Builds the view matrix (eye at the position, looking along the direction) and the
   orthographic or perspective projection into the two attributes, then the texture projection
   base * view * projection * bias (func_00224870) into the attribute at 0x90. */
extern "C" void func_00224930(UnkTransformNode* node, char* data) {
    igVec3f center;
    center.x = node->_position.x + node->_direction.x;
    center.y = node->_position.y + node->_direction.y;
    center.z = node->_position.z + node->_direction.z;
    float view[4][4];
    func_001DACB0((igMatrix44f*)view, &node->_position, &center, &node->_up);
    float projection[4][4];
    if (node->_orthographic) {
        func_001DAA00((igMatrix44f*)projection, node->_bottom, node->_top, node->_left, node->_right, node->_near, node->_far);
    } else {
        float fov = 0.017453292f * (2.0f * node->_scale);
        func_001DAB70((igMatrix44f*)projection, fov, fov, 1.0f, node->_near, node->_far);
    }
    node->_attr58->setM(*(igMatrix44f*)view);
    node->_attr5C->setM(*(igMatrix44f*)projection);
    float texture[4][4];
    func_00224870(node, (const igMatrix44f*)data, (igMatrix44f*)view, (igMatrix44f*)projection, (igMatrix44f*)texture);
    node->_attr90->setM(*(igMatrix44f*)texture);
}

extern "C" void func_002234B0(UnkTransformNode* node);
extern "C" void func_00223E80(UnkTransformNode* node);
extern "C" void func_00224930(UnkTransformNode* node, char* data);
extern "C" void func_00224540(UnkTransformNode* node, igObject* traversal);

/* Sets the node up once, copies its source's position, direction and scale when it has a
   source, then runs the two update steps with the traversal. */
extern "C" void func_00224A60(UnkTransformNode* node, igObject* traversal) {
    if (!node->_initialized) {
        func_002234B0(node);
        func_00223E80(node);
        node->_initialized = 1;
    }
    if (node->_source) {
        node->_position = node->_source->_position;
        node->_direction = node->_source->_direction;
        node->_scale = node->_source->_scale;
    }
    func_00224930(node, (char*)traversal + 0xA4);
    func_00224540(node, traversal);
}

igObject* igSceneInfo::vfunc58(const char* name) {
    if (strcmp(name, _name._string) == 0) {
        return _sceneGraph;
    }
    return igInfo::vfunc58(name);
}

long igTransformSource::vfunc78() {
    return 0;
}

long igTransformSource::vfunc74() {
    return 0;
}

/* hand: alch439. A new position-only geometry attr holding two triangles that cover the unit
   square from (-1, -1) to (1, 1) in the z = 0 plane. */
extern "C" igRef<igGeometryAttr> func_00224B80() {
    igNewRef<igGeometryAttr> attr(NULL);
    unsigned int format = 0;
    format |= 1;
    attr->vfunc78(&format, 6, 0, NULL);
    attr->vfunc94(IG_GFX_DRAW_TRIANGLES, 2, 0);
    igVec3f verts[6];
    verts[0].set(-1.0f, -1.0f, 0.0f);
    verts[1].set(1.0f, -1.0f, 0.0f);
    verts[2].set(-1.0f, 1.0f, 0.0f);
    verts[3].set(1.0f, 1.0f, 0.0f);
    verts[4].set(-1.0f, 1.0f, 0.0f);
    verts[5].set(1.0f, -1.0f, 0.0f);
    for (int i = 0; i < 6; i++) {
        attr->_vertexArray->vfunc6C(i, &verts[i]);
    }
    return attr;
}

/* The shared attributes of the projector node's passes (func_00225DF0 pushes them). As with
   the transform node's set above func_002234B0, nothing in the split stores these globals by
   name, so each class is one whose vtable slots and fields fit the set-up below; "slots" marks a
   class picked only from the slots called. */
/* D_00473EB0 is an UnkProjectorSetup (above func_00223E80). */
extern UnkProjectorSetup* D_00473EB0;
extern igLightingStateAttr* D_00473EB8; /* slots: disabled */
extern igClearAttr* D_00473EC0; /* depth 1, mode 2 */
extern igTextureStateAttr* D_00473EC8; /* slots: enabled, unit 0 */
extern igTextureStateAttr* D_00473ED0; /* slots: disabled, unit 0 */
extern igTextureStateAttr* D_00473ED8; /* slots: enabled, unit 1 */
extern igTextureStateAttr* D_00473EE0; /* slots: enabled, unit 2 */
extern igTextureStateAttr* D_00473EE8; /* slots: enabled, unit 3 */
extern igTextureStateAttr* D_00473EF0; /* slots: enabled, unit 4 */
extern igTextureFunctionAttr* D_00473EF8; /* slots: mode 2, unit 0 */
extern igClearAttr* D_00473F00; /* white, mode 3 (sorted by func_00225DF0) */
extern igTextureCoordSourceAttr* D_00473F08; /* slots: mode 5, unit 0 */
extern igTextureCoordSourceAttr* D_00473F10; /* slots: mode 1, unit 0 */
extern igTextureCoordSourceAttr* D_00473F18; /* slots: mode 1, unit 1 */
extern igTextureCoordSourceAttr* D_00473F20; /* slots: mode 1, unit 2 */
extern igTextureMatrixStateAttr* D_00473F28; /* slots: enabled, unit 0 */
extern igTextureMatrixStateAttr* D_00473F30; /* slots: enabled, unit 1 */
extern igTextureMatrixStateAttr* D_00473F38; /* slots: enabled, unit 2 */
extern igColorMaskAttr* D_00473F40; /* (0, 0, 0, 0) */
extern igColorMaskAttr* D_00473F48; /* (0, 0, 0, 1) */
extern igColorMaskAttr* D_00473F50; /* (1, 1, 1, 0) */
extern igDepthWriteStateAttr* D_00473F58; /* slots: disabled */
extern igGeometry* D_00473F60; /* a unit square (func_00224B80) */
extern igProjectionMatrixAttr* D_00473F68; /* orthographic -1..1, -5..5 */
extern igModelViewMatrixAttr* D_00473F70; /* looking from (0, 0, 5) at the origin */
extern igLightingStateAttr* D_00473F78; /* slots: disabled */
extern igDepthStateAttr* D_00473F80; /* slots: disabled */
extern igColorAttr* D_00473F88; /* black */
extern igCullFaceAttr* D_00473F90; /* slots: front, enabled */
extern igStencilFunctionAttr* D_00473F98; /* slots: EQUAL, reference 0 */
extern igStencilStateAttr* D_00473FA0; /* slots: enabled */
extern igBlendStateAttr* D_00473FA8; /* slots: enabled */
extern igBlendFunctionAttr* D_00473FB0; /* (SOURCE_ALPHA, ONE_MINUS_SOURCE_ALPHA) */
/* Sets the shared attributes up: the texture units, the clears, the texture coordinate sources
   and matrix states, the colour masks and blending, a unit-square geometry seen through an
   orthographic camera, and the stencil and cull states. */
extern "C" void func_00224CF0() {
    D_00473EB0->_unknown0C = 2;
    D_00473EB0->_unknown18 = true;
    D_00473EB0->_unknown14 = -1;
    D_00473EB0->_unknown24 = 1;
    D_00473EC8->setCachedUnitID(0);
    D_00473EC8->setEnabled(true);
    D_00473ED8->setCachedUnitID(1);
    D_00473ED8->setEnabled(true);
    D_00473EE0->setCachedUnitID(2);
    D_00473EE0->setEnabled(true);
    D_00473EE8->setCachedUnitID(3);
    D_00473EE8->setEnabled(true);
    D_00473EF0->setCachedUnitID(4);
    D_00473EF0->setEnabled(true);
    D_00473ED0->setCachedUnitID(0);
    D_00473ED0->setEnabled(false);
    D_00473EB8->setEnabled(false);
    igClearAttr* clear = D_00473EC0;
    clear->_depth = 1.0;
    clear->_depthF = 1.0f;
    D_00473EC0->_clearMode = 2;
    igVec4f white(1.0f, 1.0f, 1.0f, 1.0f);
    clear = D_00473F00;
    clear->_color = white;
    clear->_colorPacked = func_001DC8D0(&white, 1);
    D_00473F00->_clearMode = 3;
    D_00473F08->setMode(IG_GFX_TEXTURE_COORD_SOURCE_CAMERA_SPACE_POSITION_WITH_COLOR_PS2);
    D_00473F08->setCachedUnitID(0);
    D_00473F10->setMode(IG_GFX_TEXTURE_COORD_SOURCE_CAMERA_SPACE_POSITION);
    D_00473F10->setCachedUnitID(0);
    D_00473F18->setMode(IG_GFX_TEXTURE_COORD_SOURCE_CAMERA_SPACE_POSITION);
    D_00473F18->setCachedUnitID(1);
    D_00473F20->setMode(IG_GFX_TEXTURE_COORD_SOURCE_CAMERA_SPACE_POSITION);
    D_00473F20->setCachedUnitID(2);
    D_00473F28->setEnabled(true);
    D_00473F28->setCachedUnitID(0);
    D_00473F30->setEnabled(true);
    D_00473F30->setCachedUnitID(1);
    D_00473F38->setEnabled(true);
    D_00473F38->setCachedUnitID(2);
    D_00473F40->vfunc78(false, false, false, false);
    D_00473F48->vfunc78(false, false, false, true);
    D_00473F50->vfunc78(true, true, true, false);
    D_00473F58->setEnabled(false);
    D_00473FA8->setEnabled(true);
    D_00473FB0->setSrc(IG_GFX_BLENDING_FUNCTION_SOURCE_ALPHA);
    D_00473FB0->setDst(IG_GFX_BLENDING_FUNCTION_ONE_MINUS_SOURCE_ALPHA);
    D_00473EF8->_mode = 2;
    D_00473EF8->setCachedUnitID(0);
    {
        igRef<igGeometryAttr> square = func_00224B80();
        igObjectList* list = D_00473F60->_attributes;
        int n = list->_count;
        for (int j = 0; j < n; j++) {
            igObject* item = ((igObject**)list->_data)[j];
            if (item) {
                igObjectRef::release(item);
            }
        }
        int m = list->_count;
        for (int k = 0; k < m; k++) {
            ((igObject**)list->_data)[k] = NULL;
        }
        list->_count = 0;
        func_00161B00(D_00473F60->_attributes, square);
        func_001DAA00(&D_00473F68->_m, -1.0f, 1.0f, -1.0f, 1.0f, -5.0f, 5.0f);
        igVec3f eye;
        igVec3f center;
        igVec3f up;
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        center.x = 0.0f;
        center.y = 0.0f;
        center.z = 0.0f;
        eye.x = 0.0f;
        eye.y = 0.0f;
        eye.z = 5.0f;
        func_001DACB0(&D_00473F70->_m, &eye, &center, &up);
    }
    D_00473F80->setEnabled(false);
    D_00473F78->setEnabled(false);
    igVec4f black(0.0f, 0.0f, 0.0f, 1.0f);
    D_00473F88->setColor(black);
    D_00473FA0->setEnabled(true);
    D_00473F98->setFunc(IG_GFX_STENCIL_FUNCTION_EQUAL);
    D_00473F98->setRefVal(0);
    D_00473F90->setMode(IG_GFX_CULL_FACE_MODE_FRONT);
    D_00473F90->setEnabled(true);
}

/* type4. A view of the counted object at the projector node's 0xA8 (class unknown): a word at
   0x0C (3), counted refs to the shared UnkProjectorSetup (0x10), the node's image (0x14) and
   texture (0x18), words 0x1C..0x28 (0) and a size at 0x2C/0x30 (func_002253A0). */
struct UnkProjectorImageSetup : public igObject {
    void setSetup(UnkProjectorSetup* setup) { _setup = setup; }
    void setImage(igImage* image) { _image = image; }
    void setTexture(igTextureAttr* texture) { _texture = texture; }
    unsigned char _unknown08[0x4];
    int _unknown0C; /* 0x0C (3) */
    igRef<UnkProjectorSetup> _setup; /* 0x10 (D_00473EB0) */
    igRef<igImage> _image; /* 0x14 */
    igRef<igTextureAttr> _texture; /* 0x18 */
    int _unknown1C; /* 0x1C (0) */
    int _unknown20; /* 0x20 (0) */
    int _unknown24; /* 0x24 (0) */
    int _unknown28; /* 0x28 (0) */
    int _width; /* 0x2C */
    int _height; /* 0x30 */
};

/* A local view of the projector node class whose meta is D_00472CD8 (traversal callback
   func_0020B1A0, which calls func_00225DF0 on it). */
struct UnkProjectorNode {
    unsigned char _unknown00[0x1C];
    igNodeList* _childList; /* 0x1C (traversed by func_00225DF0) */
    bool _initialized; /* 0x20 (func_00225DF0 builds the shared attributes once) */
    unsigned char _unknown21[0x3];
    igVec3f _position; /* 0x24 */
    igVec3f _direction; /* 0x30 */
    float _fov; /* 0x3C (degrees, halved) */
    float _near; /* 0x40 */
    float _far; /* 0x44 */
    igVec3f _up; /* 0x48 */
    igNodeList* _casterList; /* 0x54 (drawn into the shadow pass by func_00225DF0) */
    unsigned char _unknown58[0x4];
    igModelViewMatrixAttr* _viewAttr; /* 0x5C */
    igProjectionMatrixAttr* _projectionAttr; /* 0x60 */
    igTextureMatrixAttr* _textureMatrix; /* 0x64 */
    igTextureMatrixAttr* _textureMatrix68; /* 0x68 (projective, unit 0, func_002253A0) */
    float _depthOffset; /* 0x6C */
    igVec4f _unknown70; /* 0x70 */
    int _width; /* 0x80 (the render texture's, func_002253A0) */
    int _height; /* 0x84 */
    int _format; /* 0x88 (indexes the image formats at D_0043AA80) */
    bool _drawCasters; /* 0x8C */
    unsigned char _unknown8D[0x3];
    igRef<UnkProjectorSetup> _setup; /* 0x90 */
    igRef<UnkProjectorSetupAttr> _attr94; /* 0x94 */
    igRef<igTextureAttr> _texture; /* 0x98 */
    igTextureBindAttr* _attr9C; /* 0x9C (unit 0) */
    igTextureBindAttr* _bindA0; /* 0xA0 (unit 1) */
    igTextureBindAttr* _bindA4; /* 0xA4 (unit 2) */
    igRef<UnkProjectorImageSetup> _imageSetup; /* 0xA8 */
    igRef<igImage> _image; /* 0xAC */
    igViewportAttr* _attrB0; /* 0xB0 (the whole texture) */
    unsigned char _unknownB4[0x4];
    igTextureBindAttr* _bindB8; /* 0xB8 (unit 1, no texture) */
    unsigned char _unknownBC[0x4];
    UnkTransformSource* _source; /* 0xC0 */
    igTexGenMatrixAttr* _texGen0; /* 0xC4 */
    igTexGenMatrixAttr* _texGen1; /* 0xC8 */
    igColorAttr* _colorAttr; /* 0xCC */
    bool _orthographic; /* 0xD0 */
    float _right; /* 0xD4 */
    float _left; /* 0xD8 */
    float _top; /* 0xDC */
    float _bottom; /* 0xE0 */
    igViewportAttr* _attrE4; /* 0xE4 (inside a one-pixel border, func_002253A0) */
};

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002253A0);

extern "C" void func_001DACB0(igMatrix44f* m, const igVec3f* eye, const igVec3f* center, const igVec3f* up);
extern "C" void func_001DAA00(igMatrix44f* matrix, float left, float right, float bottom, float top,
                              float nearZ, float farZ);
extern "C" void func_001DAB70(igMatrix44f* matrix, float fovX, float fovY, float aspect, float nearZ,
                              float farZ);
extern igMetaField* igTextureMatrixAttr_k_m;
extern igMetaField* igTexGenMatrixAttr_km;
extern const igMatrix44f D_004371A0;
/* Copies the source's position, direction and field of view, builds the view and projection
   matrices into the two attributes, the texture matrix base * view * projection * bias, and
   the two texture-generation matrices with a depth ramp over near..far. */
extern "C" void func_002258B0(UnkProjectorNode* node, const igMatrix44f* base) {
    if (node->_source) {
        node->_position = node->_source->_position;
        node->_direction = node->_source->_direction;
        node->_fov = node->_source->_scale;
    }
    igVec3f center;
    center.x = node->_position.x + node->_direction.x;
    center.y = node->_position.y + node->_direction.y;
    center.z = node->_position.z + node->_direction.z;
    float view[4][4];
    func_001DACB0((igMatrix44f*)view, &node->_position, &center, &node->_up);
    float projection[4][4];
    if (node->_orthographic) {
        func_001DAA00((igMatrix44f*)projection, node->_bottom, node->_top, node->_left, node->_right, node->_near, node->_far);
    } else {
        float fov = 0.017453292f * (2.0f * node->_fov);
        func_001DAB70((igMatrix44f*)projection, fov, fov, 1.0f, node->_near, node->_far);
    }
    node->_viewAttr->setM(*(igMatrix44f*)view);
    node->_projectionAttr->setM(*(igMatrix44f*)projection);
    igMatrix44f* texture = (igMatrix44f*)((char*)node->_textureMatrix + igTextureMatrixAttr_k_m->_offset);
    func_001D9F90(texture, base);
    func_001D9B90(texture, texture, (igMatrix44f*)view);
    func_001D9B90(texture, texture, (igMatrix44f*)projection);
    igMatrix44f bias;
    igVec3f scale;
    scale.x = 0.5f;
    scale.y = -0.5f;
    scale.z = 0.0f;
    func_001DA220(&bias, &scale);
    igVec3f translation;
    translation.x = 0.5f;
    translation.y = 0.5f;
    translation.z = 0.0f;
    func_001DA0B0(&bias, &translation);
    func_001D9B90(texture, texture, &bias);
    igMatrix44f* gen0 = (igMatrix44f*)((char*)node->_texGen0 + igTexGenMatrixAttr_km->_offset);
    igMatrix44f* gen1 = (igMatrix44f*)((char*)node->_texGen1 + igTexGenMatrixAttr_km->_offset);
    func_001D9F90(gen1, base);
    func_001D9B90(gen1, gen1, (igMatrix44f*)view);
    float range = node->_far - node->_near;
    igMatrix44f depth(D_004371A0);
    depth.m[2][3] = 128.0f / range;
    depth.m[3][3] = 128.0f + 128.0f * (node->_depthOffset + node->_near) / range;
    func_001D9B90(gen1, gen1, &depth);
    depth.m[2][3] = -128.0f / range;
    depth.m[3][3] = 128.0f * -node->_near / range;
    func_001D9F90(gen0, &depth);
}

extern igTraversalFunctionList* D_00473EA0;
extern igTraversalFunctionList* D_00473EA8;
extern "C" void func_00160A30(igObject* object, igObject* source, int mode);

/* A class and the traversal function registered for it and its subclasses (alch332). */
struct UnkMetaFunction {
    igMetaObject* meta;
    igTraversalFunction function;
};

/* Builds the two function tables in D_00473EA0 and D_00473EA8 from copies of the compile
   traversal's table: the first runs the group traversal (func_0022ED40) on the light state
   set and every shader class, the second on the multi-texture shader and two other shader
   classes, with func_0020B760 for the environment-map shader. */
extern "C" void func_00225B90() {
    func_00160A30(D_00473EA0, D_00473CB0, 1);
    func_00160A30(D_00473EA8, D_00473CB0, 1);
    int count;
    int j;
    igMetaObject* metas[7];
    new (metas) igMetaObject*[7]();
    metas[0] = igLightStateSet::_Meta;
    metas[1] = igEnvironmentMapShader2::_Meta;
    metas[2] = igMultiTextureShader::_Meta;
    metas[3] = D_00473560;
    metas[4] = D_004735B0;
    metas[5] = igShader::_Meta;
    metas[6] = igShader2::_Meta;
    for (int i = 0; i < 7; i++) {
        count = func_0015DFD0(metas[i]);
        for (j = 0; j < count; j++) {
            func_0022EC60(D_00473EA0, func_0015DF00(metas[i], j), func_0022ED40);
        }
    }
    UnkMetaFunction pairs[4] = {{igMultiTextureShader::_Meta, func_0022ED40},
                                {D_00473560, func_0022ED40},
                                {D_004735B0, func_0022ED40},
                                {igEnvironmentMapShader2::_Meta, (igTraversalFunction)func_0020B760}};
    for (int k = 0; k < 4; k++) {
        count = func_0015DFD0(pairs[k].meta);
        for (j = 0; j < count; j++) {
            func_0022EC60(D_00473EA8, func_0015DF00(pairs[k].meta, j), pairs[k].function);
        }
    }
}


/* Stores v at 0x70 and sets the colour attribute to black with v's fourth component as alpha. */
extern "C" void func_00225D90(UnkProjectorNode* node, const igVec4f* v) {
    node->_unknown70 = *v;
    igVec4f color(0.0f, 0.0f, 0.0f, v->w);
    node->_colorAttr->setColor(color);
}

#ifdef NON_MATCHING
extern "C" void func_00224CF0();
extern "C" void func_002253A0(UnkProjectorNode* node);

/* Draws a projector node: builds the module's shared attributes on first use, updates the
   projection (func_002258B0), draws the caster list into the shadow pass when enabled, then the
   children and the shared geometry D_00473F60 twice with the module's attributes pushed, under
   the D_00473EA0/D_00473EA8 function tables. */
extern "C" void func_00225DF0(UnkProjectorNode* node, igCommonTraversal* traversal) {
    if (!node->_initialized) {
        func_00224CF0();
        func_002253A0(node);
        func_00225B90();
        node->_initialized = true;
    }
    func_002258B0(node, &traversal->_viewMatInv);
    igTraversalFunctionList* saved = D_00473CB0;
    D_00473CB0 = D_00473EA0;
    if (node->_drawCasters) {
        igAttrStackManager* stack = traversal->_attrStack;
        func_0022AB20(traversal->_sorter, 0, 1);
        func_00201D50(stack, node->_attr94);
        func_00201D50(stack, node->_attrB0);
        func_002280E0(traversal->_sorter, D_00473F00, stack);
        func_00201E30(stack, node->_attrB0);
        func_00201D50(stack, D_00473F90);
        func_00201D50(stack, D_00473EB8);
        func_00201D50(stack, D_00473ED0);
        func_00201D50(stack, D_00473F08);
        func_00201D50(stack, node->_texGen0);
        func_00201D50(stack, D_00473F58);
        func_00201A90(stack, node->_viewAttr);
        func_00201A90(stack, node->_projectionAttr);
        func_00201A90(stack, node->_attrE4);
        int count = node->_casterList->_count;
        for (int i = 0; i < count; i++) {
            func_0022EA60(traversal, ((igNode**)node->_casterList->_data)[i]);
        }
        func_00201B60(stack, node->_attrE4);
        func_00201B60(stack, node->_projectionAttr);
        func_00201B60(stack, node->_viewAttr);
        func_00201E30(stack, D_00473F58);
        func_00201E30(stack, node->_texGen0);
        func_00201E30(stack, D_00473F08);
        func_00201E30(stack, D_00473ED0);
        func_00201E30(stack, D_00473EB8);
        func_00201E30(stack, D_00473F90);
        func_00201E30(stack, node->_attr94);
        func_0022AC30(traversal->_sorter);
    }
    D_00473CB0 = D_00473EA8;
    igAttrStackManager* stack = traversal->_attrStack;
    func_0022AB20(traversal->_sorter, 0, 0);
    int count = node->_childList ? node->_childList->_count : 0;
    for (int i = 0; i < count; i++) {
        func_0022EA60(traversal, ((igNode**)node->_childList->_data)[i]);
    }
    func_00201D50(stack, D_00473F58);
    func_00201D50(stack, D_00473F80);
    func_00201D50(stack, D_00473EB8);
    func_00201D50(stack, D_00473F48);
    func_00201D50(stack, D_00473F88);
    {
        igAttrStackManager* manager = traversal->_attrStack;
        func_00201D50(manager, D_00473F68);
        func_00201D50(manager, D_00473F70);
        func_00201D50(manager, D_00473F78);
        func_00201D50(manager, D_00473ED0);
        func_00229CC0(traversal->_sorter, D_00473F60, manager);
        func_00201E30(manager, D_00473ED0);
        func_00201E30(manager, D_00473F78);
        func_00201E30(manager, D_00473F70);
        func_00201E30(manager, D_00473F68);
    }
    func_00201E30(stack, D_00473F88);
    igTraversalFunctionList* previous = D_00473CB0;
    D_00473CB0 = D_00473EA0;
    func_00201D50(stack, D_00473EC8);
    func_00201D50(stack, D_00473EF8);
    func_00201D50(stack, node->_attr9C);
    func_00201D50(stack, D_00473F08);
    func_00201D50(stack, node->_textureMatrix);
    func_00201D50(stack, D_00473F28);
    func_00201D50(stack, node->_texGen1);
    int children = node->_childList ? node->_childList->_count : 0;
    for (int j = 0; j < children; j++) {
        func_0022EA60(traversal, ((igNode**)node->_childList->_data)[j]);
    }
    func_00201E30(stack, node->_texGen1);
    func_00201E30(stack, D_00473F28);
    func_00201E30(stack, node->_textureMatrix);
    func_00201E30(stack, D_00473F08);
    func_00201E30(stack, node->_attr9C);
    func_00201E30(stack, D_00473EF8);
    func_00201E30(stack, D_00473EC8);
    func_00201E30(stack, D_00473F48);
    func_00201D50(stack, D_00473F50);
    func_00201D50(stack, D_00473FA0);
    func_00201D50(stack, D_00473F98);
    func_00201D50(stack, node->_colorAttr);
    func_00201D50(stack, D_00473FA8);
    func_00201D50(stack, D_00473FB0);
    {
        igAttrStackManager* manager = traversal->_attrStack;
        func_00201D50(manager, D_00473F68);
        func_00201D50(manager, D_00473F70);
        func_00201D50(manager, D_00473F78);
        func_00201D50(manager, D_00473ED0);
        func_00229CC0(traversal->_sorter, D_00473F60, manager);
        func_00201E30(manager, D_00473ED0);
        func_00201E30(manager, D_00473F78);
        func_00201E30(manager, D_00473F70);
        func_00201E30(manager, D_00473F68);
    }
    func_00201E30(stack, D_00473FB0);
    func_00201E30(stack, D_00473FA8);
    func_00201E30(stack, node->_colorAttr);
    func_00201E30(stack, D_00473F98);
    func_00201E30(stack, D_00473FA0);
    func_00201E30(stack, D_00473F50);
    func_00201E30(stack, D_00473EB8);
    func_00201E30(stack, D_00473F58);
    func_00201E30(stack, D_00473F80);
    D_00473CB0 = previous;
    func_0022AC30(traversal->_sorter);
    D_00473CB0 = saved;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00225DF0);
#endif

extern const char D_0043AA90[]; /* "maxLightStateCount" */
extern const char D_0043AAB0[]; /* "disableBumpDotProduct" */
extern int D_003F6940;
extern bool D_0046EA70;
extern "C" bool func_00166100(igRegistry* registry, int section, const char* name, int* value, int defaultValue, int a);

/* The maximum light state count, read from the registry (section 7) on first use together with
   disableBumpDotProduct. */
extern "C" int func_00226460() {
    if (D_003F6940 == -1) {
        igRegistry* registry = D_00470908->_registry;
        func_00166100(registry, 7, D_0043AA90, &D_003F6940, 0x100, 1);
        func_001668A0(registry, 7, D_0043AAB0, &D_0046EA70, false, 1);
    }
    return D_003F6940;
}


extern "C" int func_002264F0(igMetaObject* meta) {
    if (meta == igLightAttr::_Meta) {
        return 1;
    }
    if (meta == igLightStateAttr::_Meta) {
        return func_00226460();
    }
    return 0;
}

/* Slot 0x50: returns igTransformSource's meta object. */
igMetaObject* igTransformSource::getMeta() {
    return _Meta;
}

void igShader::vfunc20(int arg) {
    igGroup::vfunc20(arg);
    if (!arg) {
        func_00202750(_passMask);
    }
}

/* The attribute at index in one pass of a shader. */
extern "C" igAttr* func_00226590(igShader* shader, int pass, int index) {
    igAttrList* list = ((igAttrList**)shader->_attrLists->_data)[pass];
    return ((igAttr**)list->_data)[index];
}

extern "C" igMatrix44f* func_002265C0(igShader* shader, int pass) {
    return (igMatrix44f*)shader->_transformList->_data + pass;
}

extern "C" igModelViewMatrixAttr* func_002265E0(igShader* shader, int pass) {
    return ((igModelViewMatrixAttr**)shader->_mvmList->_data)[pass];
}

extern "C" bool func_00226600(igShader* shader, unsigned int pass) {
    return (((unsigned int*)shader->_passMask->_data)[pass >> 5] & (1 << (pass & 31))) != 0;
}

void igShader::vfunc74() {
    for (int i = 0; i < _attrLists->getCount(); i++) {
        igRef<igAttrList> list = ((igAttrList**)_attrLists->_data)[i];
        unsigned int count = list->getCount();
        for (unsigned int j = 0; j < count; j++) {
            ((igAttr**)list->_data)[j]->vfunc68();
        }
    }
}

void igShader2::vfunc20(int arg) {
    igGroup::vfunc20(arg);
    vfunc74();
}

bool igShader2::getIsTransparent() {
    return _isTransparent;
}

void igShader2::setUseRenderPackage(bool useRenderPackage) {
    _useRenderPackage = useRenderPackage;
}

bool igShader2::getUseRenderPackage() {
    return _useRenderPackage;
}

void igShader2::vfunc74() {
    _configured = false;
}

bool igShader2::vfunc8C() {
    return !_configured;
}

#ifdef NON_MATCHING
/* hand: alch159. Sets the pass count of the three per-pass lists and releases and clears the new child-list
   slots. NON_MATCHING: the target's loop entry test sits after the body as its own block (row). */
void igShaderData::vfunc54(int count) {
    func_00161BB0(_attrPushLists, count);
    func_00161BB0(_attrPopLists, count);
    int oldCount = _childLists->_count;
    func_00161BB0(_childLists, count);
    for (int i = oldCount; i < count; i++) {
        igNodeListList* lists = _childLists;
        igObject* object = ((igObject**)lists->_data)[i];
        if (object) {
            igObjectRef::release(object);
        }
        if (lists->_count != 0 && i >= 0 && i < lists->_count) {
            ((igObject**)lists->_data)[i] = NULL;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc54__12igShaderDataFi);
#endif

void igShaderData::vfunc58(igObject* push, igObject* pop, igObject* child) {
    func_00161B00(_attrPushLists, push);
    func_00161B00(_attrPopLists, pop);
    func_00161B00(_childLists, child);
}

/* Empties the push, pop and child lists (releasing their entries) and drops the data pumps. */
void igShaderData::vfunc5C() {
    {
        igObjectList* list = (igObjectList*)_attrPushLists._ptr;
        int count = list->_count;
        for (int i = 0; i < count; i++) {
            igObject* object = ((igObject**)list->_data)[i];
            if (object) {
                igObjectRef::release(object);
            }
        }
        int n = list->_count;
        for (int j = 0; j < n; j++) {
            ((igObject**)list->_data)[j] = NULL;
        }
        list->_count = 0;
    }
    {
        igObjectList* list = (igObjectList*)_attrPopLists._ptr;
        int count = list->_count;
        for (int i = 0; i < count; i++) {
            igObject* object = ((igObject**)list->_data)[i];
            if (object) {
                igObjectRef::release(object);
            }
        }
        int n = list->_count;
        for (int j = 0; j < n; j++) {
            ((igObject**)list->_data)[j] = NULL;
        }
        list->_count = 0;
    }
    {
        igObjectList* list = (igObjectList*)_childLists._ptr;
        int count = list->_count;
        for (int i = 0; i < count; i++) {
            igObject* object = ((igObject**)list->_data)[i];
            if (object) {
                igObjectRef::release(object);
            }
        }
        int n = list->_count;
        for (int j = 0; j < n; j++) {
            ((igObject**)list->_data)[j] = NULL;
        }
        list->_count = 0;
    }
    _dataPumps = NULL;
}

/* Sets the attribute push list at index (counted). */
extern "C" void func_00226B50(igShaderData* data, int index, igAttrList* list) {
    igAttrListList* lists = data->_attrPushLists;
    if (list) {
        igObjectRef::addRef(list);
    }
    igObject* old = ((igObject**)lists->_data)[index];
    if (old) {
        igObjectRef::release(old);
    }
    if (lists->_count != 0 && index >= 0 && index < lists->_count) {
        ((igObject**)lists->_data)[index] = list;
    }
}

/* Sets the attribute pop list at index (counted). */
extern "C" void func_00226C10(igShaderData* data, int index, igAttrList* list) {
    igAttrListList* lists = data->_attrPopLists;
    if (list) {
        igObjectRef::addRef(list);
    }
    igObject* old = ((igObject**)lists->_data)[index];
    if (old) {
        igObjectRef::release(old);
    }
    if (lists->_count != 0 && index >= 0 && index < lists->_count) {
        ((igObject**)lists->_data)[index] = list;
    }
}

/* Sets the child list at index (counted). */
extern "C" void func_00226CD0(igShaderData* data, int index, igNodeList* list) {
    igNodeListList* lists = data->_childLists;
    if (list) {
        igObjectRef::addRef(list);
    }
    igObject* old = ((igObject**)lists->_data)[index];
    if (old) {
        igObjectRef::release(old);
    }
    if (lists->_count != 0 && index >= 0 && index < lists->_count) {
        ((igObject**)lists->_data)[index] = list;
    }
}

void igShaderData::vfunc40() {
    igObject::vfunc40();
    if (_attrPushLists->_count != _childLists->_count) {
        func_00161BB0(_childLists, _attrPushLists->_count);
        func_00161A50(_childLists);
    }
}

bool igShaderFactory::vfunc54(igSimpleShader* shader, igShaderData* data, void* arg) {
    igShaderData* shaderData = shader->_shaderData;
    igRef<igAttrList> list(igAttrList::instantiateFromPool(func_00160E30(this)), igTakeOver);
    shaderData->vfunc5C();
    shaderData->vfunc58(list, list, NULL);
    shader->vfunc74();
    return true;
}

igRef<igStringObj> igShaderFactory::vfunc58(const char* name) {
    return NULL;
}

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

void func_00226F10() {
    igShaderFactoryList::registerClass();
    igRef<igShaderInfo> info(igShaderInfo::instantiateFromPool(func_001523F0()), igTakeOver);
    ig_named_object_set_name(info, D_0043AAD0);
    func_0013B8E0(func_00168110(D_00470910, D_0042B208), info);
}

void func_00226FE0() {
    func_0013B7C0(func_00168110(D_00470910, D_0042B208), D_0043AAD0);
}

bool igShaderInfo::vfunc54(igIGBFile* file, igObject* object) {
    igShaderFactoryList* list = _factoryList;
    int index = list->find((igShaderFactory*)object);
    if (index == -1) {
        return false;
    }
    igShaderFactory* factory = ((igShaderFactory**)_factoryList->_data)[index];
    if (factory->_fileCachingMode == igShaderFactory::PERSISTENT_CACHE) {
        return false;
    }
    func_00145B40(file, this, factory->_name._string ? factory->_name._string : D_0042F108, object);
    return true;
}

igObject* igShaderInfo::vfunc58(const char* name) {
    igObject* found = func_00161F90(_factoryList, igNamedObject_k_name, name);
    if (found) {
        return found;
    }
    return func_00161F90(_factoryList, igNamedObject_k_name, D_0043AAC8);
}

bool igShaderProcessor::vfunc58(igSimpleShader* shader, void* arg) {
    return shader->_shaderData->_attrPushLists->_count > 0;
}

#ifdef NON_MATCHING
extern "C" void func_00201EF0(igAttrStackManager* manager, igAttrStack* stack, int index);
int igShaderProcessor::vfunc60(igSimpleShader* shader, igTraversal* traversal) {
    igAttrStackManager* manager;
    igShaderData* data;
    igBitMask* mask;
    bool done;
    int passCount;
    int i;
    manager = ((igCommonTraversal*)traversal)->_attrStack;
    done = false;
    data = shader->_shaderData;
    mask = shader->_passMask;
    passCount = data->_attrPushLists->_count;
    for (i = 0; i < passCount && !done; i++) {
        igAttrList* pushList = ((igAttrList**)data->_attrPushLists->_data)[i];
        int pushCount = pushList->_count;
        for (int j = 0; j < pushCount; j++) {
            igAttr* attr = ((igAttr**)pushList->_data)[j];
            int index = attr->_cachedUnitID + manager->_attrStackIndexTable[attr->_cachedAttrIndex];
            igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[index];
            if (stack->_cachedOverride < 0) {
                stack->_cachedOverride = stack->_count;
            }
            stack->push(attr);
            func_00201EF0(manager, stack, index);
        }
        if (((unsigned int*)mask->_data)[(unsigned int)i >> 5] & (1 << (i & 31))) {
            igNodeList* children = ((igNodeList**)data->_childLists->_data)[i];
            if (children == NULL) {
                if (func_0022ED40(traversal, shader) == 2) {
                    done = true;
                }
            } else {
                for (int k = 0; k < children->_count; k++) {
                    if (func_0022EA60(traversal, ((igNode**)children->_data)[k]) == 2) {
                        done = true;
                        break;
                    }
                }
            }
        }
        igAttrList* popList = ((igAttrList**)data->_attrPopLists->_data)[i];
        for (int k = popList->_count - 1; k >= 0; k--) {
            igAttr* attr = ((igAttr**)popList->_data)[k];
            int index = attr->_cachedUnitID + manager->_attrStackIndexTable[attr->_cachedAttrIndex];
            igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[index];
            int last = stack->_count - 1;
            igAttr* top = ((igAttr**)stack->_data)[last];
            if (stack->_popProc && top == attr) {
                ((void (*)(igAttr*, void*))stack->_popProc)(top, manager->_popProcData);
            }
            stack->_count--;
            if (stack->_count == stack->_cachedOverride) {
                stack->_cachedOverride = -1;
            }
            func_00201EF0(manager, stack, index);
        }
    }
    return done ? 2 : 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc60__17igShaderProcessorFP14igSimpleShaderP11igTraversal);
#endif

extern "C" void func_002277B0(igSimpleShader* shader, int pass, int enable);

/* Configures the shader through its processor; on success makes the pass mask cover every
   push list and builds a data pump manager for the shader data's pumps. */
bool igSimpleShader::vfunc90(void* arg) {
    _dataPumpManager = NULL;
    _configured = _processor->vfunc58(this, arg);
    if (_configured) {
        int count = _shaderData->_attrPushLists->_count;
        if ((int)_passMask->_bitCount < count) {
            func_002277B0(this, count - 1, 1);
        }
        if (_shaderData->_dataPumps) {
            if (_shaderData->_dataPumps->getDataPumpList()->_count > 0) {
                _dataPumpManager.instantiate(func_00160E30(this));
                _dataPumpManager->addInfo(_shaderData->_dataPumps);
            }
        }
    }
    return _configured;
}

void igSimpleShader::vfunc94(igTraversal* traversal) {
    igDataPumpManager* manager = _dataPumpManager;
    if (manager) {
        manager->update(traversal->vfunc60());
    }
    _processor->vfunc5C(this, traversal);
}

void igShaderProcessor::vfunc5C(igSimpleShader* shader, igTraversal* traversal) {
}

int igSimpleShader::vfunc98(igTraversal* traversal) {
    return _processor->vfunc60(this, traversal);
}

void igSimpleShader::vfuncA8(igShaderData* shaderData) {
    _shaderData = shaderData;
}

void igSimpleShader::vfuncAC(igShaderProcessor* processor) {
    _processor = processor;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002277B0);

extern "C" void func_001D9B10(igMatrix44f* out, const igMatrix44f* a, const igMatrix44f* b);
void igSkeleton::vfunc54(igCommonTraversal* traversal, igActor* actor, igMatrix44f* localPose, igMatrix44f* boneCache, igMatrix44f* blendCache, igAnimationModifierList* modifiers) {
    int i;
    igMatrix44f* inv;
    int j;
    igSkeletonBoneInfo* bone;
    igMatrix44f* world;
    int count = vfunc58();
    inv = _invJointArray;
    int modifierCount;
    if (modifiers == NULL || (modifierCount = modifiers->_count) == 0) {
        for (i = 1; i < count; i++) {
            bone = _boneInfoList->get(i);
            if (bone->_parentIdx == 0) {
                world = &boneCache[i];
                func_001D9F90(world, &localPose[i]);
            } else {
                world = &boneCache[i];
                func_001D9B10(world, &localPose[i], &boneCache[bone->_parentIdx]);
            }
            if (bone->_bmIdx != -1) {
                func_001D9B10(&blendCache[bone->_bmIdx], inv, world);
                inv++;
            }
        }
    } else {
        for (i = 1; i < count; i++) {
            bone = _boneInfoList->get(i);
            igMatrix44f m(localPose[i]);
            for (j = 0; j < modifierCount; j++) {
                igAnimationModifier* modifier = ((igAnimationModifier**)modifiers->_data)[j];
                if (i == modifier->_boneIndex) {
                    modifier->_transform->vfunc94(traversal->vfunc60());
                    igMatrix44f* tm = &modifier->_transform->_m;
                    if (modifier->_type == igAnimationModifier::kOverride) {
                        func_001D9F90(&m, tm);
                    }
                    if (modifier->_type == igAnimationModifier::kOverrideOrientation) {
                        igVec3f translation;
                        func_001DA0D0(&m, &translation);
                        func_001D9F90(&m, tm);
                        func_001DA0B0(&m, &translation);
                    } else if (modifier->_type == igAnimationModifier::kPre) {
                        func_001D9D70(&m, tm);
                    } else if (modifier->_type == igAnimationModifier::kPost) {
                        func_001D9B90(&m, &m, tm);
                    }
                }
            }
            if (bone->_parentIdx != 0) {
                world = &boneCache[i];
                func_001D9B90(world, &m, &boneCache[bone->_parentIdx]);
            } else {
                world = &boneCache[i];
                func_001D9F90(world, &m);
            }
            if (bone->_bmIdx != -1) {
                func_001D9B90(&blendCache[bone->_bmIdx], inv, world);
                inv++;
            }
        }
    }
}

int igSkeleton::vfunc58() {
    return _boneInfoList->_count;
}

int igSkeleton::vfunc64(const char* name) {
    int i;
    for (i = 0; i < _boneInfoList->_count; i++) {
        const char* boneName = ((igSkeletonBoneInfo**)_boneInfoList->_data)[i]->_name._string;
        if (strcasecmp(boneName ? boneName : D_0042F108, name) == 0) {
            return i;
        }
    }
    return -1;
}

int igSkeleton::vfunc6C(int index, int* iterator) {
    while (*iterator < vfunc58()) {
        igSkeletonBoneInfo* bone = ((igSkeletonBoneInfo**)_boneInfoList->_data)[*iterator];
        (*iterator)++;
        if (bone->_parentIdx == index) {
            return *iterator - 1;
        }
    }
    return -1;
}

int igSkeleton::vfunc74(int index, int n) {
    int iterator = 0;
    int count = 0;
    int result;
    do {
        result = vfunc6C(index, &iterator);
        if (result != -1 && count == n) {
            return result;
        }
        count++;
    } while (result != -1);
    return -1;
}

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


extern "C" int func_00227E60(igSkin* skin, igTraversal* traversal) {
    int result = 0;
    if (skin->_skinnedGraph) {
        result = func_0022EA60(traversal, skin->_skinnedGraph);
    }
    return result;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00227E90);

/* Replaces the set's attribute list (a counted reference). */
void igAttrSet::vfunc8C(igAttrList* attributes) {
    _attributes = attributes;
}

extern "C" int func_00227F90(const void* a, const void* b) {
    igRenderPackage* first = ((igRenderPackage**)D_00473FB8->_data)[*(const int*)a];
    igRenderPackage* second = ((igRenderPackage**)D_00473FB8->_data)[*(const int*)b];
    return second->_distance - first->_distance > 0.0f ? 1 : -1;
}

extern "C" int func_00227FF0(const void* a, const void* b) {
    igRenderPackage* first = ((igRenderPackage**)D_00473FB8->_data)[*(const int*)a];
    igRenderPackage* second = ((igRenderPackage**)D_00473FB8->_data)[*(const int*)b];
    return ((char*)first->_sortingCache - (char*)second->_sortingCache) / 12;
}

extern "C" int func_00228050(const void* a, const void* b) {
    igRenderPackage* second;
    igRenderPackage* first;
    first = ((igRenderPackage**)D_00473FB8->_data)[*(const int*)a];
    second = ((igRenderPackage**)D_00473FB8->_data)[*(const int*)b];
    int order = ((char*)second->_sortingCache - (char*)first->_sortingCache) / 12;
    if (order == 0) {
        return order;
    }
    return first->_distance - second->_distance > 0.0f ? 1 : -1;
}

extern "C" void func_00229CC0(igSorter* sorter, igGeometry* geometry, igAttrStackManager* manager);

extern "C" void func_002280E0(igSorter* sorter, igAttr* attr, igAttrStackManager* manager) {
    func_00161B00(sorter->_emptyGeometry->_attributes, attr);
    func_00229CC0(sorter, sorter->_emptyGeometry, manager);
    igAttrList* list = sorter->_emptyGeometry->_attributes;
    int count = list->_count;
    for (int i = 0; i < count; i++) {
        igObject* item = ((igObject**)list->_data)[i];
        if (item) {
            igObjectRef::release(item);
        }
    }
    int n = list->_count;
    for (int j = 0; j < n; j++) {
        ((igObject**)list->_data)[j] = NULL;
    }
    list->_count = 0;
}


extern "C" void func_002281D0(igSorter* sorter, igAttrStackManager* manager) {
    func_00200C80(manager, sorter->_dlist->_contents);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_002281E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00228840);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00228D00);

#ifdef NON_MATCHING
/* hand: alch459 (from alch456's draft). Sorts the opaque package indices by the packages' sorting
   caches (ascending): a bubble sort whose next pass starts one before the first swap of the last. */
extern "C" void func_00228DB0(igSorter* sorter) {
    int start;
    int i;
    int count;
    void* prev;
    void* key;
    igIntList* list;

    count = sorter->_opaquePackageIndices->_count;
    start = 1;
    if (count < 2) {
        return;
    }
    while (start > 0) {
        i = start - 1;
        prev = ((igRenderPackage**)D_00473FB8->_data)[((int*)sorter->_opaquePackageIndices->_data)[i]]->_sortingCache;
        i = start;
        start = 0;
        for (; i < count; i++) {
            list = sorter->_opaquePackageIndices;
            key = ((igRenderPackage**)D_00473FB8->_data)[((int*)list->_data)[i]]->_sortingCache;
            if (key < prev) {
                list->swap(i, i - 1);
                if (start == 0) {
                    start = i >= 2 ? i - 1 : 1;
                }
            }
            prev = key;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00228DB0);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc20__8igSorterFi);

#ifdef NON_MATCHING
extern "C" void qsort(void* base, unsigned int count, unsigned int size, int (*compare)(const void*, const void*));
extern "C" void func_00228D00(igSorter* sorter);
extern "C" void func_00228DB0(igSorter* sorter);
extern "C" void func_002281E0(igSorter* sorter, igRenderPackageList* packages, igIntList* indices,
                              igDisplayListAttr* attrs, igAttrStackManager* manager);
igDisplayListAttr* igSorter::vfunc54(igAttrStackManager* attrStack) {
    if (_outputCreated) {
        return _dlist;
    }
    _outputCreated = true;
    func_002281D0(this, attrStack);
    int opaqueCount = _opaquePackages->_count;
    if ((_mode & 0x70) || opaqueCount != 0) {
        bool same = true;
        if (opaqueCount != _opaquePackageIndices->_count) {
            same = false;
            _opaquePackageIndices->setCount(opaqueCount, 4);
            for (int i = 0; i < opaqueCount; i++) {
                _opaquePackageIndices->set(i, i);
            }
        }
        D_00473FB8 = _opaquePackages;
        int mode = _mode;
        if (mode & 0x20) {
            if (!same) {
                func_00228D00(this);
            } else {
                func_00228DB0(this);
            }
        } else if (mode & 0x10) {
            qsort(_opaquePackageIndices->_data, _opaquePackageIndices->_count, 4, func_00227F90);
        } else if (mode & 0x40) {
            qsort(_opaquePackageIndices->_data, _opaquePackageIndices->_count, 4, func_00228050);
        }
        func_002281E0(this, _opaquePackages, _opaquePackageIndices, _opaqueAttrs, attrStack);
        _dlist->_contents->append(_opaqueAttrs);
    }
    int transpCount = _transpPackages->_count;
    if ((_mode & 0x5) || transpCount != 0) {
        _transpPackageIndices->setCount(transpCount, 4);
        for (int i = 0; i < transpCount; i++) {
            _transpPackageIndices->set(i, i);
        }
        D_00473FB8 = _transpPackages;
        int mode = _mode;
        if (mode & 0x4) {
            qsort(_transpPackageIndices->_data, _transpPackageIndices->_count, 4, func_00227F90);
        } else if (mode & 0x8) {
            qsort(_transpPackageIndices->_data, _transpPackageIndices->_count, 4, func_00227FF0);
        }
        switch (_transparencyDrawMode) {
        case 0:
            func_002281E0(this, _transpPackages, _transpPackageIndices, _transpAttrs, attrStack);
            break;
        case 1:
            _transpAttrs->_contents->append(_depthWriteDisable);
            func_002281E0(this, _transpPackages, _transpPackageIndices, _transpAttrs, attrStack);
            _transpAttrs->_contents->append(((igAttrStack**)attrStack->_attrStacks->_data)
                [attrStack->_attrStackIndexTable[igDepthWriteStateAttr::_Meta->_id]]->_default);
            break;
        case 2: {
            func_002281E0(this, _transpPackages, _transpPackageIndices, _transpAttrs, attrStack);
            if (!igCullFaceAttr::_Meta || !igCullFaceAttr::_Meta->isRegistered()) {
                igCullFaceAttr::registerClass();
            }
            igMetaObject* cullMeta = igCullFaceAttr::_Meta;
            igAttr* cull = NULL;
            int i;
            _tmpAttrs->_count = 0;
            for (i = 0; i < _transpAttrs->_contents->_count; i++) {
                igAttr* attr = ((igAttr**)_transpAttrs->_contents->_data)[i];
                if (attr->getMeta() == cullMeta) {
                    cull = attr;
                    _tmpAttrs->append(attr);
                } else {
                    if (!igGeometrySetAttr::_Meta || !igGeometrySetAttr::_Meta->isRegistered()) {
                        igGeometrySetAttr::registerClass();
                    }
                    if (!ig_object_is_of_type(attr, igGeometrySetAttr::_Meta)) {
                        if (!igGeometryAttr::_Meta || !igGeometryAttr::_Meta->isRegistered()) {
                            igGeometryAttr::registerClass();
                        }
                        if (!ig_object_is_of_type(attr, igGeometryAttr::_Meta)) {
                            _tmpAttrs->append(attr);
                            continue;
                        }
                    }
                    _tmpAttrs->append(_cullFaceFront);
                    _tmpAttrs->append(attr);
                    _tmpAttrs->append(_cullFaceBack);
                    _tmpAttrs->append(attr);
                    if (cull) {
                        _tmpAttrs->append(cull);
                    } else {
                        _tmpAttrs->append(((igAttrStack**)attrStack->_attrStacks->_data)
                            [attrStack->_attrStackIndexTable[cullMeta->_id]]->_default);
                    }
                }
            }
            _transpAttrs->_contents->setCount(_tmpAttrs->_count, 4);
            for (i = 0; i < _tmpAttrs->_count; i++) {
                igAttr* attr = ((igAttr**)_tmpAttrs->_data)[i];
                _transpAttrs->_contents->set(i, attr);
            }
            break;
        }
        }
        _dlist->_contents->append(_transpAttrs);
    }
    func_002281E0(this, _emptyRenderPackageList, _emptyRenderPackageIndices, _lastEmptyRenderPackageAttrs,
                  attrStack);
    _dlist->_contents->append(_lastEmptyRenderPackageAttrs);
    _dlist->_contents->append(((igAttrStack**)attrStack->_attrStacks->_data)
        [attrStack->_attrStackIndexTable[igClearAttr::_Meta->_id]]->_default);
    int firstCount = _firstPackages->_count;
    _firstPackageIndices->setCount(firstCount, 4);
    for (int i = 0; i < firstCount; i++) {
        _firstPackageIndices->set(i, i);
    }
    func_002281E0(this, _firstPackages, _firstPackageIndices, _firstAttrs, attrStack);
    func_002281E0(this, _emptyRenderPackageList, _emptyRenderPackageIndices, _firstEmptyRenderPackageAttrs,
                  attrStack);
    _firstAttrs->_contents->append(_firstEmptyRenderPackageAttrs);
    return _dlist;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc54__8igSorterFP18igAttrStackManager);
#endif

extern "C" void func_00229AA0(igSorter* sorter) {
    igAttr* attr = sorter->_lightAttrs;
    int index = sorter->_dlist->_contents->getCount();
    igNonRefCountedAttrList* list = sorter->_dlist->_contents;
    if (index < list->getCapacity()) {
        list->_count++;
    } else {
        func_0013A480(list, index + 1, sizeof(igAttr*));
    }
    ((igAttr**)list->_data)[index] = attr;
    igAttr* attr2 = sorter->_firstAttrs;
    int index2 = sorter->_dlist->_contents->getCount();
    igNonRefCountedAttrList* list2 = sorter->_dlist->_contents;
    if (index2 < list2->getCapacity()) {
        list2->_count++;
    } else {
        func_0013A480(list2, index2 + 1, sizeof(igAttr*));
    }
    ((igAttr**)list2->_data)[index2] = attr2;
}

/* hand: alch441. Resets the sorter for a new frame: closes the compound package, empties the
   package lists and each pooled package's _theMass, returns the pool's packages, empties the
   attr lists (vfunc68), then func_00229AA0 and the index lists. */
void igSorter::vfunc58() {
    int i;

    if (_isCompoundPackageOpen) {
        _isCompoundPackageOpen = false;
    }
    _outputCreated = false;
    _firstPackages->_count = 0;
    _transpPackages->_count = 0;
    _opaquePackages->_count = 0;
    for (i = 0; i < _renderPackagePool->_count; i++) {
        ((igRenderPackage**)_renderPackagePool->_data)[i]->_theMass->setCount(0, sizeof(igRenderPackage*));
    }
    _renderPackagePool->_freeIndex = 0;
    _firstAttrs->vfunc68();
    _transpAttrs->vfunc68();
    _opaqueAttrs->vfunc68();
    _lastEmptyRenderPackageAttrs->vfunc68();
    _firstEmptyRenderPackageAttrs->vfunc68();
    _lightAttrs->vfunc68();
    _dlist->vfunc68();
    func_00229AA0(this);
    _curList->_count = 0;
    _prevList->_count = 0;
    _cachedPackage = NULL;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00229CC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022A750);

#ifdef NON_MATCHING
/* hand: alch437. Adds the current model-view attribute (NULL on an empty stack), then the
   set's lights, to the sorter's light attribute list (igLightSet's traversal, 0x20A850).
   10 diffs: the append's list and count colours swapped (hard-functions row). */
extern "C" void func_0022AA20(igSorter* sorter, igLightSet* set, igAttrStackManager* manager) {
    igAttrStack* stack = ((igAttrStack**)manager->_attrStacks->_data)[manager->_attrStackIndexTable[igModelViewMatrixAttr::_Meta->_id]];
    igModelViewMatrixAttr* top;
    if (stack->_count == 0) {
        top = NULL;
    } else {
        int last = stack->_count - 1;
        top = ((igModelViewMatrixAttr**)stack->_data)[last];
    }
    sorter->_lightAttrs->_contents->append(top);
    func_0013A8E0(sorter->_lightAttrs->_contents, set->_lights->_count, (const int*)set->_lights->_data);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022AA20);
#endif

/* hand: alch459. Opens igSorter's compound package: counts the nesting and, on the first open,
   records the transparent and first flags, takes a package from the render package pool as
   _compoundPackage and empties its _theMass. */
extern "C" void func_0022AB20(igSorter* sorter, bool transparent, bool first) {
    igRenderPackagePool* pool;
    igRenderPackage* package;

    sorter->_compoundPackageNestCount++;
    if (!sorter->_isCompoundPackageOpen) {
        sorter->_isCompoundPackageOpen = true;
        sorter->_isCompoundPackageTransparent = transparent;
        sorter->_isCompoundPackageFirst = first;
        pool = sorter->_renderPackagePool;
        if (pool->_freeIndex >= pool->_count) {
            func_0022AF20(pool, (igObject* (*)(igMemoryPool*))igRenderPackage::instantiateFromPool);
        }
        package = ((igRenderPackage**)pool->_data)[pool->_freeIndex++];
        package->_cachedStateAttrs = package->_stateAttrs;
        sorter->_compoundPackage = package;
        sorter->_compoundPackage->_theMass->setCount(0, sizeof(igRenderPackage*));
    }
}

#ifdef NON_MATCHING
/* Closes a compound render package: at the outermost level a non-empty package takes the sort
   key and distance of its first member, drops its own attributes and goes to the transparent,
   first or opaque list. */
extern "C" void func_0022AC30(igSorter* sorter) {
    if (sorter->_compoundPackageNestCount == 0) {
        return;
    }
    if (--sorter->_compoundPackageNestCount > 0) {
        return;
    }
    sorter->_isCompoundPackageOpen = false;
    igRenderPackage* compound = sorter->_compoundPackage;
    if (compound->_theMass->_count == 0) {
        return;
    }
    igRenderPackage* first = ((igRenderPackage**)compound->_theMass->_data)[0];
    compound->_geomAttrs->setCount(0, sizeof(igAttr*));
    sorter->_compoundPackage->_stateAttrs->setCount(0, sizeof(igAttr*));
    sorter->_compoundPackage->_sortingCache = first->_sortingCache;
    sorter->_compoundPackage->_distance = first->_distance;
    if (sorter->_isCompoundPackageTransparent) {
        igRenderPackageList* list = sorter->_transpPackages;
        int index = list->getCount();
        igRenderPackage* package = sorter->_compoundPackage;
        if (index < list->getCapacity()) {
            list->_count++;
        } else {
            func_0013A480(list, index + 1, sizeof(igRenderPackage*));
        }
        ((igRenderPackage**)list->_data)[index] = package;
    } else if (sorter->_isCompoundPackageFirst) {
        igRenderPackageList* list = sorter->_firstPackages;
        int index = list->getCount();
        igRenderPackage* package = sorter->_compoundPackage;
        if (index < list->getCapacity()) {
            list->_count++;
        } else {
            func_0013A480(list, index + 1, sizeof(igRenderPackage*));
        }
        ((igRenderPackage**)list->_data)[index] = package;
    } else {
        igRenderPackageList* list = sorter->_opaquePackages;
        int index = list->getCount();
        igRenderPackage* package = sorter->_compoundPackage;
        if (index < list->getCapacity()) {
            list->_count++;
        } else {
            func_0013A480(list, index + 1, sizeof(igRenderPackage*));
        }
        ((igRenderPackage**)list->_data)[index] = package;
    }
    sorter->_compoundPackage = NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022AC30);
#endif

bool igStringKey::vfunc54(igPropertyKey* other) {
    igMetaObject* meta;
    bool same = false;
    if (other != NULL) {
        meta = getMeta();
        if (meta == other->getMeta()) {
            same = true;
        }
    }
    return same;
}

/* Slot 0x50: returns igStringKey's meta object. */
igMetaObject* igStringKey::getMeta() {
    return _Meta;
}

int igStringKey::vfunc58(igPropertyKey* other) {
    igStringKey* key;
    if (other && ig_object_is_of_type(other, _Meta)) {
        key = (igStringKey*)other;
    } else {
        key = NULL;
    }
    return strcmp(_value._string, key->_value._string);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022AF20);

extern "C" void func_0015F840(igObject* object);

/* Gives object back to pool: resets it when the pool's _resetMode is set, then swaps it with
   the last object in use so the used ones stay below _freeIndex. */
extern "C" void func_0022B060(igObjectPool* pool, igObject* object) {
    int index = pool->find(object, 0);
    if (index >= 0) {
        if (pool->_resetMode) {
            func_0015F840(object);
        }
        pool->_freeIndex--;
        int last = pool->_freeIndex;
        if (last != index) {
            int count = pool->_count;
            if (count != 0 && last >= 0 && last < count && index >= 0 && index < count) {
                igObject** data = (igObject**)pool->_data;
                igObject* t = data[last];
                data[last] = data[index];
                data[index] = t;
            }
        }
    }
}

/* View of the group class whose children are picked by time (func_0020BB60's node; name
   unknown): the children's start times at 0x20 (ascending, the last one the cycle length),
   the time of the first query at 0x28 (negative until then) and a playback mode at 0x30.
   Invented names (alch328). */
struct UnkTimedSwitch : public igGroup {
    igDoubleList* _times; /* 0x20 */
    unsigned char _unknown24[0x4];
    double _startTime; /* 0x28 */
    int _mode; /* 0x30: 0 loop, 1 one ping-pong, 2 ping-pong */
};
extern "C" int func_0022B3D0(igDoubleList* list, double value);

extern "C" void func_0013A500(igDataList* list, int index, int count, void* items, int size);

/* Adds a child that starts at time: when the group's slot 0x84 inserts the child at the time's
   sorted place, the time goes into _times at the same index. */
extern "C" void func_0022B160(UnkTimedSwitch* node, igNode* child, double time) {
    int index = func_0022B3D0(node->_times, time);
    if (node->vfunc84(index, child)) {
        func_0013A500(node->_times, index, 1, &time, sizeof(double));
    }
}

/* The child shown at time: the time since the first query, wrapped by the mode into one
   cycle of _times, picks the child whose start time is the first one not below it. */
extern "C" igNode* func_0022B1E0(UnkTimedSwitch* node, double time) {
    if (node->_startTime < 0.0) {
        node->_startTime = time;
    }
    int count = node->_childList->_count;
    if (count == 0) {
        return NULL;
    }
    double elapsed = time - node->_startTime;
    if (elapsed < 0.0) {
        elapsed = 0.0;
    }
    int last = count - 1;
    double length = ((double*)node->_times->_data)[last];
    double cycles = elapsed / length;
    int n = (int)floor(cycles);
    double local;
    switch (node->_mode) {
    case 0:
        local = length * (cycles - n);
        break;
    case 1:
        cycles = elapsed;
        if (n > 1) {
            cycles = length;
        }
    case 2:
        if (n % 2) {
            local = length - length * (cycles - n);
        } else {
            local = length * (cycles - n);
        }
        break;
    default:
        local = length * (cycles - n);
        break;
    }
    int index = func_0022B3D0(node->_times, local);
    return ((igNode**)node->_childList->_data)[index];
}

/* Binary search of an ascending double list (the key-frame times): the index of the first
   element not below value, found from the last element not above it. */
extern "C" int func_0022B3D0(igDoubleList* list, double value) {
    int low = 0;
    int high;
    int mid;
    int count = list->_count;
    high = count - 1;
    while (low < high) {
        mid = (high + low + 1) >> 1;
        if (value < ((double*)list->_data)[mid]) {
            high = mid - 1;
        } else {
            low = mid;
        }
    }
    if (count != 0) {
        if (((double*)list->_data)[low] < value) {
            low++;
        }
    }
    return low;
}

void igTimeTransform1_5::vfunc4C(igMetaObject* meta) {
    if (igTimeTransform::_Meta == meta) {
        _scaleFloat = _scale;
        _biasLong = 1000000000 * _bias;
    }
}

long igTimeTransform1_5::vfunc9C(long time) {
    float scaled = (unsigned int)(time >> 18);
    scaled *= _scaleFloat;
    return ((long)scaled << 18) + _biasLong;
}

/* After igGroup's set-up hook, a new transform (arg 0) turns on flag bit 2. */
void igTransform::vfunc20(int arg) {
    igGroup::vfunc20(arg);
    if (!arg) {
        vfunc68(2, true);
    }
}

/* True when the transform has at most one parent and, when a transform source drives it, the
   source says the same through its slot 0x6C. */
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

/* Post-multiplies the matrix into _m (func_001D9B90), or hands it to the transform source's slot
   0x70 when one drives the transform. */
void igTransform::vfunc64(const igMatrix44f* m) {
    if (!_transformInput) {
        func_001D9B90(&_m, &_m, m);
    } else {
        _transformInput->vfunc70(m);
    }
}

/* Base body of slot 0x70 (take a matrix from the transform it drives): ignores it. */
void igTransformSource::vfunc70(const igMatrix44f* m) {
}

/* Returns the default flag bits of a new transform: 2. */
int igTransform::vfunc70() {
    return 2;
}

/* When a transform source drives the transform, lets the source release its state (slot 0x7C)
   and sets _m back to identity. */
void igTransform::vfunc74() {
    if (_transformInput) {
        _transformInput->vfunc7C();
        func_001D9A20(&_m);
    }
}

void igTransformSource::vfunc7C() {
}

extern "C" float func_001DB640(const igMatrix44f* m);
extern "C" void func_001DA290(igMatrix44f* matrix, const igVec3f* scale);

/* Key frame set: the translation, the scale as the row lengths (negated for a mirrored matrix),
   then the rotation from the matrix with the scale divided out. */
void igTransformSequence::vfunc80(int index, igMatrix44f* m) {
    igVec3f* xlate = &((igVec3f*)_xlateList->_data)[index];
    xlate->x = m->m[3][0];
    xlate->y = m->m[3][1];
    xlate->z = m->m[3][2];
    float* scale = (float*)&((igVec3f*)_scaleList->_data)[index];
    for (int i = 0; i < 3; i++) {
        scale[i] = sqrtf(m->m[i][0] * m->m[i][0] + m->m[i][1] * m->m[i][1] + m->m[i][2] * m->m[i][2]);
    }
    igMatrix44f rotation(*m);
    if (func_001DB640(m) < 0.0f) {
        scale[0] = -scale[0];
        scale[1] = -scale[1];
        scale[2] = -scale[2];
    }
    igVec3f inverse;
    inverse.set(1.0f / scale[0], 1.0f / scale[1], 1.0f / scale[2]);
    func_001DA290(&rotation, &inverse);
    func_001DBAC0(&((igQuaternionf*)_quatList->_data)[index], &rotation);
}

extern "C" void func_001DBE00(const igQuaternionf* q, igMatrix44f* m);

/* Key frame get: the rotation as a matrix, the translation corrected for a centre of rotation
   (when one is set), then the scale. */
void igTransformSequence::vfunc84(int index, igMatrix44f* m) {
    func_001DBE00(&((igQuaternionf*)_quatList->_data)[index], m);
    igVec3f* xlate = &((igVec3f*)_xlateList->_data)[index];
    float x = xlate->x;
    float y = xlate->y;
    float z = xlate->z;
    if (_centerOfRotation.x != 0.0f || _centerOfRotation.y != 0.0f || _centerOfRotation.z != 0.0f) {
        igVec3f rotated;
        func_001DC620(&rotated, &_centerOfRotation, m);
        x -= rotated.x;
        y -= rotated.y;
        z -= rotated.z;
        x += _centerOfRotation.x;
        y += _centerOfRotation.y;
        z += _centerOfRotation.z;
    }
    m->m[3][0] = x;
    m->m[3][1] = y;
    m->m[3][2] = z;
    func_001DA290(m, &((igVec3f*)_scaleList->_data)[index]);
}


bool igTransformSequence::vfunc6C() {
    return !(_centerOfRotation.x != D_004372C8[0] || _centerOfRotation.y != D_004372C8[1] ||
             _centerOfRotation.z != D_004372C8[2]);
}

/* Applies m to every key frame and clears the centre of rotation. */
void igTransformSequence::vfunc70(const igMatrix44f* m) {
    int count = vfunc94();
    for (int i = 0; i < count; i++) {
        igMatrix44f key;
        vfunc84(i, &key);
        func_001D9B90(&key, &key, m);
        vfunc80(i, &key);
        _centerOfRotation.x = D_004372C8[0];
        _centerOfRotation.y = D_004372C8[1];
        _centerOfRotation.z = D_004372C8[2];
    }
}

extern "C" unsigned long D_00473FD8; /* the last dividend */
extern "C" unsigned long D_00473FE0; /* the last divisor */
extern "C" int D_00473FE8; /* the last quotient */
extern "C" unsigned long D_00473FF0; /* the last remainder */
/* Quotient and remainder of an unsigned 64-bit division, cached for a repeat of the last one. */
extern "C" unsigned int func_0022BAE0(unsigned long dividend, unsigned long divisor, unsigned long* remainder) {
    if (D_00473FD8 == dividend && divisor == D_00473FE0) {
        *remainder = D_00473FF0;
        return D_00473FE8;
    }
    D_00473FD8 = dividend;
    D_00473FE0 = divisor;
    unsigned long quotient = dividend / divisor;
    *remainder = D_00473FF0 = dividend - quotient * divisor;
    D_00473FE8 = quotient;
    return D_00473FE8;
}

/* hand: alch459. When flag 2 of vfuncE8 is set, flips each key quaternion that points nearly
   opposite to the one before it (dot product below -0.99999). */
void igTransformSequence1_5::vfunc100() {
    int count;
    int i;
    igQuaternionf* a;
    igQuaternionf* b;

    if (getDrivenChannels() & 2) {
        count = vfunc94();
        for (i = 0; i < count - 1; i++) {
            a = vfuncAC(i);
            b = vfuncAC(i + 1);
            if (a->x * b->x + a->y * b->y + a->z * b->z + a->w * b->w < -0.99999f) {
                b->x = -b->x;
                b->y = -b->y;
                b->z = -b->z;
                b->w = -b->w;
            }
        }
    }
}

/* Returns quaternion key index, or NULL when the quaternion rotation channel (bit 2) is not
   driven. */
igQuaternionf* igTransformSequence1_5::vfuncAC(int index) {
    if (_drivenChannels & 2) {
        return &((igQuaternionf*)_quatList->_data)[index];
    }
    return NULL;
}

/* Upgrades data read as the older igTransformSequence: key times in seconds move to the
   nanosecond list and the start time becomes the key frame offset; then the interpolation
   methods are set to 1, 3 and 1 (translation, rotation, scale). */
void igTransformSequence1_5::vfunc4C(igMetaObject* meta) {
    if (igTransformSequence::_Meta == meta) {
        if (_timeList) {
            for (int i = 0; i < _timeList->getCount(); i++) {
                long time = 1000000000 * ((double*)_timeList->_data)[i];
                int index = _timeListLong->getCount();
                igLongList* list = _timeListLong;
                if (index < list->getCapacity()) {
                    list->_count++;
                } else {
                    func_0013A480(list, index + 1, sizeof(long));
                }
                ((long*)list->_data)[index] = time;
            }
            _timeList->_count = 0;
        }
        if (_startTime >= 0.0) {
            setKeyframeTimeOffset(1000000000 * _startTime);
        }
    }
    _interpolationMethod[0] = 1;
    _interpolationMethod[1] = 3;
    _interpolationMethod[2] = 1;
}

void igTransformSequence1_5::setKeyframeTimeOffset(long offset) {
    _keyframeTimeOffset = offset;
}

/* Sets key frame index from a matrix (translation row, axis lengths as the scale, the rest as
   the rotation; alch292); in assembly. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc80__22igTransformSequence1_5FiP11igMatrix44f);

extern "C" void func_0013A500(igDataList* list, int index, int count, void* items, int size);
/* hand: rename32. Removes key index: its time, and for each driven channel its value and the two
   interpolation values (2 * index and 2 * index + 1) when that list is there. */
void igTransformSequence1_5::vfunc8C(int index) {
    long time = _timeListLong->get(index);
    func_0013A500(_timeListLong, index, 1, &time, sizeof(long));
    if (_drivenChannels & 1) {
        igVec3f value = _xlateList->get(index);
        func_0013A500(_xlateList, index, 1, &value, sizeof(igVec3f));
        if (_interpolationDataTranslation) {
            igVec3f in = _interpolationDataTranslation->get(index * 2);
            igVec3f out = _interpolationDataTranslation->get(index * 2 + 1);
            func_0013A500(_interpolationDataTranslation, index * 2, 1, &out, sizeof(igVec3f));
            func_0013A500(_interpolationDataTranslation, index * 2, 1, &in, sizeof(igVec3f));
        }
    }
    if (_drivenChannels & 8) {
        igVec3f value = _scaleList->get(index);
        func_0013A500(_scaleList, index, 1, &value, sizeof(igVec3f));
        if (_interpolationDataScale) {
            igVec3f in = _interpolationDataScale->get(index * 2);
            igVec3f out = _interpolationDataScale->get(index * 2 + 1);
            func_0013A500(_interpolationDataScale, index * 2, 1, &out, sizeof(igVec3f));
            func_0013A500(_interpolationDataScale, index * 2, 1, &in, sizeof(igVec3f));
        }
    }
    if ((_drivenChannels & 2) || (_drivenChannels & 4)) {
        igQuaternionf& q = _quatList->get(index);
        igQuaternionf value = q;
        func_0013A500(_quatList, index, 1, &value, sizeof(igQuaternionf));
        if (_interpolationDataRotation) {
            igVec3f in = _interpolationDataRotation->get(index * 2);
            igVec3f out = _interpolationDataRotation->get(index * 2 + 1);
            func_0013A500(_interpolationDataRotation, index * 2, 1, &out, sizeof(igVec3f));
            func_0013A500(_interpolationDataRotation, index * 2, 1, &in, sizeof(igVec3f));
        }
    }
}

/* Builds key frame index's matrix into m, starting from identity, from the driven channels' keys
   (func_001DA290, func_001DA6A0, func_001DBE00, func_001DC620); in assembly. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc84__22igTransformSequence1_5FiP11igMatrix44f);

extern "C" void func_0022C600() {
    igMetaObject* meta = igTransformSequence1_5::_Meta;
    if (meta) {
        igCharArrayMetaField* field = (igCharArrayMetaField*)func_0015DB50(meta, "_interpolationMethod");
        if (field) {
            field->setDefault(0, 1);
            field->setDefault(1, 3);
            field->setDefault(2, 1);
        }
    }
}

/* Sets a driven channel's interpolation mode: channel is one bit of _drivenChannels (nothing
   happens when it is clear); mode 2 makes the channel's igVec3fList (twice the key count),
   other modes drop it. Channel 2 takes modes 0, 1 and 3 and never keeps a list; channels 2
   and 4 both write _interpolationMethod[1] and the list at 0x40. */
void igTransformSequence1_5::vfuncDC(int channel, int mode) {
    if (_drivenChannels & channel) {
        switch (channel) {
        case 1:
            if (mode < 3U) {
                _interpolationMethod[0] = mode;
                if (mode == 2) {
                    _interpolationDataTranslation = igRef<igVec3fList>(igVec3fList::instantiateFromPool(func_00160E30(this)), igTakeOver);
                    _interpolationDataTranslation->setCount(_timeListLong->_count * 2, sizeof(igVec3f));
                } else {
                    _interpolationDataTranslation = NULL;
                }
            }
            break;
        case 2:
            if (mode <= 1U || mode == 3) {
                _interpolationMethod[1] = mode;
                _interpolationDataRotation = NULL;
            }
            break;
        case 4:
            if (mode < 3U) {
                _interpolationMethod[1] = mode;
                if (mode == 2) {
                    _interpolationDataRotation = igRef<igVec3fList>(igVec3fList::instantiateFromPool(func_00160E30(this)), igTakeOver);
                    _interpolationDataRotation->setCount(_timeListLong->_count * 2, sizeof(igVec3f));
                } else {
                    _interpolationDataRotation = NULL;
                }
            }
            break;
        case 8:
            if (mode < 3U) {
                _interpolationMethod[2] = mode;
                if (mode == 2) {
                    _interpolationDataScale = igRef<igVec3fList>(igVec3fList::instantiateFromPool(func_00160E30(this)), igTakeOver);
                    _interpolationDataScale->setCount(_timeListLong->_count * 2, sizeof(igVec3f));
                } else {
                    _interpolationDataScale = NULL;
                }
            }
            break;
        }
    }
}

/* Returns the interpolation method of a driven channel (1 translation, 2 or 4 rotation, 8
   scale), or -1. */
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

/* hand: rename41. Sets the driven-channel mask (bit 2 and bit 4 together are refused): a newly
   driven channel gets its key list sized from _timeListLong, an undriven one drops it, and the
   interpolation data lists are always dropped. */
void igTransformSequence1_5::vfuncE0(unsigned char drivenChannels) {
    if ((drivenChannels & 2) && (drivenChannels & 4)) {
        return;
    }
    unsigned char old = _drivenChannels;
    _drivenChannels = drivenChannels;
    if (drivenChannels & 1) {
        _interpolationMethod[0] = 1;
        if (!(old & 1)) {
            _xlateList = igRef<igVec3fList>(igVec3fList::instantiateFromPool(func_00160E30(this)), igTakeOver);
            _xlateList->setCount(_timeListLong->_count, sizeof(igVec3f));
            _interpolationDataTranslation = NULL;
        }
    } else {
        _xlateList = NULL;
    }
    _interpolationDataTranslation = NULL;
    if ((drivenChannels & 2) || (drivenChannels & 4)) {
        if (!(old & 2) && !(old & 4)) {
            _quatList = igRef<igQuaternionfList>(igQuaternionfList::instantiateFromPool(func_00160E30(this)), igTakeOver);
            _quatList->setCount(_timeListLong->_count, sizeof(igQuaternionf));
        }
        if (drivenChannels & 2) {
            _interpolationMethod[1] = 3;
        } else {
            _interpolationMethod[1] = 1;
        }
    } else {
        _quatList = NULL;
    }
    _interpolationDataRotation = NULL;
    if (drivenChannels & 8) {
        if (!(old & 8)) {
            _scaleList = igRef<igVec3fList>(igVec3fList::instantiateFromPool(func_00160E30(this)), igTakeOver);
            _scaleList->setCount(_timeListLong->_count, sizeof(igVec3f));
        }
        _interpolationMethod[2] = 1;
    } else {
        _scaleList = NULL;
    }
    _interpolationDataScale = NULL;
}

#ifdef NON_MATCHING
/* Sets key index's in and out tangents (2 * index and 2 * index + 1) in the interpolation list
   of the driven channel bit (1 translation, 2 or 4 rotation, 8 scale), sizing an empty list to
   two entries per key first. */
void igTransformSequence1_5::vfuncEC(int index, int channel, const igVec3f* in, const igVec3f* out) {
    if (_drivenChannels & channel) {
        igVec3fList* list = NULL;
        if (channel & 1) {
            list = _interpolationDataTranslation;
        } else if (channel & 2 || channel & 4) {
            list = _interpolationDataRotation;
        } else if (channel & 8) {
            list = _interpolationDataScale;
        }
        if (list->_count == 0) {
            list->setCount(_timeListLong->getCount() * 2, sizeof(igVec3f));
        }
        list->set(index * 2, *in);
        list->set(index * 2 + 1, *out);
    }
}
/* Sets key index's in and out tangents in the interpolation data list of the driven channel,
   growing the list as needed; in assembly. */
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfuncEC__22igTransformSequence1_5FiiPC7igVec3fPC7igVec3f);
#endif

/* Returns Euler key index (kept in the quaternion list's x, y, z), or NULL when the Euler
   rotation channel (bit 4) is not driven. */
igQuaternionf* igTransformSequence1_5::vfuncB8(int index) {
    if (_drivenChannels & 4) {
        return &((igQuaternionf*)_quatList->_data)[index];
    }
    return NULL;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022D180);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022D270);

extern "C" void func_001DC0A0(igQuaternionf* out, const igQuaternionf* a, const igQuaternionf* b, float t);
extern "C" void func_001DC2B0(igQuaternionf* out, const igQuaternionf* a, const igQuaternionf* b, float t);
/* The rotation between keys from and to at t, by the rotation interpolation method: 0 holds from, 3 uses func_001DC0A0, others func_001DC2B0. */
extern "C" void func_0022D5C0(igTransformSequence1_5* sequence, igQuaternionf* out, int from, int to, float t) {
    if (sequence->_interpolationMethod[1] == 0) {
        *out = ((igQuaternionf*)sequence->_quatList->_data)[from];
    } else if (sequence->_interpolationMethod[1] == 3) {
        func_001DC0A0(out, &((igQuaternionf*)sequence->_quatList->_data)[from], &((igQuaternionf*)sequence->_quatList->_data)[to], t);
    } else {
        func_001DC2B0(out, &((igQuaternionf*)sequence->_quatList->_data)[from], &((igQuaternionf*)sequence->_quatList->_data)[to], t);
    }
}

/* Key pair and fraction for time on a sequence with free key times: steps lastTime forward or
   back from where the previous lookup ended until the keys around time are found; a span under
   1e-06 gives fraction 0. */
extern "C" void func_0022D670(igTransformSequence1_5* sequence, long time, int* index0, int* index1, float* t, int* lastTime) {
    float pos;
    float span;
    if (sequence->_timeListLong->get(*lastTime) < time) {
        do {
            (*lastTime)++;
        } while (time > sequence->_timeListLong->get(*lastTime));
    } else if (time < sequence->_timeListLong->get(*lastTime - 1)) {
        do {
            (*lastTime)--;
        } while (time < sequence->_timeListLong->get(*lastTime - 1));
    }
    *index1 = *lastTime;
    *index0 = *lastTime - 1;
    pos = (float)(unsigned int)((time - sequence->_timeListLong->get(*index0)) >> 18);
    span = (float)(unsigned int)((sequence->_timeListLong->get(*index1) - sequence->_timeListLong->get(*index0)) >> 18);
    if (span < 1e-06f) {
        *t = 0.0f;
    } else {
        *t = pos / span;
    }
}

extern "C" float fmodf(float x, float y);

/* Key pair and fraction for time on a sequence whose keys are spaced evenly by the first
   key's time (in units of 2^18): index0 is the whole number of spacings, index1 the next key. */
extern "C" void func_0022D800(igTransformSequence1_5* sequence, long time, int* index0, int* index1, float* t) {
    float current = (float)(unsigned int)(time >> 18);
    float spacing = (float)(unsigned int)(((long*)sequence->_timeListLong->_data)[0] >> 18);
    *index0 = (int)(current / spacing);
    *index1 = *index0 + 1;
    *t = fmodf(current, spacing) / spacing;
}

#ifdef NON_MATCHING
extern "C" float fmodf(float x, float y);
extern "C" void func_0022D270(igTransformSequence1_5* sequence, igMatrix44f* m, int index0, int index1, float t);
extern "C" void func_0022D670(igTransformSequence1_5* sequence, long time, int* index0, int* index1, float* t, int* lastTime);
extern "C" void func_0022D800(igTransformSequence1_5* sequence, long time, int* index0, int* index1, float* t);
/* The matrix at time: the time is taken relative to _keyframeTimeOffset and wrapped by the play
   mode (0 and 3 loop, 2 ping-pongs, 1 holds the last key, others the first) when past the
   animation's end; mode 3 past the last key blends the last key into the first. */
bool igTransformSequence1_5::vfunc54(igMatrix44f& m, long time) {
    long first;
    long last;
    igLongList* list;
    long t;
    long end;
    t = time - _keyframeTimeOffset;
    if (!_uniformTimeEnabled) {
        list = _timeListLong;
        first = list->get(0);
        end = list->get(list->_count - 1);
        last = first + _animationDuration;
    } else {
        list = _timeListLong;
        first = 0;
        end = list->get(0) * (long)(_quatList->_count - 1);
        last = _animationDuration;
    }
    if (_animationDuration == 0) {
        vfunc84(0, &m);
        return true;
    }
    if (t > last) {
        unsigned long rem;
        switch (_playMode) {
        case 1:
            vfunc84(list->_count - 1, &m);
            return true;
        case 3:
        case 0:
            func_0022BAE0(t - first, _animationDuration, &rem);
            t = first + rem;
            if (_lastTime != 1 && t < _timeListLong->get(_lastTime - 1)) {
                _lastTime = 1;
            }
            break;
        case 2:
            unsigned long cycles = func_0022BAE0(t - first, _animationDuration, &rem);
            if ((int)cycles & 1) {
                t = last - rem;
            } else {
                t = first + rem;
            }
            break;
        default:
            vfunc84(0, &m);
            return true;
        }
    } else if (t < first) {
        vfunc84(0, &m);
        return true;
    }
    float frac;
    int index1;
    int index0;
    if (t > end) {
        if (_playMode == 3) {
            index0 = _timeListLong->_count - 1;
            index1 = 0;
            float span;
            float pos;
            if (!_uniformTimeEnabled) {
                pos = (float)(unsigned int)((t - end) >> 18);
                span = (float)(unsigned int)((last - end) >> 18);
            } else {
                span = (float)(unsigned int)(_timeListLong->get(0) >> 18);
                pos = fmodf((float)(unsigned int)(t >> 18), span);
            }
            if (span < 1e-6f) {
                frac = 0.0f;
            } else {
                frac = pos / span;
            }
        } else {
            vfunc84(vfunc94() - 1, &m);
            return true;
        }
    } else if (!_uniformTimeEnabled) {
        func_0022D670(this, t, &index0, &index1, &frac, &_lastTime);
    } else {
        func_0022D800(this, t, &index0, &index1, &frac);
    }
    func_0022D270(this, &m, index0, index1, frac);
    return true;
}
/* Gives the matrix at a time, in assembly: wraps the time (fmodf), finds the key pair and
   fraction (func_0022D800 for evenly spaced keys, func_0022D670 otherwise) and builds the matrix
   between them (func_0022D270). */
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc54__22igTransformSequence1_5FR11igMatrix44fl);
#endif

/* Returns the start time: the key frame offset plus the first key's time (0 without keys). */
long igTransformSequence1_5::vfunc74() {
    int count = vfunc94();
    long first = 0;
    if (count) {
        first = vfuncD8(0);
    }
    return _keyframeTimeOffset + first;
}

/* Returns the end time: the key frame offset plus, when there are keys, the duration and the
   start time. */
long igTransformSequence1_5::vfunc78() {
    return _keyframeTimeOffset + (vfunc94() ? _animationDuration + vfunc74() : 0);
}


/* Gives the rotation and translation at a time through slot 0x68, resuming the key search from
   the sequence's own _lastTime. */
bool igTransformSequence1_5::vfunc64(igQuaternionf* q, igVec3f* t, long time) {
    return vfunc68(q, t, time, &_lastTime, 0);
}

#ifdef NON_MATCHING
extern "C" float fmodf(float x, float y);
extern "C" void func_0022D670(igTransformSequence1_5* sequence, long time, int* index0, int* index1, float* t, int* lastTime);
extern "C" void func_0022D800(igTransformSequence1_5* sequence, long time, int* index0, int* index1, float* t);
extern "C" void func_0022D180(igTransformSequence1_5* sequence, igVec3f* out, int from, int to, float t);
/* The rotation and translation at time, as vfunc60; the early returns set only the translation. */
bool igTransformSequence1_5::vfunc68(igQuaternionf* q, igVec3f* v, long time, int* lastTime, int extra2) {
    long first;
    long last;
    igLongList* list;
    long t;
    long end;
    t = time - _keyframeTimeOffset;
    if (!_uniformTimeEnabled) {
        list = _timeListLong;
        first = list->get(0);
        end = list->get(list->_count - 1);
        last = first + _animationDuration;
    } else {
        list = _timeListLong;
        first = 0;
        end = list->get(0) * (long)(_quatList->_count - 1);
        last = _animationDuration;
    }
    if (_animationDuration == 0) {
        *v = *vfuncA0(0);
        return true;
    }
    if (t > last) {
        unsigned long rem;
        switch (_playMode) {
        case 1:
            *v = *vfuncA0(list->_count - 1);
            return true;
        case 3:
        case 0:
            func_0022BAE0(t - first, _animationDuration, &rem);
            t = first + rem;
            if (*lastTime != 1 && t < _timeListLong->get(*lastTime - 1)) {
                *lastTime = 1;
            }
            break;
        case 2:
            unsigned long cycles = func_0022BAE0(t - first, _animationDuration, &rem);
            if ((int)cycles & 1) {
                t = last - rem;
            } else {
                t = first + rem;
            }
            break;
        default:
            *v = *vfuncA0(0);
            return true;
        }
    } else if (t < first) {
        *v = *vfuncA0(0);
        return true;
    }
    float frac;
    int index1;
    int index0;
    if (t > end) {
        if (_playMode == 3) {
            index0 = _timeListLong->_count - 1;
            index1 = 0;
            float span;
            float pos;
            if (!_uniformTimeEnabled) {
                pos = (float)(unsigned int)((t - end) >> 18);
                span = (float)(unsigned int)((last - end) >> 18);
            } else {
                span = (float)(unsigned int)(_timeListLong->get(0) >> 18);
                pos = fmodf((float)(unsigned int)(t >> 18), span);
            }
            if (span < 1e-6f) {
                frac = 0.0f;
            } else {
                frac = pos / span;
            }
        } else {
            *v = *vfuncA0(vfunc94() - 1);
            return true;
        }
    } else if (!_uniformTimeEnabled) {
        func_0022D670(this, t, &index0, &index1, &frac, lastTime);
    } else {
        func_0022D800(this, t, &index0, &index1, &frac);
    }
    func_0022D180(this, v, index0, index1, frac);
    func_0022D5C0(this, q, index0, index1, frac);
    return true;
}
/* Gives the rotation (func_0022D5C0) and translation (func_0022D180) at a time, after the same
   key lookup as slot 0x54; in assembly. */
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc68__22igTransformSequence1_5FP13igQuaternionfP7igVec3flPii);
#endif


/* Gives the rotation at a time through slot 0x60, resuming the key search from the sequence's
   own _lastTime. */
bool igTransformSequence1_5::vfunc5C(igQuaternionf* q, long time) {
    return vfunc60(q, time, &_lastTime, 0);
}

#ifdef NON_MATCHING
extern "C" float fmodf(float x, float y);
extern "C" void func_0022D670(igTransformSequence1_5* sequence, long time, int* index0, int* index1, float* t, int* lastTime);
extern "C" void func_0022D800(igTransformSequence1_5* sequence, long time, int* index0, int* index1, float* t);
/* The rotation at time, as vfunc54 with the last-key cache in *lastTime instead of _lastTime. */
bool igTransformSequence1_5::vfunc60(igQuaternionf* q, long time, int* lastTime, int extra2) {
    long first;
    long last;
    igLongList* list;
    long t;
    long end;
    t = time - _keyframeTimeOffset;
    if (!_uniformTimeEnabled) {
        list = _timeListLong;
        first = list->get(0);
        end = list->get(list->_count - 1);
        last = first + _animationDuration;
    } else {
        list = _timeListLong;
        first = 0;
        end = list->get(0) * (long)(_quatList->_count - 1);
        last = _animationDuration;
    }
    if (_animationDuration == 0) {
        *q = *vfuncAC(0);
        return true;
    }
    if (t > last) {
        unsigned long rem;
        switch (_playMode) {
        case 1:
            *q = *vfuncAC(list->_count - 1);
            return true;
        case 3:
        case 0:
            func_0022BAE0(t - first, _animationDuration, &rem);
            t = first + rem;
            if (*lastTime != 1 && t < _timeListLong->get(*lastTime - 1)) {
                *lastTime = 1;
            }
            break;
        case 2:
            unsigned long cycles = func_0022BAE0(t - first, _animationDuration, &rem);
            if ((int)cycles & 1) {
                t = last - rem;
            } else {
                t = first + rem;
            }
            break;
        default:
            *q = *vfuncAC(0);
            return true;
        }
    } else if (t < first) {
        *q = *vfuncAC(0);
        return true;
    }
    float frac;
    int index1;
    int index0;
    if (t > end) {
        if (_playMode == 3) {
            index0 = _timeListLong->_count - 1;
            index1 = 0;
            float span;
            float pos;
            if (!_uniformTimeEnabled) {
                pos = (float)(unsigned int)((t - end) >> 18);
                span = (float)(unsigned int)((last - end) >> 18);
            } else {
                span = (float)(unsigned int)(_timeListLong->get(0) >> 18);
                pos = fmodf((float)(unsigned int)(t >> 18), span);
            }
            if (span < 1e-6f) {
                frac = 0.0f;
            } else {
                frac = pos / span;
            }
        } else {
            *q = *vfuncAC(vfunc94() - 1);
            return true;
        }
    } else if (!_uniformTimeEnabled) {
        func_0022D670(this, t, &index0, &index1, &frac, lastTime);
    } else {
        func_0022D800(this, t, &index0, &index1, &frac);
    }
    func_0022D5C0(this, q, index0, index1, frac);
    return true;
}
/* Gives the rotation at a time (func_0022D5C0), after the same key lookup as slot 0x54; in
   assembly. */
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc60__22igTransformSequence1_5FP13igQuaternionflPii);
#endif

/* True when the centre of rotation equals the vector at D_004372C8 and no interpolation data
   list is set; igTransform's slot 0x60 asks it. In assembly. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc6C__22igTransformSequence1_5Fv);

void func_0022E830(igMetaObject* meta) {
    func_0022E840(D_00473FF8, meta);
}

extern "C" void func_0022E840(igTraversalFunctionList* list, igMetaObject* meta) {
    if (!igNode::_Meta || !igNode::_Meta->isRegistered()) {
        igNode::registerClass();
    }
    if (func_0015DE80(meta, igNode::_Meta)) {
        if (!igGroup::_Meta || !igGroup::_Meta->isRegistered()) {
            igGroup::registerClass();
        }
        if (func_0015DE80(meta, igGroup::_Meta)) {
            func_0022EC60(list, meta, func_0022ED40);
        } else {
            func_0022EC60(list, meta, func_0022ED30);
        }
    }
}

/* Set-up hook: a new traversal takes the base function table D_00473FF8. */
void igTraversal::vfunc20(int arg) {
    igObject::vfunc20(arg);
    if (!arg) {
        _travProcs = D_00473FF8;
    }
}

extern "C" void func_0022E9B0() {
    D_00473FF8 = igTraversalFunctionList::instantiateFromPool(func_001523F0());
    func_001668A0(D_00470908->_registry, 7, "useScratchPadForTraversal", &g_use_scratchpad_for_traversal, g_use_scratchpad_for_traversal, 1);
}

void func_0022EA10() {
    if (D_00473FF8) {
        igObjectRef::release(D_00473FF8);
    }
}

extern "C" int func_0022EA60(igTraversal* traversal, igNode* node) {
    if (traversal->_nodeSelectProcEnabled) {
        int result = ((igTraversalFunction)traversal->_nodeSelectProc)(traversal, node);
        if (result) {
            if (result == 2) {
                if (!node->hasMeta(igNode::_Meta)) {
                    if (func_0022ED40(traversal, node) == 2) {
                        return 2;
                    }
                    return 0;
                }
            } else {
                return 0;
            }
        }
    }
    return ((igTraversalFunction*)traversal->_travProcs->_data)[node->_handle](traversal, node);
}

/* Base body of slot 0x54, run by apply before the walk: empty. */
void igTraversal::vfunc54(igNode* node) {
}

/* Base body of slot 0x58, run by apply after the walk: empty. */
void igTraversal::vfunc58(igNode* node) {
}

/* hand: tagref1. The traversal depth: the scratchpad stack is entered at the outermost apply. */
extern int g_traversal_depth;
/* hand: tagref1. The game stack pointer saved while a traversal runs on the scratchpad. */
extern long g_traversal_saved_sp;
/* hand: tagref1. The node of the running scratchpad traversal. */
extern igNode* g_traversal_node;

/* hand: tagref1 (ruling: orchestrator, owner delegation, 2026-11-20). Traverses node, on the
   scratchpad stack (0x70003FE0 down) when the "useScratchPadForTraversal" flag is set. */
void igTraversal::apply(igNode* node) {
    if (g_use_scratchpad_for_traversal) {
        g_traversal_node = node;
        if (g_traversal_depth == 0) {
            asm("sd $sp, 0(%0)\n\taddu $sp, %1, $zero" : : "r"(&g_traversal_saved_sp), "r"(0x70003FE0));
        }
        g_traversal_depth++;
        vfunc54(g_traversal_node);
        func_0022EA60(this, g_traversal_node);
        vfunc58(g_traversal_node);
        g_traversal_depth--;
        if (g_traversal_depth == 0) {
            asm("ld $sp, 0(%0)" : : "r"(&g_traversal_saved_sp));
        }
    } else {
        vfunc54(node);
        func_0022EA60(this, node);
        vfunc58(node);
    }
}

extern "C" void func_0022EC60(igTraversalFunctionList* list, igMetaObject* meta, igTraversalFunction function) {
    if (func_0015DE80(meta, igNode::_Meta)) {
        int index = meta->_id;
        if (index < 0) {
            index = list->_count;
            meta->_id = index;
        }
        if (index >= list->_count) {
            list->setCount(index + 1, sizeof(igTraversalFunction));
        }
        int count = list->getCount();
        if (count != 0 && index >= 0 && index < count) {
            ((igTraversalFunction*)list->_data)[index] = function;
        }
    }
}

extern "C" int func_0022ED30(igTraversal* traversal, igNode* node) {
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_0022ED40);

/* hand: alch161. True when the vertex format other has every component of format: the flag bits
   1, 2 and 4, and counts in bits 20-21, 4-7, 8-11 and 16-19 no smaller. */
bool igVertexArrayHelper::vfunc80(unsigned int* format, unsigned int* other) {
    unsigned int value = *format;
    if ((value & 1) && !(*other & 1)) {
        return false;
    }
    if ((value & 2) && !(*other & 2)) {
        return false;
    }
    if ((value & 4) && !(*other & 4)) {
        return false;
    }
    if ((unsigned char)((value & 0x300000) >> 20) > (unsigned char)((*other & 0x300000) >> 20)) {
        return false;
    }
    if ((unsigned char)((value & 0xF0) >> 4) > (unsigned char)((*other & 0xF0) >> 4)) {
        return false;
    }
    if ((unsigned char)((value & 0xF00) >> 8) > (unsigned char)((*other & 0xF00) >> 8)) {
        return false;
    }
    return (unsigned char)((value & 0xF0000) >> 16) <= (unsigned char)((*other & 0xF0000) >> 16);
}

extern "C" void func_001A7020(igVertexArray* dst, int dstIndex, igVertexArray* src, int srcIndex, unsigned int* format);

void igVertexArrayHelper::vfunc64(igVertexArray* src, igVertexArray* dst, int srcIndex, int dstIndex, unsigned int* format) {
    func_001A7020(dst, dstIndex, src, srcIndex, format);
}

extern "C" void func_001DC4A0(igVec2f* out, float t, const igVec2f* a, const igVec2f* b);
extern "C" void func_001DC5D0(igVec3f* out, float t, const igVec3f* a, const igVec3f* b);

/* Interpolates src's vertices index0 and index1 by t into dst's vertex dstIndex, for each
   component format has: position, normal (renormalized; a zero one becomes the fallback),
   colour, the texture coordinate sets, then the weight or the weight pair. */
void igVertexArrayHelper::vfunc9C(igVertexArray* src, igVertexArray* dst, int index0, int index1, int dstIndex, unsigned int* format, float t) {
    if (*format & 1) {
        igVec3f a;
        igVec3f b;
        igVec3f v;
        src->vfunc70(index0, &a);
        src->vfunc70(index1, &b);
        func_001DC5D0(&v, t, &a, &b);
        dst->vfunc6C(dstIndex, &v);
    }
    if (*format & 2) {
        igVec3f a;
        igVec3f b;
        igVec3f n;
        src->vfunc7C(index0, &a);
        src->vfunc7C(index1, &b);
        func_001DC5D0(&n, t, &a, &b);
        float scale = 1.0f / sqrtf(n.x * n.x + n.y * n.y + n.z * n.z);
        n.x *= scale;
        n.y *= scale;
        n.z *= scale;
        if (sqrtf(n.x * n.x + n.y * n.y + n.z * n.z) < 1.17549435e-38f) {
            n.x = 0.0f;
            n.y = 0.0f;
            n.z = 0.1f;
        }
        dst->vfunc78(dstIndex, &n);
    }
    if (*format & 4) {
        unsigned int c0 = src->vfuncA4(index0);
        dst->vfunc9C(dstIndex, c0 + t * (src->vfuncA4(index1) - c0));
    }
    unsigned int count = (unsigned char)((*format & 0xF0000) >> 16);
    for (unsigned int i = 0; i < count; i++) {
        igVec2f a;
        igVec2f b;
        igVec2f v;
        src->vfuncC4(i, index0, &a);
        src->vfuncC4(i, index1, &b);
        func_001DC4A0(&v, t, &a, &b);
        dst->vfuncC0(i, dstIndex, &v);
    }
    unsigned char weights = (*format & 0x300000) >> 20;
    if (weights == 1) {
        float w0 = src->vfuncD0(index0);
        dst->vfuncCC(dstIndex, w0 + t * (src->vfuncD0(index1) - w0));
    } else if (weights == 2) {
        igVec2f a;
        igVec2f b;
        igVec2f v;
        src->vfuncD8(index0, &a);
        src->vfuncD8(index1, &b);
        v[0] = a[0] + t * (b[0] - a[0]);
        v[1] = a[1] + t * (b[1] - a[1]);
        dst->vfuncD4(dstIndex, v);
    }
}

void igVertexArrayHelper::vfunc78(igGeometry* geometry) {
    unsigned int count = geometry->_attributes->getCount();
    for (unsigned int i = 0; i < count; i++) {
        igAttr* object = ((igAttr**)geometry->_attributes->_data)[i];
        igGeometryAttr* attr;
        if (object && ig_object_is_of_type(object, igGeometryAttr::_Meta)) {
            attr = (igGeometryAttr*)object;
        } else {
            attr = NULL;
        }
        if (attr) {
            vfunc74(attr);
        }
    }
}

#ifdef NON_MATCHING
/* hand: alch159. Rebuilds an indexed attribute as plain vertices: a new vertex array in the source's format
   with one vertex per index (slot 0x64 copies vertex index[i] to i), then drops the index array.
   NON_MATCHING: the target tests indices with bnez around a `b` to the epilogue (row). */
void igVertexArrayHelper::vfunc74(igGeometryAttr* attr) {
    igVertexArray* source = attr->_vertexArray;
    igIndexArray* indices = attr->_indexArray;
    if (source && indices) {
        unsigned int* format = source->vfunc5C();
        unsigned int count = indices->_numIndices;
        igRef<igVertexArray> array(igVertexArray::instantiateFromPool(func_00160E30(this)), igTakeOver);
        array->vfunc58(format, count, indices->_usageFlags, NULL);
        for (unsigned int i = 0; i < count; i++) {
            unsigned int index = indices->vfunc80(i);
            vfunc64(source, array, index, i, format);
        }
        array->vfuncB4();
        attr->_vertexArray = array;
        attr->setIndexArray(NULL);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc74__19igVertexArrayHelperFP14igGeometryAttr);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc70__19igVertexArrayHelperFP10igGeometry);

#ifdef NON_MATCHING
/* Appends the strips in list of attr's non-indexed triangle strips to newAttr's triangles: each
   strip of n vertices gives n - 2 triangles, every other one with its winding reversed. */
void igVertexArrayHelper::vfunc68(igGeometryAttr* attr, igGeometryAttr* newAttr, igUnsignedIntList* list) {
    if (attr == NULL || newAttr == NULL || list == NULL) {
        return;
    }
    if (attr->_primType == IG_GFX_DRAW_TRIANGLE_STRIP && newAttr->_primType == IG_GFX_DRAW_TRIANGLES) {
        unsigned int triangles = 0;
        unsigned int format = 0;
        unsigned int count = list->_count;
        unsigned int i;
        for (i = 0; i < count; i++) {
            triangles += attr->getPrimLength(((unsigned int*)list->_data)[i]) - 2;
        }
        unsigned int dst = newAttr->_numPrims;
        triangles += dst;
        format = *attr->_vertexArray->vfunc5C();
        igRef<igVertexArray> vertices(igVertexArray::instantiateFromPool(func_00160E30(this)), igTakeOver);
        vertices->vfunc58(&format, triangles * 3, 0, 0);
        igVertexArray* previous = newAttr->_vertexArray;
        dst *= 3;
        for (i = 0; i < dst; i++) {
            vfunc64(previous, vertices, i, i, &format);
        }
        unsigned int base = attr->_offset;
        unsigned int strip = 0;
        igVertexArray* source = attr->_vertexArray;
        for (unsigned int s = 0; s < count; s++) {
            unsigned int index = ((unsigned int*)list->_data)[s];
            for (; strip < index; strip++) {
                base += attr->getPrimLength(strip);
            }
            strip = index;
            unsigned int n = attr->getPrimLength(index) - 2;
            for (unsigned int t = 0; t < n; t++) {
                if ((t & 1) == 0) {
                    unsigned int first = base + t;
                    for (int k = 0; k < 3; k++) {
                        vfunc64(source, vertices, k + first, dst, &format);
                        dst++;
                    }
                } else {
                    unsigned int first = base + t;
                    for (int k = 2; k >= 0; k--) {
                        vfunc64(source, vertices, k + first, dst, &format);
                        dst++;
                    }
                }
            }
        }
        newAttr->_vertexArray = vertices;
        newAttr->vfunc94(IG_GFX_DRAW_TRIANGLES, triangles, 0);
        vertices->vfuncB4();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc68__19igVertexArrayHelperFP14igGeometryAttrP14igGeometryAttrP17igUnsignedIntList);
#endif

/* Appends src's triangles to dst (both non-indexed triangle lists): all of them, or with list
   only the triangles it names (ascending triangle indices); dst gets a new vertex array in src's
   format holding its own vertices followed by the appended ones. */
void igVertexArrayHelper::vfunc6C(igGeometryAttr* src, igGeometryAttr* dst, igUnsignedIntList* list) {
    if (src == NULL || dst == NULL) {
        return;
    }
    if (src->_primType != IG_GFX_DRAW_TRIANGLES || dst->_primType != IG_GFX_DRAW_TRIANGLES) {
        return;
    }
    if (src->_indexArray || dst->_indexArray) {
        return;
    }
    unsigned int added = list ? list->_count * 3 : src->_vertexArray->_numVerts;
    unsigned int numVerts = dst->_vertexArray->_numVerts;
    unsigned int total = numVerts + added;
    unsigned int format = *src->_vertexArray->vfunc5C();
    igRef<igVertexArray> vertices(igVertexArray::instantiateFromPool(func_00160E30(this)), igTakeOver);
    vertices->vfunc58(&format, total, 0, 0);
    igVertexArray* source = dst->_vertexArray;
    unsigned int i;
    for (i = 0; i < numVerts; i++) {
        vfunc64(source, vertices, i, i, &format);
    }
    source = src->_vertexArray;
    i = 0;
    unsigned int j = 0;
    while (numVerts < total) {
        if (list) {
            unsigned int first = ((unsigned int*)list->_data)[j] * 3;
            while (i != first) {
                i += 3;
            }
        }
        vfunc64(source, vertices, i, numVerts, &format);
        vfunc64(source, vertices, i + 1, numVerts + 1, &format);
        vfunc64(source, vertices, i + 2, numVerts + 2, &format);
        i += 3;
        numVerts += 3;
        if (list) {
            j++;
            if (j == list->_count) {
                break;
            }
        }
    }
    dst->_vertexArray = vertices;
    dst->vfunc94(IG_GFX_DRAW_TRIANGLES, total / 3, 0);
    vertices->vfuncB4();
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc60__19igVertexArrayHelperFv);

/* Removes the strips in list (ascending strip indices) from attr's non-indexed triangle strips:
   the vertex array is rebuilt without their vertices and the strip lengths move down. */
void igVertexArrayHelper::vfunc5C(igGeometryAttr* attr, igUnsignedIntList* list) {
    if (attr == NULL || list == NULL) {
        return;
    }
    if (attr->_primType == IG_GFX_DRAW_TRIANGLE_STRIP && !attr->_indexArray) {
        unsigned int removed = list->_count;
        unsigned int format = *attr->_vertexArray->vfunc5C();
        unsigned int numVerts = attr->_vertexArray->_numVerts;
        for (unsigned int i = 0; i < removed; i++) {
            numVerts -= attr->getPrimLength(((unsigned int*)list->_data)[i]);
        }
        unsigned int numPrims = attr->_numPrims - removed;
        igRef<igVertexArray> vertices(igVertexArray::instantiateFromPool(func_00160E30(this)), igTakeOver);
        vertices->vfunc58(&format, numVerts, 0, 0);
        unsigned int src = attr->_offset;
        unsigned int dst = 0;
        igVertexArray* source = attr->_vertexArray;
        unsigned int j = 0;
        for (unsigned int i = 0; i < attr->_numPrims; i++) {
            unsigned int length = attr->getPrimLength(i);
            if (j < list->_count && i == ((unsigned int*)list->_data)[j]) {
                src += length;
                j++;
            } else {
                attr->vfunc98(i - j, length);
                for (unsigned int k = 0; k < length; k++) {
                    vfunc64(source, vertices, src, dst, &format);
                    dst++;
                    src++;
                }
            }
        }
        attr->_vertexArray = vertices;
        attr->vfunc94(IG_GFX_DRAW_TRIANGLE_STRIP, numPrims, 0);
        vertices->vfuncB4();
    }
}

#ifdef NON_MATCHING
/* Joins a non-indexed triangle-strip attr's strips into one strip (the even-length strips first,
   then the odd ones; strips joined by two repeated vertices, odd strips after the first one walked
   backwards to keep the winding) in a new attr set in result; result is attr itself when it has
   fewer than two strips. */
void igVertexArrayHelper::vfunc8C(igGeometryAttr* attr, igRef<igGeometryAttr>* result) {
    if (attr == NULL || attr->_primType != IG_GFX_DRAW_TRIANGLE_STRIP || attr->_indexArray) {
        return;
    }
    int numPrims = attr->_numPrims;
    if (numPrims < 2) {
        *result = attr;
        return;
    }
    igRef<igIntList> starts(igIntList::instantiateFromPool(func_00160E30(this)), igTakeOver);
    int start = 0;
    for (int i = 0; i < numPrims; i++) {
        starts->append(start);
        start += attr->getPrimLength(i);
    }
    igRef<igIntList> order(igIntList::instantiateFromPool(func_00160E30(this)), igTakeOver);
    int k;
    for (k = 0; k < numPrims; k++) {
        int length = attr->getPrimLength(k);
        if (length % 2 == 0) {
            func_0013A800(order, 0, 1, &k);
        } else {
            order->append(k);
        }
    }
    int total = attr->_vertexArray->_numVerts + (numPrims - 1) * 2;
    igRef<igVertexArray> source(attr->_vertexArray);
    unsigned int format = *attr->_vertexArray->vfunc5C();
    igRef<igVertexArray> vertices(igVertexArray::instantiateFromPool(func_00160E30(this)), igTakeOver);
    vertices->vfunc58(&format, total, 0, NULL);
    result->instantiate(func_00160E30(this));
    (*result)->_vertexArray = vertices;
    (*result)->vfunc94(IG_GFX_DRAW_TRIANGLE_STRIP, 1, 0);
    (*result)->vfunc98(0, total);
    bool first = true;
    int dst = 0;
    bool forward = true;
    for (int i = 0; i < numPrims; i++) {
        int index = order->get(i);
        int length = attr->getPrimLength(index);
        int odd = length % 2;
        int begin = starts->get(index);
        int end = begin + length - 1;
        if (odd == 0 || forward) {
            if (!first) {
                vfunc64(vertices, vertices, dst - 1, dst, &format);
                vfunc64(source, vertices, begin, dst + 1, &format);
                dst += 2;
            }
            while (begin <= end) {
                vfunc64(source, vertices, begin, dst, &format);
                dst++;
                begin++;
            }
            forward = odd == 0;
        } else {
            if (!first) {
                vfunc64(vertices, vertices, dst - 1, dst, &format);
                vfunc64(source, vertices, end, dst + 1, &format);
                dst += 2;
            }
            while (begin <= end) {
                vfunc64(source, vertices, end, dst, &format);
                dst++;
                end--;
            }
            forward = true;
        }
        first = false;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00230700);
#endif

extern "C" void func_00161B60(void* list, void* other);
/* Splits the non-indexed triangle-strip attributes of geometry: the strips of each one whose
   length (slot 0x9C less 2 triangles) is under limit move to a new triangle attribute (slot 0x68)
   and leave the source (slot 0x5C); a source left with no strips is removed. The new attributes
   are added to the geometry at the end. */
void igVertexArrayHelper::vfunc54(igGeometry* geometry, int limit) {
    igAttrList* attributes = geometry->_attributes;
    igRef<igAttrList> created(igAttrList::instantiateFromPool(func_00160E30(this)), igTakeOver);
    int count = attributes->_count;
    igRef<igUnsignedIntList> list(igUnsignedIntList::instantiateFromPool(func_00160E30(this)), igTakeOver);
    for (int i = 0; i < count; i++) {
        igAttr* object = ((igAttr**)attributes->_data)[i];
        igGeometryAttr* attr;
        if (object && ig_object_is_of_type(object, igGeometryAttr::_Meta)) {
            attr = (igGeometryAttr*)object;
        } else {
            attr = NULL;
        }
        if (attr && !attr->_indexArray && attr->_primType == IG_GFX_DRAW_TRIANGLE_STRIP) {
            list->_count = 0;
            int numPrims = attr->_numPrims;
            for (int j = 0; j < numPrims; j++) {
                int length = attr->getPrimLength(j);
                if (length - 2 < limit) {
                    igUnsignedIntList* l = list;
                    int n = l->getCount();
                    if (n < l->getCapacity()) {
                        l->_count++;
                    } else {
                        func_0013A480(l, n + 1, 4);
                    }
                    ((unsigned int*)l->_data)[n] = j;
                }
            }
            if (list->_count > 0) {
                igRef<igGeometryAttr> split(igGeometryAttr::instantiateFromPool(func_00160E30(this)), igTakeOver);
                split->vfunc94(IG_GFX_DRAW_TRIANGLES, 0, 0);
                vfunc68(attr, split, list);
                vfunc5C(attr, list);
                if (attr->_numPrims == 0) {
                    attributes->removeAt(i);
                    i--;
                    count--;
                }
                func_00161B00(created, split);
            }
        }
    }
    func_00161B60(attributes, created);
}

#ifdef NON_MATCHING
extern "C" int func_00231080(const int* a, const int* b)
{
    unsigned int i;
    int ia;
    int ib;
    igVertexArray* va;
    igVertexArray* vb;
    unsigned int color;
    unsigned int format;
    unsigned char count;

    va = D_00474018;
    ia = *a;
    ib = *b;
    vb = D_0047401C;
    format = *va->vfunc5C();
    unsigned char texType;

    if (format & 0x1) {
        igVec3f pa;
        igVec3f pb;
        va->vfunc70(ia, &pa);
        vb->vfunc70(ib, &pb);
        if (pa[0] < pb[0]) return 1;
        if (pa[0] > pb[0]) return -1;
        if (pa[1] < pb[1]) return 1;
        if (pa[1] > pb[1]) return -1;
        if (pa[2] < pb[2]) return 1;
        if (pa[2] > pb[2]) return -1;
    }
    if (format & 0x2) {
        igVec3f na;
        igVec3f nb;
        va->vfunc7C(ia, &na);
        vb->vfunc7C(ib, &nb);
        if (na[0] < nb[0]) return 1;
        if (na[0] > nb[0]) return -1;
        if (na[1] < nb[1]) return 1;
        if (na[1] > nb[1]) return -1;
        if (na[2] < nb[2]) return 1;
        if (na[2] > nb[2]) return -1;
    }
    if (format & 0x4) {
        unsigned int cb;
        color = va->vfuncA4(ia);
        cb = vb->vfuncA4(ib);
        if (color < cb) return 1;
        if (color > cb) return -1;
    }
    count = (format & 0xF0) >> 4;
    for (i = 0; i < count; i++) {
        float wa = va->vfuncB0(i, ia);
        float wb = vb->vfuncB0(i, ib);
        if (wa < wb) return 1;
        if (wa > wb) return -1;
    }
    count = (format & 0xF00) >> 8;
    for (i = 0; i < count; i++) {
        unsigned int xa = va->vfuncBC(i, ia);
        unsigned int xb = vb->vfuncBC(i, ib);
        if (xa < xb) return 1;
        if (xa > xb) return -1;
    }
    count = (format & 0xF0000) >> 16;
    for (i = 0; i < count; i++) {
        igVec2f ta;
        igVec2f tb;
        va->vfuncC4(i, ia, &ta);
        vb->vfuncC4(i, ib, &tb);
        if (ta[0] < tb[0]) return 1;
        if (ta[0] > tb[0]) return -1;
        if (ta[1] < tb[1]) return 1;
        if (ta[1] > tb[1]) return -1;
    }
    texType = (format & 0x300000) >> 20;
    if (texType == 1) {
        float sa = va->vfuncD0(ia);
        float sb = vb->vfuncD0(ib);
        if (sa < sb) return 1;
        if (sa > sb) return -1;
    } else if (texType == 2) {
        igVec2f sa;
        igVec2f sb;
        va->vfuncD8(ia, &sa);
        vb->vfuncD8(ib, &sb);
        if (sa[0] < sb[0]) return 1;
        if (sa[0] > sb[0]) return -1;
        if (sa[1] < sb[1]) return 1;
        if (sa[1] > sb[1]) return -1;
    }
    if (format & 0x800000) {
        igVec3f ua;
        igVec3f ub;
        va->vfunc94(ia, &ua);
        vb->vfunc94(ib, &ub);
        if (ua[0] < ub[0]) return 1;
        if (ua[0] > ub[0]) return -1;
        if (ua[1] < ub[1]) return 1;
        if (ua[1] > ub[1]) return -1;
        if (ua[2] < ub[2]) return 1;
        if (ua[2] > ub[2]) return -1;
    }
    if (format & 0x400000) {
        igVec3f ua;
        igVec3f ub;
        va->vfunc88(ia, &ua);
        vb->vfunc88(ib, &ub);
        if (ua[0] < ub[0]) return 1;
        if (ua[0] > ub[0]) return -1;
        if (ua[1] < ub[1]) return 1;
        if (ua[1] > ub[1]) return -1;
        if (ua[2] < ub[2]) return 1;
        if (ua[2] > ub[2]) return -1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00231080);
#endif

extern "C" int func_00231760(const void* a, const void* b)
{
    int ib = *(const int*)b;
    int ia = *(const int*)a;
    int ka = ((int*)D_00474020->_data)[ia];
    int kb = ((int*)D_00474020->_data)[ib];
    return func_00231080(&ka, &kb);
}

/* hand: alch208. The index of a vertex equal to the one at list[index] (func_00231080 compares
   them), found through a position hash; a vertex not seen before is added and keeps its index. */
extern "C" int func_002317C0(int index, igIntList* list, igVertexArray* va) {
    int i;
    igVec3f position;
    int x;
    int y;
    int z;
    int hash;
    int found;
    igIntList* bucket;
    if (D_00474028 == NULL) {
        D_00474028 = (igIntList**)operator_new(9991 * sizeof(igIntList*));
        for (i = 0; i < 9991; i++) {
            D_00474028[i] = NULL;
        }
    }
    va->vfunc70(((int*)list->_data)[index], &position);
    x = *(int*)&position.x;
    y = *(int*)&position.y;
    z = *(int*)&position.z;
    hash = (x ^ y ^ z ^ (x << 5) ^ (y >> 5) ^ (z >> 7)) % 9991;
    hash = hash < 0 ? -hash : hash;
    found = -1;
    if (D_00474028[hash] == NULL) {
        D_00474028[hash] = igIntList::instantiateFromPool(NULL);
    } else {
        found = func_0013A770(D_00474028[hash], &index, (void*)func_00231760, 0);
    }
    if (found == -1) {
        bucket = D_00474028[hash];
        int count = bucket->getCount();
        if (count < bucket->getCapacity()) {
            bucket->_count++;
        } else {
            func_0013A480(bucket, count + 1, sizeof(int));
        }
        ((int*)bucket->_data)[count] = index;
        return index;
    }
    return ((int*)D_00474028[hash]->_data)[found];
}

extern "C" void func_0014F610(void* block);
extern "C" void func_00231980() {
    if (D_00474028) {
        for (int i = 0; i < 9991; i++) {
            if (D_00474028[i]) {
                igObjectRef::release(D_00474028[i]);
            }
        }
        func_0014F610(D_00474028);
    }
    D_00474028 = NULL;
}

#ifdef NON_MATCHING
extern "C" int func_00231A20(int value, igIntList* list, igVertexArray* arg) {
    int index = list->getCount();
    if (index < list->getCapacity()) {
        list->_count++;
    } else {
        func_0013A480(list, index + 1, sizeof(int));
    }
    ((int*)list->_data)[index] = value;
    int last = list->_count - 1;
    int found = func_002317C0(last, list, arg);
    if (found == last) {
        return last;
    }
    func_0013AA20(list, list->_count - 1);
    return found;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00231A20);
#endif

/* hand: alch161. Gives each non-indexed geometry attribute an index array: slot 0x84 builds the
   indexed vertex array and its indices from the attribute's vertices. */
void igVertexArrayHelper::vfunc88(igGeometry* geometry) {
    igAttrList* attributes = geometry->_attributes;
    for (int i = 0; i < attributes->_count; i++) {
        igAttr* object = ((igAttr**)attributes->_data)[i];
        igGeometryAttr* attr;
        if (object && ig_object_is_of_type(object, igGeometryAttr::_Meta)) {
            attr = (igGeometryAttr*)object;
        } else {
            attr = NULL;
        }
        if (attr && !attr->_indexArray) {
            igVertexArray* source = attr->_vertexArray;
            if (source && source->_numVerts) {
                igRef<igVertexArray> vertices(NULL);
                igRef<igIndexArray> indices(NULL);
                vfunc84(source, &vertices, &indices);
                attr->_vertexArray = vertices;
                attr->setIndexArray(indices);
            }
        }
    }
}

extern "C" int func_00231A20(int value, igIntList* list, igVertexArray* arg);

/* hand: alch378. Builds an indexed copy of source: func_00231A20 maps each vertex to the first
   equal one (the unique list), the new vertex array holds the unique vertices and the index
   array 16-bit indices when fewer than 0x10000 remain, 32-bit ones otherwise. */
void igVertexArrayHelper::vfunc84(igVertexArray* source, igRef<igVertexArray>* vertices, igRef<igIndexArray>* indices) {
    int count = source->_numVerts;
    igRef<igIntList> remap(igIntList::instantiateFromPool(func_00160E30(this)), igTakeOver);
    remap->setCount(count, sizeof(int));
    igRef<igIntList> unique(igIntList::instantiateFromPool(func_00160E30(this)), igTakeOver);
    unique->setCapacity(count, sizeof(int));
    D_0047401C = source;
    D_00474018 = source;
    D_00474020 = unique;
    for (int i = 0; i < count; i++) {
        remap->set(i, func_00231A20(i, unique, source));
    }
    unsigned int format = *source->vfunc5C();
    unsigned int usage = source->_usageFlags;
    vertices->instantiate(func_00160E30(this));
    (*vertices)->vfunc58(&format, unique->_count, usage, NULL);
    indices->instantiate(func_00160E30(this));
    if (unique->_count < 0x10000) {
        (*indices)->vfunc54(count, usage, IG_GFX_INDEX_SIZE_16_BIT, NULL);
        for (int i = 0; i < count; i++) {
            (*indices)->vfunc6C(i, remap->get(i));
        }
    } else {
        (*indices)->vfunc54(count, usage, IG_GFX_INDEX_SIZE_32_BIT, NULL);
        for (int i = 0; i < count; i++) {
            (*indices)->vfunc70(i, remap->get(i));
        }
    }
    for (int i = 0; i < unique->_count; i++) {
        igVertexArrayHelper::vfunc64(source, *vertices, unique->get(i), i, &format);
    }
    (*vertices)->vfuncB4();
    func_00231980();
}

void igVertexArrayHelper::vfunc58(igGeometry* geometry) {
    vfunc54(geometry, 0x7FFFFFFF);
}

#ifdef NON_MATCHING
extern "C" void func_001AE0F0(unsigned int* out, const unsigned int* format, const unsigned int* other);
extern "C" void func_001AE030(unsigned int* out, const unsigned int* format, const unsigned int* other);

/* Min/max macros: the target evaluates the inner minimum twice, as a macro expansion does (alch210). */
#define IG_MIN(a, b) ((a) < (b) ? (a) : (b))
#define IG_MAX(a, b) ((a) > (b) ? (a) : (b))

/* Rebuilds attr's vertex array in a merged format: func_001AE030 of format and the part of the
   current format that other shares, with each count field (bits 4-7, 8-11, 16-19) at least
   format's and at most what the current format and other both have; the vertices are copied
   through slot 0x64. Nothing changes when the merged format is the current one.
   NON_MATCHING: 49 diff, registers in the count-field merge (the target reloads current; row). */
void igVertexArrayHelper::vfunc7C(igGeometryAttr* attr, unsigned int* format, unsigned int* other) {
    if (attr) {
        unsigned int current = *attr->_vertexArray->vfunc5C();
        unsigned char count16 = IG_MAX(IG_MIN((unsigned char)((current & 0xF0000) >> 16), (unsigned char)((*other & 0xF0000) >> 16)),
                                       (unsigned char)((*format & 0xF0000) >> 16));
        unsigned char count4 = IG_MAX(IG_MIN((unsigned char)((current & 0xF0) >> 4), (unsigned char)((*other & 0xF0) >> 4)),
                                       (unsigned char)((*format & 0xF0) >> 4));
        unsigned char count8 = IG_MAX(IG_MIN((unsigned char)((current & 0xF00) >> 8), (unsigned char)((*other & 0xF00) >> 8)),
                                       (unsigned char)((*format & 0xF00) >> 8));
        unsigned int merged;
        unsigned int common;
        func_001AE0F0(&common, &current, other);
        func_001AE030(&merged, &common, format);
        merged &= ~0xF0000;
        merged |= count16 << 16;
        merged &= ~0xF0;
        merged |= count4 << 4;
        merged &= ~0xF00;
        merged |= count8 << 8;
        if (merged != current) {
            igVertexArray* source = attr->_vertexArray;
            unsigned int count = source->_numVerts;
            unsigned int usage = source->_usageFlags;
            igRef<igVertexArray> array(igVertexArray::instantiateFromPool(func_00160E30(this)), igTakeOver);
            array->vfunc58(&merged, count, usage, NULL);
            unsigned int shared;
            func_001AE0F0(&shared, &current, other);
            for (unsigned int i = 0; i < count; i++) {
                vfunc64(source, array, i, i, &shared);
            }
            array->vfuncB4();
            attr->_vertexArray = array;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc7C__19igVertexArrayHelperFP14igGeometryAttrPUiPUi);
#endif

#ifdef NON_MATCHING
extern "C" void func_0013A970(igDataList* list, int index, int count);

/* Adds the edge (a, b) to an edge list kept as index pairs (smaller index first), with its face
   normal. An edge already there whose normal faces within threshold of this one is taken out
   instead (with its normal), so only unshared or creased edges stay. */
extern "C" void func_00232410(igIntList* edges, igVec3fList* normals, int a, int b, const igVec3f* normal, float threshold) {
    if (b < a) {
        int t = a;
        a = b;
        b = t;
    }
    int count = edges->_count;
    for (int i = 0; i < count; i += 2) {
        int j = i + 1;
        int* data = (int*)edges->_data;
        if (a == data[i] && b == data[j]) {
            if (normals) {
                int k = i / 2;
                if (!(((igVec3f*)normals->_data)[k].dot(*normal) < threshold)) {
                    func_0013A970(edges, i, 2);
                    func_0013A690(normals, k, sizeof(igVec3f));
                    return;
                }
            } else {
                func_0013A970(edges, i, 2);
                return;
            }
        }
    }
    int index = edges->getCount();
    if (index < edges->getCapacity()) {
        edges->_count++;
    } else {
        func_0013A480(edges, index + 1, sizeof(int));
    }
    ((int*)edges->_data)[index] = a;
    int index2 = edges->getCount();
    if (index2 < edges->getCapacity()) {
        edges->_count++;
    } else {
        func_0013A480(edges, index2 + 1, sizeof(int));
    }
    ((int*)edges->_data)[index2] = b;
    if (normals) {
        int index3 = normals->getCount();
        if (index3 < normals->getCapacity()) {
            normals->_count++;
        } else {
            func_0013A480(normals, index3 + 1, sizeof(igVec3f));
        }
        ((igVec3f*)normals->_data)[index3] = *normal;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00232410);
#endif

extern "C" void func_001DC4E0(igVec3f* out, const igVec3f* a, const igVec3f* b);

/* Face normal (not normalised) of the triangle i0 i1 i2 of array's positions: the cross product
   of the edges from i0 to i1 and from i0 to i2. */
extern "C" void func_00232640(igVec3f* normal, igVertexArray* array, int i0, int i1, int i2) {
    igVec3f p0;
    igVec3f p1;
    igVec3f p2;
    igVec3f edge1;
    igVec3f edge2;
    array->vfunc70(i0, &p0);
    array->vfunc70(i1, &p1);
    array->vfunc70(i2, &p2);
    edge1.x = p1.x - p0.x;
    edge1.y = p1.y - p0.y;
    edge1.z = p1.z - p0.z;
    edge2.x = p2.x - p0.x;
    edge2.y = p2.y - p0.y;
    edge2.z = p2.z - p0.z;
    func_001DC4E0(normal, &edge1, &edge2);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc94__19igVertexArrayHelperFP14igGeometryAttrff);

void igVertexArrayHelper::vfuncA8(igGeometryAttr* source, int count) {
    igRef<igGeometryAttr> attr(igGeometryAttr::instantiateFromPool(func_00160E30(this)), igTakeOver);
    attr->vfunc94(IG_GFX_DRAW_TRIANGLES, count, 0);
    unsigned int* format = source->_vertexArray->vfunc5C();
    attr->vfunc78(format, count * 3, 0, NULL);
    vfunc6C(attr, source, 0);
}

#ifdef NON_MATCHING
/* Splits the triangle at vertex index of attr's non-indexed triangles into four: every other
   triangle is copied through slot 0x6C, four triangles are added (slot 0xA8), the new edge
   vertices are interpolated at t0, t1 and t2 (slot 0x9C) and the four triangles filled in. */
void igVertexArrayHelper::vfunc98(igGeometryAttr* attr, unsigned int index, float t0, float t1, float t2) {
    if (!attr->_indexArray) {
        unsigned int numVerts = attr->_vertexArray->_numVerts;
        unsigned int total = numVerts + 9;
        unsigned int format = *attr->_vertexArray->vfunc5C();
        igRef<igGeometryAttr> newAttr(igGeometryAttr::instantiateFromPool(func_00160E30(this)), igTakeOver);
        newAttr->vfunc94(IG_GFX_DRAW_TRIANGLES, 0, 0);
        newAttr->vfunc78(&format, 0, 0, 0);
        igRef<igUnsignedIntList> list(igUnsignedIntList::instantiateFromPool(func_00160E30(this)), igTakeOver);
        unsigned int numTris = numVerts / 3;
        list->setCount(numTris, 4);
        for (unsigned int i = 0; i < numTris; i++) {
            list->set(i, i);
        }
        func_0013AA20(list, index / 3);
        vfunc6C(attr, newAttr, list);
        vfuncA8(newAttr, 4);
        igVertexArray* src = attr->_vertexArray;
        igVertexArray* dst = newAttr->_vertexArray;
        int first = numVerts - 3;
        int second = numVerts - 2;
        int third = numVerts - 1;
        int d = first;
        vfunc9C(src, dst, index, index + 1, d++, &format, t0);
        vfunc9C(src, dst, index + 1, index + 2, d++, &format, t1);
        vfunc9C(src, dst, index + 2, index, d++, &format, t2);
        vfunc64(dst, dst, first, d++, &format);
        vfunc64(src, dst, index + 1, d++, &format);
        vfunc64(dst, dst, second, d++, &format);
        vfunc64(dst, dst, second, d++, &format);
        vfunc64(src, dst, index + 2, d++, &format);
        vfunc64(dst, dst, third, d++, &format);
        vfunc64(dst, dst, third, d++, &format);
        vfunc64(src, dst, index, d++, &format);
        vfunc64(dst, dst, first, d, &format);
        attr->_vertexArray = dst;
        attr->vfunc94(IG_GFX_DRAW_TRIANGLES, total / 3, 0);
        dst->vfuncB4();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc98__19igVertexArrayHelperFP14igGeometryAttrUifff);
#endif

extern "C" void func_001DC4E0(igVec3f* out, const igVec3f* a, const igVec3f* b);
extern "C" float fabsf(float x);
/* The tangent and binormal of a triangle from its positions and texture coordinates, one
   component at a time: the cross product of the two edges (position component, u, v) gives
   the component as -n.y / n.x and -n.z / n.x; a component whose n.x is not above 1e-6 is left
   as it was. */
extern "C" void func_002338A0(igVec3f* tangent, igVec3f* binormal, const igVec3f* p0, const igVec3f* p1,
                              const igVec3f* p2, const igVec2f* t0, const igVec2f* t1, const igVec2f* t2) {
    igVec3f e1;
    igVec3f e2;
    igVec3f n;
    e1.set(p1->x - p0->x, t1->x - t0->x, t1->y - t0->y);
    e2.set(p2->x - p0->x, t2->x - t0->x, t2->y - t0->y);
    func_001DC4E0(&n, &e1, &e2);
    if (fabsf(n.x) > 1e-6) {
        tangent->x = -n.y / n.x;
        binormal->x = -n.z / n.x;
    }
    e1.set(p1->y - p0->y, t1->x - t0->x, t1->y - t0->y);
    e2.set(p2->y - p0->y, t2->x - t0->x, t2->y - t0->y);
    func_001DC4E0(&n, &e1, &e2);
    if (fabsf(n.x) > 1e-6) {
        tangent->y = -n.y / n.x;
        binormal->y = -n.z / n.x;
    }
    e1.set(p1->z - p0->z, t1->x - t0->x, t1->y - t0->y);
    e2.set(p2->z - p0->z, t2->x - t0->x, t2->y - t0->y);
    func_001DC4E0(&n, &e1, &e2);
    if (fabsf(n.x) > 1e-6) {
        tangent->z = -n.y / n.x;
        binormal->z = -n.z / n.x;
    }
}

#ifdef NON_MATCHING
extern "C" void func_002338A0(igVec3f* tangent, igVec3f* binormal, const igVec3f* p0, const igVec3f* p1,
                              const igVec3f* p2, const igVec2f* t0, const igVec2f* t1, const igVec2f* t2);

/* igVertexArrayHelper's per-triangle tangent space: the tangent and binormal of the triangle
   (i0, i1, i2) from the locked positions and texture coordinates, added to each of its three
   vertices' entries in the two lists. */
extern "C" void func_00233B80(int i0, int i1, int i2, igVertexArrayLock positions, igVertexArrayLock texCoords,
                              igRef<igVec3fList> tangents, igRef<igVec3fList> binormals) {
    igVec3f tangent;
    igVec3f binormal;
    func_002338A0(&tangent, &binormal, (const igVec3f*)(positions._data + i0 * positions._stride),
                  (const igVec3f*)(positions._data + i1 * positions._stride),
                  (const igVec3f*)(positions._data + i2 * positions._stride),
                  (const igVec2f*)(texCoords._data + i0 * texCoords._stride),
                  (const igVec2f*)(texCoords._data + i1 * texCoords._stride),
                  (const igVec2f*)(texCoords._data + i2 * texCoords._stride));
    ((igVec3f*)tangents->_data)[i0] += tangent;
    ((igVec3f*)tangents->_data)[i1] += tangent;
    ((igVec3f*)tangents->_data)[i2] += tangent;
    ((igVec3f*)binormals->_data)[i0] += binormal;
    ((igVec3f*)binormals->_data)[i1] += binormal;
    ((igVec3f*)binormals->_data)[i2] += binormal;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", func_00233B80);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfuncAC__19igVertexArrayHelperFP14igGeometryAttri);

#ifdef NON_MATCHING
/* hand: alch378. Non-indexed triangles only (slot 0x74 drops the index array first): a copy of
   the vertex array with normals added (format bit 2), each triangle's three vertices given the
   unit normal of its face (cross product of the two edges from the first position). An array
   that already has normals is left alone. */
void igVertexArrayHelper::vfunc90(igGeometryAttr* attr) {
    if (attr->_primType != IG_GFX_DRAW_TRIANGLES) {
        return;
    }
    if (attr->_indexArray) {
        vfunc74(attr);
    }
    igVertexArray* source = attr->_vertexArray;
    unsigned int count = source->_numVerts;
    unsigned int format = *source->vfunc5C();
    if (format & 2) {
        return;
    }
    format |= 2;
    igRef<igVertexArray> result(igVertexArray::instantiateFromPool(func_00160E30(this)), igTakeOver);
    result->vfunc58(&format, count, 0, NULL);
    format &= ~2;
    for (unsigned int i = 0; i < count; i++) {
        vfunc64(source, result, i, i, &format);
    }
    int numPrims = attr->_numPrims;
    for (int t = 0; t < numPrims; t++) {
        igVec3f* p0;
        int i0 = t * 3;
        p0 = source->vfunc74(i0);
        int i1 = i0 + 1;
        igVec3f n;
        igVec3f e1(*source->vfunc74(i1));
        int i2 = i0 + 2;
        igVec3f e2(*source->vfunc74(i2));
        e2.x -= p0->x;
        e2.y -= p0->y;
        e2.z -= p0->z;
        e1.x -= p0->x;
        e1.y -= p0->y;
        e1.z -= p0->z;
        func_001DC4E0(&n, &e1, &e2);
        float scale = 1.0f / sqrtf(n.x * n.x + n.y * n.y + n.z * n.z);
        n.x *= scale;
        n.y *= scale;
        n.z *= scale;
        result->vfunc78(i0, &n);
        result->vfunc78(i1, &n);
        result->vfunc78(i2, &n);
    }
    attr->_vertexArray = result;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc90__19igVertexArrayHelperFP14igGeometryAttr);
#endif

void igVertexArrayHelper::vfuncA4(igGeometryAttr* attr) {
    if (attr->_primType == IG_GFX_DRAW_TRIANGLES && attr->_offset == 0 && attr->_indexArray) {
        vfuncB0(attr->_indexArray);
        attr->vfunc94(IG_GFX_DRAW_TRIANGLES, attr->_indexArray->_numIndices / 3, 0);
    }
}

#ifdef NON_MATCHING
/* hand: alch443. Drops the degenerate triangles of an index list: each triangle with two equal
   indices is skipped, the rest are packed to the front, then the list is resized. */
void igVertexArrayHelper::vfuncB0(igIndexArray* indices) {
    int count = indices->_numIndices;
    int remaining = count;
    int out = 0;
    int i = 0;
    while (i < count) {
        unsigned int a = indices->vfunc80(i);
        unsigned int b = indices->vfunc80(i + 1);
        unsigned int c = indices->vfunc80(i + 2);
        if (a == b || b == c || a == c) {
            remaining -= 3;
        } else {
            indices->vfunc74(out, a);
            indices->vfunc74(out + 1, b);
            indices->vfunc74(out + 2, c);
            out += 3;
        }
        i += 3;
    }
    indices->vfunc58(remaining, indices->_usageFlags, indices->_dataSize, NULL);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfuncB0__19igVertexArrayHelperFP12igIndexArray);
#endif

/* hand: alch163. Splits each indexed triangle attribute of the geometry with slot 0xA4. */
void igVertexArrayHelper::vfuncA0(igGeometry* geometry) {
    for (int i = 0; i < geometry->_attributes->_count; i++) {
        igAttr* object = ((igAttr**)geometry->_attributes->_data)[i];
        igGeometryAttr* attr;
        if (object && ig_object_is_of_type(object, igGeometryAttr::_Meta)) {
            attr = (igGeometryAttr*)object;
        } else {
            attr = NULL;
        }
        if (attr && attr->_primType == IG_GFX_DRAW_TRIANGLES && attr->_indexArray) {
            vfuncA4(attr);
        }
    }
}

void igPsx2EnvironmentMapShader::vfunc20(int arg) {
    igEnvironmentMapShader2::vfunc20(arg);
}

void igPsx2EnvironmentMapShader::vfunc24() {
    if (!func_0015D920(getMeta(), true)) {
        vfuncC0();
    }
    igEnvironmentMapShader2::vfunc24();
}

/* Slot 0x50: returns igPsx2EnvironmentMapShader's meta object. */
igMetaObject* igPsx2EnvironmentMapShader::getMeta() {
    return _Meta;
}


/* The shared attributes igPsx2EnvironmentMapShader::vfuncBC creates. */
igRef<igMatrixOptStateAttr> D_00474040(NULL);
igRef<igTextureMatrixStateAttr> D_00474058(NULL);
igRef<igTextureStateAttr> D_00474070(NULL);
igRef<igTextureStateAttr> D_00474088(NULL);
igRef<igTextureStateAttr> D_004740A0(NULL);
igRef<igTextureStateAttr> D_004740B8(NULL);
igRef<igBlendFunctionAttr> D_004740D0(NULL);
igRef<igBlendFunctionAttr> D_004740E8(NULL);
igRef<igColorMaskAttr> D_00474100(NULL);
igRef<igPixelPipelineModeAttr> D_00474118(NULL);
igRef<igBlendFunctionAttr> D_00474130(NULL);

/* hand: alch397. Creates the base shader's shared attributes, then the PS2 passes' own shared
   attributes on first use. */
void igPsx2EnvironmentMapShader::vfuncBC(igCapabilityManager* manager) {
    igEnvironmentMapShader2::vfuncBC(manager);
    if (!D_00474040) {
        D_00474040.instantiate(func_00160E30(this));
        D_00474040->setEnabled(false);
        D_00474058.instantiate(func_00160E30(this));
        D_00474058->setEnabled(false);
        D_00474058->setCachedUnitID(0);
    }
    if (!D_00474130) {
        D_00474130.instantiate(func_00160E30(this));
        D_00474130->setCachedUnitID(1);
        D_00474130->setSrc((IG_GFX_BLENDING_FUNCTION)0);
        D_00474130->setDst((IG_GFX_BLENDING_FUNCTION)4);
    }
    if (!D_00474118) {
        D_00474118.instantiate(func_00160E30(this));
        D_00474118->_pipelineMode = (IG_GFX_PIXEL_PIPELINE_MODE)3;
    }
    if (!D_00474070) {
        D_00474070.instantiate(func_00160E30(this));
        D_00474070->setEnabled(true);
        D_00474070->setCachedUnitID(1);
    }
    if (!D_00474088) {
        D_00474088.instantiate(func_00160E30(this));
        D_00474088->setEnabled(true);
        D_00474088->setCachedUnitID(2);
    }
    if (!D_004740A0) {
        D_004740A0.instantiate(func_00160E30(this));
        D_004740A0->setEnabled(false);
        D_004740A0->setCachedUnitID(1);
    }
    if (!D_004740B8) {
        D_004740B8.instantiate(func_00160E30(this));
        D_004740B8->setEnabled(false);
        D_004740B8->setCachedUnitID(2);
    }
    if (!D_004740D0) {
        D_004740D0.instantiate(func_00160E30(this));
        D_004740D0->setCachedUnitID(1);
        D_004740D0->setSrc((IG_GFX_BLENDING_FUNCTION)1);
        D_004740D0->setDst((IG_GFX_BLENDING_FUNCTION)1);
    }
    if (!D_004740E8) {
        D_004740E8.instantiate(func_00160E30(this));
        D_004740E8->setCachedUnitID(2);
        D_004740E8->setSrc((IG_GFX_BLENDING_FUNCTION)1);
        D_004740E8->setDst((IG_GFX_BLENDING_FUNCTION)1);
    }
    if (!D_00474100) {
        D_00474100.instantiate(func_00160E30(this));
        D_00474100->vfunc78(false, false, false, true);
    }
}
/* Releases and clears the shared attributes, then runs igEnvironmentMapShader2's slot. */
void igPsx2EnvironmentMapShader::vfuncC0() {
    D_00474040 = NULL;
    D_00474058 = NULL;
    D_00474070 = NULL;
    D_00474088 = NULL;
    D_004740A0 = NULL;
    D_004740B8 = NULL;
    D_004740D0 = NULL;
    D_004740E8 = NULL;
    D_00474100 = NULL;
    D_00474118 = NULL;
    D_00474130 = NULL;
    igEnvironmentMapShader2::vfuncC0();
}

extern "C" void func_00114410(igTextureCubeAttr* attr, int mode);
/* The PS2 set-up: a sphere-mapped environment texture, a gloss image in format 1, then fresh
   tex-gen matrix, blend-function and multi-pass attrs. */
void igPsx2EnvironmentMapShader::vfuncC4(igCapabilityManager* manager) {
    igEnvironmentMapShader2::vfuncC4(manager);
    _envMapTexture->_applyType = igTextureCubeAttr::SPHERE_MAP;
    bool hasImage = _envMapTexture->getImage(0) != NULL;
    if (!hasImage) {
        func_00211920(_envMapTexture);
    }
    if (_glossMapTexture && _glossMapTexture->getImage(0) && _glossMapTexture->getImage(0)->_pfmt == 0) {
        _glossMapTexture->getImage(0)->vfunc70((IG_GFX_TEXTURE_FORMAT)1);
    }
    if (_discardUnusedImages) {
        func_00114410(_envMapTexture, 1);
    }
    _envMapCoordSource->setMode((IG_GFX_TEXTURE_COORD_SOURCE)2);
    _envMapTexGenMatrix.instantiate(func_00160E30(this));
    _envMapBlendFunc.instantiate(func_00160E30(this));
    _envMapBlendFunc->setSrc((IG_GFX_BLENDING_FUNCTION)1);
    _envMapBlendFunc->setDst((IG_GFX_BLENDING_FUNCTION)1);
    _multiPassEnable.instantiate(func_00160E30(this));
}

/* Releases the shader's PS2 attributes after the base class's step. */
void igPsx2EnvironmentMapShader::vfuncC8(igCapabilityManager* manager) {
    igEnvironmentMapShader2::vfuncC8(manager);
    _envMapBlendFunc = NULL;
    _envMapTexGenMatrix = NULL;
    _multiPassEnable = NULL;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfuncAC__26igPsx2EnvironmentMapShaderFP11igTraversal);

extern "C" void func_00235FC0(igPsx2EnvironmentMapShader* shader, igCapabilityManager* manager);
extern "C" void func_002363E0(igPsx2EnvironmentMapShader* shader, igCapabilityManager* manager);
extern "C" void func_00236790(igPsx2EnvironmentMapShader* shader, igCapabilityManager* manager);
extern "C" void func_00236BE0(igPsx2EnvironmentMapShader* shader, igCapabilityManager* manager);

/* hand: rename41. Releases and rebuilds the shader's attributes, then picks the PS2 pass builder
   by transparency, the gloss map and the manager's capability 0x16 level. */
void igPsx2EnvironmentMapShader::vfuncB8(igCapabilityManager* manager) {
    vfuncC8(manager);
    _configured = true;
    if (_envMapTexture) {
        vfuncBC(manager);
        vfuncC4(manager);
        _useRenderPackage = true;
        int level = manager->vfunc54(0x16);
        if (!_isTransparent && level > 2 && _glossMapTexture) {
            func_00236BE0(this, manager);
        } else if (_glossMapTexture) {
            func_00236790(this, manager);
        } else if (!_isTransparent && level > 1) {
            func_00235FC0(this, manager);
        } else {
            func_002363E0(this, manager);
        }
    }
}

/* Builds the PS2 environment-map shader's multi-pass set-up: one push and one pop attribute list
   holding a two-pass multi-pass attribute, the shared and the shader's own environment-map
   attributes, the reflection blend (mode 11 with a constant of 128 * amount when the amount is
   not 1, clamped to 0..1) and, with a diffuse texture bind, a fresh bind of the same texture on
   unit 1 with the diffuse function and coordinate source moved to unit 1. */
extern "C" void func_00235FC0(igPsx2EnvironmentMapShader* shader, igCapabilityManager* manager) {
    igRef<igAttrList> push(igAttrList::instantiateFromPool(func_00160E30(shader)), igTakeOver);
    igRef<igAttrList> pop(igAttrList::instantiateFromPool(func_00160E30(shader)), igTakeOver);
    func_00161B00(shader->_attrPushLists, push);
    func_00161B00(shader->_attrPopLists, pop);
    shader->_multiPassEnable->setNumPasses(2);
    func_00161B00(push, shader->_multiPassEnable);
    func_00161B00(pop, shader->_multiPassEnable);
    func_00161B00(push, D_00474118);
    func_00161B00(pop, D_00474118);
    func_00161B00(push, shader->_envMapTexGenMatrix);
    func_00161B00(pop, shader->_envMapTexGenMatrix);
    func_00161B00(push, D_00473D48);
    func_00161B00(pop, D_00473D48);
    func_00161B00(push, shader->_envMapCoordSource);
    func_00161B00(pop, shader->_envMapCoordSource);
    func_00161B00(push, D_00474058);
    func_00161B00(pop, D_00474058);
    func_00161B00(push, shader->_envMapTextureBind);
    func_00161B00(pop, shader->_envMapTextureBind);
    shader->_envMapTextureFunc->_mode = 0;
    func_00161B00(push, shader->_envMapTextureFunc);
    func_00161B00(pop, shader->_envMapTextureFunc);
    if (shader->_reflectionAmount != 1.0f) {
        if (shader->_reflectionAmount > 1.0f || shader->_reflectionAmount < 0.0f) {
            shader->_reflectionAmount = 1.0f;
        }
        shader->_envMapBlendFunc->setSrc((IG_GFX_BLENDING_FUNCTION)11);
        shader->_envMapBlendFunc->_blendConstant = 128.0f * shader->_reflectionAmount;
    } else {
        shader->_envMapBlendFunc->setSrc((IG_GFX_BLENDING_FUNCTION)1);
    }
    shader->_envMapBlendFunc->setDst((IG_GFX_BLENDING_FUNCTION)0);
    func_00161B00(push, shader->_envMapBlendFunc);
    func_00161B00(pop, shader->_envMapBlendFunc);
    func_00161B00(push, D_004740D0);
    func_00161B00(pop, D_004740D0);
    func_00161B00(push, D_00473D40);
    func_00161B00(pop, D_00473D40);
    if (shader->_diffuseTextureBind) {
        func_00161B00(push, D_00474070);
        func_00161B00(pop, D_00474070);
        igRef<igTextureBindAttr> bind(igTextureBindAttr::instantiateFromPool(func_00160E30(shader)), igTakeOver);
        bind->setCachedUnitID(1);
        bind->vfunc7C(shader->_diffuseTextureBind->_texture);
        func_00161B00(push, bind);
        func_00161B00(pop, bind);
        shader->_diffuseTextureFunc->setCachedUnitID(1);
        shader->_diffuseCoordSource->setCachedUnitID(1);
        func_00161B00(push, shader->_diffuseTextureFunc);
        func_00161B00(pop, shader->_diffuseTextureFunc);
        func_00161B00(push, shader->_diffuseCoordSource);
        func_00161B00(pop, shader->_diffuseCoordSource);
    } else {
        func_00161B00(push, D_004740A0);
        func_00161B00(pop, D_004740A0);
    }
}

/* hand: alch370. Builds the PS2 environment-map shader's two passes: a push and a pop attribute
   list for each, appended to _attrPushLists/_attrPopLists, filled with the shared and the shader's
   own attributes (the diffuse ones only with a diffuse texture bind); a reflection amount other
   than 1 (clamped to 0..1) sets the blend function to mode 11 with a constant of 128 * amount. */
extern "C" void func_002363E0(igPsx2EnvironmentMapShader* shader, igCapabilityManager* manager) {
    igRef<igAttrList> push1(igAttrList::instantiateFromPool(func_00160E30(shader)), igTakeOver);
    igRef<igAttrList> pop1(igAttrList::instantiateFromPool(func_00160E30(shader)), igTakeOver);
    func_00161B00(shader->_attrPushLists, push1);
    func_00161B00(shader->_attrPopLists, pop1);
    igRef<igAttrList> push2(igAttrList::instantiateFromPool(func_00160E30(shader)), igTakeOver);
    igRef<igAttrList> pop2(igAttrList::instantiateFromPool(func_00160E30(shader)), igTakeOver);
    func_00161B00(shader->_attrPushLists, push2);
    func_00161B00(shader->_attrPopLists, pop2);
    func_00161B00(push1, D_00474040);
    func_00161B00(pop2, D_00474040);
    if (shader->_diffuseTextureBind) {
        func_00161B00(push1, D_00473D40);
        func_00161B00(pop2, D_00473D40);
        func_00161B00(push1, shader->_diffuseTextureBind);
        func_00161B00(pop1, shader->_diffuseTextureBind);
        func_00161B00(push1, shader->_diffuseTextureFunc);
        func_00161B00(pop1, shader->_diffuseTextureFunc);
        func_00161B00(push1, shader->_diffuseBlendState);
        func_00161B00(pop1, shader->_diffuseBlendState);
        func_00161B00(push1, shader->_diffuseCoordSource);
        func_00161B00(pop1, shader->_diffuseCoordSource);
    } else {
        func_00161B00(push2, D_00473D40);
        func_00161B00(pop2, D_00473D40);
    }
    func_00161B00(push2, shader->_envMapTexGenMatrix);
    func_00161B00(pop2, shader->_envMapTexGenMatrix);
    func_00161B00(push2, D_00473D48);
    func_00161B00(pop2, D_00473D48);
    if (shader->_reflectionAmount != 1.0f) {
        if (shader->_reflectionAmount > 1.0f || shader->_reflectionAmount < 0.0f) {
            shader->_reflectionAmount = 1.0f;
        }
        shader->_envMapBlendFunc->setSrc((IG_GFX_BLENDING_FUNCTION)11);
        shader->_envMapBlendFunc->_blendConstant = 128.0f * shader->_reflectionAmount;
    }
    func_00161B00(push2, shader->_envMapBlendFunc);
    func_00161B00(pop2, shader->_envMapBlendFunc);
    func_00161B00(push2, shader->_envMapCoordSource);
    func_00161B00(pop2, shader->_envMapCoordSource);
    func_00161B00(push2, D_00474058);
    func_00161B00(pop2, D_00474058);
    func_00161B00(push2, shader->_envMapTextureBind);
    func_00161B00(pop2, shader->_envMapTextureBind);
    shader->_envMapTextureFunc->_mode = 0;
    func_00161B00(push2, shader->_envMapTextureFunc);
    func_00161B00(pop2, shader->_envMapTextureFunc);
}

/* Builds the PS2 environment-map shader's three passes when it has a gloss map: pass 1 the diffuse
   texture (with a diffuse bind), pass 2 the gloss map, pass 3 the environment map with the blend
   function's source set to 8. D_00474040 and D_00473D40 are popped after the last pass. */
extern "C" void func_00236790(igPsx2EnvironmentMapShader* shader, igCapabilityManager* manager) {
    igRef<igAttrList> push1(igAttrList::instantiateFromPool(func_00160E30(shader)), igTakeOver);
    igRef<igAttrList> pop1(igAttrList::instantiateFromPool(func_00160E30(shader)), igTakeOver);
    func_00161B00(shader->_attrPushLists, push1);
    func_00161B00(shader->_attrPopLists, pop1);
    igRef<igAttrList> push2(igAttrList::instantiateFromPool(func_00160E30(shader)), igTakeOver);
    igRef<igAttrList> pop2(igAttrList::instantiateFromPool(func_00160E30(shader)), igTakeOver);
    func_00161B00(shader->_attrPushLists, push2);
    func_00161B00(shader->_attrPopLists, pop2);
    igRef<igAttrList> push3(igAttrList::instantiateFromPool(func_00160E30(shader)), igTakeOver);
    igRef<igAttrList> pop3(igAttrList::instantiateFromPool(func_00160E30(shader)), igTakeOver);
    func_00161B00(shader->_attrPushLists, push3);
    func_00161B00(shader->_attrPopLists, pop3);
    func_00161B00(push1, D_00474040);
    func_00161B00(pop3, D_00474040);
    if (shader->_diffuseTextureBind) {
        func_00161B00(push1, D_00473D40);
        func_00161B00(pop3, D_00473D40);
        func_00161B00(push1, shader->_diffuseTextureBind);
        func_00161B00(pop1, shader->_diffuseTextureBind);
        func_00161B00(push1, shader->_diffuseTextureFunc);
        func_00161B00(pop1, shader->_diffuseTextureFunc);
        func_00161B00(push1, shader->_diffuseBlendState);
        func_00161B00(pop1, shader->_diffuseBlendState);
        func_00161B00(push1, shader->_diffuseCoordSource);
        func_00161B00(pop1, shader->_diffuseCoordSource);
    } else {
        func_00161B00(push2, D_00473D40);
        func_00161B00(pop3, D_00473D40);
    }
    shader->_envMapTextureFunc->_mode = 0;
    func_00161B00(push2, shader->_envMapTextureFunc);
    func_00161B00(pop3, shader->_envMapTextureFunc);
    func_00161B00(push2, D_00473D50);
    func_00161B00(pop2, D_00473D50);
    func_00161B00(push2, shader->_glossMapCoordSource);
    func_00161B00(pop2, shader->_glossMapCoordSource);
    func_00161B00(push2, shader->_glossMapTextureBind);
    func_00161B00(pop2, shader->_glossMapTextureBind);
    func_00161B00(push2, D_00474100);
    func_00161B00(pop2, D_00474100);
    func_00161B00(push2, D_00473D68);
    func_00161B00(pop2, D_00473D68);
    func_00161B00(push3, shader->_envMapTexGenMatrix);
    func_00161B00(pop3, shader->_envMapTexGenMatrix);
    func_00161B00(push3, D_00473D48);
    func_00161B00(pop3, D_00473D48);
    shader->_envMapBlendFunc->setSrc((IG_GFX_BLENDING_FUNCTION)8);
    func_00161B00(push3, shader->_envMapBlendFunc);
    func_00161B00(pop3, shader->_envMapBlendFunc);
    func_00161B00(push3, shader->_envMapCoordSource);
    func_00161B00(pop3, shader->_envMapCoordSource);
    func_00161B00(push3, D_00474058);
    func_00161B00(pop3, D_00474058);
    func_00161B00(push3, shader->_envMapTextureBind);
    func_00161B00(pop3, shader->_envMapTextureBind);
}

/* Builds the PS2 environment-map shader's single three-pass set-up with a gloss map (the multi-pass
   attribute set to 3): the environment map, the gloss map on texture unit 1 (a gloss coordinate
   source shared with the diffuse one is replaced by a new one first) and, with a diffuse bind, a
   new bind of the diffuse texture with its function and coordinate source on unit 2. */
extern "C" void func_00236BE0(igPsx2EnvironmentMapShader* shader, igCapabilityManager* manager) {
    if (shader->_glossMapCoordSource == shader->_diffuseCoordSource) {
        shader->_glossMapCoordSource = igRef<igTextureCoordSourceAttr>(igTextureCoordSourceAttr::instantiateFromPool(func_00160E30(shader)), igTakeOver);
        shader->_glossMapCoordSource->setMode((IG_GFX_TEXTURE_COORD_SOURCE)0);
        shader->_glossMapCoordSource->setTexCoordIndex(shader->_glossTextureCoordIndex);
    }
    igRef<igAttrList> push(igAttrList::instantiateFromPool(func_00160E30(shader)), igTakeOver);
    igRef<igAttrList> pop(igAttrList::instantiateFromPool(func_00160E30(shader)), igTakeOver);
    func_00161B00(shader->_attrPushLists, push);
    func_00161B00(shader->_attrPopLists, pop);
    shader->_multiPassEnable->setNumPasses(3);
    func_00161B00(push, shader->_multiPassEnable);
    func_00161B00(pop, shader->_multiPassEnable);
    func_00161B00(push, D_00474118);
    func_00161B00(pop, D_00474118);
    func_00161B00(push, D_00473D48);
    func_00161B00(pop, D_00473D48);
    func_00161B00(push, shader->_envMapTexGenMatrix);
    func_00161B00(pop, shader->_envMapTexGenMatrix);
    func_00161B00(push, D_00473D40);
    func_00161B00(pop, D_00473D40);
    func_00161B00(push, shader->_envMapCoordSource);
    func_00161B00(pop, shader->_envMapCoordSource);
    func_00161B00(push, D_00474058);
    func_00161B00(pop, D_00474058);
    func_00161B00(push, shader->_envMapTextureBind);
    func_00161B00(pop, shader->_envMapTextureBind);
    shader->_envMapTextureFunc->_mode = 0;
    func_00161B00(push, shader->_envMapTextureFunc);
    func_00161B00(pop, shader->_envMapTextureFunc);
    shader->_envMapBlendFunc->setSrc((IG_GFX_BLENDING_FUNCTION)1);
    shader->_envMapBlendFunc->setDst((IG_GFX_BLENDING_FUNCTION)0);
    func_00161B00(push, shader->_envMapBlendFunc);
    func_00161B00(pop, shader->_envMapBlendFunc);
    func_00161B00(push, D_00473D68);
    func_00161B00(pop, D_00473D68);
    shader->_glossMapCoordSource->setCachedUnitID(1);
    func_00161B00(push, shader->_glossMapCoordSource);
    func_00161B00(pop, shader->_glossMapCoordSource);
    shader->_glossMapTextureBind->setCachedUnitID(1);
    func_00161B00(push, shader->_glossMapTextureBind);
    func_00161B00(pop, shader->_glossMapTextureBind);
    func_00161B00(push, D_00474070);
    func_00161B00(pop, D_00474070);
    shader->_glossMapTextureFunc->setCachedUnitID(1);
    shader->_glossMapTextureFunc->_mode = 0;
    func_00161B00(push, shader->_glossMapTextureFunc);
    func_00161B00(pop, shader->_glossMapTextureFunc);
    func_00161B00(push, D_00474130);
    func_00161B00(pop, D_00474130);
    func_00161B00(push, D_004740E8);
    func_00161B00(pop, D_004740E8);
    if (shader->_diffuseTextureBind) {
        func_00161B00(push, D_00474088);
        func_00161B00(pop, D_00474088);
        igRef<igTextureBindAttr> bind(igTextureBindAttr::instantiateFromPool(func_00160E30(shader)), igTakeOver);
        bind->setCachedUnitID(2);
        bind->vfunc7C(shader->_diffuseTextureBind->_texture);
        func_00161B00(push, bind);
        func_00161B00(pop, bind);
        shader->_diffuseTextureFunc->setCachedUnitID(2);
        shader->_diffuseCoordSource->setCachedUnitID(2);
        func_00161B00(push, shader->_diffuseTextureFunc);
        func_00161B00(pop, shader->_diffuseTextureFunc);
        func_00161B00(push, shader->_diffuseCoordSource);
        func_00161B00(pop, shader->_diffuseCoordSource);
    } else {
        func_00161B00(push, D_004740B8);
        func_00161B00(pop, D_004740B8);
    }
}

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

/* True when the group has at least one child. */
bool igGroup::vfunc5C() {
    int count = _childList ? _childList->_count : 0;
    return count > 0;
}

/* Kind number of slot 0x88: 0 for a plain group (igGeometry gives 1). */
int igGroup::vfunc88() {
    return 0;
}

/* Replaces the node's _flags with arg. */
void igNode::setFlags(int arg) {
    _flags = arg;
}

/* Slot 0x50: returns igVertexArrayHelper's meta object. */
igMetaObject* igVertexArrayHelper::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igTraversal's meta object. */
igMetaObject* igTraversal::getMeta() {
    return _Meta;
}

/* Sets the user time _timeLong. */
void igTraversal::setTimeLong(long time) {
    _timeLong = time;
}

/* Slot 0x50: returns igTransformSequence1_5's meta object. */
igMetaObject* igTransformSequence1_5::getMeta() {
    return _Meta;
}


/* Forwards to slot 0x5C (rotation at a time). */
bool igTransformSequence1_5::vfuncCC(igQuaternionf* q, long time) {
    return vfunc5C(q, time);
}


/* Forwards to slot 0x64 (rotation and translation at a time). */
bool igTransformSequence1_5::vfuncD0(igQuaternionf* q, igVec3f* t, long time) {
    return vfunc64(q, t, time);
}

/* Removes key frame index from the time list and from each driven channel's key list. */
void igTransformSequence1_5::vfunc88(int index) {
    func_0013A690(_timeListLong, index, sizeof(long));
    if (_drivenChannels & 1) {
        func_0013A690(_xlateList, index, sizeof(igVec3f));
    }
    if (_drivenChannels & 2 || _drivenChannels & 4) {
        func_0013A690(_quatList, index, sizeof(igQuaternionf));
    }
    if (_drivenChannels & 8) {
        func_0013A690(_scaleList, index, sizeof(igVec3f));
    }
}

/* Sets the key count: the time list always, each channel's list when its flag is driven
   (1 translation, 2 or 4 rotation, 8 scale). */
void igTransformSequence1_5::vfunc90(int count) {
    _timeListLong->setCount(count, sizeof(long));
    if (_drivenChannels & 1) {
        _xlateList->setCount(count, sizeof(igVec3f));
    }
    if (_drivenChannels & 2 || _drivenChannels & 4) {
        _quatList->setCount(count, sizeof(igQuaternionf));
    }
    if (_drivenChannels & 8) {
        _scaleList->setCount(count, sizeof(igVec3f));
    }
}

/* Sets key index's time when index is in range. */
void igTransformSequence1_5::vfuncD4(int index, long time) {
    igLongList* list = _timeListLong;
    if (list->_count && index >= 0 && index < list->_count) {
        ((long*)list->_data)[index] = time;
    }
}

/* Sets translation key index when the channel is driven and index is in range. */
void igTransformSequence1_5::vfunc98(int index, const igVec3f& value) {
    if (_drivenChannels & 1) {
        igVec3fList* list = _xlateList;
        if (list->_count && index >= 0 && index < list->_count) {
            ((igVec3f*)list->_data)[index] = value;
        }
    }
}

/* Sets quaternion key index when the quaternion channel (bit 2) is driven and index is in range. */
void igTransformSequence1_5::vfuncA8(int index, const igQuaternionf& value) {
    if (_drivenChannels & 2) {
        igQuaternionfList* list = _quatList;
        if (list->_count && index >= 0 && index < list->_count) {
            ((igQuaternionf*)list->_data)[index] = value;
        }
    }
}

/* Writes Euler key index as (x, y, z, 0) in the quaternion list when channel bit 4 is driven,
   without a range check. */
void igTransformSequence1_5::vfuncB4(int index, const igVec3f& value) {
    if (_drivenChannels & 4) {
        float z = value.z;
        float y = value.y;
        float x = value.x;
        igQuaternionf* q = &((igQuaternionf*)_quatList->_data)[index];
        q->x = x;
        q->y = y;
        q->z = z;
        q->w = 0.0f;
    }
}

/* Sets scale key index when the scale channel (bit 8) is driven and index is in range. */
void igTransformSequence1_5::vfuncBC(int index, const igVec3f& value) {
    if (_drivenChannels & 8) {
        igVec3fList* list = _scaleList;
        if (list->_count && index >= 0 && index < list->_count) {
            ((igVec3f*)list->_data)[index] = value;
        }
    }
}

/* Returns the time added to every key time. */
long igTransformSequence1_5::getKeyframeTimeOffset() {
    return _keyframeTimeOffset;
}

/* Sets the animation's length in nanoseconds. */
void igTransformSequence1_5::setAnimationDuration(long duration) {
    _animationDuration = duration;
}

/* After a read, a duration of -1 becomes the last key time minus the first. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1DDC30", vfunc40__22igTransformSequence1_5Fv);

bool igTransformSequence::vfunc58(igMatrix44f& m, long time, int* extra, int extra2) {
    return vfunc54(m, time);
}

void igTransformSequence::setUniformTimeEnabled(bool uniformTimeEnabled) {
    _uniformTimeEnabled = uniformTimeEnabled;
}

void igTransformSequence::vfunc7C() {
    _lastTime = 1;
}

/* Slot 0x50: returns igTransformSequence's meta object. */
igMetaObject* igTransformSequence::getMeta() {
    return _Meta;
}


bool igTransformSequence::vfunc60(igQuaternionf* q, long time, int* extra, int extra2) {
    float m[4][4];
    bool ok = vfunc58(*(igMatrix44f*)m, time, extra, extra2);
    func_001DBAC0(q, (const igMatrix44f*)m);
    return ok;
}


bool igTransformSequence::vfuncCC(igQuaternionf* q, long time) {
    return vfunc5C(q, time);
}


bool igTransformSequence::vfuncD0(igQuaternionf* q, igVec3f* t, long time) {
    return vfunc64(q, t, time);
}

/* Copies m into the transform's matrix _m. */
void igTransform::setM(const igMatrix44f& m) {
    _m = m;
}

/* Sets _target; a transform with a target is skipped when bounding boxes are transformed
   (func_00203180). */
void igTransform::setTarget(int target) {
    _target = target;
}

/* Slot 0x50: returns igTimeTransform1_5's meta object. */
igMetaObject* igTimeTransform1_5::getMeta() {
    return _Meta;
}

void igTimeTransform1_5::setBiasLong(long bias) {
    _biasLong = bias;
}

long igTimeTransform1_5::getBiasLong() {
    return _biasLong;
}

void igTimeTransform1_5::setScaleFloat(float scale) {
    _scaleFloat = scale;
}

float igTimeTransform1_5::getScaleFloat() {
    return _scaleFloat;
}

/* Base body of slot 0x74 (release what the node keeps in the visual context): nothing to
   release. */
void igNode::vfunc74() {
}

int igShaderProcessor::vfunc54(igSimpleShader* shader) {
    return 0;
}

/* Slot 0x50: returns igSorter's meta object. */
igMetaObject* igSorter::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igSkeleton's meta object. */
igMetaObject* igSkeleton::getMeta() {
    return _Meta;
}

int igSkeleton::getJointCount() {
    return _jointCount;
}

const char* igSkeleton::vfunc60(int index) {
    const char* name = ((igSkeletonBoneInfo**)_boneInfoList->_data)[index]->_name._string;
    if (name) {
        return name;
    }
    return D_0042F108;
}

int igSkeleton::vfunc68(int index) {
    return ((igSkeletonBoneInfo**)_boneInfoList->_data)[index]->_parentIdx;
}

/* Slot 0x50: returns igSimpleShader's meta object. */
igMetaObject* igSimpleShader::getMeta() {
    return _Meta;
}

bool igSimpleShader::vfunc8C() {
    return igShader2::vfunc8C() || _processor->vfunc54(this);
}

/* Slot 0x50: returns igShaderInfo's meta object. */
igMetaObject* igShaderInfo::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igShaderFactory's meta object. */
igMetaObject* igShaderFactory::getMeta() {
    return _Meta;
}

void igShaderFactory::vfunc64() {
}

/* Slot 0x50: returns igShaderData's meta object. */
igMetaObject* igShaderData::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igShader2's meta object. */
igMetaObject* igShader2::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igShader's meta object. */
igMetaObject* igShader::getMeta() {
    return _Meta;
}

int igShader::vfunc88() {
    return 1;
}

/* Slot 0x50: returns igSceneInfo's meta object. */
igMetaObject* igSceneInfo::getMeta() {
    return _Meta;
}

/* Empties the per-draw matrix, geometry and blend-matrix lists and drops the saved bounds. */
void igPlanarShadowShader::vfunc74() {
    {
        igObjectList* list = _mats;
        int n = list->_count;
        for (int j = 0; j < n; j++) {
            igObject* item = ((igObject**)list->_data)[j];
            if (item) {
                igObjectRef::release(item);
            }
        }
        int m = list->_count;
        for (int k = 0; k < m; k++) {
            ((igObject**)list->_data)[k] = NULL;
        }
        list->_count = 0;
    }
    {
        igObjectList* list = _geoms;
        int n = list->_count;
        for (int j = 0; j < n; j++) {
            igObject* item = ((igObject**)list->_data)[j];
            if (item) {
                igObjectRef::release(item);
            }
        }
        int m = list->_count;
        for (int k = 0; k < m; k++) {
            ((igObject**)list->_data)[k] = NULL;
        }
        list->_count = 0;
    }
    {
        igObjectList* list = _blendmats;
        int n = list->_count;
        for (int j = 0; j < n; j++) {
            igObject* item = ((igObject**)list->_data)[j];
            if (item) {
                igObjectRef::release(item);
            }
        }
        int m = list->_count;
        for (int k = 0; k < m; k++) {
            ((igObject**)list->_data)[k] = NULL;
        }
        list->_count = 0;
    }
    _savedBounds = NULL;
    _unused = NULL;
}

/* Sets the set's _trigger flag. */
void igAttrSet::setTrigger(bool trigger) {
    _trigger = trigger;
}

/* Base body of slot 0x5C (whether the node has children): a plain node has none. */
bool igNode::vfunc5C() {
    return false;
}

/* Slot 0x50: returns igMultiTextureShader's meta object. */
igMetaObject* igMultiTextureShader::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igMorphInstance's meta object. */
igMetaObject* igMorphInstance::getMeta() {
    return _Meta;
}

/* Kind number of slot 0x88: 1 for geometry (a plain group gives 0). */
int igGeometry::vfunc88() {
    return 1;
}

/* Slot 0x50: returns igMorphBase's meta object. */
igMetaObject* igMorphBase::getMeta() {
    return _Meta;
}

void igMorphBase::vfunc58(unsigned int index, unsigned int length) {
    _stripLengths->vfunc60(index, length);
}

/* Slot 0x50: returns igLightStateSet's meta object. */
igMetaObject* igLightStateSet::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igLightSet's meta object. */
igMetaObject* igLightSet::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igIntersectTraversal's meta object. */
igMetaObject* igIntersectTraversal::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igInterpretedShaderProcessor's meta object. */
igMetaObject* igInterpretedShaderProcessor::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igInterpretedShader's meta object. */
igMetaObject* igInterpretedShader::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igIniShaderFactory's meta object. */
igMetaObject* igIniShaderFactory::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igHashedUserInfo's meta object. */
igMetaObject* igHashedUserInfo::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igGroup's meta object. */
igMetaObject* igGroup::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igFrustCullTraversal's meta object. */
igMetaObject* igFrustCullTraversal::getMeta() {
    return _Meta;
}

/* Sets the traversal's sorter (a counted reference). */
void igCommonTraversal::vfunc6C(igSorter* sorter) {
    _sorter = sorter;
}

/* Sets the traversal's time: the base time (and a fresh read next time) when no time is pushed,
   else the top of _timeStack. */
void igCommonTraversal::setTimeLong(long time) {
    igLongStack* stack = _timeStack;
    if (stack->getCount() == 0) {
        _timeBuffered = false;
        _timeLong = time;
    } else {
        ((long*)stack->_data)[stack->_count - 1] = time;
    }
}

/* Slot 0x50: returns igCompiledGraph's meta object. */
igMetaObject* igCompiledGraph::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igCompileTraversal's meta object. */
igMetaObject* igCompileTraversal::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igCommonTraversal's meta object. */
igMetaObject* igCommonTraversal::getMeta() {
    return _Meta;
}

bool igCamera::vfunc60() {
    return false;
}

/* Slot 0x50: returns igAttrStackManager's meta object. */
igMetaObject* igAttrStackManager::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAttrSet's meta object. */
igMetaObject* igAttrSet::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAnimationDatabase's meta object. */
igMetaObject* igAnimationDatabase::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAnimationCombiner's meta object. */
igMetaObject* igAnimationCombiner::getMeta() {
    return _Meta;
}

/* Returns the _hierarchyUpdated flag. */
bool igAnimationCombiner::getHierarchyUpdated() {
    return _hierarchyUpdated;
}

/* Returns the bone matrix array. */
igMatrix44f* igAnimationCombiner::getBoneMatrixArray() {
    return _boneMatrixArray;
}

/* Returns the address of bone matrix index, without a range check. */
igMatrix44f* igAnimationCombiner::vfunc68(int index) {
    return &_boneMatrixArray[index];
}

/* Returns the blend matrix array. */
igMatrix44f* igAnimationCombiner::getBlendMatrixArray() {
    return _blendMatrixArray;
}

/* Returns the address of blend matrix index, without a range check. */
igMatrix44f* igAnimationCombiner::vfunc70(int index) {
    return &_blendMatrixArray[index];
}

/* Slot 0x50: returns igActor's meta object. */
igMetaObject* igActor::getMeta() {
    return _Meta;
}

bool igActor::vfunc60() {
    return false;
}

/* Slot 0x50: returns igActorList's meta object. */
igMetaObject* igActorList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igActorInfo's meta object. */
igMetaObject* igActorInfo::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAnimationTrack's meta object. */
igMetaObject* igAnimationTrack::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAnimationTrackList's meta object. */
igMetaObject* igAnimationTrackList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAnimationTransitionParams's meta object. */
igMetaObject* igAnimationTransitionParams::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAnimationTransitionPoint's meta object. */
igMetaObject* igAnimationTransitionPoint::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAnimationTransitionPointList's meta object. */
igMetaObject* igAnimationTransitionPointList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAnimationTransitionDefinition's meta object. */
igMetaObject* igAnimationTransitionDefinition::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAnimationTransitionDefinitionList's meta object. */
igMetaObject* igAnimationTransitionDefinitionList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAnimationList's meta object. */
igMetaObject* igAnimationList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAnimationBinding's meta object. */
igMetaObject* igAnimationBinding::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAnimationBindingList's meta object. */
igMetaObject* igAnimationBindingList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAnimationSystem's meta object. */
igMetaObject* igAnimationSystem::getMeta() {
    return _Meta;
}

bool igAnimationSystem::vfunc54() {
    return _animHierarchy != NULL;
}

/* Slot 0x50: returns igAnimationCombinerList's meta object. */
igMetaObject* igAnimationCombinerList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAnimationCombinerBoneInfo's meta object. */
igMetaObject* igAnimationCombinerBoneInfo::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAnimationCombinerBoneInfoList's meta object. */
igMetaObject* igAnimationCombinerBoneInfoList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAnimationCombinerBoneInfoListList's meta object. */
igMetaObject* igAnimationCombinerBoneInfoListList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAnimationCombinerBoneInfoPool's meta object. */
igMetaObject* igAnimationCombinerBoneInfoPool::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igObjectPool's meta object. */
igMetaObject* igObjectPool::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAnimationModifier's meta object. */
igMetaObject* igAnimationModifier::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAnimationModifierList's meta object. */
igMetaObject* igAnimationModifierList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAnimationState's meta object. */
igMetaObject* igAnimationState::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAnimationStateList's meta object. */
igMetaObject* igAnimationStateList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAnimationStatePool's meta object. */
igMetaObject* igAnimationStatePool::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAppearance's meta object. */
igMetaObject* igAppearance::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAppearanceList's meta object. */
igMetaObject* igAppearanceList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAttrStack's meta object. */
igMetaObject* igAttrStack::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAttrStackList's meta object. */
igMetaObject* igAttrStackList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igNonRefCountedAttrStackManagerList's meta object. */
igMetaObject* igNonRefCountedAttrStackManagerList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igBillboard's meta object. */
igMetaObject* igBillboard::getMeta() {
    return _Meta;
}

bool igBillboard::vfunc60() {
    return false;
}

/* Slot 0x50: returns igBitMask's meta object. */
igMetaObject* igBitMask::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igBlendMatrixSelect's meta object. */
igMetaObject* igBlendMatrixSelect::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igBoundingBoxesMaker's meta object. */
igMetaObject* igBoundingBoxesMaker::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igCamera's meta object. */
igMetaObject* igCamera::getMeta() {
    return _Meta;
}

void igCamera::vfunc84() {
}

void igCamera::vfunc88() {
}

/* Slot 0x50: returns igCompiledTransform's meta object. */
igMetaObject* igCompiledTransform::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igCompiledTransformList's meta object. */
igMetaObject* igCompiledTransformList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igBlendListRecord's meta object. */
igMetaObject* igBlendListRecord::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igBlendListRecordList's meta object. */
igMetaObject* igBlendListRecordList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igCompressedTransformSequence1_5Data's meta object. */
igMetaObject* igCompressedTransformSequence1_5Data::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igEnvironmentMapShader2List's meta object. */
igMetaObject* igEnvironmentMapShader2List::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igGeometryList's meta object. */
igMetaObject* igGeometryList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igGraphPath's meta object. */
igMetaObject* igGraphPath::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igGraphPathList's meta object. */
igMetaObject* igGraphPathList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igInterpretedShaderData's meta object. */
igMetaObject* igInterpretedShaderData::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igProbe's meta object. */
igMetaObject* igProbe::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAnimation's meta object. */
igMetaObject* igAnimation::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igModelViewMatrixBoneSelect's meta object. */
igMetaObject* igModelViewMatrixBoneSelect::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igModelViewMatrixBoneSelectList's meta object. */
igMetaObject* igModelViewMatrixBoneSelectList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igMorphSequenceData's meta object. */
igMetaObject* igMorphSequenceData::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igMorphSequenceDataList's meta object. */
igMetaObject* igMorphSequenceDataList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igMorphSequence's meta object. */
igMetaObject* igMorphSequence::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igNodeList's meta object. */
igMetaObject* igNodeList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igNodeListList's meta object. */
igMetaObject* igNodeListList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igNonRefCountedNodeList's meta object. */
igMetaObject* igNonRefCountedNodeList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igOverrideAttrSet's meta object. */
igMetaObject* igOverrideAttrSet::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igProperty's meta object. */
igMetaObject* igProperty::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igPropertyList's meta object. */
igMetaObject* igPropertyList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igTraversalFunctionList's meta object. */
igMetaObject* igTraversalFunctionList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igLightStateAttrPool's meta object. */
igMetaObject* igLightStateAttrPool::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igModelViewMatrixAttrPool's meta object. */
igMetaObject* igModelViewMatrixAttrPool::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igTimeAttrPool's meta object. */
igMetaObject* igTimeAttrPool::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igProjectionMatrixAttrPool's meta object. */
igMetaObject* igProjectionMatrixAttrPool::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igVertexBlendMatrixAttrPool's meta object. */
igMetaObject* igVertexBlendMatrixAttrPool::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igVertexBlendMatrixListAttrPool's meta object. */
igMetaObject* igVertexBlendMatrixListAttrPool::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igMatrixObjectPool's meta object. */
igMetaObject* igMatrixObjectPool::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igTextureMatrixAttrPool's meta object. */
igMetaObject* igTextureMatrixAttrPool::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igBlendMatricesAttrPool's meta object. */
igMetaObject* igBlendMatricesAttrPool::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igShaderFactoryList's meta object. */
igMetaObject* igShaderFactoryList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igUserInfo's meta object. */
igMetaObject* igUserInfo::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igSkeletonBoneInfo's meta object. */
igMetaObject* igSkeletonBoneInfo::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igSkeletonBoneInfoList's meta object. */
igMetaObject* igSkeletonBoneInfoList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAnimationHierarchy's meta object. */
igMetaObject* igAnimationHierarchy::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igSkeletonList's meta object. */
igMetaObject* igSkeletonList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igSkin's meta object. */
igMetaObject* igSkin::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igSkinList's meta object. */
igMetaObject* igSkinList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igRenderPackage's meta object. */
igMetaObject* igRenderPackage::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igRenderPackagePool's meta object. */
igMetaObject* igRenderPackagePool::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igRenderPackageList's meta object. */
igMetaObject* igRenderPackageList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igPropertyKey's meta object. */
igMetaObject* igPropertyKey::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igStringValue's meta object. */
igMetaObject* igStringValue::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igPropertyValue's meta object. */
igMetaObject* igPropertyValue::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igTimeTransform's meta object. */
igMetaObject* igTimeTransform::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igTransformStack's meta object. */
igMetaObject* igTransformStack::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igNonRefCountedTransformList's meta object. */
igMetaObject* igNonRefCountedTransformList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igTransformRecorder's meta object. */
igMetaObject* igTransformRecorder::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igTransientShaderData's meta object. */
igMetaObject* igTransientShaderData::getMeta() {
    return _Meta;
}

