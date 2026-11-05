#include "common.h"
#include "alchemy/igMetaObject.h"
#include "alchemy/igMetaField.h"
#include "alchemy/igFloatArrayMetaField.h"
#include "alchemy/igEnumMetaField.h"
#include "alchemy/igObjectRefMetaField.h"
#include "alchemy/ParticleArray.h"
#include "alchemy/ParticleTimer.h"
#include "alchemy/ParticleInfo.h"

/* The game's particle module (docs/game-engine.md 3.5): the classes ParticleArray,
 * ParticleTimer and ParticleInfo, registered with Alchemy's reflection system the way
 * Alchemy registers its own classes (docs/game-engine.md 2.1). Compiled as C++; functions
 * that keep their func_XXXXXXXX names are declared extern "C". */

class igMetaEnum;

/* igMetaObject's validity test, inlined into every lazy meta getter of the file. */
static inline bool metaIsValid(igMetaObject *meta) {
    return (meta->_validity & 4) ? true : false;
}

extern "C" {

/* The classes' meta objects (Alchemy's per-class _Meta pointers). */
extern igMetaObject *D_0050A9E0; /* ParticleArray */
extern igMetaObject *D_0050AA00; /* ParticleTimer */
extern igMetaObject *D_0050AA40; /* ParticleInfo */
extern igMetaObject *D_00472CE8; /* igSceneInfo */

/* The enums' meta objects, made on first use. */
extern igMetaEnum *D_0050AA20;
extern igMetaEnum *D_0050AA28;
extern igMetaEnum *D_0050AA30;
extern igMetaEnum *D_0050AA38;

/* Field tables: field types, names, keys and offsets, per class; enum values and names. */
extern void *D_00424E98[];
extern const char *D_00424EA8[];
extern void *D_00424EB8[];
extern int D_00424EC8[];
extern void *D_00424ED8[];
extern const char *D_00424EE8[];
extern void *D_00424EF8[];
extern int D_00424F08[];
extern void *D_00424FB0[];
extern const char *D_00425000[];
extern void *D_00425050[];
extern int D_004250A0[];
extern const char D_004250E8[];
extern const char D_004250F0[];
extern const char D_004250F8[];
extern const char D_00425100[];
extern int D_0045A000[];
extern const char *D_00424F18[];
extern void *D_00424F28[];
extern int D_0045A060[];
extern const char *D_00424F38[];
extern void *D_00424F40[];
extern int D_0045A0E0[];
extern const char *D_00424F48[];
extern void *D_00424F58[];
extern int D_0045A1A0[];
extern const char *D_00424F70[];
extern void *D_00424F90[];

extern igMetaObject *D_00471418; /* igImage */
extern char *D_00470908;

void func_0013F9F0(igMetaField *field, const char *name);
void func_0014CB20(igMetaField *field, int value);
void func_0014DDE0(igMetaField *field, long value);
void func_001375E0(igMetaField *field, bool value);
void func_001465F0(igMetaField *field, float value);
igMetaObject *func_00120590(void *arg);
igMetaEnum *func_0015BF90(int *values, const char **names, void **arg2, int count);
igMetaField *func_0015DB30(igMetaObject *meta, int index);
void func_0015DB70(igMetaObject *meta, void **types, int count);
void func_0015DBF0(igMetaObject *meta, const char **names, void **keys, int *offsets, int base);
int func_0015E070(igMetaObject *meta);
void func_0015E780(int (*registerClass)(void *));

void func_003D4F40(void);
void func_003D4F70(void);
void func_003D5050(void);
int func_003D5060(void *out);
igMetaObject *func_003D5190(void);
void func_003D51E0(void);
void func_003D5390(void);
int func_003D53A0(void *out);
igMetaObject *func_003D54D0(void);
void func_003D5520(void);
igMetaEnum *func_003D55E0(void);
igMetaEnum *func_003D5640(void);
igMetaEnum *func_003D56A0(void);
igMetaEnum *func_003D5700(void);
void func_003D59E0(void);
int func_003D59F0(void *out);
igMetaObject *func_003D5B30(void);
igMetaObject *func_003D5B80(void);
void func_003D5B90(void);
igMetaObject *func_003D5DC0(void);
igMetaObject *func_003D5E30(void);
igMetaObject *func_003D5EF0(void);

}

/* The module's register function, called from func_002A76A0. */
void func_003D4F40(void) {
    func_003D59E0();
    func_003D5390();
    func_003D5050();
}

/* Module init: runs once, from each class registration. The flag and its guard are in .sbss
 * (D_0046EAA4, D_0046EAA8), so this links when the unit's data moves. */
#ifdef NON_MATCHING
void func_003D4F70(void) {
    static bool initialized = false;

    if (!initialized) {
        initialized = true;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D4F40", func_003D4F70);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_3D4F40", func_003D4FA0);

void func_003D5050(void) {
    func_0015E780(func_003D5060);
}

INCLUDE_ASM("asm/nonmatchings/game/game_3D4F40", func_003D5060);

igMetaObject *func_003D5190(void) {
    if (D_0050A9E0 == NULL || !metaIsValid(D_0050A9E0)) {
        func_003D5050();
    }
    return D_0050A9E0;
}

/* ParticleArray's fields: _xImageCount, _yImageCount (1.0) and _loopTime (true). */
void func_003D51E0(void) {
    igMetaObject *meta = D_0050A9E0;
    int base = func_0015E070(D_0050A9E0);

    func_0015DB70(meta, D_00424E98, 3);
    func_001465F0(func_0015DB30(meta, base), 1.0f);
    func_001465F0(func_0015DB30(meta, base + 1), 1.0f);
    func_001375E0(func_0015DB30(meta, base + 2), true);
    func_0015DBF0(meta, D_00424EA8, D_00424EB8, D_00424EC8, base);
}

INCLUDE_ASM("asm/nonmatchings/game/game_3D4F40", func_003D52B0);

void func_003D5390(void) {
    func_0015E780(func_003D53A0);
}

INCLUDE_ASM("asm/nonmatchings/game/game_3D4F40", func_003D53A0);

igMetaObject *func_003D54D0(void) {
    if (D_0050AA00 == NULL || !metaIsValid(D_0050AA00)) {
        func_003D5390();
    }
    return D_0050AA00;
}

/* ParticleTimer's fields: _timeRunning (true), _timeBias and _time (0). */
void func_003D5520(void) {
    igMetaObject *meta = D_0050AA00;
    int base = func_0015E070(D_0050AA00);

    func_0015DB70(meta, D_00424ED8, 3);
    func_001375E0(func_0015DB30(meta, base), true);
    func_0014DDE0(func_0015DB30(meta, base + 1), 0);
    func_0014DDE0(func_0015DB30(meta, base + 2), 0);
    func_0015DBF0(meta, D_00424EE8, D_00424EF8, D_00424F08, base);
}

/* The getMetaEnum functions of IG_PARTICLE_TIME_TYPE, IG_PARTICLE_ALPHA_FUNCTION,
 * IG_PARTICLE_ALPHA_TYPE and IG_PARTICLE_EMITTER_TYPE. */
igMetaEnum *func_003D55E0(void) {
    if (D_0050AA20 == NULL) {
        D_0050AA20 = func_0015BF90(D_0045A000, D_00424F18, D_00424F28, 3);
    }
    return D_0050AA20;
}

igMetaEnum *func_003D5640(void) {
    if (D_0050AA28 == NULL) {
        D_0050AA28 = func_0015BF90(D_0045A060, D_00424F38, D_00424F40, 2);
    }
    return D_0050AA28;
}

igMetaEnum *func_003D56A0(void) {
    if (D_0050AA30 == NULL) {
        D_0050AA30 = func_0015BF90(D_0045A0E0, D_00424F48, D_00424F58, 3);
    }
    return D_0050AA30;
}

igMetaEnum *func_003D5700(void) {
    if (D_0050AA38 == NULL) {
        D_0050AA38 = func_0015BF90(D_0045A1A0, D_00424F70, D_00424F90, 5);
    }
    return D_0050AA38;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3D4F40", func_003D5760);

INCLUDE_ASM("asm/nonmatchings/game/game_3D4F40", func_003D5830);

void func_003D59E0(void) {
    func_0015E780(func_003D59F0);
}

INCLUDE_ASM("asm/nonmatchings/game/game_3D4F40", func_003D59F0);

igMetaObject *func_003D5B30(void) {
    if (D_0050AA40 == NULL || !metaIsValid(D_0050AA40)) {
        func_003D59E0();
    }
    return D_0050AA40;
}

/* igSceneInfo's meta getter, an out-of-line inline copy. */
igMetaObject *func_003D5B80(void) {
    return D_00472CE8;
}

/* ParticleInfo's fields. */
void func_003D5B90(void) {
    igMetaObject *meta = D_0050AA40;
    int base = func_0015E070(D_0050AA40);
    igMetaField *field;

    func_0015DB70(meta, D_00424FB0, 17);
    field = func_0015DB30(meta, base);
    ((igFloatArrayMetaField *)field)->_num = 192;
    field->_resetMethod = 3;
    field = func_0015DB30(meta, base + 1);
    ((igFloatArrayMetaField *)field)->_num = 32;
    field->_resetMethod = 3;
    func_001465F0(func_0015DB30(meta, base + 2), 10.0f);
    func_0014CB20(func_0015DB30(meta, base + 3), 10);
    field = func_0015DB30(meta, base + 4);
    if (D_00471418 == NULL) {
        D_00471418 = func_00120590(*(void **)(D_00470908 + 0x34));
    }
    ((igObjectRefMetaField *)field)->_metaObject = D_00471418;
    field = func_0015DB30(meta, base + 5);
    func_0013F9F0(field, D_004250E8);
    ((igEnumMetaField *)field)->_getMetaEnumFunction = (void *)func_003D56A0;
    field = func_0015DB30(meta, base + 6);
    func_0013F9F0(field, D_004250F0);
    ((igEnumMetaField *)field)->_getMetaEnumFunction = (void *)func_003D5640;
    field = func_0015DB30(meta, base + 9);
    func_0013F9F0(field, D_004250F8);
    ((igEnumMetaField *)field)->_getMetaEnumFunction = (void *)func_003D55E0;
    field = func_0015DB30(meta, base + 11);
    func_0013F9F0(field, D_00425100);
    ((igEnumMetaField *)field)->_getMetaEnumFunction = (void *)func_003D5700;
    func_0014CB20(func_0015DB30(meta, base + 13), 1);
    func_0014CB20(func_0015DB30(meta, base + 14), 1);
    func_001465F0(func_0015DB30(meta, base + 16), 0.0f);
    func_0015DBF0(meta, D_00425000, D_00425050, D_004250A0, base);
}

igMetaObject *func_003D5DC0(void) {
    return D_0050AA40;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3D4F40", func_003D5DD0);

igMetaObject *func_003D5E30(void) {
    return D_0050AA00;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3D4F40", func_003D5E40);

igMetaObject *func_003D5EF0(void) {
    return D_0050A9E0;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3D4F40", func_003D5F00);

INCLUDE_ASM("asm/nonmatchings/game/game_3D4F40", func_003D5F30);

INCLUDE_ASM("asm/nonmatchings/game/game_3D4F40", func_003D69C0);

INCLUDE_ASM("asm/nonmatchings/game/game_3D4F40", func_003D69D0);
