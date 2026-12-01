#ifndef GAME_CAMERA_H
#define GAME_CAMERA_H

#include "common.h"

/* The animation one camera node plays: an entry of the static array g_cam_anims (6 entries of
 * 0x118 bytes, one per camera node; the row is g_camera_nodes's current node, handbook 3.6).
 * `clips` packs a stage clip number (low word) and a frame set (high word); -1 is free. Used by
 * game_2BFB00 (the script opcodes), game_3654B0 (playback and clip loading) and game_36DCC0
 * (the animated camera views; the static initialiser builds the entries through cam_anim_init). */
typedef struct CamAnim {
    /* 0x000 */ u32 flags;
    /* 0x004 */ s32 index; /* the clip playing */
    /* 0x008 */ s64 clips[16];
    /* 0x088 */ s64 length;
    /* 0x090 */ s64 pos; /* playback position, ns */
    /* 0x098 */ s64 start;
    /* 0x0A0 */ s64 end;
    /* 0x0A8 */ s64 speed;
    /* 0x0B0 */ f32 unkB0[3]; /* set from three script operands (script_op_camera_anim_set_offset) */
    /* 0x0BC */ f32 unkBC;
    /* 0x0C0 */ f32 unkC0[3]; /* set from three script operands in thousandths (script_op_camera_anim_set_angles) */
    /* 0x0CC */ f32 unkCC;
    /* 0x0D0 */ s32 loadState; /* cam_anim_load_clips's step */
    /* 0x0D4 */ s32 loadCount; /* clips started so far */
    /* 0x0D8 */ s32 loadClips[16]; /* stage clip numbers being loaded, -1 unused */
} CamAnim;

#ifdef __cplusplus
extern "C" {
#endif

extern CamAnim g_cam_anims[6];
s32 cam_anim_set_clip(s32 index, s32 clipIndex, s32 set, s32);
s32 cam_anim_is_done(void);
void cam_anim_set_end(f32 value);
void cam_anim_set_flags(u32 value, s32 mode);
void cam_set_focus_actors(u8 code);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CAMERA_H */
