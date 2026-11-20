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

/* The object func_001F9710 makes for ssCustomAnimationCombiner's static (D_00503368). */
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
igMetaField *func_00127010(igMemoryPool *pool);
igMetaField *func_0012FF10(igMemoryPool *pool);
void func_001465F0(igMetaField *field, float value);
void *func_00159600(int arg);
void func_0015E080(void (*cleanup)(void), igMetaObject *(*proxy)(void));
igMetaObject *getStaticMeta__7igGroupFv(void);
igObjectRef arkRegister__7igGroupFv(void);
igObjectRef arkRegister__19igAnimationCombinerFv(void);
igMetaObject *getClassMeta__19igAnimationCombinerFv(void);
UnkAnimTimer *func_001F9710(void *arg);

void func_00340C20(void);
void func_00340C60(void);
void func_00340C90(void);
igObjectRef func_00340CA0(void);
igMetaObject *func_00340DD0(void);
void func_00340E20(void);
void *func_00340E90(void);
void func_00340F90(void);
igObjectRef func_00340FA0(void);
igMetaObject *func_003410D0(void);
igMetaObject *func_00341120(void);
void func_00341130(void);
void *func_003411A0(void);
void func_00341410(void);
igObjectRef func_00341420(void);
igMetaObject *func_00341560(void);
igMetaObject *func_003415B0(void);
void func_003415C0(void);
void func_003415E0(void);
void func_003415F0(void);
void *func_00341640(void);
void func_00341780(void);
igObjectRef func_00341790(void);
igMetaObject *func_003418D0(void);
void func_00341920(void);
igMetaObject *func_00341A10(void);
void func_00341A20(void);
void func_00341AA0(void);

}

/* The four classes' _Meta and the index storage of their fields. */
extern "C" {
igMetaObject *D_00503300;
igMetaField* D_00503308;
igMetaField* D_00503310;
igMetaField* D_00503318;
igMetaObject *D_00503320;
igMetaField* D_00503328;
igMetaObject *D_00503330;
igMetaObject *D_00503338;
igMetaField* D_00503340;
igMetaField* D_00503348;
igMetaField* D_00503350;
}

/* Called by app_register_modules: queues the four registrations. */
void func_00340C20(void) {
    func_00340C90();
    func_00340F90();
    func_00341410();
    func_00341780();
}

/* Module init; each registration calls it first. */
void func_00340C60(void) {
    static bool initialized = false;

    if (!initialized) {
        initialized = true;
    }
}

/* ssTimeTransform (abstract, an igGroup) */

/* Queues ssTimeTransform's registration with the ark core (registerClass). */
void func_00340C90(void) {
    func_0015E780(func_00340CA0);
}

/* Registers ssTimeTransform (abstract, igGroup parent, 0x2C bytes) and returns the reference to its meta. */
igObjectRef func_00340CA0(void) {
    func_00340C60();
    igObjectRef meta(func_0015E830(1, &D_00503300, arkRegister__7igGroupFv, getStaticMeta__7igGroupFv, func_00340DD0,
                                       "ssTimeTransform", 0x2C, NULL, NULL, func_00340E20, NULL,
                                       NULL));
    return meta;
}

/* ssTimeTransform's getClassMeta: registers the class when its meta is missing or unregistered, then returns D_00503300. */
igMetaObject *func_00340DD0(void) {
    if (D_00503300 == NULL || !D_00503300->isRegistered()) {
        func_00340C90();
    }
    return D_00503300;
}

/* ssTimeTransform's field setup: three float fields _bias, _scale and _duration at 0x20-0x28. */
void func_00340E20(void) {
    static igMetaFieldFactory types[] = { func_00127010, func_00127010, func_00127010 };
    static const char *names[] = { "_bias", "_scale", "_duration" };
    static igMetaField **indices[] = { &D_00503308, &D_00503310, &D_00503318 };
    static int offsets[] = { 0x20, 0x24, 0x28 };
    igMetaObject *meta = D_00503300;
    int base = func_0015E070(D_00503300);

    func_0015DB70(meta, types, 3);
    func_0015DBF0(meta, names, indices, offsets, base);
}

/* ssExBlendFunctionAttr (an igBlendFunctionAttr) */

/* ssExBlendFunctionAttr's instantiateVtable: builds a temporary instance (vtable D_0046E2F0) and returns its vtable word. */
INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00340E90);

/* Queues ssExBlendFunctionAttr's registration (registerClass). */
void func_00340F90(void) {
    func_0015E780(func_00340FA0);
}

/* Registers ssExBlendFunctionAttr (an igBlendFunctionAttr, 0x28 bytes) and returns the reference to its meta. */
igObjectRef func_00340FA0(void) {
    func_00340C60();
    igObjectRef meta(func_0015E830(0, &D_00503320, arkRegister__19igBlendFunctionAttrFv, func_00341120, func_003410D0,
                                       "ssExBlendFunctionAttr", 0x28, func_00340E90, NULL,
                                       func_00341130, NULL, NULL));
    return meta;
}

/* ssExBlendFunctionAttr's getClassMeta: registers on first use, returns D_00503320. */
igMetaObject *func_003410D0(void) {
    if (D_00503320 == NULL || !D_00503320->isRegistered()) {
        func_00340F90();
    }
    return D_00503320;
}

/* Out-of-line copy of the inline getter of igBlendFunctionAttr::_Meta, passed as the parent's meta getter. */
igMetaObject *func_00341120(void) {
    return _Meta__19igBlendFunctionAttr;
}

/* ssExBlendFunctionAttr's field setup: the bool _haveVertexColor at 0x24. */
void func_00341130(void) {
    static igMetaFieldFactory types[] = { func_0012FF10 };
    static const char *names[] = { "_haveVertexColor" };
    static igMetaField **indices[] = { &D_00503328 };
    static int offsets[] = { 0x24 };
    igMetaObject *meta = D_00503320;
    int base = func_0015E070(D_00503320);

    func_0015DB70(meta, types, 1);
    func_0015DBF0(meta, names, indices, offsets, base);
}

/* ssCustomAnimationCombiner (an igAnimationCombiner) */

/* ssCustomAnimationCombiner's instantiateVtable: builds a temporary instance (vtable D_0046E400), returns its vtable word and destroys it through func_00341260. */
INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_003411A0);

/* igAnimationCombiner's destructor, the copy this file keeps: releases the members, steps the vtable down to igAnimationSystem and igNamedObject, and frees the object when asked. */
INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00341260);

/* Queues ssCustomAnimationCombiner's registration (registerClass). */
void func_00341410(void) {
    func_0015E780(func_00341420);
}

/* Registers ssCustomAnimationCombiner (an igAnimationCombiner, 0x40 bytes, with a setup callback) and returns the reference to its meta. */
igObjectRef func_00341420(void) {
    func_00340C60();
    igObjectRef meta(func_0015E830(0, &D_00503330, arkRegister__19igAnimationCombinerFv, func_003415B0, func_00341560,
                                       "ssCustomAnimationCombiner", 0x40, func_003411A0, NULL,
                                       func_003415C0, func_003415E0, NULL));
    return meta;
}

/* ssCustomAnimationCombiner's getClassMeta: registers on first use, returns D_00503330. */
igMetaObject *func_00341560(void) {
    if (D_00503330 == NULL || !D_00503330->isRegistered()) {
        func_00341410();
    }
    return D_00503330;
}

/* Out-of-line copy of the inline getter of igAnimationCombiner::_Meta, passed as the parent's meta getter. */
igMetaObject *func_003415B0(void) {
    return _Meta__19igAnimationCombiner;
}

/* The class has no fields of its own: it is written to files as an igAnimationCombiner. */
void func_003415C0(void) {
    func_0015E080(func_003415F0, D_00503330->_writeProxy = getClassMeta__19igAnimationCombinerFv);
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
    func_00341780();
    return (ssBlendFunctionAttr *)func_0015D620(D_00503338, pool);
}

/* ssBlendFunctionAttr (an igBlendFunctionAttr) */

/* ssBlendFunctionAttr's instantiateVtable: builds a temporary instance (vtable D_0046E380) and returns its vtable word. */
INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00341640);

/* Queues ssBlendFunctionAttr's registration (registerClass). */
void func_00341780(void) {
    func_0015E780(func_00341790);
}

/* Registers ssBlendFunctionAttr (an igBlendFunctionAttr, 0x30 bytes, needing igMaterialAttr first) and returns the reference to its meta. */
igObjectRef func_00341790(void) {
    static igRegisterClassFunction dependencies[] = { registerClass__14igMaterialAttrFv };

    func_00340C60();
    igObjectRef meta(func_0015E830(0, &D_00503338, arkRegister__19igBlendFunctionAttrFv, func_00341120, func_003418D0,
                                       "ssBlendFunctionAttr", 0x30, func_00341640, NULL,
                                       func_00341920, NULL, dependencies));
    return meta;
}

/* ssBlendFunctionAttr's getClassMeta: registers on first use, returns D_00503338. */
igMetaObject *func_003418D0(void) {
    if (D_00503338 == NULL || !D_00503338->isRegistered()) {
        func_00341780();
    }
    return D_00503338;
}

/* ssBlendFunctionAttr's field setup: _alpha (default 1.0), _haveVertexColor, and _linkMaterial, a reference to an igMaterialAttr. */
void func_00341920(void) {
    static igMetaFieldFactory types[] = { func_00127010, func_0012FF10, func_0011EDB0 };
    static const char *names[] = { "_alpha", "_haveVertexColor", "_linkMaterial" };
    static igMetaField **indices[] = { &D_00503340, &D_00503348, &D_00503350 };
    static int offsets[] = { 0x24, 0x28, 0x2C };
    igMetaObject *meta = D_00503338;
    int base = func_0015E070(D_00503338);
    igObjectRefMetaField *field;

    func_0015DB70(meta, types, 3);
    func_001465F0(func_0015DB30(meta, base), 1.0f);
    field = (igObjectRefMetaField *)func_0015DB30(meta, base + 2);
    if (_Meta__14igMaterialAttr == NULL) {
        _Meta__14igMaterialAttr = func_00120590(D_00470908->_metaObjectPool);
    }
    field->_metaObject = _Meta__14igMaterialAttr;
    func_0015DBF0(meta, names, indices, offsets, base);
    /* An igBlendFunctionAttr the game creates is made as an ssBlendFunctionAttr. */
    _Meta__19igBlendFunctionAttr->_abstractProxy = func_003418D0;
}

/* ssCustomAnimationCombiner::getMeta, its inline virtual (vtable 0x46E400). */
igMetaObject *func_00341A10(void) {
    return D_00503330;
}

/* The class's setup and cleanup callbacks: create and release the static object. */
void func_00341A20(void) {
    void *arg = func_00159600(3);

    if (D_00503368._ptr != NULL) {
        igRef<UnkAnimTimer>::release(D_00503368._ptr);
    }
    D_00503368._ptr = func_001F9710(arg);
    D_00503368->active = 1;
}

/* Releases the static object D_00503368. */
void func_00341AA0(void) {
    D_00503368 = NULL;
}
