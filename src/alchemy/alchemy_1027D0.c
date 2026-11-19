#include "common.h"
#include <math.h>
/* tools/alchemy_twins.py: begin */
#include "alchemy/igArkCore.h"
/* tmpl4: the igTObjectList instances in the original's order (they are emitted in reverse:
   BlendMatrixPalette ... Attr, 0x116530-0x1165B0). */
#include "alchemy/igAttrList.h"
#include "alchemy/igAttrListList.h"
#include "alchemy/igImageMipMapList.h"
#include "alchemy/igGeometryAttrList.h"
#include "alchemy/igTextureList.h"
#include "alchemy/igModelViewMatrixAttrList.h"
#include "alchemy/igLightList.h"
#include "alchemy/igLightStateAttrList.h"
#include "alchemy/igBlendMatrixPaletteAttrList.h"
#include "alchemy/igAlphaFunctionAttr.h"
#include "alchemy/igAlphaStateAttr.h"
#include "alchemy/igAttr.h"
#include "alchemy/igCapabilityManager.h" /* hand: rename33 */
#include "alchemy/igAttrDefaultManager.h"
#include "alchemy/igAttrList.h"
#include "alchemy/igAttrListList.h"
#include "alchemy/igAttrPool.h"
#include "alchemy/igBlendMatricesAttr.h"
#include "alchemy/igBlendMatrixPaletteAttr.h"
#include "alchemy/igBlendMatrixPaletteAttrList.h"
#include "alchemy/igBlendStateAttr.h"
#include "alchemy/igClearAttr.h"
#include "alchemy/igClippingStateAttr.h"
#include "alchemy/igColorAttr.h"
#include "alchemy/igColorMaskAttr.h"
#include "alchemy/igCullFaceAttr.h"
#include "alchemy/igDataList.h"
#include "alchemy/igDepthStateAttr.h"
#include "alchemy/igDepthWriteStateAttr.h"
#include "alchemy/igDisplayListAttr.h"
#include "alchemy/igFogAttr.h"
#include "alchemy/igFogStateAttr.h"
#include "alchemy/igGenericAttrDefaultManager.h"
#include "alchemy/igGeometryAttr.h"
#include "alchemy/igGeometryAttr1_5.h"
#include "alchemy/igGeometryAttrList.h"
#include "alchemy/igGeometryMaskAttr.h"
#include "alchemy/igGeometrySetAttr.h"
#include "alchemy/igImage.h"
#include "alchemy/igImageMipMapList.h"
#include "alchemy/igIndexArray.h"
#include "alchemy/igInfo.h"
#include "alchemy/igLightAttr.h"
#include "alchemy/igLightList.h"
#include "alchemy/igLightStateAttr.h"
#include "alchemy/igLightStateAttrList.h"
#include "alchemy/igLightingStateAttr.h"
#include "alchemy/igMaterialModeAttr.h"
#include "alchemy/igMatrixObjectList.h"
#include "alchemy/igMatrixOptStateAttr.h"
#include "alchemy/igMetaObjectList.h"
#include "alchemy/igModelViewMatrixAttr.h"
#include "alchemy/igModelViewMatrixAttrList.h"
#include "alchemy/igMultiPassStateAttr.h"
#include "alchemy/igNamedObject.h"
#include "alchemy/igNonRefCountedAttrList.h"
#include "alchemy/igNonRefCountedObjectList.h"
#include "alchemy/igNormalizeNormalsStateAttr.h"
#include "alchemy/igObject.h"
#include "alchemy/igObjectList.h"
#include "alchemy/igPixelPipelineModeAttr.h"
#include "alchemy/igPrimLengthArray.h"
#include "alchemy/igProjectionMatrixAttr.h"
#include "alchemy/igRenderListAttr.h"
#include "alchemy/igScissorExt.h"
#include "alchemy/igShadeModelAttr.h"
#include "alchemy/igStencilFunctionAttr.h"
#include "alchemy/igStencilStateAttr.h"
#include "alchemy/igThread.h"
#include "alchemy/igTexGenMatrixAttr.h"
#include "alchemy/igTextureAttr.h"
#include "alchemy/igTextureBindAttr.h"
#include "alchemy/igTextureCoordSourceAttr.h"
#include "alchemy/igTextureCubeAttr.h"
#include "alchemy/igTextureFunctionAttr.h"
#include "alchemy/igTextureInfo.h"
#include "alchemy/igTextureList.h"
#include "alchemy/igTextureMatrixAttr.h"
#include "alchemy/igTextureMatrixStateAttr.h"
#include "alchemy/igTextureStateAttr.h"
#include "alchemy/igTextureUnloadAttr.h"
#include "alchemy/igTimeAttr.h"
#include "alchemy/igUnsignedIntList.h"
#include "alchemy/igVec3fList.h"
#include "alchemy/igVertexArray.h"
#include "alchemy/igVertexBlendMatrixAttr.h"
#include "alchemy/igVertexBlendMatrixListAttr.h"
#include "alchemy/igVertexBlendStateAttr.h"
#include "alchemy/igViewportAttr.h"
#include "alchemy/igVisualAttribute.h"
#include "alchemy/igVisualContext.h"
#include "alchemy/igVisualContextAttrDefaultManager.h"

/* Functions another file names by address, and the module-init function. */
extern "C" void func_001027D0();
extern "C" igMetaObject* func_00103700();
extern "C" void func_00105090();
extern "C" void func_00105D40();
extern "C" igMetaObject* func_00107F30();
extern "C" void func_00108430();
extern "C" void func_0010E2C0();
extern "C" void func_0010EBE0();
extern "C" igObjectRef func_0011F6F0();
extern "C" igObjectRef func_0015F280();
extern "C" void func_00191EC0();
/* tools/alchemy_twins.py: end */

/* alch5 */
#include "alchemy/igBlendFunctionAttr.h"
#include "alchemy/igMaterialAttr.h"
#include "alchemy/igEnumMetaField.h"
#include "alchemy/igLongMetaField.h"
#include "alchemy/igMatrix44fMetaField.h"
#include "alchemy/igMemoryRefMetaField.h"
#include "alchemy/igObjectRefMetaField.h"

extern "C" igMetaField* func_0012FF10(igMemoryPool* pool); /* makes an igBoolMetaField */
extern "C" igMetaField* func_001252B0(igMemoryPool* pool); /* makes an igIntMetaField */
extern "C" igMetaField* func_00128E30(igMemoryPool* pool); /* makes an igEnumMetaField */
extern "C" igMetaField* func_00127010(igMemoryPool* pool); /* makes an igFloatMetaField */
extern "C" igMetaField* func_00117A90(igMemoryPool* pool); /* makes an igUnsignedIntMetaField */
extern "C" igMetaField* func_0011EDB0(igMemoryPool* pool); /* makes an igObjectRefMetaField */
extern "C" igMetaField* func_00121250(igMemoryPool* pool); /* makes an igMemoryRefMetaField */
/* igMatrix44fMetaField's prototype field, set by its registerClass (as alchemy_238790). */
extern "C" igMetaField* D_00472648;
/* Default values of meta-fields (bool, enum, long, unsigned int). */
extern "C" void func_001375E0(igMetaField* field, bool value);
extern "C" void func_0013F9F0(igMetaField* field, int* value);
extern "C" void func_0014DDE0(igMetaField* field, long value);
extern "C" void func_0016DF50(igMetaField* field, unsigned int value);
/* The igMetaEnums of the enums in igTypes.h (alchemy_18D5C0). */
extern "C" igMetaEnum* func_00191390(); /* IG_GFX_CULL_FACE_MODE */
extern "C" igMetaEnum* func_001913F0(); /* IG_GFX_SHADING_MODE */
extern "C" igMetaEnum* func_00191450(); /* IG_GFX_ALPHA_FUNCTION */
extern "C" igMetaEnum* func_00191570(); /* IG_GFX_PIXEL_PIPELINE_MODE */
extern "C" igMetaEnum* func_001917B0(); /* IG_GFX_MATERIAL_COMPONENT */
/* The number of live instances of a class, with its subclasses' when recursive (0x15D920). */
extern "C" int func_0015D920(igMetaObject* meta, bool recursive);
/* Packs a colour into a 32-bit value (alchemy_1C9820). */
extern "C" unsigned int func_001DC8D0(const igVec4f* color, int arg);

/* alch12 */
#include "alchemy/igPsx2VertexArray1_1.h"
#include "alchemy/igParticleArray.h"
#include "alchemy/igPointSpriteExt.h"
#include "alchemy/igIndexArray.h"
#include "alchemy/igVertexArray2.h"
#include "alchemy/igPrimLengthArray.h"
#include "alchemy/igModelViewMatrixAttr.h"
#include "alchemy/igAttrPool.h"
extern "C" void func_00114520();
extern "C" void func_001141C0();
extern "C" void func_00113150();
extern "C" void func_001131F0();
extern "C" void func_0010FC10();
extern "C" void func_0010FBB0();
extern "C" void func_0010F290();
extern "C" void func_0010F340(igMetaObject* meta);
extern "C" void func_0010EBE0();
extern "C" void func_00108430();
extern "C" void func_00108440();
extern "C" void func_0010E2C0();
extern "C" void func_0010E2D0();
extern igRef<igAttrPool> D_0046F2B8;
extern igRef<igModelViewMatrixAttr> D_0046F308;

/* alch7 */
#include "alchemy/igBlendEquationExt.h"
#include "alchemy/igMultiTextureExt.h"
#include "alchemy/igPsx2VisualContext.h"
#include "alchemy/igVec4fMetaField.h"
#include "alchemy/igUnsignedIntMetaField.h"
#include "alchemy/igUnsignedCharMetaField.h"
#include "alchemy/igObjectRefArrayMetaField.h"
#include "alchemy/igVec3fMetaField.h"
#include "alchemy/igDoubleMetaField.h"
#include <string.h>
#include "alchemy/igMemoryPool.h" /* alch175 */
#include <stdio.h> /* alch175 */
#include "alchemy/placement.h" /* clear3 */
extern "C" bool func_00145B40(igIGBFile* file, igObject* owner, const char* name, igObject* object); /* alch175 (alch165) */
extern "C" igMetaField* func_0015DB50(igMetaObject* meta, const char* name); /* alch175 */
extern "C" igObject* func_00162050(igDataList* list, igMetaField* field, igObject* value); /* alch175: the list's first object whose field holds value */
extern "C" igMetaField* D_0046F328; /* alch175: igTextureAttr's "_image" field, looked up once */
extern "C" const char D_00425880[]; /* "_image" */
extern "C" char D_003ED758[]; /* "__T_IMG " */
extern "C" const char D_00426358[]; /* "%s%s" */
extern "C" igMemoryPool* func_00160E30(igObject* object);
extern "C" igAttrPool* func_0010FB20();
extern "C" igRef<igAttr> func_0010F4F0(igAttrPool* pool, igRef<igAttr> attr);
extern const float D_004373E0[4];
extern const float D_004373F0[4];
extern "C" short D_0046E804;
extern "C" void func_00113D50(igTextureCubeAttr* attr, int a, int b);
extern "C" igObjectRef func_0015D2C0(igMetaObject* meta);
extern "C" bool func_0015DE80(igMetaObject* meta, igMetaObject* base);

extern "C" igMetaField* func_0011B460(igMemoryPool* pool); /* makes an igShortMetaField (alchemy_1169E0) */
extern "C" void func_00169EA0(igMetaField* field, short value); /* a short field's default */
extern "C" igMetaEnum* func_00191510(); /* IG_GFX_TEXTURE_COORD_SOURCE */

/* alch7: igPsx2VisualContext's implementations (alchemy_1911B0), which the attributes' apply
   slots (0x58) call directly; as `extern "C"` calls on the context (alch5's ruling). The ones
   with a body in C are declared in igPsx2VisualContext.h. */
extern "C" {
/* vtab10: kept by mangled name. As a member call the enum argument is loaded after the
   context moves to a0 (lw a1,12(s1)); the target loads it first (lw a1,12(a0)). */
void vfunc360__19igPsx2VisualContextF21IG_GFX_ALPHA_FUNCTION(igVisualContext* context, unsigned int func);
}

/* The file's module-init flag (0x46E800). */
static bool sModuleInitialised;

extern "C" void func_0014CB20(igMetaField* field, int value);
extern "C" void func_0015E080(void (*function)());
extern "C" igMatrix44f func_00103A30(const igVec4f& row0, const igVec4f& row1, const igVec4f& row2, const igVec4f& row3);
extern "C" igMetaEnum* func_00134EA0();
extern "C" igMetaEnum* func_001916F0();
extern "C" igMetaEnum* func_00191690();
extern "C" void func_001D7E90(igMetaField* field, const igVec4f* value);
extern "C" igMetaEnum* func_00191870();
extern "C" igMetaEnum* func_00191330();
extern "C" void func_001465F0(igMetaField* field, float value);
extern igMetaField* D_0046F3C8;
extern "C" igMetaEnum* func_001914B0();

extern "C" igMetaField* func_0011D500(igMemoryPool* pool);
extern "C" igMetaField* func_00116CD0(igMemoryPool* pool);
extern "C" igMetaEnum* func_00195660();
extern "C" igMetaEnum* func_001956C0();
extern "C" void func_0016DD70(igMetaField* field, unsigned char value);
extern "C" igMetaEnum* func_00195720();
extern "C" igMetaEnum* func_001050A0();
extern "C" igMetaEnum* func_0015BF90(const char* name, const char** names, int* values,
                                     int count);
extern "C" igMetaEnum* func_001915D0();
extern "C" igMetaEnum* func_00191630();
extern "C" igMetaEnum* func_001912D0();
extern "C" igMetaEnum* func_00191270();
extern "C" igMetaEnum* func_00191810();
extern "C" void func_001D7C70(igMetaField* field, const igVec3f* value);
extern "C" igMetaEnum* func_00109CE0();
extern "C" void func_0013C700(igMetaField* field, double value);




extern "C" void func_001027D0() {
    if (!sModuleInitialised) {
        sModuleInitialised = true;
    }
}

igVisualContextAttrDefaultManager* igVisualContextAttrDefaultManager::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVisualContextAttrDefaultManager*)func_0015D620(_Meta, pool);
}

void* igVisualContextAttrDefaultManager::instantiateVtable() {
    igVisualContextAttrDefaultManager* object = new (0) igVisualContextAttrDefaultManager;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igVisualContextAttrDefaultManager::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igVisualContextAttrDefaultManager::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00191EC0, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igAttrDefaultManager::arkRegister,
                                     igAttrDefaultManager::getStaticMeta, getClassMeta,
                                     "igVisualContextAttrDefaultManager", 0xC, instantiateVtable,
                                     NULL, arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igVisualContextAttrDefaultManager::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igAttrDefaultManager::getStaticMeta() {
    return _Meta;
}

igMetaField* igVisualContextAttrDefaultManager_k_visualContext;

void igVisualContextAttrDefaultManager::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_visualContext"};
    static igMetaField** slots[] = {&igVisualContextAttrDefaultManager_k_visualContext};
    static int offsets[] = {0x8};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igVisualContext::_Meta) {
        igVisualContext::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVisualContext::_Meta;
    field->_persistent = false;
    field->_deepCopyMethod = 1;
    field->_shallowCopyMethod = 1;
    func_0015DBF0(meta, names, slots, offsets, first);
}

void igVisualAttribute::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igVisualAttribute::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(true, &_Meta, igAttr::arkRegister, igAttr::getStaticMeta,
                                     getClassMeta, "igVisualAttribute", 0xC, NULL, NULL, NULL,
                                     NULL, NULL);
    return list;
}

igMetaObject* igVisualAttribute::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igAttr::getStaticMeta() {
    return _Meta;
}

void* igViewportAttr::instantiateVtable() {
    igViewportAttr* object = new (0) igViewportAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igViewportAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igViewportAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igScissorExt::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igViewportAttr", 0x28, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igViewportAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igVisualAttribute::getStaticMeta() {
    return _Meta;
}

igMetaField* igViewportAttr_k_x;
igMetaField* igViewportAttr_k_y;
igMetaField* igViewportAttr_k_w;
igMetaField* igViewportAttr_k_h;
igMetaField* igViewportAttr_k_scissorExt;
igMetaField* igViewportAttr_k_nearZ;
igMetaField* igViewportAttr_k_farZ;

void igViewportAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0, func_001252B0, func_001252B0, func_001252B0, func_0011EDB0, func_00127010, func_00127010};
    static const char* names[] = {"_x", "_y", "_w", "_h", "_scissorExt", "_nearZ", "_farZ"};
    static igMetaField** slots[] = {&igViewportAttr_k_x, &igViewportAttr_k_y, &igViewportAttr_k_w, &igViewportAttr_k_h, &igViewportAttr_k_scissorExt, &igViewportAttr_k_nearZ, &igViewportAttr_k_farZ};
    static int offsets[] = {0xC, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 7);
    func_0014CB20(func_0015DB30(meta, first + 2), 639);
    func_0014CB20(func_0015DB30(meta, first + 3), 447);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 4);
    if (!igScissorExt::_Meta) {
        igScissorExt::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igScissorExt::_Meta;
    field->_persistent = false;
    field->_deepCopyMethod = 1;
    field->_shallowCopyMethod = 1;
    field->_isAlikeShallowMethod = 3;
    func_001465F0(func_0015DB30(meta, first + 6), 1.0f);
    func_0015DBF0(meta, names, slots, offsets, first);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", __dt__11igStringRefFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_001030C0);

void* igVertexBlendStateAttr::instantiateVtable() {
    igVertexBlendStateAttr* object = new (0) igVertexBlendStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igVertexBlendStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igVertexBlendStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igVertexBlendStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igVertexBlendStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igVertexBlendStateAttr_k_enabled;

void igVertexBlendStateAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10};
    static const char* names[] = {"_enabled"};
    static igMetaField** slots[] = {&igVertexBlendStateAttr_k_enabled};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

igVertexBlendMatrixListAttr* igVertexBlendMatrixListAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVertexBlendMatrixListAttr*)func_0015D620(_Meta, pool);
}

void* igVertexBlendMatrixListAttr::instantiateVtable() {
    igVertexBlendMatrixListAttr* object = new (0) igVertexBlendMatrixListAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igVertexBlendMatrixListAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igVertexBlendMatrixListAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMatrixObjectList::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igVertexBlendMatrixListAttr", 0x9C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igVertexBlendMatrixListAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igVertexBlendMatrixListAttr_k_matrixList;
igMetaField* igVertexBlendMatrixListAttr_k_skeletonTransform;
igMetaField* igVertexBlendMatrixListAttr_k_skeletonInverseTransform;
igMetaField* igVertexBlendMatrixListAttr_k_matrixCache;
igMetaField* igVertexBlendMatrixListAttr_k_isSkeletonTransformIdentity;
igMetaField* igVertexBlendMatrixListAttr_k_isSkeletonTransformSet;
igMetaField* igVertexBlendMatrixListAttr_k_currentMatrixCount;

void igVertexBlendMatrixListAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, (igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool, (igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool, func_0011D500, func_0012FF10, func_0012FF10, func_001252B0};
    static const char* names[] = {"_matrixList", "_skeletonTransform", "_skeletonInverseTransform", "_matrixCache", "_isSkeletonTransformIdentity", "_isSkeletonTransformSet", "_currentMatrixCount"};
    static igMetaField** slots[] = {&igVertexBlendMatrixListAttr_k_matrixList, &igVertexBlendMatrixListAttr_k_skeletonTransform, &igVertexBlendMatrixListAttr_k_skeletonInverseTransform, &igVertexBlendMatrixListAttr_k_matrixCache, &igVertexBlendMatrixListAttr_k_isSkeletonTransformIdentity, &igVertexBlendMatrixListAttr_k_isSkeletonTransformSet, &igVertexBlendMatrixListAttr_k_currentMatrixCount};
    static int offsets[] = {0x18, 0x1C, 0x5C, 0x10, 0xC, 0xD, 0x14};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 7);
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igMatrixObjectList::_Meta) {
        igMatrixObjectList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igMatrixObjectList::_Meta;
    field->_construct = true;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 3);
    baseField->_persistent = false;
    baseField->_isAlikeShallowMethod = 3;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 4);
    baseField->_persistent = false;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 5);
    baseField->_persistent = false;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 6);
    func_0014CB20(baseField, -1);
    baseField->_persistent = false;
    }
    func_0015DBF0(meta, names, slots, offsets, first);
}

extern "C" igMetaObject* func_00103700() {
    return igObjectList::_Meta;
}

igVertexBlendMatrixAttr* igVertexBlendMatrixAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVertexBlendMatrixAttr*)func_0015D620(_Meta, pool);
}

void* igVertexBlendMatrixAttr::instantiateVtable() {
    igVertexBlendMatrixAttr* object = new (0) igVertexBlendMatrixAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igVertexBlendMatrixAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igVertexBlendMatrixAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igVertexBlendMatrixAttr", 0x50, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igVertexBlendMatrixAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igVertexBlendMatrixAttr_k_m;
igMetaField* igVertexBlendMatrixAttr_k_blendMatID;

void igVertexBlendMatrixAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool, func_00116CD0};
    static const char* names[] = {"_m", "_blendMatID"};
    static igMetaField** slots[] = {&igVertexBlendMatrixAttr_k_m, &igVertexBlendMatrixAttr_k_blendMatID};
    static int offsets[] = {0xC, 0x4C};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igMetaField* baseField;

    func_0015DB70(meta, factories, 2);
    baseField = func_0015DB30(meta, first);
    {
    {
    func_001D5D70(baseField, func_00103A30(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f), igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    }
    baseField = func_0015DB30(meta, first + 1);
    baseField->_invarianceFunction = (void*)blendMatIDInvariance;
    func_0015DBF0(meta, names, slots, offsets, first);
}

extern "C" igMatrix44f func_00103A30(const igVec4f& row0, const igVec4f& row1, const igVec4f& row2, const igVec4f& row3) {
    return igMatrix44f(row0, row1, row2, row3);
}

igTimeAttr* igTimeAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTimeAttr*)func_0015D620(_Meta, pool);
}

void* igTimeAttr::instantiateVtable() {
    igTimeAttr* object = new (0) igTimeAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igTimeAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igTimeAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta, "igTimeAttr",
                                     0x18, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igTimeAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igTimeAttr_k_time;

void igTimeAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)igLongMetaField::instantiateFromPool};
    static const char* names[] = {"_time"};
    static igMetaField** slots[] = {&igTimeAttr_k_time};
    static int offsets[] = {0x10};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0014DDE0(func_0015DB30(meta, first), 0);
    func_0015DBF0(meta, names, slots, offsets, first);
}

void* igTextureUnloadAttr::instantiateVtable() {
    igTextureUnloadAttr* object = new (0) igTextureUnloadAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igTextureUnloadAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igTextureUnloadAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igTextureAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igTextureUnloadAttr", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igTextureUnloadAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igTextureUnloadAttr_k_texture;
igMetaField* igTextureUnloadAttr_k_unitID;

void igTextureUnloadAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_001252B0};
    static const char* names[] = {"_texture", "_unitID"};
    static igMetaField** slots[] = {&igTextureUnloadAttr_k_texture, &igTextureUnloadAttr_k_unitID};
    static int offsets[] = {0xC, 0x10};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;
    igMetaField* baseField;

    func_0015DB70(meta, factories, 2);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igTextureAttr::_Meta) {
        igTextureAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igTextureAttr::_Meta;
    field->_refCounted = false;
    baseField = func_0015DB30(meta, first + 1);
    baseField->_invarianceFunction = (void*)unitIDInvariance;
    func_0015DBF0(meta, names, slots, offsets, first);
}

igTextureStateAttr* igTextureStateAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTextureStateAttr*)func_0015D620(_Meta, pool);
}

void* igTextureStateAttr::instantiateVtable() {
    igTextureStateAttr* object = new (0) igTextureStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igTextureStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igTextureStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igTextureStateAttr", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igTextureStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igTextureStateAttr_k_enabled;
igMetaField* igTextureStateAttr_k_unitID;

void igTextureStateAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10, func_001252B0};
    static const char* names[] = {"_enabled", "_unitID"};
    static igMetaField** slots[] = {&igTextureStateAttr_k_enabled, &igTextureStateAttr_k_unitID};
    static int offsets[] = {0xC, 0x10};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igMetaField* field;

    func_0015DB70(meta, factories, 2);
    field = func_0015DB30(meta, first + 1);
    field->_invarianceFunction = (void*)unitIDInvariance;
    func_0015DBF0(meta, names, slots, offsets, first);
}

igTextureMatrixStateAttr* igTextureMatrixStateAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTextureMatrixStateAttr*)func_0015D620(_Meta, pool);
}

void* igTextureMatrixStateAttr::instantiateVtable() {
    igTextureMatrixStateAttr* object = new (0) igTextureMatrixStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igTextureMatrixStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igTextureMatrixStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igTextureMatrixStateAttr", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igTextureMatrixStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igTextureMatrixStateAttr_k_enabled;
igMetaField* igTextureMatrixStateAttr_k_unitID;

void igTextureMatrixStateAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10, func_001252B0};
    static const char* names[] = {"_enabled", "_unitID"};
    static igMetaField** slots[] = {&igTextureMatrixStateAttr_k_enabled, &igTextureMatrixStateAttr_k_unitID};
    static int offsets[] = {0xC, 0x10};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igMetaField* field;

    func_0015DB70(meta, factories, 2);
    field = func_0015DB30(meta, first + 1);
    field->_invarianceFunction = (void*)unitIDInvariance;
    func_0015DBF0(meta, names, slots, offsets, first);
}

igTextureMatrixAttr* igTextureMatrixAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTextureMatrixAttr*)func_0015D620(_Meta, pool);
}

void* igTextureMatrixAttr::instantiateVtable() {
    igTextureMatrixAttr* object = new (0) igTextureMatrixAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igTextureMatrixAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igTextureMatrixAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igTextureMatrixAttr", 0x54, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igTextureMatrixAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igTextureMatrixAttr_k_m;
igMetaField* igTextureMatrixAttr_k_unitID;
igMetaField* igTextureMatrixAttr_k_outputElementCount;
igMetaField* igTextureMatrixAttr_k_isProjective;

void igTextureMatrixAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool, func_001252B0, func_0011B460, func_0012FF10};
    static const char* names[] = {"_m", "_unitID", "_outputElementCount", "_isProjective"};
    static igMetaField** slots[] = {&igTextureMatrixAttr_k_m, &igTextureMatrixAttr_k_unitID, &igTextureMatrixAttr_k_outputElementCount, &igTextureMatrixAttr_k_isProjective};
    static int offsets[] = {0xC, 0x4C, 0x50, 0x52};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igMetaField* baseField;

    func_0015DB70(meta, factories, 4);
    baseField = func_0015DB30(meta, first);
    {
    {
    func_001D5D70(baseField, func_00103A30(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f), igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    }
    baseField = func_0015DB30(meta, first + 1);
    baseField->_invarianceFunction = (void*)unitIDInvariance;
    baseField = func_0015DB30(meta, first + 2);
    func_00169EA0(baseField, -1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

void* igTextureInfo::instantiateVtable() {
    igTextureInfo* object = new (0) igTextureInfo;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igTextureInfo::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igTextureInfo::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igTextureList::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igInfo::arkRegister, igInfo::getStaticMeta,
                                     getClassMeta, "igTextureInfo", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igTextureInfo::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igInfo::getStaticMeta() {
    return _Meta;
}

igMetaField* igTextureInfo_k_textureList;

void igTextureInfo::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_textureList"};
    static igMetaField** slots[] = {&igTextureInfo_k_textureList};
    static int offsets[] = {0x14};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igTextureList::_Meta) {
        igTextureList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igTextureList::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}

igTextureFunctionAttr* igTextureFunctionAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTextureFunctionAttr*)func_0015D620(_Meta, pool);
}

void* igTextureFunctionAttr::instantiateVtable() {
    igTextureFunctionAttr* object = new (0) igTextureFunctionAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igTextureFunctionAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igTextureFunctionAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igTextureFunctionAttr", 0x28, instantiateVtable, NULL,
                                     arkRegisterFields, func_00105090, NULL);
    return list;
}

igMetaObject* igTextureFunctionAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igTextureFunctionAttr_k_mode;
igMetaField* igTextureFunctionAttr_k_unitID;
igMetaField* igTextureFunctionAttr_k_arg0;
igMetaField* igTextureFunctionAttr_k_arg1;
igMetaField* igTextureFunctionAttr_k_type;
igMetaField* igTextureFunctionAttr_k_call_state;
igMetaField* igTextureFunctionAttr_k_functionType;

void igTextureFunctionAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00128E30, func_001252B0, func_00128E30, func_00128E30, func_00128E30, (igMetaFieldFactory)igUnsignedCharMetaField::instantiateFromPool, func_00128E30};
    static const char* names[] = {"_mode", "_unitID", "_arg0", "_arg1", "_type", "_call_state", "_functionType"};
    static igMetaField** slots[] = {&igTextureFunctionAttr_k_mode, &igTextureFunctionAttr_k_unitID, &igTextureFunctionAttr_k_arg0, &igTextureFunctionAttr_k_arg1, &igTextureFunctionAttr_k_type, &igTextureFunctionAttr_k_call_state, &igTextureFunctionAttr_k_functionType};
    static int offsets[] = {0xC, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 7);
    {
    igEnumMetaField* enumField = (igEnumMetaField*)func_0015DB30(meta, first);
    static int defaultValue1 = 1;
    func_0013F9F0(enumField, &defaultValue1);
    enumField->_getMetaEnumFunction = func_00134EA0;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 1);
    baseField->_invarianceFunction = (void*)unitIDInvariance;
    }
    {
    igEnumMetaField* enumField = (igEnumMetaField*)func_0015DB30(meta, first + 2);
    enumField->_getMetaEnumFunction = func_00195660;
    }
    {
    igEnumMetaField* enumField = (igEnumMetaField*)func_0015DB30(meta, first + 3);
    enumField->_getMetaEnumFunction = func_00195660;
    }
    {
    igEnumMetaField* enumField = (igEnumMetaField*)func_0015DB30(meta, first + 4);
    enumField->_getMetaEnumFunction = func_001956C0;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 5);
    func_0016DD70(baseField, 2);
    }
    {
    igEnumMetaField* enumField = (igEnumMetaField*)func_0015DB30(meta, first + 6);
    static int defaultValue2 = 0;
    func_0013F9F0(enumField, &defaultValue2);
    enumField->_getMetaEnumFunction = func_00195720;
    }
    func_0015DBF0(meta, names, slots, offsets, first);
}

void func_00105090() {
    func_00114520();
}

static igMetaEnum* sApplyTypeMetaEnum;

/* getMetaEnum of igTextureCubeAttr::ApplyType. */
extern "C" igMetaEnum* func_001050A0() {
    static const char* names[] = {
        "NOT_SET",
        "CUBE_MAP",
        "SPHERE_MAP",
    };
    static int values[] = {
        igTextureCubeAttr::NOT_SET,
        igTextureCubeAttr::CUBE_MAP,
        igTextureCubeAttr::SPHERE_MAP,
    };
    if (!sApplyTypeMetaEnum) {
        sApplyTypeMetaEnum = func_0015BF90("ApplyType", names, values, 3);
    }
    return sApplyTypeMetaEnum;
}

void* igTextureCubeAttr::instantiateVtable() {
    igTextureCubeAttr* object = new (0) igTextureCubeAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igTextureCubeAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igTextureCubeAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igImage::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igTextureAttr::arkRegister,
                                     igTextureAttr::getStaticMeta, getClassMeta,
                                     "igTextureCubeAttr", 0x68, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igTextureCubeAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igTextureAttr::getStaticMeta() {
    return _Meta;
}

igMetaField* igTextureCubeAttr_k_cubeImage;
igMetaField* igTextureCubeAttr_k_applyType;
igMetaField* igTextureCubeAttr_k_unused;

void igTextureCubeAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)igObjectRefArrayMetaField::instantiateFromPool, func_00128E30, func_001252B0};
    static const char* names[] = {"_cubeImage", "_applyType", "_unused"};
    static igMetaField** slots[] = {&igTextureCubeAttr_k_cubeImage, &igTextureCubeAttr_k_applyType, &igTextureCubeAttr_k_unused};
    static int offsets[] = {0x48, 0x60, 0x64};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefArrayMetaField* objArrayField;
    igEnumMetaField* enumField;

    func_0015DB70(meta, factories, 3);
    objArrayField = (igObjectRefArrayMetaField*)func_0015DB30(meta, first);
    if (!igImage::_Meta) {
        igImage::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    objArrayField->_metaObject = igImage::_Meta;
    objArrayField->_num = 6;
    enumField = (igEnumMetaField*)func_0015DB30(meta, first + 1);
    static int defaultValue1 = 0;
    func_0013F9F0(enumField, &defaultValue1);
    enumField->_getMetaEnumFunction = func_001050A0;
    func_0015DBF0(meta, names, slots, offsets, first);
}

igTextureCoordSourceAttr* igTextureCoordSourceAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTextureCoordSourceAttr*)func_0015D620(_Meta, pool);
}

void* igTextureCoordSourceAttr::instantiateVtable() {
    igTextureCoordSourceAttr* object = new (0) igTextureCoordSourceAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igTextureCoordSourceAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igTextureCoordSourceAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igTextureCoordSourceAttr", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igTextureCoordSourceAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igTextureCoordSourceAttr_k_mode;
igMetaField* igTextureCoordSourceAttr_k_texCoordIndex;
igMetaField* igTextureCoordSourceAttr_k_unitID;

void igTextureCoordSourceAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00128E30, func_001252B0, func_001252B0};
    static const char* names[] = {"_mode", "_texCoordIndex", "_unitID"};
    static igMetaField** slots[] = {&igTextureCoordSourceAttr_k_mode, &igTextureCoordSourceAttr_k_texCoordIndex, &igTextureCoordSourceAttr_k_unitID};
    static int offsets[] = {0xC, 0x10, 0x14};
    static int modeDefault = 0;
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igEnumMetaField* field;
    igMetaField* unitField;

    func_0015DB70(meta, factories, 3);
    field = (igEnumMetaField*)func_0015DB30(meta, first);
    func_0013F9F0(field, &modeDefault);
    field->_getMetaEnumFunction = func_00191510;
    unitField = func_0015DB30(meta, first + 2);
    unitField->_invarianceFunction = (void*)unitIDInvariance;
    func_0015DBF0(meta, names, slots, offsets, first);
}

igTextureBindAttr* igTextureBindAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTextureBindAttr*)func_0015D620(_Meta, pool);
}

void* igTextureBindAttr::instantiateVtable() {
    igTextureBindAttr* object = new (0) igTextureBindAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igTextureBindAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igTextureBindAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igTextureAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igTextureBindAttr", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, func_00105D40, dependencies);
    return list;
}

igMetaObject* igTextureBindAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igTextureBindAttr_k_texture;
igMetaField* igTextureBindAttr_k_unitID;

void igTextureBindAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_001252B0};
    static const char* names[] = {"_texture", "_unitID"};
    static igMetaField** slots[] = {&igTextureBindAttr_k_texture, &igTextureBindAttr_k_unitID};
    static int offsets[] = {0xC, 0x10};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;
    igMetaField* baseField;

    func_0015DB70(meta, factories, 2);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igTextureAttr::_Meta) {
        igTextureAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igTextureAttr::_Meta;
    baseField = func_0015DB30(meta, first + 1);
    baseField->_invarianceFunction = (void*)unitIDInvariance;
    func_0015DBF0(meta, names, slots, offsets, first);
}

void func_00105D40() {
    func_001141C0();
}

igTextureAttr* igTextureAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTextureAttr*)func_0015D620(_Meta, pool);
}

void* igTextureAttr::instantiateVtable() {
    igTextureAttr* object = new (0) igTextureAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igTextureAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igTextureAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igImage::registerClass, igTextureUnloadAttr::registerClass, igImageMipMapList::registerClass, func_00191EC0, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igTextureAttr", 0x48, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igTextureAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igTextureAttr_k_bColor;
igMetaField* igTextureAttr_k_magFilter;
igMetaField* igTextureAttr_k_minFilter;
igMetaField* igTextureAttr_k_wrapS;
igMetaField* igTextureAttr_k_wrapT;
igMetaField* igTextureAttr_k_texId;
igMetaField* igTextureAttr_k_mipmapMode;
igMetaField* igTextureAttr_k_source;
igMetaField* igTextureAttr_k_image;
igMetaField* igTextureAttr_k_paging;
igMetaField* igTextureAttr_k_tu;
igMetaField* igTextureAttr_k_imageCount;
igMetaField* igTextureAttr_k_imageMipMaps;
igMetaField* igTextureAttr_k_vc;
igMetaField* igTextureAttr_k_videoBuffer;

void igTextureAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00117A90, func_00128E30, func_00128E30, func_00128E30, func_00128E30, func_001252B0, func_00128E30, func_00128E30, func_0011EDB0, func_0012FF10, func_0011EDB0, func_001252B0, func_0011EDB0, func_0011EDB0, func_0011D500};
    static const char* names[] = {"_bColor", "_magFilter", "_minFilter", "_wrapS", "_wrapT", "_texId", "_mipmapMode", "_source", "_image", "_paging", "_tu", "_imageCount", "_imageMipMaps", "_vc", "_videoBuffer"};
    static igMetaField** slots[] = {&igTextureAttr_k_bColor, &igTextureAttr_k_magFilter, &igTextureAttr_k_minFilter, &igTextureAttr_k_wrapS, &igTextureAttr_k_wrapT, &igTextureAttr_k_texId, &igTextureAttr_k_mipmapMode, &igTextureAttr_k_source, &igTextureAttr_k_image, &igTextureAttr_k_paging, &igTextureAttr_k_tu, &igTextureAttr_k_imageCount, &igTextureAttr_k_imageMipMaps, &igTextureAttr_k_vc, &igTextureAttr_k_videoBuffer};
    static int offsets[] = {0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38, 0x3C, 0x40, 0xC, 0x44};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 15);
    {
    igEnumMetaField* enumField = (igEnumMetaField*)func_0015DB30(meta, first + 1);
    static int defaultValue1 = 0;
    func_0013F9F0(enumField, &defaultValue1);
    enumField->_getMetaEnumFunction = func_001916F0;
    }
    {
    igEnumMetaField* enumField = (igEnumMetaField*)func_0015DB30(meta, first + 2);
    static int defaultValue2 = 0;
    func_0013F9F0(enumField, &defaultValue2);
    enumField->_getMetaEnumFunction = func_001916F0;
    }
    {
    igEnumMetaField* enumField = (igEnumMetaField*)func_0015DB30(meta, first + 3);
    static int defaultValue3 = 1;
    func_0013F9F0(enumField, &defaultValue3);
    enumField->_getMetaEnumFunction = func_00191690;
    }
    {
    igEnumMetaField* enumField = (igEnumMetaField*)func_0015DB30(meta, first + 4);
    static int defaultValue4 = 1;
    func_0013F9F0(enumField, &defaultValue4);
    enumField->_getMetaEnumFunction = func_00191690;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 5);
    func_0014CB20(baseField, -1);
    baseField->_persistent = false;
    baseField->_deepCopyMethod = 4;
    baseField->_shallowCopyMethod = 4;
    baseField->_isAlikeShallowMethod = 3;
    }
    {
    igEnumMetaField* enumField = (igEnumMetaField*)func_0015DB30(meta, first + 6);
    static int defaultValue5 = 0;
    func_0013F9F0(enumField, &defaultValue5);
    enumField->_getMetaEnumFunction = func_001915D0;
    }
    {
    igEnumMetaField* enumField = (igEnumMetaField*)func_0015DB30(meta, first + 7);
    static int defaultValue6 = 0;
    func_0013F9F0(enumField, &defaultValue6);
    enumField->_getMetaEnumFunction = func_00191630;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 8);
    if (!igImage::_Meta) {
        igImage::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igImage::_Meta;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 10);
    if (!igTextureUnloadAttr::_Meta) {
        igTextureUnloadAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igTextureUnloadAttr::_Meta;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 11);
    func_0014CB20(baseField, 1);
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 12);
    if (!igImageMipMapList::_Meta) {
        igImageMipMapList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igImageMipMapList::_Meta;
    field->_construct = true;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 13);
    if (!igVisualContext::_Meta) {
        igVisualContext::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVisualContext::_Meta;
    field->_persistent = false;
    field->_deepCopyMethod = 1;
    field->_shallowCopyMethod = 1;
    field->_isAlikeShallowMethod = 3;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 14);
    baseField->_persistent = false;
    }
    func_0015DBF0(meta, names, slots, offsets, first);
}

void* igImageMipMapList::instantiateVtable() {
    igImageMipMapList* object = new (0) igImageMipMapList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igImageMipMapList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igImageMipMapList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igImage::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igImageMipMapList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}

igMetaObject* igImageMipMapList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igTexGenMatrixAttr* igTexGenMatrixAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTexGenMatrixAttr*)func_0015D620(_Meta, pool);
}

void* igTexGenMatrixAttr::instantiateVtable() {
    igTexGenMatrixAttr* object = new (0) igTexGenMatrixAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igTexGenMatrixAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igTexGenMatrixAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igTexGenMatrixAttr", 0x50, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igTexGenMatrixAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igTexGenMatrixAttr_km;
igMetaField* igTexGenMatrixAttr_k_unitID;

void igTexGenMatrixAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool, func_001252B0};
    static const char* names[] = {"m", "_unitID"};
    static igMetaField** slots[] = {&igTexGenMatrixAttr_km, &igTexGenMatrixAttr_k_unitID};
    static int offsets[] = {0xC, 0x4C};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igMetaField* baseField;

    func_0015DB70(meta, factories, 2);
    baseField = func_0015DB30(meta, first);
    {
    {
    func_001D5D70(baseField, func_00103A30(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f), igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    }
    baseField = func_0015DB30(meta, first + 1);
    baseField->_invarianceFunction = (void*)unitIDInvariance;
    func_0015DBF0(meta, names, slots, offsets, first);
}

void* igStencilStateAttr::instantiateVtable() {
    igStencilStateAttr* object = new (0) igStencilStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igStencilStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igStencilStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igStencilStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igStencilStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igStencilStateAttr_k_enabled;

void igStencilStateAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10};
    static const char* names[] = {"_enabled"};
    static igMetaField** slots[] = {&igStencilStateAttr_k_enabled};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

igStencilFunctionAttr* igStencilFunctionAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igStencilFunctionAttr*)func_0015D620(_Meta, pool);
}

void* igStencilFunctionAttr::instantiateVtable() {
    igStencilFunctionAttr* object = new (0) igStencilFunctionAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igStencilFunctionAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igStencilFunctionAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igStencilFunctionAttr", 0x28, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igStencilFunctionAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igStencilFunctionAttr_k_refVal;
igMetaField* igStencilFunctionAttr_k_func;
igMetaField* igStencilFunctionAttr_k_writeMask;
igMetaField* igStencilFunctionAttr_k_readMask;
igMetaField* igStencilFunctionAttr_k_stenFailOp;
igMetaField* igStencilFunctionAttr_k_stenPassZPassOp;
igMetaField* igStencilFunctionAttr_k_stenPassZFailOp;

void igStencilFunctionAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00117A90, func_00128E30, func_00117A90, func_00117A90, func_00128E30, func_00128E30, func_00128E30};
    static const char* names[] = {"_refVal", "_func", "_writeMask", "_readMask", "_stenFailOp", "_stenPassZPassOp", "_stenPassZFailOp"};
    static igMetaField** slots[] = {&igStencilFunctionAttr_k_refVal, &igStencilFunctionAttr_k_func, &igStencilFunctionAttr_k_writeMask, &igStencilFunctionAttr_k_readMask, &igStencilFunctionAttr_k_stenFailOp, &igStencilFunctionAttr_k_stenPassZPassOp, &igStencilFunctionAttr_k_stenPassZFailOp};
    static int offsets[] = {0xC, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 7);
    {
    igEnumMetaField* enumField = (igEnumMetaField*)func_0015DB30(meta, first + 1);
    static int defaultValue1 = 7;
    func_0013F9F0(enumField, &defaultValue1);
    enumField->_getMetaEnumFunction = func_001912D0;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 2);
    func_0016DF50(baseField, 0xFFFFFFFF);
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 3);
    func_0016DF50(baseField, 0xFFFFFFFF);
    }
    {
    igEnumMetaField* enumField = (igEnumMetaField*)func_0015DB30(meta, first + 4);
    static int defaultValue2 = 0;
    func_0013F9F0(enumField, &defaultValue2);
    enumField->_getMetaEnumFunction = func_00191270;
    }
    {
    igEnumMetaField* enumField = (igEnumMetaField*)func_0015DB30(meta, first + 5);
    static int defaultValue3 = 0;
    func_0013F9F0(enumField, &defaultValue3);
    enumField->_getMetaEnumFunction = func_00191270;
    }
    {
    igEnumMetaField* enumField = (igEnumMetaField*)func_0015DB30(meta, first + 6);
    static int defaultValue4 = 0;
    func_0013F9F0(enumField, &defaultValue4);
    enumField->_getMetaEnumFunction = func_00191270;
    }
    func_0015DBF0(meta, names, slots, offsets, first);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00106D50);

void* igShadeModelAttr::instantiateVtable() {
    igShadeModelAttr* object = new (0) igShadeModelAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igShadeModelAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igShadeModelAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igShadeModelAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igShadeModelAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igShadeModelAttr_k_mode;

void igShadeModelAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00128E30};
    static const char* names[] = {"_mode"};
    static igMetaField** slots[] = {&igShadeModelAttr_k_mode};
    static int offsets[] = {0xC};
    static int modeDefault = 1;
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igEnumMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igEnumMetaField*)func_0015DB30(meta, first);
    func_0013F9F0(field, &modeDefault);
    field->_getMetaEnumFunction = func_001913F0;
    func_0015DBF0(meta, names, slots, offsets, first);
}

void* igRenderListAttr::instantiateVtable() {
    igRenderListAttr* object = new (0) igRenderListAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igRenderListAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igRenderListAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00191EC0, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igRenderListAttr", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igRenderListAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igRenderListAttr_k_handle;
igMetaField* igRenderListAttr_k_vc;

void igRenderListAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0, func_0011EDB0};
    static const char* names[] = {"_handle", "_vc"};
    static igMetaField** slots[] = {&igRenderListAttr_k_handle, &igRenderListAttr_k_vc};
    static int offsets[] = {0xC, 0x10};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igMetaField* baseField;
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 2);
    baseField = func_0015DB30(meta, first);
    func_0014CB20(baseField, -1);
    baseField->_persistent = false;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igVisualContext::_Meta) {
        igVisualContext::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVisualContext::_Meta;
    field->_persistent = false;
    field->_deepCopyMethod = 1;
    field->_shallowCopyMethod = 1;
    field->_isAlikeShallowMethod = 3;
    func_0015DBF0(meta, names, slots, offsets, first);
}

igProjectionMatrixAttr* igProjectionMatrixAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igProjectionMatrixAttr*)func_0015D620(_Meta, pool);
}

void* igProjectionMatrixAttr::instantiateVtable() {
    igProjectionMatrixAttr* object = new (0) igProjectionMatrixAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igProjectionMatrixAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igProjectionMatrixAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igProjectionMatrixAttr", 0x4C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igProjectionMatrixAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igProjectionMatrixAttr_k_m;

void igProjectionMatrixAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool};
    static const char* names[] = {"_m"};
    static igMetaField** slots[] = {&igProjectionMatrixAttr_k_m};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igMetaField* baseField;

    func_0015DB70(meta, factories, 1);
    baseField = func_0015DB30(meta, first);
    {
    {
    func_001D5D70(baseField, func_00103A30(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f), igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    }
    func_0015DBF0(meta, names, slots, offsets, first);
}

igPixelPipelineModeAttr* igPixelPipelineModeAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igPixelPipelineModeAttr*)func_0015D620(_Meta, pool);
}

void* igPixelPipelineModeAttr::instantiateVtable() {
    igPixelPipelineModeAttr* object = new (0) igPixelPipelineModeAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPixelPipelineModeAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igPixelPipelineModeAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igPixelPipelineModeAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igPixelPipelineModeAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igPixelPipelineModeAttr_k_pipelineMode;

void igPixelPipelineModeAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00128E30};
    static const char* names[] = {"_pipelineMode"};
    static igMetaField** slots[] = {&igPixelPipelineModeAttr_k_pipelineMode};
    static int offsets[] = {0xC};
    static int pipelineModeDefault = 0;
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igEnumMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igEnumMetaField*)func_0015DB30(meta, first);
    func_0013F9F0(field, &pipelineModeDefault);
    field->_getMetaEnumFunction = func_00191570;
    func_0015DBF0(meta, names, slots, offsets, first);
}

void* igNormalizeNormalsStateAttr::instantiateVtable() {
    igNormalizeNormalsStateAttr* object = new (0) igNormalizeNormalsStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igNormalizeNormalsStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igNormalizeNormalsStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igNormalizeNormalsStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igNormalizeNormalsStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igNormalizeNormalsStateAttr_k_enabled;

void igNormalizeNormalsStateAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10};
    static const char* names[] = {"_enabled"};
    static igMetaField** slots[] = {&igNormalizeNormalsStateAttr_k_enabled};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

igMultiPassStateAttr* igMultiPassStateAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMultiPassStateAttr*)func_0015D620(_Meta, pool);
}

void* igMultiPassStateAttr::instantiateVtable() {
    igMultiPassStateAttr* object = new (0) igMultiPassStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMultiPassStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igMultiPassStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igMultiPassStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igMultiPassStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igMultiPassStateAttr_k_numPasses;

void igMultiPassStateAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0};
    static const char* names[] = {"_numPasses"};
    static igMetaField** slots[] = {&igMultiPassStateAttr_k_numPasses};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00107DB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00107E30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00107EB0);

extern "C" igMetaObject* func_00107F30() {
    return igObject::_Meta;
}

void* igModelViewMatrixAttrList::instantiateVtable() {
    igModelViewMatrixAttrList* object = new (0) igModelViewMatrixAttrList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igModelViewMatrixAttrList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igModelViewMatrixAttrList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igModelViewMatrixAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igModelViewMatrixAttrList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}

igMetaObject* igModelViewMatrixAttrList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igModelViewMatrixAttr* igModelViewMatrixAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igModelViewMatrixAttr*)func_0015D620(_Meta, pool);
}

void* igModelViewMatrixAttr::instantiateVtable() {
    igModelViewMatrixAttr* object = new (0) igModelViewMatrixAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igModelViewMatrixAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igModelViewMatrixAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igModelViewMatrixAttr", 0x4C, instantiateVtable, NULL,
                                     arkRegisterFields, func_00108430, NULL);
    return list;
}

igMetaObject* igModelViewMatrixAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igModelViewMatrixAttr_k_m;

void igModelViewMatrixAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool};
    static const char* names[] = {"_m"};
    static igMetaField** slots[] = {&igModelViewMatrixAttr_k_m};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igMetaField* baseField;

    func_0015DB70(meta, factories, 1);
    baseField = func_0015DB30(meta, first);
    {
    {
    func_001D5D70(baseField, func_00103A30(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f), igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    }
    func_0015DBF0(meta, names, slots, offsets, first);
    func_0015E080(func_00108440);
}

void func_00108430() {
    func_00113150();
}

void func_00108440() {
    func_001131F0();
}

igMatrixOptStateAttr* igMatrixOptStateAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMatrixOptStateAttr*)func_0015D620(_Meta, pool);
}

void* igMatrixOptStateAttr::instantiateVtable() {
    igMatrixOptStateAttr* object = new (0) igMatrixOptStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMatrixOptStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igMatrixOptStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igMatrixOptStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igMatrixOptStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igMatrixOptStateAttr_k_enabled;

void igMatrixOptStateAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10};
    static const char* names[] = {"_enabled"};
    static igMetaField** slots[] = {&igMatrixOptStateAttr_k_enabled};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_001375E0(func_0015DB30(meta, first), true);
    func_0015DBF0(meta, names, slots, offsets, first);
}

igMaterialModeAttr* igMaterialModeAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMaterialModeAttr*)func_0015D620(_Meta, pool);
}

void* igMaterialModeAttr::instantiateVtable() {
    igMaterialModeAttr* object = new (0) igMaterialModeAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMaterialModeAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igMaterialModeAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igMaterialModeAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igMaterialModeAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igMaterialModeAttr_k_mode;

void igMaterialModeAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00128E30};
    static const char* names[] = {"_mode"};
    static igMetaField** slots[] = {&igMaterialModeAttr_k_mode};
    static int offsets[] = {0xC};
    static int modeDefault = 0;
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igEnumMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igEnumMetaField*)func_0015DB30(meta, first);
    func_0013F9F0(field, &modeDefault);
    field->_getMetaEnumFunction = func_001917B0;
    func_0015DBF0(meta, names, slots, offsets, first);
}

igMaterialAttr* igMaterialAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMaterialAttr*)func_0015D620(_Meta, pool);
}

#ifdef NON_MATCHING
void* igMaterialAttr::instantiateVtable() {
    igMaterialAttr* object = new (0) igMaterialAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}
#else
void* igMaterialAttr::instantiateVtable() {
    igMaterialAttr* object = new (0) igMaterialAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}
#endif

void igMaterialAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igMaterialAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister, igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igMaterialAttr", 0x54, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     NULL);
    return list;
}

igMetaObject* igMaterialAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igMaterialAttr_k_shininess;
igMetaField* igMaterialAttr_k_diffuse;
igMetaField* igMaterialAttr_k_ambient;
igMetaField* igMaterialAttr_k_emission;
igMetaField* igMaterialAttr_k_specular;
igMetaField* igMaterialAttr_k_flags;

void igMaterialAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00127010, (igMetaFieldFactory)igVec4fMetaField::instantiateFromPool, (igMetaFieldFactory)igVec4fMetaField::instantiateFromPool, (igMetaFieldFactory)igVec4fMetaField::instantiateFromPool, (igMetaFieldFactory)igVec4fMetaField::instantiateFromPool, func_00117A90};
    static const char* names[] = {"_shininess", "_diffuse", "_ambient", "_emission", "_specular", "_flags"};
    static igMetaField** slots[] = {&igMaterialAttr_k_shininess, &igMaterialAttr_k_diffuse, &igMaterialAttr_k_ambient, &igMaterialAttr_k_emission, &igMaterialAttr_k_specular, &igMaterialAttr_k_flags};
    static int offsets[] = {0xC, 0x10, 0x20, 0x30, 0x40, 0x50};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igMetaField* baseField;

    func_0015DB70(meta, factories, 6);
    baseField = func_0015DB30(meta, first + 1);
    igVec4f defaultValue1;
    defaultValue1.x = 0.0f;
    defaultValue1.y = 0.0f;
    defaultValue1.z = 0.0f;
    defaultValue1.w = 1.0f;
    func_001D7E90(baseField, &defaultValue1);
    baseField = func_0015DB30(meta, first + 2);
    igVec4f defaultValue2;
    defaultValue2.x = 0.0f;
    defaultValue2.y = 0.0f;
    defaultValue2.z = 0.0f;
    defaultValue2.w = 1.0f;
    func_001D7E90(baseField, &defaultValue2);
    baseField = func_0015DB30(meta, first + 3);
    igVec4f defaultValue3;
    defaultValue3.x = 0.0f;
    defaultValue3.y = 0.0f;
    defaultValue3.z = 0.0f;
    defaultValue3.w = 1.0f;
    func_001D7E90(baseField, &defaultValue3);
    baseField = func_0015DB30(meta, first + 4);
    igVec4f defaultValue4;
    defaultValue4.x = 0.0f;
    defaultValue4.y = 0.0f;
    defaultValue4.z = 0.0f;
    defaultValue4.w = 1.0f;
    func_001D7E90(baseField, &defaultValue4);
    func_0015DBF0(meta, names, slots, offsets, first);
}

igLightingStateAttr* igLightingStateAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igLightingStateAttr*)func_0015D620(_Meta, pool);
}

void* igLightingStateAttr::instantiateVtable() {
    igLightingStateAttr* object = new (0) igLightingStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igLightingStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igLightingStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igLightingStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igLightingStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igLightingStateAttr_k_enabled;

void igLightingStateAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10};
    static const char* names[] = {"_enabled"};
    static igMetaField** slots[] = {&igLightingStateAttr_k_enabled};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

void* igLightStateAttrList::instantiateVtable() {
    igLightStateAttrList* object = new (0) igLightStateAttrList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igLightStateAttrList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igLightStateAttrList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igLightStateAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igLightStateAttrList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}

igMetaObject* igLightStateAttrList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igLightStateAttr* igLightStateAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igLightStateAttr*)func_0015D620(_Meta, pool);
}

void* igLightStateAttr::instantiateVtable() {
    igLightStateAttr* object = new (0) igLightStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igLightStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igLightStateAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igLightAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igLightStateAttr", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igLightStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igLightStateAttr_k_light;
igMetaField* igLightStateAttr_k_enabled;
igMetaField* igLightStateAttr_k_internal;

void igLightStateAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0012FF10, func_0011EDB0};
    static const char* names[] = {"_light", "_enabled", "_internal"};
    static igMetaField** slots[] = {&igLightStateAttr_k_light, &igLightStateAttr_k_enabled, &igLightStateAttr_k_internal};
    static int offsets[] = {0x10, 0x14, 0xC};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 3);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igLightAttr::_Meta) {
        igLightAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igLightAttr::_Meta;
    func_001375E0(func_0015DB30(meta, first + 1), true);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    field->_metaObject = igObject::_Meta;
    field->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}

void* igLightList::instantiateVtable() {
    igLightList* object = new (0) igLightList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igLightList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igLightList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igLightAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igLightList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

igMetaObject* igLightList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igLightAttr* igLightAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igLightAttr*)func_0015D620(_Meta, pool);
}

void* igLightAttr::instantiateVtable() {
    igLightAttr* object = new (0) igLightAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igLightAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igLightAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00191EC0, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta, "igLightAttr",
                                     0x94, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

igMetaObject* igLightAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igLightAttr_k_lightType;
igMetaField* igLightAttr_k_lightId;
igMetaField* igLightAttr_k_position;
igMetaField* igLightAttr_k_ambient;
igMetaField* D_0046EF40;
igMetaField* igLightAttr_k_specular;
igMetaField* igLightAttr_k_direction;
igMetaField* igLightAttr_k_falloff;
igMetaField* igLightAttr_k_cutoff;
igMetaField* igLightAttr_k_attenuation;
igMetaField* igLightAttr_k_shininess;
igMetaField* igLightAttr_k_cachedPosition;
igMetaField* igLightAttr_k_cachedDirection;
igMetaField* igLightAttr_k_vc;
igMetaField* igLightAttr_k_changed;
igMetaField* igLightAttr_k_cacheable;

void igLightAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00128E30, func_001252B0, (igMetaFieldFactory)igVec3fMetaField::instantiateFromPool, (igMetaFieldFactory)igVec4fMetaField::instantiateFromPool, (igMetaFieldFactory)igVec4fMetaField::instantiateFromPool, (igMetaFieldFactory)igVec4fMetaField::instantiateFromPool, (igMetaFieldFactory)igVec3fMetaField::instantiateFromPool, func_00127010, func_00127010, (igMetaFieldFactory)igVec3fMetaField::instantiateFromPool, func_00127010, (igMetaFieldFactory)igVec3fMetaField::instantiateFromPool, (igMetaFieldFactory)igVec3fMetaField::instantiateFromPool, func_0011EDB0, func_0012FF10, func_0012FF10};
    static const char* names[] = {"_lightType", "_lightId", "_position", "_ambient", "_diffuse", "_specular", "_direction", "_falloff", "_cutoff", "_attenuation", "_shininess", "_cachedPosition", "_cachedDirection", "_vc", "_changed", "_cacheable"};
    static igMetaField** slots[] = {&igLightAttr_k_lightType, &igLightAttr_k_lightId, &igLightAttr_k_position, &igLightAttr_k_ambient, &D_0046EF40, &igLightAttr_k_specular, &igLightAttr_k_direction, &igLightAttr_k_falloff, &igLightAttr_k_cutoff, &igLightAttr_k_attenuation, &igLightAttr_k_shininess, &igLightAttr_k_cachedPosition, &igLightAttr_k_cachedDirection, &igLightAttr_k_vc, &igLightAttr_k_changed, &igLightAttr_k_cacheable};
    static int offsets[] = {0xC, 0x10, 0x14, 0x20, 0x30, 0x40, 0x50, 0x5C, 0x60, 0x64, 0x70, 0x74, 0x80, 0x8C, 0x90, 0x91};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 16);
    {
    igEnumMetaField* enumField = (igEnumMetaField*)func_0015DB30(meta, first);
    static int defaultValue1 = 1;
    func_0013F9F0(enumField, &defaultValue1);
    enumField->_invarianceFunction = (void*)markChanged;
    enumField->_getMetaEnumFunction = func_00191810;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 1);
    func_0014CB20(baseField, -1);
    baseField->_persistent = false;
    baseField->_deepCopyMethod = 4;
    baseField->_shallowCopyMethod = 4;
    baseField->_isAlikeShallowMethod = 3;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 2);
    igVec3f defaultValue2;
    defaultValue2.x = 0.0f;
    defaultValue2.y = 0.0f;
    defaultValue2.z = 0.0f;
    func_001D7C70(baseField, &defaultValue2);
    baseField->_invarianceFunction = (void*)markChanged;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 3);
    igVec4f defaultValue3;
    defaultValue3.x = 0.6f;
    defaultValue3.y = 0.6f;
    defaultValue3.z = 0.6f;
    defaultValue3.w = 1.0f;
    func_001D7E90(baseField, &defaultValue3);
    baseField->_invarianceFunction = (void*)markChanged;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 4);
    igVec4f defaultValue4;
    defaultValue4.x = 1.0f;
    defaultValue4.y = 1.0f;
    defaultValue4.z = 1.0f;
    defaultValue4.w = 1.0f;
    func_001D7E90(baseField, &defaultValue4);
    baseField->_invarianceFunction = (void*)markChanged;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 5);
    igVec4f defaultValue5;
    defaultValue5.x = 0.0f;
    defaultValue5.y = 0.0f;
    defaultValue5.z = 0.0f;
    defaultValue5.w = 1.0f;
    func_001D7E90(baseField, &defaultValue5);
    baseField->_invarianceFunction = (void*)markChanged;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 6);
    igVec3f defaultValue6;
    defaultValue6.x = 0.0f;
    defaultValue6.y = 0.0f;
    defaultValue6.z = 1.0f;
    func_001D7C70(baseField, &defaultValue6);
    baseField->_invarianceFunction = (void*)markChanged;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 7);
    baseField->_invarianceFunction = (void*)markChanged;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 8);
    func_001465F0(baseField, 180.0f);
    baseField->_invarianceFunction = (void*)markChanged;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 9);
    igVec3f defaultValue7;
    defaultValue7.x = 1.0f;
    defaultValue7.y = 0.0f;
    defaultValue7.z = 0.0f;
    func_001D7C70(baseField, &defaultValue7);
    baseField->_invarianceFunction = (void*)markChanged;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 10);
    baseField->_invarianceFunction = (void*)markChanged;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 11);
    igVec3f defaultValue8;
    defaultValue8.x = 0.0f;
    defaultValue8.y = 0.0f;
    defaultValue8.z = 0.0f;
    func_001D7C70(baseField, &defaultValue8);
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 12);
    igVec3f defaultValue9;
    defaultValue9.x = 0.0f;
    defaultValue9.y = 0.0f;
    defaultValue9.z = -1.0f;
    func_001D7C70(baseField, &defaultValue9);
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)func_0015DB30(meta, first + 13);
    if (!igVisualContext::_Meta) {
        igVisualContext::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVisualContext::_Meta;
    field->_persistent = false;
    field->_deepCopyMethod = 1;
    field->_shallowCopyMethod = 1;
    field->_isAlikeShallowMethod = 3;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 14);
    func_001375E0(baseField, true);
    baseField->_persistent = false;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 15);
    func_001375E0(baseField, true);
    baseField->_persistent = false;
    }
    func_0015DBF0(meta, names, slots, offsets, first);
}

static igMetaEnum* sAttrFlagsMetaEnum;

/* getMetaEnum of igGeometrySetAttr::ATTR_FLAGS. */
extern "C" igMetaEnum* func_00109CE0() {
    static const char* names[] = {
        "IMMEDIATE",
        "USE_RENDER_LIST",
        "USE_RENDER_LIST_DELETE_ORIGINAL",
    };
    static int values[] = {
        igGeometrySetAttr::IMMEDIATE,
        igGeometrySetAttr::USE_RENDER_LIST,
        igGeometrySetAttr::USE_RENDER_LIST_DELETE_ORIGINAL,
    };
    if (!sAttrFlagsMetaEnum) {
        sAttrFlagsMetaEnum = func_0015BF90("ATTR_FLAGS", names, values, 3);
    }
    return sAttrFlagsMetaEnum;
}

void* igGeometrySetAttr::instantiateVtable() {
    igGeometrySetAttr* object = new (0) igGeometrySetAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igGeometrySetAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igGeometrySetAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00191EC0, igGeometryAttrList::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igGeometrySetAttr", 0x20, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igGeometrySetAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igGeometrySetAttr_k_vc;
igMetaField* igGeometrySetAttr_k_renderListHandle;
igMetaField* igGeometrySetAttr_k_geometryAttrList;
igMetaField* igGeometrySetAttr_k_renderListState;
igMetaField* igGeometrySetAttr_k_drawState;

void igGeometrySetAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_001252B0, func_0011EDB0, func_00128E30, func_0012FF10};
    static const char* names[] = {"_vc", "_renderListHandle", "_geometryAttrList", "_renderListState", "_drawState"};
    static igMetaField** slots[] = {&igGeometrySetAttr_k_vc, &igGeometrySetAttr_k_renderListHandle, &igGeometrySetAttr_k_geometryAttrList, &igGeometrySetAttr_k_renderListState, &igGeometrySetAttr_k_drawState};
    static int offsets[] = {0xC, 0x10, 0x14, 0x18, 0x1C};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;
    igMetaField* baseField;
    igEnumMetaField* enumField;

    func_0015DB70(meta, factories, 5);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igVisualContext::_Meta) {
        igVisualContext::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVisualContext::_Meta;
    field->_persistent = false;
    field->_deepCopyMethod = 1;
    field->_shallowCopyMethod = 1;
    field->_isAlikeShallowMethod = 3;
    baseField = func_0015DB30(meta, first + 1);
    func_0014CB20(baseField, -1);
    baseField->_persistent = false;
    baseField->_deepCopyMethod = 4;
    baseField->_shallowCopyMethod = 4;
    baseField->_isAlikeShallowMethod = 3;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igGeometryAttrList::_Meta) {
        igGeometryAttrList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igGeometryAttrList::_Meta;
    enumField = (igEnumMetaField*)func_0015DB30(meta, first + 3);
    static int defaultValue1 = 0;
    func_0013F9F0(enumField, &defaultValue1);
    enumField->_persistent = false;
    enumField->_getMetaEnumFunction = func_00109CE0;
    func_001375E0(func_0015DB30(meta, first + 4), true);
    func_0015DBF0(meta, names, slots, offsets, first);
}

igGeometryMaskAttr* igGeometryMaskAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igGeometryMaskAttr*)func_0015D620(_Meta, pool);
}

void* igGeometryMaskAttr::instantiateVtable() {
    igGeometryMaskAttr* object = new (0) igGeometryMaskAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igGeometryMaskAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igGeometryMaskAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igGeometryMaskAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igGeometryMaskAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igGeometryMaskAttr_k_mask;

void igGeometryMaskAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00117A90};
    static const char* names[] = {"_mask"};
    static igMetaField** slots[] = {&igGeometryMaskAttr_k_mask};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0016DF50(func_0015DB30(meta, first), 0xFFFFFFFF);
    func_0015DBF0(meta, names, slots, offsets, first);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_0010A3D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_0010A450);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_0010A4D0);

void* igGeometryAttr1_5::instantiateVtable() {
    igGeometryAttr1_5* object = new (0) igGeometryAttr1_5;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igGeometryAttr1_5::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igGeometryAttr1_5::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igPrimLengthArray::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igGeometryAttr::arkRegister,
                                     igGeometryAttr::getStaticMeta, getClassMeta,
                                     "igGeometryAttr1_5", 0x34, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igGeometryAttr1_5::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igGeometryAttr::getStaticMeta() {
    return _Meta;
}

igMetaField* igGeometryAttr1_5_k_stripLengths;

void igGeometryAttr1_5::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_stripLengths"};
    static igMetaField** slots[] = {&igGeometryAttr1_5_k_stripLengths};
    static int offsets[] = {0x30};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igPrimLengthArray::_Meta) {
        igPrimLengthArray::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igPrimLengthArray::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}

igGeometryAttr* igGeometryAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igGeometryAttr*)func_0015D620(_Meta, pool);
}

void igGeometryAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igGeometryAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVertexArray::registerClass, igIndexArray::registerClass, igUnsignedIntList::registerClass, igVec3fList::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(true, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igGeometryAttr", 0x30, NULL, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

igMetaObject* igGeometryAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igGeometryAttr_k_vertexArray;
igMetaField* igGeometryAttr_k_indexArray;
igMetaField* igGeometryAttr_k_primType;
igMetaField* igGeometryAttr_k_numPrims;
igMetaField* igGeometryAttr_k_offset;
igMetaField* igGeometryAttr_k_primLengths;
igMetaField* igGeometryAttr_k_handle;
igMetaField* igGeometryAttr_k_dPds;
igMetaField* igGeometryAttr_k_dPdt;

void igGeometryAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_00128E30, func_00117A90, func_00117A90, func_0011EDB0, func_001252B0, func_0011EDB0, func_0011EDB0};
    static const char* names[] = {"_vertexArray", "_indexArray", "_primType", "_numPrims", "_offset", "_primLengths", "_handle", "_dPds", "_dPdt"};
    static igMetaField** slots[] = {&igGeometryAttr_k_vertexArray, &igGeometryAttr_k_indexArray, &igGeometryAttr_k_primType, &igGeometryAttr_k_numPrims, &igGeometryAttr_k_offset, &igGeometryAttr_k_primLengths, &igGeometryAttr_k_handle, &igGeometryAttr_k_dPds, &igGeometryAttr_k_dPdt};
    static int offsets[] = {0xC, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;
    igEnumMetaField* enumField;

    func_0015DB70(meta, factories, 9);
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
    enumField = (igEnumMetaField*)func_0015DB30(meta, first + 2);
    static int defaultValue1 = 0;
    func_0013F9F0(enumField, &defaultValue1);
    enumField->_getMetaEnumFunction = func_00191870;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 5);
    if (!igUnsignedIntList::_Meta) {
        igUnsignedIntList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igUnsignedIntList::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 7);
    if (!igVec3fList::_Meta) {
        igVec3fList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVec3fList::_Meta;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 8);
    if (!igVec3fList::_Meta) {
        igVec3fList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVec3fList::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igGeometryAttr1_5::getClassMeta;
}

igGenericAttrDefaultManager* igGenericAttrDefaultManager::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igGenericAttrDefaultManager*)func_0015D620(_Meta, pool);
}

void* igGenericAttrDefaultManager::instantiateVtable() {
    igGenericAttrDefaultManager* object = new (0) igGenericAttrDefaultManager;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igGenericAttrDefaultManager::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igGenericAttrDefaultManager::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igAttrDefaultManager::arkRegister,
                                     igAttrDefaultManager::getStaticMeta, getClassMeta,
                                     "igGenericAttrDefaultManager", 0x8, instantiateVtable, NULL,
                                     NULL, NULL, NULL);
    return list;
}

igMetaObject* igGenericAttrDefaultManager::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igFogStateAttr* igFogStateAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igFogStateAttr*)func_0015D620(_Meta, pool);
}

void* igFogStateAttr::instantiateVtable() {
    igFogStateAttr* object = new (0) igFogStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igFogStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igFogStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igFogStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igFogStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igFogStateAttr_k_enabled;

void igFogStateAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10};
    static const char* names[] = {"_enabled"};
    static igMetaField** slots[] = {&igFogStateAttr_k_enabled};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

igFogAttr* igFogAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igFogAttr*)func_0015D620(_Meta, pool);
}

void* igFogAttr::instantiateVtable() {
    igFogAttr* object = new (0) igFogAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igFogAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igFogAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta, "igFogAttr",
                                     0x2C, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igFogAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igFogAttr_k_mode;
igMetaField* igFogAttr_k_nearVal;
igMetaField* igFogAttr_k_farVal;
igMetaField* igFogAttr_k_density;
igMetaField* igFogAttr_k_color;

void igFogAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00128E30, func_00127010, func_00127010, func_00127010, (igMetaFieldFactory)igVec4fMetaField::instantiateFromPool};
    static const char* names[] = {"_mode", "_nearVal", "_farVal", "_density", "_color"};
    static igMetaField** slots[] = {&igFogAttr_k_mode, &igFogAttr_k_nearVal, &igFogAttr_k_farVal, &igFogAttr_k_density, &igFogAttr_k_color};
    static int offsets[] = {0xC, 0x10, 0x14, 0x18, 0x1C};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igEnumMetaField* enumField;
    igMetaField* baseField;

    func_0015DB70(meta, factories, 5);
    enumField = (igEnumMetaField*)func_0015DB30(meta, first);
    static int defaultValue1 = 2;
    func_0013F9F0(enumField, &defaultValue1);
    enumField->_getMetaEnumFunction = func_00191330;
    func_001465F0(func_0015DB30(meta, first + 2), 1000.0f);
    baseField = func_0015DB30(meta, first + 4);
    igVec4f defaultValue2;
    defaultValue2.x = 0.0f;
    defaultValue2.y = 0.0f;
    defaultValue2.z = 0.0f;
    defaultValue2.w = 1.0f;
    func_001D7E90(baseField, &defaultValue2);
    func_0015DBF0(meta, names, slots, offsets, first);
}

void* igDisplayListAttr::instantiateVtable() {
    igDisplayListAttr* object = new (0) igDisplayListAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDisplayListAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igDisplayListAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igNonRefCountedAttrList::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igAttr::arkRegister, igAttr::getStaticMeta,
                                     getClassMeta, "igDisplayListAttr", 0x10, instantiateVtable,
                                     NULL, arkRegisterFields, NULL, dependencies);
    return list;
}

igMetaObject* igDisplayListAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igDisplayListAttr_k_contents;

void igDisplayListAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_contents"};
    static igMetaField** slots[] = {&igDisplayListAttr_k_contents};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 1);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igNonRefCountedAttrList::_Meta) {
        igNonRefCountedAttrList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNonRefCountedAttrList::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}

igDepthWriteStateAttr* igDepthWriteStateAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDepthWriteStateAttr*)func_0015D620(_Meta, pool);
}

void* igDepthWriteStateAttr::instantiateVtable() {
    igDepthWriteStateAttr* object = new (0) igDepthWriteStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDepthWriteStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igDepthWriteStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igDepthWriteStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igDepthWriteStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igDepthWriteStateAttr_k_enabled;

void igDepthWriteStateAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10};
    static const char* names[] = {"_enabled"};
    static igMetaField** slots[] = {&igDepthWriteStateAttr_k_enabled};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_001375E0(func_0015DB30(meta, first), true);
    func_0015DBF0(meta, names, slots, offsets, first);
}

igDepthStateAttr* igDepthStateAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDepthStateAttr*)func_0015D620(_Meta, pool);
}

void* igDepthStateAttr::instantiateVtable() {
    igDepthStateAttr* object = new (0) igDepthStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDepthStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igDepthStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igDepthStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igDepthStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igDepthStateAttr_k_enabled;

void igDepthStateAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10};
    static const char* names[] = {"_enabled"};
    static igMetaField** slots[] = {&igDepthStateAttr_k_enabled};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_001375E0(func_0015DB30(meta, first), true);
    func_0015DBF0(meta, names, slots, offsets, first);
}

igCullFaceAttr* igCullFaceAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igCullFaceAttr*)func_0015D620(_Meta, pool);
}

void* igCullFaceAttr::instantiateVtable() {
    igCullFaceAttr* object = new (0) igCullFaceAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igCullFaceAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igCullFaceAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igCullFaceAttr", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igCullFaceAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igCullFaceAttr_k_enabled;
igMetaField* igCullFaceAttr_k_mode;

void igCullFaceAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10, func_00128E30};
    static const char* names[] = {"_enabled", "_mode"};
    static igMetaField** slots[] = {&igCullFaceAttr_k_enabled, &igCullFaceAttr_k_mode};
    static int offsets[] = {0xC, 0x10};
    static int modeDefault = 0;
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igEnumMetaField* field;

    func_0015DB70(meta, factories, 2);
    field = (igEnumMetaField*)func_0015DB30(meta, first + 1);
    func_0013F9F0(field, &modeDefault);
    field->_getMetaEnumFunction = func_00191390;
    func_0015DBF0(meta, names, slots, offsets, first);
}

igColorMaskAttr* igColorMaskAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igColorMaskAttr*)func_0015D620(_Meta, pool);
}

void* igColorMaskAttr::instantiateVtable() {
    igColorMaskAttr* object = new (0) igColorMaskAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igColorMaskAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igColorMaskAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igColorMaskAttr", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igColorMaskAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igColorMaskAttr_k_red;
igMetaField* igColorMaskAttr_k_green;
igMetaField* igColorMaskAttr_k_blue;
igMetaField* igColorMaskAttr_k_alpha;
igMetaField* igColorMaskAttr_k_unused;

void igColorMaskAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10, func_0012FF10, func_0012FF10, func_0012FF10, func_00117A90};
    static const char* names[] = {"_red", "_green", "_blue", "_alpha", "_unused"};
    static igMetaField** slots[] = {&igColorMaskAttr_k_red, &igColorMaskAttr_k_green, &igColorMaskAttr_k_blue, &igColorMaskAttr_k_alpha, &igColorMaskAttr_k_unused};
    static int offsets[] = {0xC, 0xD, 0xE, 0xF, 0x10};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 5);
    func_001375E0(func_0015DB30(meta, first), true);
    func_001375E0(func_0015DB30(meta, first + 1), true);
    func_001375E0(func_0015DB30(meta, first + 2), true);
    func_001375E0(func_0015DB30(meta, first + 3), true);
    func_0015DBF0(meta, names, slots, offsets, first);
}

igColorAttr* igColorAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igColorAttr*)func_0015D620(_Meta, pool);
}

void* igColorAttr::instantiateVtable() {
    igColorAttr* object = new (0) igColorAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igColorAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igColorAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta, "igColorAttr",
                                     0x20, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igColorAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igColorAttr_k_color;
igMetaField* igColorAttr_k_colorPacked;

void igColorAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)igVec4fMetaField::instantiateFromPool, func_00117A90};
    static const char* names[] = {"_color", "_colorPacked"};
    static igMetaField** slots[] = {&igColorAttr_k_color, &igColorAttr_k_colorPacked};
    static int offsets[] = {0xC, 0x1C};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 2);
    {
    igMetaField* baseField = func_0015DB30(meta, first);
    igVec4f defaultValue1;
    defaultValue1.x = 1.0f;
    defaultValue1.y = 1.0f;
    defaultValue1.z = 1.0f;
    defaultValue1.w = 1.0f;
    func_001D7E90(baseField, &defaultValue1);
    baseField->_invarianceFunction = (void*)colorInvariance;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 1);
    func_0016DF50(baseField, 0xFFFFFFFF);
    baseField->_persistent = false;
    }
    func_0015DBF0(meta, names, slots, offsets, first);
}

void* igClippingStateAttr::instantiateVtable() {
    igClippingStateAttr* object = new (0) igClippingStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igClippingStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igClippingStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igClippingStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igClippingStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igClippingStateAttr_k_enabled;

void igClippingStateAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10};
    static const char* names[] = {"_enabled"};
    static igMetaField** slots[] = {&igClippingStateAttr_k_enabled};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_001375E0(func_0015DB30(meta, first), true);
    func_0015DBF0(meta, names, slots, offsets, first);
}

void* igClearAttr::instantiateVtable() {
    igClearAttr* object = new (0) igClearAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igClearAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igClearAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta, "igClearAttr",
                                     0x48, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igClearAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igClearAttr_k_clearMode;
igMetaField* igClearAttr_k_color;
igMetaField* igClearAttr_k_accum;
igMetaField* igClearAttr_k_depth;
igMetaField* igClearAttr_k_stencil;
igMetaField* igClearAttr_k_colorPacked;
igMetaField* igClearAttr_k_depthF;

void igClearAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00117A90, (igMetaFieldFactory)igVec4fMetaField::instantiateFromPool, (igMetaFieldFactory)igVec4fMetaField::instantiateFromPool, (igMetaFieldFactory)igDoubleMetaField::instantiateFromPool, func_00117A90, func_00117A90, func_00127010};
    static const char* names[] = {"_clearMode", "_color", "_accum", "_depth", "_stencil", "_colorPacked", "_depthF"};
    static igMetaField** slots[] = {&igClearAttr_k_clearMode, &igClearAttr_k_color, &igClearAttr_k_accum, &igClearAttr_k_depth, &igClearAttr_k_stencil, &igClearAttr_k_colorPacked, &igClearAttr_k_depthF};
    static int offsets[] = {0xC, 0x10, 0x20, 0x30, 0x38, 0x3C, 0x40};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 7);
    {
    igMetaField* baseField = func_0015DB30(meta, first + 1);
    igVec4f defaultValue1;
    defaultValue1.x = 0.0f;
    defaultValue1.y = 0.0f;
    defaultValue1.z = 0.0f;
    defaultValue1.w = 1.0f;
    func_001D7E90(baseField, &defaultValue1);
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 2);
    igVec4f defaultValue2;
    defaultValue2.x = 0.0f;
    defaultValue2.y = 0.0f;
    defaultValue2.z = 0.0f;
    defaultValue2.w = 0.0f;
    func_001D7E90(baseField, &defaultValue2);
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 3);
    func_0013C700(baseField, 1.0);
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 5);
    func_0016DF50(baseField, 0xFFFFFFFF);
    baseField->_persistent = false;
    }
    {
    igMetaField* baseField = func_0015DB30(meta, first + 6);
    func_001465F0(baseField, 1.0f);
    baseField->_persistent = false;
    }
    func_0015DBF0(meta, names, slots, offsets, first);
}

igBlendStateAttr* igBlendStateAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igBlendStateAttr*)func_0015D620(_Meta, pool);
}

void* igBlendStateAttr::instantiateVtable() {
    igBlendStateAttr* object = new (0) igBlendStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igBlendStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igBlendStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igBlendStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igBlendStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igBlendStateAttr_k_enabled;

void igBlendStateAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10};
    static const char* names[] = {"_enabled"};
    static igMetaField** slots[] = {&igBlendStateAttr_k_enabled};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

void* igBlendMatrixPaletteAttrList::instantiateVtable() {
    igBlendMatrixPaletteAttrList* object = new (0) igBlendMatrixPaletteAttrList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igBlendMatrixPaletteAttrList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igBlendMatrixPaletteAttrList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igBlendMatrixPaletteAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igBlendMatrixPaletteAttrList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}

igMetaObject* igBlendMatrixPaletteAttrList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igBlendMatrixPaletteAttr* igBlendMatrixPaletteAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igBlendMatrixPaletteAttr*)func_0015D620(_Meta, pool);
}

void* igBlendMatrixPaletteAttr::instantiateVtable() {
    igBlendMatrixPaletteAttr* object = new (0) igBlendMatrixPaletteAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igBlendMatrixPaletteAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igBlendMatrixPaletteAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igBlendMatrixPaletteAttr", 0x1C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igBlendMatrixPaletteAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igBlendMatrixPaletteAttr_k_matrixCache;
igMetaField* igBlendMatrixPaletteAttr_k_matrixIndices;
igMetaField* igBlendMatrixPaletteAttr_k_currentMatrixCount;
igMetaField* igBlendMatrixPaletteAttr_k_capacity;

void igBlendMatrixPaletteAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00121250, func_00121250, func_00117A90, func_00117A90};
    static const char* names[] = {"_matrixCache", "_matrixIndices", "_currentMatrixCount", "_capacity"};
    static igMetaField** slots[] = {&igBlendMatrixPaletteAttr_k_matrixCache, &igBlendMatrixPaletteAttr_k_matrixIndices, &igBlendMatrixPaletteAttr_k_currentMatrixCount, &igBlendMatrixPaletteAttr_k_capacity};
    static int offsets[] = {0xC, 0x10, 0x14, 0x18};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 4);
    {
        igMemoryRefMetaField* memField = (igMemoryRefMetaField*)func_0015DB30(meta, first);
        if (!D_00472648) {
            igMatrix44fMetaField::registerClass();
        }
        memField->_memType = D_00472648;
        memField->_destruct = true;
        memField->_releaseOnCopy = true;
        memField->_releaseOnReset = true;
    }
    {
        igMemoryRefMetaField* memField = (igMemoryRefMetaField*)func_0015DB30(meta, first + 1);
        if (!D_0046F3C8) {
            igUnsignedIntMetaField::registerClass();
        }
        memField->_memType = D_0046F3C8;
        memField->_destruct = true;
        memField->_releaseOnCopy = true;
        memField->_releaseOnReset = true;
    }
    func_0015DBF0(meta, names, slots, offsets, first);
}

igBlendMatricesAttr* igBlendMatricesAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igBlendMatricesAttr*)func_0015D620(_Meta, pool);
}

void* igBlendMatricesAttr::instantiateVtable() {
    igBlendMatricesAttr* object = new (0) igBlendMatricesAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igBlendMatricesAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igBlendMatricesAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igBlendMatricesAttr", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igBlendMatricesAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igBlendMatricesAttr_k_matrixCache;
igMetaField* igBlendMatricesAttr_k_currentMatrixCount;
igMetaField* igBlendMatricesAttr_k_matrixCacheCapacity;

void igBlendMatricesAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00121250, func_00117A90, func_00117A90};
    static const char* names[] = {"_matrixCache", "_currentMatrixCount", "_matrixCacheCapacity"};
    static igMetaField** slots[] = {
        &igBlendMatricesAttr_k_matrixCache,
        &igBlendMatricesAttr_k_currentMatrixCount,
        &igBlendMatricesAttr_k_matrixCacheCapacity,
    };
    static int offsets[] = {0xC, 0x10, 0x14};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igMemoryRefMetaField* field;

    func_0015DB70(meta, factories, 3);
    field = (igMemoryRefMetaField*)func_0015DB30(meta, first);
    if (!D_00472648) {
        igMatrix44fMetaField::registerClass();
    }
    field->_memType = D_00472648;
    field->_destruct = true;
    field->_releaseOnCopy = true;
    field->_releaseOnReset = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}

igBlendFunctionAttr* igBlendFunctionAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igBlendFunctionAttr*)func_0015D620(_Meta, pool);
}

#ifdef NON_MATCHING
void* igBlendFunctionAttr::instantiateVtable() {
    igBlendFunctionAttr* object = new (0) igBlendFunctionAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}
#else
void* igBlendFunctionAttr::instantiateVtable() {
    igBlendFunctionAttr* object = new (0) igBlendFunctionAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}
#endif

void igBlendFunctionAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igBlendFunctionAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igBlendEquationExt::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister, igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igBlendFunctionAttr", 0x24, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

igMetaObject* igBlendFunctionAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igBlendFunctionAttr_k_src;
igMetaField* igBlendFunctionAttr_k_dst;
igMetaField* igBlendFunctionAttr_k_eq;
igMetaField* igBlendFunctionAttr_k_blendEquationExt;
igMetaField* igBlendFunctionAttr_k_blendConstant;
igMetaField* igBlendFunctionAttr_k_blendStage;
igMetaField* igBlendFunctionAttr_k_blendConstantFloat;

void igBlendFunctionAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00128E30, func_00128E30, func_00128E30, func_0011EDB0, (igMetaFieldFactory)igUnsignedCharMetaField::instantiateFromPool, func_0011B460, func_00127010};
    static const char* names[] = {"_src", "_dst", "_eq", "_blendEquationExt", "_blendConstant", "_blendStage", "_blendConstantFloat"};
    static igMetaField** slots[] = {&igBlendFunctionAttr_k_src, &igBlendFunctionAttr_k_dst, &igBlendFunctionAttr_k_eq, &igBlendFunctionAttr_k_blendEquationExt, &igBlendFunctionAttr_k_blendConstant, &igBlendFunctionAttr_k_blendStage, &igBlendFunctionAttr_k_blendConstantFloat};
    static int offsets[] = {0xC, 0x10, 0x14, 0x18, 0x1C, 0x1E, 0x20};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igEnumMetaField* enumField;
    igObjectRefMetaField* field;
    igMetaField* baseField;

    func_0015DB70(meta, factories, 7);
    enumField = (igEnumMetaField*)func_0015DB30(meta, first);
    static int defaultValue1 = 4;
    func_0013F9F0(enumField, &defaultValue1);
    enumField->_getMetaEnumFunction = func_001914B0;
    enumField = (igEnumMetaField*)func_0015DB30(meta, first + 1);
    static int defaultValue2 = 5;
    func_0013F9F0(enumField, &defaultValue2);
    enumField->_getMetaEnumFunction = func_001914B0;
    enumField = (igEnumMetaField*)func_0015DB30(meta, first + 2);
    static int defaultValue3 = 0;
    func_0013F9F0(enumField, &defaultValue3);
    enumField->_getMetaEnumFunction = func_00134EA0;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 3);
    if (!igBlendEquationExt::_Meta) {
        igBlendEquationExt::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igBlendEquationExt::_Meta;
    field->_deepCopyMethod = 1;
    field->_shallowCopyMethod = 1;
    field->_isAlikeShallowMethod = 3;
    baseField = func_0015DB30(meta, first + 4);
    func_0016DD70(baseField, 0);
    baseField = func_0015DB30(meta, first + 5);
    baseField->_invarianceFunction = (void*)blendStageInvariance;
    baseField = func_0015DB30(meta, first + 6);
    func_001465F0(baseField, 0.0f);
    baseField->_persistent = false;
    baseField->_invarianceFunction = (void*)blendConstantFloatInvariance;
    func_0015DBF0(meta, names, slots, offsets, first);
}

void* igTextureList::instantiateVtable() {
    igTextureList* object = new (0) igTextureList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igTextureList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igTextureList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igTextureAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igTextureList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

igMetaObject* igTextureList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igGeometryAttrList* igGeometryAttrList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igGeometryAttrList*)func_0015D620(_Meta, pool);
}

void* igGeometryAttrList::instantiateVtable() {
    igGeometryAttrList* object = new (0) igGeometryAttrList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igGeometryAttrList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igGeometryAttrList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igGeometryAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igGeometryAttrList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}

igMetaObject* igGeometryAttrList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igAttrPool* igAttrPool::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAttrPool*)func_0015D620(_Meta, pool);
}

void* igAttrPool::instantiateVtable() {
    igAttrPool* object = new (0) igAttrPool;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igAttrPool::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igAttrPool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMetaObjectList::registerClass, igAttrListList::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igAttrPool", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, func_0010E2C0, dependencies);
    return list;
}

igMetaObject* igAttrPool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igAttrPool_k_metaList;
igMetaField* igAttrPool_k_nonSharableMetaList;
igMetaField* igAttrPool_k_attributeList;

void igAttrPool::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_0011EDB0};
    static const char* names[] = {"_metaList", "_nonSharableMetaList", "_attributeList"};
    static igMetaField** slots[] = {&igAttrPool_k_metaList, &igAttrPool_k_nonSharableMetaList, &igAttrPool_k_attributeList};
    static int offsets[] = {0x8, 0xC, 0x10};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igObjectRefMetaField* field;

    func_0015DB70(meta, factories, 3);
    field = (igObjectRefMetaField*)func_0015DB30(meta, first);
    if (!igMetaObjectList::_Meta) {
        igMetaObjectList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igMetaObjectList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 1);
    if (!igMetaObjectList::_Meta) {
        igMetaObjectList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igMetaObjectList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)func_0015DB30(meta, first + 2);
    if (!igAttrListList::_Meta) {
        igAttrListList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAttrListList::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
    func_0015E080(func_0010E2D0);
}

void func_0010E2C0() {
    func_0010FC10();
}

void func_0010E2D0() {
    func_0010FBB0();
}

void igAttrDefaultManager::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igAttrDefaultManager::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igAttrDefaultManager", 0x8, NULL, NULL, NULL, NULL, NULL);
    return list;
}

igMetaObject* igAttrDefaultManager::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igAttrListList::instantiateVtable() {
    igAttrListList* object = new (0) igAttrListList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igAttrListList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igAttrListList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAttrList::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igAttrListList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

igMetaObject* igAttrListList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igNonRefCountedAttrList::instantiateVtable() {
    igNonRefCountedAttrList* object = new (0) igNonRefCountedAttrList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igNonRefCountedAttrList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igNonRefCountedAttrList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igNonRefCountedObjectList::arkRegister,
                                     igNonRefCountedObjectList::getStaticMeta, getClassMeta,
                                     "igNonRefCountedAttrList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}

igMetaObject* igNonRefCountedAttrList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igNonRefCountedObjectList::getStaticMeta() {
    return _Meta;
}

igAttrList* igAttrList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAttrList*)func_0015D620(_Meta, pool);
}

void* igAttrList::instantiateVtable() {
    igAttrList* object = new (0) igAttrList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igAttrList::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igAttrList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igAttrList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

igMetaObject* igAttrList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void igAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igAttr", 0xC, NULL, NULL, arkRegisterFields, func_0010EBE0,
                                     NULL);
    return list;
}

igMetaObject* igAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igAttr_k_cachedUnitID;
igMetaField* igAttr_k_cachedAttrIndex;

void igAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011B460, func_0011B460};
    static const char* names[] = {"_cachedUnitID", "_cachedAttrIndex"};
    static igMetaField** slots[] = {&igAttr_k_cachedUnitID, &igAttr_k_cachedAttrIndex};
    static int offsets[] = {0xA, 0x8};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igMetaField* field;

    func_0015DB70(meta, factories, 2);
    field = func_0015DB30(meta, first + 1);
    func_00169EA0(field, -1);
    field->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}

void func_0010EBE0() {
    func_0010F290();
    func_0015E090(func_0010F340);
}

igAlphaStateAttr* igAlphaStateAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAlphaStateAttr*)func_0015D620(_Meta, pool);
}

void* igAlphaStateAttr::instantiateVtable() {
    igAlphaStateAttr* object = new (0) igAlphaStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igAlphaStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igAlphaStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igAlphaStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igAlphaStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igAlphaStateAttr_k_enabled;

void igAlphaStateAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10};
    static const char* names[] = {"_enabled"};
    static igMetaField** slots[] = {&igAlphaStateAttr_k_enabled};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);

    func_0015DB70(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

igAlphaFunctionAttr* igAlphaFunctionAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAlphaFunctionAttr*)func_0015D620(_Meta, pool);
}

void* igAlphaFunctionAttr::instantiateVtable() {
    igAlphaFunctionAttr* object = new (0) igAlphaFunctionAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igAlphaFunctionAttr::registerClass() {
    func_0015E780(arkRegister);
}

igObjectRef igAlphaFunctionAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igAlphaFunctionAttr", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

igMetaObject* igAlphaFunctionAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igAlphaFunctionAttr_k_func;
igMetaField* igAlphaFunctionAttr_k_refValue;

void igAlphaFunctionAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00128E30, func_00127010};
    static const char* names[] = {"_func", "_refValue"};
    static igMetaField** slots[] = {&igAlphaFunctionAttr_k_func, &igAlphaFunctionAttr_k_refValue};
    static int offsets[] = {0xC, 0x10};
    static int funcDefault = 6;
    igMetaObject* meta = _Meta;
    int first = func_0015E070(meta);
    igEnumMetaField* field;

    func_0015DB70(meta, factories, 2);
    field = (igEnumMetaField*)func_0015DB30(meta, first);
    func_0013F9F0(field, &funcDefault);
    field->_getMetaEnumFunction = func_00191450;
    func_0015DBF0(meta, names, slots, offsets, first);
}

void igAlphaFunctionAttr::vfunc58(igVisualContext* context) {
    vfunc360__19igPsx2VisualContextF21IG_GFX_ALPHA_FUNCTION(context, _func);
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc368(_refValue);
}

void igAlphaFunctionAttr::vfunc60(igVisualContext* context) {
    setFunc(context->getAlphaFunc());
    setRefValue(context->getAlphaVal());
}

void igAlphaFunctionAttr::setRefValue(float refValue) {
    _refValue = refValue;
}

void igAlphaFunctionAttr::setFunc(IG_GFX_ALPHA_FUNCTION func) {
    _func = func;
}

void igAlphaStateAttr::vfunc58(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc358(_enabled);
}

void igAlphaStateAttr::vfunc60(igVisualContext* context) {
    setEnabled(context->getAlphaEnable());
}

void igAlphaStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

void func_0010F290() {
}

void igAttr::setCachedUnitID(short unitID) {
    _cachedUnitID = unitID;
}

void igAttr::vfunc40() {
    igObject::vfunc40();
    _cachedUnitID = 0;
    _cachedAttrIndex = getMeta()->_id;
}

igMetaObject* igAttr::getMeta() {
    return _Meta;
}

void igAttr::vfunc30(bool reset) {
    igObject::vfunc30(reset);
    _cachedAttrIndex = getMeta()->_id;
}

extern "C" void func_0010F340(igMetaObject* meta) {
    if (!igAttr::_Meta || !igAttr::_Meta->isRegistered()) {
        igAttr::registerClass();
    }
    if (func_0015DE80(meta, igAttr::_Meta) && !meta->_abstractState) {
        short id = D_0046E804++;
        meta->_id = id;
    }
}

igRef<igAttr> igAttrDefaultManager::vfunc54(igMetaObject* meta, int unitID) {
    igRef<igAttr> attr = vfunc58(meta, unitID);
    igRef<igAttr> result = func_0010F4F0(func_0010FB20(), attr);
    return result;
}

extern "C" bool func_00160750(igObject* object1, igObject* object2);
extern "C" igObjectRef func_00160E40(igObject* object, int arg);
extern "C" void func_00161B00(igObjectList* list, igObject* object);

/* The pool's shared copy of an attribute: the attribute itself when its class is not sharable,
   else an equal attribute from the class's list, else a new copy added to that list. */
extern "C" igRef<igAttr> func_0010F4F0(igAttrPool* pool, igRef<igAttr> attr) {
    if (!attr) {
        return NULL;
    }
    if (pool->_nonSharableMetaList->findSorted(attr->getMeta())) {
        return attr;
    }
    igMetaObject* meta = attr->getMeta();
    int index = pool->_metaList->findSorted(meta);
    igRef<igAttrList> list = NULL;
    if (index == -1) {
        list.instantiate(func_00160E30(pool));
        int at = pool->_metaList->insertSorted(meta);
        pool->_attributeList->insert(at, list);
    } else {
        list = pool->_attributeList->get(index);
    }
    unsigned int count = list->_count;
    for (unsigned int i = 0; i < count; i++) {
        igRef<igAttr> other = list->get(i);
        if (func_00160750(other, attr)) {
            return other;
        }
    }
    igObjectRef clone = func_00160E40(attr, 0);
    igRef<igAttr> copy = (igAttr*)(igObject*)clone;
    func_00161B00(list, copy);
    return copy;
}


extern "C" igMemoryPool* func_001523F0();

extern "C" igAttrPool* func_0010FB20() {
    if (!D_0046F2B8) {
        D_0046F2B8.instantiate(func_001523F0());
    }
    return D_0046F2B8;
}

void func_0010FBB0() {
    D_0046F2B8 = NULL;
}

void func_0010FC10() {
}

/* igTDataList<igObject*>::vfunc44 (include/alchemy/igDataList.h): MWCC emits template members
   after the file's functions, the original has it here (end of an original file). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_0010FC20);

extern "C" int func_00161F10(igObjectList* list, igObject* object);

/* Adds meta to the pool's non-sharable list once (igAttrPool::vfunc30 calls it for four classes). */
extern "C" void func_0010FC50(igAttrPool* pool, igMetaObject* meta) {
    func_00161F10(pool->_nonSharableMetaList, meta);
}

#ifdef NON_MATCHING
/* Puts the four attribute classes that are never shared in the pool's non-sharable list. */
void igAttrPool::vfunc30(bool reset) {
    igObject::vfunc30(reset);
    igMetaObject* metas[4];
    new (metas) igMetaObject*[4]();
    if (!igTextureBindAttr::_Meta || !igTextureBindAttr::_Meta->isRegistered()) {
        igTextureBindAttr::registerClass();
    }
    metas[0] = igTextureBindAttr::_Meta;
    if (!igTextureAttr::_Meta || !igTextureAttr::_Meta->isRegistered()) {
        igTextureAttr::registerClass();
    }
    metas[1] = igTextureAttr::_Meta;
    if (!igLightAttr::_Meta || !igLightAttr::_Meta->isRegistered()) {
        igLightAttr::registerClass();
    }
    metas[2] = igLightAttr::_Meta;
    if (!igLightStateAttr::_Meta || !igLightStateAttr::_Meta->isRegistered()) {
        igLightStateAttr::registerClass();
    }
    metas[3] = igLightStateAttr::_Meta;
    for (int i = 0; i < 4; i++) {
        func_0010FC50(this, metas[i]);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", vfunc30__10igAttrPoolFb);
#endif

/* The context's blend-equation extension, looked up on the first read-back (0x46F2C0). */
static igBlendEquationExt* sBlendEquationExt;

void igBlendFunctionAttr::vfunc2C() {
    if (!func_0015D920(getMeta(), true)) {
        sBlendEquationExt = NULL;
    }
    igObject::vfunc2C();
}

igMetaObject* igBlendFunctionAttr::getMeta() {
    return _Meta;
}

void igBlendFunctionAttr::vfunc58(igVisualContext* context) {
    func_001BD000(context, _src, _dst, _blendConstant, _blendStage);
    if (sBlendEquationExt) {
        sBlendEquationExt->_equation = _eq;
        sBlendEquationExt->vfunc70();
    }
}

void igBlendFunctionAttr::vfunc60(igVisualContext* context) {
    setSrc(context->vfunc260());
    setDst(context->vfunc268());
    if (!sBlendEquationExt) {
        sBlendEquationExt = (igBlendEquationExt*)context->vfunc60("igBlendEquationExt");
    }
}

void igBlendFunctionAttr::setDst(IG_GFX_BLENDING_FUNCTION dst) {
    _dst = dst;
}

void igBlendFunctionAttr::setSrc(IG_GFX_BLENDING_FUNCTION src) {
    _src = src;
}

void igBlendFunctionAttr::blendStageInvariance(igBlendFunctionAttr* attr) {
    attr->_cachedUnitID = attr->_blendStage;
}

void igBlendFunctionAttr::setCachedUnitID(short unitID) {
    _blendStage = unitID;
    igAttr::setCachedUnitID(unitID);
}

void igBlendFunctionAttr::vfunc40() {
    igAttr::vfunc40();
    igAttr::setCachedUnitID(_blendStage);
}

void igBlendFunctionAttr::blendConstantFloatInvariance(igBlendFunctionAttr* attr) {
    attr->_blendConstant = 128.0f * attr->_blendConstantFloat;
}

int igBlendFunctionAttr::vfunc74(igCapabilityManager* manager) {
    return manager->vfunc54(0x16);
}

void igBlendMatricesAttr::vfunc58(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc308(_currentMatrixCount, _matrixCache);
}

void igBlendMatricesAttr::vfunc60(igVisualContext* context) {
}

void igBlendMatrixPaletteAttr::vfunc58(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc308(_currentMatrixCount, _matrixCache);
}

void igBlendMatrixPaletteAttr::vfunc60(igVisualContext* context) {
}

void igBlendStateAttr::vfunc58(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc254(_enabled);
}

void igBlendStateAttr::vfunc60(igVisualContext* context) {
    setEnabled(context->getBlendingEnabled());
}

void igBlendStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

void igClearAttr::vfunc58(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc2C8(_depthF);
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc2BC(_colorPacked);
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setClearStencil(_stencil);
    if (_clearMode) {
        ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc2B4(_clearMode);
    }
}

void igClearAttr::vfunc60(igVisualContext* context) {
    _stencil = context->getClearStencil();
    float depth = context->getClearDepth();
    _depth = depth;
    _depthF = depth;
    _colorPacked = context->vfunc2C4();
}

void igClearAttr::vfunc28() {
    igObject::vfunc28();
    _colorPacked = func_001DC8D0(&_color, 1);
    _depthF = _depth;
}

void igClearAttr::vfunc40() {
    igAttr::vfunc40();
    _colorPacked = func_001DC8D0(&_color, 1);
    _depthF = _depth;
}

void igClippingStateAttr::vfunc58(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc370(_enabled);
}

void igClippingStateAttr::vfunc60(igVisualContext* context) {
    setEnabled(context->getClippingEnable());
}

void igClippingStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

void igColorAttr::vfunc28() {
    igObject::vfunc28();
    _colorPacked = func_001DC8D0(&_color, 1);
}

void igColorAttr::vfunc40() {
    igAttr::vfunc40();
    _colorPacked = func_001DC8D0(&_color, 1);
}

void igColorAttr::vfunc58(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfuncFC(_colorPacked);
}

void igColorAttr::vfunc60(igVisualContext* context) {
    _colorPacked = context->vfunc104();
}

void igColorAttr::colorInvariance(igColorAttr* attr) {
    attr->_colorPacked = func_001DC8D0(&attr->_color, 1);
}

void igColorMaskAttr::vfunc78(bool red, bool green, bool blue, bool alpha) {
    _red = red;
    _green = green;
    _blue = blue;
    _alpha = alpha;
}

void igColorMaskAttr::vfunc58(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc378(_red, _green, _blue, _alpha);
}

void igColorMaskAttr::vfunc60(igVisualContext* context) {
    bool red, green, blue, alpha;
    context->vfunc37C(&red, &green, &blue, &alpha);
    _red = red;
    _green = green;
    _blue = blue;
    _alpha = alpha;
}

void igCullFaceAttr::vfunc60(igVisualContext* context) {
    setEnabled(context->getCullFaceEnable());
    setMode(context->getCullFaceMode());
}

void igCullFaceAttr::setMode(IG_GFX_CULL_FACE_MODE mode) {
    _mode = mode;
}

void igCullFaceAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

void igCullFaceAttr::vfunc58(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc388(_enabled);
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc390(_mode);
}

void igDepthStateAttr::vfunc60(igVisualContext* context) {
    setEnabled(context->getDepthTestEnable());
}

void igDepthStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

void igDepthStateAttr::vfunc58(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc398(_enabled);
}

void igDepthWriteStateAttr::vfunc58(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc3A8(_enabled);
}

void igDepthWriteStateAttr::vfunc60(igVisualContext* context) {
    setEnabled(context->getDepthWrite());
}

void igDepthWriteStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

void igDisplayListAttr::vfunc58(igVisualContext* context) {
    igNonRefCountedAttrList* contents = _contents;
    igAttr** attr = (igAttr**)contents->_data;
    igAttr** end = attr + contents->_count;
    for (; attr < end; attr++) {
        (*attr)->vfunc58(context);
    }
}

void igAttr::vfunc58(igVisualContext* context) {
}

void igDisplayListAttr::vfunc6C(igVisualContext* context) {
    igNonRefCountedAttrList* contents = _contents;
    igAttr** attr = (igAttr**)contents->_data;
    igAttr** end = attr + contents->_count;
    for (; attr < end; attr++) {
        (*attr)->vfunc6C(context);
    }
}

void igAttr::vfunc6C(igVisualContext* context) {
    vfunc58(context);
}

void igFogAttr::vfunc58(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc3C8(_mode);
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc3C0(_density);
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc3D0(_color);
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc3D8(_nearVal);
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc3E0(_farVal);
}

void igFogAttr::vfunc60(igVisualContext* context) {
    _mode = context->getFogMode();
    _density = context->getFogDensity();
    igVec4f color;
    context->vfunc3D4(color);
    _color = color;
    float farVal = context->getFogFar();
    _nearVal = context->getFogNear();
    _farVal = farVal;
}

void igFogStateAttr::vfunc58(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc3B8(_enabled);
}

void igFogStateAttr::vfunc60(igVisualContext* context) {
    setEnabled(context->getFogEnable());
}

void igFogStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

igRef<igAttr> igGenericAttrDefaultManager::vfunc58(igMetaObject* meta, int unitID) {
    func_0015DE80(meta, igAttr::_Meta);
    igObjectRef object = func_0015D2C0(meta);
    return (igAttr*)object._ptr;
}

void igGeometryAttr::setIndexArray(igIndexArray* indexArray) {
    _indexArray = indexArray;
}

void igGeometryAttr::vfunc60(igVisualContext* context) {
}

bool igGeometryAttr::vfunc84(void* a, igVec3f* b, igVec3f* c, void* d) {
    int first = -1;
    int count = -1;
    return vfunc88(a, b, c, &first, &count, d, false);
}

void igGeometryAttr::vfunc68() {
    if (_vertexArray) {
        _vertexArray->vfuncDC();
    }
    if (_indexArray) {
        _indexArray->vfunc84();
    }
}

void igIndexArray::vfunc84() {
}

unsigned int igGeometryAttr::getPrimLength(int index) {
    if (_primLengths) {
        return ((unsigned int*)_primLengths->_data)[index];
    }
    return 0;
}

void igGeometryAttr1_5::vfunc60(igVisualContext* context) {
    igGeometryAttr::vfunc60(context);
}

int igGeometryAttr1_5::vfunc78(unsigned int* format, int count, int access, igVisualContext* context) {
    if (_vertexArray == NULL) {
        _vertexArray = igVertexArray::instantiateFromPool(func_00160E30(this));
        igRef<igVertexArray>::release(_vertexArray);
    }
    return _vertexArray->vfunc58(format, count, access, context);
}

void igGeometryAttr1_5::vfunc4C(igMetaObject* meta) {
    if (igGeometryAttr::_Meta == meta && _primLengths) {
        if (_stripLengths) {
            igRef<igPrimLengthArray>::release(_stripLengths);
        }
        _stripLengths = igRef<igPrimLengthArray>(igPrimLengthArray::instantiateFromPool(func_00160E30(this)), igTakeOver);
        _stripLengths->vfunc54(_primLengths->_count, 0x20, 0);
        for (int i = 0; i < _primLengths->_count; i++) {
            igGeometryAttr1_5::vfunc98(i, igGeometryAttr::getPrimLength(i));
        }
    }
}

#ifdef NON_MATCHING
/* Draws the geometry: one strip directly, several through the strip lengths (alch285; 65 diffs, scheduling: hard-functions row). */
void igGeometryAttr1_5::vfunc58(igVisualContext* context) {
    igPsx2VisualContext* ctx = (igPsx2VisualContext*)context;
    ctx->igPsx2VisualContext::vfuncE4(_vertexArray);
    igIndexArray* indexArray = _indexArray;
    IG_GFX_DRAW primType = _primType;
    unsigned int numPrims = _numPrims;
    igPrimLengthArray* strips = _stripLengths;
    unsigned int offset = _offset;
    if (indexArray) {
        ctx->igPsx2VisualContext::vfuncE8(indexArray);
    }
    if (strips) {
        int mode;
        int trim = 2;
        if (primType == 2) {
            mode = 0;
            trim = 1;
        } else if (primType == 4) {
            mode = 1;
        } else if (primType == 5) {
            mode = 2;
        } else {
            return;
        }
        switch (numPrims) {
        case 0:
            break;
        case 1:
            ctx->igPsx2VisualContext::vfunc110(primType, strips->vfunc64(0) - trim, offset);
            break;
        default:
            ctx->igPsx2VisualContext::vfuncF4(strips);
            ctx->igPsx2VisualContext::vfunc11C(mode, numPrims, offset, 0);
            break;
        }
    } else {
        ctx->igPsx2VisualContext::vfunc110(primType, numPrims, offset);
    }
    if (indexArray) {
        ctx->igPsx2VisualContext::vfuncE8(NULL);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", vfunc58__17igGeometryAttr1_5FP15igVisualContext);
#endif

bool igGeometryAttr1_5::vfunc94(IG_GFX_DRAW primType, unsigned int numPrims, unsigned int offset) {
    _primType = primType;
    _numPrims = numPrims;
    _offset = offset;
    if (_primType == 4 || _primType == 5 || _primType == 2) {
        if (_stripLengths == NULL) {
            _stripLengths = igRef<igPrimLengthArray>(igPrimLengthArray::instantiateFromPool(func_00160E30(this)), igTakeOver);
        }
        if (_stripLengths->_numStrips < numPrims) {
            _stripLengths->vfunc54(numPrims, 0x20, 0);
        }
    }
    return true;
}

#ifdef NON_MATCHING
class igRay;
extern "C" float func_001D5100(igRay* ray, igVec3f* v0, igVec3f* v1, igVec3f* v2, igVec3f* hit, igVec3f* normal, int cull);

/* Ray test over the triangles (primType 3) or triangle strips (4), through the index array when
   there is one: the first triangle past (*first, *count) that func_001D5100 hits stops the
   search and is returned in *first (triangle or strip) and *count (index in the strip). */
bool igGeometryAttr1_5::vfunc88(void* a, igVec3f* b, igVec3f* c, int* first, int* count, void* d, bool e) {
    int i = 0;
    int j = 0;
    unsigned short* indices;
    bool hit;
    igVertexArrayLock lock;
    func_001A6FF0(&lock);
    indices = NULL;
    hit = false;
    if (!e || *first == -1 || *count == -1) {
        *first = -1;
        *count = -1;
    }
    lock._component = 0;
    lock._access = 0;
    lock._first = _offset;
    lock._count = 0;
    _vertexArray->vfunc64(&lock, 0);
    if (_primType == 3) {
        if (_indexArray) {
            indices = _indexArray->vfunc5C(0, 0, -1);
            for (j = 0, i = 0; i < lock._count; i++, j += 3) {
                unsigned short* tri = indices + j;
                if (func_001D5100((igRay*)a, (igVec3f*)(lock._data + tri[0] * lock._stride),
                                  (igVec3f*)(lock._data + tri[1] * lock._stride),
                                  (igVec3f*)(lock._data + tri[2] * lock._stride), b, c, (int)d) >= 0.0f &&
                    *first < i) {
                    hit = true;
                    break;
                }
            }
        } else {
            for (j = 0, i = 0; i < lock._count; i++, j += 3) {
                if (func_001D5100((igRay*)a, (igVec3f*)(lock._data + j * lock._stride),
                                  (igVec3f*)(lock._data + (j + 1) * lock._stride),
                                  (igVec3f*)(lock._data + (j + 2) * lock._stride), b, c, (int)d) >= 0.0f &&
                    *first < i) {
                    hit = true;
                    break;
                }
            }
        }
    } else if (_primType == 4) {
        if (_indexArray) {
            indices = _indexArray->vfunc5C(0, 0, -1);
            int base = 0;
            for (i = 0; i < lock._count; i++) {
                unsigned int length = _stripLengths->vfunc64(i);
                int v0 = base;
                int v1 = base + 1;
                for (j = 2; j < length; j++) {
                    int v2 = base + j;
                    float t;
                    if (j & 1) {
                        t = func_001D5100((igRay*)a, (igVec3f*)(lock._data + indices[v0] * lock._stride),
                                          (igVec3f*)(lock._data + indices[v2] * lock._stride),
                                          (igVec3f*)(lock._data + indices[v1] * lock._stride), b, c, (int)d);
                    } else {
                        t = func_001D5100((igRay*)a, (igVec3f*)(lock._data + indices[v0] * lock._stride),
                                          (igVec3f*)(lock._data + indices[v1] * lock._stride),
                                          (igVec3f*)(lock._data + indices[v2] * lock._stride), b, c, (int)d);
                    }
                    if (t >= 0.0f && (*first < i || (i == *first && *count < j))) {
                        hit = true;
                        break;
                    }
                    v0 = v1;
                    v1 = v2;
                }
                if (hit) {
                    break;
                }
                base += length;
            }
        } else {
            int base = 0;
            for (i = 0; i < lock._count; i++) {
                unsigned int length = _stripLengths->vfunc64(i);
                int v0 = base;
                int v1 = base + 1;
                for (j = 2; j < length; j++) {
                    int v2 = base + j;
                    float t;
                    if (j & 1) {
                        t = func_001D5100((igRay*)a, (igVec3f*)(lock._data + v0 * lock._stride),
                                          (igVec3f*)(lock._data + v2 * lock._stride),
                                          (igVec3f*)(lock._data + v1 * lock._stride), b, c, (int)d);
                    } else {
                        t = func_001D5100((igRay*)a, (igVec3f*)(lock._data + v0 * lock._stride),
                                          (igVec3f*)(lock._data + v1 * lock._stride),
                                          (igVec3f*)(lock._data + v2 * lock._stride), b, c, (int)d);
                    }
                    if (t >= 0.0f && (*first < i || (i == *first && *count < j))) {
                        hit = true;
                        break;
                    }
                    v0 = v1;
                    v1 = v2;
                }
                if (hit) {
                    break;
                }
                base += length;
            }
        }
    }
    *first = i;
    *count = j;
    _vertexArray->vfunc68(&lock, 1);
    if (indices) {
        _indexArray->vfunc64(indices, 1, 0, -1);
    }
    return hit;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", vfunc88__17igGeometryAttr1_5FPvP7igVec3fP7igVec3fPiPiPvb);
#endif

#ifdef NON_MATCHING
/* Transforms one vec3 component of a vertex array (1 normals) by a matrix and normalizes each.
   alch434: 8 diffs, the sum's order only (the target is one unfused tree; written as one
   expression MWCC fuses it into adda.s/madd.s); see hard-functions.md. */
extern "C" void func_001DB710(igMatrix44f* matrix, igVec3f* dst, igVec3f* src, int count);

extern "C" void func_00111640(int component, igVertexArray* vertexArray, igMatrix44f* matrix) {
    igVertexArrayLock lock;
    func_001A6FF0(&lock);
    lock._component = component;
    lock._access = 0;
    vertexArray->vfunc64(&lock, 0);
    igVec3f* v = (igVec3f*)lock._data;
    for (unsigned int i = 0; i < lock._count; i++) {
        func_001DB710(matrix, v, v, 1);
        const igVec3f& n = *v;
        float length = n.x * n.x;
        length += n.y * n.y;
        length += n.z * n.z;
        length = sqrtf(length);
        if (length > 5e-07f) {
            float scale = 1.0f / length;
            v->x *= scale;
            v->y *= scale;
            v->z *= scale;
        }
        v = (igVec3f*)((unsigned char*)v + lock._stride);
    }
    vertexArray->vfunc68(&lock, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00111640);
#endif

extern "C" void func_00111640(int component, igVertexArray* vertexArray, igMatrix44f* matrix);
extern "C" void func_001DB7E0(const igMatrix44f* matrix, igVec3f* dst, igVec3f* src, int count);
extern "C" igResult func_001DB2E0(igMatrix44f* dst, const igMatrix44f* src);
extern "C" void func_001D9A70(igMatrix44f* matrix);

/* Transforms the positions by the matrix (one call when they are packed, else one per vertex
   through the lock's stride), then normals and the components 7 and 8 by its inverse
   transpose. */
void igGeometryAttr1_5::vfunc7C(const igMatrix44f* matrix) {
    unsigned char* data;
    unsigned int i;
    unsigned int format;
    format = *_vertexArray->vfunc5C();
    if (format & 1) {
        igVertexArrayLock lock;
        func_001A6FF0(&lock);
        lock._component = 0;
        lock._access = 0;
        lock._first = _offset;
        lock._count = 0;
        _vertexArray->vfunc64(&lock, 0);
        if (lock._stride == 12) {
            func_001DB7E0(matrix, (igVec3f*)lock._data, (igVec3f*)lock._data, lock._count);
        } else {
            data = lock._data;
            for (i = 0; i < lock._count; i++) {
                func_001DB7E0(matrix, (igVec3f*)data, (igVec3f*)data, 1);
                data += lock._stride;
            }
        }
        _vertexArray->vfunc68(&lock, 0);
    }
    igMatrix44f normalMatrix;
    func_001DB2E0(&normalMatrix, matrix);
    func_001D9A70(&normalMatrix);
    if (format & 2) {
        func_00111640(1, _vertexArray, &normalMatrix);
    }
    if (format & 0x400000) {
        func_00111640(7, _vertexArray, &normalMatrix);
    }
    if (format & 0x800000) {
        func_00111640(8, _vertexArray, &normalMatrix);
    }
}

void igGeometryAttr1_5::vfunc98(int index, unsigned int length) {
    if (_stripLengths == NULL) {
        _stripLengths = igRef<igPrimLengthArray>(igPrimLengthArray::instantiateFromPool(func_00160E30(this)), igTakeOver);
    }
    if (_stripLengths->_numStrips < index + 1) {
        _stripLengths->vfunc54(index + 1, 0x20, 0);
    }
    _stripLengths->vfunc60(index, length);
}

#ifdef NON_MATCHING
/* alch291: control flow matches; the target computes the lines/triangles/default counts in
   numPrims's register and copies them to count (s0 -> s2), and loads numPrims first. */
int igGeometryAttr1_5::vfuncA0() {
    int count;
    unsigned int numPrims = _numPrims;
    IG_GFX_DRAW primType = _primType;
    igPrimLengthArray* strips = _stripLengths;
    unsigned int numVerts = _vertexArray->_numVerts;
    unsigned int offset = _offset;
    if (_indexArray != NULL) {
        count = numVerts - offset;
    } else {
        count = 0;
        if (primType == IG_GFX_DRAW_TRIANGLE_STRIP || primType == IG_GFX_DRAW_TRIANGLE_FAN || primType == IG_GFX_DRAW_LINE_STRIP) {
            for (unsigned int i = 0; i < numPrims; i++) {
                count += strips->vfunc64(i);
            }
        } else if (primType == IG_GFX_DRAW_POINTS) {
            count = numPrims;
        } else if (primType == IG_GFX_DRAW_LINES) {
            count = numPrims * 2;
        } else if (primType == IG_GFX_DRAW_TRIANGLES) {
            count = numPrims * 3;
        } else {
            count = 0;
        }
    }
    return count;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", vfuncA0__17igGeometryAttr1_5Fv);
#endif

/* Bounding box of the positions: locks component 0 from the attr's offset and widens the box
   (starting at +-1e20) by each vertex, then stores it to min and max (func_00202AD0's loop). */
void igGeometryAttr1_5::vfunc80(igVec3f* min, igVec3f* max) {
    float minZ, minY, minX;
    float maxZ, maxY, maxX;
    minX = minY = minZ = 1e20f;
    maxX = maxY = maxZ = -1e20f;
    igVertexArrayLock lock;
    func_001A6FF0(&lock);
    lock._component = 0;
    lock._access = 0;
    lock._first = _offset;
    lock._count = 0;
    _vertexArray->vfunc64(&lock, 0);
    for (unsigned int i = 0; i < lock._count; i++) {
        igVec3f* v = (igVec3f*)(lock._data + i * lock._stride);
        if (minX > v->x) {
            minX = v->x;
        }
        if (minY > v->y) {
            minY = v->y;
        }
        if (minZ > v->z) {
            minZ = v->z;
        }
        v = (igVec3f*)(lock._data + i * lock._stride);
        if (maxX < v->x) {
            maxX = v->x;
        }
        if (maxY < v->y) {
            maxY = v->y;
        }
        if (maxZ < v->z) {
            maxZ = v->z;
        }
    }
    min->x = minX;
    min->y = minY;
    min->z = minZ;
    max->x = maxX;
    max->y = maxY;
    max->z = maxZ;
    _vertexArray->vfunc68(&lock, 0);
}

void igGeometryAttr1_5::vfunc40() {
    igAttr::vfunc40();
    if (_dPds || _dPdt) {
        unsigned int format = *_vertexArray->vfunc5C();
        if (_dPdt) {
            format |= 0x400000;
        } else {
            format &= ~0x400000;
        }
        if (_dPds) {
            format |= 0x800000;
        } else {
            format &= ~0x800000;
        }
        unsigned int count = _vertexArray->_numVerts;
        _vertexArray->vfuncE0(&format, count, _vertexArray->_usageFlags, NULL);
        if (_dPdt) {
            for (unsigned int i = 0; i < count; i++) {
                _vertexArray->vfunc84(i, &((igVec3f*)_dPdt->_data)[i]);
            }
            _dPdt = NULL;
        }
        if (_dPds) {
            for (unsigned int i = 0; i < count; i++) {
                _vertexArray->vfunc90(i, &((igVec3f*)_dPds->_data)[i]);
            }
            _dPds = NULL;
        }
    }
}

#ifdef NON_MATCHING
igResult igGeometryAttr1_5::vfunc8C(igVec3fList* list) {
    unsigned int count = list->_count;
    if (_vertexArray->_numVerts < count) {
        return D_0042B278;
    }
    unsigned int format = *_vertexArray->vfunc5C();
    if (!(format & 0x800000)) {
        format |= 0x800000;
        _vertexArray->vfuncE0(&format, _vertexArray->_numVerts, _vertexArray->_usageFlags, NULL);
    }
    for (unsigned int i = 0; i < count; i++) {
        _vertexArray->vfunc90(i, &((igVec3f*)list->_data)[i]);
    }
    return D_0042B270;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", vfunc8C__17igGeometryAttr1_5FP11igVec3fList);
#endif

#ifdef NON_MATCHING
igResult igGeometryAttr1_5::vfunc90(igVec3fList* list) {
    unsigned int count = list->_count;
    if (_vertexArray->_numVerts < count) {
        return D_0042B278;
    }
    unsigned int format = *_vertexArray->vfunc5C();
    if (!(format & 0x400000)) {
        format |= 0x400000;
        _vertexArray->vfuncE0(&format, _vertexArray->_numVerts, _vertexArray->_usageFlags, NULL);
    }
    for (unsigned int i = 0; i < count; i++) {
        _vertexArray->vfunc84(i, &((igVec3f*)list->_data)[i]);
    }
    return D_0042B270;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", vfunc90__17igGeometryAttr1_5FP11igVec3fList);
#endif

void igVertexArray2::vfunc58() {
}

void igGeometryMaskAttr::vfunc58(igVisualContext* context) {
    unsigned int mask = _mask;
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc108(&mask);
}

void igGeometryMaskAttr::vfunc60(igVisualContext* context) {
    _mask = context->vfunc10C()._mask;
}

extern "C" igObject* ig_object_is_of_type(igObject* object, igMetaObject* meta);

extern "C" bool func_00112170(igGeometrySetAttr* attr, igVisualContext* context) {
    bool ok;
    int handle = ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc2F4();
    if (handle < 0) {
        attr->_renderListState = igGeometrySetAttr::IMMEDIATE;
        return false;
    }
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc2FC(handle);
    ok = true;
    igGeometryAttrList* list = attr->_geometryAttrList;
    igGeometryAttr** it = (igGeometryAttr**)list->_data;
    igGeometryAttr** end = it + list->_count;
    for (; it < end; it++) {
        if (!ig_object_is_of_type(*it, igGeometryAttr::_Meta)) {
            ok = false;
            break;
        }
        (*it)->vfunc58(context);
    }
    bool closed = ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc300();
    if (closed && ok) {
        attr->setVc(context);
        attr->_renderListHandle = handle;
        if (attr->_renderListState == igGeometrySetAttr::USE_RENDER_LIST_DELETE_ORIGINAL) {
            list = attr->_geometryAttrList;
            it = (igGeometryAttr**)list->_data;
            end = it + list->_count;
            for (; it < end; it++) {
                (*it)->_vertexArray->vfunc2C();
            }
        }
    } else {
        ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc2F8(handle);
        attr->_renderListState = igGeometrySetAttr::IMMEDIATE;
    }
    return ok;
}

void igGeometrySetAttr::setVc(igVisualContext* vc) {
    _vc = vc;
}

void igGeometrySetAttr::vfunc58(igVisualContext* context) {
    bool drawn = false;
    if (_renderListState) {
        if (_renderListHandle == -1) {
            drawn = func_00112170(this, context);
        }
        if (_renderListHandle >= 0 && _drawState) {
            drawn = ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc304(_renderListHandle);
        }
    }
    if (!drawn && _drawState) {
        igGeometryAttrList* list = _geometryAttrList;
        igGeometryAttr** it = (igGeometryAttr**)list->_data;
        igGeometryAttr** end = it + list->_count;
        for (; it < end; it++) {
            (*it)->vfunc58(context);
        }
    }
}

void igGeometrySetAttr::vfunc6C(igVisualContext* context) {
    if (_renderListState && _renderListHandle == -1) {
        func_00112170(this, context);
    }
}

void igGeometrySetAttr::vfunc2C() {
    vfunc68();
    igObject::vfunc2C();
}

void igGeometrySetAttr::vfunc68() {
    if (_geometryAttrList) {
        for (int i = 0; i < _geometryAttrList->_count; i++) {
            ((igGeometryAttr**)_geometryAttrList->_data)[i]->vfunc68();
        }
    }
    if (_renderListHandle != -1) {
        _vc->vfunc2F8(_renderListHandle);
    }
    _renderListHandle = -1;
    _vc = NULL;
}

void igGeometrySetAttr::vfunc60(igVisualContext* context) {
}

void igLightAttr::vfunc58(igVisualContext* context) {
    if (_lightId == -1) {
        _lightId = ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc128(_lightType);
        _vc = context;
        _changed = true;
    }
    if (!_cacheable || _changed) {
        ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc144(_lightId, _ambient);
        ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc13C(_lightId, _diffuse);
        ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc14C(_lightId, _specular);
        switch (_lightType) {
        case 1:
            ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc174(_lightId, _attenuation);
            break;
        case 2:
            ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc164(_lightId, _cutoff);
            ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc16C(_lightId, _falloff);
            ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc174(_lightId, _attenuation);
            break;
        }
        _changed = false;
    }
    switch (_lightType) {
    case 0:
        ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc15C(_lightId, _direction);
        break;
    case 1:
        ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc154(_lightId, _position);
        break;
    case 2:
        ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc15C(_lightId, _direction);
        ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc154(_lightId, _position);
        break;
    }
}

void igLightAttr::vfunc68() {
    if (_lightId != -1 && _vc) {
        _vc->vfunc12C(_lightId);
    }
    _lightId = -1;
    _vc = NULL;
    _changed = true;
    _cacheable = true;
}

void igLightAttr::vfunc2C() {
    vfunc68();
    igObject::vfunc2C();
}

void igLightAttr::vfunc60(igVisualContext* context) {
    _lightId = -1;
    _changed = true;
    _cacheable = true;
}

void igLightAttr::setDiffuse(const igVec4f& diffuse) {
    _diffuse = diffuse;
    _changed = true;
}

void igLightAttr::setAmbient(const igVec4f& ambient) {
    _ambient = ambient;
    _changed = true;
}

void igLightAttr::setSpecular(const igVec4f& specular) {
    _specular = specular;
    _changed = true;
}

void igLightAttr::setPosition(const igVec3f& position) {
    _position = position;
    _changed = true;
}

void igLightAttr::setDirection(const igVec3f& direction) {
    _direction = direction;
    _changed = true;
}

void igLightAttr::setCutoff(float cutoff) {
    _cutoff = cutoff;
    _changed = true;
}

void igLightAttr::setFalloff(float falloff) {
    _falloff = falloff;
    _changed = true;
}

void igLightAttr::setAttenuation(const igVec3f& attenuation) {
    _attenuation = attenuation;
    _changed = true;
}

void igLightAttr::markChanged(igLightAttr* attr) {
    attr->_changed = true;
}

void igLightStateAttr::vfunc58(igVisualContext* context) {
    if (_light) {
        if (_light->_lightId == -1) {
            _light->vfunc58(context);
        }
        ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc130(_light->_lightId, _enabled);
    }
}

void igLightStateAttr::vfunc60(igVisualContext* context) {
    if (_light) {
        setEnabled(context->vfunc134(_light->_lightId));
    }
}

void igLightStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

void igLightStateAttr::vfunc6C(igVisualContext* context) {
    if (_light) {
        _light->vfunc6C(context);
    }
}

void igLightingStateAttr::vfunc58(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc120(_enabled);
}

void igLightingStateAttr::vfunc60(igVisualContext* context) {
    setEnabled(context->getLightingEnabled());
}

void igLightingStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

void igMaterialAttr::setShininess(float shininess) {
    _shininess = shininess;
}

void igMaterialAttr::vfunc7C(const igVec4f& color) {
    _diffuse = color;
    if (_diffuse.x < D_004373E0[0]) _diffuse.x = D_004373E0[0];
    if (_diffuse.y < D_004373E0[1]) _diffuse.y = D_004373E0[1];
    if (_diffuse.z < D_004373E0[2]) _diffuse.z = D_004373E0[2];
    if (_diffuse.w < D_004373E0[3]) _diffuse.w = D_004373E0[3];
    if (_diffuse.x > D_004373F0[0]) _diffuse.x = D_004373F0[0];
    if (_diffuse.y > D_004373F0[1]) _diffuse.y = D_004373F0[1];
    if (_diffuse.z > D_004373F0[2]) _diffuse.z = D_004373F0[2];
    if (_diffuse.w > D_004373F0[3]) _diffuse.w = D_004373F0[3];
}

void igMaterialAttr::vfunc88(const igVec4f& color) {
    _specular = color;
    if (_specular.x < D_004373E0[0]) _specular.x = D_004373E0[0];
    if (_specular.y < D_004373E0[1]) _specular.y = D_004373E0[1];
    if (_specular.z < D_004373E0[2]) _specular.z = D_004373E0[2];
    if (_specular.w < D_004373E0[3]) _specular.w = D_004373E0[3];
    if (_specular.x > D_004373F0[0]) _specular.x = D_004373F0[0];
    if (_specular.y > D_004373F0[1]) _specular.y = D_004373F0[1];
    if (_specular.z > D_004373F0[2]) _specular.z = D_004373F0[2];
    if (_specular.w > D_004373F0[3]) _specular.w = D_004373F0[3];
}

void igMaterialAttr::vfunc84(const igVec4f& color) {
    _ambient = color;
    if (_ambient.x < D_004373E0[0]) _ambient.x = D_004373E0[0];
    if (_ambient.y < D_004373E0[1]) _ambient.y = D_004373E0[1];
    if (_ambient.z < D_004373E0[2]) _ambient.z = D_004373E0[2];
    if (_ambient.w < D_004373E0[3]) _ambient.w = D_004373E0[3];
    if (_ambient.x > D_004373F0[0]) _ambient.x = D_004373F0[0];
    if (_ambient.y > D_004373F0[1]) _ambient.y = D_004373F0[1];
    if (_ambient.z > D_004373F0[2]) _ambient.z = D_004373F0[2];
    if (_ambient.w > D_004373F0[3]) _ambient.w = D_004373F0[3];
}

void igMaterialAttr::vfunc80(const igVec4f& color) {
    _emission = color;
    if (_emission.x < D_004373E0[0]) _emission.x = D_004373E0[0];
    if (_emission.y < D_004373E0[1]) _emission.y = D_004373E0[1];
    if (_emission.z < D_004373E0[2]) _emission.z = D_004373E0[2];
    if (_emission.w < D_004373E0[3]) _emission.w = D_004373E0[3];
    if (_emission.x > D_004373F0[0]) _emission.x = D_004373F0[0];
    if (_emission.y > D_004373F0[1]) _emission.y = D_004373F0[1];
    if (_emission.z > D_004373F0[2]) _emission.z = D_004373F0[2];
    if (_emission.w > D_004373F0[3]) _emission.w = D_004373F0[3];
}

void igMaterialAttr::vfunc58(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc1B4(_ambient, _diffuse, _specular, _emission, _shininess);
}

void igMaterialAttr::vfunc60(igVisualContext* context) {
    igVec4f color;
    context->vfunc1A0(color);
    vfunc84(color);
    context->vfunc190(color);
    vfunc7C(color);
    context->vfunc1A8(color);
    vfunc88(color);
    context->vfunc198(color);
    vfunc80(color);
    setShininess(context->vfunc180());
}

void igMaterialModeAttr::vfunc58(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc184(_mode);
}

void igMaterialModeAttr::vfunc60(igVisualContext* context) {
    _mode = context->vfunc188();
}

void igMatrixOptStateAttr::vfunc58(igVisualContext* context) {
    func_001BD340(context, _enabled);
}

void igMatrixOptStateAttr::vfunc60(igVisualContext* context) {
    setEnabled(func_001BD3B0(context));
}

void igMatrixOptStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

void igModelViewMatrixAttr::vfunc58(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc320(1, &_m);
}

void func_00113150() {
}

extern "C" igModelViewMatrixAttr* func_00113160() {
    if (!D_0046F308) {
        D_0046F308.instantiate(func_001523F0());
    }
    return D_0046F308;
}

void func_001131F0() {
    D_0046F308 = NULL;
}

void igModelViewMatrixAttr::vfunc60(igVisualContext* context) {
    igMatrix44f m;
    context->vfunc334(1, m);
    setM(m);
}

void igModelViewMatrixAttr::setM(const igMatrix44f& m) {
    _m = m;
}

void igVertexArray::setUsageFlags(unsigned int arg) {
    _usageFlags = arg;
}

void igMultiPassStateAttr::vfunc58(igVisualContext* context) {
    func_001BE2B0(context, _numPasses);
}

void igMultiPassStateAttr::vfunc60(igVisualContext* context) {
    setNumPasses(((igPsx2VisualContext*)context)->_bMultiPassNum);
}

void igMultiPassStateAttr::setNumPasses(int numPasses) {
    _numPasses = numPasses;
}

void igNormalizeNormalsStateAttr::vfunc58(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc1B8(_enabled);
}

void igNormalizeNormalsStateAttr::vfunc60(igVisualContext* context) {
    _enabled = context->getNormalizeNormalsState();
}

float igParticleArray::getParticleLifeEnd() {
    return _particleLifeEnd;
}

void igPixelPipelineModeAttr::vfunc58(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc23C(_pipelineMode);
}

void igPixelPipelineModeAttr::vfunc60(igVisualContext* context) {
    _pipelineMode = context->vfunc240();
}

void igPointSpriteExt::setSpriteSize(float arg) {
    _spriteSize = arg;
}

void igProjectionMatrixAttr::vfunc58(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc320(0, &_m);
}

void igProjectionMatrixAttr::vfunc60(igVisualContext* context) {
    igMatrix44f m;
    context->vfunc334(0, m);
    setM(m);
}

void igProjectionMatrixAttr::setM(const igMatrix44f& m) {
    _m = m;
}

void igVisualContext::vfuncB4(int id) {
}

void igRenderListAttr::vfunc58(igVisualContext* context) {
    if (_handle >= 0) {
        ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc304(_handle);
    }
}

void igRenderListAttr::vfunc60(igVisualContext* context) {
}

void igRenderListAttr::vfunc2C() {
    vfunc68();
    igObject::vfunc2C();
}

void igRenderListAttr::vfunc68() {
    if (_handle != -1) {
        _vc->vfunc2F8(_handle);
    }
    _handle = -1;
    _vc = NULL;
}

IG_GFX_SCISSOR_TYPE igVisualContext::getScissorType() {
    return _scissorType;
}

void igShadeModelAttr::vfunc58(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc380(_mode);
}

void igShadeModelAttr::vfunc60(igVisualContext* context) {
    setMode(context->getShadingMode());
}

void igShadeModelAttr::setMode(IG_GFX_SHADING_MODE mode) {
    _mode = mode;
}

void igPointSpriteExt::setSpriteSizeSpace(IG_GFX_SPRITE_SIZE_SPACE arg) {
    _spriteSizeSpace = arg;
}

void igStencilFunctionAttr::vfunc58(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc288(_stenFailOp, _stenPassZPassOp, _stenPassZFailOp);
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc278(_refVal);
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc280(_func);
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc290(_readMask);
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc298(_writeMask);
}

void igStencilFunctionAttr::vfunc60(igVisualContext* context) {
    setRefVal(context->getStencilRefVal());
    setFunc(context->getStencilFunc());
}

void igStencilFunctionAttr::setFunc(IG_GFX_STENCIL_FUNCTION func) {
    _func = func;
}

void igStencilFunctionAttr::setRefVal(unsigned int refVal) {
    _refVal = refVal;
}

void igStencilStateAttr::vfunc58(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc270(_enabled);
}

void igStencilStateAttr::vfunc60(igVisualContext* context) {
    setEnabled(context->vfunc274());
}

void igStencilStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

void igTexGenMatrixAttr::unitIDInvariance(igTexGenMatrixAttr* attr) {
    attr->_cachedUnitID = attr->_unitID;
}

void igTexGenMatrixAttr::setCachedUnitID(short unitID) {
    _unitID = unitID;
    igAttr::setCachedUnitID(unitID);
}

void igTexGenMatrixAttr::vfunc40() {
    igAttr::vfunc40();
    igAttr::setCachedUnitID(_unitID);
}

void igTexGenMatrixAttr::vfunc58(igVisualContext* context) {
    func_001BC9C0((igPsx2VisualContext*)context, 0xE, &m);
}

void igTexGenMatrixAttr::vfunc60(igVisualContext* context) {
    igMatrix44f matrix;
    func_001BCAC0((igPsx2VisualContext*)context, 0xE, &matrix);
    m = matrix;
}

/* The file name in a path: the text after the last '\\' or '/' (NULL for no path). */
const char* getFileName(const char* path) {
    const char* p;

    if (!path) {
        return NULL;
    }
    for (p = path + strlen(path); p > path; p--) {
        if (p[-1] == '\\' || p[-1] == '/') {
            break;
        }
    }
    return p;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", vfunc8C__13igTextureAttrFiP12igMemoryPool);

extern "C" int sscanf(const char* string, const char* format, ...);
extern "C" const char D_00426300[]; /* "%s %d %d %d %d %d %d %d %d" */
extern "C" const char D_004262E8[]; /* "NO_IMAGE" */

/* Parses a texture description and compares it with this attribute and its image name (alch285). */
int igTextureAttr::vfunc90(const char* desc) {
    char name[0x2000];
    int bColor;
    int magFilter;
    int minFilter;
    int wrapS;
    int wrapT;
    int mipmapMode;
    int source;
    int paging;
    if (sscanf(desc, D_00426300, name, &bColor, &magFilter, &minFilter, &wrapS, &wrapT, &mipmapMode, &source, &paging) != 9) {
        return 0;
    }
    const char* imageName = D_004262E8;
    if (getImage(0) && getImage(0)->_pNameString._string) {
        imageName = getFileName(getImage(0)->_pNameString._string);
    }
    if (strcmp(name, imageName) == 0 && bColor == _bColor && magFilter == _magFilter && minFilter == _minFilter
        && wrapS == _wrapS && wrapT == _wrapT && mipmapMode == _mipmapMode && source == _source && paging == _paging) {
        return 1;
    }
    return 0;
}

void igTextureAttr::vfunc60(igVisualContext* context) {
}

void igTextureAttr::vfunc40() {
    if (!_imageCount) {
        _imageCount = 1;
    }
    igAttr::vfunc40();
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", vfunc58__13igTextureAttrFP15igVisualContext);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00113D50);

igImage* igTextureAttr::getImage(int level) {
    if (level == 0) {
        return _image;
    }
    return ((igImage**)_imageMipMaps->_data)[level - 1];
}

void igTextureAttr::vfunc2C() {
    vfunc68();
    igObject::vfunc2C();
}

void igTextureAttr::vfunc68() {
    if (_texId != -1 && _vc) {
        _vc->freeTexture(_texId);
    }
    _texId = -1;
    _vc = NULL;
}

int igTextureBindAttr::vfunc74(igCapabilityManager* manager) {
    return manager->vfunc54(0x16);
}

void igTextureBindAttr::vfunc60(igVisualContext* context) {
}

void igTextureBindAttr::vfunc68() {
    if (_texture) {
        _texture->vfunc68();
    }
}

void igTextureBindAttr::vfunc6C(igVisualContext* context) {
    if (_texture) {
        _texture->vfunc6C(context);
    }
}

void igTextureBindAttr::vfunc78(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc1F0(_texture ? _texture->_texId : -1, _unitID);
}

void igTextureBindAttr::vfunc58(igVisualContext* context) {
    if (!_texture) {
        ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc1F0(-1, _unitID);
    } else {
        _texture->vfunc58(context);
        if (_texture->_texId >= 0) {
            ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc1F0(_texture->_texId, _unitID);
        }
    }
}

void igTextureBindAttr::unitIDInvariance(igTextureBindAttr* attr) {
    attr->_cachedUnitID = attr->_unitID;
}

void igTextureBindAttr::vfunc40() {
    igAttr::vfunc40();
    igAttr::setCachedUnitID(_unitID);
}

void igTextureBindAttr::setCachedUnitID(short unitID) {
    _unitID = unitID;
    igAttr::setCachedUnitID(unitID);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00114110);

extern "C" bool func_001668A0(igRegistry* registry, int section, const char* name, bool* value, bool defaultValue, int a);
extern "C" void func_00114110(bool fastApply);

extern "C" void func_001141C0() {
    bool fastApply = false;
    func_001668A0(D_00470908->_registry, 7, "enableIgTextureAttrFastApply", &fastApply, false, 0);
    func_00114110(fastApply);
}

void igTextureCoordSourceAttr::vfunc58(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc24C(_unitID, _mode, _texCoordIndex);
}

int igTextureCoordSourceAttr::vfunc74(igCapabilityManager* manager) {
    return manager->vfunc54(0x16);
}

void igTextureCoordSourceAttr::unitIDInvariance(igTextureCoordSourceAttr* attr) {
    attr->_cachedUnitID = attr->_unitID;
}

void igTextureCoordSourceAttr::vfunc40() {
    igAttr::vfunc40();
    igAttr::setCachedUnitID(_unitID);
}

void igTextureCoordSourceAttr::setCachedUnitID(short unitID) {
    _unitID = unitID;
    igAttr::setCachedUnitID(unitID);
}

void igTextureCoordSourceAttr::vfunc60(igVisualContext* context) {
    IG_GFX_TEXTURE_COORD_SOURCE mode = _mode;
    int texCoordIndex;
    context->vfunc250(_unitID, &mode, &texCoordIndex);
    _mode = mode;
    _texCoordIndex = texCoordIndex;
}

void igTextureCubeAttr::vfunc58(igVisualContext* context) {
    if (_texId < 0) {
        switch (_applyType) {
        case NOT_SET:
            if (context->vfunc8C(0x15) && _cubeImage[0]) {
                _applyType = CUBE_MAP;
            } else {
                _applyType = SPHERE_MAP;
            }
            vfunc58(context);
            break;
        case CUBE_MAP:
            if (_texId < 0) {
                _applyType = SPHERE_MAP;
                vfunc58(context);
            }
            break;
        case SPHERE_MAP:
            igTextureAttr::vfunc58(context);
            break;
        }
        if (_texId < 0) {
            return;
        }
    }
    igTextureAttr::vfunc58(context);
}

void igTextureCubeAttr::vfunc2C() {
    igTextureAttr::vfunc2C();
}

extern "C" void func_00114410(igTextureCubeAttr* attr, int mode) {
    if (mode == 1) {
        for (int i = 0; i < 6; i++) {
            igImage** slot = &attr->_cubeImage[i]._ptr;
            igImage* image = *slot;
            if (image) {
                if (image) {
                    igRef<igImage>::release(image);
                }
                *slot = NULL;
            }
        }
    } else if (mode == 2) {
        func_00113D50(attr, 0, 0);
    }
}

void igTextureFunctionAttr::unitIDInvariance(igTextureFunctionAttr* attr) {
    attr->_cachedUnitID = attr->_unitID;
}

void igTextureFunctionAttr::setCachedUnitID(short unitID) {
    _unitID = unitID;
    igAttr::setCachedUnitID(unitID);
}

void igTextureFunctionAttr::vfunc40() {
    igAttr::vfunc40();
    igAttr::setCachedUnitID(_unitID);
}

extern "C" igMetaEnum* func_0019CB40();

extern "C" void func_00114520() {
    ((igEnumMetaField*)igTextureFunctionAttr_k_mode)->_getMetaEnumFunction = func_0019CB40;
}

void igTextureFunctionAttr::vfunc28() {
    igObject::vfunc28();
    _arg0 = IG_MULTITEXTURE_ARGUMENT_TEXTURE;
    _arg1 = IG_MULTITEXTURE_ARGUMENT_PREV_STAGE_OUTPUT;
    _type = IG_MULTITEXTURE_STAGE_COMBINE2;
    _functionType = IG_MULTITEXTURE_FUNCTION_TYPE_COLOR_AND_ALPHA;
}

/* The context's multitexture extension (0x46F320). */
static igMultiTextureExt* sMultiTextureExt;

void igTextureFunctionAttr::vfunc2C() {
    if (!func_0015D920(getMeta(), true)) {
        sMultiTextureExt = NULL;
    }
    igObject::vfunc2C();
}

igMetaObject* igTextureFunctionAttr::getMeta() {
    return _Meta;
}

void igTextureFunctionAttr::vfunc60(igVisualContext* context) {
    _mode = context->vfunc248(_unitID);
    if (!sMultiTextureExt) {
        sMultiTextureExt = (igMultiTextureExt*)context->vfunc60("igMultiTextureExt");
    }
}

int igTextureFunctionAttr::vfunc74(igCapabilityManager* manager) {
    return manager->vfunc54(0x16);
}

void igTextureFunctionAttr::setType(TEXTURE_STAGE_TYPE type) {
    _type = type;
    _call_state = 0;
}

void igTextureFunctionAttr::vfunc58(igVisualContext* context) {
    if (sMultiTextureExt) {
        TEXTURE_FUNCTION_TYPE functionType = _functionType;
        if (_call_state == 2) {
            ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc244(_unitID, _mode);
        } else {
            if (_unitID > 0) {
                sMultiTextureExt->vfunc74(_unitID, functionType, _mode);
            }
            sMultiTextureExt->vfunc70(_unitID, functionType, _type);
        }
    } else {
        ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc244(_unitID, _mode);
    }
}

igObject* igTextureInfo::vfunc58(const char* name) {
    if (strncmp(name, D_003ED758, strlen(D_003ED758)) == 0) {
        name += strlen(D_003ED758);
        for (int i = 0; i < _textureList->_count; i++) {
            if (((igTextureAttr**)_textureList->_data)[i]->vfunc90(name)) {
                return ((igTextureAttr**)_textureList->_data)[i]->getImage(0);
            }
        }
    } else {
        for (int i = 0; i < _textureList->_count; i++) {
            if (((igTextureAttr**)_textureList->_data)[i]->vfunc90(name)) {
                return ((igTextureAttr**)_textureList->_data)[i];
            }
        }
    }
    return NULL;
}

bool igTextureInfo::vfunc54(igIGBFile* file, igObject* object) {
    bool result = false;
    char* desc;
    char* name;
    igRef<igObject> ref(object);
    igRef<igTextureAttr> attr(igDynamicCast<igTextureAttr>(ref));
    igMemoryPool* pool = g_default_mem_pool;
    if (attr) {
        char* attrName = attr->vfunc8C(1, pool);
        igTextureList* list = _textureList;
        if (list->find(attr) != -1 || vfunc58(attrName)) {
            result = func_00145B40(file, this, attrName, object);
        }
        pool->vfuncF4(attrName);
    } else {
        igRef<igImage> image(igDynamicCast<igImage>(ref));
        if (D_0046F328 == NULL) {
            igMetaField* field = func_0015DB50(igTextureAttr::_Meta, D_00425880);
            D_0046F328 = igDynamicCast<igObjectRefMetaField>(field);
        }
        if (image) {
            igRef<igTextureAttr> owner((igTextureAttr*)func_00162050(_textureList, D_0046F328, image));
            if (owner) {
                desc = owner->vfunc8C(1, pool);
                name = (char*)pool->vfuncC4(strlen(desc) + 1 + strlen(D_003ED758));
                sprintf(name, D_00426358, D_003ED758, desc);
                result = func_00145B40(file, this, name, object);
                pool->vfuncF4(name);
                pool->vfuncF4(desc);
            }
        }
    }
    return result;
}

extern "C" void func_00161B00(igObjectList* list, igObject* object);

igRef<igTextureAttr> igTextureInfo::vfunc5C(igTextureAttr** attr) {
    char* name = (*attr)->vfunc8C(1, g_default_mem_pool);
    igRef<igTextureAttr> texture((igTextureAttr*)vfunc58(name));
    if (!texture) {
        func_00161B00(_textureList, *attr);
        texture = *attr;
    }
    g_default_mem_pool->vfuncF4(name);
    return texture;
}

void igTextureMatrixAttr::vfunc58(igVisualContext* context) {
    func_001C4F20(context, _unitID, _isProjective);
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc320(_unitID + 2, &_m);
}

void igTextureMatrixAttr::unitIDInvariance(igTextureMatrixAttr* attr) {
    attr->_cachedUnitID = attr->_unitID;
}

void igTextureMatrixAttr::vfunc40() {
    igAttr::vfunc40();
    igAttr::setCachedUnitID(_unitID);
}

void igTextureMatrixAttr::setCachedUnitID(short unitID) {
    _unitID = unitID;
    igAttr::setCachedUnitID(unitID);
}

extern "C" bool func_001C4FA0(igVisualContext* context, int unitID);

void igTextureMatrixAttr::vfunc60(igVisualContext* context) {
    igMatrix44f matrix;
    context->vfunc334(_unitID + 2, matrix);
    setM(matrix);
    _isProjective = func_001C4FA0(context, _unitID);
}

void igTextureMatrixAttr::setM(const igMatrix44f& m) {
    _m = m;
}

int igTextureMatrixAttr::vfunc74(igCapabilityManager* manager) {
    return manager->vfunc54(0x16);
}

void igTextureMatrixStateAttr::unitIDInvariance(igTextureMatrixStateAttr* attr) {
    attr->_cachedUnitID = attr->_unitID;
}

void igTextureMatrixStateAttr::vfunc58(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc338(_unitID, _enabled);
}

void igTextureMatrixStateAttr::vfunc40() {
    igAttr::vfunc40();
    igAttr::setCachedUnitID(_unitID);
}

void igTextureMatrixStateAttr::setCachedUnitID(short unitID) {
    _unitID = unitID;
    igAttr::setCachedUnitID(unitID);
}

void igTextureMatrixStateAttr::vfunc60(igVisualContext* context) {
    setEnabled(context->vfunc33C(_unitID));
}

void igTextureMatrixStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

int igTextureMatrixStateAttr::vfunc74(igCapabilityManager* manager) {
    return manager->vfunc54(0x16);
}

void igTextureStateAttr::unitIDInvariance(igTextureStateAttr* attr) {
    attr->_cachedUnitID = attr->_unitID;
}

void igTextureStateAttr::vfunc58(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc1C8(_unitID, _enabled);
}

void igTextureStateAttr::vfunc40() {
    igAttr::vfunc40();
    igAttr::setCachedUnitID(_unitID);
}

void igTextureStateAttr::setCachedUnitID(short unitID) {
    _unitID = unitID;
    igAttr::setCachedUnitID(unitID);
}

void igTextureStateAttr::vfunc60(igVisualContext* context) {
    setEnabled(context->vfunc1CC(_unitID));
}

void igTextureStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

int igTextureStateAttr::vfunc74(igCapabilityManager* manager) {
    return manager->vfunc54(0x16);
}

void igTextureUnloadAttr::vfunc58(igVisualContext* context) {
    if (_texture && _texture->_texId != -1) {
        ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc1FC(_texture->_texId);
    }
}

void igTextureUnloadAttr::unitIDInvariance(igTextureUnloadAttr* attr) {
    attr->_cachedUnitID = attr->_unitID;
}

void igTextureUnloadAttr::vfunc40() {
    igAttr::vfunc40();
    igAttr::setCachedUnitID(_unitID);
}

void igTextureUnloadAttr::setCachedUnitID(short unitID) {
    _unitID = unitID;
    igAttr::setCachedUnitID(unitID);
}

void igTextureUnloadAttr::vfunc60(igVisualContext* context) {
}

int igTextureUnloadAttr::vfunc74(igCapabilityManager* manager) {
    return manager->vfunc54(0x16);
}

void igTimeAttr::vfunc58(igVisualContext* context) {
    context->_renderingTime = _time;
}

void igTimeAttr::vfunc60(igVisualContext* context) {
    _time = context->_renderingTime;
}

void igVertexBlendMatrixAttr::vfunc58(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc320(_blendMatID + 10, &_m);
}

void igVertexBlendMatrixAttr::blendMatIDInvariance(igVertexBlendMatrixAttr* attr) {
    attr->_cachedUnitID = attr->_blendMatID;
}

void igVertexBlendMatrixAttr::setCachedUnitID(short unitID) {
    _blendMatID = unitID;
    igAttr::setCachedUnitID(unitID);
}

void igVertexBlendMatrixAttr::vfunc40() {
    igAttr::vfunc40();
    igAttr::setCachedUnitID(_blendMatID);
}

void igVertexBlendMatrixAttr::vfunc60(igVisualContext* context) {
    igMatrix44f m;
    context->vfunc334(_blendMatID + 10, m);
    setM(m);
}

void igVertexBlendMatrixAttr::setM(const igMatrix44f& m) {
    _m = m;
}

int igVertexBlendMatrixAttr::vfunc74(igCapabilityManager* manager) {
    return manager->vfunc54(0xD);
}

static inline bool isNearOne(float v) {
    return v >= 0.999999f && v <= 1.000001f;
}

static inline bool isNearZero(float v) {
    return v >= -1e-6f && v <= 1e-6f;
}

/* Stores the skeleton transform and its inverse and notes whether the transform is the
   identity to within 1e-6 per element (alch375). */
extern "C" void func_00115310(igVertexBlendMatrixListAttr* attr, igMatrix44f* transform, igMatrix44f* inverse) {
    if (isNearOne(transform->m[0][0]) && isNearZero(transform->m[0][1]) && isNearZero(transform->m[0][2]) && isNearZero(transform->m[0][3]) &&
        isNearZero(transform->m[1][0]) && isNearOne(transform->m[1][1]) && isNearZero(transform->m[1][2]) && isNearZero(transform->m[1][3]) &&
        isNearZero(transform->m[2][0]) && isNearZero(transform->m[2][1]) && isNearOne(transform->m[2][2]) && isNearZero(transform->m[2][3]) &&
        isNearZero(transform->m[3][0]) && isNearZero(transform->m[3][1]) && isNearZero(transform->m[3][2]) && isNearOne(transform->m[3][3])) {
        attr->_isSkeletonTransformIdentity = true;
    } else {
        attr->_isSkeletonTransformIdentity = false;
    }
    attr->_skeletonTransform = *transform;
    attr->_skeletonInverseTransform = *inverse;
    attr->_isSkeletonTransformSet = true;
}

extern "C" void func_001D9B90(igMatrix44f* out, const igMatrix44f* a, const igMatrix44f* b);
extern "C" void func_00115310(igVertexBlendMatrixListAttr* attr, igMatrix44f* transform, igMatrix44f* inverse);
extern igMetaField* igMatrixObject_k_m;

void igVertexBlendMatrixListAttr::vfunc58(igVisualContext* context) {
    int count = _matrixList->_count;
    if (!_isSkeletonTransformSet) {
        func_00115310(this, &_skeletonTransform, &_skeletonInverseTransform);
    }
    if (_matrixCache == NULL && count > 0) {
        _matrixCache = func_00160BE0(this, count * sizeof(igMatrix44f), 16);
        _currentMatrixCount = count;
    }
    int i;
    if (!_isSkeletonTransformIdentity) {
        for (i = 0; i < count; i++) {
            func_001D9B90(&((igMatrix44f*)_matrixCache)[i], &_skeletonTransform, (igMatrix44f*)((char*)((igObject**)_matrixList->_data)[i] + igMatrixObject_k_m->_offset));
        }
    } else {
        for (i = 0; i < count; i++) {
            func_001D9F90(&((igMatrix44f*)_matrixCache)[i], (igMatrix44f*)((char*)((igObject**)_matrixList->_data)[i] + igMatrixObject_k_m->_offset));
        }
    }
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc308(count, (igMatrix44f*)_matrixCache);
}

void igVertexBlendMatrixListAttr::vfunc60(igVisualContext* context) {
}

void igVertexBlendMatrixListAttr::vfunc2C() {
    func_00160D80(this, _matrixCache);
    igObject::vfunc2C();
}

void igVertexBlendStateAttr::vfunc58(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc340(_enabled);
}

void igVertexBlendStateAttr::vfunc60(igVisualContext* context) {
    setEnabled(context->getVertexBlendingEnabled());
}

void igVertexBlendStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

void igViewportAttr::vfunc58(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::vfunc2D8(_x, _y, _w, _h, _nearZ, _farZ);
}

void igViewportAttr::vfunc60(igVisualContext* context) {
    int x, y, w, h;
    float nearZ, farZ;
    context->vfunc2E0(&x, &y, &w, &h, &nearZ, &farZ);
    _x = x;
    _y = y;
    _w = w;
    _h = h;
    _nearZ = nearZ;
    _farZ = farZ;
}

igRef<igAttr> igVisualContextAttrDefaultManager::vfunc58(igMetaObject* meta, int unitID) {
    if (!meta || !_visualContext) {
        return NULL;
    }
    igObjectRef object = func_0015D390(meta, func_00160E30(this));
    igRef<igAttr> attr(igDynamicCast<igAttr>(object));
    if (attr) {
        attr->setCachedUnitID(unitID);
        attr->vfunc60(_visualContext);
    }
    return attr;
}

void igAttr::vfunc60(igVisualContext* context) {
}

igMetaObject* igVisualContextAttrDefaultManager::getMeta() {
    return _Meta;
}

igMetaObject* igViewportAttr::getMeta() {
    return _Meta;
}

void igViewportAttr::vfunc78(int x, int y, int w, int h, float nearZ, float farZ) {
    _x = x;
    _y = y;
    _w = w;
    _h = h;
    _nearZ = nearZ;
    _farZ = farZ;
}

void igAttr::vfunc54() {
}

void igAttr::vfunc64() {
}

void igAttr::vfunc68() {
}

void igAttr::vfunc70() {
}

int igAttr::vfunc74(igCapabilityManager* manager) {
    return 1;
}

igMetaObject* igVertexBlendStateAttr::getMeta() {
    return _Meta;
}

igMetaObject* igVertexBlendMatrixListAttr::getMeta() {
    return _Meta;
}

igMetaObject* igVertexBlendMatrixAttr::getMeta() {
    return _Meta;
}

igMetaObject* igTimeAttr::getMeta() {
    return _Meta;
}

igMetaObject* igTextureUnloadAttr::getMeta() {
    return _Meta;
}

void igTextureUnloadAttr::setTexture(igTextureAttr* texture) {
    _texture = texture;
}

igMetaObject* igTextureStateAttr::getMeta() {
    return _Meta;
}

igMetaObject* igTextureMatrixStateAttr::getMeta() {
    return _Meta;
}

igMetaObject* igTextureMatrixAttr::getMeta() {
    return _Meta;
}

igMetaObject* igTextureInfo::getMeta() {
    return _Meta;
}

igTextureFunctionAttr::TEXTURE_STAGE_TYPE igTextureFunctionAttr::getType() {
    return _type;
}

void igTextureFunctionAttr::setFunctionType(TEXTURE_FUNCTION_TYPE arg) {
    _functionType = arg;
}

igTextureFunctionAttr::TEXTURE_FUNCTION_TYPE igTextureFunctionAttr::getFunctionType() {
    return _functionType;
}

igMetaObject* igTextureCubeAttr::getMeta() {
    return _Meta;
}

void igTextureAttr::setMagFilter(IG_GFX_TEXTURE_FILTER arg) {
    _magFilter = arg;
}

void igTextureAttr::setMinFilter(IG_GFX_TEXTURE_FILTER arg) {
    _minFilter = arg;
}

void igTextureAttr::setWrapS(IG_GFX_TEXTURE_WRAP arg) {
    _wrapS = arg;
}

void igTextureAttr::setWrapT(IG_GFX_TEXTURE_WRAP arg) {
    _wrapT = arg;
}

void igTextureAttr::vfunc88(igVisualContext* vc) {
    _vc = vc;
}

igMetaObject* igTextureCoordSourceAttr::getMeta() {
    return _Meta;
}

void igTextureCoordSourceAttr::setMode(IG_GFX_TEXTURE_COORD_SOURCE mode) {
    _mode = mode;
}

void igTextureCoordSourceAttr::setTexCoordIndex(int arg) {
    _texCoordIndex = arg;
}

igMetaObject* igTextureBindAttr::getMeta() {
    return _Meta;
}

void igTextureBindAttr::vfunc7C(igTextureAttr* texture) {
    _texture = texture;
}

igMetaObject* igTextureAttr::getMeta() {
    return _Meta;
}

igMetaObject* igTexGenMatrixAttr::getMeta() {
    return _Meta;
}

void igTexGenMatrixAttr::setM(const igMatrix44f& matrix) {
    m = matrix;
}

igMetaObject* igStencilStateAttr::getMeta() {
    return _Meta;
}

igMetaObject* igStencilFunctionAttr::getMeta() {
    return _Meta;
}

unsigned int igStencilFunctionAttr::getRefVal() {
    return _refVal;
}

void igStencilFunctionAttr::vfunc84(IG_GFX_STENCIL_OPERATION stenFailOp, IG_GFX_STENCIL_OPERATION stenPassZPassOp,
                                    IG_GFX_STENCIL_OPERATION stenPassZFailOp) {
    _stenFailOp = stenFailOp;
    _stenPassZPassOp = stenPassZPassOp;
    _stenPassZFailOp = stenPassZFailOp;
}

void igStencilFunctionAttr::vfunc88(IG_GFX_STENCIL_OPERATION* stenFailOp, IG_GFX_STENCIL_OPERATION* stenPassZPassOp,
                                    IG_GFX_STENCIL_OPERATION* stenPassZFailOp) {
    *stenFailOp = _stenFailOp;
    *stenPassZPassOp = _stenPassZPassOp;
    *stenPassZFailOp = _stenPassZFailOp;
}

void igStencilFunctionAttr::setReadMask(unsigned int arg) {
    _readMask = arg;
}

void igStencilFunctionAttr::setWriteMask(unsigned int arg) {
    _writeMask = arg;
}

igMetaObject* igShadeModelAttr::getMeta() {
    return _Meta;
}

igMetaObject* igRenderListAttr::getMeta() {
    return _Meta;
}

void igRenderListAttr::vfunc78(igVisualContext* vc) {
    _vc = vc;
}

igMetaObject* igProjectionMatrixAttr::getMeta() {
    return _Meta;
}

igMetaObject* igPixelPipelineModeAttr::getMeta() {
    return _Meta;
}

igMetaObject* igNormalizeNormalsStateAttr::getMeta() {
    return _Meta;
}

igMetaObject* igMultiPassStateAttr::getMeta() {
    return _Meta;
}

igMetaObject* igModelViewMatrixAttr::getMeta() {
    return _Meta;
}

igMetaObject* igMatrixOptStateAttr::getMeta() {
    return _Meta;
}

igMetaObject* igMaterialModeAttr::getMeta() {
    return _Meta;
}

igMetaObject* igMaterialAttr::getMeta() {
    return _Meta;
}

igMetaObject* igLightingStateAttr::getMeta() {
    return _Meta;
}

igMetaObject* igLightStateAttr::getMeta() {
    return _Meta;
}

igMetaObject* igLightAttr::getMeta() {
    return _Meta;
}

void igLightAttr::vfunc98(igVisualContext* vc) {
    _vc = vc;
}

igMetaObject* igGeometrySetAttr::getMeta() {
    return _Meta;
}

igMetaObject* igGeometryMaskAttr::getMeta() {
    return _Meta;
}

igMetaObject* igGeometryAttr1_5::getMeta() {
    return _Meta;
}

igRef<igPrimLengthArray> igGeometryAttr1_5::vfuncA4() {
    return _stripLengths;
}

unsigned int igGeometryAttr1_5::getPrimLength(int index) {
    return _stripLengths->vfunc64(index);
}

igMetaObject* igGeometryAttr::getMeta() {
    return _Meta;
}

igMetaObject* igGenericAttrDefaultManager::getMeta() {
    return _Meta;
}

igMetaObject* igFogStateAttr::getMeta() {
    return _Meta;
}

igMetaObject* igFogAttr::getMeta() {
    return _Meta;
}

igMetaObject* igDisplayListAttr::getMeta() {
    return _Meta;
}

void igDisplayListAttr::vfunc68() {
    _contents->_count = 0;
}

igMetaObject* igDepthWriteStateAttr::getMeta() {
    return _Meta;
}

igMetaObject* igDepthStateAttr::getMeta() {
    return _Meta;
}

igMetaObject* igCullFaceAttr::getMeta() {
    return _Meta;
}

igMetaObject* igColorMaskAttr::getMeta() {
    return _Meta;
}

igMetaObject* igColorAttr::getMeta() {
    return _Meta;
}

void igColorAttr::setColor(const igVec4f& color) {
    _color.x = color.x;
    _color.y = color.y;
    _color.z = color.z;
    _color.w = color.w;
    colorInvariance(this);
}

igMetaObject* igClippingStateAttr::getMeta() {
    return _Meta;
}

igMetaObject* igClearAttr::getMeta() {
    return _Meta;
}

igMetaObject* igBlendStateAttr::getMeta() {
    return _Meta;
}

igMetaObject* igBlendMatrixPaletteAttr::getMeta() {
    return _Meta;
}

void igBlendMatrixPaletteAttr::vfunc40() {
    if (_capacity == 0) {
        _capacity = _currentMatrixCount;
    }
}

igMetaObject* igBlendMatricesAttr::getMeta() {
    return _Meta;
}

void igBlendMatricesAttr::vfunc40() {
    if (_matrixCacheCapacity == 0) {
        _matrixCacheCapacity = _currentMatrixCount;
    }
}

igMetaObject* igAttrPool::getMeta() {
    return _Meta;
}

igMetaObject* igAttrDefaultManager::getMeta() {
    return _Meta;
}

igMetaObject* igAlphaStateAttr::getMeta() {
    return _Meta;
}

igMetaObject* igAlphaFunctionAttr::getMeta() {
    return _Meta;
}

igMetaObject* igAttrList::getMeta() {
    return _Meta;
}

void igObjectList::vfunc34() {
    vfunc44();
}

igMetaObject* igObjectList::getMeta() {
    return _Meta;
}

igMetaObject* igNonRefCountedAttrList::getMeta() {
    return _Meta;
}

void igNonRefCountedObjectList::vfunc34() {
    vfunc44();
}

igMetaObject* igNonRefCountedObjectList::getMeta() {
    return _Meta;
}

igMetaObject* igNonRefCountedObjectList::vfunc58() {
    return igObject::_Meta;
}

igMetaObject* igAttrListList::getMeta() {
    return _Meta;
}

igMetaObject* igGeometryAttrList::getMeta() {
    return _Meta;
}

igMetaObject* igTextureList::getMeta() {
    return _Meta;
}

igMetaObject* igBlendMatrixPaletteAttrList::getMeta() {
    return _Meta;
}

igMetaObject* igLightList::getMeta() {
    return _Meta;
}

igMetaObject* igLightStateAttrList::getMeta() {
    return _Meta;
}

igMetaObject* igModelViewMatrixAttrList::getMeta() {
    return _Meta;
}

igMetaObject* igVec3fList::getMeta() {
    return _Meta;
}

igMetaObject* igDataList::getMeta() {
    return _Meta;
}

igMetaObject* igImageMipMapList::getMeta() {
    return _Meta;
}

igMetaObject* igNamedObject::getMeta() {
    return _Meta;
}

igMetaObject* igObjectList::vfunc58() {
    return igObject::_Meta;
}

igMetaObject* igVisualAttribute::getMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116460);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116470);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116480);

extern "C" int func_00116490(igTDataList<igObject*>* list, igObject* const& key) {
    int low = 0;
    int high = list->_count - 1;
    while (low < high) {
        int mid = (low + high) >> 1;
        if (((igObject**)list->_data)[mid] < key) {
            low = mid + 1;
        } else if (key < ((igObject**)list->_data)[mid]) {
            high = mid - 1;
        } else {
            return mid;
        }
    }
    if (list->_count == 0) {
        return 0;
    }
    if (((igObject**)list->_data)[low] < key) {
        return low + 1;
    }
    return low;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116530);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116540);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116550);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116560);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116570);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116580);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116590);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_001165A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_001165B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_001165C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_001165F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116670);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_001166F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116770);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_001167F0);

igMetaObject* igDataList::getStaticMeta() {
    return _Meta;
}

igResult igThread::vfunc84(void* arg) {
    if (!vfunc78()) {
        _arg = arg;
        return D_0042B270;
    }
    return D_0042B278;
}

igResult igThread::vfunc7C(void* function) {
    if (!vfunc78()) {
        _function = function;
        return D_0042B270;
    }
    return D_0042B278;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116960);
