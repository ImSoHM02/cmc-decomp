#include "common.h"
#include "alchemy/igMetaObject.h"
#include "alchemy/igMetaField.h"
#include "alchemy/igArkCore.h"
#include "alchemy/igObjectRefMetaField.h"
#include "alchemy/ssBlendFunctionAttr.h"

/* The game's module file: it registers the game's four Alchemy classes (ssTimeTransform,
 * ssExBlendFunctionAttr, ssCustomAnimationCombiner, ssBlendFunctionAttr) with the ark core.
 * Each class has a registration function (queued by a one-line thunk), a getClassMeta that
 * registers the class on first use, a field-setup callback and, unless abstract, a function
 * that builds a temporary instance to read its vtable.
 *
 * Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

/* The object ig_animation_instantiate_from_pool makes for ssCustomAnimationCombiner's static (D_00503368). */
class UnkAnimTimer : public igObject {
public:
    /* 0x08 */ char pad08[0x28];
    /* 0x30 */ long active;
};

extern "C" {

extern igMetaObject *_Meta__14igMaterialAttr; /* igMaterialAttr::_Meta */
extern igMetaObject *_Meta__19igBlendFunctionAttr; /* igBlendFunctionAttr::_Meta */
extern igMetaObject *_Meta__19igAnimationCombiner; /* igAnimationCombiner::_Meta */

extern igRef<UnkAnimTimer> D_00503368;

igObjectRef arkRegister__19igBlendFunctionAttrFv(void);
void registerClass__14igMaterialAttrFv(void);
igMetaField *func_0011EDB0(igMemoryPool *pool);
igMetaField *ig_float_meta_field_instantiate_from_pool(igMemoryPool *pool);
igMetaField *func_0012FF10(igMemoryPool *pool);
void ig_float_meta_field_set_default_value(igMetaField *field, float value);
void *func_00159600(int arg);
void func_0015E080(void (*cleanup)(void), igMetaObject *(*proxy)(void));
igMetaObject *getStaticMeta__7igGroupFv(void);
igObjectRef arkRegister__7igGroupFv(void);
igObjectRef arkRegister__19igAnimationCombinerFv(void);
igMetaObject *getClassMeta__19igAnimationCombinerFv(void);
UnkAnimTimer *ig_animation_instantiate_from_pool(void *arg);

void ss_module_register(void);
void ss_module_init(void);
void registerClass__15ssTimeTransformFv(void);
igObjectRef arkRegister__15ssTimeTransformFv(void);
igMetaObject *getClassMeta__15ssTimeTransformFv(void);
void arkRegisterFields__15ssTimeTransformFv(void);
void *instantiateVtable__21ssExBlendFunctionAttrFv(void);
void registerClass__21ssExBlendFunctionAttrFv(void);
igObjectRef arkRegister__21ssExBlendFunctionAttrFv(void);
igMetaObject *getClassMeta__21ssExBlendFunctionAttrFv(void);
igMetaObject *func_00341120(void);
void arkRegisterFields__21ssExBlendFunctionAttrFv(void);
void *instantiateVtable__25ssCustomAnimationCombinerFv(void);
void registerClass__25ssCustomAnimationCombinerFv(void);
igObjectRef arkRegister__25ssCustomAnimationCombinerFv(void);
igMetaObject *getClassMeta__25ssCustomAnimationCombinerFv(void);
igMetaObject *func_003415B0(void);
void arkRegisterFields__25ssCustomAnimationCombinerFv(void);
void func_003415E0(void);
void func_003415F0(void);
void *instantiateVtable__19ssBlendFunctionAttrFv(void);
void registerClass__19ssBlendFunctionAttrFv(void);
igObjectRef arkRegister__19ssBlendFunctionAttrFv(void);
igMetaObject *getClassMeta__19ssBlendFunctionAttrFv(void);
void arkRegisterFields__19ssBlendFunctionAttrFv(void);
igMetaObject *getMeta__25ssCustomAnimationCombinerFv(void);
void func_00341A20(void);
void func_00341AA0(void);

}

/* The four classes' _Meta and the index storage of their fields. */
extern "C" {
igMetaObject *_Meta__15ssTimeTransform;
igMetaField* ssTimeTransform_k_bias;
igMetaField* ssTimeTransform_k_scale;
igMetaField* ssTimeTransform_k_duration;
igMetaObject *_Meta__21ssExBlendFunctionAttr;
igMetaField* ssExBlendFunctionAttr_k_haveVertexColor;
igMetaObject *_Meta__25ssCustomAnimationCombiner;
igMetaObject *_Meta__19ssBlendFunctionAttr;
igMetaField* ssBlendFunctionAttr_k_alpha;
igMetaField* ssBlendFunctionAttr_k_haveVertexColor;
igMetaField* ssBlendFunctionAttr_k_linkMaterial;
}

/* Called by app_register_modules: queues the four registrations. */
void ss_module_register(void) {
    registerClass__15ssTimeTransformFv();
    registerClass__21ssExBlendFunctionAttrFv();
    registerClass__25ssCustomAnimationCombinerFv();
    registerClass__19ssBlendFunctionAttrFv();
}

/* Module init; each registration calls it first. */
void ss_module_init(void) {
    static bool initialized = false;

    if (!initialized) {
        initialized = true;
    }
}

/* ssTimeTransform (abstract, an igGroup) */

/* Queues ssTimeTransform's registration with the ark core (registerClass). */
void registerClass__15ssTimeTransformFv(void) {
    func_0015E780(arkRegister__15ssTimeTransformFv);
}

/* Registers ssTimeTransform (abstract, igGroup parent, 0x2C bytes) and returns the reference to its meta. */
igObjectRef arkRegister__15ssTimeTransformFv(void) {
    ss_module_init();
    igObjectRef meta(func_0015E830(1, &_Meta__15ssTimeTransform, arkRegister__7igGroupFv, getStaticMeta__7igGroupFv, getClassMeta__15ssTimeTransformFv,
                                       "ssTimeTransform", 0x2C, NULL, NULL, arkRegisterFields__15ssTimeTransformFv, NULL,
                                       NULL));
    return meta;
}

/* ssTimeTransform's getClassMeta: registers the class when its meta is missing or unregistered, then returns _Meta__15ssTimeTransform. */
igMetaObject *getClassMeta__15ssTimeTransformFv(void) {
    if (_Meta__15ssTimeTransform == NULL || !_Meta__15ssTimeTransform->isRegistered()) {
        registerClass__15ssTimeTransformFv();
    }
    return _Meta__15ssTimeTransform;
}

/* ssTimeTransform's field setup: three float fields _bias, _scale and _duration at 0x20-0x28. */
void arkRegisterFields__15ssTimeTransformFv(void) {
    static igMetaFieldFactory types[] = { ig_float_meta_field_instantiate_from_pool, ig_float_meta_field_instantiate_from_pool, ig_float_meta_field_instantiate_from_pool };
    static const char *names[] = { "_bias", "_scale", "_duration" };
    static igMetaField **indices[] = { &ssTimeTransform_k_bias, &ssTimeTransform_k_scale, &ssTimeTransform_k_duration };
    static int offsets[] = { 0x20, 0x24, 0x28 };
    igMetaObject *meta = _Meta__15ssTimeTransform;
    int base = ig_meta_object_get_meta_field_count(_Meta__15ssTimeTransform);

    ig_meta_object_append_meta_fields(meta, types, 3);
    func_0015DBF0(meta, names, indices, offsets, base);
}

/* ssExBlendFunctionAttr (an igBlendFunctionAttr) */

/* ssExBlendFunctionAttr's instantiateVtable: builds a temporary instance (vtable __vt__21ssExBlendFunctionAttr) and returns its vtable word. */
INCLUDE_ASM("asm/nonmatchings/game/game_340C20", instantiateVtable__21ssExBlendFunctionAttrFv);

/* Queues ssExBlendFunctionAttr's registration (registerClass). */
void registerClass__21ssExBlendFunctionAttrFv(void) {
    func_0015E780(arkRegister__21ssExBlendFunctionAttrFv);
}

/* Registers ssExBlendFunctionAttr (an igBlendFunctionAttr, 0x28 bytes) and returns the reference to its meta. */
igObjectRef arkRegister__21ssExBlendFunctionAttrFv(void) {
    ss_module_init();
    igObjectRef meta(func_0015E830(0, &_Meta__21ssExBlendFunctionAttr, arkRegister__19igBlendFunctionAttrFv, func_00341120, getClassMeta__21ssExBlendFunctionAttrFv,
                                       "ssExBlendFunctionAttr", 0x28, instantiateVtable__21ssExBlendFunctionAttrFv, NULL,
                                       arkRegisterFields__21ssExBlendFunctionAttrFv, NULL, NULL));
    return meta;
}

/* ssExBlendFunctionAttr's getClassMeta: registers on first use, returns _Meta__21ssExBlendFunctionAttr. */
igMetaObject *getClassMeta__21ssExBlendFunctionAttrFv(void) {
    if (_Meta__21ssExBlendFunctionAttr == NULL || !_Meta__21ssExBlendFunctionAttr->isRegistered()) {
        registerClass__21ssExBlendFunctionAttrFv();
    }
    return _Meta__21ssExBlendFunctionAttr;
}

/* Out-of-line copy of the inline getter of igBlendFunctionAttr::_Meta, passed as the parent's meta getter. */
igMetaObject *func_00341120(void) {
    return _Meta__19igBlendFunctionAttr;
}

/* ssExBlendFunctionAttr's field setup: the bool _haveVertexColor at 0x24. */
void arkRegisterFields__21ssExBlendFunctionAttrFv(void) {
    static igMetaFieldFactory types[] = { func_0012FF10 };
    static const char *names[] = { "_haveVertexColor" };
    static igMetaField **indices[] = { &ssExBlendFunctionAttr_k_haveVertexColor };
    static int offsets[] = { 0x24 };
    igMetaObject *meta = _Meta__21ssExBlendFunctionAttr;
    int base = ig_meta_object_get_meta_field_count(_Meta__21ssExBlendFunctionAttr);

    ig_meta_object_append_meta_fields(meta, types, 1);
    func_0015DBF0(meta, names, indices, offsets, base);
}

/* ssCustomAnimationCombiner (an igAnimationCombiner) */

/* ssCustomAnimationCombiner's instantiateVtable: builds a temporary instance (vtable __vt__25ssCustomAnimationCombiner), returns its vtable word and destroys it through __dt__19igAnimationCombinerFv. */
INCLUDE_ASM("asm/nonmatchings/game/game_340C20", instantiateVtable__25ssCustomAnimationCombinerFv);

/* igAnimationCombiner's destructor, the copy this file keeps: releases the members, steps the vtable down to igAnimationSystem and igNamedObject, and frees the object when asked. */
INCLUDE_ASM("asm/nonmatchings/game/game_340C20", __dt__19igAnimationCombinerFv);

/* Queues ssCustomAnimationCombiner's registration (registerClass). */
void registerClass__25ssCustomAnimationCombinerFv(void) {
    func_0015E780(arkRegister__25ssCustomAnimationCombinerFv);
}

/* Registers ssCustomAnimationCombiner (an igAnimationCombiner, 0x40 bytes, with a setup callback) and returns the reference to its meta. */
igObjectRef arkRegister__25ssCustomAnimationCombinerFv(void) {
    ss_module_init();
    igObjectRef meta(func_0015E830(0, &_Meta__25ssCustomAnimationCombiner, arkRegister__19igAnimationCombinerFv, func_003415B0, getClassMeta__25ssCustomAnimationCombinerFv,
                                       "ssCustomAnimationCombiner", 0x40, instantiateVtable__25ssCustomAnimationCombinerFv, NULL,
                                       arkRegisterFields__25ssCustomAnimationCombinerFv, func_003415E0, NULL));
    return meta;
}

/* ssCustomAnimationCombiner's getClassMeta: registers on first use, returns _Meta__25ssCustomAnimationCombiner. */
igMetaObject *getClassMeta__25ssCustomAnimationCombinerFv(void) {
    if (_Meta__25ssCustomAnimationCombiner == NULL || !_Meta__25ssCustomAnimationCombiner->isRegistered()) {
        registerClass__25ssCustomAnimationCombinerFv();
    }
    return _Meta__25ssCustomAnimationCombiner;
}

/* Out-of-line copy of the inline getter of igAnimationCombiner::_Meta, passed as the parent's meta getter. */
igMetaObject *func_003415B0(void) {
    return _Meta__19igAnimationCombiner;
}

/* The class has no fields of its own: it is written to files as an igAnimationCombiner. */
void arkRegisterFields__25ssCustomAnimationCombinerFv(void) {
    func_0015E080(func_003415F0, _Meta__25ssCustomAnimationCombiner->_writeProxy = getClassMeta__19igAnimationCombinerFv);
}

/* The setup callback passed to func_0015E830: creates the static object (func_00341A20). */
void func_003415E0(void) {
    func_00341A20();
}

/* The cleanup callback registered through func_0015E080: releases the static object (func_00341AA0). */
void func_003415F0(void) {
    func_00341AA0();
}

/* Makes an ssBlendFunctionAttr in the pool (the game's attribute makers call it), registering the class first. */
ssBlendFunctionAttr *ssBlendFunctionAttr::instantiateFromPool(igMemoryPool *pool) {
    registerClass__19ssBlendFunctionAttrFv();
    return (ssBlendFunctionAttr *)func_0015D620(_Meta__19ssBlendFunctionAttr, pool);
}

/* ssBlendFunctionAttr (an igBlendFunctionAttr) */

/* ssBlendFunctionAttr's instantiateVtable: builds a temporary instance (vtable __vt__19ssBlendFunctionAttr) and returns its vtable word. */
INCLUDE_ASM("asm/nonmatchings/game/game_340C20", instantiateVtable__19ssBlendFunctionAttrFv);

/* Queues ssBlendFunctionAttr's registration (registerClass). */
void registerClass__19ssBlendFunctionAttrFv(void) {
    func_0015E780(arkRegister__19ssBlendFunctionAttrFv);
}

/* Registers ssBlendFunctionAttr (an igBlendFunctionAttr, 0x30 bytes, needing igMaterialAttr first) and returns the reference to its meta. */
igObjectRef arkRegister__19ssBlendFunctionAttrFv(void) {
    static igRegisterClassFunction dependencies[] = { registerClass__14igMaterialAttrFv };

    ss_module_init();
    igObjectRef meta(func_0015E830(0, &_Meta__19ssBlendFunctionAttr, arkRegister__19igBlendFunctionAttrFv, func_00341120, getClassMeta__19ssBlendFunctionAttrFv,
                                       "ssBlendFunctionAttr", 0x30, instantiateVtable__19ssBlendFunctionAttrFv, NULL,
                                       arkRegisterFields__19ssBlendFunctionAttrFv, NULL, dependencies));
    return meta;
}

/* ssBlendFunctionAttr's getClassMeta: registers on first use, returns _Meta__19ssBlendFunctionAttr. */
igMetaObject *getClassMeta__19ssBlendFunctionAttrFv(void) {
    if (_Meta__19ssBlendFunctionAttr == NULL || !_Meta__19ssBlendFunctionAttr->isRegistered()) {
        registerClass__19ssBlendFunctionAttrFv();
    }
    return _Meta__19ssBlendFunctionAttr;
}

/* ssBlendFunctionAttr's field setup: _alpha (default 1.0), _haveVertexColor, and _linkMaterial, a reference to an igMaterialAttr. */
void arkRegisterFields__19ssBlendFunctionAttrFv(void) {
    static igMetaFieldFactory types[] = { ig_float_meta_field_instantiate_from_pool, func_0012FF10, func_0011EDB0 };
    static const char *names[] = { "_alpha", "_haveVertexColor", "_linkMaterial" };
    static igMetaField **indices[] = { &ssBlendFunctionAttr_k_alpha, &ssBlendFunctionAttr_k_haveVertexColor, &ssBlendFunctionAttr_k_linkMaterial };
    static int offsets[] = { 0x24, 0x28, 0x2C };
    igMetaObject *meta = _Meta__19ssBlendFunctionAttr;
    int base = ig_meta_object_get_meta_field_count(_Meta__19ssBlendFunctionAttr);
    igObjectRefMetaField *field;

    ig_meta_object_append_meta_fields(meta, types, 3);
    ig_float_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, base), 1.0f);
    field = (igObjectRefMetaField *)ig_meta_object_get_meta_field(meta, base + 2);
    if (_Meta__14igMaterialAttr == NULL) {
        _Meta__14igMaterialAttr = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = _Meta__14igMaterialAttr;
    func_0015DBF0(meta, names, indices, offsets, base);
    /* An igBlendFunctionAttr the game creates is made as an ssBlendFunctionAttr. */
    _Meta__19igBlendFunctionAttr->_abstractProxy = getClassMeta__19ssBlendFunctionAttrFv;
}

/* ssCustomAnimationCombiner::getMeta, its inline virtual (vtable 0x46E400). */
igMetaObject *getMeta__25ssCustomAnimationCombinerFv(void) {
    return _Meta__25ssCustomAnimationCombiner;
}

/* The class's setup and cleanup callbacks: create and release the static object. */
void func_00341A20(void) {
    void *arg = func_00159600(3);

    if (D_00503368._ptr != NULL) {
        igRef<UnkAnimTimer>::release(D_00503368._ptr);
    }
    D_00503368._ptr = ig_animation_instantiate_from_pool(arg);
    D_00503368->active = 1;
}

/* Releases the static object D_00503368. */
void func_00341AA0(void) {
    D_00503368 = NULL;
}
