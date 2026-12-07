#include "common.h"
#include <string.h>
#include "alchemy/igMetaObject.h"
#include "alchemy/igMetaField.h"
#include "alchemy/igArkCore.h"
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
#include "alchemy/igCommonTraversal.h"

class igMetaEnum;
class igAttrStackManager;

/* The object ig_common_traversal_instantiate_from_pool returns: a traversal whose function list is at 0x1C. */
class UnkTraversalHolder : public igObject {
public:
    /* 0x08 */ char pad08[0x1C - 0x08];
    /* 0x1C */ igTraversalFunctionList *_travProcs;
};

extern "C" {

extern igMetaObject *_Meta__11igSceneInfo; /* igSceneInfo::_Meta */

/* The enums' meta objects, made on first use. */
extern igMetaEnum *D_0050AA20;
extern igMetaEnum *D_0050AA28;
extern igMetaEnum *D_0050AA30;
extern igMetaEnum *D_0050AA38;

/* Field tables: field types, names, keys and offsets, per class; enum values and names. */
extern igMetaFieldFactory D_00424E98[];
extern const char *D_00424EA8[];
extern igMetaField **D_00424EB8[];
extern int D_00424EC8[];
extern igMetaFieldFactory D_00424ED8[];
extern const char *D_00424EE8[];
extern igMetaField **D_00424EF8[];
extern int D_00424F08[];
extern igMetaFieldFactory D_00424FB0[];
extern const char *D_00425000[];
extern igMetaField **D_00425050[];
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

extern igMetaObject *_Meta__7igImage; /* igImage */
extern const char D_00459F20[];
extern const char D_00459F60[];
extern const char D_0045A1C0[];
extern igRegisterClassFunction D_00424FA8[];

void ig_enum_meta_field_set_default_value(igMetaField *field, const char *name);
void ig_int_meta_field_set_default_value(igMetaField *field, int value);
void func_0014DDE0(igMetaField *field, long value);
void ig_bool_meta_field_set_default_value(igMetaField *field, bool value);
void ig_float_meta_field_set_default_value(igMetaField *field, float value);
igMetaEnum *ig_meta_enum_create(int *name, const char **names, void **values, int count);
igObjectRef ig_particle_array_ark_register(void);
igObjectRef arkRegister__11igSceneInfoFv(void);
igObjectRef ig_geometry_ark_register(void);
igMetaObject *ig_particle_array_get_static_meta(void);
igMetaObject *ig_geometry_get_static_meta(void);
void resetFields__15igParticleArrayFb(ParticleArray *self);
UnkTraversalHolder *ig_common_traversal_instantiate_from_pool(int arg);
void func_00201A90(igAttrStackManager *stack, igTimeAttr *attr);
void func_00201B60(igAttrStackManager *stack, igTimeAttr *attr);
int func_00209FF0(igCommonTraversal *traversal, ParticleTimer *timer);
void resetFields__6igNodeFb(ParticleTimer *self);
void func_0022AF20(igObjectPool *pool, igObject *(*instantiate)(void *memoryPool));
void func_0022EC60(igTraversalFunctionList *list, igMetaObject *meta,
                   int (*function)(igCommonTraversal *, ParticleTimer *));
igTimeAttr *instantiateFromPool__10igTimeAttrFP12igMemoryPool(void *memoryPool);

void resetFields__12ParticleInfoFb(ParticleInfo *self, bool reset);
void resetFields__13ParticleTimerFb(ParticleTimer *self);
void resetFields__13ParticleArrayFb(ParticleArray *self);
int particle_timer_trav_proc(igCommonTraversal *traversal, ParticleTimer *timer);
int particle_timer_visit(ParticleTimer *self, igCommonTraversal *traversal);

void particle_module_register(void);
void particle_module_init(void);
void *instantiateVtable__12ParticleInfoFv(void);
void *instantiateVtable__13ParticleTimerFv(void);
void *instantiateVtable__13ParticleArrayFv(void);
void registerClass__13ParticleArrayFv(void);
igObjectRef arkRegister__13ParticleArrayFv(void);
igMetaObject *getClassMeta__13ParticleArrayFv(void);
void arkRegisterFields__13ParticleArrayFv(void);
void registerClass__13ParticleTimerFv(void);
igObjectRef arkRegister__13ParticleTimerFv(void);
igMetaObject *getClassMeta__13ParticleTimerFv(void);
void arkRegisterFields__13ParticleTimerFv(void);
igMetaEnum *getMetaEnum_IG_PARTICLE_TIME_TYPE(void);
igMetaEnum *getMetaEnum_IG_PARTICLE_ALPHA_FUNCTION(void);
igMetaEnum *getMetaEnum_IG_PARTICLE_ALPHA_TYPE(void);
igMetaEnum *getMetaEnum_IG_PARTICLE_EMITTER_TYPE(void);
void registerClass__12ParticleInfoFv(void);
igObjectRef arkRegister__12ParticleInfoFv(void);
igMetaObject *getClassMeta__12ParticleInfoFv(void);
igMetaObject *ig_scene_info_get_static_meta(void);
void arkRegisterFields__12ParticleInfoFv(void);

}

/* The module's register function, called from app_register_modules. */
void particle_module_register(void) {
    registerClass__12ParticleInfoFv();
    registerClass__13ParticleTimerFv();
    registerClass__13ParticleArrayFv();
}

/* Module init: runs once, from each class registration. The flag and its guard are in .sbss
 * (D_0046EAA4, D_0046EAA8), so this links when the unit's data moves. */
void particle_module_init(void) {
    static bool initialized = false;

    if (!initialized) {
        initialized = true;
    }
}

/* ParticleArray's vtable probe: builds a temporary ParticleArray with new, deletes it and returns its
 * vtable pointer, for the class registration. */
INCLUDE_ASM("asm/nonmatchings/game/game_3D4F40", instantiateVtable__13ParticleArrayFv);

/* Queues ParticleArray's registration (arkRegister__13ParticleArrayFv) with func_0015E780. */
void registerClass__13ParticleArrayFv(void) {
    func_0015E780(arkRegister__13ParticleArrayFv);
}

/* Registers ParticleArray (a subclass of igParticleArray). */
igObjectRef arkRegister__13ParticleArrayFv(void) {
    particle_module_init();
    igObjectRef meta = func_0015E830(0, &ParticleArray::_Meta, ig_particle_array_ark_register, ig_particle_array_get_static_meta,
                                         getClassMeta__13ParticleArrayFv, D_00459F20, sizeof(ParticleArray),
                                         instantiateVtable__13ParticleArrayFv, 0, arkRegisterFields__13ParticleArrayFv, 0, NULL);
    return meta;
}

/* Returns ParticleArray::_Meta, registering the class first when it is not registered yet. */
inline igMetaObject *getClassMeta__13ParticleArrayFv(void) {
    if (ParticleArray::_Meta == NULL || !ParticleArray::_Meta->isRegistered()) {
        registerClass__13ParticleArrayFv();
    }
    return ParticleArray::_Meta;
}

/* ParticleArray's fields: _xImageCount, _yImageCount (1.0) and _loopTime (true). */
void arkRegisterFields__13ParticleArrayFv(void) {
    igMetaObject *meta = ParticleArray::_Meta;
    int base = ig_meta_object_get_meta_field_count(ParticleArray::_Meta);

    ig_meta_object_append_meta_fields(meta, D_00424E98, 3);
    ig_float_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, base), 1.0f);
    ig_float_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, base + 1), 1.0f);
    ig_bool_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, base + 2), true);
    func_0015DBF0(meta, D_00424EA8, D_00424EB8, D_00424EC8, base);
}

/* ParticleTimer's vtable probe: builds a temporary ParticleTimer and returns its vtable pointer. */
INCLUDE_ASM("asm/nonmatchings/game/game_3D4F40", instantiateVtable__13ParticleTimerFv);

/* Queues ParticleTimer's registration (arkRegister__13ParticleTimerFv) with func_0015E780. */
void registerClass__13ParticleTimerFv(void) {
    func_0015E780(arkRegister__13ParticleTimerFv);
}

/* Registers ParticleTimer (a subclass of igGeometry). */
igObjectRef arkRegister__13ParticleTimerFv(void) {
    particle_module_init();
    igObjectRef meta = func_0015E830(0, &ParticleTimer::_Meta, ig_geometry_ark_register, ig_geometry_get_static_meta,
                                         getClassMeta__13ParticleTimerFv, D_00459F60, sizeof(ParticleTimer),
                                         instantiateVtable__13ParticleTimerFv, 0, arkRegisterFields__13ParticleTimerFv, 0, NULL);
    return meta;
}

/* Returns ParticleTimer::_Meta, registering the class first when it is not registered yet. */
inline igMetaObject *getClassMeta__13ParticleTimerFv(void) {
    if (ParticleTimer::_Meta == NULL || !ParticleTimer::_Meta->isRegistered()) {
        registerClass__13ParticleTimerFv();
    }
    return ParticleTimer::_Meta;
}

/* ParticleTimer's fields: _timeRunning (true), _timeBias and _time (0). */
void arkRegisterFields__13ParticleTimerFv(void) {
    igMetaObject *meta = ParticleTimer::_Meta;
    int base = ig_meta_object_get_meta_field_count(ParticleTimer::_Meta);

    ig_meta_object_append_meta_fields(meta, D_00424ED8, 3);
    ig_bool_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, base), true);
    func_0014DDE0(ig_meta_object_get_meta_field(meta, base + 1), 0);
    func_0014DDE0(ig_meta_object_get_meta_field(meta, base + 2), 0);
    func_0015DBF0(meta, D_00424EE8, D_00424EF8, D_00424F08, base);
}

/* The getMetaEnum functions of IG_PARTICLE_TIME_TYPE (3 values), IG_PARTICLE_ALPHA_FUNCTION (2),
 * IG_PARTICLE_ALPHA_TYPE (3) and IG_PARTICLE_EMITTER_TYPE (5), in that order: each makes the
 * enum's igMetaEnum from its value and name tables on first use and returns it. The pairing
 * comes from ParticleInfo's enum fields in arkRegisterFields__12ParticleInfoFv. */
igMetaEnum *getMetaEnum_IG_PARTICLE_TIME_TYPE(void) {
    if (D_0050AA20 == NULL) {
        D_0050AA20 = ig_meta_enum_create(D_0045A000, D_00424F18, D_00424F28, 3);
    }
    return D_0050AA20;
}

igMetaEnum *getMetaEnum_IG_PARTICLE_ALPHA_FUNCTION(void) {
    if (D_0050AA28 == NULL) {
        D_0050AA28 = ig_meta_enum_create(D_0045A060, D_00424F38, D_00424F40, 2);
    }
    return D_0050AA28;
}

igMetaEnum *getMetaEnum_IG_PARTICLE_ALPHA_TYPE(void) {
    if (D_0050AA30 == NULL) {
        D_0050AA30 = ig_meta_enum_create(D_0045A0E0, D_00424F48, D_00424F58, 3);
    }
    return D_0050AA30;
}

igMetaEnum *getMetaEnum_IG_PARTICLE_EMITTER_TYPE(void) {
    if (D_0050AA38 == NULL) {
        D_0050AA38 = ig_meta_enum_create(D_0045A1A0, D_00424F70, D_00424F90, 5);
    }
    return D_0050AA38;
}

/* ParticleInfo's vtable probe: builds a temporary ParticleInfo, destroys it with __dt__11igSceneInfoFv
 * and returns its vtable pointer. */
INCLUDE_ASM("asm/nonmatchings/game/game_3D4F40", instantiateVtable__12ParticleInfoFv);

/* igSceneInfo's destructor, an out-of-line inline copy: releases the references at 0x3C, 0x1C,
 * 0x18 and 0x14, then destroys the igInfo and igNamedObject parts. */
INCLUDE_ASM("asm/nonmatchings/game/game_3D4F40", __dt__11igSceneInfoFv);

/* Queues ParticleInfo's registration (arkRegister__12ParticleInfoFv) with func_0015E780. */
void registerClass__12ParticleInfoFv(void) {
    func_0015E780(arkRegister__12ParticleInfoFv);
}

/* Registers ParticleInfo (a subclass of igSceneInfo). */
igObjectRef arkRegister__12ParticleInfoFv(void) {
    particle_module_init();
    igObjectRef meta = func_0015E830(0, &ParticleInfo::_Meta, arkRegister__11igSceneInfoFv, ig_scene_info_get_static_meta,
                                         getClassMeta__12ParticleInfoFv, D_0045A1C0, sizeof(ParticleInfo),
                                         instantiateVtable__12ParticleInfoFv, 0, arkRegisterFields__12ParticleInfoFv, 0, D_00424FA8);
    return meta;
}

/* Returns ParticleInfo::_Meta, registering the class first when it is not registered yet. */
inline igMetaObject *getClassMeta__12ParticleInfoFv(void) {
    if (ParticleInfo::_Meta == NULL || !ParticleInfo::_Meta->isRegistered()) {
        registerClass__12ParticleInfoFv();
    }
    return ParticleInfo::_Meta;
}

/* igSceneInfo's static meta getter, an out-of-line inline copy: arkRegister__12ParticleInfoFv
 * passes it to func_0015E830 as the parent's meta getter, where the other two classes pass
 * ig_geometry_get_static_meta and ig_particle_array_get_static_meta. */
igMetaObject *ig_scene_info_get_static_meta(void) {
    return _Meta__11igSceneInfo;
}

/* ParticleInfo's fields: the curve points (192 floats) and control counts (32), _lifetime 10.0,
 * _count 10, _texture as an igImage reference, the four enum fields, _xImageCount and _yImageCount 1
 * and _startOffset 0.0. */
void arkRegisterFields__12ParticleInfoFv(void) {
    igMetaObject *meta = ParticleInfo::_Meta;
    int base = ig_meta_object_get_meta_field_count(ParticleInfo::_Meta);
    igMetaField *field;

    ig_meta_object_append_meta_fields(meta, D_00424FB0, 17);
    field = ig_meta_object_get_meta_field(meta, base);
    ((igFloatArrayMetaField *)field)->_num = 192;
    field->_resetMethod = 3;
    field = ig_meta_object_get_meta_field(meta, base + 1);
    ((igFloatArrayMetaField *)field)->_num = 32;
    field->_resetMethod = 3;
    ig_float_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, base + 2), 10.0f);
    ig_int_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, base + 3), 10);
    field = ig_meta_object_get_meta_field(meta, base + 4);
    if (_Meta__7igImage == NULL) {
        _Meta__7igImage = func_00120590(D_00470908->_metaObjectPool);
    }
    ((igObjectRefMetaField *)field)->_metaObject = _Meta__7igImage;
    field = ig_meta_object_get_meta_field(meta, base + 5);
    ig_enum_meta_field_set_default_value(field, D_004250E8);
    ((igEnumMetaField *)field)->_getMetaEnumFunction = getMetaEnum_IG_PARTICLE_ALPHA_TYPE;
    field = ig_meta_object_get_meta_field(meta, base + 6);
    ig_enum_meta_field_set_default_value(field, D_004250F0);
    ((igEnumMetaField *)field)->_getMetaEnumFunction = getMetaEnum_IG_PARTICLE_ALPHA_FUNCTION;
    field = ig_meta_object_get_meta_field(meta, base + 9);
    ig_enum_meta_field_set_default_value(field, D_004250F8);
    ((igEnumMetaField *)field)->_getMetaEnumFunction = getMetaEnum_IG_PARTICLE_TIME_TYPE;
    field = ig_meta_object_get_meta_field(meta, base + 11);
    ig_enum_meta_field_set_default_value(field, D_00425100);
    ((igEnumMetaField *)field)->_getMetaEnumFunction = getMetaEnum_IG_PARTICLE_EMITTER_TYPE;
    ig_int_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, base + 13), 1);
    ig_int_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, base + 14), 1);
    ig_float_meta_field_set_default_value(ig_meta_object_get_meta_field(meta, base + 16), 0.0f);
    func_0015DBF0(meta, D_00425000, D_00425050, D_004250A0, base);
}

igMetaObject *ParticleInfo::getMeta() {
    return _Meta;
}

/* ParticleInfo's slot 0x30: the base's, then (when asked) clears the curve points and the
 * control counts. */
void resetFields__12ParticleInfoFb(ParticleInfo *self, bool reset) {
    self->igSceneInfo::resetFields(reset);
    if (reset) {
        memset(self->_points, 0, sizeof(self->_points));
        memset(self->_numControls, 0, sizeof(self->_numControls));
    }
}

igMetaObject *ParticleTimer::getMeta() {
    return _Meta;
}

/* ParticleTimer's slot 0x30: the base's, then registers the timer's traversal function
 * particle_timer_trav_proc for ParticleTimer with the traversal ig_common_traversal_instantiate_from_pool returns. */
void resetFields__13ParticleTimerFb(ParticleTimer *self) {
    resetFields__6igNodeFb(self);
    igRef<UnkTraversalHolder> traversal(ig_common_traversal_instantiate_from_pool(0), igTakeReference());
    igTraversalFunctionList *list = traversal._ptr->_travProcs;

    func_0022EC60(list, getClassMeta__13ParticleTimerFv(), particle_timer_trav_proc);
}

igMetaObject *ParticleArray::getMeta() {
    return _Meta;
}

/* ParticleArray's slot 0x30: the base's, then the particle data size (0xA0 bytes). */
void resetFields__13ParticleArrayFb(ParticleArray *self) {
    resetFields__15igParticleArrayFb(self);
    self->_particleDataSize = 0xA0;
}

/* ParticleArray's slot 0x68, igParticleArray's (num, offset, status, time) update: writes the
 * point-sprite vertices of particles offset..offset + num - 1 for the time; returns 0 only when
 * no visual context exists (status 1), else 1 with status 0, 1 (past _particleLifeEnd) or 2
 * (before _particleLifeStart).
 * - With _loopTime the time is first wrapped into 0.._particleLifeEnd. The function at 0x297ED0
 *   that does it is named fmod in the SDK table, but it jumps to __ieee754_fmod, whose body is
 *   fdlibm's fmod (the zero/NaN test returns x * y / (x * y), then the bit-by-bit remainder).
 * - Setup as the base's: the current visual context (func_001AFDC0) and its igPointSpriteExt,
 *   slot 0x54 when the array is not yet set up; then a new igVertexArray of the particle count
 *   (format bits 1, 4 and 0x200000) handed to the point sprite (its slot 0x84) when there is none.
 * - Per particle (slot 0x60 gives the 0xA0-byte record): local time t = time - lifeStart, or
 *   (time + its offset 0x7C - lifeStart) wrapped by fmod into the life span; each value is
 *   start + rate * t + accel * t * t: position (0x00/0x0C/0x18, point sprite slot 0x88 with the
 *   velocity), colour (0x24/0x34/0x44, packed by ig_vec4f_pack_color, slot 0x90), size (0x54/0x5C/0x64,
 *   func_001A6FA0) and two texture coordinates (0x6C/0x80/0x88 and 0x74/0x90/0x98, slot 0xA0
 *   units 0 and 1), these wrapped by fmod into 1 / _xImageCount and 1 / _yImageCount when the
 *   count is above 1 (a sprite-sheet frame). */
INCLUDE_ASM("asm/nonmatchings/game/game_3D4F40", update__13ParticleArrayFUiUiPif);

/* ParticleTimer's entry in the common traversal's function list (resetFields__13ParticleTimerFb
 * registers it through func_0022EC60): runs the visit below with its arguments swapped. */
int particle_timer_trav_proc(igCommonTraversal *traversal, ParticleTimer *timer) {
    return particle_timer_visit(timer, traversal);
}

/* Advances the timer to the traversal's time and pushes the elapsed time as a time
 * attribute while the traversal visits the timer's children.
 * Time: the first visit (_time -1) starts the bias there; while _timeRunning is clear the bias
 * moves with the traversal's time, so the elapsed time stands still.
 * Visit: an igTimeAttr from the traversal's pool (func_0022AF20 grows it) carries the elapsed
 * time; it is pushed on the attribute stack (func_00201A90) and as the traversal's time
 * (pushTimeLong__17igCommonTraversalFl) around the children's visit (func_00209FF0), then both
 * are popped and the visit's result returned. NON_MATCHING:the pool test
 * compares into $at where the game uses $v0 (docs/hard-functions.md). */
int particle_timer_visit(ParticleTimer *self, igCommonTraversal *traversal) {
    long now = traversal->getTimeLong();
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
        func_0022AF20(pool, (igObject *(*)(void *))instantiateFromPool__10igTimeAttrFP12igMemoryPool);
    }
    index = pool->_freeIndex++;
    attr = ((igTimeAttr **)pool->_data)[index];
    attr->_time = elapsed;
    traversal->pushTimeLong(elapsed);
    func_00201A90(stack, attr);
    result = func_00209FF0(traversal, self);
    func_00201B60(stack, attr);
    traversal->popTimeLong();
    return result;
}
