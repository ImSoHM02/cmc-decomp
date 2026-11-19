/* Tracks, clips and stage-entry lights: the reference array (UnkRefArray), the base track and its
 * timed and animation tracks (time in nanoseconds, speed, pause, sound cues, alpha), the
 * clips of g_stage, the two-light sets of the stage entries and the entries' scene setup. */
#include "common.h"
#include "alchemy/igObject.h"
#include "alchemy/igMemoryPool.h"
#include "alchemy/igLightAttr.h"
#include "alchemy/igLightStateAttr.h"
#include "game/track.h"
#include "game/battle.h"

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

/* The object a timed track drives (the reference at 0xA8 of the derived track): an Alchemy
 * object whose virtual function at 0x94 takes the track's time. */
class UnkTimeTarget : public igObject {
public:
    virtual void unk54();
    virtual void unk58();
    virtual void unk5C();
    virtual void unk60();
    virtual void unk64();
    virtual void unk68();
    virtual void unk6C();
    virtual void unk70();
    virtual void unk74();
    virtual void unk78();
    virtual void unk7C();
    virtual void unk80();
    virtual void unk84();
    virtual void unk88();
    virtual void unk8C();
    virtual void unk90();
    virtual void setTime(s64 time);
};

/* The derived track of vtable D_0046E270 (constructor func_00331340). */
class UnkTimedTrack : public UnkTrack {
public:
    /* 0xA8 */ igRef<UnkTimeTarget> target;
    /* 0xAC */ char padAC[4];
    /* 0xB0 */ s64 unkB0;
    /* 0xB8 */ char unkB8[8];
    UnkTimedTrack();
};

/* The object the track of vtable D_0046E230 holds at 0xA8 (built by func_00331F40). */
class UnkAnimNode : public igObject {
public:
    virtual void unk54();
    virtual igObject *unk58();
    virtual igObject *unk5C();
};

/* The playback state func_00332570 returns for an animation track (an igAnimationState:
 * 0x14 is its _status). */
typedef struct UnkAnimState {
    /* 0x00 */ char pad00[0x14];
    /* 0x14 */ s32 unk14;
} UnkAnimState;

/* The animation's state list (igAnimationCombiner::_animationStateList): a count at 0x08 and
 * the states at 0x10. */
typedef struct UnkAnimStateList {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ s32 count;
    /* 0x0C */ char pad0C[4];
    /* 0x10 */ UnkAnimState **states;
} UnkAnimStateList;

/* The animation an animation track plays (made by instantiateFromPool__19igAnimationCombinerFP12igMemoryPool). */
class UnkAnim : public igObject {
public:
    /* 0x08 */ char pad08[4];
    /* 0x0C */ UnkAnimNode *node;
    /* 0x10 */ char pad10[8];
    /* 0x18 */ UnkAnimStateList *states;
};

typedef igRef<UnkAnim> UnkAnimRef;

class UnkAnimHolder : public igObject {
public:
    /* 0x08 */ char pad08[0x18];
    /* 0x20 */ UnkAnimRef anim;
    /* 0x24 */ void *buf24;
    /* 0x28 */ void *buf28;
    UnkAnimHolder();
};

/* The derived track of vtable D_0046E230 (constructor func_00331C80). */
class UnkAnimTrack : public UnkTrack {
public:
    /* 0xA8 */ igRef<UnkAnimHolder> holder;
    /* 0xAC */ char padAC[4];
    /* 0xB0 */ char unkB0[8];
    UnkAnimTrack();
};

/* Points a light state at a light (as game_3239B0). */
inline void setLight(igLightStateAttr *state, igLightAttr *attr) {
    state->_light = attr;
}

/* A light (constructor func_00334A40): position, two colour vectors, and three Alchemy
 * objects at 0x30-0x38 (func_001096F0 and func_00109100 make the first two). */
typedef struct UnkLight {
    /* 0x00 */ f32 pos[4];
    /* 0x10 */ igVec4f color0;
    /* 0x20 */ igVec4f color1;
    /* 0x30 */ igRef<igLightAttr> ref30;
    /* 0x34 */ igRef<igLightStateAttr> ref34;
    /* 0x38 */ igRef<igLightStateAttr> ref38;
    /* 0x3C */ char unk3C[4];
    UnkLight();
} UnkLight;

/* A scene graph node: virtual 0x58 returns a child; an attribute list at 0x20 (an
 * igAttrSet's _attributes, func_00335580). */
class UnkSceneNode : public igObject {
public:
    virtual void unk54();
    virtual UnkSceneNode *child(s32 index);
    /* 0x08 */ char pad08[0x18];
    /* 0x20 */ void *list20;
};

typedef igRef<UnkSceneNode> UnkNodeRef;

/* An object of the light set with an attribute list at 0x1C (func_00335580). */
class UnkLitObject : public igObject {
public:
    /* 0x08 */ char pad08[0x14];
    /* 0x1C */ void *list1C;
};

/* The two lights at 0x58 of a stage entry's object at 0x10C (func_00335730, game_2AB7A0),
 * after eleven object references and eleven scene nodes (destructor func_00335150). */
typedef struct UnkLightSet {
    /* 0x00 */ igRef<UnkLitObject> refs[11];
    /* 0x2C */ UnkNodeRef nodes[11];
    /* 0x58 */ UnkLight *lights[2];
} UnkLightSet;

/* The node list func_001E8A50 makes: a count at 0x08 and the nodes at 0x10. */
typedef struct UnkSceneList {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ s32 count;
    /* 0x0C */ char pad0C[4];
    /* 0x10 */ UnkSceneNode **nodes;
} UnkSceneList;

/* The renderer object at g_stage + 0x7610 (as game_337FF0). */
typedef struct UnkStatus {
    s32 value;
} UnkStatus;

class UnkRenderer {
public:
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual void unk5C();
    virtual UnkStatus unk60(void *request, s32 arg);
};

typedef struct Stage {
    /* 0x0000 */ char pad0000[0x7610];
    /* 0x7610 */ UnkRenderer *renderer;
} Stage;

/* A scene object kept in a list (prev 0x124, next 0x128): flags at 0xF0 (2 done, 8 queued,
 * 0x20 immediate), a render request at 0x134 (active byte, then the owner). */
typedef struct UnkScene {
    /* 0x000 */ char pad000[0xA8];
    /* 0x0A8 */ UnkObjRef refA8;
    /* 0x0AC */ char padAC[4];
    /* 0x0B0 */ UnkObjRef refB0;
    /* 0x0B4 */ UnkObjRef refB4;
    /* 0x0B8 */ UnkObjRef refB8;
    /* 0x0BC */ UnkObjRef refBC;
    /* 0x0C0 */ UnkObjRef refC0;
    /* 0x0C4 */ UnkObjRef refC4;
    /* 0x0C8 */ UnkObjRef refC8;
    /* 0x0CC */ s32 unkCC;
    /* 0x0D0 */ UnkObjRef refD0;
    /* 0x0D4 */ s32 unkD4;
    /* 0x0D8 */ s32 unkD8;
    /* 0x0DC */ UnkObjRef refDC;
    /* 0x0E0 */ UnkObjRef refE0;
    /* 0x0E4 */ UnkObjRef refE4;
    /* 0x0E8 */ UnkObjRef refE8;
    /* 0x0EC */ char padEC[4];
    /* 0x0F0 */ u32 flags;
    /* 0x0F4 */ char padF4[0x30];
    /* 0x124 */ struct UnkScene *prev;
    /* 0x128 */ struct UnkScene *next;
    /* 0x12C */ char pad12C[8];
    /* 0x134 */ u8 active;
    /* 0x135 */ char pad135[3];
    /* 0x138 */ struct UnkScene *self;
    UnkScene();
} UnkScene;

extern "C" {

extern s64 D_00493380;
extern f32 g_frame_time;

void *memset(void *dst, int c, u32 n);
s64 __divdi3(s64 a, s64 b);
void func_0014F610(void *p);
void func_0014F780(void *p);
void *func_0014F490(u32 size, s32 arg1);
void *func_0014F4F0(void *p, u32 size);
void func_002B6000(u32 start, u32 end);

s32 func_0032E630(void);
s32 func_0032E6B0(void);
void refarray_clear(UnkRefArray *array);
s32 refarray_set(UnkRefArray *array, s32 index, UnkObjRef *value);
void func_0032F180(UnkTrack *track);
s32 func_0032F4B0(UnkTrack *track, f32 time);
s32 func_0032F510(UnkTrack *track);
UnkObjRef func_00331110(UnkTrack *track);
void func_003314F0(UnkTrack *track, UnkObjRef *ref);
void func_00331570(UnkTimedTrack *track);
f32 func_003315E0(UnkTimedTrack *track);
s32 func_00331630(UnkTrack *track, u32 mode);
s32 func_00331660(UnkTimedTrack *track, f32 frame);
f32 func_00331650(UnkTrack *track, f32 speed);
void track_pause(UnkTrack *track);
s32 func_003322F0(UnkTrack *track, s32 arg, f32 start, f32 end);
s32 func_003323E0(UnkTrack *track, s32 arg, u32 mode, f32 a, f32 b, f32 time, f32 d);
void track_resume(UnkTimedTrack *track);
void track_set_frame(UnkTrack *track, f32 frame);
void func_00331D80(UnkAnimTrack *track);
f32 func_00331DF0(UnkAnimTrack *track);
f32 func_00331F20(UnkTrack *track, f32 speed);
void func_00331F30(UnkAnimTrack *track);
void func_001FECE0(igObject *anim);
UnkObjRef func_00332D20(UnkClip *clip);
s32 clip_tick(UnkClip *clip, s32 arg1);
s32 clip_release(UnkClip *clip, s32 arg1);
s32 func_00333090(UnkClip *clip);
s32 func_003330F0(UnkClip *clip);
igObject *func_00333140(UnkClip *clip, s32 index);
UnkObjRef func_002AD910(UnkRefArray *refs);
void func_00313AC0(igObject *list, igObject *object, s32 arg2);
void func_00333260(UnkClip *clip, igObject *object);
s32 func_00333900(UnkClip *clip, igObject *object, s32 arg2);
void func_00333FB0(UnkClip *clip, UnkObjRef *ref);
UnkObjRef *func_00335130(UnkObjRef *ref);
UnkObjRef *func_00335140(UnkObjRef *ref);
void scene_unlink(UnkScene *scene);
u32 func_003362F0(UnkScene *scene);
s32 func_00336300(UnkScene *scene);
void func_00336380(UnkScene *scene);
UnkObjRef func_003370F0(UnkScene *scene);
s32 func_00337120(UnkScene *scene);
s32 func_00337140(UnkScene *scene);

UnkLight *func_00334D60(UnkLight *light, s32 flags);
void func_00317000(UnkSceneNode *parent, UnkSceneNode *node);
void func_00214590(UnkSceneNode *parent, igObject *object);
void __destroy_arr(void *array, void (*dtor)(void), u32 size, u32 count);
void func_00278E10(void);
void func_00278E90(void);
UnkLightSet *func_00335150(UnkLightSet *set, s32 flags);
igResult func_00161CD0(void *list, igObject *object, s32 arg);
s32 func_00335580(UnkLightSet *set, s32 index);
void *operator_new(u32 size);
void func_00161B00(void *list, igObject *object);
s32 func_00335300(UnkLightSet *set, s32 index, f32 *pos, f32 *color0, f32 *color1);
UnkLight *func_00334A40(UnkLight *light, f32 *pos, f32 *color0, f32 *color1);
s32 anim_value_start(void *value, const void *target, s32 arg2, s32 type, s32 arg4);
void func_00335730(UnkLightSet *set);
UnkScene *func_00335A00(UnkScene *scene, s32 flags);
void func_003324D0(UnkAnimTrack *track);
void func_00332530(UnkAnimTrack *track);
UnkAnimState *func_00332570(UnkAnimTrack *track);
UnkSceneList *func_00337F00(UnkScene *scene, UnkNodeRef *ref);
UnkSceneList *func_001E8A50(s32 arg0);
void func_00337A60(UnkSceneNode *node, UnkSceneList *list, u32 flags);
void func_00337D00(UnkScene *scene, UnkSceneList *list);
extern u8 D_00503280;
igObject *func_00331F40(UnkAnimTrack *track, s32 arg1, s32 arg2);
UnkAnim *instantiateFromPool__19igAnimationCombinerFP12igMemoryPool(s32 arg0);
void func_001FDFB0(UnkAnim *anim, s32 arg1);
void func_001FF4A0(UnkAnim *anim, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
UnkStatus func_0015B640(void *meta, UnkAnimHolder *holder, igObject *object, igMemoryPool *pool);
extern void *D_00473B30;
extern void *D_00473B38;
void func_00331140(UnkTrack *track);
void func_002FF330(u16 sound, s32 arg1, s32 arg2, f32 arg3);
void func_00331060(UnkTrack *track, s8 alpha, s32 frames, u32 packed);
void func_002B4E30(void *value, s32 arg1, void *base, void *target, s32 type, u16 count, u16 mode, f32 time);

extern Stage *g_stage;

}

/* The array's free: the null test is part of it (refarray_clear, refarray_set). */
static inline void UnkRefArray_free(void *p) {
    if (p != NULL) {
        func_0014F610(p);
    }
}

/* Stub: returns 0. */
s32 func_0032E630(void) {
    return 0;
}

/* The slot of the present card record whose byte 2 is n, or 0xFF. */
extern "C" u8 func_0032E640(s32 n) {
    u8 i;

    for (i = 0; i < 32; i++) {
        if ((g_battle_state.cards[i].flags & 1) && g_battle_state.cards[i].unk2 == (u8)n) {
            return i;
        }
    }
    return 0xFF;
}

/* Stub: returns 0. */
s32 func_0032E6B0(void) {
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_0032E6C0);

/* Clears the array; the owner reference's destructor follows. */
UnkRefArray::~UnkRefArray() {
    refarray_clear(this);
}

#ifdef NON_MATCHING
void refarray_clear(UnkRefArray *array) {
    s32 i;

    if (array->data != NULL) {
        for (i = 0; i < array->count; i++) {
            if (array->data[i]._ptr != NULL) {
                array->data[i] = NULL;
            }
        }
        UnkRefArray_free(array->data);
    }
    array->data = NULL;
    array->count = 0;
    array->owner = NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", refarray_clear);
#endif

s32 refarray_set(UnkRefArray *array, s32 index, UnkObjRef *value) {
    s32 count;
    u32 size;

    if (array->count <= index && array->count < (count = index + 1)) {
        count = (count + 3) & ~3;
        size = count * sizeof(UnkObjRef);
        if (array->count == 0) {
            if (array->data != NULL) {
                UnkRefArray_free(array->data);
            }
            array->data = (UnkObjRef *)func_0014F490(size, 1);
        } else {
            array->data = (UnkObjRef *)func_0014F4F0(array->data, size);
            memset(&array->data[array->count], 0, (count - array->count) * sizeof(UnkObjRef));
        }
        array->count = count;
    }
    array->data[index] = *value;
    return 0;
}

#ifdef NON_MATCHING
/* NonMatching: the copy loop's value/offset colouring swapped; see docs/hard-functions.md */
/* Grows the array's storage to hold `count` references, rounded up to 4 (refarray_set,
 * func_0032E9E0). */
static inline void UnkRefArray_grow(UnkRefArray *array, s32 count) {
    u32 size;
    s32 rounded;

    if (array->count < count) {
        rounded = (count + 3) & ~3;
        size = rounded * sizeof(UnkObjRef);
        if (array->count == 0) {
            if (array->data != NULL) {
                UnkRefArray_free(array->data);
            }
            array->data = (UnkObjRef *)func_0014F490(size, 1);
        } else {
            array->data = (UnkObjRef *)func_0014F4F0(array->data, size);
            memset(&array->data[array->count], 0, (rounded - array->count) * sizeof(UnkObjRef));
        }
        array->count = rounded;
    }
}

/* Copies `from`'s references into `array`, growing it to `from`'s length first. */
extern "C" void func_0032E9E0(UnkRefArray *array, UnkRefArray *from) {
    s32 i;

    if (array->count < from->count) {
        UnkRefArray_grow(array, from->count);
    }
    for (i = 0; i < from->count; i++) {
        array->data[i] = from->data[i];
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_0032E9E0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_0032EB50);

#ifdef NON_MATCHING
/* The base track's destructor: the compiler stores the base vtable, then reset(); the
 * members' and the reference array's destructors follow. */
UnkTrack::~UnkTrack() {
    reset();
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", __dt__8UnkTrackFv);
#endif

/* The base track's reset (vtable slot 0x8 of __vt__8UnkTrack; the derived resets call it
 * first). Asm only. */
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_0032F180);

/* Sets the track's time from a frame number: frames x 1,000,000,000 / 60 nanoseconds (slot
 * 0x10 of all three track vtables). */
void track_set_frame(UnkTrack *track, f32 frame) {
    track->ticks = (s64)frame * 1000000000 / 60;
}

/* 1 while `time` lies in the last frame before the track's time. */
s32 func_0032F4B0(UnkTrack *track, f32 time) {
    f32 now = track->getTime();
    s32 result = 0;

    if (!(time <= now - g_frame_time) && time <= now) {
        result = 1;
    }
    return result;
}

/* Asks whether the track has run out: 1 when the next frame passes its end time (0x94), else
 * -1 when the play mode is not 1, else 0. The script wait opcodes poll it. */
#ifdef NON_MATCHING
s32 func_0032F510(UnkTrack *track) {
    f32 now = track->getTime();

    if (!(now + g_frame_time <= track->endFrame)) {
        return 1;
    }
    if ((track->flags & 3) != 1) {
        return -1;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_0032F510);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_0032F580);

INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_0032FEF0);

INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_00330240);

INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_00330480);

INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_00330E70);

/* Sets the track's alpha (colour byte 3) now, or animates it over `frames` frames; the low
 * byte of `packed` is a count less one, the high bits a mode (0x1028 keeps animations
 * already running on the colour). */
#ifdef NON_MATCHING
void func_00331060(UnkTrack *track, s8 alpha, s32 frames, u32 packed) {
    u16 count = (packed & 0xFF) + 1;
    u16 mode = packed >> 8;

    if (!(mode & 0x1028)) {
        func_002B6000((u32)&track->color.a, (u32)(&track->color.a + 1));
    }
    if (frames == 0) {
        track->color.a = alpha;
    } else {
        func_002B4E30(&track->color.a, 0, &track->color.a, &alpha, 1, count, mode | 0x8000, frames);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_00331060);
#endif

/* Returns a new reference to the object at 0x10. */
UnkObjRef func_00331110(UnkTrack *track) {
    return track->ref10;
}

/* Plays the sounds of the track's cue lists: cueSounds holds sound ids, cueFrames the frames they
 * start at (0xFFFF ends a list); cueSoundPos/cueFramePos are the positions, cueSoundCount/cueFrameCount the lengths (0: up to the 0xFFFF end). */
#ifdef NON_MATCHING
void func_00331140(UnkTrack *track) {
    s64 time;
    u16 count;
    u16 last;

    if (track->cueSounds == NULL || track->cueFrames == NULL) {
        return;
    }
    if (track->cueFramePos == 0xFFFF) {
        if (track->ticks > (s64)track->cueFrames[0] * 1000000000 / 60) {
            return;
        }
        track->cueFramePos = 0;
    }
    time = (s64)track->cueFrames[track->cueFramePos] * 1000000000 / 60;
    if (time <= track->unk80) {
        if (track->ticks < time) {
            return;
        }
    } else if (track->ticks >= track->unk70) {
        return;
    }
    func_002FF330(track->cueSounds[track->cueSoundPos], 0x40, 0, 120.0f);
    track->cueSoundPos++;
    track->cueFramePos++;
    count = track->cueSoundCount;
    if ((count != 0 && track->cueSoundPos >= count) || track->cueSounds[track->cueSoundPos] == 0xFFFF) {
        track->cueSoundPos = 0;
    }
    last = track->cueFrameCount;
    if ((last != 0 && track->cueFramePos >= last) || track->cueFrames[track->cueFramePos] == 0xFFFF) {
        track->cueFramePos = 0xFFFF;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_00331140);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_00331340);

/* Sets the track's object reference at 0x10. */
void func_003314F0(UnkTrack *track, UnkObjRef *ref) {
    track->ref10 = *ref;
}

/* The timed track's reset (slot 0x8 of D_0046E270): the base reset, drop the target, and stop
 * the animations on the track itself. */
void func_00331570(UnkTimedTrack *track) {
    func_0032F180(track);
    track->target = NULL;
    func_002B6000((u32)track, (u32)track->unkB8);
}

/* The time in frames (60 a second) from the nanosecond count at 0x68. */
f32 func_003315E0(UnkTimedTrack *track) {
    return (f32)(track->ticks * 3 / 12500) / 4000.0f;
}

/* The timed track's setMode (slot 0x14): replaces flag bits 0, 1 and 5 with `mode`; returns
 * 0. */
s32 func_00331630(UnkTrack *track, u32 mode) {
    track->flags = (track->flags & ~0x23) | mode;
    return 0;
}

/* The timed track's setSpeed (slot 0x18): stores the speed at 0x98; returns 0. */
f32 func_00331650(UnkTrack *track, f32 speed) {
    track->speed = speed;
    return 0.0f;
}

/* The timed track's seek (slot 0x20): sets its time to `frame` and its range to the target's
 * length, and unpauses it; returns 0. */
s32 func_00331660(UnkTimedTrack *track, f32 frame) {
    s64 ticks = (s64)frame * 1000000000 / 60;

    track->timeBase = ticks - D_00493380;
    track->ticks = ticks;
    track->unk70 = ticks;
    track->unk88 = track->unkB0;
    track->unk80 = track->unkB0;
    if (track->unk80 < track->unk88) {
        track->unk88 = track->unk80;
    }
    track->unk90 = frame;
    track->endFrame = (f32)(track->unkB0 * 3 / 12500) / 4000.0f;
    if (track->endFrame == 0.0f) {
        track->endFrame = -1.0f;
    }
    track->unkA0 = 0;
    track->flags &= ~8;
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_00331780);

/* Pauses the track (flag 8; slot 0x28 of D_0046E270). */
void track_pause(UnkTrack *track) {
    track->flags |= 8;
}

/* The timed track's resume (slot 0x2C): rebases the time on the clock D_00493380, hands it to
 * the target and clears the pause flag 8. */
void track_resume(UnkTimedTrack *track) {
    track->timeBase = track->ticks - D_00493380;
    track->target->setTime(track->timeBase);
    track->flags &= ~8;
}

INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_00331990);

INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_00331C80);

/* The animation track's reset (slot 0x8 of D_0046E230): the base reset, drop the holder, and
 * stop the animations on the track itself. */
void func_00331D80(UnkAnimTrack *track) {
    func_0032F180(track);
    track->holder = NULL;
    func_002B6000((u32)track, (u32)track->unkB0);
}

/* The animation track's time in frames from the nanosecond count at 0x68 (slot 0xC). */
f32 func_00331DF0(UnkAnimTrack *track) {
    return (f32)(track->ticks * 3 / 12500) / 4000.0f;
}

INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_00331E40);

/* The animation track's setSpeed (slot 0x18): stores the speed at 0x98 and returns it. */
f32 func_00331F20(UnkTrack *track, f32 speed) {
    track->speed = speed;
    return speed;
}

/* Slot 0x1C of the animation track: calls func_001FECE0 on the holder's animation. */
void func_00331F30(UnkAnimTrack *track) {
    func_001FECE0(track->holder->anim._ptr);
}

/* Builds the holder's animation from `arg1`/`arg2`, binds its two outputs and pauses the
 * track (virtual 0x28); returns the new animation. */
#ifdef NON_MATCHING
igObject *func_00331F40(UnkAnimTrack *track, s32 arg1, s32 arg2) {
    UnkAnimRef anim(instantiateFromPool__19igAnimationCombinerFP12igMemoryPool(0), igTakeReference());
    igObject *out0;
    igObject *out1;
    UnkAnimHolder *holder;

    func_001FDFB0(anim._ptr, arg1);
    func_001FF4A0(anim._ptr, arg2, 0, 4, 1);
    holder = track->holder._ptr;
    holder->anim = anim;
    out0 = holder->anim->node->unk58();
    out1 = holder->anim->node->unk5C();
    if (holder->buf24 != NULL) {
        func_0014F610(holder->buf24);
        holder->buf24 = NULL;
    }
    if (holder->buf28 != NULL) {
        func_0014F610(holder->buf28);
        holder->buf28 = NULL;
    }
    func_0015B640(D_00473B30, holder, out0, g_default_mem_pool);
    func_0015B640(D_00473B38, holder, out1, g_default_mem_pool);
    track->pause();
    return anim._ptr;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_00331F40);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_003320F0);

/* Sets the track's range from start to end, given in frames (1/60 s), as nanoseconds. */
s32 func_003322F0(UnkTrack *track, s32 arg, f32 start, f32 end) {
    track->setRange(arg, (s64)start * 1000000000 / 60, (s64)end * 1000000000 / 60);
    return 0;
}

#ifdef NON_MATCHING
/* Sets up the track: unk20(arg, a, d), the mode, unk90 = b, and a time of at least 0 (in frames,
 * kept as nanoseconds at unk80 too); clears flag 8. */
s32 func_003323E0(UnkTrack *track, s32 arg, u32 mode, f32 a, f32 b, f32 time, f32 d) {
    track->unk20(arg, a, d);
    track->setMode(mode);
    track->unk90 = b;
    if (!(time < 0.0f)) {
        track->endFrame = time;
        track->unk80 = (s64)time * 1000000000 / 60;
    }
    track->flags &= ~8;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_003323E0);
#endif

#ifdef NON_MATCHING
/* Pauses an animation track (vtable 0x28 of D_0046E230): every state's status to 1. */
void func_003324D0(UnkAnimTrack *track) {
    UnkAnimStateList *list = track->holder->anim->states;
    s32 i;
    for (i = list->count - 1; i >= 0; i--) {
        UnkAnimState *state = list->states[i];
        if (state != NULL) {
            state->unk14 = 1;
        }
    }
    track->flags |= 8;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_003324D0);
#endif

/* Resumes an animation track (vtable 0x2C of D_0046E230). */
void func_00332530(UnkAnimTrack *track) {
    func_00332570(track)->unk14 = 0;
    track->flags &= ~8;
}

#ifdef NON_MATCHING
/* The last state of the track's animation that is set, or NULL. */
UnkAnimState *func_00332570(UnkAnimTrack *track) {
    UnkAnimStateList *list = track->holder->anim->states;
    s32 i;
    for (i = list->count - 1; i >= 0; i--) {
        UnkAnimState *state = list->states[i];
        if (state != NULL) {
            return state;
        }
    }
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_00332570);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_003325D0);

/* The clip's constructor (the eight references start empty). */
UnkClip::UnkClip() {
    flags = 0;
    refs = NULL;
    unk4C = 0;
}

/* The clip's destructor: the wait counts down once, then the compiler adds the eight
 * references' destructors and the delete. */
UnkClip::~UnkClip() {
    clip_tick(this, 0);
}

/* Returns a new reference to the clip's object at 0x18 (func_0033A790 uses it). */
UnkObjRef func_00332D20(UnkClip *clip) {
    return clip->ref18;
}

/* Starts a clip for an owner: stores the owner id at 0x24 and `flags | 1` at 0x20, with flag
 * 0x40 turned into 0x200 (handbook 3.12). Asm only. */
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_00332D50);

/* Counts the clip's wait down; at zero it is marked finished (0x800). */
inline s32 clip_tick(UnkClip *clip, s32 arg1) {
    if (clip->wait != 0) {
        clip->wait--;
    }
    if (clip->wait == 0) {
        clip->flags |= 0x800;
    }
    return 1;
}

/* Releases everything the clip holds unless it still waits or is locked (bit 31). */
s32 clip_release(UnkClip *clip, s32 arg1) {
    if (clip->wait == 0 && !(clip->flags & 0x80000000)) {
        clip->ref00 = NULL;
        clip->ref08 = NULL;
        clip->ref04 = NULL;
        clip->flags &= ~0xF63;
        clip->ref0C = NULL;
        clip->ref10 = NULL;
        clip->ref14 = NULL;
        clip->ref18 = NULL;
        clip->ref1C = NULL;
        if (clip->refs != NULL) {
            delete clip->refs;
            clip->refs = NULL;
        }
    }
    return 1;
}

/* The stage's per-frame clip check: a finished clip (0x800) is released and gives 0; a clip
 * with flag 0x20 gives 0, or with 0x40 too has its state bits (0xF63) cleared and gives 1;
 * any other clip gives 1. */
s32 func_00333090(UnkClip *clip) {
    u32 flags = clip->flags;

    if (flags & 0x800) {
        clip_release(clip, 1);
        return 0;
    }
    if (flags & 0x20) {
        if (flags & 0x40) {
            clip->flags = flags & ~0xF63;
            return 1;
        }
        return 0;
    }
    return 1;
}

/* Unlocks the clip (clears bit 31) and, when it has no wait, counts it down at once
 * (clip_tick); returns 1 or clip_tick's result. */
s32 func_003330F0(UnkClip *clip) {
    clip->flags &= 0x7FFFFFFF;
    if (clip->wait == 0) {
        return clip_tick(clip, 0);
    }
    return 1;
}

/* The object of the clip's reference array at `index`. */
igObject *func_00333140(UnkClip *clip, s32 index) {
    return clip->refs->data[index]._ptr;
}

INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_00333160);

INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_00333260);

/* Loads a clip from data in memory: registers the data as a memory file named mdl%08x, opens
 * it as an igFile and reads its infos through func_00334030 (the data and size come from
 * func_002B1EA0/func_002B1EF0). Asm only. */
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_003336F0);

#ifdef NON_MATCHING
s32 func_00333900(UnkClip *clip, igObject *object, s32 arg2) {
    if (arg2 != 0) {
        func_00313AC0(func_002AD910(clip->refs)._ptr, object, arg2);
    }
    clip->ref00 = NULL;
    func_00333260(clip, object);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_00333900);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_003339E0);

void func_00333FB0(UnkClip *clip, UnkObjRef *ref) {
    clip->ref10 = *ref;
}

INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_00334030);

INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_003347A0);

/* A light's constructor: its position and two colours, an igLightAttr and two
 * igLightStateAttrs. Asm only. */
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_00334A40);

/* The deleting destructor: the body clears the object's animations and its first
 * reference, then the three references' inline destructors run. */
UnkLight *func_00334D60(UnkLight *light, s32 flags) {
    if (light != NULL) {
        func_002B6000((u32)light, (u32)light->unk3C);
        light->ref30 = NULL;
        light->ref38.~igRef();
        light->ref34.~igRef();
        light->ref30.~igRef();
        if ((s16)flags > 0) {
            func_0014F780(light);
        }
    }
    return light;
}

INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_00334EB0);

/* Inline reference constructors. */
UnkObjRef *func_00335130(UnkObjRef *ref) {
    ref->_ptr = NULL;
    return ref;
}

UnkObjRef *func_00335140(UnkObjRef *ref) {
    ref->_ptr = NULL;
    return ref;
}

/* The light set's deleting destructor written out: each node is detached from its parent
 * (child 0) with its reference and both are released, then the two lights are destroyed
 * and the two reference arrays' destructors run. */
UnkLightSet *func_00335150(UnkLightSet *set, s32 flags) {
    if (set != NULL) {
        s32 i;
        for (i = 0; i < 11; i++) {
            if (set->nodes[i] != NULL) {
                UnkSceneNode *parent = set->nodes[i]->child(0);
                func_00317000(parent, set->nodes[i]);
                func_00214590(parent, set->nodes[i]);
                func_00214590(parent, set->refs[i]);
                set->nodes[i] = NULL;
                set->refs[i] = NULL;
            }
        }
        for (i = 0; i < 2; i++) {
            if (set->lights[i] != NULL) {
                func_00334D60(set->lights[i], 1);
            }
        }
        __destroy_arr(set->nodes, func_00278E10, 4, 11);
        __destroy_arr(set->refs, func_00278E90, 4, 11);
        if ((s16)flags > 0) {
            func_0014F780(set);
        }
    }
    return set;
}

/* Sets light `index` of the set: on first use it creates the light and adds it to the
 * attribute lists of all eleven objects and nodes and enables it; afterwards it animates the
 * light's direction and colours towards the new values (anim_value_start). */
#ifdef NON_MATCHING
s32 func_00335300(UnkLightSet *set, s32 index, f32 *pos, f32 *color0, f32 *color1) {
    UnkLight *light = set->lights[index];
    s32 i;

    if (light == NULL) {
        light = (UnkLight *)operator_new(0x3C);
        if (light != NULL) {
            light = func_00334A40(light, pos, color0, color1);
        }
        set->lights[index] = light;
        for (i = 0; i < 11; i++) {
            if (set->refs[i] != NULL) {
                UnkSceneNode *node = set->nodes[i];
                UnkLight *added = set->lights[index];

                func_00161B00(set->refs[i]->list1C, added->ref30);
                func_00161B00(node->list20, added->ref34);
            }
        }
        if (set->lights[index] != NULL) {
            set->lights[index]->ref34->setEnabled(true);
        }
    } else {
        igVec4f target;
        igVec3f dir;

        if (pos[0] * pos[1] * pos[2] == 0.0f) {
            target.set(0.0f, 0.0f, -1.0f, 1.0f);
        } else {
            target.x = pos[0];
            target.y = pos[1];
            target.z = pos[2];
            target.w = pos[3];
        }
        anim_value_start(light, &target, 0, 10, 0);
        dir.x = light->pos[0];
        dir.y = light->pos[1];
        dir.z = light->pos[2];
        light->ref30->setDirection(dir);
        anim_value_start(&light->color0, color0, 0, 11, 0);
        light->ref30->setDiffuse(light->color0);
        anim_value_start(&light->color1, color1, 0, 10, 0);
        light->ref30->setAmbient(light->color1);
        for (i = 0; i < 11; i++) {
            if (set->refs[i] != NULL) {
                UnkSceneNode *node = set->nodes[i];
                UnkLight *added = set->lights[index];

                func_00161B00(set->refs[i]->list1C, added->ref30);
                func_00161B00(node->list20, added->ref34);
            }
        }
        if (set->lights[index] != NULL) {
            set->lights[index]->ref34->setEnabled(true);
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_00335300);
#endif

#ifdef NON_MATCHING
/* Removes the light at index: each object and node of the set drops it from its attribute
 * list (the light's state made on first use), then the light is destroyed. */
s32 func_00335580(UnkLightSet *set, s32 index) {
    if (set->lights[index] != NULL) {
        s32 i;
        for (i = 0; i < 11; i++) {
            if (set->refs[i] != NULL) {
                UnkLight *light;
                func_00161CD0(set->refs[i]->list1C, set->lights[index]->ref30, 0);
                light = set->lights[index];
                if (!light->ref38._ptr) {
                    light->ref38.instantiate(NULL);
                    setLight(light->ref38._ptr, light->ref30._ptr);
                    light->ref38->setEnabled(true);
                }
                func_00161CD0(set->nodes[i]->list20, light->ref38, 0);
            }
        }
        func_00334D60(set->lights[index], 1);
        set->lights[index] = NULL;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_00335580);
#endif

/* Clears the animations of the set's two lights (func_00334D60's first step). */
void func_00335730(UnkLightSet *set) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (set->lights[i] != NULL) {
            func_002B6000((u32)set->lights[i], (u32)set->lights[i]->unk3C);
        }
    }
}

/* A stage entry's base constructor (0x188 bytes; every stage_entry_create* calls it). Asm
 * only. */
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_00335790);

/* The scene's deleting destructor: only the twelve references' inline destructors. */
UnkScene *func_00335A00(UnkScene *scene, s32 flags) {
    if (scene != NULL) {
        scene->refE8.~igRef();
        scene->refE4.~igRef();
        scene->refE0.~igRef();
        scene->refDC.~igRef();
        scene->refD0.~igRef();
        scene->refC8.~igRef();
        scene->refC4.~igRef();
        scene->refC0.~igRef();
        scene->refBC.~igRef();
        scene->refB8.~igRef();
        scene->refB4.~igRef();
        scene->refB0.~igRef();
        if ((s16)flags > 0) {
            func_0014F780(scene);
        }
    }
    return scene;
}

/* Tears down an entry's scene on the loader thread (job type 1 of func_0033BE70): among other
 * things it calls the track's reset() and then the track destructor on the track at 0xCC. Asm
 * only. */
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_00335D50);

/* Takes the scene out of its list. */
void scene_unlink(UnkScene *scene) {
    if (scene->prev != NULL && scene->next != NULL) {
        scene->prev->next = scene->next;
        scene->next->prev = scene->prev;
    } else if (scene->prev != NULL) {
        scene->prev->next = NULL;
    } else if (scene->next != NULL) {
        scene->next->prev = NULL;
    }
    scene->prev = NULL;
    scene->next = NULL;
}

INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_003360C0);

/* The scene's built flag (2). */
u32 func_003362F0(UnkScene *scene) {
    return scene->flags & 2;
}

/* Builds the scene now when flag 0x20 is set (func_00336380, then the built flag), else marks
 * it queued (8) and posts its request at 0x134 to the stage renderer's loader (virtual 0x60);
 * returns 0. */
s32 func_00336300(UnkScene *scene) {
    if (!(scene->flags & 0x20)) {
        scene->flags |= 8;
        scene->active = 0;
        scene->self = scene;
        g_stage->renderer->unk60(&scene->active, 1);
        return 0;
    }
    func_00336380(scene);
    func_00337120(scene);
    return 0;
}

/* Builds an entry's scene on the loader thread (job type 0), including its track (an
 * UnkAnimTrack for a clip with an actor, else an UnkTimedTrack); 3440 bytes, asm only, so the
 * rest of its work is not listed yet. */
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_00336380);

/* Returns a new reference to the scene's object at 0xA8. */
UnkObjRef func_003370F0(UnkScene *scene) {
    return scene->refA8;
}

/* Sets the scene's built flag (2); returns 0. */
s32 func_00337120(UnkScene *scene) {
    scene->flags |= 2;
    return 0;
}

/* Polls a queued scene build: 0 while it is queued (8) and not loaded (0x10); once loaded
 * both flags are cleared; returns 1 when nothing is pending. */
s32 func_00337140(UnkScene *scene) {
    u32 flags = scene->flags;

    if (flags & 8) {
        if (flags & 0x10) {
            scene->flags = flags & ~0x18;
        } else {
            return 0;
        }
    }
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_00337180);

INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_003374A0);

INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_00337A60);

INCLUDE_ASM("asm/nonmatchings/game/game_32E630", func_00337D00);

/* Builds a scene's render list for the object in `ref` (func_00337A60 fills it with the
 * scene's flags); when the list's first node is the object itself, `ref` moves on to the
 * object's child (virtual 0x58). */
UnkSceneList *func_00337F00(UnkScene *scene, UnkNodeRef *ref) {
    UnkSceneNode *child;
    UnkSceneList *list = func_001E8A50(0);

    D_00503280 = 1;
    func_00337A60(ref->_ptr, list, scene->flags);
    if (list->count != 0) {
        func_00337D00(scene, list);
        if (list->nodes[0] == ref->_ptr) {
            child = ref->_ptr->child(0);
            if (child != NULL) {
                UnkNodeRef::addRef(child);
            }
            if (ref->_ptr != NULL) {
                UnkNodeRef::release(ref->_ptr);
            }
            ref->_ptr = child;
        }
    }
    return list;
}
