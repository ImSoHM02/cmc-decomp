#ifndef GAME_TRACK_H
#define GAME_TRACK_H

#include "common.h"
#include "alchemy/igObject.h"
#include "alchemy/igAttrList.h"
#include "alchemy/igActor.h"
#include "alchemy/igSkeleton.h"
#include "alchemy/igSkin.h"
#include "game/color.h"

/* A clip's reference array and its track (game_32E630): the array of object references with
 * the owning list, the shader buffers a track carries, and the track itself. C++ only. */

class igMetaObject;


extern "C" void *operator_new(u32 size); /* hand */
extern "C" void ig_free(void *block);

/* A growable array of object references with the list that owns it (refarray_clear clears it,
 * refarray_set sets an element; its destructor clears it). */
typedef struct RefArray {
    /* 0x00 */ igObjectRef *data;
    /* 0x04 */ s32 count;
    /* 0x08 */ igRef<igActor> owner;
    RefArray();
    ~RefArray();
    static void operator delete(void *object) { ig_free(object); }
} RefArray;

/* A job for the stage's loader thread: the owner posts it to the stage renderer's slot 0x60
 * and stage_loader_job_run runs it there. `data` is the owner itself: 0 builds a StageEntry's
 * scene, 1 tears a StageLink's entry down, 2 opens a Clip's file by name, 3 reads the Clip's
 * infos and 4 releases the Clip's references at 0x04 and 0x08. A StageLink holds one at 0x0C,
 * a StageEntry at 0x134 and a Clip at 0x30. */
typedef struct StageJob {
    /* 0x00 */ u8 type;
    /* 0x01 */ char pad01[3];
    /* 0x04 */ void *data;
} StageJob;

/* A clip (0x58 bytes): eight object references, flags (1 in use, 0x800 finished, bit 31
 * locked), its owner, a wait count, a reference array at 0x48 and the stage's data at 0x54.
 * The stage builds its 320 with __construct_array (constructor __ct__4ClipFv, deleting
 * destructor __dt__4ClipFv); game_32E630 has the clip's code. */ /* hand */
class Clip {
public:
    /* 0x00 */ igObjectRef ref00;
    /* 0x04 */ igObjectRef ref04;
    /* 0x08 */ igObjectRef ref08;
    /* 0x0C */ igObjectRef ref0C;
    /* 0x10 */ igObjectRef ref10;
    /* 0x14 */ igObjectRef ref14;
    /* 0x18 */ igRef<igSkeleton> skeleton; /* the animation database's first igSkeleton (clip_set_content) */
    /* 0x1C */ igRef<igSkin> ref1C; /* the animation database's first skin (clip_set_content) */
    /* 0x20 */ u32 flags;
    /* 0x24 */ u32 owner;
    /* 0x28 */ u16 wait;
    /* 0x2A */ char pad2A[2];
    /* 0x2C */ void *file; /* the opened memory file (clip_load_data) */
    /* 0x30 */ StageJob job; /* its loader job: 2 opens the file (clip_load_data), 3 reads the infos (clip_poll_load) */
    /* 0x38 */ char name[0x10]; /* "mdl%08x" of the clip address */
    /* 0x48 */ RefArray *refs;
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ igMetaObject *(*proxy)(); /* igFile's abstract proxy before the memory file */
    /* 0x54 */ void *data;
    Clip();
    ~Clip();
    static void operator delete(void *object) { ig_free(object); }
};

/* Returns a new reference to the clip's skeleton (game_32E630; actor_build_remap uses it). */
extern "C" igRef<igSkeleton> clip_get_skeleton(Clip *clip);

/* Whether the clip is ready to show: its content is set (flag 2, which clip_set_content sets
 * last) and flag 0x20 is clear (clip_update gives 0 for such a clip). game_2AB7A0 has six
 * copies of the test. */
static inline bool clip_is_ready(Clip *clip) {
    u32 flags = clip->flags;
    return (flags & 2) && !(flags & 0x20);
}

/* The shader buffers at a track's 0x54 (game_337FF0's shaderbuf_collect fills them,
 * shaderbuf_free frees them; game_317E20's scene_shader_collect walks them). */
typedef struct ShaderBuffers {
    /* 0x00 */ void *data0;
    /* 0x04 */ void *data4;
    /* 0x08 */ s32 count;
    /* 0x0C */ s32 unkC;
} ShaderBuffers;

/* A track: the reference array as its base, then the class's own members; the vtable
 * pointer sits at 0xA4 (base vtable __vt__5Track, derived __vt__10TimedTrack and __vt__9AnimTrack; the
 * base table has reset and setFrame at 0x8/0x10, 0x1C shared, the other slots 0). Its
 * destructor is not virtual: scene_teardown calls reset() and then the destructor directly. */
class Track : public RefArray {
public:
    /* 0x0C */ igObjectRef ref0C;
    /* 0x10 */ igObjectRef ref10;
    /* 0x14 */ igObjectRef ref14;
    /* 0x18 */ igObjectRef ref18; /* the animation database's first igSkeleton (clip_set_content) */
    /* 0x1C */ igObjectRef ref1C;
    /* 0x20 */ igObjectRef ref20;
    /* 0x24 */ u32 flags;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ igRef<igAttrList> attrs30; /* colour and material attributes (track_apply_colors) */
    /* 0x34 */ igRef<igAttrList> attrs34; /* more of them; their materials also get an emission of 1 */
    /* 0x38 */ s32 unk38;
    /* 0x3C */ igVec4f *colors; /* one colour per attribute of attrs30, then attrs34 */
    /* 0x40 */ ColorRGBA color;
    /* 0x44 */ u16 *cueSounds; /* sound ids, 0xFFFF ends the list */
    /* 0x48 */ u16 *cueFrames; /* the frames the sounds start at */
    /* 0x4C */ u16 cueSoundCount;
    /* 0x4E */ u16 cueFrameCount;
    /* 0x50 */ u16 cueSoundPos;
    /* 0x52 */ u16 cueFramePos; /* 0xFFFF: the list has ended */
    /* 0x54 */ ShaderBuffers buffers;
    /* 0x64 */ char pad64[4];
    /* 0x68 */ s64 ticks;
    /* 0x70 */ s64 unk70;
    /* 0x78 */ s64 timeBase; /* time less the clock D_00493380 */
    /* 0x80 */ s64 unk80;
    /* 0x88 */ s64 unk88;
    /* 0x90 */ f32 unk90;
    /* 0x94 */ f32 endFrame; /* the end in frames (-1 for none) */
    /* 0x98 */ f32 speed;
    /* 0x9C */ f32 unk9C; /* script_op_4157B0_39 stores a script value here */
    /* 0xA0 */ s32 unkA0;
    /* 0xA4 vtable */
    Track();
    ~Track();
    virtual void reset();
    virtual f32 getTime();
    virtual void setFrame(f32 frame);
    virtual s32 setMode(u32 mode);
    virtual f32 setSpeed(f32 speed);
    virtual void unk1C();
    virtual s32 setFrameRange(s32 arg, f32 a, f32 b); /* the range from frame a to frame b (anim_track_set_frame_range,
                                                 timed_track_set_frame_range: from a to the target's length) */
    virtual s32 setup(s32 arg, u32 mode, f32 a, f32 b, f32 time, f32 d); /* set-up: setFrameRange(arg, a, d), setMode(mode),
                                                 0x90 = b and the end time (anim_track_setup, timed_track_setup) */
    virtual void pause();
    virtual void resume();
    virtual void update();
    virtual void setRange(s32 arg, s64 start, s64 end);
};

#endif
