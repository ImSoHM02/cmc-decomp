#include "common.h"
#include "game/igRef.h"
#include "alchemy/igObjectRefMetaField.h"

/* The game's module file: it registers the game's four Alchemy classes (ssTimeTransform,
 * ssExBlendFunctionAttr, ssCustomAnimationCombiner, ssBlendFunctionAttr) with the ark core.
 * Each class has a registration function (queued by a one-line thunk), a getClassMeta that
 * registers the class on first use, a field-setup callback and, unless abstract, a function
 * that builds a temporary instance to read its vtable.
 *
 * Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

/* The ark core object (D_00470908): only the members this file reads. */
typedef struct UnkArkCore {
    /* 0x000 */ char pad000[0x34];
    /* 0x034 */ void *metaObjects;
    /* 0x038 */ char pad038[0x358];
    /* 0x390 */ int vtableOffset;
} UnkArkCore;

/* The object func_001F9710 makes for ssCustomAnimationCombiner's static (D_00503368). */
class UnkAnimTimer : public igObject {
public:
    /* 0x08 */ char pad08[0x28];
    /* 0x30 */ long active;
};

extern "C" {

extern UnkArkCore *D_00470908;
extern igMetaObject *D_0046EEA0; /* igMaterialAttr::_Meta */
extern igMetaObject *D_0046F1D8; /* igBlendFunctionAttr::_Meta */
extern igMetaObject *D_00473970; /* igAnimationCombiner::_Meta */

/* The four classes' _Meta and the index storage of their fields. */
extern igMetaObject *D_00503300;
extern int D_00503308;
extern int D_00503310;
extern int D_00503318;
extern igMetaObject *D_00503320;
extern int D_00503328;
extern igMetaObject *D_00503330;
extern igMetaObject *D_00503338;
extern int D_00503340;
extern int D_00503348;
extern int D_00503350;
extern igRef<UnkAnimTimer> D_00503368;

igMetaObjectRef func_0010D690(void);
igMetaObject *func_00108A50(void);
igMetaObject *func_0011EDB0(void);
igMetaObject *func_00120590(void *metaObjects);
igMetaObject *func_00127010(void);
igMetaObject *func_0012FF10(void);
void func_001465F0(igMetaField *field, float value);
void *func_00159600(int arg);
void func_0015D620(igMetaObject *meta, void *arg);
void func_0015E080(void (*cleanup)(void), void *proxy);
igMetaObject *func_001DDF70(void);
igMetaObjectRef func_001EDBD0(void);
igMetaObjectRef func_001F8AF0(void);
igMetaObject *func_001F8BE0(void);
UnkAnimTimer *func_001F9710(void *arg);

void func_00340C20(void);
void func_00340C60(void);
void func_00340C90(void);
igMetaObjectRef func_00340CA0(void);
igMetaObject *func_00340DD0(void);
void func_00340E20(void);
void *func_00340E90(void);
void func_00340F90(void);
igMetaObjectRef func_00340FA0(void);
igMetaObject *func_003410D0(void);
igMetaObject *func_00341120(void);
void func_00341130(void);
void *func_003411A0(void);
void func_00341410(void);
igMetaObjectRef func_00341420(void);
igMetaObject *func_00341560(void);
igMetaObject *func_003415B0(void);
void func_003415C0(void);
void func_003415E0(void);
void func_003415F0(void);
void func_00341600(void *arg);
void *func_00341640(void);
void func_00341780(void);
igMetaObjectRef func_00341790(void);
igMetaObject *func_003418D0(void);
void func_00341920(void);
igMetaObject *func_00341A10(void);
void func_00341A20(void);
void func_00341AA0(void);

}

/* Called by func_002A76A0: queues the four registrations. */
void func_00340C20(void) {
    func_00340C90();
    func_00340F90();
    func_00341410();
    func_00341780();
}

/* Module init; each registration calls it first. */
#ifdef NON_MATCHING
void func_00340C60(void) {
    static bool initialized = false;

    if (!initialized) {
        initialized = true;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00340C60);
#endif

/* ssTimeTransform (abstract, an igGroup) */

void func_00340C90(void) {
    func_0015E780(func_00340CA0);
}

#ifdef NON_MATCHING
igMetaObjectRef func_00340CA0(void) {
    func_00340C60();
    igMetaObjectRef meta(func_0015E830(1, &D_00503300, func_001EDBD0, func_001DDF70, func_00340DD0,
                                       "ssTimeTransform", 0x2C, NULL, NULL, func_00340E20, NULL,
                                       NULL));
    return meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00340CA0);
#endif

igMetaObject *func_00340DD0(void) {
    if (D_00503300 == NULL || !((D_00503300->_validity & 4) ? 1 : 0)) {
        func_00340C90();
    }
    return D_00503300;
}

#ifdef NON_MATCHING
void func_00340E20(void) {
    static igGetMetaFunc types[] = { func_00127010, func_00127010, func_00127010 };
    static const char *names[] = { "_bias", "_scale", "_duration" };
    static int *indices[] = { &D_00503308, &D_00503310, &D_00503318 };
    static int offsets[] = { 0x20, 0x24, 0x28 };
    igMetaObject *meta = D_00503300;
    int base = func_0015E070(D_00503300);

    func_0015DB70(meta, types, 3);
    func_0015DBF0(meta, names, indices, offsets, base);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00340E20);
#endif

/* ssExBlendFunctionAttr (an igBlendFunctionAttr) */

INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00340E90);

void func_00340F90(void) {
    func_0015E780(func_00340FA0);
}

#ifdef NON_MATCHING
igMetaObjectRef func_00340FA0(void) {
    func_00340C60();
    igMetaObjectRef meta(func_0015E830(0, &D_00503320, func_0010D690, func_00341120, func_003410D0,
                                       "ssExBlendFunctionAttr", 0x28, func_00340E90, NULL,
                                       func_00341130, NULL, NULL));
    return meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00340FA0);
#endif

igMetaObject *func_003410D0(void) {
    if (D_00503320 == NULL || !((D_00503320->_validity & 4) ? 1 : 0)) {
        func_00340F90();
    }
    return D_00503320;
}

igMetaObject *func_00341120(void) {
    return D_0046F1D8;
}

#ifdef NON_MATCHING
void func_00341130(void) {
    static igGetMetaFunc types[] = { func_0012FF10 };
    static const char *names[] = { "_haveVertexColor" };
    static int *indices[] = { &D_00503328 };
    static int offsets[] = { 0x24 };
    igMetaObject *meta = D_00503320;
    int base = func_0015E070(D_00503320);

    func_0015DB70(meta, types, 1);
    func_0015DBF0(meta, names, indices, offsets, base);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00341130);
#endif

/* ssCustomAnimationCombiner (an igAnimationCombiner) */

INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_003411A0);

INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00341260);

void func_00341410(void) {
    func_0015E780(func_00341420);
}

#ifdef NON_MATCHING
igMetaObjectRef func_00341420(void) {
    func_00340C60();
    igMetaObjectRef meta(func_0015E830(0, &D_00503330, func_001F8AF0, func_003415B0, func_00341560,
                                       "ssCustomAnimationCombiner", 0x40, func_003411A0, NULL,
                                       func_003415C0, func_003415E0, NULL));
    return meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00341420);
#endif

igMetaObject *func_00341560(void) {
    if (D_00503330 == NULL || !((D_00503330->_validity & 4) ? 1 : 0)) {
        func_00341410();
    }
    return D_00503330;
}

igMetaObject *func_003415B0(void) {
    return D_00473970;
}

/* The class has no fields of its own: it is written to files as an igAnimationCombiner. */
void func_003415C0(void) {
    func_0015E080(func_003415F0, D_00503330->_writeProxy = (void *)func_001F8BE0);
}

void func_003415E0(void) {
    func_00341A20();
}

void func_003415F0(void) {
    func_00341AA0();
}

void func_00341600(void *arg) {
    func_00341780();
    func_0015D620(D_00503338, arg);
}

/* ssBlendFunctionAttr (an igBlendFunctionAttr) */

INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00341640);

void func_00341780(void) {
    func_0015E780(func_00341790);
}

#ifdef NON_MATCHING
igMetaObjectRef func_00341790(void) {
    static igGetMetaFunc dependencies[] = { func_00108A50 };

    func_00340C60();
    igMetaObjectRef meta(func_0015E830(0, &D_00503338, func_0010D690, func_00341120, func_003418D0,
                                       "ssBlendFunctionAttr", 0x30, func_00341640, NULL,
                                       func_00341920, NULL, dependencies));
    return meta;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00341790);
#endif

igMetaObject *func_003418D0(void) {
    if (D_00503338 == NULL || !((D_00503338->_validity & 4) ? 1 : 0)) {
        func_00341780();
    }
    return D_00503338;
}

#ifdef NON_MATCHING
void func_00341920(void) {
    static igGetMetaFunc types[] = { func_00127010, func_0012FF10, func_0011EDB0 };
    static const char *names[] = { "_alpha", "_haveVertexColor", "_linkMaterial" };
    static int *indices[] = { &D_00503340, &D_00503348, &D_00503350 };
    static int offsets[] = { 0x24, 0x28, 0x2C };
    igMetaObject *meta = D_00503338;
    int base = func_0015E070(D_00503338);
    igObjectRefMetaField *field;

    func_0015DB70(meta, types, 3);
    func_001465F0(func_0015DB30(meta, base), 1.0f);
    field = (igObjectRefMetaField *)func_0015DB30(meta, base + 2);
    if (D_0046EEA0 == NULL) {
        D_0046EEA0 = func_00120590(D_00470908->metaObjects);
    }
    field->_metaObject = D_0046EEA0;
    func_0015DBF0(meta, names, indices, offsets, base);
    /* An igBlendFunctionAttr the game creates is made as an ssBlendFunctionAttr. */
    D_0046F1D8->_abstractProxy = (void *)func_003418D0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00341920);
#endif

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

void func_00341AA0(void) {
    D_00503368 = NULL;
}
