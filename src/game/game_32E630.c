/* Tracks, clips and stage-entry lights: the reference array (RefArray), the base track and its
 * timed and animation tracks (time in nanoseconds, speed, pause, sound cues, alpha), the
 * clips of g_stage, the two-light sets of the stage entries and the entries' scene setup. */
#include "common.h"
#include "alchemy/igObject.h"
#include "alchemy/igMemoryPool.h"
#include "alchemy/igLightAttr.h"
#include "alchemy/igLightStateAttr.h"
#include "alchemy/igLightStateSet.h"
#include "alchemy/igLightingStateAttr.h"
#include "game/light.h"
#include "game/track.h"
#include "game/battle.h"
#include "game/stage.h"
#include "alchemy/igNode.h"
#include "alchemy/igNodeList.h"
#include "alchemy/igGraphPath.h"
#include "alchemy/igMetaObject.h"
#include "alchemy/igColorAttr.h"
#include "alchemy/igMaterialAttr.h"
#include "alchemy/igAnimation.h"
#include "alchemy/igAnimationCombiner.h"
#include "alchemy/igAnimationHierarchy.h"
#include "alchemy/igAnimationState.h"
#include "alchemy/igAnimationStateList.h"
#include "alchemy/igMemoryRefMetaField.h"
#include "game/clock.h"
extern "C" {
extern igMetaObject *_Meta__6igFile;
extern void *D_00470910;
int sprintf(char *buf, const char *format, ...);
void func_00151B50(const char *name, void *data, s32 size);
igMetaObject *memfile_get_meta(void);
void *func_001689F0(void *core, const char *name);
void clip_poll_load(Clip *clip);
void track_apply_colors(Track *track);
u32 strlen(const char *s);
int strncmp(const char *a, const char *b, u32 n);
int atoi(const char *s);
igNode *func_00213E60(igGraphPath *path);
s32 camera_path_compare(igGraphPath **a, igGraphPath **b);
}

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

/* The object a timed track drives (the reference at 0xA8 of the derived track): an Alchemy
 * object whose virtual function at 0x94 takes the track's time. */
class TimeTarget : public igObject {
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

/* The derived track of vtable __vt__10TimedTrack (constructor timed_track_init). */
class TimedTrack : public Track {
public:
    /* 0xA8 */ igRef<TimeTarget> target;
    /* 0xAC */ char padAC[4];
    /* 0xB0 */ s64 unkB0;
    /* 0xB8 */ char unkB8[8];
    TimedTrack();
};

class AnimHolder : public igObject {
public:
    /* 0x08 */ char pad08[0x18];
    /* 0x20 */ igRef<igAnimationCombiner> anim;
    /* 0x24 */ void *buf24; /* memory field D_00473B30, sized by the bone count */
    /* 0x28 */ void *buf28; /* memory field D_00473B38, sized by the joint count */
    AnimHolder();
};

/* The derived track of vtable __vt__9AnimTrack (constructor anim_track_init). */
class AnimTrack : public Track {
public:
    /* 0xA8 */ igRef<AnimHolder> holder;
    /* 0xAC */ char padAC[4];
    /* 0xB0 */ s64 unkB0;
    AnimTrack();
};

/* Points a light state at a light (as game_3239B0). */
inline void setLight(igLightStateAttr *state, igLightAttr *attr) {
    state->_light = attr;
}

extern "C" {

extern s64 D_00493380;

void *memset(void *dst, int c, u32 n);
s64 __divdi3(s64 a, s64 b);
void func_0014F780(void *p);
void *func_0014F490(u32 size, s32 arg1);
void *func_0014F4F0(void *p, u32 size);
void anim_stop_in_range(u32 start, u32 end);

s32 func_0032E630(void);
s32 func_0032E6B0(void);
void refarray_clear(RefArray *array);
s32 refarray_set(RefArray *array, s32 index, igObjectRef *value);
void reset__5TrackFv(Track *track);
s32 track_passing_frame(Track *track, f32 time);
s32 track_check_end(Track *track);
igObjectRef func_00331110(Track *track);
void func_003314F0(Track *track, igObjectRef *ref);
void reset__10TimedTrackFv(TimedTrack *track);
f32 getTime__10TimedTrackFv(TimedTrack *track);
s32 setMode__10TimedTrackFUi(Track *track, u32 mode);
s32 timed_track_set_frame_range(TimedTrack *track, f32 frame);
f32 setSpeed__10TimedTrackFf(Track *track, f32 speed);
void track_pause(Track *track);
s32 anim_track_set_frame_range(Track *track, s32 arg, f32 start, f32 end);
s32 anim_track_setup(Track *track, s32 arg, u32 mode, f32 a, f32 b, f32 time, f32 d);
void track_resume(TimedTrack *track);
void track_set_frame(Track *track, f32 frame);
void reset__9AnimTrackFv(AnimTrack *track);
f32 getTime__9AnimTrackFv(AnimTrack *track);
f32 setSpeed__9AnimTrackFf(Track *track, f32 speed);
void func_00331F30(AnimTrack *track);
void func_001FECE0(igObject *anim);
igObjectRef func_00332D20(Clip *clip);
s32 clip_tick(Clip *clip, s32 arg1);
s32 clip_release(Clip *clip, s32 arg1);
s32 clip_update(Clip *clip);
s32 clip_unlock(Clip *clip);
igObject *clip_object(Clip *clip, s32 index);
igObjectRef refarray_get_owner(RefArray *refs);
void datapump_info_move_tree(igObject *list, igObject *object, s32 arg2);
void clip_set_content(Clip *clip, igObject *object);
void func_00333FB0(Clip *clip, igObjectRef *ref);
igObjectRef *func_00335130(igObjectRef *ref);
igObjectRef *func_00335140(igObjectRef *ref);
void scene_unlink(StageEntry *scene);
u32 scene_is_built(StageEntry *scene);
s32 scene_queue_build(StageEntry *scene);
void scene_build(StageEntry *scene);
igObjectRef func_003370F0(StageEntry *scene);
s32 scene_set_built(StageEntry *scene);
s32 scene_poll_build(StageEntry *scene);

EntryLight *light_delete(EntryLight *light, s32 flags);
void group_take_children(igNode *parent, igAttrSet *node);
void func_00214590(igNode *parent, igObject *object);
void __destroy_arr(void *array, void (*dtor)(void), u32 size, u32 count);
void func_00278E10(void);
void func_00278E90(void);
EntryLightSet *lightset_delete(EntryLightSet *set, s32 flags);
igResult func_00161CD0(void *list, igObject *object, s32 arg);
s32 lightset_remove_light(EntryLightSet *set, s32 index);
void *operator_new(u32 size);
void func_00161B00(void *list, igObject *object);
s32 lightset_set_light(EntryLightSet *set, s32 index, f32 *pos, f32 *color0, f32 *color1);
EntryLight *light_init(EntryLight *light, f32 *pos, f32 *color0, f32 *color1);
s32 anim_value_start(void *value, const void *target, s32 frames, s32 type, s32 mode);
void lightset_clear_anims(EntryLightSet *set);
StageEntry *stage_entry_delete(StageEntry *scene, s32 flags);
void pause__9AnimTrackFv(AnimTrack *track);
void resume__9AnimTrackFv(AnimTrack *track);
igAnimationState *anim_track_last_state(AnimTrack *track);
s32 anim_track_start(AnimTrack *track, s32 index, s64 time, s64 blend);
bool func_001FF3B0(igAnimationCombiner *combiner, igAnimation *animation, s32 combineMode, s32 transitionMode, s32 status, s32 *priorities, bool nextPriority, s64 blendDuration, f32 startRatio, f32 endRatio, s64 startTime);
igNodeList *entry_find_unlit_sets(StageEntry *scene, igRef<igNode> *ref);
igNodeList *ig_node_list_instantiate_from_pool(s32 arg0);
void node_tree_find_unlit_sets(igNode *node, igNodeList *list, u32 flags);
void scene_lighting_off(StageEntry *scene, igNodeList *list);
s32 attrlist_remove_type(igAttrSet *node, void *meta);
void attrlist_add_material_mode(igAttrSet *node, IG_GFX_MATERIAL_COMPONENT mode);
igLightStateAttr *stage_light_off_state(Light *light);
igNode *group_wrap_children(igNode *node, igObject *attr);
extern Light **g_light_set; /* its first word: the light set's lights[0] */
extern u8 D_00503280;
igObject *anim_track_create_anim(AnimTrack *track, s32 arg1, s32 arg2);
igAnimationCombiner *instantiateFromPool__19igAnimationCombinerFP12igMemoryPool(s32 arg0);
void func_001FDFB0(igAnimationCombiner *anim, s32 arg1);
void func_001FF4A0(igAnimationCombiner *anim, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
igResult func_0015B640(igMemoryRefMetaField *field, igObject *object, u32 count, igMemoryPool *pool);
extern igMemoryRefMetaField *D_00473B30;
extern igMemoryRefMetaField *D_00473B38;
void track_play_cues(Track *track);
s32 snd_channel_play_scaled(u16 sound, s32 arg1, s32 arg2, f32 arg3);
void track_set_alpha(Track *track, s8 alpha, s32 frames, u32 packed);
void anim_start(void *value, s32 arg1, void *base, void *target, s32 type, u16 count, u16 mode, f32 time);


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
extern "C" u8 battle_card_find(s32 n) {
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

/* battle_card_find's twin for a card code: the search body is compiled out;
 * the game keeps only the 32-pass loop over the u8 index and its compare,
 * then returns 0xFF (not found). */
extern "C" u8 func_0032E6C0(u8 code) {
    u8 i;

    for (i = 0; i < 32; i++) {
        /* compiled out: the code compare against the card (loop compare kept) */
    }
    return 0xFF;
}

/* Clears the array; the owner reference's destructor follows. */
RefArray::~RefArray() {
    refarray_clear(this);
}

#ifdef NON_MATCHING
void refarray_clear(RefArray *array) {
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

s32 refarray_set(RefArray *array, s32 index, igObjectRef *value) {
    s32 count;
    u32 size;

    if (array->count <= index && array->count < (count = index + 1)) {
        count = (count + 3) & ~3;
        size = count * sizeof(igObjectRef);
        if (array->count == 0) {
            if (array->data != NULL) {
                UnkRefArray_free(array->data);
            }
            array->data = (igObjectRef *)func_0014F490(size, 1);
        } else {
            array->data = (igObjectRef *)func_0014F4F0(array->data, size);
            memset(&array->data[array->count], 0, (count - array->count) * sizeof(igObjectRef));
        }
        array->count = count;
    }
    array->data[index] = *value;
    return 0;
}

#ifdef NON_MATCHING
/* NonMatching: the copy loop's value/offset colouring swapped; see docs/hard-functions.md */
/* Grows the array's storage to hold `count` references, rounded up to 4 (refarray_set,
 * refarray_copy). */
static inline void UnkRefArray_grow(RefArray *array, s32 count) {
    u32 size;
    s32 rounded;

    if (array->count < count) {
        rounded = (count + 3) & ~3;
        size = rounded * sizeof(igObjectRef);
        if (array->count == 0) {
            if (array->data != NULL) {
                UnkRefArray_free(array->data);
            }
            array->data = (igObjectRef *)func_0014F490(size, 1);
        } else {
            array->data = (igObjectRef *)func_0014F4F0(array->data, size);
            memset(&array->data[array->count], 0, (rounded - array->count) * sizeof(igObjectRef));
        }
        array->count = rounded;
    }
}

/* Copies `from`'s references into `array`, growing it to `from`'s length first. */
extern "C" void refarray_copy(RefArray *array, RefArray *from) {
    s32 i;

    if (array->count < from->count) {
        UnkRefArray_grow(array, from->count);
    }
    for (i = 0; i < from->count; i++) {
        array->data[i] = from->data[i];
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", refarray_copy);
#endif

/* (track, node): constructs the base Track for the object `node` refers to (the derived
 * constructors timed_track_init and anim_track_init call it first). The reference array base gets
 * a new igDataPumpInfo list at 0x08; then the vtable __vt__5Track, empty references, the node taken
 * into ref0C, two new igAttrLists at 0x30/0x34, speed 1.0, colour 0xFF 0xFF 0xFF 0x80, unk2C -1,
 * no cue lists, and the node's shaders collected into the buffers at 0x54 (shaderbuf_collect). */
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", track_init);

#ifdef NON_MATCHING
/* The base track's destructor: the compiler stores the base vtable, then reset(); the
 * members' and the reference array's destructors follow. */
Track::~Track() {
    reset();
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", __dt__5TrackFv);
#endif

/* The base track's reset (vtable slot 0x8 of __vt__5Track; the derived resets call it
 * first). Asm only. */
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", reset__5TrackFv);

/* Sets the track's time from a frame number: frames x 1,000,000,000 / 60 nanoseconds (slot
 * 0x10 of all three track vtables). */
void track_set_frame(Track *track, f32 frame) {
    track->ticks = (s64)frame * 1000000000 / 60;
}

/* 1 while `time` lies in the last frame before the track's time. */
s32 track_passing_frame(Track *track, f32 time) {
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
s32 track_check_end(Track *track) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", track_check_end);
#endif

/* Collects the colour and material attributes under node into the track's attribute lists for
 * track_apply_tint's tint, walking groups by recursion (an igActor through its pointers 0x2C, 0x0C,
 * 0x0C).
 * An igAttrSet's igColorAttrs and igMaterialAttrs go to list 0x30. An igSimpleShader's igShaderData
 * gives its materials to list 0x34 and its colour attributes to 0x30 or 0x34; a shader data without
 * them gets a new igMaterialAttr and two igColorAttrs in its lists (with an igBlendStateAttr; the
 * list order is set with func_0013AA20), added to 0x30 and 0x34 the same way. */
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", track_collect_tint_attrs);

/* Makes an object's attributes transparent (its caller is track_apply_tint): with an object at 0x14,
 * adds a blend function, a blend state, a depth-write state (when asked) and a cull face to the
 * attribute list at 0xC and calls shaderbuf_set_transparent. Which type owns 0xC and 0x14 is
 * open. Asm only. */
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", gfx_attrs_make_transparent);

/* Undoes gfx_attrs_make_transparent: removes the igBlendStateAttr entries from the attribute list
 * (attrlist_remove_type) and calls shaderbuf_restore_transparent. Asm only. */
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", gfx_attrs_undo_transparent);

/* Tints a track's model by its RGBA bytes at 0x40 (0xFF, 0xFF, 0xFF, 0x80 is no tint); returns 0.
 * With a tint and apply set, the first call collects the attributes (track_collect_tint_attrs on the first child
 * of the attribute set at 0x0C, or on each of the 11 objects at 0xD4 of stage entry 0x2C when its
 * 0xFA is negative) and saves their colours at 0x3C (0x38 of them). Each colour of list 0x30 is set
 * to the saved one times rgb / 255 and alpha / 128 (igColorAttr slot 0x78, materials slot 0x7C);
 * list 0x34's colour attributes are scaled by alpha / 128 alone, its materials by both, with
 * their 0x84 colour set to alpha / 128 in all four parts.
 * An alpha other than 0x80 also makes the attributes transparent (gfx_attrs_make_transparent).
 * Without a tint the transparency is undone (gfx_attrs_undo_transparent) and flag 0x10 set, so
 * track_apply_colors puts the saved colours back. */
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", track_apply_tint);

#ifdef NON_MATCHING
/* Pushes the track's colours to its attributes when flag 0x10 asks for it (and clears the
 * flag): each attribute of attrs30, then of attrs34, takes the next colour, a colour attribute
 * through setColor and a material through its colour at 0x7C; attrs34's materials also get
 * (1, 1, 1, 1) at 0x84. */
void track_apply_colors(Track *track) {
    if (track->unk38 != 0 && (track->flags & 0x10)) {
        s32 i;
        s32 j;
        s32 count = track->attrs30->getCount();
        for (i = 0; i < count; i++) {
            igAttr *attr = track->attrs30->get(i);
            if (attr->hasMeta(igColorAttr::_Meta)) {
                ((igColorAttr *)attr)->setColor(track->colors[i]);
            } else {
                ((igMaterialAttr *)attr)->setDiffuse(track->colors[i]);
            }
        }
        for (j = 0; j < track->attrs34->getCount(); j++) {
            igAttr *attr = track->attrs34->get(j);
            if (attr->hasMeta(igColorAttr::_Meta)) {
                ((igColorAttr *)attr)->setColor(track->colors[count + j]);
            } else {
                ((igMaterialAttr *)attr)->setDiffuse(track->colors[count + j]);
                igVec4f one(1.0f, 1.0f, 1.0f, 1.0f);
                ((igMaterialAttr *)attr)->setAmbient(one);
            }
        }
        track->flags &= ~0x10;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", track_apply_colors);
#endif

/* Sets the track's alpha (colour byte 3) now, or animates it over `frames` frames; the low
 * byte of `packed` is a count less one, the high bits a mode (0x1028 keeps animations
 * already running on the colour). */
#ifdef NON_MATCHING
void track_set_alpha(Track *track, s8 alpha, s32 frames, u32 packed) {
    u16 count = (packed & 0xFF) + 1;
    u16 mode = packed >> 8;

    if (!(mode & 0x1028)) {
        anim_stop_in_range((u32)&track->color.a, (u32)(&track->color.a + 1));
    }
    if (frames == 0) {
        track->color.a = alpha;
    } else {
        anim_start(&track->color.a, 0, &track->color.a, &alpha, 1, count, mode | 0x8000, frames);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", track_set_alpha);
#endif

/* Returns a new reference to the object at 0x10. */
igObjectRef func_00331110(Track *track) {
    return track->ref10;
}

/* Plays the sounds of the track's cue lists: cueSounds holds sound ids, cueFrames the frames they
 * start at (0xFFFF ends a list); cueSoundPos/cueFramePos are the positions, cueSoundCount/cueFrameCount the lengths (0: up to the 0xFFFF end). */
#ifdef NON_MATCHING
void track_play_cues(Track *track) {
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
    snd_channel_play_scaled(track->cueSounds[track->cueSoundPos], 0x40, 0, 120.0f);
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
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", track_play_cues);
#endif

/* Constructs a TimedTrack: the base Track (track_init), then the vtable __vt__10TimedTrack, a new
 * igTimeTransform and the length of the node tree's animations (node_tree_anim_duration). */
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", timed_track_init);

/* Sets the track's object reference at 0x10. */
void func_003314F0(Track *track, igObjectRef *ref) {
    track->ref10 = *ref;
}

/* The timed track's reset (slot 0x8 of __vt__10TimedTrack): the base reset, drop the target, and stop
 * the animations on the track itself. */
void reset__10TimedTrackFv(TimedTrack *track) {
    reset__5TrackFv(track);
    track->target = NULL;
    anim_stop_in_range((u32)track, (u32)track->unkB8);
}

/* The time in frames (60 a second) from the nanosecond count at 0x68. */
f32 getTime__10TimedTrackFv(TimedTrack *track) {
    return (f32)(track->ticks * 3 / 12500) / 4000.0f;
}

/* The timed track's setMode (slot 0x14): replaces flag bits 0, 1 and 5 with `mode`; returns
 * 0. */
s32 setMode__10TimedTrackFUi(Track *track, u32 mode) {
    track->flags = (track->flags & ~0x23) | mode;
    return 0;
}

/* The timed track's setSpeed (slot 0x18): stores the speed at 0x98; returns 0. */
f32 setSpeed__10TimedTrackFf(Track *track, f32 speed) {
    track->speed = speed;
    return 0.0f;
}

/* The timed track's seek (slot 0x20): sets its time to `frame` and its range to the target's
 * length, and unpauses it; returns 0. */
s32 timed_track_set_frame_range(TimedTrack *track, f32 frame) {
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

INCLUDE_ASM("asm/nonmatchings/game/game_32E630", timed_track_setup);

/* Pauses the track (flag 8; slot 0x28 of __vt__10TimedTrack). */
void track_pause(Track *track) {
    track->flags |= 8;
}

/* The timed track's resume (slot 0x2C): rebases the time on the clock D_00493380, hands it to
 * the target and clears the pause flag 8. */
void track_resume(TimedTrack *track) {
    track->timeBase = track->ticks - D_00493380;
    track->target->setTime(track->timeBase);
    track->flags &= ~8;
}

INCLUDE_ASM("asm/nonmatchings/game/game_32E630", timed_track_update);

/* Constructs an AnimTrack: the base Track (track_init), then the vtable __vt__9AnimTrack. */
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", anim_track_init);

/* The animation track's reset (slot 0x8 of __vt__9AnimTrack): the base reset, drop the holder, and
 * stop the animations on the track itself. */
void reset__9AnimTrackFv(AnimTrack *track) {
    reset__5TrackFv(track);
    track->holder = NULL;
    anim_stop_in_range((u32)track, (u32)&track->unkB0);
}

/* The animation track's time in frames from the nanosecond count at 0x68 (slot 0xC). */
f32 getTime__9AnimTrackFv(AnimTrack *track) {
    return (f32)(track->ticks * 3 / 12500) / 4000.0f;
}

#ifdef NON_MATCHING
/* The play mode an animation track's player nodes carry at 0x24. */
typedef struct UnkPlayState {
    /* 0x00 */ char pad00[0x24];
    /* 0x24 */ s32 mode;
} UnkPlayState;

typedef struct UnkPlayNode {
    /* 0x00 */ char pad00[0xC];
    /* 0x0C */ UnkPlayState *state;
} UnkPlayNode;

/* An object list (count at 0x08, items at 0x10) of player nodes. */
typedef struct UnkPlayNodeList {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ s32 count;
    /* 0x0C */ char pad0C[4];
    /* 0x10 */ UnkPlayNode **items;
} UnkPlayNodeList;

/* The animation track's current reference (data[unk28]): its player node list at 0x14. */
typedef struct UnkPlayTarget {
    /* 0x00 */ char pad00[0x14];
    /* 0x14 */ UnkPlayNodeList *nodes;
} UnkPlayTarget;

extern "C" s32 setMode__9AnimTrackFUi(AnimTrack *track, u32 mode);
/* The animation track's setMode (slot 0x14 of __vt__9AnimTrack): returns 1 without a current
 * reference; else replaces flag bits 0, 1 and 5 with `mode` and gives every player node of the
 * reference the play mode `mode & 3`; returns 0. */
s32 setMode__9AnimTrackFUi(AnimTrack *track, u32 mode) {
    UnkPlayTarget *target = (UnkPlayTarget *)track->data[track->unk28]._ptr;
    UnkPlayNodeList *nodes;
    UnkPlayState *state;
    s32 playMode;
    s32 i;

    if (target == NULL) {
        return 1;
    }
    switch (mode & 3) {
    case 0:
        playMode = 0;
        break;
    case 1:
        playMode = 1;
        break;
    case 2:
        playMode = 2;
        break;
    case 3:
        playMode = 3;
        break;
    default:
        return 1;
    }
    track->flags = (track->flags & ~0x23) | mode;
    nodes = target->nodes;
    for (i = 0; i < nodes->count; i++) {
        state = nodes->items[i]->state;
        if (state != NULL) {
            state->mode = playMode;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", setMode__9AnimTrackFUi);
#endif

/* The animation track's setSpeed (slot 0x18): stores the speed at 0x98 and returns it. */
f32 setSpeed__9AnimTrackFf(Track *track, f32 speed) {
    track->speed = speed;
    return speed;
}

/* Slot 0x1C of the animation track: calls func_001FECE0 on the holder's animation. */
void func_00331F30(AnimTrack *track) {
    func_001FECE0(track->holder->anim._ptr);
}

/* Builds the holder's animation combiner from `arg1`/`arg2`, reallocates the holder's two memory
 * fields (0x24, 0x28) for the hierarchy's bone and joint counts and pauses the track (virtual
 * 0x28); returns the new combiner. */
#ifdef NON_MATCHING
igObject *anim_track_create_anim(AnimTrack *track, s32 arg1, s32 arg2) {
    igRef<igAnimationCombiner> anim(instantiateFromPool__19igAnimationCombinerFP12igMemoryPool(0), igTakeReference());
    s32 boneCount;
    s32 jointCount;
    AnimHolder *holder;

    func_001FDFB0(anim._ptr, arg1);
    func_001FF4A0(anim._ptr, arg2, 0, 4, 1);
    holder = track->holder._ptr;
    holder->anim = anim;
    boneCount = holder->anim->_animHierarchy->getBoneCount();
    jointCount = holder->anim->_animHierarchy->getJointCount();
    if (holder->buf24 != NULL) {
        func_0014F610(holder->buf24);
        holder->buf24 = NULL;
    }
    if (holder->buf28 != NULL) {
        func_0014F610(holder->buf28);
        holder->buf28 = NULL;
    }
    func_0015B640(D_00473B30, holder, boneCount, g_default_mem_pool);
    func_0015B640(D_00473B38, holder, jointCount, g_default_mem_pool);
    track->pause();
    return anim._ptr;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", anim_track_create_anim);
#endif

#ifdef NON_MATCHING
/* Sets an animation state's time scale keeping its local time: the bias takes the clock
 * (in units of 2^18) scaled by the old scale less the clock scaled by the new one. */
inline void state_set_time_scale(igAnimationState *state, f32 scale) {
    f32 now = (u32)(D_00493380 >> 18);

    state->_timeBias += (s64)(now * state->_timeScale) << 18;
    state->_timeBias -= (s64)(now * scale) << 18;
    state->_timeScale = scale;
}

/* Starts animation `index` of the track's array on its combiner at `time` (blended over
 * `blend`): returns 1 without a combiner or an animation there. Makes it the current one, sets
 * the play mode 1, rebases the time on the clock, keeps the animation's length (0x80) and the
 * start and end in frames, unpauses the track, resets the last state's time scale to 1 (its
 * bias keeps the local time) and clears the sound cues; returns 0. */
s32 anim_track_start(AnimTrack *track, s32 index, s64 time, s64 blend) {
    igAnimation *anim;
    igAnimationState *state;
    s32 priority;


    if (track->holder._ptr == NULL) {
        return 1;
    }
    anim = (igAnimation *)track->data[index]._ptr;
    if (anim == NULL) {
        return 1;
    }
    track->unk28 = index;
    track->setMode(1);
    priority = anim->_priority;
    func_001FF3B0(track->holder->anim, anim, 1, 5, 2, &priority, false, blend, 0.0f, 1.0f, time);
    track->timeBase = D_00493380;
    track->unkA0 = 0;
    track->ticks = time;
    track->unk70 = time;
    track->unk80 = anim->_duration;
    track->unk90 = (f32)(time * 3 / 12500) / 4000.0f;
    track->endFrame = (f32)(anim->_duration * 3 / 12500) / 4000.0f;
    track->flags &= ~8;
    state = anim_track_last_state(track);
    state_set_time_scale(state, 1.0f);
    track->cueSounds = NULL;
    track->cueFrames = NULL;
    track->cueSoundCount = 0;
    track->cueFrameCount = 0;
    track->cueSoundPos = 0;
    track->cueFramePos = 0;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", anim_track_start);
#endif

/* Sets the track's range from start to end, given in frames (1/60 s), as nanoseconds. */
s32 anim_track_set_frame_range(Track *track, s32 arg, f32 start, f32 end) {
    track->setRange(arg, (s64)start * 1000000000 / 60, (s64)end * 1000000000 / 60);
    return 0;
}

#ifdef NON_MATCHING
/* Sets up the track: setFrameRange(arg, a, d), the mode, unk90 = b, and a time of at least 0 (in frames,
 * kept as nanoseconds at unk80 too); clears flag 8. */
s32 anim_track_setup(Track *track, s32 arg, u32 mode, f32 a, f32 b, f32 time, f32 d) {
    track->setFrameRange(arg, a, d);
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
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", anim_track_setup);
#endif

#ifdef NON_MATCHING
/* Pauses an animation track (vtable 0x28 of __vt__9AnimTrack): every state's status to 1. */
void pause__9AnimTrackFv(AnimTrack *track) {
    igAnimationStateList *list = track->holder->anim->_animationStateList;
    s32 i;
    for (i = list->_count - 1; i >= 0; i--) {
        igAnimationState *state = list->get(i);
        if (state != NULL) {
            state->_status = igAnimationState::kPaused;
        }
    }
    track->flags |= 8;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", pause__9AnimTrackFv);
#endif

/* Resumes an animation track (vtable 0x2C of __vt__9AnimTrack). */
void resume__9AnimTrackFv(AnimTrack *track) {
    anim_track_last_state(track)->_status = igAnimationState::kPlaying;
    track->flags &= ~8;
}

#ifdef NON_MATCHING
/* The last state of the track's animation that is set, or NULL. */
igAnimationState *anim_track_last_state(AnimTrack *track) {
    igAnimationStateList *list = track->holder->anim->_animationStateList;
    s32 i;
    for (i = list->_count - 1; i >= 0; i--) {
        igAnimationState *state = list->get(i);
        if (state != NULL) {
            return state;
        }
    }
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", anim_track_last_state);
#endif

/* The animation track's update (slot 0x30 of __vt__9AnimTrack, the place of timed_track_update in
 * __vt__10TimedTrack): steps the playing time and hands it to the animation. Without a set
 * animation state (anim_track_last_state's search, calling getTime per state) it does nothing.
 * - With flag 0x20 and a state after the first, it rebases that state's time (0x40) on the start
 *   frame (0x90) and does not advance this frame.
 * - Unless paused (flag 8), ticks (0x68, ns) moves by speed times the frame time D_004933A8,
 *   forward while the start frame is below endFrame, else backward; at the end (0x80, or back at
 *   the start) mode flags & 3 decide: 0 moves the start and end on by 0x9C frames (no further
 *   than the animation's length, state 0x30) and counts 0xA0 up; 1 pauses (slot 0x28) and holds
 *   ticks just short of endFrame, 0xA0 = 1; modes 2-3 do nothing here.
 * - Then timeBase = ticks less the clock D_00493380 goes to the state's 0x40, the object at 0x10
 *   gets the ticks (update__17igDataPumpManagerFl), and track_play_cues plays the sound cues. */
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", update__9AnimTrackFv);

/* The clip's constructor (the eight references start empty). */
Clip::Clip() {
    flags = 0;
    refs = NULL;
    unk4C = 0;
}

/* The clip's destructor: the wait counts down once, then the compiler adds the eight
 * references' destructors and the delete. */
Clip::~Clip() {
    clip_tick(this, 0);
}

/* Returns a new reference to the clip's object at 0x18 (actor_build_remap uses it). */
igObjectRef func_00332D20(Clip *clip) {
    return clip->ref18;
}

/* Starts a clip for an owner: stores the owner id at 0x24 and `flags | 1` at 0x20, with flag
 * 0x40 turned into 0x200 (handbook 3.12). Asm only. */
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", clip_start);

/* Counts the clip's wait down; at zero it is marked finished (0x800). */
inline s32 clip_tick(Clip *clip, s32 arg1) {
    if (clip->wait != 0) {
        clip->wait--;
    }
    if (clip->wait == 0) {
        clip->flags |= 0x800;
    }
    return 1;
}

/* Releases everything the clip holds unless it still waits or is locked (bit 31). */
s32 clip_release(Clip *clip, s32 arg1) {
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
s32 clip_update(Clip *clip) {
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
s32 clip_unlock(Clip *clip) {
    clip->flags &= 0x7FFFFFFF;
    if (clip->wait == 0) {
        return clip_tick(clip, 0);
    }
    return 1;
}

/* The object of the clip's reference array at `index`. */
igObject *clip_object(Clip *clip, s32 index) {
    return clip->refs->data[index]._ptr;
}

/* The camera paths' sort order (clip_set_content sorts with it): by the number after "Camera" in
 * the name of each path's last node, a name without the prefix as 0x7FFFFFFF; true when the
 * first path's number is the larger. The second prefix test reads the first path's name again,
 * as the game does. */
s32 camera_path_compare(igGraphPath **a, igGraphPath **b) {
    u32 len = strlen("Camera");
    igGraphPath *pathB = *b;
    igNode *node;
    const char *nameA;
    const char *nameB;
    s32 numA;
    s32 numB;

    node = func_00213E60(*a);
    nameA = node->_name._string ? node->_name._string : "";
    node = func_00213E60(pathB);
    nameB = node->_name._string ? node->_name._string : "";
    numA = strncmp(nameA, "Camera", len) ? 0x7FFFFFFF : atoi(nameA + len);
    numB = strncmp(nameA, "Camera", len) ? 0x7FFFFFFF : atoi(nameB + len);
    return numA > numB;
}

/* Sets a loaded clip's content (clip_poll_load and clip_read_infos call it with the file's first
 * igActorInfo, else igSceneInfo's scene graph).
 * - An igActorInfo (by getMeta): 0x08 takes the first actor of _actorList, 0x10 the
 *   _animationDatabase, 0x0C and 0x14 the first entries of _combinerList and _appearanceList,
 *   0x18 and 0x1C the database's first skeleton and skin; the actor gets the database at 0x30
 *   and loses its 0x0C. Any other object goes to 0x04 and 0x08 is cleared.
 * - Each animation of the database's _animationList goes into the clip's array at 0x48
 *   (refarray_set); 0x28 = 0, flag 2 set at 0x20.
 * - The igSceneInfo at 0x00 has its _cameras sorted by camera_path_compare (func_0013AC80). */
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", clip_set_content);

/* Loads a clip from data in memory: registers the data as a memory file named mdl%08x (keeping
 * igFile's abstract proxy at 0x50 and then setting memfile_get_meta), grows the reference array
 * to 4, and either queues a load request with the renderer (flag 0x200, set unless 0x4000) or
 * opens the file at once and reads its infos through clip_poll_load. Returns 1 when there is no
 * data, else 0 (the data and size come from file_load_take/file_load_size). */
extern "C" s32 clip_load_data(Clip *clip, void *data, s32 size) {
    igObjectRef unused; /* never set: the game still releases it on both returns */
    RefArray *refs;

    if (size == 0) {
        return 1;
    }
    sprintf(clip->name, "mdl%08x", clip);
    refs = clip->refs;
    if (refs->count < 4) {
        if (refs->count == 0) {
            if (refs->data != NULL) {
                UnkRefArray_free(refs->data);
            }
            refs->data = (igObjectRef *)func_0014F490(4 * sizeof(igObjectRef), 1);
        } else {
            refs->data = (igObjectRef *)func_0014F4F0(refs->data, 4 * sizeof(igObjectRef));
            memset(&refs->data[refs->count], 0, (4 - refs->count) * sizeof(igObjectRef));
        }
        refs->count = 4;
    }
    clip->proxy = _Meta__6igFile->_abstractProxy;
    func_00151B50(clip->name, data, size);
    _Meta__6igFile->_abstractProxy = memfile_get_meta;
    if (!(clip->flags & 0x4000)) {
        clip->flags |= 0x200;
    }
    clip->flags |= 4;
    if (clip->flags & 0x200) {
        clip->active = 2;
        clip->self = clip;
        g_stage->renderer->vfunc60(&clip->active, 1);
    } else {
        clip->file = func_001689F0(D_00470910, clip->name);
        clip_poll_load(clip);
    }
    return 0;
}

extern "C" {
s32 clip_set_content_take_pumps(Clip *clip, igObject *object, s32 arg2);
}

/* Makes object the content of a clip that stage_start_clip_list builds from an object list: with a
 * data pump info (arg2) it first moves the pumps aimed at object's tree from that info into the one
 * the clip's reference array owns (datapump_info_move_tree), then clears 0x00 and calls
 * clip_set_content. Returns 0. */
#ifdef NON_MATCHING
s32 clip_set_content_take_pumps(Clip *clip, igObject *object, s32 arg2) {
    if (arg2 != 0) {
        datapump_info_move_tree(refarray_get_owner(clip->refs)._ptr, object, arg2);
    }
    clip->ref00 = NULL;
    clip_set_content(clip, object);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", clip_set_content_take_pumps);
#endif

/* Reads an open clip file's infos on the loader thread (stage_loader_job_run's job type 3, for the
 * clips the renderer loads); the same steps as the second half of clip_poll_load.
 * - igDataPumpInfo pumps into the info kept at 0x08, igActorInfo word 0x1C to 0x30 of its list's
 *   first entry, igSceneInfo to 0x00 (func_001691F0 by the name at 0x38).
 * - The first igActorInfo (unless flag 0x40000000), else igSceneInfo's "_sceneGraph" with the
 *   igAnimationDatabase (func_00333FB0), goes to clip_set_content; the scene graph goes to 0x04
 *   and to node_tree_prepare_shaders_blends.
 * - Closes the name (func_00168E40, func_00151C80), puts igFile's proxy back from 0x50, frees the
 *   data when flag 0x10 is set and sets flag 0x100; the job status is D_0042B278. Returns 0. */
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", clip_read_infos);

void func_00333FB0(Clip *clip, igObjectRef *ref) {
    clip->ref10 = *ref;
}

/* Polls a clip's load (stage_update calls it every frame for all 320 clips; clip_load_data calls it
 * once a memory file is open): returns 1 when it finished the clip now, else 0.
 * - Nothing happens without flag 4 (file open). A clip the renderer loads (flag 0x200) waits for
 *   flag 8, then posts render request 3 (byte 0x30, the clip at 0x34, g_stage 0x7610 slot 0x60)
 *   and sets 0x80; once 0x100 is also set it clears 0x9C and returns 1.
 * - Otherwise it reads the file's infos by name (func_001691F0 on the name at 0x38): the pumps of
 *   every igDataPumpInfo are added to an igDataPumpInfo kept at refs 0x08 (made once), every
 *   igActorInfo's word 0x1C goes to word 0x30 of the first entry of its list at 0x18, and
 *   igSceneInfo goes to 0x00; the first igActorInfo (unless flag 0x40000000), else the
 *   "_sceneGraph" field of igSceneInfo with the igAnimationDatabase stored at 0x10, is handed to
 *   clip_set_content (which sorts the camera paths); the scene graph goes to 0x04 and to
 *   node_tree_prepare_shaders_blends, which prepares its shaders and blend attributes.
 * - Then func_00168E40 and func_00151C80 on the name, igFile's proxy put back from 0x50, the data
 *   at 0x54 freed when flag 0x10 is set, flags 0x14 cleared and 0x100 set; returns 1. */
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", clip_poll_load);

/* Walks a loaded clip's scene graph from node (clip_poll_load and clip_read_infos hand it the graph)
 * to prepare it for drawing; returns 0.
 * - An igSimpleShader (exact type) is set to use the render package (setUseRenderPackage(true),
 *   slot 0xA0), after its _shaderData is tested as an igShaderData (the result is not used).
 * - An igActor's skinned graph (_appearance->_skin->_skinnedGraph) is walked first.
 * - In an igAttrSet, each ssBlendFunctionAttr (exact type) with _haveVertexColor set gets the
 *   set's igMaterialAttr (attrlist_find_type_inherited) as its counted _linkMaterial, the old
 *   reference released: what node_link_blend_materials does.
 * - Then the children of any igGroup (an igActor too) are walked. */
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", node_tree_prepare_shaders_blends);

/* A light's constructor: its position and two colours, an igLightAttr and two
 * igLightStateAttrs. Asm only. */
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", light_init);

/* The deleting destructor: the body clears the object's animations and its first
 * reference, then the three references' inline destructors run. */
EntryLight *light_delete(EntryLight *light, s32 flags) {
    if (light != NULL) {
        anim_stop_in_range((u32)light, (u32)light->unk3C);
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

/* The light set's constructor (0x60 bytes; operator_new callers actor_fade_color, actor_fade_to
 * and entry_tint_init, destructor lightset_delete): constructs the eleven references and nodes
 * (__construct_array), then fills them with igLightSet and igLightStateSet objects and
 * group_take_children; returns the set. The roles of its second and third arguments are open.
 * Asm only. */
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", lightset_init);

/* Inline reference constructors. */
igObjectRef *func_00335130(igObjectRef *ref) {
    ref->_ptr = NULL;
    return ref;
}

igObjectRef *func_00335140(igObjectRef *ref) {
    ref->_ptr = NULL;
    return ref;
}

/* The light set's deleting destructor written out: each node is detached from its parent
 * (getParent(0)) with its reference and both are released, then the two lights are destroyed
 * and the two reference arrays' destructors run. */
EntryLightSet *lightset_delete(EntryLightSet *set, s32 flags) {
    if (set != NULL) {
        s32 i;
        for (i = 0; i < 11; i++) {
            if (set->nodes[i] != NULL) {
                igNode *parent = set->nodes[i]->getParent(0);
                group_take_children(parent, set->nodes[i]);
                func_00214590(parent, set->nodes[i]);
                func_00214590(parent, set->refs[i]);
                set->nodes[i] = NULL;
                set->refs[i] = NULL;
            }
        }
        for (i = 0; i < 2; i++) {
            if (set->lights[i] != NULL) {
                light_delete(set->lights[i], 1);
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
s32 lightset_set_light(EntryLightSet *set, s32 index, f32 *pos, f32 *color0, f32 *color1) {
    EntryLight *light = set->lights[index];
    s32 i;

    if (light == NULL) {
        light = (EntryLight *)operator_new(0x3C);
        if (light != NULL) {
            light = light_init(light, pos, color0, color1);
        }
        set->lights[index] = light;
        for (i = 0; i < 11; i++) {
            if (set->refs[i] != NULL) {
                igAttrSet *node = set->nodes[i];
                EntryLight *added = set->lights[index];

                func_00161B00(set->refs[i]->_lights, added->ref30);
                func_00161B00(node->_attributes, added->ref34);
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
                igAttrSet *node = set->nodes[i];
                EntryLight *added = set->lights[index];

                func_00161B00(set->refs[i]->_lights, added->ref30);
                func_00161B00(node->_attributes, added->ref34);
            }
        }
        if (set->lights[index] != NULL) {
            set->lights[index]->ref34->setEnabled(true);
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", lightset_set_light);
#endif

#ifdef NON_MATCHING
/* Removes the light at index: each object and node of the set drops it from its attribute
 * list (the light's state made on first use), then the light is destroyed. */
s32 lightset_remove_light(EntryLightSet *set, s32 index) {
    if (set->lights[index] != NULL) {
        s32 i;
        for (i = 0; i < 11; i++) {
            if (set->refs[i] != NULL) {
                EntryLight *light;
                func_00161CD0(set->refs[i]->_lights, set->lights[index]->ref30, 0);
                light = set->lights[index];
                if (!light->ref38._ptr) {
                    light->ref38.instantiate(NULL);
                    setLight(light->ref38._ptr, light->ref30._ptr);
                    light->ref38->setEnabled(true);
                }
                func_00161CD0(set->nodes[i]->_attributes, light->ref38, 0);
            }
        }
        light_delete(set->lights[index], 1);
        set->lights[index] = NULL;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", lightset_remove_light);
#endif

/* Clears the animations of the set's two lights (light_delete's first step). */
void lightset_clear_anims(EntryLightSet *set) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (set->lights[i] != NULL) {
            anim_stop_in_range((u32)set->lights[i], (u32)set->lights[i]->unk3C);
        }
    }
}

/* A stage entry's base constructor (0x188 bytes; every stage_entry_create* calls it). Asm
 * only. */
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", stage_entry_init);

/* The scene's deleting destructor: only the twelve references' inline destructors. */
StageEntry *stage_entry_delete(StageEntry *scene, s32 flags) {
    if (scene != NULL) {
        scene->refE8.~igRef();
        scene->refE4.~igRef();
        scene->refE0.~igRef();
        scene->refDC.~igRef();
        scene->refD0.~igRef();
        scene->refC8.~igRef();
        scene->refC4.~igRef();
        scene->root.~igRef();
        scene->refBC.~igRef();
        scene->refB8.~igRef();
        scene->model.~igRef();
        scene->unkB0.~igRef();
        if ((s16)flags > 0) {
            func_0014F780(scene);
        }
    }
    return scene;
}

/* Tears down an entry's scene on the loader thread (job type 1 of stage_loader_job_run): among other
 * things it calls the track's reset() and then the track destructor on the track at 0xCC. Asm
 * only. */
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", scene_teardown);

/* Takes the scene out of its list. */
void scene_unlink(StageEntry *scene) {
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

/* Gives every igBillboard (exact type) under node an igTransform child named "billscale" and adds
 * it once to the entry's node list at 0x114 (func_00161F10), the list whose transforms
 * stage_entry_update sets from pose words 0x20-0x2C; scene_build calls it. Returns 0.
 * - A billboard that already has such a child (exact igTransform, name compared with strcmp)
 *   adds that one.
 * - Otherwise a new igTransform (ig_transform_instantiate_from_pool) is named "billscale", takes
 *   the billboard's children (group_wrap_children) and is appended to the list.
 * - The children of any igGroup are walked the same way. */
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", entry_add_billboard_scales);

/* The scene's built flag (2). */
u32 scene_is_built(StageEntry *scene) {
    return scene->flags & 2;
}

/* Builds the scene now when flag 0x20 is set (scene_build, then the built flag), else marks
 * it queued (8) and posts its request at 0x134 to the stage renderer's loader (virtual 0x60);
 * returns 0. */
s32 scene_queue_build(StageEntry *scene) {
    if (!(scene->flags & 0x20)) {
        scene->flags |= 8;
        scene->active = 0;
        scene->self = scene;
        g_stage->renderer->vfunc60(&scene->active, 1);
        return 0;
    }
    scene_build(scene);
    scene_set_built(scene);
    return 0;
}

/* Builds an entry's scene on the loader thread (job type 0), including its track (an
 * AnimTrack for a clip with an actor, else an TimedTrack); 3440 bytes, asm only, so the
 * rest of its work is not listed yet. */
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", scene_build);

/* Returns a new reference to the scene's object at 0xA8. */
igObjectRef func_003370F0(StageEntry *scene) {
    return scene->refA8;
}

/* Sets the scene's built flag (2); returns 0. */
s32 scene_set_built(StageEntry *scene) {
    scene->flags |= 2;
    return 0;
}

/* Polls a queued scene build: 0 while it is queued (8) and not loaded (0x10); once loaded
 * both flags are cleared; returns 1 when nothing is pending. */
s32 scene_poll_build(StageEntry *scene) {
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

/* Sets a stage entry up for its tint; entry_apply_tint calls it once, while 0x110 is unset.
 * - Builds the light set at 0x10C when missing (lightset_init with 0xC4 and 0xD4), gives it light 0
 *   at (0, 0, -1) with both colours zero (lightset_set_light) and calls slot 0x78 of the object at
 *   0x34 of light 0 (0x58) with 0.
 * - Without the array at 0xD4: 0x110 takes entry_find_unlit_sets's list of unlit attribute sets under the object at 0xC0 (kept
 *   only if it is an igNode), and 0xC0 takes the reference that call leaves.
 * - With it: 0x110 is a new igNodeList and each of the array's eleven objects goes through
 *   entry_find_unlit_sets (the list it returns is released), its slot keeping the object only if it is
 *   an igAttrSet.
 * entry_apply_tint then animates light 0's colour to the tint. */
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", entry_tint_init);

/* One frame of a built stage entry and, in turn, the rest of its chain (next, 0x128); stage_update
 * calls it on chain heads and removes the entry when it returns -1.
 * - Unless flag 0x10000000: when the track (0xCC) plays once (mode 1) and its time plus
 *   g_frame_time passes its end, flag 0x20000 hides the entry (entry_show 0) and 0x40000 calls
 *   entry_set_flags(entry, 0x10000000, 1); the igTimeTransform nodes of its 11 slots get the track
 *   time less D_00493380; a changed pose (0x30 bits 0-1) rebuilds the matrix at 0x34
 *   (xform_build_matrix) and passes it to the igTransform nodes, then clears those bits.
 * - With flag 0x10000000: a part mask (0xFE) hides the entry, else flag 2 returns -1.
 * - The list at 0x114 gets a matrix of pose words 0x20-0x2C when they changed; then pose words
 *   0x00-0x30 are kept at 0x7C-0xAC and the flags at 0xEC for the next frame. Returns 0. */
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", stage_entry_update);

/* Walks the scene graph from node and appends to list every igAttrSet that holds a disabled
 * igLightingStateAttr (_enabled clear), clearing D_00503280 when it finds one (the flag's old value
 * is put back on return); entry_find_unlit_sets passes the scene's flags and hands the list to
 * scene_lighting_off. Returns node.
 * - An igAttrSet whose ssBlendFunctionAttr blends (SOURCE_ALPHA, ONE) or (ZERO,
 *   ONE_MINUS_SOURCE_COLOR) gets a new igLightingStateAttr, set disabled, in its attribute list,
 *   unless flags has bit 0x04000000 (the new attribute does not put the set on the list).
 * - An igCompiledGraph has igNode slot 0x74 called (drop what was derived from it).
 * - The children of any igGroup are walked with the same list and flags. */
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", node_tree_find_unlit_sets);

#ifdef NON_MATCHING
/* Turns lighting off on each node of a scene's render list: drops the node's lighting-state
 * attributes, sets mode 3 (attrlist_add_material_mode), and hangs a new light state set "lighting off" on the
 * node's first parent, holding the global light's state (stage_light_off_state on the first light of
 * g_light_set) and the scene's first light's state at 0x38, made on first use and pointed at
 * that light (the inline form of stage_light_off_state). */
void scene_lighting_off(StageEntry *scene, igNodeList *list) {
    s32 i;

    for (i = 0; i < list->_count; i++) {
        igAttrSet *node = (igAttrSet *)list->get(i);
        igLightStateSet *set;
        EntryLight *light;
        igLightStateAttr *global;

        attrlist_remove_type(node, igLightingStateAttr::_Meta);
        attrlist_add_material_mode(node, IG_GFX_MATERIAL_COMPONENT_AMBIENT_AND_DIFFUSE);
        set = igLightStateSet::instantiateFromPool(NULL);
        ig_named_object_set_name(set, "lighting off");
        global = stage_light_off_state(*g_light_set);
        func_00161B00(set->_lightEnables, global);
        light = scene->lights->lights[0];
        if (!light->ref38._ptr) {
            light->ref38.instantiate(NULL);
            setLight(light->ref38, light->ref30);
            light->ref38->setEnabled(true);
        }
        func_00161B00(set->_lightEnables, light->ref38);
        group_wrap_children(node->getParent(0), set);
        igRef<igLightStateSet>::release(set);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32E630", scene_lighting_off);
#endif

/* Lists the attribute sets with lighting disabled under the object in `ref` (node_tree_find_unlit_sets with
 * the scene's flags) and, when there are any, hangs them under the scene's "lighting off" light
 * state sets (scene_lighting_off); when the list's first node is the object itself, `ref` moves
 * on to the object's first parent (igNode's getParent, slot 0x58). Returns the list. */
igNodeList *entry_find_unlit_sets(StageEntry *scene, igRef<igNode> *ref) {
    igNode *parent;
    igNodeList *list = ig_node_list_instantiate_from_pool(0);

    D_00503280 = 1;
    node_tree_find_unlit_sets(ref->_ptr, list, scene->flags);
    if (list->_count != 0) {
        scene_lighting_off(scene, list);
        if (list->get(0) == ref->_ptr) {
            parent = ref->_ptr->getParent(0);
            if (parent != NULL) {
                igRef<igNode>::addRef(parent);
            }
            if (ref->_ptr != NULL) {
                igRef<igNode>::release(ref->_ptr);
            }
            ref->_ptr = parent;
        }
    }
    return list;
}
