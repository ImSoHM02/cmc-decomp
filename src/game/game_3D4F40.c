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

#include "alchemy/igTimeAttrPool.h"
#include "alchemy/igTimeAttr.h"
#include "alchemy/igTraversalFunctionList.h"

class igMetaEnum;
class igAttrStackManager;

extern "C" void func_0015F5D0(igObject *object);

/* igMetaObject's validity test, inlined into every lazy meta getter of the file. */
static inline bool metaIsValid(igMetaObject *meta) {
    return (meta->_validity & 4) ? true : false;
}

/* An untyped reference to an Alchemy object, as the class register routine func_0015E830
 * returns it: drops its reference when destroyed (re-reading the pointer, unlike igRef). */
class igObjectRef {
public:
    igObject *_ptr;

    ~igObjectRef() {
        if (_ptr != NULL) {
            _ptr->_refCount--;
            if ((_ptr->_refCount & 0x7FFFFF) == 0) {
                func_0015F5D0(_ptr);
            }
        }
    }
};

/* A typed reference to an Alchemy object: holds one reference and drops it when destroyed.
 * The constructor from a pointer adopts a reference the caller already owns. */
template <class T> class igRef {
public:
    T *_ptr;

    igRef(T *ptr) : _ptr(ptr) {}
    igRef(const igRef &other) {
        _ptr = other._ptr;
        if (_ptr != NULL) {
            _ptr->_refCount++;
        }
    }
    igRef(const igObjectRef &other) {
        _ptr = (T *)other._ptr;
        if (_ptr != NULL) {
            _ptr->_refCount++;
        }
    }
    ~igRef() {
        T *ptr = _ptr;

        if (ptr != NULL) {
            ptr->_refCount--;
            if ((ptr->_refCount & 0x7FFFFF) == 0) {
                func_0015F5D0(ptr);
            }
        }
    }
};

typedef igRef<igMetaObject> igMetaObjectRef;

/* The traversal ParticleTimer's traversal function receives (an igCommonTraversal; the
 * slots it calls are placeholders in the generated header, so this view names them). */
class UnkTimeTraversal : public igObject {
public:
    virtual void unk54();
    virtual void unk58();
    virtual void unk5C();
    virtual long getTime(); /* 0x60 */
    virtual void unk64();
    virtual void unk68();
    virtual void unk6C();
    virtual void unk70();
    virtual void unk74();
    virtual void pushTime(long time); /* 0x78 */
    virtual void popTime(); /* 0x7C */
    /* 0x08 */ char pad08[0x34 - 0x08];
    /* 0x34 */ igAttrStackManager *_attrStack;
    /* 0x38 */ char pad38[0x4C - 0x38];
    /* 0x4C */ igTimeAttrPool *_timePool;
};

/* The object func_001F2690 returns: a traversal whose function list is at 0x1C. */
class UnkTraversalHolder : public igObject {
public:
    /* 0x08 */ char pad08[0x1C - 0x08];
    /* 0x1C */ igTraversalFunctionList *_travProcs;
};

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
extern const char D_00459F20[];
extern const char D_00459F60[];
extern const char D_0045A1C0[];
extern char D_00424FA8[];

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
void func_0015E780(igMetaObjectRef (*registerClass)(void));
igObjectRef func_0015E830(int arg1, igMetaObject **meta, igMetaObjectRef (*parentRegister)(void),
                          igMetaObject *(*parentGetMeta)(void), igMetaObject *(*getMeta)(void),
                          const char *name, int size, void *(*retrieveVTable)(void), int arg9,
                          void (*registerFields)(void), int arg11, void *arg12);
igMetaObjectRef func_00194E30(void);
igMetaObjectRef func_001E7040(void);
igMetaObjectRef func_001EE610(void);
igMetaObject *func_0019C990(void);
igMetaObject *func_001E9670(void);
void func_0015EEA0(igObject *self, bool arg);
void func_001A5B30(ParticleArray *self);
UnkTraversalHolder *func_001F2690(int arg);
void func_00201A90(igAttrStackManager *stack, igTimeAttr *attr);
void func_00201B60(igAttrStackManager *stack, igTimeAttr *attr);
int func_00209FF0(UnkTimeTraversal *traversal, ParticleTimer *timer);
void func_00222A90(ParticleTimer *self);
void func_0022AF20(igObjectPool *pool, igObject *(*instantiate)(void *memoryPool));
void func_0022EC60(igTraversalFunctionList *list, igMetaObject *meta,
                   int (*function)(UnkTimeTraversal *, ParticleTimer *));
igTimeAttr *func_00103AC0(void *memoryPool);
void *memset(void *dst, int value, unsigned int size);

void func_003D5DD0(ParticleInfo *self, bool reset);
void func_003D5E40(ParticleTimer *self);
void func_003D5F00(ParticleArray *self);
int func_003D69C0(UnkTimeTraversal *traversal, ParticleTimer *timer);
int func_003D69D0(ParticleTimer *self, UnkTimeTraversal *traversal);

void func_003D4F40(void);
void func_003D4F70(void);
void *func_003D5760(void);
void *func_003D52B0(void);
void *func_003D4FA0(void);
void func_003D5050(void);
igMetaObjectRef func_003D5060(void);
igMetaObject *func_003D5190(void);
void func_003D51E0(void);
void func_003D5390(void);
igMetaObjectRef func_003D53A0(void);
igMetaObject *func_003D54D0(void);
void func_003D5520(void);
igMetaEnum *func_003D55E0(void);
igMetaEnum *func_003D5640(void);
igMetaEnum *func_003D56A0(void);
igMetaEnum *func_003D5700(void);
void func_003D59E0(void);
igMetaObjectRef func_003D59F0(void);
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

/* Registers ParticleArray (a subclass of igParticleArray). */
igMetaObjectRef func_003D5060(void) {
    func_003D4F70();
    igMetaObjectRef meta = func_0015E830(0, &D_0050A9E0, func_00194E30, func_0019C990,
                                         func_003D5190, D_00459F20, sizeof(ParticleArray),
                                         func_003D4FA0, 0, func_003D51E0, 0, NULL);
    return meta;
}

inline igMetaObject *func_003D5190(void) {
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

/* Registers ParticleTimer (a subclass of igGeometry). */
igMetaObjectRef func_003D53A0(void) {
    func_003D4F70();
    igMetaObjectRef meta = func_0015E830(0, &D_0050AA00, func_001EE610, func_001E9670,
                                         func_003D54D0, D_00459F60, sizeof(ParticleTimer),
                                         func_003D52B0, 0, func_003D5520, 0, NULL);
    return meta;
}

inline igMetaObject *func_003D54D0(void) {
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

/* Registers ParticleInfo (a subclass of igSceneInfo). */
igMetaObjectRef func_003D59F0(void) {
    func_003D4F70();
    igMetaObjectRef meta = func_0015E830(0, &D_0050AA40, func_001E7040, func_003D5B80,
                                         func_003D5B30, D_0045A1C0, sizeof(ParticleInfo),
                                         func_003D5760, 0, func_003D5B90, 0, D_00424FA8);
    return meta;
}

inline igMetaObject *func_003D5B30(void) {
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

/* ParticleInfo's slot 0x30: the base's, then (when asked) clears the curve points and the
 * control counts. */
void func_003D5DD0(ParticleInfo *self, bool reset) {
    func_0015EEA0(self, reset);
    if (reset) {
        memset(self->_points, 0, sizeof(self->_points));
        memset(self->_numControls, 0, sizeof(self->_numControls));
    }
}

igMetaObject *func_003D5E30(void) {
    return D_0050AA00;
}

/* ParticleTimer's slot 0x30: the base's, then registers the timer's traversal function
 * func_003D69C0 for ParticleTimer with the traversal func_001F2690 returns. */
void func_003D5E40(ParticleTimer *self) {
    func_00222A90(self);
    igRef<UnkTraversalHolder> traversal = func_001F2690(0);
    igTraversalFunctionList *list = traversal._ptr->_travProcs;

    func_0022EC60(list, func_003D54D0(), func_003D69C0);
}

igMetaObject *func_003D5EF0(void) {
    return D_0050A9E0;
}

/* ParticleArray's slot 0x30: the base's, then the particle data size (0xA0 bytes). */
void func_003D5F00(ParticleArray *self) {
    func_001A5B30(self);
    self->_particleDataSize = 0xA0;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3D4F40", func_003D5F30);

/* ParticleTimer's traversal function. */
int func_003D69C0(UnkTimeTraversal *traversal, ParticleTimer *timer) {
    return func_003D69D0(timer, traversal);
}

/* Advances the timer to the traversal's time and pushes the elapsed time as a time
 * attribute while the traversal visits the timer's children. */
#ifdef NON_MATCHING
int func_003D69D0(ParticleTimer *self, UnkTimeTraversal *traversal) {
    long now = traversal->getTime();
    long elapsed;
    igAttrStackManager *stack;
    igTimeAttrPool *pool;
    igTimeAttr *attr;
    int index;
    int result;

    if (self->_time == -1) {
        self->_timeBias = now;
    }
    if (!self->_timeRunning) {
        self->_timeBias += now - self->_time;
    }
    self->_time = now;
    elapsed = self->_time - self->_timeBias;
    pool = traversal->_timePool;
    stack = traversal->_attrStack;
    if (pool->_freeIndex >= pool->_count) {
        func_0022AF20(pool, (igObject *(*)(void *))func_00103AC0);
    }
    index = pool->_freeIndex++;
    attr = ((igTimeAttr **)pool->_data)[index];
    attr->_time = elapsed;
    traversal->pushTime(elapsed);
    func_00201A90(stack, attr);
    result = func_00209FF0(traversal, self);
    func_00201B60(stack, attr);
    traversal->popTime();
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3D4F40", func_003D69D0);
#endif
