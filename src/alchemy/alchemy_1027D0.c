/* Visual attributes (handbook 2.5): the render states of Alchemy's scene graph. Each state is an
   igAttr object (alpha test, blending, culling, depth, fog, lights, material, matrices, textures,
   viewport, geometry and so on) whose slot 0x58 applies it to a visual context and slot 0x60
   reads the context's current state back into it. The file also holds the attribute lists, the
   shared attribute pool that keeps one copy of each equal attribute, the default managers that
   make an attribute class's default (from the visual context or plain), igTextureInfo (texture
   names for the IGB writer) and the typed-list and igRef template instances these classes use. */
#include "common.h"
#include <math.h>
/* tools/alchemy_twins.py: begin */
#include "alchemy/igArkCore.h"
/* the igTObjectList instances in the original's order (they are emitted in reverse:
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
#include "alchemy/igCapabilityManager.h" /* hand */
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
/* Returns igObjectList's meta object as it is. */
extern "C" igMetaObject* ig_object_list_get_static_meta();
extern "C" void func_00105090();
extern "C" void func_00105D40();
/* Returns igObject's meta object as it is. */
extern "C" igMetaObject* ig_object_get_static_meta();
extern "C" void func_00108430();
extern "C" void func_0010E2C0();
extern "C" void func_0010EBE0();
extern "C" igObjectRef ig_object_list_ark_register();
extern "C" igObjectRef func_0015F280();
extern "C" void ig_visual_context_register_class();
/* tools/alchemy_twins.py: end */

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
extern "C" igMetaField* ig_float_meta_field_instantiate_from_pool(igMemoryPool* pool); /* makes an igFloatMetaField */
extern "C" igMetaField* func_00117A90(igMemoryPool* pool); /* makes an igUnsignedIntMetaField */
extern "C" igMetaField* func_0011EDB0(igMemoryPool* pool); /* makes an igObjectRefMetaField */
extern "C" igMetaField* func_00121250(igMemoryPool* pool); /* makes an igMemoryRefMetaField */
/* igMatrix44fMetaField's prototype field, set by its registerClass (as alchemy_238790). */
extern "C" igMetaField* D_00472648;
/* Default values of meta-fields (bool, enum, long, unsigned int). */
extern "C" void ig_bool_meta_field_set_default_value(igMetaField* field, bool value);
extern "C" void ig_enum_meta_field_set_default_value(igMetaField* field, int* value);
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
extern "C" unsigned int ig_vec4f_pack_color(const igVec4f* color, int arg);

#include "alchemy/igPsx2VertexArray1_1.h"
#include "alchemy/igParticleArray.h"
#include "alchemy/igPointSpriteExt.h"
#include "alchemy/igIndexArray.h"
#include "alchemy/igVertexArray2.h"
#include "alchemy/igPrimLengthArray.h"
#include "alchemy/igModelViewMatrixAttr.h"
#include "alchemy/igAttrPool.h"
extern "C" void func_00114520();
/* Reads the registry flag "enableIgTextureAttrFastApply" (default false) and hands it to
   0x114110. */
extern "C" void func_001141C0();
extern "C" void func_00113150();
extern "C" void func_001131F0();
extern "C" void func_0010FC10();
extern "C" void func_0010FBB0();
extern "C" void func_0010F290();
/* Gives a non-abstract class derived from igAttr the next attribute index (the counter at
   D_0046E804) in its meta `_id`; other classes are left alone. */
extern "C" void func_0010F340(igMetaObject* meta);
extern "C" void func_0010EBE0();
extern "C" void func_00108430();
extern "C" void func_00108440();
extern "C" void func_0010E2C0();
extern "C" void func_0010E2D0();
extern igRef<igAttrPool> D_0046F2B8;
extern igRef<igModelViewMatrixAttr> D_0046F308;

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
#include "alchemy/igMemoryPool.h"
#include <stdio.h>
#include "alchemy/placement.h"
extern "C" bool func_00145B40(igIGBFile* file, igObject* owner, const char* name, igObject* object);
extern "C" igMetaField* ig_meta_object_find_meta_field(igMetaObject* meta, const char* name);
extern "C" igObject* func_00162050(igDataList* list, igMetaField* field, igObject* value); /* the list's first object whose field holds value */
extern "C" igMetaField* D_0046F328; /* igTextureAttr's "_image" field, looked up once */
extern "C" const char D_00425880[]; /* "_image" */
extern "C" char D_003ED758[]; /* "__T_IMG " */
extern "C" const char D_00426358[]; /* "%s%s" */
extern "C" igMemoryPool* func_00160E30(igObject* object);
/* Returns the shared attribute pool (D_0046F2B8), creating it in the 0x1523F0 memory pool on
   first use. */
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

/* igPsx2VisualContext's implementations (alchemy_1911B0), which the attributes' apply
   slots (0x58) call directly; as `extern "C"` calls on the context. The ones
   with a body in C are declared in igPsx2VisualContext.h. */
extern "C" {
/* Kept by mangled name. As a member call the enum argument is loaded after the
   context moves to a0 (lw a1,12(s1)); the target loads it first (lw a1,12(a0)). */
void setAlphaFunc__19igPsx2VisualContextF21IG_GFX_ALPHA_FUNCTION(igVisualContext* context, unsigned int func);
}

/* The file's module-init flag (0x46E800). */
static bool sModuleInitialised;

extern "C" void ig_int_meta_field_set_default_value(igMetaField* field, int value);
extern "C" void func_0015E080(void (*function)());
/* Builds a matrix from four rows and returns it by value (the default of the matrix meta fields
   in the arkRegisterFields functions). */
extern "C" igMatrix44f func_00103A30(const igVec4f& row0, const igVec4f& row1, const igVec4f& row2, const igVec4f& row3);
extern "C" igMetaEnum* func_00134EA0();
extern "C" igMetaEnum* func_001916F0();
extern "C" igMetaEnum* func_00191690();
extern "C" void func_001D7E90(igMetaField* field, const igVec4f* value);
extern "C" igMetaEnum* func_00191870();
extern "C" igMetaEnum* func_00191330();
extern "C" void ig_float_meta_field_set_default_value(igMetaField* field, float value);
extern igMetaField* D_0046F3C8;
extern "C" igMetaEnum* func_001914B0();

extern "C" igMetaField* func_0011D500(igMemoryPool* pool);
extern "C" igMetaField* func_00116CD0(igMemoryPool* pool);
extern "C" igMetaEnum* func_00195660();
extern "C" igMetaEnum* func_001956C0();
extern "C" void func_0016DD70(igMetaField* field, unsigned char value);
extern "C" igMetaEnum* func_00195720();
extern "C" igMetaEnum* func_001050A0();
extern "C" igMetaEnum* ig_meta_enum_create(const char* name, const char** names, int* values,
                                     int count);
extern "C" igMetaEnum* func_001915D0();
extern "C" igMetaEnum* func_00191630();
extern "C" igMetaEnum* func_001912D0();
extern "C" igMetaEnum* func_00191270();
extern "C" igMetaEnum* func_00191810();
extern "C" void func_001D7C70(igMetaField* field, const igVec3f* value);
extern "C" igMetaEnum* func_00109CE0();
extern "C" void func_0013C700(igMetaField* field, double value);




/* The file's module init, which every arkRegister in the file runs first. Only the flag that
   makes it run once is left. */
extern "C" void func_001027D0() {
    if (!sModuleInitialised) {
        sModuleInitialised = true;
    }
}

/* Registers igVisualContextAttrDefaultManager when needed and returns a new instance made in the
   given memory pool. */
igVisualContextAttrDefaultManager* igVisualContextAttrDefaultManager::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVisualContextAttrDefaultManager*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igVisualContextAttrDefaultManager (no pool), reads its vtable pointer at the
   core's vtable-pointer offset, deletes the object and returns the vtable. */
void* igVisualContextAttrDefaultManager::instantiateVtable() {
    igVisualContextAttrDefaultManager* object = new (0) igVisualContextAttrDefaultManager;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igVisualContextAttrDefaultManager by handing its arkRegister to the meta system
   (0x15E780). */
void igVisualContextAttrDefaultManager::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igVisualContextAttrDefaultManager's meta
   object (base igAttrDefaultManager, instance size 0xC). */
igObjectRef igVisualContextAttrDefaultManager::arkRegister() {
    static igRegisterClassFunction dependencies[] = {ig_visual_context_register_class, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igAttrDefaultManager::arkRegister,
                                     igAttrDefaultManager::getStaticMeta, getClassMeta,
                                     "igVisualContextAttrDefaultManager", 0xC, instantiateVtable,
                                     NULL, arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igVisualContextAttrDefaultManager's meta object, registering the class first when it is
   not registered yet. */
igMetaObject* igVisualContextAttrDefaultManager::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igAttrDefaultManager's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igAttrDefaultManager::getStaticMeta() {
    return _Meta;
}

igMetaField* igVisualContextAttrDefaultManager_k_visualContext;

/* Adds igVisualContextAttrDefaultManager's own meta-fields after the inherited ones:
   `_visualContext` (object references of igVisualContext). */
void igVisualContextAttrDefaultManager::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_visualContext"};
    static igMetaField** slots[] = {&igVisualContextAttrDefaultManager_k_visualContext};
    static int offsets[] = {0x8};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 1);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igVisualContext::_Meta) {
        igVisualContext::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVisualContext::_Meta;
    field->_persistent = false;
    field->_deepCopyMethod = 1;
    field->_shallowCopyMethod = 1;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igVisualAttribute by handing its arkRegister to the meta system (0x15E780). */
void igVisualAttribute::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igVisualAttribute's meta object (base
   igAttr, instance size 0xC, abstract). */
igObjectRef igVisualAttribute::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(true, &_Meta, igAttr::arkRegister, igAttr::getStaticMeta,
                                     getClassMeta, "igVisualAttribute", 0xC, NULL, NULL, NULL,
                                     NULL, NULL);
    return list;
}

/* Returns igVisualAttribute's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igVisualAttribute::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igAttr's meta object as it is, without registering (for subclasses' arkRegister). */
igMetaObject* igAttr::getStaticMeta() {
    return _Meta;
}

/* Builds a throwaway igViewportAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igViewportAttr::instantiateVtable() {
    igViewportAttr* object = new (0) igViewportAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igViewportAttr by handing its arkRegister to the meta system (0x15E780). */
void igViewportAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igViewportAttr's meta object (base
   igVisualAttribute, instance size 0x28; depends on igScissorExt). */
igObjectRef igViewportAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igScissorExt::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igViewportAttr", 0x28, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igViewportAttr's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igViewportAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igVisualAttribute's meta object as it is, without registering (for subclasses'
   arkRegister). */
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

/* Adds igViewportAttr's own meta-fields after the inherited ones: `_x`, `_y`, `_w`, `_h`,
   `_scissorExt`, `_nearZ`, `_farZ` (object references of igScissorExt). */
void igViewportAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0, func_001252B0, func_001252B0, func_001252B0, func_0011EDB0, ig_float_meta_field_instantiate_from_pool, ig_float_meta_field_instantiate_from_pool};
    static const char* names[] = {"_x", "_y", "_w", "_h", "_scissorExt", "_nearZ", "_farZ"};
    static igMetaField** slots[] = {&igViewportAttr_k_x, &igViewportAttr_k_y, &igViewportAttr_k_w, &igViewportAttr_k_h, &igViewportAttr_k_scissorExt, &igViewportAttr_k_nearZ, &igViewportAttr_k_farZ};
    static int offsets[] = {0xC, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 7);
    ig_int_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 2), 639);
    ig_int_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 3), 447);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 4);
    if (!igScissorExt::_Meta) {
        igScissorExt::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igScissorExt::_Meta;
    field->_persistent = false;
    field->_deepCopyMethod = 1;
    field->_shallowCopyMethod = 1;
    field->_isAlikeShallowMethod = 3;
    ig_float_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 6), 1.0f);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Deleting destructor of a counted string (igStringRef): drops one count in the string's header
   and hands the string back to its pool block (0x16BEE0) at zero, then frees the holder when the
   flags ask for it. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", __dt__11igStringRefFv);

/* Deleting destructor of the template instance igRef<igUnsignedIntList>: drops the held reference
   (the object is released when its count reaches zero) and frees the holder itself when the flags
   ask for it. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_001030C0);

/* Builds a throwaway igVertexBlendStateAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igVertexBlendStateAttr::instantiateVtable() {
    igVertexBlendStateAttr* object = new (0) igVertexBlendStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igVertexBlendStateAttr by handing its arkRegister to the meta system (0x15E780). */
void igVertexBlendStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igVertexBlendStateAttr's meta object
   (base igVisualAttribute, instance size 0x10). */
igObjectRef igVertexBlendStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igVertexBlendStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igVertexBlendStateAttr's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igVertexBlendStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igVertexBlendStateAttr_k_enabled;

/* Adds igVertexBlendStateAttr's own meta-fields after the inherited ones: `_enabled`. */
void igVertexBlendStateAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10};
    static const char* names[] = {"_enabled"};
    static igMetaField** slots[] = {&igVertexBlendStateAttr_k_enabled};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igVertexBlendMatrixListAttr when needed and returns a new instance made in the given
   memory pool. */
igVertexBlendMatrixListAttr* igVertexBlendMatrixListAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVertexBlendMatrixListAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igVertexBlendMatrixListAttr (no pool), reads its vtable pointer at the
   core's vtable-pointer offset, deletes the object and returns the vtable. */
void* igVertexBlendMatrixListAttr::instantiateVtable() {
    igVertexBlendMatrixListAttr* object = new (0) igVertexBlendMatrixListAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igVertexBlendMatrixListAttr by handing its arkRegister to the meta system (0x15E780). */
void igVertexBlendMatrixListAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igVertexBlendMatrixListAttr's meta object
   (base igVisualAttribute, instance size 0x9C; depends on igMatrixObjectList). */
igObjectRef igVertexBlendMatrixListAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMatrixObjectList::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igVertexBlendMatrixListAttr", 0x9C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igVertexBlendMatrixListAttr's meta object, registering the class first when it is not
   registered yet. */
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

/* Adds igVertexBlendMatrixListAttr's own meta-fields after the inherited ones: `_matrixList`,
   `_skeletonTransform`, `_skeletonInverseTransform`, `_matrixCache`,
   `_isSkeletonTransformIdentity`, `_isSkeletonTransformSet`, `_currentMatrixCount` (object
   references of igMatrixObjectList). */
void igVertexBlendMatrixListAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, (igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool, (igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool, func_0011D500, func_0012FF10, func_0012FF10, func_001252B0};
    static const char* names[] = {"_matrixList", "_skeletonTransform", "_skeletonInverseTransform", "_matrixCache", "_isSkeletonTransformIdentity", "_isSkeletonTransformSet", "_currentMatrixCount"};
    static igMetaField** slots[] = {&igVertexBlendMatrixListAttr_k_matrixList, &igVertexBlendMatrixListAttr_k_skeletonTransform, &igVertexBlendMatrixListAttr_k_skeletonInverseTransform, &igVertexBlendMatrixListAttr_k_matrixCache, &igVertexBlendMatrixListAttr_k_isSkeletonTransformIdentity, &igVertexBlendMatrixListAttr_k_isSkeletonTransformSet, &igVertexBlendMatrixListAttr_k_currentMatrixCount};
    static int offsets[] = {0x18, 0x1C, 0x5C, 0x10, 0xC, 0xD, 0x14};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 7);
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igMatrixObjectList::_Meta) {
        igMatrixObjectList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igMatrixObjectList::_Meta;
    field->_construct = true;
    }
    {
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first + 3);
    baseField->_persistent = false;
    baseField->_isAlikeShallowMethod = 3;
    }
    {
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first + 4);
    baseField->_persistent = false;
    }
    {
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first + 5);
    baseField->_persistent = false;
    }
    {
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first + 6);
    ig_int_meta_field_set_default_value(baseField, -1);
    baseField->_persistent = false;
    }
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Returns igObjectList's meta object as it is. */
extern "C" igMetaObject* ig_object_list_get_static_meta() {
    return igObjectList::_Meta;
}

/* Registers igVertexBlendMatrixAttr when needed and returns a new instance made in the given
   memory pool. */
igVertexBlendMatrixAttr* igVertexBlendMatrixAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igVertexBlendMatrixAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igVertexBlendMatrixAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igVertexBlendMatrixAttr::instantiateVtable() {
    igVertexBlendMatrixAttr* object = new (0) igVertexBlendMatrixAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igVertexBlendMatrixAttr by handing its arkRegister to the meta system (0x15E780). */
void igVertexBlendMatrixAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igVertexBlendMatrixAttr's meta object
   (base igVisualAttribute, instance size 0x50). */
igObjectRef igVertexBlendMatrixAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igVertexBlendMatrixAttr", 0x50, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igVertexBlendMatrixAttr's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igVertexBlendMatrixAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igVertexBlendMatrixAttr_k_m;
igMetaField* igVertexBlendMatrixAttr_k_blendMatID;

/* Adds igVertexBlendMatrixAttr's own meta-fields after the inherited ones: `_m`, `_blendMatID`. */
void igVertexBlendMatrixAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool, func_00116CD0};
    static const char* names[] = {"_m", "_blendMatID"};
    static igMetaField** slots[] = {&igVertexBlendMatrixAttr_k_m, &igVertexBlendMatrixAttr_k_blendMatID};
    static int offsets[] = {0xC, 0x4C};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igMetaField* baseField;

    ig_meta_object_append_meta_fields(meta, factories, 2);
    baseField = ig_meta_object_get_meta_field(meta, first);
    {
    {
    func_001D5D70(baseField, func_00103A30(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f), igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    }
    baseField = ig_meta_object_get_meta_field(meta, first + 1);
    baseField->_invarianceFunction = (void*)blendMatIDInvariance;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Builds a matrix from four rows and returns it by value (the default of the matrix meta fields
   in the arkRegisterFields functions). */
extern "C" igMatrix44f func_00103A30(const igVec4f& row0, const igVec4f& row1, const igVec4f& row2, const igVec4f& row3) {
    return igMatrix44f(row0, row1, row2, row3);
}

/* Registers igTimeAttr when needed and returns a new instance made in the given memory pool. */
igTimeAttr* igTimeAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTimeAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igTimeAttr (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igTimeAttr::instantiateVtable() {
    igTimeAttr* object = new (0) igTimeAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igTimeAttr by handing its arkRegister to the meta system (0x15E780). */
void igTimeAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igTimeAttr's meta object (base
   igVisualAttribute, instance size 0x18). */
igObjectRef igTimeAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta, "igTimeAttr",
                                     0x18, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igTimeAttr's meta object, registering the class first when it is not registered yet. */
igMetaObject* igTimeAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igTimeAttr_k_time;

/* Adds igTimeAttr's own meta-fields after the inherited ones: `_time`. */
void igTimeAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)igLongMetaField::instantiateFromPool};
    static const char* names[] = {"_time"};
    static igMetaField** slots[] = {&igTimeAttr_k_time};
    static int offsets[] = {0x10};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 1);
    func_0014DDE0(ig_meta_object_get_meta_field(meta, first), 0);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Builds a throwaway igTextureUnloadAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igTextureUnloadAttr::instantiateVtable() {
    igTextureUnloadAttr* object = new (0) igTextureUnloadAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igTextureUnloadAttr by handing its arkRegister to the meta system (0x15E780). */
void igTextureUnloadAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igTextureUnloadAttr's meta object (base
   igVisualAttribute, instance size 0x14; depends on igTextureAttr). */
igObjectRef igTextureUnloadAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igTextureAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igTextureUnloadAttr", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igTextureUnloadAttr's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igTextureUnloadAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igTextureUnloadAttr_k_texture;
igMetaField* igTextureUnloadAttr_k_unitID;

/* Adds igTextureUnloadAttr's own meta-fields after the inherited ones: `_texture`, `_unitID`
   (object references of igTextureAttr). */
void igTextureUnloadAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_001252B0};
    static const char* names[] = {"_texture", "_unitID"};
    static igMetaField** slots[] = {&igTextureUnloadAttr_k_texture, &igTextureUnloadAttr_k_unitID};
    static int offsets[] = {0xC, 0x10};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;
    igMetaField* baseField;

    ig_meta_object_append_meta_fields(meta, factories, 2);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igTextureAttr::_Meta) {
        igTextureAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igTextureAttr::_Meta;
    field->_refCounted = false;
    baseField = ig_meta_object_get_meta_field(meta, first + 1);
    baseField->_invarianceFunction = (void*)unitIDInvariance;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igTextureStateAttr when needed and returns a new instance made in the given memory
   pool. */
igTextureStateAttr* igTextureStateAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTextureStateAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igTextureStateAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igTextureStateAttr::instantiateVtable() {
    igTextureStateAttr* object = new (0) igTextureStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igTextureStateAttr by handing its arkRegister to the meta system (0x15E780). */
void igTextureStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igTextureStateAttr's meta object (base
   igVisualAttribute, instance size 0x14). */
igObjectRef igTextureStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igTextureStateAttr", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igTextureStateAttr's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igTextureStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igTextureStateAttr_k_enabled;
igMetaField* igTextureStateAttr_k_unitID;

/* Adds igTextureStateAttr's own meta-fields after the inherited ones: `_enabled`, `_unitID`. */
void igTextureStateAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10, func_001252B0};
    static const char* names[] = {"_enabled", "_unitID"};
    static igMetaField** slots[] = {&igTextureStateAttr_k_enabled, &igTextureStateAttr_k_unitID};
    static int offsets[] = {0xC, 0x10};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 2);
    field = ig_meta_object_get_meta_field(meta, first + 1);
    field->_invarianceFunction = (void*)unitIDInvariance;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igTextureMatrixStateAttr when needed and returns a new instance made in the given
   memory pool. */
igTextureMatrixStateAttr* igTextureMatrixStateAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTextureMatrixStateAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igTextureMatrixStateAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igTextureMatrixStateAttr::instantiateVtable() {
    igTextureMatrixStateAttr* object = new (0) igTextureMatrixStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igTextureMatrixStateAttr by handing its arkRegister to the meta system (0x15E780). */
void igTextureMatrixStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igTextureMatrixStateAttr's meta object
   (base igVisualAttribute, instance size 0x14). */
igObjectRef igTextureMatrixStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igTextureMatrixStateAttr", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igTextureMatrixStateAttr's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igTextureMatrixStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igTextureMatrixStateAttr_k_enabled;
igMetaField* igTextureMatrixStateAttr_k_unitID;

/* Adds igTextureMatrixStateAttr's own meta-fields after the inherited ones: `_enabled`,
   `_unitID`. */
void igTextureMatrixStateAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10, func_001252B0};
    static const char* names[] = {"_enabled", "_unitID"};
    static igMetaField** slots[] = {&igTextureMatrixStateAttr_k_enabled, &igTextureMatrixStateAttr_k_unitID};
    static int offsets[] = {0xC, 0x10};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 2);
    field = ig_meta_object_get_meta_field(meta, first + 1);
    field->_invarianceFunction = (void*)unitIDInvariance;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igTextureMatrixAttr when needed and returns a new instance made in the given memory
   pool. */
igTextureMatrixAttr* igTextureMatrixAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTextureMatrixAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igTextureMatrixAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igTextureMatrixAttr::instantiateVtable() {
    igTextureMatrixAttr* object = new (0) igTextureMatrixAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igTextureMatrixAttr by handing its arkRegister to the meta system (0x15E780). */
void igTextureMatrixAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igTextureMatrixAttr's meta object (base
   igVisualAttribute, instance size 0x54). */
igObjectRef igTextureMatrixAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igTextureMatrixAttr", 0x54, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igTextureMatrixAttr's meta object, registering the class first when it is not
   registered yet. */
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

/* Adds igTextureMatrixAttr's own meta-fields after the inherited ones: `_m`, `_unitID`,
   `_outputElementCount`, `_isProjective`. */
void igTextureMatrixAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool, func_001252B0, func_0011B460, func_0012FF10};
    static const char* names[] = {"_m", "_unitID", "_outputElementCount", "_isProjective"};
    static igMetaField** slots[] = {&igTextureMatrixAttr_k_m, &igTextureMatrixAttr_k_unitID, &igTextureMatrixAttr_k_outputElementCount, &igTextureMatrixAttr_k_isProjective};
    static int offsets[] = {0xC, 0x4C, 0x50, 0x52};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igMetaField* baseField;

    ig_meta_object_append_meta_fields(meta, factories, 4);
    baseField = ig_meta_object_get_meta_field(meta, first);
    {
    {
    func_001D5D70(baseField, func_00103A30(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f), igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    }
    baseField = ig_meta_object_get_meta_field(meta, first + 1);
    baseField->_invarianceFunction = (void*)unitIDInvariance;
    baseField = ig_meta_object_get_meta_field(meta, first + 2);
    func_00169EA0(baseField, -1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Builds a throwaway igTextureInfo (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igTextureInfo::instantiateVtable() {
    igTextureInfo* object = new (0) igTextureInfo;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igTextureInfo by handing its arkRegister to the meta system (0x15E780). */
void igTextureInfo::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igTextureInfo's meta object (base igInfo,
   instance size 0x18; depends on igTextureList). */
igObjectRef igTextureInfo::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igTextureList::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igInfo::arkRegister, igInfo::getStaticMeta,
                                     getClassMeta, "igTextureInfo", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igTextureInfo's meta object, registering the class first when it is not registered yet. */
igMetaObject* igTextureInfo::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igInfo's meta object as it is, without registering (for subclasses' arkRegister). */
igMetaObject* igInfo::getStaticMeta() {
    return _Meta;
}

igMetaField* igTextureInfo_k_textureList;

/* Adds igTextureInfo's own meta-fields after the inherited ones: `_textureList` (object
   references of igTextureList). */
void igTextureInfo::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_textureList"};
    static igMetaField** slots[] = {&igTextureInfo_k_textureList};
    static int offsets[] = {0x14};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 1);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igTextureList::_Meta) {
        igTextureList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igTextureList::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igTextureFunctionAttr when needed and returns a new instance made in the given memory
   pool. */
igTextureFunctionAttr* igTextureFunctionAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTextureFunctionAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igTextureFunctionAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igTextureFunctionAttr::instantiateVtable() {
    igTextureFunctionAttr* object = new (0) igTextureFunctionAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igTextureFunctionAttr by handing its arkRegister to the meta system (0x15E780). */
void igTextureFunctionAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igTextureFunctionAttr's meta object (base
   igVisualAttribute, instance size 0x28). */
igObjectRef igTextureFunctionAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igTextureFunctionAttr", 0x28, instantiateVtable, NULL,
                                     arkRegisterFields, func_00105090, NULL);
    return list;
}

/* Returns igTextureFunctionAttr's meta object, registering the class first when it is not
   registered yet. */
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

/* Adds igTextureFunctionAttr's own meta-fields after the inherited ones: `_mode`, `_unitID`,
   `_arg0`, `_arg1`, `_type`, `_call_state`, `_functionType`. */
void igTextureFunctionAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00128E30, func_001252B0, func_00128E30, func_00128E30, func_00128E30, (igMetaFieldFactory)igUnsignedCharMetaField::instantiateFromPool, func_00128E30};
    static const char* names[] = {"_mode", "_unitID", "_arg0", "_arg1", "_type", "_call_state", "_functionType"};
    static igMetaField** slots[] = {&igTextureFunctionAttr_k_mode, &igTextureFunctionAttr_k_unitID, &igTextureFunctionAttr_k_arg0, &igTextureFunctionAttr_k_arg1, &igTextureFunctionAttr_k_type, &igTextureFunctionAttr_k_call_state, &igTextureFunctionAttr_k_functionType};
    static int offsets[] = {0xC, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 7);
    {
    igEnumMetaField* enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first);
    static int defaultValue1 = 1;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue1);
    enumField->_getMetaEnumFunction = func_00134EA0;
    }
    {
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first + 1);
    baseField->_invarianceFunction = (void*)unitIDInvariance;
    }
    {
    igEnumMetaField* enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 2);
    enumField->_getMetaEnumFunction = func_00195660;
    }
    {
    igEnumMetaField* enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 3);
    enumField->_getMetaEnumFunction = func_00195660;
    }
    {
    igEnumMetaField* enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 4);
    enumField->_getMetaEnumFunction = func_001956C0;
    }
    {
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first + 5);
    func_0016DD70(baseField, 2);
    }
    {
    igEnumMetaField* enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 6);
    static int defaultValue2 = 0;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue2);
    enumField->_getMetaEnumFunction = func_00195720;
    }
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* igTextureFunctionAttr's arkRegister hook: runs 0x114520, which gives the `_mode` field its
   enum. */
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
        sApplyTypeMetaEnum = ig_meta_enum_create("ApplyType", names, values, 3);
    }
    return sApplyTypeMetaEnum;
}

/* Builds a throwaway igTextureCubeAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igTextureCubeAttr::instantiateVtable() {
    igTextureCubeAttr* object = new (0) igTextureCubeAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igTextureCubeAttr by handing its arkRegister to the meta system (0x15E780). */
void igTextureCubeAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igTextureCubeAttr's meta object (base
   igTextureAttr, instance size 0x68; depends on igImage). */
igObjectRef igTextureCubeAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igImage::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igTextureAttr::arkRegister,
                                     igTextureAttr::getStaticMeta, getClassMeta,
                                     "igTextureCubeAttr", 0x68, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igTextureCubeAttr's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igTextureCubeAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igTextureAttr's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igTextureAttr::getStaticMeta() {
    return _Meta;
}

igMetaField* igTextureCubeAttr_k_cubeImage;
igMetaField* igTextureCubeAttr_k_applyType;
igMetaField* igTextureCubeAttr_k_unused;

/* Adds igTextureCubeAttr's own meta-fields after the inherited ones: `_cubeImage`, `_applyType`,
   `_unused` (object references of igImage). */
void igTextureCubeAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)igObjectRefArrayMetaField::instantiateFromPool, func_00128E30, func_001252B0};
    static const char* names[] = {"_cubeImage", "_applyType", "_unused"};
    static igMetaField** slots[] = {&igTextureCubeAttr_k_cubeImage, &igTextureCubeAttr_k_applyType, &igTextureCubeAttr_k_unused};
    static int offsets[] = {0x48, 0x60, 0x64};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefArrayMetaField* objArrayField;
    igEnumMetaField* enumField;

    ig_meta_object_append_meta_fields(meta, factories, 3);
    objArrayField = (igObjectRefArrayMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igImage::_Meta) {
        igImage::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    objArrayField->_metaObject = igImage::_Meta;
    objArrayField->_num = 6;
    enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 1);
    static int defaultValue1 = 0;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue1);
    enumField->_getMetaEnumFunction = func_001050A0;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igTextureCoordSourceAttr when needed and returns a new instance made in the given
   memory pool. */
igTextureCoordSourceAttr* igTextureCoordSourceAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTextureCoordSourceAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igTextureCoordSourceAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igTextureCoordSourceAttr::instantiateVtable() {
    igTextureCoordSourceAttr* object = new (0) igTextureCoordSourceAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igTextureCoordSourceAttr by handing its arkRegister to the meta system (0x15E780). */
void igTextureCoordSourceAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igTextureCoordSourceAttr's meta object
   (base igVisualAttribute, instance size 0x18). */
igObjectRef igTextureCoordSourceAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igTextureCoordSourceAttr", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igTextureCoordSourceAttr's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igTextureCoordSourceAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igTextureCoordSourceAttr_k_mode;
igMetaField* igTextureCoordSourceAttr_k_texCoordIndex;
igMetaField* igTextureCoordSourceAttr_k_unitID;

/* Adds igTextureCoordSourceAttr's own meta-fields after the inherited ones: `_mode`,
   `_texCoordIndex`, `_unitID`. */
void igTextureCoordSourceAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00128E30, func_001252B0, func_001252B0};
    static const char* names[] = {"_mode", "_texCoordIndex", "_unitID"};
    static igMetaField** slots[] = {&igTextureCoordSourceAttr_k_mode, &igTextureCoordSourceAttr_k_texCoordIndex, &igTextureCoordSourceAttr_k_unitID};
    static int offsets[] = {0xC, 0x10, 0x14};
    static int modeDefault = 0;
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igEnumMetaField* field;
    igMetaField* unitField;

    ig_meta_object_append_meta_fields(meta, factories, 3);
    field = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first);
    ig_enum_meta_field_set_default_value(field, &modeDefault);
    field->_getMetaEnumFunction = func_00191510;
    unitField = ig_meta_object_get_meta_field(meta, first + 2);
    unitField->_invarianceFunction = (void*)unitIDInvariance;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igTextureBindAttr when needed and returns a new instance made in the given memory
   pool. */
igTextureBindAttr* igTextureBindAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTextureBindAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igTextureBindAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igTextureBindAttr::instantiateVtable() {
    igTextureBindAttr* object = new (0) igTextureBindAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igTextureBindAttr by handing its arkRegister to the meta system (0x15E780). */
void igTextureBindAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igTextureBindAttr's meta object (base
   igVisualAttribute, instance size 0x14; depends on igTextureAttr). */
igObjectRef igTextureBindAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igTextureAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igTextureBindAttr", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, func_00105D40, dependencies);
    return list;
}

/* Returns igTextureBindAttr's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igTextureBindAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igTextureBindAttr_k_texture;
igMetaField* igTextureBindAttr_k_unitID;

/* Adds igTextureBindAttr's own meta-fields after the inherited ones: `_texture`, `_unitID`
   (object references of igTextureAttr). */
void igTextureBindAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_001252B0};
    static const char* names[] = {"_texture", "_unitID"};
    static igMetaField** slots[] = {&igTextureBindAttr_k_texture, &igTextureBindAttr_k_unitID};
    static int offsets[] = {0xC, 0x10};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;
    igMetaField* baseField;

    ig_meta_object_append_meta_fields(meta, factories, 2);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igTextureAttr::_Meta) {
        igTextureAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igTextureAttr::_Meta;
    baseField = ig_meta_object_get_meta_field(meta, first + 1);
    baseField->_invarianceFunction = (void*)unitIDInvariance;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* igTextureBindAttr's arkRegister hook: runs 0x1141C0, which picks the fast or the normal apply
   path from the registry. */
void func_00105D40() {
    func_001141C0();
}

/* Registers igTextureAttr when needed and returns a new instance made in the given memory pool. */
igTextureAttr* igTextureAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTextureAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igTextureAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igTextureAttr::instantiateVtable() {
    igTextureAttr* object = new (0) igTextureAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igTextureAttr by handing its arkRegister to the meta system (0x15E780). */
void igTextureAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igTextureAttr's meta object (base
   igVisualAttribute, instance size 0x48; depends on igImage and igTextureUnloadAttr and
   igImageMipMapList). */
igObjectRef igTextureAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igImage::registerClass, igTextureUnloadAttr::registerClass, igImageMipMapList::registerClass, ig_visual_context_register_class, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igTextureAttr", 0x48, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igTextureAttr's meta object, registering the class first when it is not registered yet. */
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

/* Adds igTextureAttr's own meta-fields after the inherited ones: `_bColor`, `_magFilter`,
   `_minFilter`, `_wrapS`, `_wrapT`, `_texId`, `_mipmapMode`, `_source`, `_image`, `_paging`,
   `_tu`, `_imageCount`, `_imageMipMaps`, `_vc`, `_videoBuffer` (object references of igImage,
   igTextureUnloadAttr, igImageMipMapList, igVisualContext). */
void igTextureAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00117A90, func_00128E30, func_00128E30, func_00128E30, func_00128E30, func_001252B0, func_00128E30, func_00128E30, func_0011EDB0, func_0012FF10, func_0011EDB0, func_001252B0, func_0011EDB0, func_0011EDB0, func_0011D500};
    static const char* names[] = {"_bColor", "_magFilter", "_minFilter", "_wrapS", "_wrapT", "_texId", "_mipmapMode", "_source", "_image", "_paging", "_tu", "_imageCount", "_imageMipMaps", "_vc", "_videoBuffer"};
    static igMetaField** slots[] = {&igTextureAttr_k_bColor, &igTextureAttr_k_magFilter, &igTextureAttr_k_minFilter, &igTextureAttr_k_wrapS, &igTextureAttr_k_wrapT, &igTextureAttr_k_texId, &igTextureAttr_k_mipmapMode, &igTextureAttr_k_source, &igTextureAttr_k_image, &igTextureAttr_k_paging, &igTextureAttr_k_tu, &igTextureAttr_k_imageCount, &igTextureAttr_k_imageMipMaps, &igTextureAttr_k_vc, &igTextureAttr_k_videoBuffer};
    static int offsets[] = {0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38, 0x3C, 0x40, 0xC, 0x44};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 15);
    {
    igEnumMetaField* enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 1);
    static int defaultValue1 = 0;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue1);
    enumField->_getMetaEnumFunction = func_001916F0;
    }
    {
    igEnumMetaField* enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 2);
    static int defaultValue2 = 0;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue2);
    enumField->_getMetaEnumFunction = func_001916F0;
    }
    {
    igEnumMetaField* enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 3);
    static int defaultValue3 = 1;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue3);
    enumField->_getMetaEnumFunction = func_00191690;
    }
    {
    igEnumMetaField* enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 4);
    static int defaultValue4 = 1;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue4);
    enumField->_getMetaEnumFunction = func_00191690;
    }
    {
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first + 5);
    ig_int_meta_field_set_default_value(baseField, -1);
    baseField->_persistent = false;
    baseField->_deepCopyMethod = 4;
    baseField->_shallowCopyMethod = 4;
    baseField->_isAlikeShallowMethod = 3;
    }
    {
    igEnumMetaField* enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 6);
    static int defaultValue5 = 0;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue5);
    enumField->_getMetaEnumFunction = func_001915D0;
    }
    {
    igEnumMetaField* enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 7);
    static int defaultValue6 = 0;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue6);
    enumField->_getMetaEnumFunction = func_00191630;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 8);
    if (!igImage::_Meta) {
        igImage::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igImage::_Meta;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 10);
    if (!igTextureUnloadAttr::_Meta) {
        igTextureUnloadAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igTextureUnloadAttr::_Meta;
    }
    {
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first + 11);
    ig_int_meta_field_set_default_value(baseField, 1);
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 12);
    if (!igImageMipMapList::_Meta) {
        igImageMipMapList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igImageMipMapList::_Meta;
    field->_construct = true;
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 13);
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
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first + 14);
    baseField->_persistent = false;
    }
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Builds a throwaway igImageMipMapList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igImageMipMapList::instantiateVtable() {
    igImageMipMapList* object = new (0) igImageMipMapList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igImageMipMapList by handing its arkRegister to the meta system (0x15E780). */
void igImageMipMapList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igImageMipMapList's meta object (base
   igObjectList, instance size 0x14; depends on igImage). */
igObjectRef igImageMipMapList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igImage::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igImageMipMapList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}

/* Returns igImageMipMapList's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igImageMipMapList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igTexGenMatrixAttr when needed and returns a new instance made in the given memory
   pool. */
igTexGenMatrixAttr* igTexGenMatrixAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igTexGenMatrixAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igTexGenMatrixAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igTexGenMatrixAttr::instantiateVtable() {
    igTexGenMatrixAttr* object = new (0) igTexGenMatrixAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igTexGenMatrixAttr by handing its arkRegister to the meta system (0x15E780). */
void igTexGenMatrixAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igTexGenMatrixAttr's meta object (base
   igVisualAttribute, instance size 0x50). */
igObjectRef igTexGenMatrixAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igTexGenMatrixAttr", 0x50, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igTexGenMatrixAttr's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igTexGenMatrixAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igTexGenMatrixAttr_km;
igMetaField* igTexGenMatrixAttr_k_unitID;

/* Adds igTexGenMatrixAttr's own meta-fields after the inherited ones: `m`, `_unitID`. */
void igTexGenMatrixAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool, func_001252B0};
    static const char* names[] = {"m", "_unitID"};
    static igMetaField** slots[] = {&igTexGenMatrixAttr_km, &igTexGenMatrixAttr_k_unitID};
    static int offsets[] = {0xC, 0x4C};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igMetaField* baseField;

    ig_meta_object_append_meta_fields(meta, factories, 2);
    baseField = ig_meta_object_get_meta_field(meta, first);
    {
    {
    func_001D5D70(baseField, func_00103A30(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f), igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    }
    baseField = ig_meta_object_get_meta_field(meta, first + 1);
    baseField->_invarianceFunction = (void*)unitIDInvariance;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Builds a throwaway igStencilStateAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igStencilStateAttr::instantiateVtable() {
    igStencilStateAttr* object = new (0) igStencilStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igStencilStateAttr by handing its arkRegister to the meta system (0x15E780). */
void igStencilStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igStencilStateAttr's meta object (base
   igVisualAttribute, instance size 0x10). */
igObjectRef igStencilStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igStencilStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igStencilStateAttr's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igStencilStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igStencilStateAttr_k_enabled;

/* Adds igStencilStateAttr's own meta-fields after the inherited ones: `_enabled`. */
void igStencilStateAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10};
    static const char* names[] = {"_enabled"};
    static igMetaField** slots[] = {&igStencilStateAttr_k_enabled};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igStencilFunctionAttr when needed and returns a new instance made in the given memory
   pool. */
igStencilFunctionAttr* igStencilFunctionAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igStencilFunctionAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igStencilFunctionAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igStencilFunctionAttr::instantiateVtable() {
    igStencilFunctionAttr* object = new (0) igStencilFunctionAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igStencilFunctionAttr by handing its arkRegister to the meta system (0x15E780). */
void igStencilFunctionAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igStencilFunctionAttr's meta object (base
   igVisualAttribute, instance size 0x28). */
igObjectRef igStencilFunctionAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igStencilFunctionAttr", 0x28, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igStencilFunctionAttr's meta object, registering the class first when it is not
   registered yet. */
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

/* Adds igStencilFunctionAttr's own meta-fields after the inherited ones: `_refVal`, `_func`,
   `_writeMask`, `_readMask`, `_stenFailOp`, `_stenPassZPassOp`, `_stenPassZFailOp`. */
void igStencilFunctionAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00117A90, func_00128E30, func_00117A90, func_00117A90, func_00128E30, func_00128E30, func_00128E30};
    static const char* names[] = {"_refVal", "_func", "_writeMask", "_readMask", "_stenFailOp", "_stenPassZPassOp", "_stenPassZFailOp"};
    static igMetaField** slots[] = {&igStencilFunctionAttr_k_refVal, &igStencilFunctionAttr_k_func, &igStencilFunctionAttr_k_writeMask, &igStencilFunctionAttr_k_readMask, &igStencilFunctionAttr_k_stenFailOp, &igStencilFunctionAttr_k_stenPassZPassOp, &igStencilFunctionAttr_k_stenPassZFailOp};
    static int offsets[] = {0xC, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 7);
    {
    igEnumMetaField* enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 1);
    static int defaultValue1 = 7;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue1);
    enumField->_getMetaEnumFunction = func_001912D0;
    }
    {
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first + 2);
    func_0016DF50(baseField, 0xFFFFFFFF);
    }
    {
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first + 3);
    func_0016DF50(baseField, 0xFFFFFFFF);
    }
    {
    igEnumMetaField* enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 4);
    static int defaultValue2 = 0;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue2);
    enumField->_getMetaEnumFunction = func_00191270;
    }
    {
    igEnumMetaField* enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 5);
    static int defaultValue3 = 0;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue3);
    enumField->_getMetaEnumFunction = func_00191270;
    }
    {
    igEnumMetaField* enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 6);
    static int defaultValue4 = 0;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue4);
    enumField->_getMetaEnumFunction = func_00191270;
    }
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Deleting destructor of the template instance igRef<igVertexArray>: drops the held reference
   (the object is released when its count reaches zero) and frees the holder itself when the flags
   ask for it. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00106D50);

/* Builds a throwaway igShadeModelAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igShadeModelAttr::instantiateVtable() {
    igShadeModelAttr* object = new (0) igShadeModelAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igShadeModelAttr by handing its arkRegister to the meta system (0x15E780). */
void igShadeModelAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igShadeModelAttr's meta object (base
   igVisualAttribute, instance size 0x10). */
igObjectRef igShadeModelAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igShadeModelAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igShadeModelAttr's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igShadeModelAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igShadeModelAttr_k_mode;

/* Adds igShadeModelAttr's own meta-fields after the inherited ones: `_mode`. */
void igShadeModelAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00128E30};
    static const char* names[] = {"_mode"};
    static igMetaField** slots[] = {&igShadeModelAttr_k_mode};
    static int offsets[] = {0xC};
    static int modeDefault = 1;
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igEnumMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 1);
    field = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first);
    ig_enum_meta_field_set_default_value(field, &modeDefault);
    field->_getMetaEnumFunction = func_001913F0;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Builds a throwaway igRenderListAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igRenderListAttr::instantiateVtable() {
    igRenderListAttr* object = new (0) igRenderListAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igRenderListAttr by handing its arkRegister to the meta system (0x15E780). */
void igRenderListAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igRenderListAttr's meta object (base
   igVisualAttribute, instance size 0x14). */
igObjectRef igRenderListAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {ig_visual_context_register_class, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igRenderListAttr", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igRenderListAttr's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igRenderListAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igRenderListAttr_k_handle;
igMetaField* igRenderListAttr_k_vc;

/* Adds igRenderListAttr's own meta-fields after the inherited ones: `_handle`, `_vc` (object
   references of igVisualContext). */
void igRenderListAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0, func_0011EDB0};
    static const char* names[] = {"_handle", "_vc"};
    static igMetaField** slots[] = {&igRenderListAttr_k_handle, &igRenderListAttr_k_vc};
    static int offsets[] = {0xC, 0x10};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igMetaField* baseField;
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 2);
    baseField = ig_meta_object_get_meta_field(meta, first);
    ig_int_meta_field_set_default_value(baseField, -1);
    baseField->_persistent = false;
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 1);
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

/* Registers igProjectionMatrixAttr when needed and returns a new instance made in the given
   memory pool. */
igProjectionMatrixAttr* igProjectionMatrixAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igProjectionMatrixAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igProjectionMatrixAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igProjectionMatrixAttr::instantiateVtable() {
    igProjectionMatrixAttr* object = new (0) igProjectionMatrixAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igProjectionMatrixAttr by handing its arkRegister to the meta system (0x15E780). */
void igProjectionMatrixAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igProjectionMatrixAttr's meta object
   (base igVisualAttribute, instance size 0x4C). */
igObjectRef igProjectionMatrixAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igProjectionMatrixAttr", 0x4C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igProjectionMatrixAttr's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igProjectionMatrixAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igProjectionMatrixAttr_k_m;

/* Adds igProjectionMatrixAttr's own meta-fields after the inherited ones: `_m`. */
void igProjectionMatrixAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool};
    static const char* names[] = {"_m"};
    static igMetaField** slots[] = {&igProjectionMatrixAttr_k_m};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igMetaField* baseField;

    ig_meta_object_append_meta_fields(meta, factories, 1);
    baseField = ig_meta_object_get_meta_field(meta, first);
    {
    {
    func_001D5D70(baseField, func_00103A30(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f), igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    }
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igPixelPipelineModeAttr when needed and returns a new instance made in the given
   memory pool. */
igPixelPipelineModeAttr* igPixelPipelineModeAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igPixelPipelineModeAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igPixelPipelineModeAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igPixelPipelineModeAttr::instantiateVtable() {
    igPixelPipelineModeAttr* object = new (0) igPixelPipelineModeAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igPixelPipelineModeAttr by handing its arkRegister to the meta system (0x15E780). */
void igPixelPipelineModeAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igPixelPipelineModeAttr's meta object
   (base igVisualAttribute, instance size 0x10). */
igObjectRef igPixelPipelineModeAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igPixelPipelineModeAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igPixelPipelineModeAttr's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igPixelPipelineModeAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igPixelPipelineModeAttr_k_pipelineMode;

/* Adds igPixelPipelineModeAttr's own meta-fields after the inherited ones: `_pipelineMode`. */
void igPixelPipelineModeAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00128E30};
    static const char* names[] = {"_pipelineMode"};
    static igMetaField** slots[] = {&igPixelPipelineModeAttr_k_pipelineMode};
    static int offsets[] = {0xC};
    static int pipelineModeDefault = 0;
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igEnumMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 1);
    field = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first);
    ig_enum_meta_field_set_default_value(field, &pipelineModeDefault);
    field->_getMetaEnumFunction = func_00191570;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Builds a throwaway igNormalizeNormalsStateAttr (no pool), reads its vtable pointer at the
   core's vtable-pointer offset, deletes the object and returns the vtable. */
void* igNormalizeNormalsStateAttr::instantiateVtable() {
    igNormalizeNormalsStateAttr* object = new (0) igNormalizeNormalsStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igNormalizeNormalsStateAttr by handing its arkRegister to the meta system (0x15E780). */
void igNormalizeNormalsStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igNormalizeNormalsStateAttr's meta object
   (base igVisualAttribute, instance size 0x10). */
igObjectRef igNormalizeNormalsStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igNormalizeNormalsStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igNormalizeNormalsStateAttr's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igNormalizeNormalsStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igNormalizeNormalsStateAttr_k_enabled;

/* Adds igNormalizeNormalsStateAttr's own meta-fields after the inherited ones: `_enabled`. */
void igNormalizeNormalsStateAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10};
    static const char* names[] = {"_enabled"};
    static igMetaField** slots[] = {&igNormalizeNormalsStateAttr_k_enabled};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igMultiPassStateAttr when needed and returns a new instance made in the given memory
   pool. */
igMultiPassStateAttr* igMultiPassStateAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMultiPassStateAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igMultiPassStateAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igMultiPassStateAttr::instantiateVtable() {
    igMultiPassStateAttr* object = new (0) igMultiPassStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igMultiPassStateAttr by handing its arkRegister to the meta system (0x15E780). */
void igMultiPassStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igMultiPassStateAttr's meta object (base
   igVisualAttribute, instance size 0x10). */
igObjectRef igMultiPassStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igMultiPassStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igMultiPassStateAttr's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igMultiPassStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igMultiPassStateAttr_k_numPasses;

/* Adds igMultiPassStateAttr's own meta-fields after the inherited ones: `_numPasses`. */
void igMultiPassStateAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_001252B0};
    static const char* names[] = {"_numPasses"};
    static igMetaField** slots[] = {&igMultiPassStateAttr_k_numPasses};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Deleting destructor of the template instance igRef<igVec3fListList>: drops the held reference
   (the object is released when its count reaches zero) and frees the holder itself when the flags
   ask for it. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00107DB0);

/* Deleting destructor of the template instance igRef<igPointerList>: drops the held reference
   (the object is released when its count reaches zero) and frees the holder itself when the flags
   ask for it. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00107E30);

/* Deleting destructor of the template instance igRef<igFloatList>: drops the held reference (the
   object is released when its count reaches zero) and frees the holder itself when the flags ask
   for it. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00107EB0);

/* Returns igObject's meta object as it is. */
extern "C" igMetaObject* ig_object_get_static_meta() {
    return igObject::_Meta;
}

/* Builds a throwaway igModelViewMatrixAttrList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igModelViewMatrixAttrList::instantiateVtable() {
    igModelViewMatrixAttrList* object = new (0) igModelViewMatrixAttrList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igModelViewMatrixAttrList by handing its arkRegister to the meta system (0x15E780). */
void igModelViewMatrixAttrList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igModelViewMatrixAttrList's meta object
   (base igObjectList, instance size 0x14; depends on igModelViewMatrixAttr). */
igObjectRef igModelViewMatrixAttrList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igModelViewMatrixAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igModelViewMatrixAttrList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}

/* Returns igModelViewMatrixAttrList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igModelViewMatrixAttrList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igModelViewMatrixAttr when needed and returns a new instance made in the given memory
   pool. */
igModelViewMatrixAttr* igModelViewMatrixAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igModelViewMatrixAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igModelViewMatrixAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igModelViewMatrixAttr::instantiateVtable() {
    igModelViewMatrixAttr* object = new (0) igModelViewMatrixAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igModelViewMatrixAttr by handing its arkRegister to the meta system (0x15E780). */
void igModelViewMatrixAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igModelViewMatrixAttr's meta object (base
   igVisualAttribute, instance size 0x4C). */
igObjectRef igModelViewMatrixAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igModelViewMatrixAttr", 0x4C, instantiateVtable, NULL,
                                     arkRegisterFields, func_00108430, NULL);
    return list;
}

/* Returns igModelViewMatrixAttr's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igModelViewMatrixAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igModelViewMatrixAttr_k_m;

/* Adds igModelViewMatrixAttr's own meta-fields after the inherited ones: `_m`. */
void igModelViewMatrixAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)igMatrix44fMetaField::instantiateFromPool};
    static const char* names[] = {"_m"};
    static igMetaField** slots[] = {&igModelViewMatrixAttr_k_m};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igMetaField* baseField;

    ig_meta_object_append_meta_fields(meta, factories, 1);
    baseField = ig_meta_object_get_meta_field(meta, first);
    {
    {
    func_001D5D70(baseField, func_00103A30(igVec4f(1.0f, 0.0f, 0.0f, 0.0f), igVec4f(0.0f, 1.0f, 0.0f, 0.0f), igVec4f(0.0f, 0.0f, 1.0f, 0.0f), igVec4f(0.0f, 0.0f, 0.0f, 1.0f)));
    }
    }
    func_0015DBF0(meta, names, slots, offsets, first);
    func_0015E080(func_00108440);
}

/* igModelViewMatrixAttr's arkRegister hook: runs 0x113150, which is empty. */
void func_00108430() {
    func_00113150();
}

/* Queued on the ark core by igModelViewMatrixAttr's arkRegisterFields (0x15E080; when the core
   runs that queue is not known): runs 0x1131F0, which drops the shared model-view matrix
   attribute. */
void func_00108440() {
    func_001131F0();
}

/* Registers igMatrixOptStateAttr when needed and returns a new instance made in the given memory
   pool. */
igMatrixOptStateAttr* igMatrixOptStateAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMatrixOptStateAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igMatrixOptStateAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igMatrixOptStateAttr::instantiateVtable() {
    igMatrixOptStateAttr* object = new (0) igMatrixOptStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igMatrixOptStateAttr by handing its arkRegister to the meta system (0x15E780). */
void igMatrixOptStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igMatrixOptStateAttr's meta object (base
   igVisualAttribute, instance size 0x10). */
igObjectRef igMatrixOptStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igMatrixOptStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igMatrixOptStateAttr's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igMatrixOptStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igMatrixOptStateAttr_k_enabled;

/* Adds igMatrixOptStateAttr's own meta-fields after the inherited ones: `_enabled`. */
void igMatrixOptStateAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10};
    static const char* names[] = {"_enabled"};
    static igMetaField** slots[] = {&igMatrixOptStateAttr_k_enabled};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 1);
    ig_bool_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first), true);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igMaterialModeAttr when needed and returns a new instance made in the given memory
   pool. */
igMaterialModeAttr* igMaterialModeAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMaterialModeAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igMaterialModeAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igMaterialModeAttr::instantiateVtable() {
    igMaterialModeAttr* object = new (0) igMaterialModeAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igMaterialModeAttr by handing its arkRegister to the meta system (0x15E780). */
void igMaterialModeAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igMaterialModeAttr's meta object (base
   igVisualAttribute, instance size 0x10). */
igObjectRef igMaterialModeAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igMaterialModeAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igMaterialModeAttr's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igMaterialModeAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igMaterialModeAttr_k_mode;

/* Adds igMaterialModeAttr's own meta-fields after the inherited ones: `_mode`. */
void igMaterialModeAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00128E30};
    static const char* names[] = {"_mode"};
    static igMetaField** slots[] = {&igMaterialModeAttr_k_mode};
    static int offsets[] = {0xC};
    static int modeDefault = 0;
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igEnumMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 1);
    field = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first);
    ig_enum_meta_field_set_default_value(field, &modeDefault);
    field->_getMetaEnumFunction = func_001917B0;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igMaterialAttr when needed and returns a new instance made in the given memory pool. */
igMaterialAttr* igMaterialAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igMaterialAttr*)func_0015D620(_Meta, pool);
}

#ifdef NON_MATCHING
/* Builds a throwaway igMaterialAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igMaterialAttr::instantiateVtable() {
    igMaterialAttr* object = new (0) igMaterialAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}
#else
/* Builds a throwaway igMaterialAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igMaterialAttr::instantiateVtable() {
    igMaterialAttr* object = new (0) igMaterialAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}
#endif

/* Registers igMaterialAttr by handing its arkRegister to the meta system (0x15E780). */
void igMaterialAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igMaterialAttr's meta object (base
   igVisualAttribute, instance size 0x54). */
igObjectRef igMaterialAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister, igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igMaterialAttr", 0x54, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     NULL);
    return list;
}

/* Returns igMaterialAttr's meta object, registering the class first when it is not registered
   yet. */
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

/* Adds igMaterialAttr's own meta-fields after the inherited ones: `_shininess`, `_diffuse`,
   `_ambient`, `_emission`, `_specular`, `_flags`. */
void igMaterialAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {ig_float_meta_field_instantiate_from_pool, (igMetaFieldFactory)igVec4fMetaField::instantiateFromPool, (igMetaFieldFactory)igVec4fMetaField::instantiateFromPool, (igMetaFieldFactory)igVec4fMetaField::instantiateFromPool, (igMetaFieldFactory)igVec4fMetaField::instantiateFromPool, func_00117A90};
    static const char* names[] = {"_shininess", "_diffuse", "_ambient", "_emission", "_specular", "_flags"};
    static igMetaField** slots[] = {&igMaterialAttr_k_shininess, &igMaterialAttr_k_diffuse, &igMaterialAttr_k_ambient, &igMaterialAttr_k_emission, &igMaterialAttr_k_specular, &igMaterialAttr_k_flags};
    static int offsets[] = {0xC, 0x10, 0x20, 0x30, 0x40, 0x50};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igMetaField* baseField;

    ig_meta_object_append_meta_fields(meta, factories, 6);
    baseField = ig_meta_object_get_meta_field(meta, first + 1);
    igVec4f defaultValue1;
    defaultValue1.x = 0.0f;
    defaultValue1.y = 0.0f;
    defaultValue1.z = 0.0f;
    defaultValue1.w = 1.0f;
    func_001D7E90(baseField, &defaultValue1);
    baseField = ig_meta_object_get_meta_field(meta, first + 2);
    igVec4f defaultValue2;
    defaultValue2.x = 0.0f;
    defaultValue2.y = 0.0f;
    defaultValue2.z = 0.0f;
    defaultValue2.w = 1.0f;
    func_001D7E90(baseField, &defaultValue2);
    baseField = ig_meta_object_get_meta_field(meta, first + 3);
    igVec4f defaultValue3;
    defaultValue3.x = 0.0f;
    defaultValue3.y = 0.0f;
    defaultValue3.z = 0.0f;
    defaultValue3.w = 1.0f;
    func_001D7E90(baseField, &defaultValue3);
    baseField = ig_meta_object_get_meta_field(meta, first + 4);
    igVec4f defaultValue4;
    defaultValue4.x = 0.0f;
    defaultValue4.y = 0.0f;
    defaultValue4.z = 0.0f;
    defaultValue4.w = 1.0f;
    func_001D7E90(baseField, &defaultValue4);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igLightingStateAttr when needed and returns a new instance made in the given memory
   pool. */
igLightingStateAttr* igLightingStateAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igLightingStateAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igLightingStateAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igLightingStateAttr::instantiateVtable() {
    igLightingStateAttr* object = new (0) igLightingStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igLightingStateAttr by handing its arkRegister to the meta system (0x15E780). */
void igLightingStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igLightingStateAttr's meta object (base
   igVisualAttribute, instance size 0x10). */
igObjectRef igLightingStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igLightingStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igLightingStateAttr's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igLightingStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igLightingStateAttr_k_enabled;

/* Adds igLightingStateAttr's own meta-fields after the inherited ones: `_enabled`. */
void igLightingStateAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10};
    static const char* names[] = {"_enabled"};
    static igMetaField** slots[] = {&igLightingStateAttr_k_enabled};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Builds a throwaway igLightStateAttrList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igLightStateAttrList::instantiateVtable() {
    igLightStateAttrList* object = new (0) igLightStateAttrList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igLightStateAttrList by handing its arkRegister to the meta system (0x15E780). */
void igLightStateAttrList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igLightStateAttrList's meta object (base
   igObjectList, instance size 0x14; depends on igLightStateAttr). */
igObjectRef igLightStateAttrList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igLightStateAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igLightStateAttrList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}

/* Returns igLightStateAttrList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igLightStateAttrList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igLightStateAttr when needed and returns a new instance made in the given memory
   pool. */
igLightStateAttr* igLightStateAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igLightStateAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igLightStateAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igLightStateAttr::instantiateVtable() {
    igLightStateAttr* object = new (0) igLightStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igLightStateAttr by handing its arkRegister to the meta system (0x15E780). */
void igLightStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igLightStateAttr's meta object (base
   igVisualAttribute, instance size 0x18; depends on igLightAttr). */
igObjectRef igLightStateAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igLightAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igLightStateAttr", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igLightStateAttr's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igLightStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igLightStateAttr_k_light;
igMetaField* igLightStateAttr_k_enabled;
igMetaField* igLightStateAttr_k_internal;

/* Adds igLightStateAttr's own meta-fields after the inherited ones: `_light`, `_enabled`,
   `_internal` (object references of igLightAttr, igObject). */
void igLightStateAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0012FF10, func_0011EDB0};
    static const char* names[] = {"_light", "_enabled", "_internal"};
    static igMetaField** slots[] = {&igLightStateAttr_k_light, &igLightStateAttr_k_enabled, &igLightStateAttr_k_internal};
    static int offsets[] = {0x10, 0x14, 0xC};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 3);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igLightAttr::_Meta) {
        igLightAttr::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igLightAttr::_Meta;
    ig_bool_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 1), true);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 2);
    field->_metaObject = igObject::_Meta;
    field->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Builds a throwaway igLightList (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igLightList::instantiateVtable() {
    igLightList* object = new (0) igLightList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igLightList by handing its arkRegister to the meta system (0x15E780). */
void igLightList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igLightList's meta object (base
   igObjectList, instance size 0x14; depends on igLightAttr). */
igObjectRef igLightList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igLightAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igLightList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

/* Returns igLightList's meta object, registering the class first when it is not registered yet. */
igMetaObject* igLightList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igLightAttr when needed and returns a new instance made in the given memory pool. */
igLightAttr* igLightAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igLightAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igLightAttr (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igLightAttr::instantiateVtable() {
    igLightAttr* object = new (0) igLightAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igLightAttr by handing its arkRegister to the meta system (0x15E780). */
void igLightAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igLightAttr's meta object (base
   igVisualAttribute, instance size 0x94). */
igObjectRef igLightAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {ig_visual_context_register_class, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta, "igLightAttr",
                                     0x94, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

/* Returns igLightAttr's meta object, registering the class first when it is not registered yet. */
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

/* Adds igLightAttr's own meta-fields after the inherited ones: `_lightType`, `_lightId`,
   `_position`, `_ambient`, `_diffuse`, `_specular`, `_direction`, `_falloff`, `_cutoff`,
   `_attenuation`, `_shininess`, `_cachedPosition`, `_cachedDirection`, `_vc`, `_changed`,
   `_cacheable` (object references of igVisualContext). */
void igLightAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00128E30, func_001252B0, (igMetaFieldFactory)igVec3fMetaField::instantiateFromPool, (igMetaFieldFactory)igVec4fMetaField::instantiateFromPool, (igMetaFieldFactory)igVec4fMetaField::instantiateFromPool, (igMetaFieldFactory)igVec4fMetaField::instantiateFromPool, (igMetaFieldFactory)igVec3fMetaField::instantiateFromPool, ig_float_meta_field_instantiate_from_pool, ig_float_meta_field_instantiate_from_pool, (igMetaFieldFactory)igVec3fMetaField::instantiateFromPool, ig_float_meta_field_instantiate_from_pool, (igMetaFieldFactory)igVec3fMetaField::instantiateFromPool, (igMetaFieldFactory)igVec3fMetaField::instantiateFromPool, func_0011EDB0, func_0012FF10, func_0012FF10};
    static const char* names[] = {"_lightType", "_lightId", "_position", "_ambient", "_diffuse", "_specular", "_direction", "_falloff", "_cutoff", "_attenuation", "_shininess", "_cachedPosition", "_cachedDirection", "_vc", "_changed", "_cacheable"};
    static igMetaField** slots[] = {&igLightAttr_k_lightType, &igLightAttr_k_lightId, &igLightAttr_k_position, &igLightAttr_k_ambient, &D_0046EF40, &igLightAttr_k_specular, &igLightAttr_k_direction, &igLightAttr_k_falloff, &igLightAttr_k_cutoff, &igLightAttr_k_attenuation, &igLightAttr_k_shininess, &igLightAttr_k_cachedPosition, &igLightAttr_k_cachedDirection, &igLightAttr_k_vc, &igLightAttr_k_changed, &igLightAttr_k_cacheable};
    static int offsets[] = {0xC, 0x10, 0x14, 0x20, 0x30, 0x40, 0x50, 0x5C, 0x60, 0x64, 0x70, 0x74, 0x80, 0x8C, 0x90, 0x91};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 16);
    {
    igEnumMetaField* enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first);
    static int defaultValue1 = 1;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue1);
    enumField->_invarianceFunction = (void*)markChanged;
    enumField->_getMetaEnumFunction = func_00191810;
    }
    {
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first + 1);
    ig_int_meta_field_set_default_value(baseField, -1);
    baseField->_persistent = false;
    baseField->_deepCopyMethod = 4;
    baseField->_shallowCopyMethod = 4;
    baseField->_isAlikeShallowMethod = 3;
    }
    {
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first + 2);
    igVec3f defaultValue2;
    defaultValue2.x = 0.0f;
    defaultValue2.y = 0.0f;
    defaultValue2.z = 0.0f;
    func_001D7C70(baseField, &defaultValue2);
    baseField->_invarianceFunction = (void*)markChanged;
    }
    {
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first + 3);
    igVec4f defaultValue3;
    defaultValue3.x = 0.6f;
    defaultValue3.y = 0.6f;
    defaultValue3.z = 0.6f;
    defaultValue3.w = 1.0f;
    func_001D7E90(baseField, &defaultValue3);
    baseField->_invarianceFunction = (void*)markChanged;
    }
    {
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first + 4);
    igVec4f defaultValue4;
    defaultValue4.x = 1.0f;
    defaultValue4.y = 1.0f;
    defaultValue4.z = 1.0f;
    defaultValue4.w = 1.0f;
    func_001D7E90(baseField, &defaultValue4);
    baseField->_invarianceFunction = (void*)markChanged;
    }
    {
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first + 5);
    igVec4f defaultValue5;
    defaultValue5.x = 0.0f;
    defaultValue5.y = 0.0f;
    defaultValue5.z = 0.0f;
    defaultValue5.w = 1.0f;
    func_001D7E90(baseField, &defaultValue5);
    baseField->_invarianceFunction = (void*)markChanged;
    }
    {
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first + 6);
    igVec3f defaultValue6;
    defaultValue6.x = 0.0f;
    defaultValue6.y = 0.0f;
    defaultValue6.z = 1.0f;
    func_001D7C70(baseField, &defaultValue6);
    baseField->_invarianceFunction = (void*)markChanged;
    }
    {
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first + 7);
    baseField->_invarianceFunction = (void*)markChanged;
    }
    {
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first + 8);
    ig_float_meta_field_set_default_value(baseField, 180.0f);
    baseField->_invarianceFunction = (void*)markChanged;
    }
    {
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first + 9);
    igVec3f defaultValue7;
    defaultValue7.x = 1.0f;
    defaultValue7.y = 0.0f;
    defaultValue7.z = 0.0f;
    func_001D7C70(baseField, &defaultValue7);
    baseField->_invarianceFunction = (void*)markChanged;
    }
    {
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first + 10);
    baseField->_invarianceFunction = (void*)markChanged;
    }
    {
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first + 11);
    igVec3f defaultValue8;
    defaultValue8.x = 0.0f;
    defaultValue8.y = 0.0f;
    defaultValue8.z = 0.0f;
    func_001D7C70(baseField, &defaultValue8);
    }
    {
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first + 12);
    igVec3f defaultValue9;
    defaultValue9.x = 0.0f;
    defaultValue9.y = 0.0f;
    defaultValue9.z = -1.0f;
    func_001D7C70(baseField, &defaultValue9);
    }
    {
    igObjectRefMetaField* field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 13);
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
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first + 14);
    ig_bool_meta_field_set_default_value(baseField, true);
    baseField->_persistent = false;
    }
    {
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first + 15);
    ig_bool_meta_field_set_default_value(baseField, true);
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
        sAttrFlagsMetaEnum = ig_meta_enum_create("ATTR_FLAGS", names, values, 3);
    }
    return sAttrFlagsMetaEnum;
}

/* Builds a throwaway igGeometrySetAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igGeometrySetAttr::instantiateVtable() {
    igGeometrySetAttr* object = new (0) igGeometrySetAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igGeometrySetAttr by handing its arkRegister to the meta system (0x15E780). */
void igGeometrySetAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igGeometrySetAttr's meta object (base
   igVisualAttribute, instance size 0x20; depends on igGeometryAttrList). */
igObjectRef igGeometrySetAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {ig_visual_context_register_class, igGeometryAttrList::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igGeometrySetAttr", 0x20, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igGeometrySetAttr's meta object, registering the class first when it is not registered
   yet. */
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

/* Adds igGeometrySetAttr's own meta-fields after the inherited ones: `_vc`, `_renderListHandle`,
   `_geometryAttrList`, `_renderListState`, `_drawState` (object references of igVisualContext,
   igGeometryAttrList). */
void igGeometrySetAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_001252B0, func_0011EDB0, func_00128E30, func_0012FF10};
    static const char* names[] = {"_vc", "_renderListHandle", "_geometryAttrList", "_renderListState", "_drawState"};
    static igMetaField** slots[] = {&igGeometrySetAttr_k_vc, &igGeometrySetAttr_k_renderListHandle, &igGeometrySetAttr_k_geometryAttrList, &igGeometrySetAttr_k_renderListState, &igGeometrySetAttr_k_drawState};
    static int offsets[] = {0xC, 0x10, 0x14, 0x18, 0x1C};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;
    igMetaField* baseField;
    igEnumMetaField* enumField;

    ig_meta_object_append_meta_fields(meta, factories, 5);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igVisualContext::_Meta) {
        igVisualContext::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVisualContext::_Meta;
    field->_persistent = false;
    field->_deepCopyMethod = 1;
    field->_shallowCopyMethod = 1;
    field->_isAlikeShallowMethod = 3;
    baseField = ig_meta_object_get_meta_field(meta, first + 1);
    ig_int_meta_field_set_default_value(baseField, -1);
    baseField->_persistent = false;
    baseField->_deepCopyMethod = 4;
    baseField->_shallowCopyMethod = 4;
    baseField->_isAlikeShallowMethod = 3;
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 2);
    if (!igGeometryAttrList::_Meta) {
        igGeometryAttrList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igGeometryAttrList::_Meta;
    enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 3);
    static int defaultValue1 = 0;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue1);
    enumField->_persistent = false;
    enumField->_getMetaEnumFunction = func_00109CE0;
    ig_bool_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 4), true);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igGeometryMaskAttr when needed and returns a new instance made in the given memory
   pool. */
igGeometryMaskAttr* igGeometryMaskAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igGeometryMaskAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igGeometryMaskAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igGeometryMaskAttr::instantiateVtable() {
    igGeometryMaskAttr* object = new (0) igGeometryMaskAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igGeometryMaskAttr by handing its arkRegister to the meta system (0x15E780). */
void igGeometryMaskAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igGeometryMaskAttr's meta object (base
   igVisualAttribute, instance size 0x10). */
igObjectRef igGeometryMaskAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igGeometryMaskAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igGeometryMaskAttr's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igGeometryMaskAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igGeometryMaskAttr_k_mask;

/* Adds igGeometryMaskAttr's own meta-fields after the inherited ones: `_mask`. */
void igGeometryMaskAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00117A90};
    static const char* names[] = {"_mask"};
    static igMetaField** slots[] = {&igGeometryMaskAttr_k_mask};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 1);
    func_0016DF50(ig_meta_object_get_meta_field(meta, first), 0xFFFFFFFF);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Deleting destructor of the template instance igRef<igPrimLengthArray>: drops the held reference
   (the object is released when its count reaches zero) and frees the holder itself when the flags
   ask for it. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_0010A3D0);

/* Deleting destructor of the template instance igRef<igIndexArray>: drops the held reference (the
   object is released when its count reaches zero) and frees the holder itself when the flags ask
   for it. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_0010A450);

/* Deleting destructor of the template instance igRef<igVertexArray2>: drops the held reference
   (the object is released when its count reaches zero) and frees the holder itself when the flags
   ask for it. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_0010A4D0);

/* Builds a throwaway igGeometryAttr1_5 (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igGeometryAttr1_5::instantiateVtable() {
    igGeometryAttr1_5* object = new (0) igGeometryAttr1_5;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igGeometryAttr1_5 by handing its arkRegister to the meta system (0x15E780). */
void igGeometryAttr1_5::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igGeometryAttr1_5's meta object (base
   igGeometryAttr, instance size 0x34; depends on igPrimLengthArray). */
igObjectRef igGeometryAttr1_5::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igPrimLengthArray::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igGeometryAttr::arkRegister,
                                     igGeometryAttr::getStaticMeta, getClassMeta,
                                     "igGeometryAttr1_5", 0x34, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igGeometryAttr1_5's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igGeometryAttr1_5::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igGeometryAttr's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igGeometryAttr::getStaticMeta() {
    return _Meta;
}

igMetaField* igGeometryAttr1_5_k_stripLengths;

/* Adds igGeometryAttr1_5's own meta-fields after the inherited ones: `_stripLengths` (object
   references of igPrimLengthArray). */
void igGeometryAttr1_5::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_stripLengths"};
    static igMetaField** slots[] = {&igGeometryAttr1_5_k_stripLengths};
    static int offsets[] = {0x30};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 1);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igPrimLengthArray::_Meta) {
        igPrimLengthArray::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igPrimLengthArray::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igGeometryAttr when needed and returns a new instance made in the given memory pool. */
igGeometryAttr* igGeometryAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igGeometryAttr*)func_0015D620(_Meta, pool);
}

/* Registers igGeometryAttr by handing its arkRegister to the meta system (0x15E780). */
void igGeometryAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igGeometryAttr's meta object (base
   igVisualAttribute, instance size 0x30, abstract; depends on igVertexArray and igIndexArray and
   igUnsignedIntList and igVec3fList). */
igObjectRef igGeometryAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igVertexArray::registerClass, igIndexArray::registerClass, igUnsignedIntList::registerClass, igVec3fList::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(true, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igGeometryAttr", 0x30, NULL, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

/* Returns igGeometryAttr's meta object, registering the class first when it is not registered
   yet. */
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

/* Adds igGeometryAttr's own meta-fields after the inherited ones: `_vertexArray`, `_indexArray`,
   `_primType`, `_numPrims`, `_offset`, `_primLengths`, `_handle`, `_dPds`, `_dPdt` (object
   references of igVertexArray, igIndexArray, igUnsignedIntList, igVec3fList, igVec3fList). Sets
   the abstract proxy, so that instantiating igGeometryAttr makes a igGeometryAttr1_5. */
void igGeometryAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_00128E30, func_00117A90, func_00117A90, func_0011EDB0, func_001252B0, func_0011EDB0, func_0011EDB0};
    static const char* names[] = {"_vertexArray", "_indexArray", "_primType", "_numPrims", "_offset", "_primLengths", "_handle", "_dPds", "_dPdt"};
    static igMetaField** slots[] = {&igGeometryAttr_k_vertexArray, &igGeometryAttr_k_indexArray, &igGeometryAttr_k_primType, &igGeometryAttr_k_numPrims, &igGeometryAttr_k_offset, &igGeometryAttr_k_primLengths, &igGeometryAttr_k_handle, &igGeometryAttr_k_dPds, &igGeometryAttr_k_dPdt};
    static int offsets[] = {0xC, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;
    igEnumMetaField* enumField;

    ig_meta_object_append_meta_fields(meta, factories, 9);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igVertexArray::_Meta) {
        igVertexArray::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVertexArray::_Meta;
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 1);
    if (!igIndexArray::_Meta) {
        igIndexArray::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igIndexArray::_Meta;
    enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 2);
    static int defaultValue1 = 0;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue1);
    enumField->_getMetaEnumFunction = func_00191870;
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 5);
    if (!igUnsignedIntList::_Meta) {
        igUnsignedIntList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igUnsignedIntList::_Meta;
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 7);
    if (!igVec3fList::_Meta) {
        igVec3fList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVec3fList::_Meta;
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 8);
    if (!igVec3fList::_Meta) {
        igVec3fList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igVec3fList::_Meta;
    func_0015DBF0(meta, names, slots, offsets, first);
    _Meta->_abstractProxy = igGeometryAttr1_5::getClassMeta;
}

/* Registers igGenericAttrDefaultManager when needed and returns a new instance made in the given
   memory pool. */
igGenericAttrDefaultManager* igGenericAttrDefaultManager::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igGenericAttrDefaultManager*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igGenericAttrDefaultManager (no pool), reads its vtable pointer at the
   core's vtable-pointer offset, deletes the object and returns the vtable. */
void* igGenericAttrDefaultManager::instantiateVtable() {
    igGenericAttrDefaultManager* object = new (0) igGenericAttrDefaultManager;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igGenericAttrDefaultManager by handing its arkRegister to the meta system (0x15E780). */
void igGenericAttrDefaultManager::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igGenericAttrDefaultManager's meta object
   (base igAttrDefaultManager, instance size 0x8). */
igObjectRef igGenericAttrDefaultManager::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igAttrDefaultManager::arkRegister,
                                     igAttrDefaultManager::getStaticMeta, getClassMeta,
                                     "igGenericAttrDefaultManager", 0x8, instantiateVtable, NULL,
                                     NULL, NULL, NULL);
    return list;
}

/* Returns igGenericAttrDefaultManager's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igGenericAttrDefaultManager::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igFogStateAttr when needed and returns a new instance made in the given memory pool. */
igFogStateAttr* igFogStateAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igFogStateAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igFogStateAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igFogStateAttr::instantiateVtable() {
    igFogStateAttr* object = new (0) igFogStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igFogStateAttr by handing its arkRegister to the meta system (0x15E780). */
void igFogStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igFogStateAttr's meta object (base
   igVisualAttribute, instance size 0x10). */
igObjectRef igFogStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igFogStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igFogStateAttr's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igFogStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igFogStateAttr_k_enabled;

/* Adds igFogStateAttr's own meta-fields after the inherited ones: `_enabled`. */
void igFogStateAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10};
    static const char* names[] = {"_enabled"};
    static igMetaField** slots[] = {&igFogStateAttr_k_enabled};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igFogAttr when needed and returns a new instance made in the given memory pool. */
igFogAttr* igFogAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igFogAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igFogAttr (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igFogAttr::instantiateVtable() {
    igFogAttr* object = new (0) igFogAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igFogAttr by handing its arkRegister to the meta system (0x15E780). */
void igFogAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igFogAttr's meta object (base
   igVisualAttribute, instance size 0x2C). */
igObjectRef igFogAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta, "igFogAttr",
                                     0x2C, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igFogAttr's meta object, registering the class first when it is not registered yet. */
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

/* Adds igFogAttr's own meta-fields after the inherited ones: `_mode`, `_nearVal`, `_farVal`,
   `_density`, `_color`. */
void igFogAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00128E30, ig_float_meta_field_instantiate_from_pool, ig_float_meta_field_instantiate_from_pool, ig_float_meta_field_instantiate_from_pool, (igMetaFieldFactory)igVec4fMetaField::instantiateFromPool};
    static const char* names[] = {"_mode", "_nearVal", "_farVal", "_density", "_color"};
    static igMetaField** slots[] = {&igFogAttr_k_mode, &igFogAttr_k_nearVal, &igFogAttr_k_farVal, &igFogAttr_k_density, &igFogAttr_k_color};
    static int offsets[] = {0xC, 0x10, 0x14, 0x18, 0x1C};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igEnumMetaField* enumField;
    igMetaField* baseField;

    ig_meta_object_append_meta_fields(meta, factories, 5);
    enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first);
    static int defaultValue1 = 2;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue1);
    enumField->_getMetaEnumFunction = func_00191330;
    ig_float_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 2), 1000.0f);
    baseField = ig_meta_object_get_meta_field(meta, first + 4);
    igVec4f defaultValue2;
    defaultValue2.x = 0.0f;
    defaultValue2.y = 0.0f;
    defaultValue2.z = 0.0f;
    defaultValue2.w = 1.0f;
    func_001D7E90(baseField, &defaultValue2);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Builds a throwaway igDisplayListAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igDisplayListAttr::instantiateVtable() {
    igDisplayListAttr* object = new (0) igDisplayListAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igDisplayListAttr by handing its arkRegister to the meta system (0x15E780). */
void igDisplayListAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igDisplayListAttr's meta object (base
   igAttr, instance size 0x10; depends on igNonRefCountedAttrList). */
igObjectRef igDisplayListAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igNonRefCountedAttrList::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igAttr::arkRegister, igAttr::getStaticMeta,
                                     getClassMeta, "igDisplayListAttr", 0x10, instantiateVtable,
                                     NULL, arkRegisterFields, NULL, dependencies);
    return list;
}

/* Returns igDisplayListAttr's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igDisplayListAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igDisplayListAttr_k_contents;

/* Adds igDisplayListAttr's own meta-fields after the inherited ones: `_contents` (object
   references of igNonRefCountedAttrList). */
void igDisplayListAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0};
    static const char* names[] = {"_contents"};
    static igMetaField** slots[] = {&igDisplayListAttr_k_contents};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 1);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igNonRefCountedAttrList::_Meta) {
        igNonRefCountedAttrList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igNonRefCountedAttrList::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igDepthWriteStateAttr when needed and returns a new instance made in the given memory
   pool. */
igDepthWriteStateAttr* igDepthWriteStateAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDepthWriteStateAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igDepthWriteStateAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igDepthWriteStateAttr::instantiateVtable() {
    igDepthWriteStateAttr* object = new (0) igDepthWriteStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igDepthWriteStateAttr by handing its arkRegister to the meta system (0x15E780). */
void igDepthWriteStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igDepthWriteStateAttr's meta object (base
   igVisualAttribute, instance size 0x10). */
igObjectRef igDepthWriteStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igDepthWriteStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igDepthWriteStateAttr's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igDepthWriteStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igDepthWriteStateAttr_k_enabled;

/* Adds igDepthWriteStateAttr's own meta-fields after the inherited ones: `_enabled`. */
void igDepthWriteStateAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10};
    static const char* names[] = {"_enabled"};
    static igMetaField** slots[] = {&igDepthWriteStateAttr_k_enabled};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 1);
    ig_bool_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first), true);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igDepthStateAttr when needed and returns a new instance made in the given memory
   pool. */
igDepthStateAttr* igDepthStateAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igDepthStateAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igDepthStateAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igDepthStateAttr::instantiateVtable() {
    igDepthStateAttr* object = new (0) igDepthStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igDepthStateAttr by handing its arkRegister to the meta system (0x15E780). */
void igDepthStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igDepthStateAttr's meta object (base
   igVisualAttribute, instance size 0x10). */
igObjectRef igDepthStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igDepthStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igDepthStateAttr's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igDepthStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igDepthStateAttr_k_enabled;

/* Adds igDepthStateAttr's own meta-fields after the inherited ones: `_enabled`. */
void igDepthStateAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10};
    static const char* names[] = {"_enabled"};
    static igMetaField** slots[] = {&igDepthStateAttr_k_enabled};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 1);
    ig_bool_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first), true);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igCullFaceAttr when needed and returns a new instance made in the given memory pool. */
igCullFaceAttr* igCullFaceAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igCullFaceAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igCullFaceAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igCullFaceAttr::instantiateVtable() {
    igCullFaceAttr* object = new (0) igCullFaceAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igCullFaceAttr by handing its arkRegister to the meta system (0x15E780). */
void igCullFaceAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igCullFaceAttr's meta object (base
   igVisualAttribute, instance size 0x14). */
igObjectRef igCullFaceAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igCullFaceAttr", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igCullFaceAttr's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igCullFaceAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igCullFaceAttr_k_enabled;
igMetaField* igCullFaceAttr_k_mode;

/* Adds igCullFaceAttr's own meta-fields after the inherited ones: `_enabled`, `_mode`. */
void igCullFaceAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10, func_00128E30};
    static const char* names[] = {"_enabled", "_mode"};
    static igMetaField** slots[] = {&igCullFaceAttr_k_enabled, &igCullFaceAttr_k_mode};
    static int offsets[] = {0xC, 0x10};
    static int modeDefault = 0;
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igEnumMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 2);
    field = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 1);
    ig_enum_meta_field_set_default_value(field, &modeDefault);
    field->_getMetaEnumFunction = func_00191390;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igColorMaskAttr when needed and returns a new instance made in the given memory pool. */
igColorMaskAttr* igColorMaskAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igColorMaskAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igColorMaskAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igColorMaskAttr::instantiateVtable() {
    igColorMaskAttr* object = new (0) igColorMaskAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igColorMaskAttr by handing its arkRegister to the meta system (0x15E780). */
void igColorMaskAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igColorMaskAttr's meta object (base
   igVisualAttribute, instance size 0x14). */
igObjectRef igColorMaskAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igColorMaskAttr", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igColorMaskAttr's meta object, registering the class first when it is not registered
   yet. */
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

/* Adds igColorMaskAttr's own meta-fields after the inherited ones: `_red`, `_green`, `_blue`,
   `_alpha`, `_unused`. */
void igColorMaskAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10, func_0012FF10, func_0012FF10, func_0012FF10, func_00117A90};
    static const char* names[] = {"_red", "_green", "_blue", "_alpha", "_unused"};
    static igMetaField** slots[] = {&igColorMaskAttr_k_red, &igColorMaskAttr_k_green, &igColorMaskAttr_k_blue, &igColorMaskAttr_k_alpha, &igColorMaskAttr_k_unused};
    static int offsets[] = {0xC, 0xD, 0xE, 0xF, 0x10};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 5);
    ig_bool_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first), true);
    ig_bool_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 1), true);
    ig_bool_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 2), true);
    ig_bool_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first + 3), true);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igColorAttr when needed and returns a new instance made in the given memory pool. */
igColorAttr* igColorAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igColorAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igColorAttr (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igColorAttr::instantiateVtable() {
    igColorAttr* object = new (0) igColorAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igColorAttr by handing its arkRegister to the meta system (0x15E780). */
void igColorAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igColorAttr's meta object (base
   igVisualAttribute, instance size 0x20). */
igObjectRef igColorAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta, "igColorAttr",
                                     0x20, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igColorAttr's meta object, registering the class first when it is not registered yet. */
igMetaObject* igColorAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igColorAttr_k_color;
igMetaField* igColorAttr_k_colorPacked;

/* Adds igColorAttr's own meta-fields after the inherited ones: `_color`, `_colorPacked`. */
void igColorAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {(igMetaFieldFactory)igVec4fMetaField::instantiateFromPool, func_00117A90};
    static const char* names[] = {"_color", "_colorPacked"};
    static igMetaField** slots[] = {&igColorAttr_k_color, &igColorAttr_k_colorPacked};
    static int offsets[] = {0xC, 0x1C};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 2);
    {
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first);
    igVec4f defaultValue1;
    defaultValue1.x = 1.0f;
    defaultValue1.y = 1.0f;
    defaultValue1.z = 1.0f;
    defaultValue1.w = 1.0f;
    func_001D7E90(baseField, &defaultValue1);
    baseField->_invarianceFunction = (void*)colorInvariance;
    }
    {
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first + 1);
    func_0016DF50(baseField, 0xFFFFFFFF);
    baseField->_persistent = false;
    }
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Builds a throwaway igClippingStateAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igClippingStateAttr::instantiateVtable() {
    igClippingStateAttr* object = new (0) igClippingStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igClippingStateAttr by handing its arkRegister to the meta system (0x15E780). */
void igClippingStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igClippingStateAttr's meta object (base
   igVisualAttribute, instance size 0x10). */
igObjectRef igClippingStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igClippingStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igClippingStateAttr's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igClippingStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igClippingStateAttr_k_enabled;

/* Adds igClippingStateAttr's own meta-fields after the inherited ones: `_enabled`. */
void igClippingStateAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10};
    static const char* names[] = {"_enabled"};
    static igMetaField** slots[] = {&igClippingStateAttr_k_enabled};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 1);
    ig_bool_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, first), true);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Builds a throwaway igClearAttr (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igClearAttr::instantiateVtable() {
    igClearAttr* object = new (0) igClearAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igClearAttr by handing its arkRegister to the meta system (0x15E780). */
void igClearAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igClearAttr's meta object (base
   igVisualAttribute, instance size 0x48). */
igObjectRef igClearAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta, "igClearAttr",
                                     0x48, instantiateVtable, NULL, arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igClearAttr's meta object, registering the class first when it is not registered yet. */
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

/* Adds igClearAttr's own meta-fields after the inherited ones: `_clearMode`, `_color`, `_accum`,
   `_depth`, `_stencil`, `_colorPacked`, `_depthF`. */
void igClearAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00117A90, (igMetaFieldFactory)igVec4fMetaField::instantiateFromPool, (igMetaFieldFactory)igVec4fMetaField::instantiateFromPool, (igMetaFieldFactory)igDoubleMetaField::instantiateFromPool, func_00117A90, func_00117A90, ig_float_meta_field_instantiate_from_pool};
    static const char* names[] = {"_clearMode", "_color", "_accum", "_depth", "_stencil", "_colorPacked", "_depthF"};
    static igMetaField** slots[] = {&igClearAttr_k_clearMode, &igClearAttr_k_color, &igClearAttr_k_accum, &igClearAttr_k_depth, &igClearAttr_k_stencil, &igClearAttr_k_colorPacked, &igClearAttr_k_depthF};
    static int offsets[] = {0xC, 0x10, 0x20, 0x30, 0x38, 0x3C, 0x40};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 7);
    {
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first + 1);
    igVec4f defaultValue1;
    defaultValue1.x = 0.0f;
    defaultValue1.y = 0.0f;
    defaultValue1.z = 0.0f;
    defaultValue1.w = 1.0f;
    func_001D7E90(baseField, &defaultValue1);
    }
    {
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first + 2);
    igVec4f defaultValue2;
    defaultValue2.x = 0.0f;
    defaultValue2.y = 0.0f;
    defaultValue2.z = 0.0f;
    defaultValue2.w = 0.0f;
    func_001D7E90(baseField, &defaultValue2);
    }
    {
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first + 3);
    func_0013C700(baseField, 1.0);
    }
    {
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first + 5);
    func_0016DF50(baseField, 0xFFFFFFFF);
    baseField->_persistent = false;
    }
    {
    igMetaField* baseField = ig_meta_object_get_meta_field(meta, first + 6);
    ig_float_meta_field_set_default_value(baseField, 1.0f);
    baseField->_persistent = false;
    }
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igBlendStateAttr when needed and returns a new instance made in the given memory
   pool. */
igBlendStateAttr* igBlendStateAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igBlendStateAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igBlendStateAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igBlendStateAttr::instantiateVtable() {
    igBlendStateAttr* object = new (0) igBlendStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igBlendStateAttr by handing its arkRegister to the meta system (0x15E780). */
void igBlendStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igBlendStateAttr's meta object (base
   igVisualAttribute, instance size 0x10). */
igObjectRef igBlendStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igBlendStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igBlendStateAttr's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igBlendStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igBlendStateAttr_k_enabled;

/* Adds igBlendStateAttr's own meta-fields after the inherited ones: `_enabled`. */
void igBlendStateAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10};
    static const char* names[] = {"_enabled"};
    static igMetaField** slots[] = {&igBlendStateAttr_k_enabled};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Builds a throwaway igBlendMatrixPaletteAttrList (no pool), reads its vtable pointer at the
   core's vtable-pointer offset, deletes the object and returns the vtable. */
void* igBlendMatrixPaletteAttrList::instantiateVtable() {
    igBlendMatrixPaletteAttrList* object = new (0) igBlendMatrixPaletteAttrList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igBlendMatrixPaletteAttrList by handing its arkRegister to the meta system
   (0x15E780). */
void igBlendMatrixPaletteAttrList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igBlendMatrixPaletteAttrList's meta
   object (base igObjectList, instance size 0x14; depends on igBlendMatrixPaletteAttr). */
igObjectRef igBlendMatrixPaletteAttrList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igBlendMatrixPaletteAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igBlendMatrixPaletteAttrList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}

/* Returns igBlendMatrixPaletteAttrList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igBlendMatrixPaletteAttrList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igBlendMatrixPaletteAttr when needed and returns a new instance made in the given
   memory pool. */
igBlendMatrixPaletteAttr* igBlendMatrixPaletteAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igBlendMatrixPaletteAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igBlendMatrixPaletteAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igBlendMatrixPaletteAttr::instantiateVtable() {
    igBlendMatrixPaletteAttr* object = new (0) igBlendMatrixPaletteAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igBlendMatrixPaletteAttr by handing its arkRegister to the meta system (0x15E780). */
void igBlendMatrixPaletteAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igBlendMatrixPaletteAttr's meta object
   (base igVisualAttribute, instance size 0x1C). */
igObjectRef igBlendMatrixPaletteAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igBlendMatrixPaletteAttr", 0x1C, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igBlendMatrixPaletteAttr's meta object, registering the class first when it is not
   registered yet. */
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

/* Adds igBlendMatrixPaletteAttr's own meta-fields after the inherited ones: `_matrixCache`,
   `_matrixIndices`, `_currentMatrixCount`, `_capacity`. */
void igBlendMatrixPaletteAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00121250, func_00121250, func_00117A90, func_00117A90};
    static const char* names[] = {"_matrixCache", "_matrixIndices", "_currentMatrixCount", "_capacity"};
    static igMetaField** slots[] = {&igBlendMatrixPaletteAttr_k_matrixCache, &igBlendMatrixPaletteAttr_k_matrixIndices, &igBlendMatrixPaletteAttr_k_currentMatrixCount, &igBlendMatrixPaletteAttr_k_capacity};
    static int offsets[] = {0xC, 0x10, 0x14, 0x18};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 4);
    {
        igMemoryRefMetaField* memField = (igMemoryRefMetaField*)ig_meta_object_get_meta_field(meta, first);
        if (!D_00472648) {
            igMatrix44fMetaField::registerClass();
        }
        memField->_memType = D_00472648;
        memField->_destruct = true;
        memField->_releaseOnCopy = true;
        memField->_releaseOnReset = true;
    }
    {
        igMemoryRefMetaField* memField = (igMemoryRefMetaField*)ig_meta_object_get_meta_field(meta, first + 1);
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

/* Registers igBlendMatricesAttr when needed and returns a new instance made in the given memory
   pool. */
igBlendMatricesAttr* igBlendMatricesAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igBlendMatricesAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igBlendMatricesAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igBlendMatricesAttr::instantiateVtable() {
    igBlendMatricesAttr* object = new (0) igBlendMatricesAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igBlendMatricesAttr by handing its arkRegister to the meta system (0x15E780). */
void igBlendMatricesAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igBlendMatricesAttr's meta object (base
   igVisualAttribute, instance size 0x18). */
igObjectRef igBlendMatricesAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igBlendMatricesAttr", 0x18, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igBlendMatricesAttr's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igBlendMatricesAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igBlendMatricesAttr_k_matrixCache;
igMetaField* igBlendMatricesAttr_k_currentMatrixCount;
igMetaField* igBlendMatricesAttr_k_matrixCacheCapacity;

/* Adds igBlendMatricesAttr's own meta-fields after the inherited ones: `_matrixCache`,
   `_currentMatrixCount`, `_matrixCacheCapacity`. */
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
    int first = ig_meta_object_get_meta_field_count(meta);
    igMemoryRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 3);
    field = (igMemoryRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!D_00472648) {
        igMatrix44fMetaField::registerClass();
    }
    field->_memType = D_00472648;
    field->_destruct = true;
    field->_releaseOnCopy = true;
    field->_releaseOnReset = true;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igBlendFunctionAttr when needed and returns a new instance made in the given memory
   pool. */
igBlendFunctionAttr* igBlendFunctionAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igBlendFunctionAttr*)func_0015D620(_Meta, pool);
}

#ifdef NON_MATCHING
/* Builds a throwaway igBlendFunctionAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igBlendFunctionAttr::instantiateVtable() {
    igBlendFunctionAttr* object = new (0) igBlendFunctionAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}
#else
/* Builds a throwaway igBlendFunctionAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igBlendFunctionAttr::instantiateVtable() {
    igBlendFunctionAttr* object = new (0) igBlendFunctionAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}
#endif

/* Registers igBlendFunctionAttr by handing its arkRegister to the meta system (0x15E780). */
void igBlendFunctionAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igBlendFunctionAttr's meta object (base
   igVisualAttribute, instance size 0x24; depends on igBlendEquationExt). */
igObjectRef igBlendFunctionAttr::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igBlendEquationExt::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister, igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igBlendFunctionAttr", 0x24, instantiateVtable, NULL, arkRegisterFields, NULL,
                                     dependencies);
    return list;
}

/* Returns igBlendFunctionAttr's meta object, registering the class first when it is not
   registered yet. */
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

/* Adds igBlendFunctionAttr's own meta-fields after the inherited ones: `_src`, `_dst`, `_eq`,
   `_blendEquationExt`, `_blendConstant`, `_blendStage`, `_blendConstantFloat` (object references
   of igBlendEquationExt). */
void igBlendFunctionAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00128E30, func_00128E30, func_00128E30, func_0011EDB0, (igMetaFieldFactory)igUnsignedCharMetaField::instantiateFromPool, func_0011B460, ig_float_meta_field_instantiate_from_pool};
    static const char* names[] = {"_src", "_dst", "_eq", "_blendEquationExt", "_blendConstant", "_blendStage", "_blendConstantFloat"};
    static igMetaField** slots[] = {&igBlendFunctionAttr_k_src, &igBlendFunctionAttr_k_dst, &igBlendFunctionAttr_k_eq, &igBlendFunctionAttr_k_blendEquationExt, &igBlendFunctionAttr_k_blendConstant, &igBlendFunctionAttr_k_blendStage, &igBlendFunctionAttr_k_blendConstantFloat};
    static int offsets[] = {0xC, 0x10, 0x14, 0x18, 0x1C, 0x1E, 0x20};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igEnumMetaField* enumField;
    igObjectRefMetaField* field;
    igMetaField* baseField;

    ig_meta_object_append_meta_fields(meta, factories, 7);
    enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first);
    static int defaultValue1 = 4;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue1);
    enumField->_getMetaEnumFunction = func_001914B0;
    enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 1);
    static int defaultValue2 = 5;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue2);
    enumField->_getMetaEnumFunction = func_001914B0;
    enumField = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first + 2);
    static int defaultValue3 = 0;
    ig_enum_meta_field_set_default_value(enumField, &defaultValue3);
    enumField->_getMetaEnumFunction = func_00134EA0;
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 3);
    if (!igBlendEquationExt::_Meta) {
        igBlendEquationExt::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igBlendEquationExt::_Meta;
    field->_deepCopyMethod = 1;
    field->_shallowCopyMethod = 1;
    field->_isAlikeShallowMethod = 3;
    baseField = ig_meta_object_get_meta_field(meta, first + 4);
    func_0016DD70(baseField, 0);
    baseField = ig_meta_object_get_meta_field(meta, first + 5);
    baseField->_invarianceFunction = (void*)blendStageInvariance;
    baseField = ig_meta_object_get_meta_field(meta, first + 6);
    ig_float_meta_field_set_default_value(baseField, 0.0f);
    baseField->_persistent = false;
    baseField->_invarianceFunction = (void*)blendConstantFloatInvariance;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Builds a throwaway igTextureList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igTextureList::instantiateVtable() {
    igTextureList* object = new (0) igTextureList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igTextureList by handing its arkRegister to the meta system (0x15E780). */
void igTextureList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igTextureList's meta object (base
   igObjectList, instance size 0x14; depends on igTextureAttr). */
igObjectRef igTextureList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igTextureAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igTextureList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

/* Returns igTextureList's meta object, registering the class first when it is not registered yet. */
igMetaObject* igTextureList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igGeometryAttrList when needed and returns a new instance made in the given memory
   pool. */
igGeometryAttrList* igGeometryAttrList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igGeometryAttrList*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igGeometryAttrList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igGeometryAttrList::instantiateVtable() {
    igGeometryAttrList* object = new (0) igGeometryAttrList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igGeometryAttrList by handing its arkRegister to the meta system (0x15E780). */
void igGeometryAttrList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igGeometryAttrList's meta object (base
   igObjectList, instance size 0x14; depends on igGeometryAttr). */
igObjectRef igGeometryAttrList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igGeometryAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igGeometryAttrList", 0x14, instantiateVtable, NULL, NULL,
                                     NULL, dependencies);
    return list;
}

/* Returns igGeometryAttrList's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igGeometryAttrList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igAttrPool when needed and returns a new instance made in the given memory pool. */
igAttrPool* igAttrPool::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAttrPool*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igAttrPool (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igAttrPool::instantiateVtable() {
    igAttrPool* object = new (0) igAttrPool;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAttrPool by handing its arkRegister to the meta system (0x15E780). */
void igAttrPool::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAttrPool's meta object (base igObject,
   instance size 0x14; depends on igMetaObjectList and igAttrListList). */
igObjectRef igAttrPool::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igMetaObjectList::registerClass, igAttrListList::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igAttrPool", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, func_0010E2C0, dependencies);
    return list;
}

/* Returns igAttrPool's meta object, registering the class first when it is not registered yet. */
igMetaObject* igAttrPool::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igAttrPool_k_metaList;
igMetaField* igAttrPool_k_nonSharableMetaList;
igMetaField* igAttrPool_k_attributeList;

/* Adds igAttrPool's own meta-fields after the inherited ones: `_metaList`,
   `_nonSharableMetaList`, `_attributeList` (object references of igMetaObjectList,
   igMetaObjectList, igAttrListList). */
void igAttrPool::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011EDB0, func_0011EDB0, func_0011EDB0};
    static const char* names[] = {"_metaList", "_nonSharableMetaList", "_attributeList"};
    static igMetaField** slots[] = {&igAttrPool_k_metaList, &igAttrPool_k_nonSharableMetaList, &igAttrPool_k_attributeList};
    static int offsets[] = {0x8, 0xC, 0x10};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igObjectRefMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 3);
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first);
    if (!igMetaObjectList::_Meta) {
        igMetaObjectList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igMetaObjectList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 1);
    if (!igMetaObjectList::_Meta) {
        igMetaObjectList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igMetaObjectList::_Meta;
    field->_construct = true;
    field = (igObjectRefMetaField*)ig_meta_object_get_meta_field(meta, first + 2);
    if (!igAttrListList::_Meta) {
        igAttrListList::_Meta = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = igAttrListList::_Meta;
    field->_construct = true;
    func_0015DBF0(meta, names, slots, offsets, first);
    func_0015E080(func_0010E2D0);
}

/* igAttrPool's arkRegister hook: runs 0x10FC10, which is empty. */
void func_0010E2C0() {
    func_0010FC10();
}

/* Queued on the ark core by igAttrPool's arkRegisterFields (0x15E080): runs 0x10FBB0, which drops
   the shared attribute pool. */
void func_0010E2D0() {
    func_0010FBB0();
}

/* Registers igAttrDefaultManager by handing its arkRegister to the meta system (0x15E780). */
void igAttrDefaultManager::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAttrDefaultManager's meta object (base
   igObject, instance size 0x8, abstract). */
igObjectRef igAttrDefaultManager::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igAttrDefaultManager", 0x8, NULL, NULL, NULL, NULL, NULL);
    return list;
}

/* Returns igAttrDefaultManager's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igAttrDefaultManager::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igAttrListList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igAttrListList::instantiateVtable() {
    igAttrListList* object = new (0) igAttrListList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAttrListList by handing its arkRegister to the meta system (0x15E780). */
void igAttrListList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAttrListList's meta object (base
   igObjectList, instance size 0x14; depends on igAttrList). */
igObjectRef igAttrListList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAttrList::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igAttrListList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

/* Returns igAttrListList's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igAttrListList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Builds a throwaway igNonRefCountedAttrList (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igNonRefCountedAttrList::instantiateVtable() {
    igNonRefCountedAttrList* object = new (0) igNonRefCountedAttrList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igNonRefCountedAttrList by handing its arkRegister to the meta system (0x15E780). */
void igNonRefCountedAttrList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igNonRefCountedAttrList's meta object
   (base igNonRefCountedObjectList, instance size 0x14; depends on igAttr). */
igObjectRef igNonRefCountedAttrList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igNonRefCountedObjectList::arkRegister,
                                     igNonRefCountedObjectList::getStaticMeta, getClassMeta,
                                     "igNonRefCountedAttrList", 0x14, instantiateVtable, NULL,
                                     NULL, NULL, dependencies);
    return list;
}

/* Returns igNonRefCountedAttrList's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igNonRefCountedAttrList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Returns igNonRefCountedObjectList's meta object as it is, without registering (for subclasses'
   arkRegister). */
igMetaObject* igNonRefCountedObjectList::getStaticMeta() {
    return _Meta;
}

/* Registers igAttrList when needed and returns a new instance made in the given memory pool. */
igAttrList* igAttrList::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAttrList*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igAttrList (no pool), reads its vtable pointer at the core's vtable-pointer
   offset, deletes the object and returns the vtable. */
void* igAttrList::instantiateVtable() {
    igAttrList* object = new (0) igAttrList;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAttrList by handing its arkRegister to the meta system (0x15E780). */
void igAttrList::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAttrList's meta object (base
   igObjectList, instance size 0x14; depends on igAttr). */
igObjectRef igAttrList::arkRegister() {
    static igRegisterClassFunction dependencies[] = {igAttr::registerClass, NULL};
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, ig_object_list_ark_register, ig_object_list_get_static_meta, getClassMeta,
                                     "igAttrList", 0x14, instantiateVtable, NULL, NULL, NULL,
                                     dependencies);
    return list;
}

/* Returns igAttrList's meta object, registering the class first when it is not registered yet. */
igMetaObject* igAttrList::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

/* Registers igAttr by handing its arkRegister to the meta system (0x15E780). */
void igAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAttr's meta object (base igObject,
   instance size 0xC, abstract). */
igObjectRef igAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(true, &_Meta, func_0015F280, ig_object_get_static_meta, getClassMeta,
                                     "igAttr", 0xC, NULL, NULL, arkRegisterFields, func_0010EBE0,
                                     NULL);
    return list;
}

/* Returns igAttr's meta object, registering the class first when it is not registered yet. */
igMetaObject* igAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igAttr_k_cachedUnitID;
igMetaField* igAttr_k_cachedAttrIndex;

/* Adds igAttr's own meta-fields after the inherited ones: `_cachedUnitID`, `_cachedAttrIndex`. */
void igAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0011B460, func_0011B460};
    static const char* names[] = {"_cachedUnitID", "_cachedAttrIndex"};
    static igMetaField** slots[] = {&igAttr_k_cachedUnitID, &igAttr_k_cachedAttrIndex};
    static int offsets[] = {0xA, 0x8};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 2);
    field = ig_meta_object_get_meta_field(meta, first + 1);
    func_00169EA0(field, -1);
    field->_persistent = false;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* igAttr's arkRegister hook: runs the empty 0x10F290, then 0x10F340 over every meta object, which
   numbers the attribute classes. */
void func_0010EBE0() {
    func_0010F290();
    func_0015E090(func_0010F340);
}

/* Registers igAlphaStateAttr when needed and returns a new instance made in the given memory
   pool. */
igAlphaStateAttr* igAlphaStateAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAlphaStateAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igAlphaStateAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igAlphaStateAttr::instantiateVtable() {
    igAlphaStateAttr* object = new (0) igAlphaStateAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAlphaStateAttr by handing its arkRegister to the meta system (0x15E780). */
void igAlphaStateAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAlphaStateAttr's meta object (base
   igVisualAttribute, instance size 0x10). */
igObjectRef igAlphaStateAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igAlphaStateAttr", 0x10, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igAlphaStateAttr's meta object, registering the class first when it is not registered
   yet. */
igMetaObject* igAlphaStateAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igAlphaStateAttr_k_enabled;

/* Adds igAlphaStateAttr's own meta-fields after the inherited ones: `_enabled`. */
void igAlphaStateAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_0012FF10};
    static const char* names[] = {"_enabled"};
    static igMetaField** slots[] = {&igAlphaStateAttr_k_enabled};
    static int offsets[] = {0xC};
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);

    ig_meta_object_append_meta_fields(meta, factories, 1);
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Registers igAlphaFunctionAttr when needed and returns a new instance made in the given memory
   pool. */
igAlphaFunctionAttr* igAlphaFunctionAttr::instantiateFromPool(igMemoryPool* pool) {
    registerClass();
    return (igAlphaFunctionAttr*)func_0015D620(_Meta, pool);
}

/* Builds a throwaway igAlphaFunctionAttr (no pool), reads its vtable pointer at the core's
   vtable-pointer offset, deletes the object and returns the vtable. */
void* igAlphaFunctionAttr::instantiateVtable() {
    igAlphaFunctionAttr* object = new (0) igAlphaFunctionAttr;
    void* vtable = *(void**)((char*)object + D_00470908->_vTablePointerOffset);
    delete object;
    return vtable;
}

/* Registers igAlphaFunctionAttr by handing its arkRegister to the meta system (0x15E780). */
void igAlphaFunctionAttr::registerClass() {
    func_0015E780(arkRegister);
}

/* Runs the file's module init, then creates and returns igAlphaFunctionAttr's meta object (base
   igVisualAttribute, instance size 0x14). */
igObjectRef igAlphaFunctionAttr::arkRegister() {
    func_001027D0();
    igObjectRef list = func_0015E830(false, &_Meta, igVisualAttribute::arkRegister,
                                     igVisualAttribute::getStaticMeta, getClassMeta,
                                     "igAlphaFunctionAttr", 0x14, instantiateVtable, NULL,
                                     arkRegisterFields, NULL, NULL);
    return list;
}

/* Returns igAlphaFunctionAttr's meta object, registering the class first when it is not
   registered yet. */
igMetaObject* igAlphaFunctionAttr::getClassMeta() {
    if (!_Meta || !_Meta->isRegistered()) {
        registerClass();
    }
    return _Meta;
}

igMetaField* igAlphaFunctionAttr_k_func;
igMetaField* igAlphaFunctionAttr_k_refValue;

/* Adds igAlphaFunctionAttr's own meta-fields after the inherited ones: `_func`, `_refValue`. */
void igAlphaFunctionAttr::arkRegisterFields() {
    static igMetaFieldFactory factories[] = {func_00128E30, ig_float_meta_field_instantiate_from_pool};
    static const char* names[] = {"_func", "_refValue"};
    static igMetaField** slots[] = {&igAlphaFunctionAttr_k_func, &igAlphaFunctionAttr_k_refValue};
    static int offsets[] = {0xC, 0x10};
    static int funcDefault = 6;
    igMetaObject* meta = _Meta;
    int first = ig_meta_object_get_meta_field_count(meta);
    igEnumMetaField* field;

    ig_meta_object_append_meta_fields(meta, factories, 2);
    field = (igEnumMetaField*)ig_meta_object_get_meta_field(meta, first);
    ig_enum_meta_field_set_default_value(field, &funcDefault);
    field->_getMetaEnumFunction = func_00191450;
    func_0015DBF0(meta, names, slots, offsets, first);
}

/* Slot 0x58 (apply): hands `_func` and `_refValue` to the visual context (igPsx2VisualContext's
   setters, called directly). */
void igAlphaFunctionAttr::apply(igVisualContext* context) {
    setAlphaFunc__19igPsx2VisualContextF21IG_GFX_ALPHA_FUNCTION(context, _func);
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setAlphaVal(_refValue);
}

/* Slot 0x60 (readFromContext): reads the context's current state back through `setFunc` and
   `setRefValue`. */
void igAlphaFunctionAttr::readFromContext(igVisualContext* context) {
    setFunc(context->getAlphaFunc());
    setRefValue(context->getAlphaVal());
}

/* Stores `_refValue`; the next apply (slot 0x58) hands it to the visual context. */
void igAlphaFunctionAttr::setRefValue(float refValue) {
    _refValue = refValue;
}

/* Stores `_func`; the next apply (slot 0x58) hands it to the visual context. */
void igAlphaFunctionAttr::setFunc(IG_GFX_ALPHA_FUNCTION func) {
    _func = func;
}

/* Slot 0x58 (apply): hands `_enabled` to the visual context (igPsx2VisualContext's setters,
   called directly). */
void igAlphaStateAttr::apply(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setAlphaEnable(_enabled);
}

/* Slot 0x60 (readFromContext): reads the context's current state back through `setEnabled`. */
void igAlphaStateAttr::readFromContext(igVisualContext* context) {
    setEnabled(context->getAlphaEnable());
}

/* Stores `_enabled`; the next apply (slot 0x58) hands it to the visual context. */
void igAlphaStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

/* Empty (called from igAttr's arkRegister hook). */
void func_0010F290() {
}

/* Slot 0x5C: stores the texture or matrix unit the attribute applies to (`_cachedUnitID`). */
void igAttr::setCachedUnitID(short unitID) {
    _cachedUnitID = unitID;
}

/* Slot 0x40: igObject's 0x40, then clears `_cachedUnitID` and copies the class's attribute index
   (meta `_id`) into `_cachedAttrIndex`. */
void igAttr::readFilePostProcess() {
    igObject::readFilePostProcess();
    _cachedUnitID = 0;
    _cachedAttrIndex = getMeta()->_id;
}

/* Slot 0x50: returns igAttr's meta object. */
igMetaObject* igAttr::getMeta() {
    return _Meta;
}

/* Slot 0x30: igObject's 0x30, then copies the class's attribute index (meta `_id`) into
   `_cachedAttrIndex`. */
void igAttr::resetFields(bool reset) {
    igObject::resetFields(reset);
    _cachedAttrIndex = getMeta()->_id;
}

/* Gives a non-abstract class derived from igAttr the next attribute index (the counter at
   D_0046E804) in its meta `_id`; other classes are left alone. */
extern "C" void func_0010F340(igMetaObject* meta) {
    if (!igAttr::_Meta || !igAttr::_Meta->isRegistered()) {
        igAttr::registerClass();
    }
    if (func_0015DE80(meta, igAttr::_Meta) && !meta->_abstractState) {
        short id = D_0046E804++;
        meta->_id = id;
    }
}

/* Slot 0x54: makes the default attribute of a class and unit through slot 0x58 and returns the
   attribute pool's shared copy of it. */
igRef<igAttr> igAttrDefaultManager::getDefaultAttr(igMetaObject* meta, int unitID) {
    igRef<igAttr> attr = createDefaultAttr(meta, unitID);
    igRef<igAttr> result = func_0010F4F0(func_0010FB20(), attr);
    return result;
}

extern "C" bool func_00160750(igObject* object1, igObject* object2);
extern "C" igObjectRef func_00160E40(igObject* object, int arg);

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
    list->append(copy);
    return copy;
}


extern "C" igMemoryPool* func_001523F0();

/* Returns the shared attribute pool (D_0046F2B8), creating it in the 0x1523F0 memory pool on
   first use. */
extern "C" igAttrPool* func_0010FB20() {
    if (!D_0046F2B8) {
        D_0046F2B8.instantiate(func_001523F0());
    }
    return D_0046F2B8;
}

/* Drops the shared attribute pool (D_0046F2B8). */
void func_0010FBB0() {
    D_0046F2B8 = NULL;
}

/* Empty (igAttrPool's arkRegister hook). */
void func_0010FC10() {
}

/* igTDataList<igObject*>::clean (include/alchemy/igDataList.h): MWCC emits template members
   after the file's functions, the original has it here (end of an original file). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_0010FC20);

extern "C" int func_00161F10(igObjectList* list, igObject* object);

/* Adds meta to the pool's non-sharable list once (igAttrPool::resetFields calls it for four classes). */
extern "C" void func_0010FC50(igAttrPool* pool, igMetaObject* meta) {
    func_00161F10(pool->_nonSharableMetaList, meta);
}

#ifdef NON_MATCHING
/* Puts the four attribute classes that are never shared in the pool's non-sharable list. */
void igAttrPool::resetFields(bool reset) {
    igObject::resetFields(reset);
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
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", resetFields__10igAttrPoolFb);
#endif

/* The context's blend-equation extension, looked up on the first read-back (0x46F2C0). */
static igBlendEquationExt* sBlendEquationExt;

/* Slot 0x2C: when this is the last live igBlendFunctionAttr, forgets the cached blend-equation
   extension; then igObject's 0x2C. */
void igBlendFunctionAttr::destruct() {
    if (!func_0015D920(getMeta(), true)) {
        sBlendEquationExt = NULL;
    }
    igObject::destruct();
}

/* Slot 0x50: returns igBlendFunctionAttr's meta object. */
igMetaObject* igBlendFunctionAttr::getMeta() {
    return _Meta;
}

/* Slot 0x58 (apply): sets the blend function (`_src`, `_dst`, `_blendConstant`, `_blendStage`)
   through 0x1BD000, and hands `_eq` to the blend-equation extension when the context has one. */
void igBlendFunctionAttr::apply(igVisualContext* context) {
    func_001BD000(context, _src, _dst, _blendConstant, _blendStage);
    if (sBlendEquationExt) {
        sBlendEquationExt->_equation = _eq;
        sBlendEquationExt->applyEquation();
    }
}

/* Slot 0x60 (readFromContext): reads the source and destination factors back, and looks up the
   context's "igBlendEquationExt" the first time. */
void igBlendFunctionAttr::readFromContext(igVisualContext* context) {
    setSrc(context->getBlendSrcMode());
    setDst(context->getBlendDestMode());
    if (!sBlendEquationExt) {
        sBlendEquationExt = (igBlendEquationExt*)context->getExtension("igBlendEquationExt");
    }
}

/* Stores `_dst`; the next apply (slot 0x58) hands it to the visual context. */
void igBlendFunctionAttr::setDst(IG_GFX_BLENDING_FUNCTION dst) {
    _dst = dst;
}

/* Stores `_src`; the next apply (slot 0x58) hands it to the visual context. */
void igBlendFunctionAttr::setSrc(IG_GFX_BLENDING_FUNCTION src) {
    _src = src;
}

/* Field callback (the meta field's invariance function): copies `_blendStage` into
   `_cachedUnitID` whenever the field is set. */
void igBlendFunctionAttr::blendStageInvariance(igBlendFunctionAttr* attr) {
    attr->_cachedUnitID = attr->_blendStage;
}

/* Slot 0x5C: the blend stage is the unit; sets `_blendStage` and igAttr's `_cachedUnitID`. */
void igBlendFunctionAttr::setCachedUnitID(short unitID) {
    _blendStage = unitID;
    igAttr::setCachedUnitID(unitID);
}

/* Slot 0x40: igAttr's 0x40, then sets `_cachedUnitID` from `_blendStage`. */
void igBlendFunctionAttr::readFilePostProcess() {
    igAttr::readFilePostProcess();
    igAttr::setCachedUnitID(_blendStage);
}

/* Field callback for `_blendConstantFloat`: stores it as the byte `_blendConstant` (times 128,
   the GS's 1.0). */
void igBlendFunctionAttr::blendConstantFloatInvariance(igBlendFunctionAttr* attr) {
    attr->_blendConstant = 128.0f * attr->_blendConstantFloat;
}

/* Slot 0x74: asks the capability manager whether the context supports the attribute (capability
   0x16). */
int igBlendFunctionAttr::getUnitCount(igCapabilityManager* manager) {
    return manager->getCapability(0x16);
}

/* Slot 0x58 (apply): hands `_currentMatrixCount` and `_matrixCache` to the visual context
   (igPsx2VisualContext's setters, called directly). */
void igBlendMatricesAttr::apply(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setBlendMatrices(_currentMatrixCount, _matrixCache);
}

/* Slot 0x60 (readFromContext): empty; igBlendMatricesAttr has nothing to read back from the
   context. */
void igBlendMatricesAttr::readFromContext(igVisualContext* context) {
}

/* Slot 0x58 (apply): hands `_currentMatrixCount` and `_matrixCache` to the visual context
   (igPsx2VisualContext's setters, called directly). */
void igBlendMatrixPaletteAttr::apply(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setBlendMatrices(_currentMatrixCount, _matrixCache);
}

/* Slot 0x60 (readFromContext): empty; igBlendMatrixPaletteAttr has nothing to read back from the
   context. */
void igBlendMatrixPaletteAttr::readFromContext(igVisualContext* context) {
}

/* Slot 0x58 (apply): hands `_enabled` to the visual context (igPsx2VisualContext's setters,
   called directly). */
void igBlendStateAttr::apply(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setBlendingEnabled(_enabled);
}

/* Slot 0x60 (readFromContext): reads the context's current state back through `setEnabled`. */
void igBlendStateAttr::readFromContext(igVisualContext* context) {
    setEnabled(context->getBlendingEnabled());
}

/* Stores `_enabled`; the next apply (slot 0x58) hands it to the visual context. */
void igBlendStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

/* Slot 0x58 (apply): sets the clear depth, colour and stencil, then clears the buffers
   `_clearMode` names, when it names any. */
void igClearAttr::apply(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setClearDepth(_depthF);
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setClearColor(_colorPacked);
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setClearStencil(_stencil);
    if (_clearMode) {
        ((igPsx2VisualContext*)context)->igPsx2VisualContext::clear(_clearMode);
    }
}

/* Slot 0x60 (readFromContext): reads the context's current state back into `_stencil`, `_depth`,
   `_depthF` and `_colorPacked`. */
void igClearAttr::readFromContext(igVisualContext* context) {
    _stencil = context->getClearStencil();
    float depth = context->getClearDepth();
    _depth = depth;
    _depthF = depth;
    _colorPacked = context->getClearColor();
}

/* Slot 0x28: igObject's 0x28, then packs `_color` into `_colorPacked` and copies `_depth` to
   `_depthF`. */
void igClearAttr::construct() {
    igObject::construct();
    _colorPacked = ig_vec4f_pack_color(&_color, 1);
    _depthF = _depth;
}

/* Slot 0x40: igAttr's 0x40, then packs `_color` into `_colorPacked` and copies `_depth` to
   `_depthF`. */
void igClearAttr::readFilePostProcess() {
    igAttr::readFilePostProcess();
    _colorPacked = ig_vec4f_pack_color(&_color, 1);
    _depthF = _depth;
}

/* Slot 0x58 (apply): hands `_enabled` to the visual context (igPsx2VisualContext's setters,
   called directly). */
void igClippingStateAttr::apply(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setClippingEnable(_enabled);
}

/* Slot 0x60 (readFromContext): reads the context's current state back through `setEnabled`. */
void igClippingStateAttr::readFromContext(igVisualContext* context) {
    setEnabled(context->getClippingEnable());
}

/* Stores `_enabled`; the next apply (slot 0x58) hands it to the visual context. */
void igClippingStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

/* Slot 0x28: igObject's 0x28, then packs `_color` into `_colorPacked`. */
void igColorAttr::construct() {
    igObject::construct();
    _colorPacked = ig_vec4f_pack_color(&_color, 1);
}

/* Slot 0x40: igAttr's 0x40, then packs `_color` into `_colorPacked`. */
void igColorAttr::readFilePostProcess() {
    igAttr::readFilePostProcess();
    _colorPacked = ig_vec4f_pack_color(&_color, 1);
}

/* Slot 0x58 (apply): hands `_colorPacked` to the visual context (igPsx2VisualContext's setters,
   called directly). */
void igColorAttr::apply(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setColor(_colorPacked);
}

/* Slot 0x60 (readFromContext): reads the context's current state back into `_colorPacked`. */
void igColorAttr::readFromContext(igVisualContext* context) {
    _colorPacked = context->getColor();
}

/* Field callback for `_color`: packs it into `_colorPacked` (0x1DC8D0). */
void igColorAttr::colorInvariance(igColorAttr* attr) {
    attr->_colorPacked = ig_vec4f_pack_color(&attr->_color, 1);
}

/* Slot 0x78: sets the four channel write masks. */
void igColorMaskAttr::setMask(bool red, bool green, bool blue, bool alpha) {
    _red = red;
    _green = green;
    _blue = blue;
    _alpha = alpha;
}

/* Slot 0x58 (apply): hands `_red`, `_green`, `_blue` and `_alpha` to the visual context
   (igPsx2VisualContext's setters, called directly). */
void igColorMaskAttr::apply(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setColorMask(_red, _green, _blue, _alpha);
}

/* Slot 0x60 (readFromContext): reads the four channel write masks back from the context. */
void igColorMaskAttr::readFromContext(igVisualContext* context) {
    bool red, green, blue, alpha;
    context->getColorMask(&red, &green, &blue, &alpha);
    _red = red;
    _green = green;
    _blue = blue;
    _alpha = alpha;
}

/* Slot 0x60 (readFromContext): reads the context's current state back through `setEnabled` and
   `setMode`. */
void igCullFaceAttr::readFromContext(igVisualContext* context) {
    setEnabled(context->getCullFaceEnable());
    setMode(context->getCullFaceMode());
}

/* Stores `_mode`; the next apply (slot 0x58) hands it to the visual context. */
void igCullFaceAttr::setMode(IG_GFX_CULL_FACE_MODE mode) {
    _mode = mode;
}

/* Stores `_enabled`; the next apply (slot 0x58) hands it to the visual context. */
void igCullFaceAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

/* Slot 0x58 (apply): hands `_enabled` and `_mode` to the visual context (igPsx2VisualContext's
   setters, called directly). */
void igCullFaceAttr::apply(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setCullFaceEnable(_enabled);
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setCullFaceMode(_mode);
}

/* Slot 0x60 (readFromContext): reads the context's current state back through `setEnabled`. */
void igDepthStateAttr::readFromContext(igVisualContext* context) {
    setEnabled(context->getDepthTestEnable());
}

/* Stores `_enabled`; the next apply (slot 0x58) hands it to the visual context. */
void igDepthStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

/* Slot 0x58 (apply): hands `_enabled` to the visual context (igPsx2VisualContext's setters,
   called directly). */
void igDepthStateAttr::apply(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setDepthTestEnable(_enabled);
}

/* Slot 0x58 (apply): hands `_enabled` to the visual context (igPsx2VisualContext's setters,
   called directly). */
void igDepthWriteStateAttr::apply(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setDepthWrite(_enabled);
}

/* Slot 0x60 (readFromContext): reads the context's current state back through `setEnabled`. */
void igDepthWriteStateAttr::readFromContext(igVisualContext* context) {
    setEnabled(context->getDepthWrite());
}

/* Stores `_enabled`; the next apply (slot 0x58) hands it to the visual context. */
void igDepthWriteStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

/* Slot 0x58 (apply): applies every attribute in `_contents` in order. */
void igDisplayListAttr::apply(igVisualContext* context) {
    igNonRefCountedAttrList* contents = _contents;
    igAttr** attr = (igAttr**)contents->_data;
    igAttr** end = attr + contents->_count;
    for (; attr < end; attr++) {
        (*attr)->apply(context);
    }
}

/* Slot 0x58 (apply): igAttr's default, which sets nothing. */
void igAttr::apply(igVisualContext* context) {
}

/* Slot 0x6C: runs slot 0x6C of every attribute in `_contents`. */
void igDisplayListAttr::vfunc6C(igVisualContext* context) {
    igNonRefCountedAttrList* contents = _contents;
    igAttr** attr = (igAttr**)contents->_data;
    igAttr** end = attr + contents->_count;
    for (; attr < end; attr++) {
        (*attr)->vfunc6C(context);
    }
}

/* Slot 0x6C: igAttr's default, which applies the attribute (slot 0x58). */
void igAttr::vfunc6C(igVisualContext* context) {
    apply(context);
}

/* Slot 0x58 (apply): hands `_mode`, `_density`, `_color`, `_nearVal` and `_farVal` to the visual
   context (igPsx2VisualContext's setters, called directly). */
void igFogAttr::apply(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setFogMode(_mode);
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setFogDensity(_density);
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setFogColor(_color);
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setFogNear(_nearVal);
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setFogFar(_farVal);
}

/* Slot 0x60 (readFromContext): reads the context's current state back into `_mode`, `_density`,
   `_color`, `_nearVal` and `_farVal`. */
void igFogAttr::readFromContext(igVisualContext* context) {
    _mode = context->getFogMode();
    _density = context->getFogDensity();
    igVec4f color;
    context->getFogColor(color);
    _color = color;
    float farVal = context->getFogFar();
    _nearVal = context->getFogNear();
    _farVal = farVal;
}

/* Slot 0x58 (apply): hands `_enabled` to the visual context (igPsx2VisualContext's setters,
   called directly). */
void igFogStateAttr::apply(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setFogEnable(_enabled);
}

/* Slot 0x60 (readFromContext): reads the context's current state back through `setEnabled`. */
void igFogStateAttr::readFromContext(igVisualContext* context) {
    setEnabled(context->getFogEnable());
}

/* Stores `_enabled`; the next apply (slot 0x58) hands it to the visual context. */
void igFogStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

/* Slot 0x58: checks the class derives from igAttr and returns a new attribute of it (0x15D2C0);
   the unit is not used. */
igRef<igAttr> igGenericAttrDefaultManager::createDefaultAttr(igMetaObject* meta, int unitID) {
    func_0015DE80(meta, igAttr::_Meta);
    igObjectRef object = func_0015D2C0(meta);
    return (igAttr*)object._ptr;
}

/* Stores the index array the geometry is drawn with (`_indexArray`). */
void igGeometryAttr::setIndexArray(igIndexArray* indexArray) {
    _indexArray = indexArray;
}

/* Slot 0x60 (readFromContext): empty; igGeometryAttr has nothing to read back from the context. */
void igGeometryAttr::readFromContext(igVisualContext* context) {
}

/* Slot 0x84: slot 0x88 over the whole geometry (first and count -1, last flag false). */
bool igGeometryAttr::vfunc84(void* a, igVec3f* b, igVec3f* c, void* d) {
    int first = -1;
    int count = -1;
    return vfunc88(a, b, c, &first, &count, d, false);
}

/* Slot 0x68: frees what the vertex array (slot 0xDC) and the index array (slot 0x84) hold in the
   context. */
void igGeometryAttr::releaseContextData() {
    if (_vertexArray) {
        _vertexArray->vfuncDC();
    }
    if (_indexArray) {
        _indexArray->vfunc84();
    }
}

/* Slot 0x84: empty in igIndexArray. */
void igIndexArray::vfunc84() {
}

/* Returns the length of primitive `index` from `_primLengths`, 0 without the array. */
unsigned int igGeometryAttr::getPrimLength(int index) {
    if (_primLengths) {
        return ((unsigned int*)_primLengths->_data)[index];
    }
    return 0;
}

/* Slot 0x60 (readFromContext): igGeometryAttr's. */
void igGeometryAttr1_5::readFromContext(igVisualContext* context) {
    igGeometryAttr::readFromContext(context);
}

/* Slot 0x78: creates the vertex array in the attribute's pool when there is none, then hands the
   format, count, access and context to its slot 0x58. */
int igGeometryAttr1_5::configureVertexArray(unsigned int* format, int count, int access, igVisualContext* context) {
    if (_vertexArray == NULL) {
        _vertexArray = igVertexArray::instantiateFromPool(func_00160E30(this));
        igRef<igVertexArray>::release(_vertexArray);
    }
    return _vertexArray->configure(format, count, access, context);
}

/* Slot 0x4C: after an old igGeometryAttr was read in, rebuilds `_stripLengths` from
   `_primLengths`. */
void igGeometryAttr1_5::convertFromAbstractProxy(igMetaObject* meta) {
    if (igGeometryAttr::_Meta == meta && _primLengths) {
        if (_stripLengths) {
            igRef<igPrimLengthArray>::release(_stripLengths);
        }
        _stripLengths = igRef<igPrimLengthArray>(igPrimLengthArray::instantiateFromPool(func_00160E30(this)), igTakeOver);
        _stripLengths->configure(_primLengths->_count, 0x20, 0);
        for (int i = 0; i < _primLengths->_count; i++) {
            igGeometryAttr1_5::setPrimLength(i, igGeometryAttr::getPrimLength(i));
        }
    }
}

#ifdef NON_MATCHING
/* Draws the geometry: one strip directly, several through the strip lengths (65 diffs, scheduling: hard-functions row). */
void igGeometryAttr1_5::apply(igVisualContext* context) {
    igPsx2VisualContext* ctx = (igPsx2VisualContext*)context;
    ctx->igPsx2VisualContext::setVertexArray(_vertexArray);
    igIndexArray* indexArray = _indexArray;
    IG_GFX_DRAW primType = _primType;
    unsigned int numPrims = _numPrims;
    igPrimLengthArray* strips = _stripLengths;
    unsigned int offset = _offset;
    if (indexArray) {
        ctx->igPsx2VisualContext::setIndexArray(indexArray);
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
            ctx->igPsx2VisualContext::drawPrimitives(primType, strips->getLength(0) - trim, offset);
            break;
        default:
            ctx->igPsx2VisualContext::setStripLengthArray(strips);
            ctx->igPsx2VisualContext::drawPrimitives(mode, numPrims, offset, 0);
            break;
        }
    } else {
        ctx->igPsx2VisualContext::drawPrimitives(primType, numPrims, offset);
    }
    if (indexArray) {
        ctx->igPsx2VisualContext::setIndexArray(NULL);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", apply__17igGeometryAttr1_5FP15igVisualContext);
#endif

/* Slot 0x94: sets the primitive type, count and offset; strip and fan types (2, 4, 5) get a
   `_stripLengths` array of at least that many entries. Always true. */
bool igGeometryAttr1_5::setPrimitives(IG_GFX_DRAW primType, unsigned int numPrims, unsigned int offset) {
    _primType = primType;
    _numPrims = numPrims;
    _offset = offset;
    if (_primType == 4 || _primType == 5 || _primType == 2) {
        if (_stripLengths == NULL) {
            _stripLengths = igRef<igPrimLengthArray>(igPrimLengthArray::instantiateFromPool(func_00160E30(this)), igTakeOver);
        }
        if (_stripLengths->_numStrips < numPrims) {
            _stripLengths->configure(numPrims, 0x20, 0);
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
    ig_vertex_array_lock_init(&lock);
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
    _vertexArray->lock(&lock, 0);
    if (_primType == 3) {
        if (_indexArray) {
            indices = _indexArray->lock16(0, 0, -1);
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
            indices = _indexArray->lock16(0, 0, -1);
            int base = 0;
            for (i = 0; i < lock._count; i++) {
                unsigned int length = _stripLengths->getLength(i);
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
                unsigned int length = _stripLengths->getLength(i);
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
    _vertexArray->unlock(&lock, 1);
    if (indices) {
        _indexArray->unlock(indices, 1, 0, -1);
    }
    return hit;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", vfunc88__17igGeometryAttr1_5FPvP7igVec3fP7igVec3fPiPiPvb);
#endif

#ifdef NON_MATCHING
/* Transforms one vec3 component of a vertex array (1 normals) by a matrix and normalizes each.
   Not matching yet: only the sum's order differs (the target is one unfused tree; written as one
   expression MWCC fuses it into adda.s/madd.s); see hard-functions.md. */
extern "C" void ig_vec3f_transform_vector_array(igMatrix44f* matrix, igVec3f* dst, igVec3f* src, int count);

extern "C" void func_00111640(int component, igVertexArray* vertexArray, igMatrix44f* matrix) {
    igVertexArrayLock lock;
    ig_vertex_array_lock_init(&lock);
    lock._component = component;
    lock._access = 0;
    vertexArray->lock(&lock, 0);
    igVec3f* v = (igVec3f*)lock._data;
    for (unsigned int i = 0; i < lock._count; i++) {
        ig_vec3f_transform_vector_array(matrix, v, v, 1);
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
    vertexArray->unlock(&lock, 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00111640);
#endif

extern "C" void func_00111640(int component, igVertexArray* vertexArray, igMatrix44f* matrix);
extern "C" void ig_vec3f_transform_point_array(const igMatrix44f* matrix, igVec3f* dst, igVec3f* src, int count);
extern "C" igResult ig_matrix44f_invert(igMatrix44f* dst, const igMatrix44f* src);
extern "C" void ig_matrix44f_transpose(igMatrix44f* matrix);

/* Transforms the positions by the matrix (one call when they are packed, else one per vertex
   through the lock's stride), then normals and the components 7 and 8 by its inverse
   transpose. */
void igGeometryAttr1_5::applyMatrix(const igMatrix44f* matrix) {
    unsigned char* data;
    unsigned int i;
    unsigned int format;
    format = *_vertexArray->getVertexFormat();
    if (format & 1) {
        igVertexArrayLock lock;
        ig_vertex_array_lock_init(&lock);
        lock._component = 0;
        lock._access = 0;
        lock._first = _offset;
        lock._count = 0;
        _vertexArray->lock(&lock, 0);
        if (lock._stride == 12) {
            ig_vec3f_transform_point_array(matrix, (igVec3f*)lock._data, (igVec3f*)lock._data, lock._count);
        } else {
            data = lock._data;
            for (i = 0; i < lock._count; i++) {
                ig_vec3f_transform_point_array(matrix, (igVec3f*)data, (igVec3f*)data, 1);
                data += lock._stride;
            }
        }
        _vertexArray->unlock(&lock, 0);
    }
    igMatrix44f normalMatrix;
    ig_matrix44f_invert(&normalMatrix, matrix);
    ig_matrix44f_transpose(&normalMatrix);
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

/* Slot 0x98: sets the length of strip `index`, growing `_stripLengths` as needed. */
void igGeometryAttr1_5::setPrimLength(int index, unsigned int length) {
    if (_stripLengths == NULL) {
        _stripLengths = igRef<igPrimLengthArray>(igPrimLengthArray::instantiateFromPool(func_00160E30(this)), igTakeOver);
    }
    if (_stripLengths->_numStrips < index + 1) {
        _stripLengths->configure(index + 1, 0x20, 0);
    }
    _stripLengths->setLength(index, length);
}

#ifdef NON_MATCHING
/* Control flow matches; the target computes the lines/triangles/default counts in
   numPrims's register and copies them to count (s0 -> s2), and loads numPrims first. */
/* Slot 0xA0: the number of vertices the geometry draws. With an index array that is the vertex
   count past the offset; otherwise the sum of the strip lengths for strips, fans and line
   strips, or the primitive count times 1, 2 or 3 for points, lines and triangles. */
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
                count += strips->getLength(i);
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
    ig_vertex_array_lock_init(&lock);
    lock._component = 0;
    lock._access = 0;
    lock._first = _offset;
    lock._count = 0;
    _vertexArray->lock(&lock, 0);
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
    _vertexArray->unlock(&lock, 0);
}

/* Slot 0x40: moves the old `_dPdt` and `_dPds` lists into the vertex array (format bits 0x400000
   and 0x800000) and drops the lists. */
void igGeometryAttr1_5::readFilePostProcess() {
    igAttr::readFilePostProcess();
    if (_dPds || _dPdt) {
        unsigned int format = *_vertexArray->getVertexFormat();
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
        _vertexArray->reconfigure(&format, count, _vertexArray->_usageFlags, NULL);
        if (_dPdt) {
            for (unsigned int i = 0; i < count; i++) {
                _vertexArray->setBinormal(i, &((igVec3f*)_dPdt->_data)[i]);
            }
            _dPdt = NULL;
        }
        if (_dPds) {
            for (unsigned int i = 0; i < count; i++) {
                _vertexArray->setTangent(i, &((igVec3f*)_dPds->_data)[i]);
            }
            _dPds = NULL;
        }
    }
}

/* Slot 0x8C: copies a list of vectors into the vertex array's 0x800000 component (slot 0x90),
   adding that component to the format; fails when the list is longer than the vertex count. */
#ifdef NON_MATCHING
igResult igGeometryAttr1_5::vfunc8C(igVec3fList* list) {
    unsigned int count = list->_count;
    if (_vertexArray->_numVerts < count) {
        return D_0042B278;
    }
    unsigned int format = *_vertexArray->getVertexFormat();
    if (!(format & 0x800000)) {
        format |= 0x800000;
        _vertexArray->reconfigure(&format, _vertexArray->_numVerts, _vertexArray->_usageFlags, NULL);
    }
    for (unsigned int i = 0; i < count; i++) {
        _vertexArray->setTangent(i, &((igVec3f*)list->_data)[i]);
    }
    return D_0042B270;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", vfunc8C__17igGeometryAttr1_5FP11igVec3fList);
#endif

/* Slot 0x90: copies a list of vectors into the vertex array's 0x400000 component (slot 0x84),
   adding that component to the format; fails when the list is longer than the vertex count. */
#ifdef NON_MATCHING
igResult igGeometryAttr1_5::vfunc90(igVec3fList* list) {
    unsigned int count = list->_count;
    if (_vertexArray->_numVerts < count) {
        return D_0042B278;
    }
    unsigned int format = *_vertexArray->getVertexFormat();
    if (!(format & 0x400000)) {
        format |= 0x400000;
        _vertexArray->reconfigure(&format, _vertexArray->_numVerts, _vertexArray->_usageFlags, NULL);
    }
    for (unsigned int i = 0; i < count; i++) {
        _vertexArray->setBinormal(i, &((igVec3f*)list->_data)[i]);
    }
    return D_0042B270;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", vfunc90__17igGeometryAttr1_5FP11igVec3fList);
#endif

/* Slot 0x58 (apply): igAttr's default, which sets nothing. */
void igVertexArray2::unconfigure() {
}

/* Slot 0x58 (apply): hands `_mask` to the visual context (igPsx2VisualContext's setters, called
   directly). */
void igGeometryMaskAttr::apply(igVisualContext* context) {
    unsigned int mask = _mask;
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setGeometryMask(&mask);
}

/* Slot 0x60 (readFromContext): reads the context's current state back into `_mask`. */
void igGeometryMaskAttr::readFromContext(igVisualContext* context) {
    _mask = context->getGeometryMask()._mask;
}

extern "C" igObject* ig_object_is_of_type(igObject* object, igMetaObject* meta);

/* Records the set's geometry into a new render list of the context (handbook 2.5); returns false
   and drops to IMMEDIATE when that fails. */
extern "C" bool func_00112170(igGeometrySetAttr* attr, igVisualContext* context) {
    bool ok;
    int handle = ((igPsx2VisualContext*)context)->igPsx2VisualContext::createRenderList();
    if (handle < 0) {
        attr->_renderListState = igGeometrySetAttr::IMMEDIATE;
        return false;
    }
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::beginRenderList(handle);
    ok = true;
    igGeometryAttrList* list = attr->_geometryAttrList;
    igGeometryAttr** it = (igGeometryAttr**)list->_data;
    igGeometryAttr** end = it + list->_count;
    for (; it < end; it++) {
        if (!ig_object_is_of_type(*it, igGeometryAttr::_Meta)) {
            ok = false;
            break;
        }
        (*it)->apply(context);
    }
    bool closed = ((igPsx2VisualContext*)context)->igPsx2VisualContext::endRenderList();
    if (closed && ok) {
        attr->setVc(context);
        attr->_renderListHandle = handle;
        if (attr->_renderListState == igGeometrySetAttr::USE_RENDER_LIST_DELETE_ORIGINAL) {
            list = attr->_geometryAttrList;
            it = (igGeometryAttr**)list->_data;
            end = it + list->_count;
            for (; it < end; it++) {
                (*it)->_vertexArray->destruct();
            }
        }
    } else {
        ((igPsx2VisualContext*)context)->igPsx2VisualContext::deleteRenderList(handle);
        attr->_renderListState = igGeometrySetAttr::IMMEDIATE;
    }
    return ok;
}

/* Stores the visual context that holds the set's render list (`_vc`). */
void igGeometrySetAttr::setVc(igVisualContext* vc) {
    _vc = vc;
}

/* Slot 0x58 (apply): draws the set from its render list (built on first use) when it has one,
   otherwise applies each geometry attribute; nothing is drawn when `_drawState` is clear. */
void igGeometrySetAttr::apply(igVisualContext* context) {
    bool drawn = false;
    if (_renderListState) {
        if (_renderListHandle == -1) {
            drawn = func_00112170(this, context);
        }
        if (_renderListHandle >= 0 && _drawState) {
            drawn = ((igPsx2VisualContext*)context)->igPsx2VisualContext::drawRenderList(_renderListHandle);
        }
    }
    if (!drawn && _drawState) {
        igGeometryAttrList* list = _geometryAttrList;
        igGeometryAttr** it = (igGeometryAttr**)list->_data;
        igGeometryAttr** end = it + list->_count;
        for (; it < end; it++) {
            (*it)->apply(context);
        }
    }
}

/* Slot 0x6C: builds the render list when the set uses one and has none yet, without drawing. */
void igGeometrySetAttr::vfunc6C(igVisualContext* context) {
    if (_renderListState && _renderListHandle == -1) {
        func_00112170(this, context);
    }
}

/* Slot 0x2C: frees its context data (slot 0x68), then igObject's 0x2C. */
void igGeometrySetAttr::destruct() {
    releaseContextData();
    igObject::destruct();
}

/* Slot 0x68: frees each geometry attribute's context data and the render list, then forgets the
   context. */
void igGeometrySetAttr::releaseContextData() {
    if (_geometryAttrList) {
        for (int i = 0; i < _geometryAttrList->_count; i++) {
            ((igGeometryAttr**)_geometryAttrList->_data)[i]->releaseContextData();
        }
    }
    if (_renderListHandle != -1) {
        _vc->deleteRenderList(_renderListHandle);
    }
    _renderListHandle = -1;
    _vc = NULL;
}

/* Slot 0x60 (readFromContext): empty; igGeometrySetAttr has nothing to read back from the
   context. */
void igGeometrySetAttr::readFromContext(igVisualContext* context) {
}

/* Slot 0x58 (apply): takes a light id of `_lightType` on first use, sends the colours and the
   type's cone and attenuation when changed or not cacheable, and always the direction and
   position (handbook 2.5). */
void igLightAttr::apply(igVisualContext* context) {
    if (_lightId == -1) {
        _lightId = ((igPsx2VisualContext*)context)->igPsx2VisualContext::createLight(_lightType);
        _vc = context;
        _changed = true;
    }
    if (!_cacheable || _changed) {
        ((igPsx2VisualContext*)context)->igPsx2VisualContext::setLightAmbient(_lightId, _ambient);
        ((igPsx2VisualContext*)context)->igPsx2VisualContext::setLightDiffuse(_lightId, _diffuse);
        ((igPsx2VisualContext*)context)->igPsx2VisualContext::setLightSpecular(_lightId, _specular);
        switch (_lightType) {
        case 1:
            ((igPsx2VisualContext*)context)->igPsx2VisualContext::setLightAttenuation(_lightId, _attenuation);
            break;
        case 2:
            ((igPsx2VisualContext*)context)->igPsx2VisualContext::setLightCutoff(_lightId, _cutoff);
            ((igPsx2VisualContext*)context)->igPsx2VisualContext::setLightFalloff(_lightId, _falloff);
            ((igPsx2VisualContext*)context)->igPsx2VisualContext::setLightAttenuation(_lightId, _attenuation);
            break;
        }
        _changed = false;
    }
    switch (_lightType) {
    case 0:
        ((igPsx2VisualContext*)context)->igPsx2VisualContext::setLightDirection(_lightId, _direction);
        break;
    case 1:
        ((igPsx2VisualContext*)context)->igPsx2VisualContext::setLightPosition(_lightId, _position);
        break;
    case 2:
        ((igPsx2VisualContext*)context)->igPsx2VisualContext::setLightDirection(_lightId, _direction);
        ((igPsx2VisualContext*)context)->igPsx2VisualContext::setLightPosition(_lightId, _position);
        break;
    }
}

/* Slot 0x68: gives the light id back to the context (slot 0x12C) and resets the attribute to
   unplaced and changed. */
void igLightAttr::releaseContextData() {
    if (_lightId != -1 && _vc) {
        _vc->deleteLight(_lightId);
    }
    _lightId = -1;
    _vc = NULL;
    _changed = true;
    _cacheable = true;
}

/* Slot 0x2C: frees its light (slot 0x68), then igObject's 0x2C. */
void igLightAttr::destruct() {
    releaseContextData();
    igObject::destruct();
}

/* Slot 0x60 (readFromContext): reads nothing back; marks the light unplaced and changed so the
   next apply sends it again. */
void igLightAttr::readFromContext(igVisualContext* context) {
    _lightId = -1;
    _changed = true;
    _cacheable = true;
}

/* Sets `_diffuse` and marks the light changed. */
void igLightAttr::setDiffuse(const igVec4f& diffuse) {
    _diffuse = diffuse;
    _changed = true;
}

/* Sets `_ambient` and marks the light changed. */
void igLightAttr::setAmbient(const igVec4f& ambient) {
    _ambient = ambient;
    _changed = true;
}

/* Sets `_specular` and marks the light changed. */
void igLightAttr::setSpecular(const igVec4f& specular) {
    _specular = specular;
    _changed = true;
}

/* Sets `_position` and marks the light changed. */
void igLightAttr::setPosition(const igVec3f& position) {
    _position = position;
    _changed = true;
}

/* Sets `_direction` and marks the light changed. */
void igLightAttr::setDirection(const igVec3f& direction) {
    _direction = direction;
    _changed = true;
}

/* Sets `_cutoff` and marks the light changed. */
void igLightAttr::setCutoff(float cutoff) {
    _cutoff = cutoff;
    _changed = true;
}

/* Sets `_falloff` and marks the light changed. */
void igLightAttr::setFalloff(float falloff) {
    _falloff = falloff;
    _changed = true;
}

/* Sets `_attenuation` and marks the light changed. */
void igLightAttr::setAttenuation(const igVec3f& attenuation) {
    _attenuation = attenuation;
    _changed = true;
}

/* Field callback for every igLightAttr field: marks the light changed. */
void igLightAttr::markChanged(igLightAttr* attr) {
    attr->_changed = true;
}

/* Slot 0x58 (apply): applies `_light` first when it has no id yet, then switches that light on or
   off by `_enabled`. */
void igLightStateAttr::apply(igVisualContext* context) {
    if (_light) {
        if (_light->_lightId == -1) {
            _light->apply(context);
        }
        ((igPsx2VisualContext*)context)->igPsx2VisualContext::setLightEnabled(_light->_lightId, _enabled);
    }
}

/* Slot 0x60 (readFromContext): reads back whether `_light`'s id is enabled. */
void igLightStateAttr::readFromContext(igVisualContext* context) {
    if (_light) {
        setEnabled(context->getLightEnabled(_light->_lightId));
    }
}

/* Stores `_enabled`; the next apply (slot 0x58) hands it to the visual context. */
void igLightStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

/* Slot 0x6C: forwards to `_light`'s slot 0x6C. */
void igLightStateAttr::vfunc6C(igVisualContext* context) {
    if (_light) {
        _light->vfunc6C(context);
    }
}

/* Slot 0x58 (apply): hands `_enabled` to the visual context (igPsx2VisualContext's setters,
   called directly). */
void igLightingStateAttr::apply(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setLightingEnabled(_enabled);
}

/* Slot 0x60 (readFromContext): reads the context's current state back through `setEnabled`. */
void igLightingStateAttr::readFromContext(igVisualContext* context) {
    setEnabled(context->getLightingEnabled());
}

/* Stores `_enabled`; the next apply (slot 0x58) hands it to the visual context. */
void igLightingStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

/* Stores `_shininess`; the next apply (slot 0x58) hands it to the visual context. */
void igMaterialAttr::setShininess(float shininess) {
    _shininess = shininess;
}

/* Slot 0x7C: sets `_diffuse` to the colour, each component clamped to the range given by the
   vectors at D_004373E0 (minimum) and D_004373F0 (maximum). */
void igMaterialAttr::setDiffuse(const igVec4f& color) {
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

/* Slot 0x88: sets `_specular` to the colour, each component clamped to the range given by the
   vectors at D_004373E0 (minimum) and D_004373F0 (maximum). */
void igMaterialAttr::setSpecular(const igVec4f& color) {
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

/* Slot 0x84: sets `_ambient` to the colour, each component clamped to the range given by the
   vectors at D_004373E0 (minimum) and D_004373F0 (maximum). */
void igMaterialAttr::setAmbient(const igVec4f& color) {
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

/* Slot 0x80: sets `_emission` to the colour, each component clamped to the range given by the
   vectors at D_004373E0 (minimum) and D_004373F0 (maximum). */
void igMaterialAttr::setEmission(const igVec4f& color) {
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

/* Slot 0x58 (apply): sets the material's ambient, diffuse, specular, emission and shininess. */
void igMaterialAttr::apply(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setMaterial(_ambient, _diffuse, _specular, _emission, _shininess);
}

/* Slot 0x60 (readFromContext): reads the four material colours and the shininess back through the
   clamping setters. */
void igMaterialAttr::readFromContext(igVisualContext* context) {
    igVec4f color;
    context->getMaterialAmbient(color);
    setAmbient(color);
    context->getMaterialDiffuse(color);
    setDiffuse(color);
    context->getMaterialSpecular(color);
    setSpecular(color);
    context->getMaterialEmission(color);
    setEmission(color);
    setShininess(context->getMaterialShininess());
}

/* Slot 0x58 (apply): hands `_mode` to the visual context (igPsx2VisualContext's setters, called
   directly). */
void igMaterialModeAttr::apply(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setMaterialMode(_mode);
}

/* Slot 0x60 (readFromContext): reads the context's current state back into `_mode`. */
void igMaterialModeAttr::readFromContext(igVisualContext* context) {
    _mode = context->getMaterialMode();
}

/* Slot 0x58 (apply): sets the matrix optimisation flag (0x1BD340). */
void igMatrixOptStateAttr::apply(igVisualContext* context) {
    ig_psx2_visual_context_set_matrix_optimization_enable(context, _enabled);
}

/* Slot 0x60 (readFromContext): reads the matrix optimisation flag back (0x1BD3B0). */
void igMatrixOptStateAttr::readFromContext(igVisualContext* context) {
    setEnabled(ig_psx2_visual_context_get_matrix_optimization_enable(context));
}

/* Stores `_enabled`; the next apply (slot 0x58) hands it to the visual context. */
void igMatrixOptStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

/* Slot 0x58 (apply): hands `_m` to the visual context (igPsx2VisualContext's setters, called
   directly). */
void igModelViewMatrixAttr::apply(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setMatrix(1, &_m);
}

/* Empty (igModelViewMatrixAttr's arkRegister hook). */
void func_00113150() {
}

/* Returns the shared model-view matrix attribute (D_0046F308), creating it in the 0x1523F0 memory
   pool on first use. */
extern "C" igModelViewMatrixAttr* func_00113160() {
    if (!D_0046F308) {
        D_0046F308.instantiate(func_001523F0());
    }
    return D_0046F308;
}

/* Drops the shared model-view matrix attribute (D_0046F308). */
void func_001131F0() {
    D_0046F308 = NULL;
}

/* Slot 0x60 (readFromContext): reads the model-view matrix (matrix 1) back. */
void igModelViewMatrixAttr::readFromContext(igVisualContext* context) {
    igMatrix44f m;
    context->getMatrix(1, m);
    setM(m);
}

/* Stores `_m`; the next apply (slot 0x58) hands it to the visual context. */
void igModelViewMatrixAttr::setM(const igMatrix44f& m) {
    _m = m;
}

/* Stores the vertex array's usage flags (`_usageFlags`). */
void igVertexArray::setUsageFlags(unsigned int arg) {
    _usageFlags = arg;
}

/* Slot 0x58 (apply): sets the number of passes (0x1BE2B0). */
void igMultiPassStateAttr::apply(igVisualContext* context) {
    ig_psx2_visual_context_set_multi_pass_num(context, _numPasses);
}

/* Slot 0x60 (readFromContext): reads igPsx2VisualContext's `_bMultiPassNum` back. */
void igMultiPassStateAttr::readFromContext(igVisualContext* context) {
    setNumPasses(((igPsx2VisualContext*)context)->_bMultiPassNum);
}

/* Stores `_numPasses`; the next apply (slot 0x58) hands it to the visual context. */
void igMultiPassStateAttr::setNumPasses(int numPasses) {
    _numPasses = numPasses;
}

/* Slot 0x58 (apply): hands `_enabled` to the visual context (igPsx2VisualContext's setters,
   called directly). */
void igNormalizeNormalsStateAttr::apply(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setNormalizeNormalsState(_enabled);
}

/* Slot 0x60 (readFromContext): reads the context's current state back into `_enabled`. */
void igNormalizeNormalsStateAttr::readFromContext(igVisualContext* context) {
    _enabled = context->getNormalizeNormalsState();
}

/* Returns `_particleLifeEnd`. */
float igParticleArray::getParticleLifeEnd() {
    return _particleLifeEnd;
}

/* Slot 0x58 (apply): hands `_pipelineMode` to the visual context (igPsx2VisualContext's setters,
   called directly). */
void igPixelPipelineModeAttr::apply(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setPixelPipelineMode(_pipelineMode);
}

/* Slot 0x60 (readFromContext): reads the context's current state back into `_pipelineMode`. */
void igPixelPipelineModeAttr::readFromContext(igVisualContext* context) {
    _pipelineMode = context->getPixelPipelineMode();
}

/* Stores the point-sprite size (`_spriteSize`). */
void igPointSpriteExt::setSpriteSize(float arg) {
    _spriteSize = arg;
}

/* Slot 0x58 (apply): hands `_m` to the visual context (igPsx2VisualContext's setters, called
   directly). */
void igProjectionMatrixAttr::apply(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setMatrix(0, &_m);
}

/* Slot 0x60 (readFromContext): reads the projection matrix (matrix 0) back. */
void igProjectionMatrixAttr::readFromContext(igVisualContext* context) {
    igMatrix44f m;
    context->getMatrix(0, m);
    setM(m);
}

/* Stores `_m`; the next apply (slot 0x58) hands it to the visual context. */
void igProjectionMatrixAttr::setM(const igMatrix44f& m) {
    _m = m;
}

/* Slot 0xB4: empty in igVisualContext. */
void igVisualContext::vfuncB4(int id) {
}

/* Slot 0x58 (apply): draws the render list when the handle is valid. */
void igRenderListAttr::apply(igVisualContext* context) {
    if (_handle >= 0) {
        ((igPsx2VisualContext*)context)->igPsx2VisualContext::drawRenderList(_handle);
    }
}

/* Slot 0x60 (readFromContext): empty; igRenderListAttr has nothing to read back from the context. */
void igRenderListAttr::readFromContext(igVisualContext* context) {
}

/* Slot 0x2C: frees the render list (slot 0x68), then igObject's 0x2C. */
void igRenderListAttr::destruct() {
    releaseContextData();
    igObject::destruct();
}

/* Slot 0x68: gives the render-list handle back to the context and forgets both. */
void igRenderListAttr::releaseContextData() {
    if (_handle != -1) {
        _vc->deleteRenderList(_handle);
    }
    _handle = -1;
    _vc = NULL;
}

/* Returns `_scissorType`. */
IG_GFX_SCISSOR_TYPE igVisualContext::getScissorType() {
    return _scissorType;
}

/* Slot 0x58 (apply): hands `_mode` to the visual context (igPsx2VisualContext's setters, called
   directly). */
void igShadeModelAttr::apply(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setShadingMode(_mode);
}

/* Slot 0x60 (readFromContext): reads the context's current state back through `setMode`. */
void igShadeModelAttr::readFromContext(igVisualContext* context) {
    setMode(context->getShadingMode());
}

/* Stores `_mode`; the next apply (slot 0x58) hands it to the visual context. */
void igShadeModelAttr::setMode(IG_GFX_SHADING_MODE mode) {
    _mode = mode;
}

/* Stores the space the point-sprite size is measured in (`_spriteSizeSpace`). */
void igPointSpriteExt::setSpriteSizeSpace(IG_GFX_SPRITE_SIZE_SPACE arg) {
    _spriteSizeSpace = arg;
}

/* Slot 0x58 (apply): hands `_stenFailOp`, `_stenPassZPassOp`, `_stenPassZFailOp`, `_refVal`,
   `_func`, `_readMask` and `_writeMask` to the visual context (igPsx2VisualContext's setters,
   called directly). */
void igStencilFunctionAttr::apply(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setStencilOperation(_stenFailOp, _stenPassZPassOp, _stenPassZFailOp);
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setStencilRefVal(_refVal);
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setStencilFunc(_func);
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setStencilReadMask(_readMask);
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setStencilWriteMask(_writeMask);
}

/* Slot 0x60 (readFromContext): reads the context's current state back through `setRefVal` and
   `setFunc`. */
void igStencilFunctionAttr::readFromContext(igVisualContext* context) {
    setRefVal(context->getStencilRefVal());
    setFunc(context->getStencilFunc());
}

/* Stores `_func`; the next apply (slot 0x58) hands it to the visual context. */
void igStencilFunctionAttr::setFunc(IG_GFX_STENCIL_FUNCTION func) {
    _func = func;
}

/* Stores `_refVal`; the next apply (slot 0x58) hands it to the visual context. */
void igStencilFunctionAttr::setRefVal(unsigned int refVal) {
    _refVal = refVal;
}

/* Slot 0x58 (apply): hands `_enabled` to the visual context (igPsx2VisualContext's setters,
   called directly). */
void igStencilStateAttr::apply(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setStencilState(_enabled);
}

/* Slot 0x60 (readFromContext): reads the context's current state back through `setEnabled`. */
void igStencilStateAttr::readFromContext(igVisualContext* context) {
    setEnabled(context->getStencilState());
}

/* Stores `_enabled`; the next apply (slot 0x58) hands it to the visual context. */
void igStencilStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

/* Field callback (the meta field's invariance function): copies `_unitID` into `_cachedUnitID`
   whenever the field is set. */
void igTexGenMatrixAttr::unitIDInvariance(igTexGenMatrixAttr* attr) {
    attr->_cachedUnitID = attr->_unitID;
}

/* Slot 0x5C: sets `_unitID` and igAttr's `_cachedUnitID`. */
void igTexGenMatrixAttr::setCachedUnitID(short unitID) {
    _unitID = unitID;
    igAttr::setCachedUnitID(unitID);
}

/* Slot 0x40: igAttr's 0x40, then sets `_cachedUnitID` from `_unitID`. */
void igTexGenMatrixAttr::readFilePostProcess() {
    igAttr::readFilePostProcess();
    igAttr::setCachedUnitID(_unitID);
}

/* Slot 0x58 (apply): loads `m` as the context's matrix 0xE. */
void igTexGenMatrixAttr::apply(igVisualContext* context) {
    func_001BC9C0((igPsx2VisualContext*)context, 0xE, &m);
}

/* Slot 0x60 (readFromContext): reads the context's matrix 0xE back into `m`. */
void igTexGenMatrixAttr::readFromContext(igVisualContext* context) {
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

/* Slot 0x8C: returns a text description of the texture (image file name and fields) allocated
   from the pool (handbook 2.5). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", getDescription__13igTextureAttrFiP12igMemoryPool);

extern "C" int sscanf(const char* string, const char* format, ...);
extern "C" const char D_00426300[]; /* "%s %d %d %d %d %d %d %d %d" */
extern "C" const char D_004262E8[]; /* "NO_IMAGE" */

/* Parses a texture description and compares it with this attribute and its image name. */
int igTextureAttr::matchesDescription(const char* desc) {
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

/* Slot 0x60 (readFromContext): empty; igTextureAttr has nothing to read back from the context. */
void igTextureAttr::readFromContext(igVisualContext* context) {
}

/* Slot 0x40: an `_imageCount` of 0 becomes 1, then igAttr's 0x40. */
void igTextureAttr::readFilePostProcess() {
    if (!_imageCount) {
        _imageCount = 1;
    }
    igAttr::readFilePostProcess();
}

/* Slot 0x58 (apply): makes the context's texture from the images when there is no `_texId` yet
   (still asm). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", apply__13igTextureAttrFP15igVisualContext);

/* Called with an attribute and two values (0, 0 from 0x114410's mode 2) by three traversal
   functions; still asm, not read yet. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00113D50);

/* Returns the image of a mip level: `_image` for level 0, else `_imageMipMaps[level - 1]`. */
igImage* igTextureAttr::getImage(int level) {
    if (level == 0) {
        return _image;
    }
    return ((igImage**)_imageMipMaps->_data)[level - 1];
}

/* Slot 0x2C: frees its texture (slot 0x68), then igObject's 0x2C. */
void igTextureAttr::destruct() {
    releaseContextData();
    igObject::destruct();
}

/* Slot 0x68: frees `_texId` in the context it was made in and forgets both. */
void igTextureAttr::releaseContextData() {
    if (_texId != -1 && _vc) {
        _vc->freeTexture(_texId);
    }
    _texId = -1;
    _vc = NULL;
}

/* Slot 0x74: asks the capability manager whether the context supports the attribute (capability
   0x16). */
int igTextureBindAttr::getUnitCount(igCapabilityManager* manager) {
    return manager->getCapability(0x16);
}

/* Slot 0x60 (readFromContext): empty; igTextureBindAttr has nothing to read back from the
   context. */
void igTextureBindAttr::readFromContext(igVisualContext* context) {
}

/* Slot 0x68: forwards to `_texture`'s slot 0x68. */
void igTextureBindAttr::releaseContextData() {
    if (_texture) {
        _texture->releaseContextData();
    }
}

/* Slot 0x6C: forwards to `_texture`'s slot 0x6C. */
void igTextureBindAttr::vfunc6C(igVisualContext* context) {
    if (_texture) {
        _texture->vfunc6C(context);
    }
}

/* Slot 0x78: binds `_texture`'s id (or -1 for none) to `_unitID` without applying the texture. */
void igTextureBindAttr::vfunc78(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::bindTexture(_texture ? _texture->_texId : -1, _unitID);
}

/* Slot 0x58 (apply): applies `_texture` and binds its id to `_unitID`; with no texture it unbinds
   the unit. */
void igTextureBindAttr::apply(igVisualContext* context) {
    if (!_texture) {
        ((igPsx2VisualContext*)context)->igPsx2VisualContext::bindTexture(-1, _unitID);
    } else {
        _texture->apply(context);
        if (_texture->_texId >= 0) {
            ((igPsx2VisualContext*)context)->igPsx2VisualContext::bindTexture(_texture->_texId, _unitID);
        }
    }
}

/* Field callback (the meta field's invariance function): copies `_unitID` into `_cachedUnitID`
   whenever the field is set. */
void igTextureBindAttr::unitIDInvariance(igTextureBindAttr* attr) {
    attr->_cachedUnitID = attr->_unitID;
}

/* Slot 0x40: igAttr's 0x40, then sets `_cachedUnitID` from `_unitID`. */
void igTextureBindAttr::readFilePostProcess() {
    igAttr::readFilePostProcess();
    igAttr::setCachedUnitID(_unitID);
}

/* Slot 0x5C: sets `_unitID` and igAttr's `_cachedUnitID`. */
void igTextureBindAttr::setCachedUnitID(short unitID) {
    _unitID = unitID;
    igAttr::setCachedUnitID(unitID);
}

/* Picks igTextureBindAttr's apply path from the fast-apply flag (one of two pointer-to-member
   records, handbook 2.3); still asm. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00114110);

extern "C" bool func_001668A0(igRegistry* registry, int section, const char* name, bool* value, bool defaultValue, int a);
extern "C" void func_00114110(bool fastApply);

/* Reads the registry flag "enableIgTextureAttrFastApply" (default false) and hands it to
   0x114110. */
extern "C" void func_001141C0() {
    bool fastApply = false;
    func_001668A0(D_00470908->_registry, 7, "enableIgTextureAttrFastApply", &fastApply, false, 0);
    func_00114110(fastApply);
}

/* Slot 0x58 (apply): hands `_unitID`, `_mode` and `_texCoordIndex` to the visual context
   (igPsx2VisualContext's setters, called directly). */
void igTextureCoordSourceAttr::apply(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setTexCoordSource(_unitID, _mode, _texCoordIndex);
}

/* Slot 0x74: asks the capability manager whether the context supports the attribute (capability
   0x16). */
int igTextureCoordSourceAttr::getUnitCount(igCapabilityManager* manager) {
    return manager->getCapability(0x16);
}

/* Field callback (the meta field's invariance function): copies `_unitID` into `_cachedUnitID`
   whenever the field is set. */
void igTextureCoordSourceAttr::unitIDInvariance(igTextureCoordSourceAttr* attr) {
    attr->_cachedUnitID = attr->_unitID;
}

/* Slot 0x40: igAttr's 0x40, then sets `_cachedUnitID` from `_unitID`. */
void igTextureCoordSourceAttr::readFilePostProcess() {
    igAttr::readFilePostProcess();
    igAttr::setCachedUnitID(_unitID);
}

/* Slot 0x5C: sets `_unitID` and igAttr's `_cachedUnitID`. */
void igTextureCoordSourceAttr::setCachedUnitID(short unitID) {
    _unitID = unitID;
    igAttr::setCachedUnitID(unitID);
}

/* Slot 0x60 (readFromContext): reads `_unitID`'s coordinate source and index back. */
void igTextureCoordSourceAttr::readFromContext(igVisualContext* context) {
    IG_GFX_TEXTURE_COORD_SOURCE mode = _mode;
    int texCoordIndex;
    context->getTexCoordSource(_unitID, &mode, &texCoordIndex);
    _mode = mode;
    _texCoordIndex = texCoordIndex;
}

/* Slot 0x58 (apply): settles the apply type first (cube map when the context supports it and
   there is a first face, else sphere map), then applies as a texture (handbook 2.5). */
void igTextureCubeAttr::apply(igVisualContext* context) {
    if (_texId < 0) {
        switch (_applyType) {
        case NOT_SET:
            if (context->getCapability(0x15) && _cubeImage[0]) {
                _applyType = CUBE_MAP;
            } else {
                _applyType = SPHERE_MAP;
            }
            apply(context);
            break;
        case CUBE_MAP:
            if (_texId < 0) {
                _applyType = SPHERE_MAP;
                apply(context);
            }
            break;
        case SPHERE_MAP:
            igTextureAttr::apply(context);
            break;
        }
        if (_texId < 0) {
            return;
        }
    }
    igTextureAttr::apply(context);
}

/* Slot 0x2C: igTextureAttr's. */
void igTextureCubeAttr::destruct() {
    igTextureAttr::destruct();
}

/* Mode 1 drops the six cube faces; mode 2 calls 0x113D50 on the attribute. */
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

/* Field callback (the meta field's invariance function): copies `_unitID` into `_cachedUnitID`
   whenever the field is set. */
void igTextureFunctionAttr::unitIDInvariance(igTextureFunctionAttr* attr) {
    attr->_cachedUnitID = attr->_unitID;
}

/* Slot 0x5C: sets `_unitID` and igAttr's `_cachedUnitID`. */
void igTextureFunctionAttr::setCachedUnitID(short unitID) {
    _unitID = unitID;
    igAttr::setCachedUnitID(unitID);
}

/* Slot 0x40: igAttr's 0x40, then sets `_cachedUnitID` from `_unitID`. */
void igTextureFunctionAttr::readFilePostProcess() {
    igAttr::readFilePostProcess();
    igAttr::setCachedUnitID(_unitID);
}

extern "C" igMetaEnum* func_0019CB40();

/* Gives igTextureFunctionAttr's `_mode` field its enum function (0x19CB40). */
extern "C" void func_00114520() {
    ((igEnumMetaField*)igTextureFunctionAttr_k_mode)->_getMetaEnumFunction = func_0019CB40;
}

/* Slot 0x28: igObject's 0x28, then the defaults: texture and previous-stage arguments, a COMBINE2
   stage on colour and alpha. */
void igTextureFunctionAttr::construct() {
    igObject::construct();
    _arg0 = IG_MULTITEXTURE_ARGUMENT_TEXTURE;
    _arg1 = IG_MULTITEXTURE_ARGUMENT_PREV_STAGE_OUTPUT;
    _type = IG_MULTITEXTURE_STAGE_COMBINE2;
    _functionType = IG_MULTITEXTURE_FUNCTION_TYPE_COLOR_AND_ALPHA;
}

/* The context's multitexture extension (0x46F320). */
static igMultiTextureExt* sMultiTextureExt;

/* Slot 0x2C: when this is the last live igTextureFunctionAttr, forgets the cached multitexture
   extension; then igObject's 0x2C. */
void igTextureFunctionAttr::destruct() {
    if (!func_0015D920(getMeta(), true)) {
        sMultiTextureExt = NULL;
    }
    igObject::destruct();
}

/* Slot 0x50: returns igTextureFunctionAttr's meta object. */
igMetaObject* igTextureFunctionAttr::getMeta() {
    return _Meta;
}

/* Slot 0x60 (readFromContext): reads `_unitID`'s texture function back, and looks up the
   context's "igMultiTextureExt" the first time. */
void igTextureFunctionAttr::readFromContext(igVisualContext* context) {
    _mode = context->getTexStageFunc(_unitID);
    if (!sMultiTextureExt) {
        sMultiTextureExt = (igMultiTextureExt*)context->getExtension("igMultiTextureExt");
    }
}

/* Slot 0x74: asks the capability manager whether the context supports the attribute (capability
   0x16). */
int igTextureFunctionAttr::getUnitCount(igCapabilityManager* manager) {
    return manager->getCapability(0x16);
}

/* Sets `_type` and clears `_call_state`. */
void igTextureFunctionAttr::setType(TEXTURE_STAGE_TYPE type) {
    _type = type;
    _call_state = 0;
}

/* Slot 0x58 (apply): sets `_unitID`'s texture function, through the multitexture extension when
   there is one and `_call_state` is not 2. */
void igTextureFunctionAttr::apply(igVisualContext* context) {
    if (sMultiTextureExt) {
        TEXTURE_FUNCTION_TYPE functionType = _functionType;
        if (_call_state == 2) {
            ((igPsx2VisualContext*)context)->igPsx2VisualContext::setTexStageFunc(_unitID, _mode);
        } else {
            if (_unitID > 0) {
                sMultiTextureExt->setTexStageFunc(_unitID, functionType, _mode);
            }
            sMultiTextureExt->setTexStageType(_unitID, functionType, _type);
        }
    } else {
        ((igPsx2VisualContext*)context)->igPsx2VisualContext::setTexStageFunc(_unitID, _mode);
    }
}

/* Slot 0x58: finds a texture attribute of `_textureList` by description (its slot 0x90); a name
   with the image prefix at D_003ED758 returns that attribute's image instead. */
igObject* igTextureInfo::findObject(const char* name) {
    if (strncmp(name, D_003ED758, strlen(D_003ED758)) == 0) {
        name += strlen(D_003ED758);
        for (int i = 0; i < _textureList->_count; i++) {
            if (((igTextureAttr**)_textureList->_data)[i]->matchesDescription(name)) {
                return ((igTextureAttr**)_textureList->_data)[i]->getImage(0);
            }
        }
    } else {
        for (int i = 0; i < _textureList->_count; i++) {
            if (((igTextureAttr**)_textureList->_data)[i]->matchesDescription(name)) {
                return ((igTextureAttr**)_textureList->_data)[i];
            }
        }
    }
    return NULL;
}

/* Slot 0x54 (the IGB writer's hook): records a known texture attribute, or an image owned by one,
   under its description (handbook 2.5). */
bool igTextureInfo::resolve(igIGBFile* file, igObject* object) {
    bool result = false;
    char* desc;
    char* name;
    igRef<igObject> ref(object);
    igRef<igTextureAttr> attr(igDynamicCast<igTextureAttr>(ref));
    igMemoryPool* pool = g_default_mem_pool;
    if (attr) {
        char* attrName = attr->getDescription(1, pool);
        igTextureList* list = _textureList;
        if (list->find(attr) != -1 || findObject(attrName)) {
            result = func_00145B40(file, this, attrName, object);
        }
        pool->freeBlock(attrName);
    } else {
        igRef<igImage> image(igDynamicCast<igImage>(ref));
        if (D_0046F328 == NULL) {
            igMetaField* field = ig_meta_object_find_meta_field(igTextureAttr::_Meta, D_00425880);
            D_0046F328 = igDynamicCast<igObjectRefMetaField>(field);
        }
        if (image) {
            igRef<igTextureAttr> owner((igTextureAttr*)func_00162050(_textureList, D_0046F328, image));
            if (owner) {
                desc = owner->getDescription(1, pool);
                name = (char*)pool->allocDefault(strlen(desc) + 1 + strlen(D_003ED758));
                sprintf(name, D_00426358, D_003ED758, desc);
                result = func_00145B40(file, this, name, object);
                pool->freeBlock(name);
                pool->freeBlock(desc);
            }
        }
    }
    return result;
}


/* Slot 0x5C: returns the texture of `_textureList` with the same description, or adds this one to
   the list and returns it. */
igRef<igTextureAttr> igTextureInfo::vfunc5C(igTextureAttr** attr) {
    char* name = (*attr)->getDescription(1, g_default_mem_pool);
    igRef<igTextureAttr> texture((igTextureAttr*)findObject(name));
    if (!texture) {
        _textureList->append(*attr);
        texture = *attr;
    }
    g_default_mem_pool->freeBlock(name);
    return texture;
}

/* Slot 0x58 (apply): hands `_unitID`, `_isProjective` and `_m` to the visual context
   (igPsx2VisualContext's setters, called directly). */
void igTextureMatrixAttr::apply(igVisualContext* context) {
    ig_psx2_visual_context_set_current_texture_projective_state(context, _unitID, _isProjective);
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setMatrix(_unitID + 2, &_m);
}

/* Field callback (the meta field's invariance function): copies `_unitID` into `_cachedUnitID`
   whenever the field is set. */
void igTextureMatrixAttr::unitIDInvariance(igTextureMatrixAttr* attr) {
    attr->_cachedUnitID = attr->_unitID;
}

/* Slot 0x40: igAttr's 0x40, then sets `_cachedUnitID` from `_unitID`. */
void igTextureMatrixAttr::readFilePostProcess() {
    igAttr::readFilePostProcess();
    igAttr::setCachedUnitID(_unitID);
}

/* Slot 0x5C: sets `_unitID` and igAttr's `_cachedUnitID`. */
void igTextureMatrixAttr::setCachedUnitID(short unitID) {
    _unitID = unitID;
    igAttr::setCachedUnitID(unitID);
}

extern "C" bool ig_psx2_visual_context_get_current_texture_projective_state(igVisualContext* context, int unitID);

/* Slot 0x60 (readFromContext): reads the texture matrix of `_unitID` (matrix 2 + unit) and
   whether it is projective. */
void igTextureMatrixAttr::readFromContext(igVisualContext* context) {
    igMatrix44f matrix;
    context->getMatrix(_unitID + 2, matrix);
    setM(matrix);
    _isProjective = ig_psx2_visual_context_get_current_texture_projective_state(context, _unitID);
}

/* Stores `_m`; the next apply (slot 0x58) hands it to the visual context. */
void igTextureMatrixAttr::setM(const igMatrix44f& m) {
    _m = m;
}

/* Slot 0x74: asks the capability manager whether the context supports the attribute (capability
   0x16). */
int igTextureMatrixAttr::getUnitCount(igCapabilityManager* manager) {
    return manager->getCapability(0x16);
}

/* Field callback (the meta field's invariance function): copies `_unitID` into `_cachedUnitID`
   whenever the field is set. */
void igTextureMatrixStateAttr::unitIDInvariance(igTextureMatrixStateAttr* attr) {
    attr->_cachedUnitID = attr->_unitID;
}

/* Slot 0x58 (apply): hands `_unitID` and `_enabled` to the visual context (igPsx2VisualContext's
   setters, called directly). */
void igTextureMatrixStateAttr::apply(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setTextureMatrixState(_unitID, _enabled);
}

/* Slot 0x40: igAttr's 0x40, then sets `_cachedUnitID` from `_unitID`. */
void igTextureMatrixStateAttr::readFilePostProcess() {
    igAttr::readFilePostProcess();
    igAttr::setCachedUnitID(_unitID);
}

/* Slot 0x5C: sets `_unitID` and igAttr's `_cachedUnitID`. */
void igTextureMatrixStateAttr::setCachedUnitID(short unitID) {
    _unitID = unitID;
    igAttr::setCachedUnitID(unitID);
}

/* Slot 0x60 (readFromContext): reads the context's current state back through `setEnabled`. */
void igTextureMatrixStateAttr::readFromContext(igVisualContext* context) {
    setEnabled(context->getTextureMatrixState(_unitID));
}

/* Stores `_enabled`; the next apply (slot 0x58) hands it to the visual context. */
void igTextureMatrixStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

/* Slot 0x74: asks the capability manager whether the context supports the attribute (capability
   0x16). */
int igTextureMatrixStateAttr::getUnitCount(igCapabilityManager* manager) {
    return manager->getCapability(0x16);
}

/* Field callback (the meta field's invariance function): copies `_unitID` into `_cachedUnitID`
   whenever the field is set. */
void igTextureStateAttr::unitIDInvariance(igTextureStateAttr* attr) {
    attr->_cachedUnitID = attr->_unitID;
}

/* Slot 0x58 (apply): hands `_unitID` and `_enabled` to the visual context (igPsx2VisualContext's
   setters, called directly). */
void igTextureStateAttr::apply(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setTexEnable(_unitID, _enabled);
}

/* Slot 0x40: igAttr's 0x40, then sets `_cachedUnitID` from `_unitID`. */
void igTextureStateAttr::readFilePostProcess() {
    igAttr::readFilePostProcess();
    igAttr::setCachedUnitID(_unitID);
}

/* Slot 0x5C: sets `_unitID` and igAttr's `_cachedUnitID`. */
void igTextureStateAttr::setCachedUnitID(short unitID) {
    _unitID = unitID;
    igAttr::setCachedUnitID(unitID);
}

/* Slot 0x60 (readFromContext): reads the context's current state back through `setEnabled`. */
void igTextureStateAttr::readFromContext(igVisualContext* context) {
    setEnabled(context->getTexEnable(_unitID));
}

/* Stores `_enabled`; the next apply (slot 0x58) hands it to the visual context. */
void igTextureStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

/* Slot 0x74: asks the capability manager whether the context supports the attribute (capability
   0x16). */
int igTextureStateAttr::getUnitCount(igCapabilityManager* manager) {
    return manager->getCapability(0x16);
}

/* Slot 0x58 (apply): frees `_texture`'s id in the context when it has one. */
void igTextureUnloadAttr::apply(igVisualContext* context) {
    if (_texture && _texture->_texId != -1) {
        ((igPsx2VisualContext*)context)->igPsx2VisualContext::unloadTexture(_texture->_texId);
    }
}

/* Field callback (the meta field's invariance function): copies `_unitID` into `_cachedUnitID`
   whenever the field is set. */
void igTextureUnloadAttr::unitIDInvariance(igTextureUnloadAttr* attr) {
    attr->_cachedUnitID = attr->_unitID;
}

/* Slot 0x40: igAttr's 0x40, then sets `_cachedUnitID` from `_unitID`. */
void igTextureUnloadAttr::readFilePostProcess() {
    igAttr::readFilePostProcess();
    igAttr::setCachedUnitID(_unitID);
}

/* Slot 0x5C: sets `_unitID` and igAttr's `_cachedUnitID`. */
void igTextureUnloadAttr::setCachedUnitID(short unitID) {
    _unitID = unitID;
    igAttr::setCachedUnitID(unitID);
}

/* Slot 0x60 (readFromContext): empty; igTextureUnloadAttr has nothing to read back from the
   context. */
void igTextureUnloadAttr::readFromContext(igVisualContext* context) {
}

/* Slot 0x74: asks the capability manager whether the context supports the attribute (capability
   0x16). */
int igTextureUnloadAttr::getUnitCount(igCapabilityManager* manager) {
    return manager->getCapability(0x16);
}

/* Slot 0x58 (apply): sets the context's `_renderingTime` to `_time`. */
void igTimeAttr::apply(igVisualContext* context) {
    context->_renderingTime = _time;
}

/* Slot 0x60 (readFromContext): reads the context's current state back into `_time`. */
void igTimeAttr::readFromContext(igVisualContext* context) {
    _time = context->_renderingTime;
}

/* Slot 0x58 (apply): hands `_blendMatID` and `_m` to the visual context (igPsx2VisualContext's
   setters, called directly). */
void igVertexBlendMatrixAttr::apply(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setMatrix(_blendMatID + 10, &_m);
}

/* Field callback (the meta field's invariance function): copies `_blendMatID` into
   `_cachedUnitID` whenever the field is set. */
void igVertexBlendMatrixAttr::blendMatIDInvariance(igVertexBlendMatrixAttr* attr) {
    attr->_cachedUnitID = attr->_blendMatID;
}

/* Slot 0x5C: sets `_blendMatID` and igAttr's `_cachedUnitID`. */
void igVertexBlendMatrixAttr::setCachedUnitID(short unitID) {
    _blendMatID = unitID;
    igAttr::setCachedUnitID(unitID);
}

/* Slot 0x40: igAttr's 0x40, then sets `_cachedUnitID` from `_blendMatID`. */
void igVertexBlendMatrixAttr::readFilePostProcess() {
    igAttr::readFilePostProcess();
    igAttr::setCachedUnitID(_blendMatID);
}

/* Slot 0x60 (readFromContext): reads blend matrix `_blendMatID` (matrix 10 + id) back. */
void igVertexBlendMatrixAttr::readFromContext(igVisualContext* context) {
    igMatrix44f m;
    context->getMatrix(_blendMatID + 10, m);
    setM(m);
}

/* Stores `_m`; the next apply (slot 0x58) hands it to the visual context. */
void igVertexBlendMatrixAttr::setM(const igMatrix44f& m) {
    _m = m;
}

/* Slot 0x74: asks the capability manager whether the context supports the attribute (capability
   0xD). */
int igVertexBlendMatrixAttr::getUnitCount(igCapabilityManager* manager) {
    return manager->getCapability(0xD);
}

/* True when v is within 1e-6 of 1. */
static inline bool isNearOne(float v) {
    return v >= 0.999999f && v <= 1.000001f;
}

/* True when v is within 1e-6 of 0. */
static inline bool isNearZero(float v) {
    return v >= -1e-6f && v <= 1e-6f;
}

/* Stores the skeleton transform and its inverse and notes whether the transform is the
   identity to within 1e-6 per element. */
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

extern "C" void ig_matrix44f_multiply(igMatrix44f* out, const igMatrix44f* a, const igMatrix44f* b);
extern "C" void func_00115310(igVertexBlendMatrixListAttr* attr, igMatrix44f* transform, igMatrix44f* inverse);
extern igMetaField* igMatrixObject_k_m;

/* Slot 0x58 (apply): fills the matrix cache with each listed matrix (times the skeleton transform
   unless it is the identity) and loads them as the blend matrices. */
void igVertexBlendMatrixListAttr::apply(igVisualContext* context) {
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
            ig_matrix44f_multiply(&((igMatrix44f*)_matrixCache)[i], &_skeletonTransform, (igMatrix44f*)((char*)((igObject**)_matrixList->_data)[i] + igMatrixObject_k_m->_offset));
        }
    } else {
        for (i = 0; i < count; i++) {
            ig_matrix44f_copy(&((igMatrix44f*)_matrixCache)[i], (igMatrix44f*)((char*)((igObject**)_matrixList->_data)[i] + igMatrixObject_k_m->_offset));
        }
    }
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setBlendMatrices(count, (igMatrix44f*)_matrixCache);
}

/* Slot 0x60 (readFromContext): empty; igVertexBlendMatrixListAttr has nothing to read back from
   the context. */
void igVertexBlendMatrixListAttr::readFromContext(igVisualContext* context) {
}

/* Slot 0x2C: frees the matrix cache, then igObject's 0x2C. */
void igVertexBlendMatrixListAttr::destruct() {
    func_00160D80(this, _matrixCache);
    igObject::destruct();
}

/* Slot 0x58 (apply): hands `_enabled` to the visual context (igPsx2VisualContext's setters,
   called directly). */
void igVertexBlendStateAttr::apply(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setVertexBlendingEnabled(_enabled);
}

/* Slot 0x60 (readFromContext): reads the context's current state back through `setEnabled`. */
void igVertexBlendStateAttr::readFromContext(igVisualContext* context) {
    setEnabled(context->getVertexBlendingEnabled());
}

/* Stores `_enabled`; the next apply (slot 0x58) hands it to the visual context. */
void igVertexBlendStateAttr::setEnabled(bool enabled) {
    _enabled = enabled;
}

/* Slot 0x58 (apply): hands `_x`, `_y`, `_w`, `_h`, `_nearZ` and `_farZ` to the visual context
   (igPsx2VisualContext's setters, called directly). */
void igViewportAttr::apply(igVisualContext* context) {
    ((igPsx2VisualContext*)context)->igPsx2VisualContext::setViewport(_x, _y, _w, _h, _nearZ, _farZ);
}

/* Slot 0x60 (readFromContext): reads the viewport rectangle and depth range back. */
void igViewportAttr::readFromContext(igVisualContext* context) {
    int x, y, w, h;
    float nearZ, farZ;
    context->getViewport(&x, &y, &w, &h, &nearZ, &farZ);
    _x = x;
    _y = y;
    _w = w;
    _h = h;
    _nearZ = nearZ;
    _farZ = farZ;
}

/* Slot 0x58: makes an attribute of the class for the unit and fills it from the visual context's
   current state (slot 0x60); NULL without a class or a context. */
igRef<igAttr> igVisualContextAttrDefaultManager::createDefaultAttr(igMetaObject* meta, int unitID) {
    if (!meta || !_visualContext) {
        return NULL;
    }
    igObjectRef object = func_0015D390(meta, func_00160E30(this));
    igRef<igAttr> attr(igDynamicCast<igAttr>(object));
    if (attr) {
        attr->setCachedUnitID(unitID);
        attr->readFromContext(_visualContext);
    }
    return attr;
}

/* Slot 0x60 (readFromContext): empty; igAttr has nothing to read back from the context. */
void igAttr::readFromContext(igVisualContext* context) {
}

/* Slot 0x50: returns igVisualContextAttrDefaultManager's meta object. */
igMetaObject* igVisualContextAttrDefaultManager::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igViewportAttr's meta object. */
igMetaObject* igViewportAttr::getMeta() {
    return _Meta;
}

/* Slot 0x78: sets the viewport rectangle and depth range. */
void igViewportAttr::setViewport(int x, int y, int w, int h, float nearZ, float farZ) {
    _x = x;
    _y = y;
    _w = w;
    _h = h;
    _nearZ = nearZ;
    _farZ = farZ;
}

/* Slot 0x54: empty in igAttr. */
void igAttr::vfunc54() {
}

/* Slot 0x64: empty in igAttr. */
void igAttr::vfunc64() {
}

/* Slot 0x68: empty in igAttr (nothing held in the context). */
void igAttr::releaseContextData() {
}

/* Slot 0x70: empty in igAttr. */
void igAttr::vfunc70() {
}

/* Slot 0x74: igAttr's answer to the capability check is always 1 (supported). */
int igAttr::getUnitCount(igCapabilityManager* manager) {
    return 1;
}

/* Slot 0x50: returns igVertexBlendStateAttr's meta object. */
igMetaObject* igVertexBlendStateAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igVertexBlendMatrixListAttr's meta object. */
igMetaObject* igVertexBlendMatrixListAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igVertexBlendMatrixAttr's meta object. */
igMetaObject* igVertexBlendMatrixAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igTimeAttr's meta object. */
igMetaObject* igTimeAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igTextureUnloadAttr's meta object. */
igMetaObject* igTextureUnloadAttr::getMeta() {
    return _Meta;
}

/* Stores `_texture`; the next apply (slot 0x58) hands it to the visual context. */
void igTextureUnloadAttr::setTexture(igTextureAttr* texture) {
    _texture = texture;
}

/* Slot 0x50: returns igTextureStateAttr's meta object. */
igMetaObject* igTextureStateAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igTextureMatrixStateAttr's meta object. */
igMetaObject* igTextureMatrixStateAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igTextureMatrixAttr's meta object. */
igMetaObject* igTextureMatrixAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igTextureInfo's meta object. */
igMetaObject* igTextureInfo::getMeta() {
    return _Meta;
}

/* Returns `_type`. */
igTextureFunctionAttr::TEXTURE_STAGE_TYPE igTextureFunctionAttr::getType() {
    return _type;
}

/* Stores `_functionType`; the next apply (slot 0x58) hands it to the visual context. */
void igTextureFunctionAttr::setFunctionType(TEXTURE_FUNCTION_TYPE arg) {
    _functionType = arg;
}

/* Returns `_functionType`. */
igTextureFunctionAttr::TEXTURE_FUNCTION_TYPE igTextureFunctionAttr::getFunctionType() {
    return _functionType;
}

/* Slot 0x50: returns igTextureCubeAttr's meta object. */
igMetaObject* igTextureCubeAttr::getMeta() {
    return _Meta;
}

/* Stores `_magFilter`; the next apply (slot 0x58) hands it to the visual context. */
void igTextureAttr::setMagFilter(IG_GFX_TEXTURE_FILTER arg) {
    _magFilter = arg;
}

/* Stores `_minFilter`; the next apply (slot 0x58) hands it to the visual context. */
void igTextureAttr::setMinFilter(IG_GFX_TEXTURE_FILTER arg) {
    _minFilter = arg;
}

/* Stores `_wrapS`; the next apply (slot 0x58) hands it to the visual context. */
void igTextureAttr::setWrapS(IG_GFX_TEXTURE_WRAP arg) {
    _wrapS = arg;
}

/* Stores `_wrapT`; the next apply (slot 0x58) hands it to the visual context. */
void igTextureAttr::setWrapT(IG_GFX_TEXTURE_WRAP arg) {
    _wrapT = arg;
}

/* Slot 0x88: sets `_vc`, the context that holds the texture. */
void igTextureAttr::setVisualContext(igVisualContext* vc) {
    _vc = vc;
}

/* Slot 0x50: returns igTextureCoordSourceAttr's meta object. */
igMetaObject* igTextureCoordSourceAttr::getMeta() {
    return _Meta;
}

/* Stores `_mode`; the next apply (slot 0x58) hands it to the visual context. */
void igTextureCoordSourceAttr::setMode(IG_GFX_TEXTURE_COORD_SOURCE mode) {
    _mode = mode;
}

/* Stores `_texCoordIndex`; the next apply (slot 0x58) hands it to the visual context. */
void igTextureCoordSourceAttr::setTexCoordIndex(int arg) {
    _texCoordIndex = arg;
}

/* Slot 0x50: returns igTextureBindAttr's meta object. */
igMetaObject* igTextureBindAttr::getMeta() {
    return _Meta;
}

/* Slot 0x7C: sets `_texture`. */
void igTextureBindAttr::setTexture(igTextureAttr* texture) {
    _texture = texture;
}

/* Slot 0x50: returns igTextureAttr's meta object. */
igMetaObject* igTextureAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igTexGenMatrixAttr's meta object. */
igMetaObject* igTexGenMatrixAttr::getMeta() {
    return _Meta;
}

/* Stores `m`; the next apply (slot 0x58) hands it to the visual context. */
void igTexGenMatrixAttr::setM(const igMatrix44f& matrix) {
    m = matrix;
}

/* Slot 0x50: returns igStencilStateAttr's meta object. */
igMetaObject* igStencilStateAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igStencilFunctionAttr's meta object. */
igMetaObject* igStencilFunctionAttr::getMeta() {
    return _Meta;
}

/* Returns `_refVal`. */
unsigned int igStencilFunctionAttr::getRefVal() {
    return _refVal;
}

/* Slot 0x84: sets the three stencil operations. */
void igStencilFunctionAttr::vfunc84(IG_GFX_STENCIL_OPERATION stenFailOp, IG_GFX_STENCIL_OPERATION stenPassZPassOp,
                                    IG_GFX_STENCIL_OPERATION stenPassZFailOp) {
    _stenFailOp = stenFailOp;
    _stenPassZPassOp = stenPassZPassOp;
    _stenPassZFailOp = stenPassZFailOp;
}

/* Slot 0x88: returns the three stencil operations through the pointers. */
void igStencilFunctionAttr::vfunc88(IG_GFX_STENCIL_OPERATION* stenFailOp, IG_GFX_STENCIL_OPERATION* stenPassZPassOp,
                                    IG_GFX_STENCIL_OPERATION* stenPassZFailOp) {
    *stenFailOp = _stenFailOp;
    *stenPassZPassOp = _stenPassZPassOp;
    *stenPassZFailOp = _stenPassZFailOp;
}

/* Stores `_readMask`; the next apply (slot 0x58) hands it to the visual context. */
void igStencilFunctionAttr::setReadMask(unsigned int arg) {
    _readMask = arg;
}

/* Stores `_writeMask`; the next apply (slot 0x58) hands it to the visual context. */
void igStencilFunctionAttr::setWriteMask(unsigned int arg) {
    _writeMask = arg;
}

/* Slot 0x50: returns igShadeModelAttr's meta object. */
igMetaObject* igShadeModelAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igRenderListAttr's meta object. */
igMetaObject* igRenderListAttr::getMeta() {
    return _Meta;
}

/* Slot 0x78: sets `_vc`, the context that holds the render list. */
void igRenderListAttr::setVisualContext(igVisualContext* vc) {
    _vc = vc;
}

/* Slot 0x50: returns igProjectionMatrixAttr's meta object. */
igMetaObject* igProjectionMatrixAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igPixelPipelineModeAttr's meta object. */
igMetaObject* igPixelPipelineModeAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igNormalizeNormalsStateAttr's meta object. */
igMetaObject* igNormalizeNormalsStateAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igMultiPassStateAttr's meta object. */
igMetaObject* igMultiPassStateAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igModelViewMatrixAttr's meta object. */
igMetaObject* igModelViewMatrixAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igMatrixOptStateAttr's meta object. */
igMetaObject* igMatrixOptStateAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igMaterialModeAttr's meta object. */
igMetaObject* igMaterialModeAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igMaterialAttr's meta object. */
igMetaObject* igMaterialAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igLightingStateAttr's meta object. */
igMetaObject* igLightingStateAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igLightStateAttr's meta object. */
igMetaObject* igLightStateAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igLightAttr's meta object. */
igMetaObject* igLightAttr::getMeta() {
    return _Meta;
}

/* Slot 0x98: sets `_vc`, the context that holds the light. */
void igLightAttr::setVisualContext(igVisualContext* vc) {
    _vc = vc;
}

/* Slot 0x50: returns igGeometrySetAttr's meta object. */
igMetaObject* igGeometrySetAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igGeometryMaskAttr's meta object. */
igMetaObject* igGeometryMaskAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igGeometryAttr1_5's meta object. */
igMetaObject* igGeometryAttr1_5::getMeta() {
    return _Meta;
}

/* Slot 0xA4: returns `_stripLengths`. */
igRef<igPrimLengthArray> igGeometryAttr1_5::getStripLengths() {
    return _stripLengths;
}

/* Returns the length of strip `index` from `_stripLengths` (its slot 0x64). */
unsigned int igGeometryAttr1_5::getPrimLength(int index) {
    return _stripLengths->getLength(index);
}

/* Slot 0x50: returns igGeometryAttr's meta object. */
igMetaObject* igGeometryAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igGenericAttrDefaultManager's meta object. */
igMetaObject* igGenericAttrDefaultManager::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igFogStateAttr's meta object. */
igMetaObject* igFogStateAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igFogAttr's meta object. */
igMetaObject* igFogAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igDisplayListAttr's meta object. */
igMetaObject* igDisplayListAttr::getMeta() {
    return _Meta;
}

/* Slot 0x68: empties `_contents` (the count only). */
void igDisplayListAttr::releaseContextData() {
    _contents->_count = 0;
}

/* Slot 0x50: returns igDepthWriteStateAttr's meta object. */
igMetaObject* igDepthWriteStateAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igDepthStateAttr's meta object. */
igMetaObject* igDepthStateAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igCullFaceAttr's meta object. */
igMetaObject* igCullFaceAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igColorMaskAttr's meta object. */
igMetaObject* igColorMaskAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igColorAttr's meta object. */
igMetaObject* igColorAttr::getMeta() {
    return _Meta;
}

/* Sets `_color` and repacks it into `_colorPacked`. */
void igColorAttr::setColor(const igVec4f& color) {
    _color.x = color.x;
    _color.y = color.y;
    _color.z = color.z;
    _color.w = color.w;
    colorInvariance(this);
}

/* Slot 0x50: returns igClippingStateAttr's meta object. */
igMetaObject* igClippingStateAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igClearAttr's meta object. */
igMetaObject* igClearAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igBlendStateAttr's meta object. */
igMetaObject* igBlendStateAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igBlendMatrixPaletteAttr's meta object. */
igMetaObject* igBlendMatrixPaletteAttr::getMeta() {
    return _Meta;
}

/* Slot 0x40: a `_capacity` of 0 becomes `_currentMatrixCount`. */
void igBlendMatrixPaletteAttr::readFilePostProcess() {
    if (_capacity == 0) {
        _capacity = _currentMatrixCount;
    }
}

/* Slot 0x50: returns igBlendMatricesAttr's meta object. */
igMetaObject* igBlendMatricesAttr::getMeta() {
    return _Meta;
}

/* Slot 0x40: a `_matrixCacheCapacity` of 0 becomes `_currentMatrixCount`. */
void igBlendMatricesAttr::readFilePostProcess() {
    if (_matrixCacheCapacity == 0) {
        _matrixCacheCapacity = _currentMatrixCount;
    }
}

/* Slot 0x50: returns igAttrPool's meta object. */
igMetaObject* igAttrPool::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAttrDefaultManager's meta object. */
igMetaObject* igAttrDefaultManager::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAlphaStateAttr's meta object. */
igMetaObject* igAlphaStateAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAlphaFunctionAttr's meta object. */
igMetaObject* igAlphaFunctionAttr::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igAttrList's meta object. */
igMetaObject* igAttrList::getMeta() {
    return _Meta;
}

/* Slot 0x34: runs slot 0x44 (shrinks the storage to the count). */
void igObjectList::writeObjectPreProcess() {
    clean();
}

/* Slot 0x50: returns igObjectList's meta object. */
igMetaObject* igObjectList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igNonRefCountedAttrList's meta object. */
igMetaObject* igNonRefCountedAttrList::getMeta() {
    return _Meta;
}

/* Slot 0x34: runs slot 0x44 (shrinks the storage to the count). */
void igNonRefCountedObjectList::writeObjectPreProcess() {
    clean();
}

/* Slot 0x50: returns igNonRefCountedObjectList's meta object. */
igMetaObject* igNonRefCountedObjectList::getMeta() {
    return _Meta;
}

/* Slot 0x58: the element class, igObject. */
igMetaObject* igNonRefCountedObjectList::getElementMeta() {
    return igObject::_Meta;
}

/* Slot 0x50: returns igAttrListList's meta object. */
igMetaObject* igAttrListList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igGeometryAttrList's meta object. */
igMetaObject* igGeometryAttrList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igTextureList's meta object. */
igMetaObject* igTextureList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igBlendMatrixPaletteAttrList's meta object. */
igMetaObject* igBlendMatrixPaletteAttrList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igLightList's meta object. */
igMetaObject* igLightList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igLightStateAttrList's meta object. */
igMetaObject* igLightStateAttrList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igModelViewMatrixAttrList's meta object. */
igMetaObject* igModelViewMatrixAttrList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igVec3fList's meta object. */
igMetaObject* igVec3fList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igDataList's meta object. */
igMetaObject* igDataList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igImageMipMapList's meta object. */
igMetaObject* igImageMipMapList::getMeta() {
    return _Meta;
}

/* Slot 0x50: returns igNamedObject's meta object. */
igMetaObject* igNamedObject::getMeta() {
    return _Meta;
}

/* Slot 0x58: the element class, igObject. */
igMetaObject* igObjectList::getElementMeta() {
    return igObject::_Meta;
}

/* Slot 0x50: returns igVisualAttribute's meta object. */
igMetaObject* igVisualAttribute::getMeta() {
    return _Meta;
}

/* Slot 0x58 of igTNonRefCountedObjectList<igAttr>: returns the element class's meta object
   (igAttr), the type the list holds. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116460);

/* Slot 0x54 of igTDataList<igVec3f>: returns the element size, 12 bytes. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116470);

/* Slot 0x54 of igTDataList<igObject*>: returns the element size, 4 bytes. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116480);

/* Binary search of an object list by element address: the index of an equal element, else where
   the key would be inserted. */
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

/* Slot 0x58 of igTObjectList<igBlendMatrixPaletteAttr>: returns the element class's meta object
   (igBlendMatrixPaletteAttr), the type the list holds. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116530);

/* Slot 0x58 of igTObjectList<igLightStateAttr>: returns the element class's meta object
   (igLightStateAttr), the type the list holds. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116540);

/* Slot 0x58 of igTObjectList<igLightAttr>: returns the element class's meta object (igLightAttr),
   the type the list holds. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116550);

/* Slot 0x58 of igTObjectList<igModelViewMatrixAttr>: returns the element class's meta object
   (igModelViewMatrixAttr), the type the list holds. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116560);

/* Slot 0x58 of igTObjectList<igTextureAttr>: returns the element class's meta object
   (igTextureAttr), the type the list holds. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116570);

/* Slot 0x58 of igTObjectList<igGeometryAttr>: returns the element class's meta object
   (igGeometryAttr), the type the list holds. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116580);

/* Slot 0x58 of igTObjectList<igImage>: returns the element class's meta object (igImage), the
   type the list holds. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116590);

/* Slot 0x58 of igTObjectList<igAttrList>: returns the element class's meta object (igAttrList),
   the type the list holds. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_001165A0);

/* Slot 0x58 of igTObjectList<igAttr>: returns the element class's meta object (igAttr), the type
   the list holds. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_001165B0);

/* Slot 0x44 of igTDataList<igVec3f>: shrinks the storage to the element count when the capacity
   is larger (0x13A370 with 12-byte elements). */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_001165C0);

/* Deleting destructor of the template instance igRef<igModelViewMatrixAttr>: drops the held
   reference (the object is released when its count reaches zero) and frees the holder itself when
   the flags ask for it. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_001165F0);

/* Deleting destructor of an igRef<T> instance whose T the label does not name: drops the held
   reference and frees the holder when the flags ask for it. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116670);

/* Deleting destructor of an igRef<T> instance whose T the label does not name: drops the held
   reference and frees the holder when the flags ask for it. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_001166F0);

/* Deleting destructor of an igRef<T> instance whose T the label does not name: drops the held
   reference and frees the holder when the flags ask for it. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116770);

/* Deleting destructor of the template instance igRef<igThread>: drops the held reference (the
   object is released when its count reaches zero) and frees the holder itself when the flags ask
   for it. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_001167F0);

/* Returns igDataList's meta object as it is, without registering (for subclasses' arkRegister). */
igMetaObject* igDataList::getStaticMeta() {
    return _Meta;
}

/* Slot 0x84: sets `_arg` unless the thread runs (slot 0x78); fails when it does. */
igResult igThread::setArg(void* arg) {
    if (!isRunning()) {
        _arg = arg;
        return D_0042B270;
    }
    return D_0042B278;
}

/* Slot 0x7C: sets `_function` unless the thread runs (slot 0x78); fails when it does. */
igResult igThread::setFunction(void* function) {
    if (!isRunning()) {
        _function = function;
        return D_0042B270;
    }
    return D_0042B278;
}

/* Deleting destructor of an igRef<T> instance whose T the label does not name: drops the held
   reference and frees the holder when the flags ask for it. */
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_1027D0", func_00116960);
