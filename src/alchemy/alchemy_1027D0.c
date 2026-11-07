#include "common.h"
/* tools/alchemy_twins.py: begin */
#include "alchemy/igArkCore.h"
#include "alchemy/igAlphaFunctionAttr.h"
#include "alchemy/igAlphaStateAttr.h"
#include "alchemy/igAttr.h"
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

extern "C" igMetaField* func_0012FF10(); /* makes an igBoolMetaField */
extern "C" igMetaField* func_001252B0(); /* makes an igIntMetaField */
extern "C" igMetaField* func_00128E30(); /* makes an igEnumMetaField */
extern "C" igMetaField* func_00127010(); /* makes an igFloatMetaField */
extern "C" igMetaField* func_00117A90(); /* makes an igUnsignedIntMetaField */
extern "C" igMetaField* func_0011EDB0(); /* makes an igObjectRefMetaField */
extern "C" igMetaField* func_00121250(); /* makes an igMemoryRefMetaField */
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
extern "C" void func_0010F340();
extern "C" void func_0010EBE0();
extern "C" void func_00108430();
extern "C" void func_00108440();
extern "C" void func_0010E2C0();
extern "C" void func_0010E2D0();
extern "C" void func_0015E090(void (*function)());
extern "C" void func_00160D80(igObject* object, void* memory);
extern "C" void func_001C39D0(igVisualContext* context, int texId, int unitID);
extern igRef<igAttrPool> D_0046F2B8;
extern igRef<igModelViewMatrixAttr> D_0046F308;

/* alch7 */
#include "alchemy/igBlendEquationExt.h"
#include "alchemy/igMultiTextureExt.h"
#include "alchemy/igPsx2VisualContext.h"
#include <string.h>

extern "C" igMetaField* func_0011B460(); /* makes an igShortMetaField (alchemy_1169E0) */
extern "C" void func_00169EA0(igMetaField* field, short value); /* a short field's default */
extern "C" igMetaEnum* func_00191510(); /* IG_GFX_TEXTURE_COORD_SOURCE */

/* alch7: igPsx2VisualContext's implementations (alchemy_1911B0), which the attributes' apply
   slots (0x58) call directly; as `extern "C"` calls on the context (alch5's ruling). An enum
   field passed to an `unsigned int` (or `int` from `short`) parameter is loaded before the
   context moves to a0: the conversion is the evidence for those parameter types. */
extern "C" {
void func_001BD000(igVisualContext* context, unsigned int src, unsigned int dst,
                   unsigned char blendConstant, int blendStage);
bool func_001BD3B0(igVisualContext* context);
void func_001C4FB0(igVisualContext* context, int unitID, int mode);
void vfunc2B4__19igPsx2VisualContextFi(igVisualContext* context, unsigned int clearMode);
void func_001B2FF0(igVisualContext* context, int x, int y, int w, int h, float nearZ, float farZ);
void vfunc2BC__19igPsx2VisualContextFUi(igVisualContext* context, unsigned int color);
void func_001B3320(igVisualContext* context, float depth);
void func_001B3400(igVisualContext* context, unsigned int stencil);
void func_001B5880(igVisualContext* context, int handle);
void func_001B5CF0(igVisualContext* context, unsigned int color);
void vfunc108__19igPsx2VisualContextFPCUi(igVisualContext* context, unsigned int* mask);
void func_001B9320(igVisualContext* context, bool enabled);
void func_001B9650(igVisualContext* context, int lightId, bool enabled);
void func_001BA820(igVisualContext* context, const igVec4f& ambient, const igVec4f& diffuse,
                   const igVec4f& specular, const igVec4f& emission, float shininess);
void func_001BAC20(igVisualContext* context, unsigned int mode);
void func_001BB5F0(igVisualContext* context, int index, const igMatrix44f& matrix);
void func_001BC9C0(igVisualContext* context, int index, const igMatrix44f& matrix);
void func_001BCB20(igVisualContext* context, int unitID, bool enabled);
void func_001BCDF0(igVisualContext* context, bool enabled);
void func_001BCE60(igVisualContext* context, bool enabled);
void func_001BCEB0(igVisualContext* context, bool enabled);
void func_001BD1D0(igVisualContext* context, bool enabled);
void vfunc360__19igPsx2VisualContextF21IG_GFX_ALPHA_FUNCTION(igVisualContext* context, unsigned int func);
void vfunc368__19igPsx2VisualContextFf(igVisualContext* context, float refValue);
void func_001BD340(igVisualContext* context, bool enabled);
void func_001BD3C0(igVisualContext* context, bool enabled);
void vfunc378__19igPsx2VisualContextFbbbb(igVisualContext* context, bool red, bool green, bool blue, bool alpha);
void func_001BD4E0(igVisualContext* context, unsigned int mode);
void func_001BD560(igVisualContext* context, bool enabled);
void func_001BD600(igVisualContext* context, IG_GFX_CULL_FACE_MODE mode);
void func_001BD6B0(igVisualContext* context, bool enabled);
void vfunc3A8__19igPsx2VisualContextFb(igVisualContext* context, bool enabled);
void func_001BD910(igVisualContext* context, bool enabled);
void vfunc278__19igPsx2VisualContextFi(igVisualContext* context, unsigned int refVal);
void func_001BD9D0(igVisualContext* context, IG_GFX_STENCIL_FUNCTION func);
void func_001BDA90(igVisualContext* context, IG_GFX_STENCIL_OPERATION stenFail,
                   IG_GFX_STENCIL_OPERATION passZPass, IG_GFX_STENCIL_OPERATION passZFail);
void vfunc290__19igPsx2VisualContextFUi(igVisualContext* context, unsigned int readMask);
void vfunc298__19igPsx2VisualContextFUi(igVisualContext* context, unsigned int writeMask);
void func_001BDBB0(igVisualContext* context, bool enabled);
void func_001BDC30(igVisualContext* context, float density);
void func_001BDCA0(igVisualContext* context, unsigned int mode);
void func_001BDD10(igVisualContext* context, const igVec4f& color);
void func_001BDE00(igVisualContext* context, float nearVal);
void func_001BDE70(igVisualContext* context, float farVal);
void func_001BE190(igVisualContext* context, IG_GFX_PIXEL_PIPELINE_MODE mode);
void func_001BE2B0(igVisualContext* context, int numPasses);
void func_001C2FD0(igVisualContext* context, int unitID, bool enabled);
void func_001C39D0(igVisualContext* context, int texId, int unitID);
void func_001C4250(igVisualContext* context, int texId);
void func_001C4F20(igVisualContext* context, int unitID, bool projective);
void func_001C51C0(igVisualContext* context, int unitID, unsigned int mode,
                   int texCoordIndex);
void func_001C86D0(igVisualContext* context, unsigned int count, igMatrix44f* matrices);
}

#ifdef NON_MATCHING
/* The file's module-init flag (0x46E800). */
static bool sModuleInitialised;

extern "C" void func_001027D0() {
    if (!sModuleInitialised) {
        sModuleInitialised = true;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_001027D0);
#endif

igVisualContextAttrDefaultManager* igVisualContextAttrDefaultManager::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVisualContextAttrDefaultManager*)func_0015D620(_Meta, pool);
}

void* igVisualContextAttrDefaultManager::instantiateVtable() {
    igVisualContextAttrDefaultManager* object = new (NULL) igVisualContextAttrDefaultManager;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igVisualContextAttrDefaultManager::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVisualContextAttrDefaultManager::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00191EC0, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igAttrDefaultManager::arkRegister,
                                     igAttrDefaultManager::getStaticMeta, getClassMeta,
                                     "igVisualContextAttrDefaultManager", 0xC, instantiateVtable,
                                     NULL, arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__33igVisualContextAttrDefaultManagerFv);
#endif

igMetaObject* igVisualContextAttrDefaultManager::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igAttrDefaultManager::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__33igVisualContextAttrDefaultManagerFv);

void igVisualAttribute::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVisualAttribute::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(true, &_Meta, igAttr::arkRegister, igAttr::getStaticMeta,
                                     getClassMeta, "igVisualAttribute", 0xC, NULL, NULL, NULL,
                                     NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__17igVisualAttributeFv);
#endif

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
    igViewportAttr* object = new (NULL) igViewportAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igViewportAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igViewportAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igScissorExt::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igViewportAttr", 0x28, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__14igViewportAttrFv);
#endif

igMetaObject* igViewportAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igVisualAttribute::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__14igViewportAttrFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00103040);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_001030C0);

void* igVertexBlendStateAttr::instantiateVtable() {
    igVertexBlendStateAttr* object = new (NULL) igVertexBlendStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igVertexBlendStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVertexBlendStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igVertexBlendStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__22igVertexBlendStateAttrFv);
#endif

igMetaObject* igVertexBlendStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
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
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__22igVertexBlendStateAttrFv);
#endif

igVertexBlendMatrixListAttr* igVertexBlendMatrixListAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVertexBlendMatrixListAttr*)func_0015D620(_Meta, pool);
}

void* igVertexBlendMatrixListAttr::instantiateVtable() {
    igVertexBlendMatrixListAttr* object = new (NULL) igVertexBlendMatrixListAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igVertexBlendMatrixListAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVertexBlendMatrixListAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMatrixObjectList::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igVertexBlendMatrixListAttr", 0x9C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__27igVertexBlendMatrixListAttrFv);
#endif

igMetaObject* igVertexBlendMatrixListAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__27igVertexBlendMatrixListAttrFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00103700);

igVertexBlendMatrixAttr* igVertexBlendMatrixAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVertexBlendMatrixAttr*)func_0015D620(_Meta, pool);
}

void* igVertexBlendMatrixAttr::instantiateVtable() {
    igVertexBlendMatrixAttr* object = new (NULL) igVertexBlendMatrixAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igVertexBlendMatrixAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igVertexBlendMatrixAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igVertexBlendMatrixAttr", 0x50, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__23igVertexBlendMatrixAttrFv);
#endif

igMetaObject* igVertexBlendMatrixAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__23igVertexBlendMatrixAttrFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00103A30);

igTimeAttr* igTimeAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTimeAttr*)func_0015D620(_Meta, pool);
}

void* igTimeAttr::instantiateVtable() {
    igTimeAttr* object = new (NULL) igTimeAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igTimeAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igTimeAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta, "igTimeAttr",
                                     0x18, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__10igTimeAttrFv);
#endif

igMetaObject* igTimeAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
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
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__10igTimeAttrFv);
#endif

void* igTextureUnloadAttr::instantiateVtable() {
    igTextureUnloadAttr* object = new (NULL) igTextureUnloadAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igTextureUnloadAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igTextureUnloadAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igTextureAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igTextureUnloadAttr", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__19igTextureUnloadAttrFv);
#endif

igMetaObject* igTextureUnloadAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__19igTextureUnloadAttrFv);

igTextureStateAttr* igTextureStateAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTextureStateAttr*)func_0015D620(_Meta, pool);
}

void* igTextureStateAttr::instantiateVtable() {
    igTextureStateAttr* object = new (NULL) igTextureStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igTextureStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igTextureStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igTextureStateAttr", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__18igTextureStateAttrFv);
#endif

igMetaObject* igTextureStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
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
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__18igTextureStateAttrFv);
#endif

igTextureMatrixStateAttr* igTextureMatrixStateAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTextureMatrixStateAttr*)func_0015D620(_Meta, pool);
}

void* igTextureMatrixStateAttr::instantiateVtable() {
    igTextureMatrixStateAttr* object = new (NULL) igTextureMatrixStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igTextureMatrixStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igTextureMatrixStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igTextureMatrixStateAttr", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__24igTextureMatrixStateAttrFv);
#endif

igMetaObject* igTextureMatrixStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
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
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__24igTextureMatrixStateAttrFv);
#endif

igTextureMatrixAttr* igTextureMatrixAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTextureMatrixAttr*)func_0015D620(_Meta, pool);
}

void* igTextureMatrixAttr::instantiateVtable() {
    igTextureMatrixAttr* object = new (NULL) igTextureMatrixAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igTextureMatrixAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igTextureMatrixAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igTextureMatrixAttr", 0x54, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__19igTextureMatrixAttrFv);
#endif

igMetaObject* igTextureMatrixAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__19igTextureMatrixAttrFv);

void* igTextureInfo::instantiateVtable() {
    igTextureInfo* object = new (NULL) igTextureInfo;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igTextureInfo::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igTextureInfo::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igTextureList::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igInfo::arkRegister, igInfo::getStaticMeta,
                                     getClassMeta, "igTextureInfo", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__13igTextureInfoFv);
#endif

igMetaObject* igTextureInfo::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igInfo::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__13igTextureInfoFv);

igTextureFunctionAttr* igTextureFunctionAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTextureFunctionAttr*)func_0015D620(_Meta, pool);
}

void* igTextureFunctionAttr::instantiateVtable() {
    igTextureFunctionAttr* object = new (NULL) igTextureFunctionAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igTextureFunctionAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igTextureFunctionAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igTextureFunctionAttr", 0x28, instantiateVtable, NULL,
                                     arkRegisterFields, func_00105090, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__21igTextureFunctionAttrFv);
#endif

igMetaObject* igTextureFunctionAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__21igTextureFunctionAttrFv);

void func_00105090() {
    func_00114520();
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_001050A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", instantiateVtable__17igTextureCubeAttrFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00105200);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00105280);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00105300);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00105460);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_001054E0);

void igTextureCubeAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igTextureCubeAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igImage::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igTextureAttr::arkRegister,
                                     igTextureAttr::getStaticMeta, getClassMeta,
                                     "igTextureCubeAttr", 0x68, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__17igTextureCubeAttrFv);
#endif

igMetaObject* igTextureCubeAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igTextureAttr::getStaticMeta() {
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__17igTextureCubeAttrFv);

igTextureCoordSourceAttr* igTextureCoordSourceAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTextureCoordSourceAttr*)func_0015D620(_Meta, pool);
}

void* igTextureCoordSourceAttr::instantiateVtable() {
    igTextureCoordSourceAttr* object = new (NULL) igTextureCoordSourceAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igTextureCoordSourceAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igTextureCoordSourceAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igTextureCoordSourceAttr", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__24igTextureCoordSourceAttrFv);
#endif

igMetaObject* igTextureCoordSourceAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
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
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__24igTextureCoordSourceAttrFv);
#endif

igTextureBindAttr* igTextureBindAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTextureBindAttr*)func_0015D620(_Meta, pool);
}

void* igTextureBindAttr::instantiateVtable() {
    igTextureBindAttr* object = new (NULL) igTextureBindAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igTextureBindAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igTextureBindAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igTextureAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igTextureBindAttr", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, func_00105D40, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__17igTextureBindAttrFv);
#endif

igMetaObject* igTextureBindAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__17igTextureBindAttrFv);

void func_00105D40() {
    func_001141C0();
}

igTextureAttr* igTextureAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTextureAttr*)func_0015D620(_Meta, pool);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", instantiateVtable__13igTextureAttrFv);

void igTextureAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igTextureAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igImage::registerClass, igTextureUnloadAttr::registerClass, igImageMipMapList::registerClass, func_00191EC0, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igTextureAttr", 0x48, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__13igTextureAttrFv);
#endif

igMetaObject* igTextureAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__13igTextureAttrFv);

void* igImageMipMapList::instantiateVtable() {
    igImageMipMapList* object = new (NULL) igImageMipMapList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igImageMipMapList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igImageMipMapList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igImage::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igImageMipMapList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__17igImageMipMapListFv);
#endif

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
    igTexGenMatrixAttr* object = new (NULL) igTexGenMatrixAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igTexGenMatrixAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igTexGenMatrixAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igTexGenMatrixAttr", 0x50, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__18igTexGenMatrixAttrFv);
#endif

igMetaObject* igTexGenMatrixAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__18igTexGenMatrixAttrFv);

void* igStencilStateAttr::instantiateVtable() {
    igStencilStateAttr* object = new (NULL) igStencilStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igStencilStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igStencilStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igStencilStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__18igStencilStateAttrFv);
#endif

igMetaObject* igStencilStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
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
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__18igStencilStateAttrFv);
#endif

igStencilFunctionAttr* igStencilFunctionAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igStencilFunctionAttr*)func_0015D620(_Meta, pool);
}

void* igStencilFunctionAttr::instantiateVtable() {
    igStencilFunctionAttr* object = new (NULL) igStencilFunctionAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igStencilFunctionAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igStencilFunctionAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igStencilFunctionAttr", 0x28, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__21igStencilFunctionAttrFv);
#endif

igMetaObject* igStencilFunctionAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__21igStencilFunctionAttrFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00106D50);

void* igShadeModelAttr::instantiateVtable() {
    igShadeModelAttr* object = new (NULL) igShadeModelAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igShadeModelAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igShadeModelAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igShadeModelAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__16igShadeModelAttrFv);
#endif

igMetaObject* igShadeModelAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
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
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__16igShadeModelAttrFv);
#endif

void* igRenderListAttr::instantiateVtable() {
    igRenderListAttr* object = new (NULL) igRenderListAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igRenderListAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igRenderListAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00191EC0, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igRenderListAttr", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__16igRenderListAttrFv);
#endif

igMetaObject* igRenderListAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__16igRenderListAttrFv);

igProjectionMatrixAttr* igProjectionMatrixAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igProjectionMatrixAttr*)func_0015D620(_Meta, pool);
}

void* igProjectionMatrixAttr::instantiateVtable() {
    igProjectionMatrixAttr* object = new (NULL) igProjectionMatrixAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igProjectionMatrixAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igProjectionMatrixAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igProjectionMatrixAttr", 0x4C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__22igProjectionMatrixAttrFv);
#endif

igMetaObject* igProjectionMatrixAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__22igProjectionMatrixAttrFv);

igPixelPipelineModeAttr* igPixelPipelineModeAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igPixelPipelineModeAttr*)func_0015D620(_Meta, pool);
}

void* igPixelPipelineModeAttr::instantiateVtable() {
    igPixelPipelineModeAttr* object = new (NULL) igPixelPipelineModeAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igPixelPipelineModeAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igPixelPipelineModeAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igPixelPipelineModeAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__23igPixelPipelineModeAttrFv);
#endif

igMetaObject* igPixelPipelineModeAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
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
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__23igPixelPipelineModeAttrFv);
#endif

void* igNormalizeNormalsStateAttr::instantiateVtable() {
    igNormalizeNormalsStateAttr* object = new (NULL) igNormalizeNormalsStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igNormalizeNormalsStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igNormalizeNormalsStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igNormalizeNormalsStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__27igNormalizeNormalsStateAttrFv);
#endif

igMetaObject* igNormalizeNormalsStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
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
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__27igNormalizeNormalsStateAttrFv);
#endif

igMultiPassStateAttr* igMultiPassStateAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMultiPassStateAttr*)func_0015D620(_Meta, pool);
}

void* igMultiPassStateAttr::instantiateVtable() {
    igMultiPassStateAttr* object = new (NULL) igMultiPassStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMultiPassStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMultiPassStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igMultiPassStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__20igMultiPassStateAttrFv);
#endif

igMetaObject* igMultiPassStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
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
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__20igMultiPassStateAttrFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00107DB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00107E30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00107EB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00107F30);

void* igModelViewMatrixAttrList::instantiateVtable() {
    igModelViewMatrixAttrList* object = new (NULL) igModelViewMatrixAttrList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igModelViewMatrixAttrList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igModelViewMatrixAttrList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igModelViewMatrixAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igModelViewMatrixAttrList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__25igModelViewMatrixAttrListFv);
#endif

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
    igModelViewMatrixAttr* object = new (NULL) igModelViewMatrixAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igModelViewMatrixAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igModelViewMatrixAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igModelViewMatrixAttr", 0x4C, instantiateVtable, NULL,
                                     arkRegisterFields, func_00108430, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__21igModelViewMatrixAttrFv);
#endif

igMetaObject* igModelViewMatrixAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__21igModelViewMatrixAttrFv);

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
    igMatrixOptStateAttr* object = new (NULL) igMatrixOptStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMatrixOptStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMatrixOptStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igMatrixOptStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__20igMatrixOptStateAttrFv);
#endif

igMetaObject* igMatrixOptStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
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
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__20igMatrixOptStateAttrFv);
#endif

igMaterialModeAttr* igMaterialModeAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMaterialModeAttr*)func_0015D620(_Meta, pool);
}

void* igMaterialModeAttr::instantiateVtable() {
    igMaterialModeAttr* object = new (NULL) igMaterialModeAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igMaterialModeAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMaterialModeAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igMaterialModeAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__18igMaterialModeAttrFv);
#endif

igMetaObject* igMaterialModeAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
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
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__18igMaterialModeAttrFv);
#endif

igMaterialAttr* igMaterialAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMaterialAttr*)func_0015D620(_Meta, pool);
}

#ifdef NON_MATCHING
void* igMaterialAttr::instantiateVtable() {
    igMaterialAttr* object = new (NULL) igMaterialAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", instantiateVtable__14igMaterialAttrFv);
#endif

void igMaterialAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igMaterialAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister, igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igMaterialAttr", 0x54, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__14igMaterialAttrFv);
#endif

igMetaObject* igMaterialAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__14igMaterialAttrFv);

igLightingStateAttr* igLightingStateAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igLightingStateAttr*)func_0015D620(_Meta, pool);
}

void* igLightingStateAttr::instantiateVtable() {
    igLightingStateAttr* object = new (NULL) igLightingStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igLightingStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igLightingStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igLightingStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__19igLightingStateAttrFv);
#endif

igMetaObject* igLightingStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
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
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__19igLightingStateAttrFv);
#endif

void* igLightStateAttrList::instantiateVtable() {
    igLightStateAttrList* object = new (NULL) igLightStateAttrList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igLightStateAttrList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igLightStateAttrList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igLightStateAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igLightStateAttrList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__20igLightStateAttrListFv);
#endif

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
    igLightStateAttr* object = new (NULL) igLightStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igLightStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igLightStateAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igLightAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igLightStateAttr", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__16igLightStateAttrFv);
#endif

igMetaObject* igLightStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__16igLightStateAttrFv);

void* igLightList::instantiateVtable() {
    igLightList* object = new (NULL) igLightList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igLightList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igLightList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igLightAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igLightList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__11igLightListFv);
#endif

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
    igLightAttr* object = new (NULL) igLightAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igLightAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igLightAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00191EC0, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta, "igLightAttr",
                                     0x94, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__11igLightAttrFv);
#endif

igMetaObject* igLightAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__11igLightAttrFv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00109CE0);

void* igGeometrySetAttr::instantiateVtable() {
    igGeometrySetAttr* object = new (NULL) igGeometrySetAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igGeometrySetAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igGeometrySetAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {func_00191EC0, igGeometryAttrList::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igGeometrySetAttr", 0x20, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__17igGeometrySetAttrFv);
#endif

igMetaObject* igGeometrySetAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__17igGeometrySetAttrFv);

igGeometryMaskAttr* igGeometryMaskAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igGeometryMaskAttr*)func_0015D620(_Meta, pool);
}

void* igGeometryMaskAttr::instantiateVtable() {
    igGeometryMaskAttr* object = new (NULL) igGeometryMaskAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igGeometryMaskAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igGeometryMaskAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igGeometryMaskAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__18igGeometryMaskAttrFv);
#endif

igMetaObject* igGeometryMaskAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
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
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__18igGeometryMaskAttrFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_0010A3D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_0010A450);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_0010A4D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", instantiateVtable__17igGeometryAttr1_5Fv);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_0010A620);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_0010A6A0);

void igGeometryAttr1_5::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igGeometryAttr1_5::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igPrimLengthArray::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igGeometryAttr::arkRegister,
                                     igGeometryAttr::getStaticMeta, getClassMeta,
                                     "igGeometryAttr1_5", 0x34, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__17igGeometryAttr1_5Fv);
#endif

igMetaObject* igGeometryAttr1_5::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaObject* igGeometryAttr::getStaticMeta() {
    return _Meta;
}

#ifdef NON_MATCHING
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
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__17igGeometryAttr1_5Fv);
#endif

igGeometryAttr* igGeometryAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igGeometryAttr*)func_0015D620(_Meta, pool);
}

void igGeometryAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igGeometryAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVertexArray::registerClass, igIndexArray::registerClass, igUnsignedIntList::registerClass, igVec3fList::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(true, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igGeometryAttr", 0x30, NULL, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__14igGeometryAttrFv);
#endif

igMetaObject* igGeometryAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__14igGeometryAttrFv);

igGenericAttrDefaultManager* igGenericAttrDefaultManager::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igGenericAttrDefaultManager*)func_0015D620(_Meta, pool);
}

void* igGenericAttrDefaultManager::instantiateVtable() {
    igGenericAttrDefaultManager* object = new (NULL) igGenericAttrDefaultManager;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igGenericAttrDefaultManager::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igGenericAttrDefaultManager::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igAttrDefaultManager::arkRegister,
                                     igAttrDefaultManager::getStaticMeta, getClassMeta,
                                     "igGenericAttrDefaultManager", 0x8, instantiateVtable, NULL,
                                     NULL, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__27igGenericAttrDefaultManagerFv);
#endif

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
    igFogStateAttr* object = new (NULL) igFogStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igFogStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igFogStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igFogStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__14igFogStateAttrFv);
#endif

igMetaObject* igFogStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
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
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__14igFogStateAttrFv);
#endif

igFogAttr* igFogAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igFogAttr*)func_0015D620(_Meta, pool);
}

void* igFogAttr::instantiateVtable() {
    igFogAttr* object = new (NULL) igFogAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igFogAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igFogAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta, "igFogAttr",
                                     0x2C, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__9igFogAttrFv);
#endif

igMetaObject* igFogAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__9igFogAttrFv);

void* igDisplayListAttr::instantiateVtable() {
    igDisplayListAttr* object = new (NULL) igDisplayListAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDisplayListAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igDisplayListAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igNonRefCountedAttrList::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igAttr::arkRegister, igAttr::getStaticMeta,
                                     getClassMeta, "igDisplayListAttr", 0x10, instantiateVtable,
                                     NULL, arkRegisterFields, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__17igDisplayListAttrFv);
#endif

igMetaObject* igDisplayListAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__17igDisplayListAttrFv);

igDepthWriteStateAttr* igDepthWriteStateAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDepthWriteStateAttr*)func_0015D620(_Meta, pool);
}

void* igDepthWriteStateAttr::instantiateVtable() {
    igDepthWriteStateAttr* object = new (NULL) igDepthWriteStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDepthWriteStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igDepthWriteStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igDepthWriteStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__21igDepthWriteStateAttrFv);
#endif

igMetaObject* igDepthWriteStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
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
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__21igDepthWriteStateAttrFv);
#endif

igDepthStateAttr* igDepthStateAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDepthStateAttr*)func_0015D620(_Meta, pool);
}

void* igDepthStateAttr::instantiateVtable() {
    igDepthStateAttr* object = new (NULL) igDepthStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igDepthStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igDepthStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igDepthStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__16igDepthStateAttrFv);
#endif

igMetaObject* igDepthStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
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
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__16igDepthStateAttrFv);
#endif

igCullFaceAttr* igCullFaceAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igCullFaceAttr*)func_0015D620(_Meta, pool);
}

void* igCullFaceAttr::instantiateVtable() {
    igCullFaceAttr* object = new (NULL) igCullFaceAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igCullFaceAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igCullFaceAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igCullFaceAttr", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__14igCullFaceAttrFv);
#endif

igMetaObject* igCullFaceAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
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
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__14igCullFaceAttrFv);
#endif

igColorMaskAttr* igColorMaskAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igColorMaskAttr*)func_0015D620(_Meta, pool);
}

void* igColorMaskAttr::instantiateVtable() {
    igColorMaskAttr* object = new (NULL) igColorMaskAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igColorMaskAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igColorMaskAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igColorMaskAttr", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__15igColorMaskAttrFv);
#endif

igMetaObject* igColorMaskAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__15igColorMaskAttrFv);

igColorAttr* igColorAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igColorAttr*)func_0015D620(_Meta, pool);
}

void* igColorAttr::instantiateVtable() {
    igColorAttr* object = new (NULL) igColorAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igColorAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igColorAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta, "igColorAttr",
                                     0x20, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__11igColorAttrFv);
#endif

igMetaObject* igColorAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__11igColorAttrFv);

void* igClippingStateAttr::instantiateVtable() {
    igClippingStateAttr* object = new (NULL) igClippingStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igClippingStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igClippingStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igClippingStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__19igClippingStateAttrFv);
#endif

igMetaObject* igClippingStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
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
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__19igClippingStateAttrFv);
#endif

void* igClearAttr::instantiateVtable() {
    igClearAttr* object = new (NULL) igClearAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igClearAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igClearAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta, "igClearAttr",
                                     0x48, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__11igClearAttrFv);
#endif

igMetaObject* igClearAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__11igClearAttrFv);

igBlendStateAttr* igBlendStateAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igBlendStateAttr*)func_0015D620(_Meta, pool);
}

void* igBlendStateAttr::instantiateVtable() {
    igBlendStateAttr* object = new (NULL) igBlendStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igBlendStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igBlendStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igBlendStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__16igBlendStateAttrFv);
#endif

igMetaObject* igBlendStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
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
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__16igBlendStateAttrFv);
#endif

void* igBlendMatrixPaletteAttrList::instantiateVtable() {
    igBlendMatrixPaletteAttrList* object = new (NULL) igBlendMatrixPaletteAttrList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igBlendMatrixPaletteAttrList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igBlendMatrixPaletteAttrList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igBlendMatrixPaletteAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igBlendMatrixPaletteAttrList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__28igBlendMatrixPaletteAttrListFv);
#endif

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
    igBlendMatrixPaletteAttr* object = new (NULL) igBlendMatrixPaletteAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igBlendMatrixPaletteAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igBlendMatrixPaletteAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igBlendMatrixPaletteAttr", 0x1C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__24igBlendMatrixPaletteAttrFv);
#endif

igMetaObject* igBlendMatrixPaletteAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__24igBlendMatrixPaletteAttrFv);

igBlendMatricesAttr* igBlendMatricesAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igBlendMatricesAttr*)func_0015D620(_Meta, pool);
}

void* igBlendMatricesAttr::instantiateVtable() {
    igBlendMatricesAttr* object = new (NULL) igBlendMatricesAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igBlendMatricesAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igBlendMatricesAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igBlendMatricesAttr", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__19igBlendMatricesAttrFv);
#endif

igMetaObject* igBlendMatricesAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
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
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__19igBlendMatricesAttrFv);
#endif

igBlendFunctionAttr* igBlendFunctionAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igBlendFunctionAttr*)func_0015D620(_Meta, pool);
}

#ifdef NON_MATCHING
void* igBlendFunctionAttr::instantiateVtable() {
    igBlendFunctionAttr* object = new (NULL) igBlendFunctionAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", instantiateVtable__19igBlendFunctionAttrFv);
#endif

void igBlendFunctionAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igBlendFunctionAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igBlendEquationExt::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister, igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igBlendFunctionAttr", 0x24, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__19igBlendFunctionAttrFv);
#endif

igMetaObject* igBlendFunctionAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__19igBlendFunctionAttrFv);

void* igTextureList::instantiateVtable() {
    igTextureList* object = new (NULL) igTextureList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igTextureList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igTextureList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igTextureAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igTextureList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__13igTextureListFv);
#endif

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
    igGeometryAttrList* object = new (NULL) igGeometryAttrList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igGeometryAttrList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igGeometryAttrList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igGeometryAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igGeometryAttrList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__18igGeometryAttrListFv);
#endif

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
    igAttrPool* object = new (NULL) igAttrPool;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igAttrPool::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAttrPool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMetaObjectList::registerClass, igAttrListList::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igAttrPool", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, func_0010E2C0, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__10igAttrPoolFv);
#endif

igMetaObject* igAttrPool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__10igAttrPoolFv);

void func_0010E2C0() {
    func_0010FC10();
}

void func_0010E2D0() {
    func_0010FBB0();
}

void igAttrDefaultManager::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAttrDefaultManager::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igAttrDefaultManager", 0x8, NULL, NULL, NULL, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__20igAttrDefaultManagerFv);
#endif

igMetaObject* igAttrDefaultManager::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igAttrListList::instantiateVtable() {
    igAttrListList* object = new (NULL) igAttrListList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igAttrListList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAttrListList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAttrList::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igAttrListList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__14igAttrListListFv);
#endif

igMetaObject* igAttrListList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void* igNonRefCountedAttrList::instantiateVtable() {
    igNonRefCountedAttrList* object = new (NULL) igNonRefCountedAttrList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igNonRefCountedAttrList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igNonRefCountedAttrList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igNonRefCountedObjectList::arkRegister,
                                     igNonRefCountedObjectList::getStaticMeta, getClassMeta,
                                     "igNonRefCountedAttrList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__23igNonRefCountedAttrListFv);
#endif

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
    igAttrList* object = new (NULL) igAttrList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igAttrList::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAttrList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0011F6F0, func_00103700, getClassMeta,
                                     "igAttrList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__10igAttrListFv);
#endif

igMetaObject* igAttrList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

void igAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, func_00107F30, getClassMeta,
                                     "igAttr", 0xC, NULL, NULL, arkRegisterFields, func_0010EBE0,
                                     NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__6igAttrFv);
#endif

igMetaObject* igAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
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
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__6igAttrFv);
#endif

void func_0010EBE0() {
    func_0010F290();
    func_0015E090(func_0010F340);
}

igAlphaStateAttr* igAlphaStateAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAlphaStateAttr*)func_0015D620(_Meta, pool);
}

void* igAlphaStateAttr::instantiateVtable() {
    igAlphaStateAttr* object = new (NULL) igAlphaStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igAlphaStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAlphaStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igAlphaStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__16igAlphaStateAttrFv);
#endif

igMetaObject* igAlphaStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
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
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__16igAlphaStateAttrFv);
#endif

igAlphaFunctionAttr* igAlphaFunctionAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAlphaFunctionAttr*)func_0015D620(_Meta, pool);
}

void* igAlphaFunctionAttr::instantiateVtable() {
    igAlphaFunctionAttr* object = new (NULL) igAlphaFunctionAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

void igAlphaFunctionAttr::registerClass() {
    func_0015E780(arkRegister);
}

#ifdef NON_MATCHING
igObjectRef igAlphaFunctionAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igAlphaFunctionAttr", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegister__19igAlphaFunctionAttrFv);
#endif

igMetaObject* igAlphaFunctionAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

#ifdef NON_MATCHING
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
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", arkRegisterFields__19igAlphaFunctionAttrFv);
#endif

void igAlphaFunctionAttr::vfunc58(igVisualContext* context) {
    vfunc360__19igPsx2VisualContextF21IG_GFX_ALPHA_FUNCTION(context, _func);
    vfunc368__19igPsx2VisualContextFf(context, _refValue);
}

void igAlphaFunctionAttr::vfunc60(igVisualContext* context) {
    setFunc(context->vfunc364());
    setRefValue(context->vfunc36C());
}

void igAlphaFunctionAttr::setRefValue(float refValue) {
    _refValue = refValue;
}

void igAlphaFunctionAttr::setFunc(IG_GFX_ALPHA_FUNCTION func) {
    _func = func;
}

void igAlphaStateAttr::vfunc58(igVisualContext* context) {
    func_001BD1D0(context, _enabled);
}

void igAlphaStateAttr::vfunc60(igVisualContext* context) {
    setEnabled(context->vfunc35C());
}

void igAlphaStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

void func_0010F290() {
}

void igAttr::vfunc5C(short unitID) {
    _cachedUnitID = unitID;
}

void igAttr::vfunc40() {
    igObject::vfunc40();
    _cachedUnitID = 0;
    _cachedAttrIndex = getMeta()->_id;
}

#ifdef NON_MATCHING
igMetaObject* igAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__6igAttrFv);
#endif

void igAttr::vfunc30(bool reset) {
    igObject::vfunc30(reset);
    _cachedAttrIndex = getMeta()->_id;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_0010F340);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_0010F3C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_0010F4F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_0010FAA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_0010FB20);

void func_0010FBB0() {
    D_0046F2B8 = NULL;
}

void func_0010FC10() {
}

/* igTDataList<igObject*>::vfunc44 (include/alchemy/igDataList.h): MWCC emits template members
   after the file's functions, the original has it here (end of an original file). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_0010FC20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_0010FC50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_0010FC60);

#ifdef NON_MATCHING
/* The context's blend-equation extension, looked up on the first read-back (0x46F2C0). */
static igBlendEquationExt* sBlendEquationExt;

void igBlendFunctionAttr::vfunc2C() {
    if (!func_0015D920(getMeta(), true)) {
        sBlendEquationExt = NULL;
    }
    igObject::vfunc2C();
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", vfunc2C__19igBlendFunctionAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igBlendFunctionAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__19igBlendFunctionAttrFv);
#endif

#ifdef NON_MATCHING
void igBlendFunctionAttr::vfunc58(igVisualContext* context) {
    func_001BD000(context, _src, _dst, _blendConstant, _blendStage);
    if (sBlendEquationExt) {
        sBlendEquationExt->_equation = _eq;
        sBlendEquationExt->vfunc70();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", vfunc58__19igBlendFunctionAttrFP15igVisualContext);
#endif

#ifdef NON_MATCHING
void igBlendFunctionAttr::vfunc60(igVisualContext* context) {
    setSrc(context->vfunc260());
    setDst(context->vfunc268());
    if (!sBlendEquationExt) {
        sBlendEquationExt = (igBlendEquationExt*)context->vfunc60("igBlendEquationExt");
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", vfunc60__19igBlendFunctionAttrFP15igVisualContext);
#endif

void igBlendFunctionAttr::setDst(IG_GFX_BLENDING_FUNCTION dst) {
    _dst = dst;
}

void igBlendFunctionAttr::setSrc(IG_GFX_BLENDING_FUNCTION src) {
    _src = src;
}

void igBlendFunctionAttr::blendStageInvariance(igBlendFunctionAttr* attr) {
    attr->_cachedUnitID = attr->_blendStage;
}

void igBlendFunctionAttr::vfunc5C(short unitID) {
    _blendStage = unitID;
    igAttr::vfunc5C(unitID);
}

void igBlendFunctionAttr::vfunc40() {
    igAttr::vfunc40();
    igAttr::vfunc5C(_blendStage);
}

void igBlendFunctionAttr::blendConstantFloatInvariance(igBlendFunctionAttr* attr) {
    attr->_blendConstant = 128.0f * attr->_blendConstantFloat;
}

bool igBlendFunctionAttr::vfunc74(igVisualContext* context) {
    return context->vfunc54(0x16);
}

void igBlendMatricesAttr::vfunc58(igVisualContext* context) {
    func_001C86D0(context, _currentMatrixCount, _matrixCache);
}

void igBlendMatricesAttr::vfunc60(igVisualContext* context) {
}

void igBlendMatrixPaletteAttr::vfunc58(igVisualContext* context) {
    func_001C86D0(context, _currentMatrixCount, _matrixCache);
}

void igBlendMatrixPaletteAttr::vfunc60(igVisualContext* context) {
}

void igBlendStateAttr::vfunc58(igVisualContext* context) {
    func_001BCEB0(context, _enabled);
}

void igBlendStateAttr::vfunc60(igVisualContext* context) {
    setEnabled(context->vfunc258());
}

void igBlendStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

void igClearAttr::vfunc58(igVisualContext* context) {
    func_001B3320(context, _depthF);
    vfunc2BC__19igPsx2VisualContextFUi(context, _colorPacked);
    func_001B3400(context, _stencil);
    if (_clearMode) {
        vfunc2B4__19igPsx2VisualContextFi(context, _clearMode);
    }
}

void igClearAttr::vfunc60(igVisualContext* context) {
    _stencil = context->vfunc2D4();
    float depth = context->vfunc2CC();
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
    func_001BD3C0(context, _enabled);
}

void igClippingStateAttr::vfunc60(igVisualContext* context) {
    setEnabled(context->vfunc374());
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
    func_001B5CF0(context, _colorPacked);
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
    vfunc378__19igPsx2VisualContextFbbbb(context, _red, _green, _blue, _alpha);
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
    setEnabled(context->vfunc38C());
    setMode(context->vfunc394());
}

void igCullFaceAttr::setMode(IG_GFX_CULL_FACE_MODE mode) {
    _mode = mode;
}

void igCullFaceAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

void igCullFaceAttr::vfunc58(igVisualContext* context) {
    func_001BD560(context, _enabled);
    func_001BD600(context, _mode);
}

void igDepthStateAttr::vfunc60(igVisualContext* context) {
    setEnabled(context->vfunc39C());
}

void igDepthStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

void igDepthStateAttr::vfunc58(igVisualContext* context) {
    func_001BD6B0(context, _enabled);
}

void igDepthWriteStateAttr::vfunc58(igVisualContext* context) {
    vfunc3A8__19igPsx2VisualContextFb(context, _enabled);
}

void igDepthWriteStateAttr::vfunc60(igVisualContext* context) {
    setEnabled(context->vfunc3AC());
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
    func_001BDCA0(context, _mode);
    func_001BDC30(context, _density);
    func_001BDD10(context, _color);
    func_001BDE00(context, _nearVal);
    func_001BDE70(context, _farVal);
}

void igFogAttr::vfunc60(igVisualContext* context) {
    _mode = context->vfunc3CC();
    _density = context->vfunc3C4();
    igVec4f color;
    context->vfunc3D4(color);
    _color = color;
    float farVal = context->vfunc3E4();
    _nearVal = context->vfunc3DC();
    _farVal = farVal;
}

void igFogStateAttr::vfunc58(igVisualContext* context) {
    func_001BDBB0(context, _enabled);
}

void igFogStateAttr::vfunc60(igVisualContext* context) {
    setEnabled(context->vfunc3BC());
}

void igFogStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_001108E0);

void igGeometryAttr::setIndexArray(igIndexArray* indexArray) {
    _indexArray = indexArray;
}

void igGeometryAttr::vfunc60(igVisualContext* context) {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00110A20);

void igGeometryAttr1_5::vfunc68() {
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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00110B10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00110C20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00110D90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00110EF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00111030);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00111640);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00111760);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00111910);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00111A40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00111B30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00111CC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00111ED0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00111FE0);

void igVertexArray2::vfunc58() {
}

void igGeometryMaskAttr::vfunc58(igVisualContext* context) {
    unsigned int mask = _mask;
    vfunc108__19igPsx2VisualContextFPCUi(context, &mask);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00112130);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00112170);

void igGeometrySetAttr::setVc(igVisualContext* vc) {
    _vc = vc;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00112360);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00112430);

void igGeometrySetAttr::vfunc2C() {
    vfunc68();
    igObject::vfunc2C();
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_001124B0);

void igGeometrySetAttr::vfunc60(igVisualContext* context) {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_001125A0);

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
        func_001B9650(context, _light->_lightId, _enabled);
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
    func_001B9320(context, _enabled);
}

void igLightingStateAttr::vfunc60(igVisualContext* context) {
    setEnabled(context->vfunc124());
}

void igLightingStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

void igMaterialAttr::setShininess(float shininess) {
    _shininess = shininess;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00112B40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00112C50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00112D60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00112E70);

void igMaterialAttr::vfunc58(igVisualContext* context) {
    func_001BA820(context, _ambient, _diffuse, _specular, _emission, _shininess);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00112FA0);

void igMaterialModeAttr::vfunc58(igVisualContext* context) {
    func_001BAC20(context, _mode);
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
    func_001BB5F0(context, 1, _m);
}

void func_00113150() {
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00113160);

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

void igPsx2VertexArray1_1::vfunc60(unsigned int arg) {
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
    func_001BCDF0(context, _enabled);
}

void igNormalizeNormalsStateAttr::vfunc60(igVisualContext* context) {
    _enabled = context->vfunc1BC();
}

float igParticleArray::vfunc8C() {
    return _particleLifeEnd;
}

void igPixelPipelineModeAttr::vfunc58(igVisualContext* context) {
    func_001BE190(context, _pipelineMode);
}

void igPixelPipelineModeAttr::vfunc60(igVisualContext* context) {
    _pipelineMode = context->vfunc240();
}

void igPointSpriteExt::vfunc7C(float arg) {
    _spriteSize = arg;
}

void igProjectionMatrixAttr::vfunc58(igVisualContext* context) {
    func_001BB5F0(context, 0, _m);
}

void igProjectionMatrixAttr::vfunc60(igVisualContext* context) {
    igMatrix44f m;
    context->vfunc334(0, m);
    setM(m);
}

void igProjectionMatrixAttr::setM(const igMatrix44f& m) {
    _m = m;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00113450);

void igRenderListAttr::vfunc58(igVisualContext* context) {
    if (_handle >= 0) {
        func_001B5880(context, _handle);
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

IG_GFX_SCISSOR_TYPE igPsx2VisualContext::vfunc2F0() {
    return _scissorType;
}

void igShadeModelAttr::vfunc58(igVisualContext* context) {
    func_001BD4E0(context, _mode);
}

void igShadeModelAttr::vfunc60(igVisualContext* context) {
    setMode(context->vfunc384());
}

void igShadeModelAttr::setMode(IG_GFX_SHADING_MODE mode) {
    _mode = mode;
}

void igPointSpriteExt::vfunc80(IG_GFX_SPRITE_SIZE_SPACE arg) {
    _spriteSizeSpace = arg;
}

void igStencilFunctionAttr::vfunc58(igVisualContext* context) {
    func_001BDA90(context, _stenFailOp, _stenPassZPassOp, _stenPassZFailOp);
    vfunc278__19igPsx2VisualContextFi(context, _refVal);
    func_001BD9D0(context, _func);
    vfunc290__19igPsx2VisualContextFUi(context, _readMask);
    vfunc298__19igPsx2VisualContextFUi(context, _writeMask);
}

void igStencilFunctionAttr::vfunc60(igVisualContext* context) {
    setRefVal(context->vfunc27C());
    setFunc(context->vfunc284());
}

void igStencilFunctionAttr::setFunc(IG_GFX_STENCIL_FUNCTION func) {
    _func = func;
}

void igStencilFunctionAttr::setRefVal(unsigned int refVal) {
    _refVal = refVal;
}

void igStencilStateAttr::vfunc58(igVisualContext* context) {
    func_001BD910(context, _enabled);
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

void igTexGenMatrixAttr::vfunc5C(short unitID) {
    _unitID = unitID;
    igAttr::vfunc5C(unitID);
}

void igTexGenMatrixAttr::vfunc40() {
    igAttr::vfunc40();
    igAttr::vfunc5C(_unitID);
}

void igTexGenMatrixAttr::vfunc58(igVisualContext* context) {
    func_001BC9C0(context, 0xE, m);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_001137D0);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00113890);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_001139C0);

void igTextureAttr::vfunc60(igVisualContext* context) {
}

void igTextureAttr::vfunc40() {
    if (!_imageCount) {
        _imageCount = 1;
    }
    igAttr::vfunc40();
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00113B50);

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

bool igTextureBindAttr::vfunc74(igVisualContext* context) {
    return context->vfunc54(0x16);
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
    func_001C39D0(context, _texture ? _texture->_texId : -1, _unitID);
}

void igTextureBindAttr::vfunc58(igVisualContext* context) {
    if (!_texture) {
        func_001C39D0(context, -1, _unitID);
    } else {
        _texture->vfunc58(context);
        if (_texture->_texId >= 0) {
            func_001C39D0(context, _texture->_texId, _unitID);
        }
    }
}

void igTextureBindAttr::unitIDInvariance(igTextureBindAttr* attr) {
    attr->_cachedUnitID = attr->_unitID;
}

void igTextureBindAttr::vfunc40() {
    igAttr::vfunc40();
    igAttr::vfunc5C(_unitID);
}

void igTextureBindAttr::vfunc5C(short unitID) {
    _unitID = unitID;
    igAttr::vfunc5C(unitID);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00114110);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_001141C0);

void igTextureCoordSourceAttr::vfunc58(igVisualContext* context) {
    func_001C51C0(context, _unitID, _mode, _texCoordIndex);
}

bool igTextureCoordSourceAttr::vfunc74(igVisualContext* context) {
    return context->vfunc54(0x16);
}

void igTextureCoordSourceAttr::unitIDInvariance(igTextureCoordSourceAttr* attr) {
    attr->_cachedUnitID = attr->_unitID;
}

void igTextureCoordSourceAttr::vfunc40() {
    igAttr::vfunc40();
    igAttr::vfunc5C(_unitID);
}

void igTextureCoordSourceAttr::vfunc5C(short unitID) {
    _unitID = unitID;
    igAttr::vfunc5C(unitID);
}

void igTextureCoordSourceAttr::vfunc60(igVisualContext* context) {
    IG_GFX_TEXTURE_COORD_SOURCE mode = _mode;
    int texCoordIndex;
    context->vfunc250(_unitID, &mode, &texCoordIndex);
    _mode = mode;
    _texCoordIndex = texCoordIndex;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00114300);

void igTextureCubeAttr::vfunc2C() {
    igTextureAttr::vfunc2C();
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00114410);

void igTextureFunctionAttr::unitIDInvariance(igTextureFunctionAttr* attr) {
    attr->_cachedUnitID = attr->_unitID;
}

void igTextureFunctionAttr::vfunc5C(short unitID) {
    _unitID = unitID;
    igAttr::vfunc5C(unitID);
}

void igTextureFunctionAttr::vfunc40() {
    igAttr::vfunc40();
    igAttr::vfunc5C(_unitID);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00114520);

void igTextureFunctionAttr::vfunc28() {
    igObject::vfunc28();
    _arg0 = IG_MULTITEXTURE_ARGUMENT_TEXTURE;
    _arg1 = IG_MULTITEXTURE_ARGUMENT_PREV_STAGE_OUTPUT;
    _type = IG_MULTITEXTURE_STAGE_COMBINE2;
    _functionType = IG_MULTITEXTURE_FUNCTION_TYPE_COLOR_AND_ALPHA;
}

#ifdef NON_MATCHING
/* The context's multitexture extension (0x46F320). */
static igMultiTextureExt* sMultiTextureExt;

void igTextureFunctionAttr::vfunc2C() {
    if (!func_0015D920(getMeta(), true)) {
        sMultiTextureExt = NULL;
    }
    igObject::vfunc2C();
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", vfunc2C__21igTextureFunctionAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igTextureFunctionAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__21igTextureFunctionAttrFv);
#endif

#ifdef NON_MATCHING
void igTextureFunctionAttr::vfunc60(igVisualContext* context) {
    _mode = context->vfunc248(_unitID);
    if (!sMultiTextureExt) {
        sMultiTextureExt = (igMultiTextureExt*)context->vfunc60("igMultiTextureExt");
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", vfunc60__21igTextureFunctionAttrFP15igVisualContext);
#endif

bool igTextureFunctionAttr::vfunc74(igVisualContext* context) {
    return context->vfunc54(0x16);
}

void igTextureFunctionAttr::setType(TEXTURE_STAGE_TYPE type) {
    _type = type;
    _call_state = 0;
}

#ifdef NON_MATCHING
void igTextureFunctionAttr::vfunc58(igVisualContext* context) {
    if (sMultiTextureExt) {
        TEXTURE_FUNCTION_TYPE functionType = _functionType;
        if (_call_state == 2) {
            func_001C4FB0(context, _unitID, _mode);
        } else {
            if (_unitID > 0) {
                sMultiTextureExt->vfunc74(_unitID, functionType, _mode);
            }
            sMultiTextureExt->vfunc70(_unitID, functionType, _type);
        }
    } else {
        func_001C4FB0(context, _unitID, _mode);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", vfunc58__21igTextureFunctionAttrFP15igVisualContext);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00114750);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_001148A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00114C80);

void igTextureMatrixAttr::vfunc58(igVisualContext* context) {
    func_001C4F20(context, _unitID, _isProjective);
    func_001BB5F0(context, _unitID + 2, _m);
}

void igTextureMatrixAttr::unitIDInvariance(igTextureMatrixAttr* attr) {
    attr->_cachedUnitID = attr->_unitID;
}

void igTextureMatrixAttr::vfunc40() {
    igAttr::vfunc40();
    igAttr::vfunc5C(_unitID);
}

void igTextureMatrixAttr::vfunc5C(short unitID) {
    _unitID = unitID;
    igAttr::vfunc5C(unitID);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00114E90);

void igTextureMatrixAttr::setM(const igMatrix44f& m) {
    _m = m;
}

bool igTextureMatrixAttr::vfunc74(igVisualContext* context) {
    return context->vfunc54(0x16);
}

void igTextureMatrixStateAttr::unitIDInvariance(igTextureMatrixStateAttr* attr) {
    attr->_cachedUnitID = attr->_unitID;
}

void igTextureMatrixStateAttr::vfunc58(igVisualContext* context) {
    func_001BCB20(context, _unitID, _enabled);
}

void igTextureMatrixStateAttr::vfunc40() {
    igAttr::vfunc40();
    igAttr::vfunc5C(_unitID);
}

void igTextureMatrixStateAttr::vfunc5C(short unitID) {
    _unitID = unitID;
    igAttr::vfunc5C(unitID);
}

void igTextureMatrixStateAttr::vfunc60(igVisualContext* context) {
    setEnabled(context->vfunc33C(_unitID));
}

void igTextureMatrixStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

bool igTextureMatrixStateAttr::vfunc74(igVisualContext* context) {
    return context->vfunc54(0x16);
}

void igTextureStateAttr::unitIDInvariance(igTextureStateAttr* attr) {
    attr->_cachedUnitID = attr->_unitID;
}

void igTextureStateAttr::vfunc58(igVisualContext* context) {
    func_001C2FD0(context, _unitID, _enabled);
}

void igTextureStateAttr::vfunc40() {
    igAttr::vfunc40();
    igAttr::vfunc5C(_unitID);
}

void igTextureStateAttr::vfunc5C(short unitID) {
    _unitID = unitID;
    igAttr::vfunc5C(unitID);
}

void igTextureStateAttr::vfunc60(igVisualContext* context) {
    setEnabled(context->vfunc1CC(_unitID));
}

void igTextureStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

bool igTextureStateAttr::vfunc74(igVisualContext* context) {
    return context->vfunc54(0x16);
}

void igTextureUnloadAttr::vfunc58(igVisualContext* context) {
    if (_texture && _texture->_texId != -1) {
        func_001C4250(context, _texture->_texId);
    }
}

void igTextureUnloadAttr::unitIDInvariance(igTextureUnloadAttr* attr) {
    attr->_cachedUnitID = attr->_unitID;
}

void igTextureUnloadAttr::vfunc40() {
    igAttr::vfunc40();
    igAttr::vfunc5C(_unitID);
}

void igTextureUnloadAttr::vfunc5C(short unitID) {
    _unitID = unitID;
    igAttr::vfunc5C(unitID);
}

void igTextureUnloadAttr::vfunc60(igVisualContext* context) {
}

bool igTextureUnloadAttr::vfunc74(igVisualContext* context) {
    return context->vfunc54(0x16);
}

void igTimeAttr::vfunc58(igVisualContext* context) {
    context->_renderingTime = _time;
}

void igTimeAttr::vfunc60(igVisualContext* context) {
    _time = context->_renderingTime;
}

void igVertexBlendMatrixAttr::vfunc58(igVisualContext* context) {
    func_001BB5F0(context, _blendMatID + 10, _m);
}

void igVertexBlendMatrixAttr::blendMatIDInvariance(igVertexBlendMatrixAttr* attr) {
    attr->_cachedUnitID = attr->_blendMatID;
}

void igVertexBlendMatrixAttr::vfunc5C(short unitID) {
    _blendMatID = unitID;
    igAttr::vfunc5C(unitID);
}

void igVertexBlendMatrixAttr::vfunc40() {
    igAttr::vfunc40();
    igAttr::vfunc5C(_blendMatID);
}

void igVertexBlendMatrixAttr::vfunc60(igVisualContext* context) {
    igMatrix44f m;
    context->vfunc334(_blendMatID + 10, m);
    setM(m);
}

void igVertexBlendMatrixAttr::setM(const igMatrix44f& m) {
    _m = m;
}

bool igVertexBlendMatrixAttr::vfunc74(igVisualContext* context) {
    return context->vfunc54(0xD);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00115310);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00115730);

void igVertexBlendMatrixListAttr::vfunc60(igVisualContext* context) {
}

void igVertexBlendMatrixListAttr::vfunc2C() {
    func_00160D80(this, _matrixCache);
    igObject::vfunc2C();
}

void igVertexBlendStateAttr::vfunc58(igVisualContext* context) {
    func_001BCE60(context, _enabled);
}

void igVertexBlendStateAttr::vfunc60(igVisualContext* context) {
    setEnabled(context->vfunc344());
}

void igVertexBlendStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

void igViewportAttr::vfunc58(igVisualContext* context) {
    func_001B2FF0(context, _x, _y, _w, _h, _nearZ, _farZ);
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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_001159D0);

void igAttr::vfunc60(igVisualContext* context) {
}

#ifdef NON_MATCHING
igMetaObject* igVisualContextAttrDefaultManager::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__33igVisualContextAttrDefaultManagerFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igViewportAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__14igViewportAttrFv);
#endif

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

bool igAttr::vfunc74(igVisualContext* context) {
    return true;
}

#ifdef NON_MATCHING
igMetaObject* igVertexBlendStateAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__22igVertexBlendStateAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igVertexBlendMatrixListAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__27igVertexBlendMatrixListAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igVertexBlendMatrixAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__23igVertexBlendMatrixAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igTimeAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__10igTimeAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igTextureUnloadAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__19igTextureUnloadAttrFv);
#endif

void igTextureUnloadAttr::setTexture(igTextureAttr* texture) {
    _texture = texture;
}

#ifdef NON_MATCHING
igMetaObject* igTextureStateAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__18igTextureStateAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igTextureMatrixStateAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__24igTextureMatrixStateAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igTextureMatrixAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__19igTextureMatrixAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igTextureInfo::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__13igTextureInfoFv);
#endif

igTextureFunctionAttr::TEXTURE_STAGE_TYPE igTextureFunctionAttr::vfunc7C() {
    return _type;
}

void igTextureFunctionAttr::vfunc80(TEXTURE_FUNCTION_TYPE arg) {
    _functionType = arg;
}

igTextureFunctionAttr::TEXTURE_FUNCTION_TYPE igTextureFunctionAttr::vfunc84() {
    return _functionType;
}

#ifdef NON_MATCHING
igMetaObject* igTextureCubeAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__17igTextureCubeAttrFv);
#endif

void igTextureAttr::vfunc78(IG_GFX_TEXTURE_FILTER arg) {
    _magFilter = arg;
}

void igTextureAttr::vfunc7C(IG_GFX_TEXTURE_FILTER arg) {
    _minFilter = arg;
}

void igTextureAttr::vfunc80(IG_GFX_TEXTURE_WRAP arg) {
    _wrapS = arg;
}

void igTextureAttr::vfunc84(IG_GFX_TEXTURE_WRAP arg) {
    _wrapT = arg;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00115D30);

#ifdef NON_MATCHING
igMetaObject* igTextureCoordSourceAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__24igTextureCoordSourceAttrFv);
#endif

void igTextureCoordSourceAttr::setMode(IG_GFX_TEXTURE_COORD_SOURCE mode) {
    _mode = mode;
}

void igTextureCoordSourceAttr::vfunc7C(int arg) {
    _texCoordIndex = arg;
}

#ifdef NON_MATCHING
igMetaObject* igTextureBindAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__17igTextureBindAttrFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00115DF0);

#ifdef NON_MATCHING
igMetaObject* igTextureAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__13igTextureAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igTexGenMatrixAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__18igTexGenMatrixAttrFv);
#endif

void igTexGenMatrixAttr::setM(const igMatrix44f& matrix) {
    m = matrix;
}

#ifdef NON_MATCHING
igMetaObject* igStencilStateAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__18igStencilStateAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igStencilFunctionAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__21igStencilFunctionAttrFv);
#endif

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

void igStencilFunctionAttr::vfunc8C(unsigned int arg) {
    _readMask = arg;
}

void igStencilFunctionAttr::vfunc90(unsigned int arg) {
    _writeMask = arg;
}

#ifdef NON_MATCHING
igMetaObject* igShadeModelAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__16igShadeModelAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igRenderListAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__16igRenderListAttrFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00115F40);

#ifdef NON_MATCHING
igMetaObject* igProjectionMatrixAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__22igProjectionMatrixAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igPixelPipelineModeAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__23igPixelPipelineModeAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igNormalizeNormalsStateAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__27igNormalizeNormalsStateAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igMultiPassStateAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__20igMultiPassStateAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igModelViewMatrixAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__21igModelViewMatrixAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igMatrixOptStateAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__20igMatrixOptStateAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igMaterialModeAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__18igMaterialModeAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igMaterialAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__14igMaterialAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igLightingStateAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__19igLightingStateAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igLightStateAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__16igLightStateAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igLightAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__11igLightAttrFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116070);

#ifdef NON_MATCHING
igMetaObject* igGeometrySetAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__17igGeometrySetAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igGeometryMaskAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__18igGeometryMaskAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igGeometryAttr1_5::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__17igGeometryAttr1_5Fv);
#endif

igRef<igPrimLengthArray> igGeometryAttr1_5::vfuncA4() {
    return _stripLengths;
}

unsigned int igGeometryAttr1_5::vfunc9C(unsigned int index) {
    return _stripLengths->vfunc64(index);
}

#ifdef NON_MATCHING
igMetaObject* igGeometryAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__14igGeometryAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igGenericAttrDefaultManager::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__27igGenericAttrDefaultManagerFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igFogStateAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__14igFogStateAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igFogAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__9igFogAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igDisplayListAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__17igDisplayListAttrFv);
#endif

void igDisplayListAttr::vfunc68() {
    _contents->_count = 0;
}

#ifdef NON_MATCHING
igMetaObject* igDepthWriteStateAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__21igDepthWriteStateAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igDepthStateAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__16igDepthStateAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igCullFaceAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__14igCullFaceAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igColorMaskAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__15igColorMaskAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igColorAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__11igColorAttrFv);
#endif

void igColorAttr::setColor(const igVec4f& color) {
    _color.x = color.x;
    _color.y = color.y;
    _color.z = color.z;
    _color.w = color.w;
    colorInvariance(this);
}

#ifdef NON_MATCHING
igMetaObject* igClippingStateAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__19igClippingStateAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igClearAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__11igClearAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igBlendStateAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__16igBlendStateAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igBlendMatrixPaletteAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__24igBlendMatrixPaletteAttrFv);
#endif

void igBlendMatrixPaletteAttr::vfunc40() {
    if (_capacity == 0) {
        _capacity = _currentMatrixCount;
    }
}

#ifdef NON_MATCHING
igMetaObject* igBlendMatricesAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__19igBlendMatricesAttrFv);
#endif

void igBlendMatricesAttr::vfunc40() {
    if (_matrixCacheCapacity == 0) {
        _matrixCacheCapacity = _currentMatrixCount;
    }
}

#ifdef NON_MATCHING
igMetaObject* igAttrPool::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__10igAttrPoolFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAttrDefaultManager::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__20igAttrDefaultManagerFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAlphaStateAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__16igAlphaStateAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAlphaFunctionAttr::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__19igAlphaFunctionAttrFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igAttrList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__10igAttrListFv);
#endif

void igObjectList::vfunc34() {
    vfunc44();
}

#ifdef NON_MATCHING
igMetaObject* igObjectList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__12igObjectListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igNonRefCountedAttrList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__23igNonRefCountedAttrListFv);
#endif

void igNonRefCountedObjectList::vfunc34() {
    vfunc44();
}

#ifdef NON_MATCHING
igMetaObject* igNonRefCountedObjectList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__25igNonRefCountedObjectListFv);
#endif

igMetaObject* igNonRefCountedObjectList::vfunc58() {
    return igObject::_Meta;
}

#ifdef NON_MATCHING
igMetaObject* igAttrListList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__14igAttrListListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igGeometryAttrList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__18igGeometryAttrListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igTextureList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__13igTextureListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igBlendMatrixPaletteAttrList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__28igBlendMatrixPaletteAttrListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igLightList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__11igLightListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igLightStateAttrList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__20igLightStateAttrListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igModelViewMatrixAttrList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__25igModelViewMatrixAttrListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igVec3fList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__11igVec3fListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igDataList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__10igDataListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igImageMipMapList::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__17igImageMipMapListFv);
#endif

#ifdef NON_MATCHING
igMetaObject* igNamedObject::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__13igNamedObjectFv);
#endif

igMetaObject* igObjectList::vfunc58() {
    return igObject::_Meta;
}

#ifdef NON_MATCHING
igMetaObject* igVisualAttribute::getMeta() {
    return _Meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getMeta__17igVisualAttributeFv);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116460);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116470);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116480);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116490);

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116880);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_001168F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116960);
