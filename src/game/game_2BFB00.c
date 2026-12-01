#include "common.h"
#include "game/script.h"
#include "game/actor.h"
#include "game/battle.h"
#include "game/color.h"
#include "game/worldpos.h"
#include "game/camera.h"
#include "game/board.h"
#include "game/stage.h"
#include "alchemy/igMemoryPool.h"

/* Event-script opcode handlers for the camera: the second half of the jtbl_00415300 table
 * (entries 20-54: restoring, moving, turning and zooming g_camera, its look-at target and
 * distance, the camera animations of g_cam_anims, the board's camera mode), the camera node
 * table jtbl_004153F0 (resetting, switching and shaping the nodes of g_camera_nodes) and the
 * light table jtbl_00415410 (stage lights and the clear colour), with their small helpers
 * (docs/game-engine.md, "Event scripts" and "Camera states"). Compiled as C++, so the
 * func_XXXXXXXX names are declared extern "C" below. */





/* A camera preset (cam_anim_find_camera, handbook 3.6): an angle in degrees and the two projection values for 0x154 and 0x158. */
typedef struct CamPreset {
    /* 0x00 */ char pad00[0x2C];
    /* 0x2C */ f32 angle;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ f32 unk34;
} CamPreset;

extern "C" {

extern void **g_light_set;

extern s32 (*jtbl_004153F0[])(void);
extern s32 (*jtbl_00415410[])(void);

void cam_stop_anims(CamNode *cam);
CamNode *camera_nodes_get(CamNodes *slots, s32 index);
void camera_nodes_select(CamNodes *slots, s32 index);
void cam_move_target(CamNode *cam, igVec4f *pos, u16 time, u16 mode);
f32 cam_set_distance(CamNode *cam, f32 value, u16 time, u16 mode);
f32 cam_add_distance(CamNode *cam, u16 time, u16 mode, f32 value);
void camera_node_enable(CamNode *cam, s32 on);
u32 camera_node_set_flags(CamNode *cam, u32 bits, s32 mask);
void camera_node_set_fov(CamNode *cam, u16 time, u16 mode, f32 angle);
void camera_node_set_near(CamNode *cam, f32 value);
void camera_node_set_far(CamNode *cam, f32 value);
void camera_node_move_offset(CamNode *cam, f32 *xy, u16 time, u16 mode);
void camera_node_copy_slot(CamNode *cam, s32 value);
void camera_node_set_color(CamNode *cam, u8 *color, s32 time, s32 flags);
void camera_node_set_border_color(CamNode *cam, u8 *color, s32 frames, s32 mode);
void camera_node_set_border_width(CamNode *cam, s32 value, s32 frames, s32 mode);
void cam_anim_set_flags(u32 value, s32 mode);
void func_0036D0E0(s32 value);
void camera_set_state(u8 mode, s32 index);
s32 stage_lights_remove(void **set, s32 index);
/* The colour as the word scene_set_clear_color takes (game_2CB350's ColorWord). */
typedef union ColorWord {
    ColorRGBA color;
    u32 word;
} ColorWord;
void scene_set_clear_color(void **set, u32 color);
void stage_light_set_color_rgb(void *obj, u8 *color, s32 time, s32 packed);
void camera_node_set_points(CamNode *cam, f32 *points, s32 count, u16 time, u16 mode);
igVec4f *xform_get_angles(void *pose);
/* u16 `time` and `mode` here: the original's declarations disagreed (game_2AFC10 defines them with s32). */
void xform_turn_to_angles(void *pose, igVec4f *rot, u16 time, u16 mode);
void cam_move_target_vec4(CamNode *cam, igVec4f *pos, u16 time, u16 mode);
void cam_anim_set_end(f32 value);
CamPreset *cam_anim_find_camera(s32 slot);
void *operator_new(u32 size);
void cam_state_copy(CamPose *dst, CamPose *src);
igVec4f *vec4_copy(igVec4f *dst, igVec4f *src);
CamPose *pose_copy(CamPose *dst, CamPose *src);
s32 board_cell_index_at(Board *board, Vec4 pos);
s8 board_cell_height_at(Board *board, Vec4 pos);
void cam_set_focus_actors(u8 code);
s32 script_op_camera_restore(void); s32 script_op_camera_anim_flags(void); s32 script_op_camera_anim_wait(void); s32 script_op_camera_turn_corner(void);
s32 script_op_nop_415300_24(void); s32 script_op_nop_415300_25(void); s32 script_op_nop_415300_26(void); s32 script_op_nop_415300_27(void);
s32 script_op_camera_move_to_state(void); s32 script_op_camera_set_on_node(void); s32 script_op_camera_select_node(void); s32 script_op_415300_31(void);
s32 script_op_nop_415300_32(void); s32 script_op_nop_415300_33(void); s32 script_op_camera_move_target(void); s32 script_op_camera_turn(void);
s32 script_op_camera_set_distance(void); s32 script_op_camera_set_fov(void); s32 script_op_camera_stop(void); s32 script_op_camera_shake(void);
s32 script_op_415300_40(void); s32 script_op_415300_41(void); s32 script_op_camera_anim_time(void); s32 script_op_camera_anim_speed(void);
s32 script_op_camera_set_near_far(void); s32 script_op_camera_shift_target(void); s32 script_op_camera_mode_store(void); s32 script_op_camera_mode_apply(void);
s32 script_op_camera_store_var(void); s32 script_op_camera_target_actor(void); s32 script_op_camera_turn_relative_to_actor(void); s32 script_op_camera_apply_preset(void);
s32 script_op_camera_turn_side(void); s32 script_op_camera_add_distance(void); s32 script_op_camera_target_actor_cell(void);
s32 script_op_camera_node(void); s32 script_op_camera_reset_nodes(void); s32 script_op_camera_enable(void); s32 script_op_camera_set_points(void);
s32 script_op_camera_set_flags(void); s32 script_op_camera_set_color(void); s32 script_op_camera_set_border(void); s32 script_op_camera_move_offset(void);
s32 script_op_camera_points_split(void); s32 script_op_light(void); s32 script_op_stall_415410_0(void); s32 script_op_nop_415410_1(void);
s32 script_op_nop_415410_2(void); s32 script_op_nop_415410_3(void); s32 script_op_nop_415410_4(void); s32 script_op_nop_415410_5(void);
s32 script_op_light_remove(void); s32 script_op_set_clear_color(void); s32 script_op_light_set_color(void); s32 script_op_nop_415410_9(void);
s32 script_op_nop_415410_10(void); s32 script_op_nop_415410_11(void);
}

/* Script opcode: puts g_camera back to its saved copy at 0x234, at once (mask 0xFF, time 0) or
 * by mask bits 1-4 the rotation, look-at target and distance over a time; returns 1. */
s32 script_op_camera_restore(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u16 time = op[1] | (op[2] << 8);
    u16 mode = op[3] | (op[4] << 8);
    u32 parts = op[0];

    if (parts == 0xFF && !time) {
        cam_state_copy(&g_camera->cur, &g_camera->saved);
    } else {
        if (parts & 1) {
            xform_turn_to_angles(g_camera, xform_get_angles(&g_camera->saved), time, mode);
        }
        if (parts & 2) {
            CamPose *saved = &g_camera->saved;
            cam_move_target_vec4(g_camera, &saved->target, time, mode);
        }
        if (parts & 4) {
            cam_set_distance(g_camera, g_camera->saved.distance, time, mode);
        }
    }
    g_script_data.pos += 5;
    return 1;
}

/* Copies a camera pose: the transform (pose_copy), the look-at target and the distance. */
void cam_state_copy(CamPose *dst, CamPose *src) {
    pose_copy(dst, src);
    vec4_copy(&dst->target, &src->target);
    dst->distance = src->distance;
}

/* Copies four floats from src to dst; returns dst. */
igVec4f *vec4_copy(igVec4f *dst, igVec4f *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = src->w;
    return dst;
}

/* Copies a pose's 12 floats, its flags and its matrix (func_001D9F90); returns dst. */
CamPose *pose_copy(CamPose *dst, CamPose *src) {
    dst->pose.t.pos.x = src->pose.t.pos.x;
    dst->pose.t.pos.y = src->pose.t.pos.y;
    dst->pose.t.pos.z = src->pose.t.pos.z;
    dst->pose.t.pos.w = src->pose.t.pos.w;
    dst->pose.t.rot.x = src->pose.t.rot.x;
    dst->pose.t.rot.y = src->pose.t.rot.y;
    dst->pose.t.rot.z = src->pose.t.rot.z;
    dst->pose.t.rot.w = src->pose.t.rot.w;
    dst->pose.t.scale.x = src->pose.t.scale.x;
    dst->pose.t.scale.y = src->pose.t.scale.y;
    dst->pose.t.scale.z = src->pose.t.scale.z;
    dst->pose.t.scale.w = src->pose.t.scale.w;
    dst->pose.t.flags = src->pose.t.flags;
    func_001D9F90(&dst->pose.m, &src->pose.m);
    return dst;
}

/* Script opcode: sets (op[4] < 0), adds (> 0) or clears (0) the flags op[0..3] of the current
 * node's g_cam_anims entry (cam_anim_set_flags); returns 1. */
s32 script_op_camera_anim_flags(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    cam_anim_set_flags(op[0] | op[1] << 8 | op[2] << 16 | op[3] << 24, (s8)op[4]);
    g_script_data.pos += 5;
    return 1;
}

/* Script opcode: waits (returns 0x80) until the current node's camera animation has reached clip
 * op[0]; the node current on the first step is selected again on later steps. Returns 1 when done. */
s32 script_op_camera_anim_wait(void) {
    s32 count = g_script_data.code[g_script_data.pos];
    if ((s32)g_script_data.step <= 0) {
        g_script_data.regs[0].w = g_camera_nodes->current;
        g_script_data.step++;
    } else {
        s32 index = g_script_data.regs[0].w;
        camera_nodes_select(g_camera_nodes, index);
    }
    if (g_cam_anims[g_camera_nodes->current].index < count) {
        return 0x80;
    }
    g_script_data.pos += 1;
    return 1;
}

/* Script opcode over several steps: turns g_camera to one of four diagonal y angles by op[0]
 * (0x10, 0x20, 0x40, other) over 60 frames in camera mode 5, then sets mode 11 (0 skips the turn). */
#ifdef NON_MATCHING
s32 script_op_camera_turn_corner(void) {
    u8 corner;
    igVec4f rot;

    if (g_script_data.step == 1) {
        g_camera->mode = 11;
        g_script_data.pos += 1;
        return 0x81;
    }
    corner = g_script_data.code[g_script_data.pos];
    if (g_script_data.step != 0) {
        return 0x80;
    }
    if (corner == 0) {
        g_script_data.pos += 1;
        g_camera->mode = 11;
        return 0x81;
    }
    rot.x = xform_get_angles(g_camera)->x;
    rot.y = xform_get_angles(g_camera)->y;
    rot.z = xform_get_angles(g_camera)->z;
    if (corner == 0x10) {
        rot.y = -2.356194f;
    } else if (corner == 0x20) {
        rot.y = -3.92699f;
    } else if (corner == 0x40) {
        rot.y = -5.497786f;
    } else {
        rot.y = -0.785398f;
    }
    g_camera->mode = 5;
    rot.w = 1.0f;
    xform_turn_to_angles(g_camera, &rot, 60, 4);
    g_script_data.step++;
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BFB00", script_op_camera_turn_corner);
#endif

/* Script opcode: does nothing; returns 1. */
s32 script_op_nop_415300_24(void) {
    return 1;
}

/* Script opcode: does nothing; returns 1. */
s32 script_op_nop_415300_25(void) {
    return 1;
}

/* Script opcode: does nothing; returns 1. */
s32 script_op_nop_415300_26(void) {
    return 1;
}

/* Script opcode: does nothing; returns 1. */
s32 script_op_nop_415300_27(void) {
    return 1;
}

/* Script opcode: reads camera state op[0]'s view (cam_anim_get_view) and moves the fields of
 * g_camera picked by the 16-bit mask there over a time (docs/game-engine.md); returns 1. */
#ifdef NON_MATCHING
extern "C" {
/* u16 `time` and `mode` here: the original's declarations disagreed (game_2AFC10 defines them with s32). */
void *xform_move_to(CamNode *cam, igVec4f *pos, u16 time, u16 mode);
igVec4f *xform_get_quat(CamNode *cam);
void xform_turn_to_quat(CamNode *cam, igVec4f *scale, u16 time, u16 mode);
void xform_turn_to_angles_wrapped(CamNode *cam, igVec4f *rot, u16 time, u16 mode);
s32 cam_anim_start(u8 index);
s32 camera_state_anim(CamNode *cam);
void cam_anim_get_view(u8 index, igVec4f *target, igVec4f *pos, igVec4f *rot);
double sqrt(double x);
}

s32 script_op_camera_move_to_state(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    igVec4f pos0;
    igVec4f diff;
    igVec4f rot0;
    igVec4f rot;
    igVec4f scale0;
    igVec4f scale;
    igVec4f target0;
    igVec4f target;
    f32 distance0;
    f32 dist;
    f32 angle;
    f32 d;
    f32 turn;
    u16 flags;
    igVec4f *r;
    u8 cam;
    s32 index = op[0];
    u8 code = op[1];
    u16 mask = (op[3] << 8) | op[2];
    s32 kind = op[4];
    u16 time = op[5] | (op[6] << 8);
    u16 mode = op[7] | (op[8] << 8);

    switch (kind) {
    case 5:
        flags = mask & 0x1FB8;
        r = xform_get_angles(g_camera);
        rot0.x = r->x;
        rot0.y = r->y;
        rot0.z = r->z;
        rot0.w = r->w;
        target0.x = g_camera->cur.target.x;
        target0.y = g_camera->cur.target.y;
        target0.z = g_camera->cur.target.z;
        target0.w = g_camera->cur.target.w;
        distance0 = g_camera->cur.distance;
        break;
    case 3:
        flags = mask & 0x47;
        pos0.x = g_camera->cur.pose.t.pos.x;
        pos0.y = g_camera->cur.pose.t.pos.y;
        pos0.z = g_camera->cur.pose.t.pos.z;
        pos0.w = g_camera->cur.pose.t.pos.w;
        r = xform_get_quat(g_camera);
        scale0.x = r->x;
        scale0.y = r->y;
        scale0.z = r->z;
        scale0.w = r->w;
        break;
    default:
        flags = 0;
        break;
    }
    cam_set_focus_actors(code);
    cam = index;
    cam_anim_start(cam);
    cam_anim_set_flags(0x10004, 1);
    camera_state_anim(g_camera);
    cam_anim_set_flags(0x10004, 0);
    cam_anim_get_view(cam, &target, &diff, &rot);
    diff.set(target.x - diff.x, target.y - diff.y, target.z - diff.z, target.w - diff.w);
    dist = sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
    switch (kind) {
    case 5:
        xform_turn_to_angles(g_camera, &rot0, 0, 0);
        cam_move_target_vec4(g_camera, &target0, 0, 0);
        cam_set_distance(g_camera, distance0, 0, 0);
        break;
    case 3:
        xform_move_to(g_camera, &pos0, 0, 0);
        xform_turn_to_quat(g_camera, &scale0, 0, 0);
        break;
    }
    if (flags & 7) {
        diff.x = pos0.x;
        diff.y = pos0.y;
        diff.z = pos0.z;
        diff.w = pos0.w;
        if (!(flags & 1)) {
            diff.x = g_camera->cur.pose.t.pos.x;
        }
        if (!(flags & 2)) {
            diff.y = g_camera->cur.pose.t.pos.y;
        }
        if (!(flags & 4)) {
            diff.z = g_camera->cur.pose.t.pos.z;
        }
        xform_move_to(g_camera, &diff, time, mode);
    }
    if (flags & 0x38) {
        angle = rot.y;
        if (!(flags & 8)) {
            rot.x = xform_get_angles(g_camera)->x;
        }
        if (!(flags & 0x10)) {
            rot.y = xform_get_angles(g_camera)->y;
        }
        if (!(flags & 0x20)) {
            rot.z = xform_get_angles(g_camera)->z;
        }
        if (flags & 0x800) {
            d = rot.y - rot0.y;
            if (d > 3.141592f) {
                d -= 6.283184f;
            } else if (d < -3.141592f) {
                d += 6.283184f;
            }
            if (d >= 0.0f) {
                d += 12.566368f;
            } else {
                d -= 12.566368f;
            }
            rot.y = rot0.y + d;
        }
        if (flags & 0x1000) {
            turn = angle - rot0.y;
            if (turn > 3.141592f) {
                turn -= 6.283184f;
            } else if (turn < -3.141592f) {
                turn += 6.283184f;
            }
            if (turn >= -0.17453289f && turn <= 0.17453289f) {
                if (turn >= 0.0f) {
                    turn += 0.5235987f;
                } else {
                    turn -= 0.5235987f;
                }
            }
            rot.y = rot0.y + turn;
            xform_turn_to_angles_wrapped(g_camera, &rot, time, mode);
        } else {
            xform_turn_to_angles(g_camera, &rot, time, mode);
        }
    }
    if (flags & 0x40) {
        r = xform_get_quat(g_camera);
        scale.x = r->x;
        scale.y = r->y;
        scale.z = r->z;
        scale.w = r->w;
        xform_turn_to_quat(g_camera, &scale, time, mode);
    }
    if (flags & 0x380) {
        if (!(flags & 0x80)) {
            target.x = g_camera->cur.target.x;
        }
        if (!(flags & 0x100)) {
            target.y = g_camera->cur.target.y;
        }
        if (!(flags & 0x200)) {
            target.z = g_camera->cur.target.z;
        }
        cam_move_target_vec4(g_camera, &target, time, mode);
    }
    if (flags & 0x400) {
        cam_set_distance(g_camera, dist, time, mode);
    }
    if (flags) {
        camera_set_state(kind, 0);
    }
    g_script_data.pos += 9;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BFB00", script_op_camera_move_to_state);
#endif

/* Script opcode: calls camera_node_copy_slot(g_camera, op[1]) with camera node op[0] selected, then
 * selects the previous node again; returns 1. */
s32 script_op_camera_set_on_node(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 value;
    s32 current = g_camera_nodes->current;
    value = op[1];
    camera_nodes_select(g_camera_nodes, op[0]);
    camera_node_copy_slot(g_camera, value);
    camera_nodes_select(g_camera_nodes, current);
    g_script_data.pos += 2;
    return 1;
}

/* Script opcode: selects camera node op[0] (camera_nodes_select); returns 1. */
s32 script_op_camera_select_node(void) {
    camera_nodes_select(g_camera_nodes, g_script_data.code[g_script_data.pos]);
    g_script_data.pos += 1;
    return 1;
}

/* Script opcode: calls func_0036D0E0(op[1]) with camera node op[0] selected, then selects the
 * previous node again. func_0036D0E0 is empty in this build, so only the selection happens. */
s32 script_op_415300_31(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 value;
    s32 current = g_camera_nodes->current;
    value = op[1];
    camera_nodes_select(g_camera_nodes, op[0]);
    func_0036D0E0(value);
    camera_nodes_select(g_camera_nodes, current);
    g_script_data.pos += 2;
    return 1;
}

/* Script opcode: does nothing; returns 1. */
s32 script_op_nop_415300_32(void) {
    return 1;
}

/* Script opcode: does nothing; returns 1. */
s32 script_op_nop_415300_33(void) {
    return 1;
}

/* Script opcode: moves g_camera's look-at target to the point of three s16 operands over a
 * time (cam_move_target); returns 1. */
s32 script_op_camera_move_target(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    igVec4f pos;
    u16 time = (op[7] << 8) | op[6];
    u16 mode = (op[9] << 8) | op[8];
    pos.x = (s16)((op[1] << 8) | op[0]);
    pos.y = (s16)((op[3] << 8) | op[2]);
    pos.z = (s16)((op[5] << 8) | op[4]);
    cam_move_target(g_camera, &pos, time, mode);
    g_script_data.pos += 10;
    return 1;
}

/* Script opcode (unverified: no matching body yet): turns g_camera to angles given in thousandths of a radian. With
 * bit 7 of op[0] bits 4-6 keep the current x, y or z; with any of bits 0-3 the angles are added to
 * the current ones, else each is wrapped to the short way round (xform_turn_to_angles_wrapped). */
INCLUDE_ASM("asm/nonmatchings/game/game_2BFB00", script_op_camera_turn);

/* Script opcode: animates g_camera's distance (0x84) to the s16 op[0..1] over a time; returns 1. */
s32 script_op_camera_set_distance(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    cam_set_distance(g_camera, (s16)((op[1] << 8) | op[0]), (op[3] << 8) | op[2], (op[5] << 8) | op[4]);
    g_script_data.pos += 6;
    return 1;
}

/* Script opcode: animates the camera angle at 0x150 to op[0..1] degrees over a time
 * (camera_node_set_fov). It is the first value of the node's projection (camera_node_get_projection), so probably the
 * field of view; returns 1. */
s32 script_op_camera_set_fov(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    camera_node_set_fov(g_camera, (op[3] << 8) | op[2], (op[5] << 8) | op[4],
                  3.141592f * (s16)((op[1] << 8) | op[0]) / 180.0f);
    g_script_data.pos += 6;
    return 1;
}

/* Script opcode: stops every running animation of g_camera (cam_stop_anims); returns 1. */
s32 script_op_camera_stop(void) {
    cam_stop_anims(g_camera);
    return 1;
}

/* Script opcode: starts a shake of g_camera, the two offsets it swings between (shakeFrom and
 * shakeTo, read by camera_node_get_shake) and its timer. Returns 1.
 * - op[0] bits 0-2 say which of x, y and z follow; each named axis takes four bytes, two s16
 *   offsets in hundredths (the axes left out are 0). op[1..2] is the timer (0xFFFF: -1, which
 *   never runs out).
 * - op[3] not 0: the view shake (flag 0x100, camera_node_apply_shake from camera_node_update),
 *   the first offsets to shakeFrom and the second to shakeTo; op[3] 0: the screen-offset shake
 *   (flag 0x200, camera_node_apply_screen_offset) with the two the other way round. */
INCLUDE_ASM("asm/nonmatchings/game/game_2BFB00", script_op_camera_shake);

/* Script opcode: sets the vector at 0xB0 of the current node's g_cam_anims entry from three s16
 * operands; returns 1. Its use is unknown. */
#ifdef NON_MATCHING
s32 script_op_415300_40(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    CamAnim *entry = &g_cam_anims[g_camera_nodes->current];
    f32 x = (s16)(op[0] | (op[1] << 8));
    f32 y = (s16)(op[2] | (op[3] << 8));
    f32 z = (s16)(op[4] | (op[5] << 8));
    entry->unkB0[0] = x;
    entry->unkB0[1] = y;
    entry->unkB0[2] = z;
    entry->unkBC = 0.0f;
    g_script_data.pos += 6;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BFB00", script_op_415300_40);
#endif

/* Script opcode: sets the vector at 0xC0 of the current node's g_cam_anims entry from three s16
 * operands in thousandths; returns 1. Its use is unknown. */
#ifdef NON_MATCHING
s32 script_op_415300_41(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    CamAnim *entry = &g_cam_anims[g_camera_nodes->current];
    f32 x = (s16)(op[0] | (op[1] << 8)) / 1000.0f;
    f32 y = (s16)(op[2] | (op[3] << 8)) / 1000.0f;
    f32 z = (s16)(op[4] | (op[5] << 8)) / 1000.0f;
    entry->unkC0[0] = x;
    entry->unkC0[1] = y;
    entry->unkC0[2] = z;
    entry->unkCC = 0.0f;
    g_script_data.pos += 6;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BFB00", script_op_415300_41);
#endif

/* Script opcode: op[0] 0 sets the current camera animation's position to op[1..2] frames (in
 * nanoseconds), 1 sets its end there (cam_anim_set_end); returns 1. */
#ifdef NON_MATCHING
s32 script_op_camera_anim_time(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    f32 f = (s16)(op[1] | (op[2] << 8));

    switch (op[0]) {
    case 0:
        g_cam_anims[g_camera_nodes->current].pos = (s64)f * 1000000000 / 60;
        break;
    case 1:
        cam_anim_set_end(f);
        break;
    }
    g_script_data.pos += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BFB00", script_op_camera_anim_time);
#endif

/* Script opcode: sets the current camera animation's speed (0xA8) to op[0..1] * 10; returns 1. */
s32 script_op_camera_anim_speed(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    g_cam_anims[g_camera_nodes->current].speed = (s16)(op[0] | (op[1] << 8)) * 10;
    g_script_data.pos += 2;
    return 1;
}

/* Script opcode: sets the camera float at 0x158 (op[2] != 0, camera_node_set_far) or 0x154
 * (camera_node_set_near) to op[0..1] / 10; both are projection values of the node. Returns 1. */
s32 script_op_camera_set_near_far(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    f32 value = (s16)((op[1] << 8) | op[0]);
    value /= 10.0f;
    if (op[2] != 0) {
        camera_node_set_far(g_camera, value);
    } else {
        camera_node_set_near(g_camera, value);
    }
    g_script_data.pos += 3;
    return 1;
}

/* Stores the stage entries of the actors named by `code` in g_camera 0x2C0/0x2C1, the actors the
 * camera states of game_36DCC0 work relative to: 0xC0 none, 0xC1 attacker then target, 0xC2 the
 * reverse, any other code one actor (actor_resolve_code). */
void cam_set_focus_actors(u8 code) {
    switch (code) {
    case 0xC0:
        g_camera->unk2C0.indices[0] = 0xFF;
        g_camera->unk2C0.indices[1] = 0xFF;
        break;
    case 0xC1:
        g_camera->unk2C0.indices[0] = g_attack.attacker->entry;
        g_camera->unk2C0.indices[1] = g_attack.target->entry;
        break;
    case 0xC2:
        g_camera->unk2C0.indices[1] = g_attack.attacker->entry;
        g_camera->unk2C0.indices[0] = g_attack.target->entry;
        break;
    default:
        Actor *actor = &g_board_actors[(u8)actor_resolve_code(code, 0)];
        g_camera->unk2C0.indices[0] = actor->entry;
        g_camera->unk2C0.indices[1] = 0xFF;
        break;
    }
}

/* Script opcode: moves g_camera's look-at target by an s16 offset in tenths over a time
 * (cam_move_target); returns 1. */
#ifdef NON_MATCHING
s32 script_op_camera_shift_target(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    igVec4f pos;
    u16 time = (op[7] << 8) | op[6];
    u16 mode = (op[9] << 8) | op[8];
    pos.x = 0.1f * (s16)((op[1] << 8) | op[0]);
    pos.y = 0.1f * (s16)((op[3] << 8) | op[2]);
    pos.z = 0.1f * (s16)((op[5] << 8) | op[4]);
    pos.x += g_camera->cur.target.x;
    pos.y += g_camera->cur.target.y;
    pos.z += g_camera->cur.target.z;
    cam_move_target(g_camera, &pos, time, mode);
    g_script_data.pos += 10;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BFB00", script_op_camera_shift_target);
#endif

/* Script opcode: stores op[0] as g_board's next camera mode (0x46); returns 1. */
s32 script_op_camera_mode_store(void) {
    g_board->nextCameraMode = g_script_data.code[g_script_data.pos];
    g_script_data.pos += 1;
    return 1;
}

/* Script opcode: makes g_board's next camera mode the current one (0x45) and, when op[0] is set,
 * applies it with camera_set_state; returns 1. */
s32 script_op_camera_mode_apply(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    g_board->cameraMode = g_board->nextCameraMode;
    if (op[0] != 0) {
        camera_set_state(g_board->cameraMode, 0);
    }
    g_script_data.pos += 1;
    return 1;
}

/* Script opcode: stores a value of camera node op[2] in script variable op[0]: op[1] 1 its y
 * angle in thousandths of a radian (made positive), 0 its distance; returns 1. */
#ifdef NON_MATCHING
s32 script_op_camera_store_var(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 value = 0;
    u8 what = op[1];
    s32 *var = &g_script_vars[op[0]];
    CamNode *cam = camera_nodes_get(g_camera_nodes, op[2]);
    f32 angle;

    switch (what) {
    case 1:
        angle = xform_get_angles(cam)->y;
        while (angle < 0.0f) {
            angle += 6.283184f;
        }
        value = 1000.0f * angle;
        break;
    case 0:
        value = cam->cur.distance;
        break;
    }
    *var = value;
    g_script_data.pos += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BFB00", script_op_camera_store_var);
#endif

/* Script opcode: moves g_camera's look-at target to actor op[0]'s position plus an s16 offset,
 * 0.4 higher, over a time (cam_move_target); returns 1. */
s32 script_op_camera_target_actor(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    Actor *actor = &g_board_actors[(u8)actor_resolve_code(op[0], 0)];
    igVec4f pos;
    u16 time = (op[8] << 8) | op[7];
    u16 mode = (op[10] << 8) | op[9];

    f32 x = (s16)((op[2] << 8) | op[1]);
    pos.x = x + actor->cur.pos.x;
    f32 y = (s16)((op[4] << 8) | op[3]);
    pos.y = y + actor->cur.pos.y;
    f32 z = (s16)((op[6] << 8) | op[5]);
    pos.z = z + actor->cur.pos.z;
    pos.y = 0.4f + pos.y;
    cam_move_target(g_camera, &pos, time, mode);
    g_script_data.pos += 11;
    return 1;
}

/* Script opcode (unverified: no matching body yet): turns g_camera (xform_turn_to_angles_wrapped) to angles of op[1..6] in thousandths
 * of a radian taken relative to the rotation of actor op[0] (actor_resolve_code); 11 operand bytes. */
INCLUDE_ASM("asm/nonmatchings/game/game_2BFB00", script_op_camera_turn_relative_to_actor);

/* Script opcode: applies the preset of camera slot op[0] (cam_anim_find_camera): by op[1] bits
 * 0-2 the angle at 0x150 (degrees), then the values at 0x154 and 0x158, all at once; returns 1. */
s32 script_op_camera_apply_preset(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    CamPreset *preset = cam_anim_find_camera(op[0]);

    if (preset != NULL) {
        if (op[1] & 1) {
            f32 angle = preset->angle;

            angle = 3.141592f * angle / 180.0f;
            camera_node_set_fov(g_camera, 0, 0, angle);
        }
        if (op[1] & 2) {
            camera_node_set_near(g_camera, preset->unk30);
        }
        if (op[1] & 4) {
            camera_node_set_far(g_camera, preset->unk34);
        }
    }
    g_script_data.pos += 2;
    return 1;
}

/* Script opcode: turns g_camera's y angle to one of four diagonals (op[0] 0-3) over a time;
 * returns 1. */
s32 script_op_camera_turn_side(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 side = op[0];
    u16 time = (op[2] << 8) | op[1];
    u16 mode = (op[4] << 8) | op[3];
    igVec4f rot = *xform_get_angles(g_camera);

    switch (side) {
    case 0:
        rot.y = -2.356194f;
        break;
    case 1:
        rot.y = 2.356194f;
        break;
    case 2:
        rot.y = 0.785398f;
        break;
    case 3:
        rot.y = -0.785398f;
        break;
    }
    rot.w = 0.0f;
    xform_turn_to_angles(g_camera, &rot, time, mode);
    g_script_data.pos += 5;
    return 1;
}

/* Script opcode: changes g_camera's distance by the s16 op[0..1] over a time (cam_add_distance).
 * It sets g_script_pos to 8 rather than adding 8, as the game does; returns 1. */
#ifdef NON_MATCHING
s32 script_op_camera_add_distance(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    cam_add_distance(g_camera, (op[3] << 8) + op[2], (op[5] << 8) + op[4], (s16)(op[0] + (op[1] << 8)));
    g_script_data.pos = 8;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BFB00", script_op_camera_add_distance);
#endif

#ifdef NON_MATCHING
/* NonMatching: only the stack slots of the target vector and the argument copy are swapped;
 * see docs/hard-functions.md */
/* Script opcode: moves the camera over actor op[0], 0.4 above 1.25 times its board cell's height. */
s32 script_op_camera_target_actor_cell(void) {
    Board *board;
    Actor *actor;
    Vec4 pos;
    igVec4f target;

    actor = &g_board_actors[(u8)actor_resolve_code(g_script_data.code[g_script_data.pos], 0)];
    board = g_board;
    target.x = actor->cur.pos.x;
    pos.x = actor->cur.pos.x;
    pos.y = actor->cur.pos.y;
    pos.z = actor->cur.pos.z;
    pos.w = actor->cur.pos.w;
    target.y = 0.4f + 1.25f * board_cell_height_at(board, pos);
    target.z = actor->cur.pos.z;
    cam_move_target(g_camera, &target, 2, 0);
    g_script_data.pos++;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BFB00", script_op_camera_target_actor_cell);
#endif

/* The height of the board cell under a position. */
s8 board_cell_height_at(Board *board, Vec4 pos) {
    Vec4 copy;

    copy.x = pos.x;
    copy.y = pos.y;
    copy.z = pos.z;
    copy.w = pos.w;
    BoardCell *cell = &board->cells[board_cell_index_at(board, copy)];
    return cell->height;
}

/* Returns the index of g_board's cell under a world position: x / 10 + z / 10 times the width of
 * the current grid. */
#ifdef NON_MATCHING
s32 board_cell_index_at(Board *board, Vec4 pos) {
    s32 x = pos.x;
    s32 z = pos.z;
    return x / 10 + z / 10 * board->grids[board->gridIndex]->w;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BFB00", board_cell_index_at);
#endif

Vec4::Vec4(const Vec4 &other) {
    x = other.x;
    y = other.y;
    z = other.z;
    w = other.w;
}

/* Script opcode dispatcher: runs handler g_script_subop of jtbl_004153F0 (the camera node
 * opcodes script_op_4153F0_*) and returns its result. */
s32 script_op_camera_node(void) {
    return jtbl_004153F0[g_script_data.args[0]]();
}

/* Script opcode: resets all six camera nodes (no points, flags 0x10000, switched on only for
 * node 0, the others in camera state 5) and selects the previous node again; returns 1. */
s32 script_op_camera_reset_nodes(void) {
    s32 i;
    s32 current = g_camera_nodes->current;
    for (i = 0; i < 6; i++) {
        camera_nodes_select(g_camera_nodes, i);
        camera_node_set_points(g_camera, 0, 0, 0, 0);
        camera_node_set_flags(g_camera, 0x10000, -1);
        camera_node_enable(g_camera, i == 0 ? 1 : 0);
        if (i != 0) {
            camera_set_state(5, 0);
        }
    }
    camera_nodes_select(g_camera_nodes, current);
    return 1;
}

/* Script opcode: switches g_camera on or off by op[0] (camera_node_enable); returns 1. */
s32 script_op_camera_enable(void) {
    camera_node_enable(g_camera, (u8)(g_script_data.code[g_script_data.pos] != 0 ? 1 : 0));
    g_script_data.pos += 1;
    return 1;
}

/* Script opcode: gives g_camera op[0] 2D points (s16 pairs after a time and a mode) through
 * camera_node_set_points, in a temporary buffer; returns 1. The points may be the node's screen region. */
#ifdef NON_MATCHING
s32 script_op_camera_set_points(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 count = op[0];
    u8 *src = op + 5;
    u16 time = ((op[2] << 8) | op[1]);
    u16 mode = ((op[4] << 8) | op[3]);
    f32 *points = (f32 *)operator_new(count * 8);
    s32 i;

    for (i = 0; i < count; i++) {
        points[i * 2] = (s16)((src[1] << 8) | src[0]);
        points[i * 2 + 1] = (s16)((src[3] << 8) | src[2]);
        src += 4;
    }
    camera_node_set_points(g_camera, points, count, time, mode);
    if (points != NULL) {
        func_0014F610(points);
    }
    g_script_data.pos += count * 4 + 5;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BFB00", script_op_camera_set_points);
#endif

/* Script opcode: sets (op[2] != 0) or clears the 16 bits op[0..1] in the high half of g_camera's
 * flags (camera_node_set_flags); returns 1. */
#ifdef NON_MATCHING
s32 script_op_camera_set_flags(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u32 bits = g_camera->flags;
    u32 mask = ((op[1] << 8) | op[0]) << 16;
    if ((u8)(op[2] != 0 ? 1 : 0)) {
        camera_node_set_flags(g_camera, bits | mask, -1);
    } else {
        camera_node_set_flags(g_camera, bits & ~mask, -1);
    }
    g_script_data.pos += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BFB00", script_op_camera_set_flags);
#endif

/* Script opcode: sets g_camera's colour (CamNode.color, 0x184) to RGB op[0..2] with alpha 0xFF
 * at once (camera_node_set_color, time 0); returns 1. The twin of script_op_camera_set_border;
 * what the node draws in this colour is not known yet. */
s32 script_op_camera_set_color(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 color[4];
    color[0] = op[0];
    color[1] = op[1];
    color[2] = op[2];
    color[3] = 0xFF;
    camera_node_set_color(g_camera, color, 0, 0);
    g_script_data.pos += 3;
    return 1;
}

/* Script opcode: sets g_camera's border colour to RGB op[0..2] (alpha 0xFF) and its border width
 * to op[3] at once (camera_node_set_border_color, camera_node_set_border_width); returns 1. */
s32 script_op_camera_set_border(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 color[4];
    s32 value;
    color[0] = op[0];
    color[1] = op[1];
    color[2] = op[2];
    color[3] = 0xFF;
    value = op[3];
    camera_node_set_border_color(g_camera, color, 0, 0);
    camera_node_set_border_width(g_camera, value, 0, 0);
    g_script_data.pos += 4;
    return 1;
}

/* Script opcode: passes two s16 coordinates and a time and mode to camera_node_move_offset(g_camera);
 * returns 1. */
s32 script_op_camera_move_offset(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    f32 xy[2];
    u16 time = (op[5] << 8) | op[4];
    u16 mode = (op[7] << 8) | op[6];
    xy[0] = (s16)((op[1] << 8) | op[0]);
    xy[1] = (s16)((op[3] << 8) | op[2]);
    camera_node_move_offset(g_camera, xy, time, mode);
    g_script_data.pos += 8;
    return 1;
}

/* Script opcode, 15 bytes: cuts the 640 x 448 screen along a line and gives the two parts to camera
 * nodes op[1] and op[2] as their point lists (camera_node_set_points on g_camera after
 * camera_nodes_select; time op[11..12], mode op[13..14]), then selects the old current node again.
 * - The line is given by two s16 pairs, op[3..6] and op[7..10]; op[0] set changes the second pair
 *   before use (how is not read yet).
 * - line2d_intersect finds where it crosses the screen's edges (both crossings within the edge);
 *   by which edges it crosses, the parts are polygons of 3 to 5 corners that together cover the
 *   screen, so the nodes' points are most likely their parts of a split screen. */
INCLUDE_ASM("asm/nonmatchings/game/game_2BFB00", script_op_camera_points_split);

/* Script opcode dispatcher: runs handler g_script_subop of jtbl_00415410 and returns its result.
 * Its live handlers act on the stage lights g_light_set and the clear colour; the others skip
 * their operands. */
s32 script_op_light(void) {
    return jtbl_00415410[g_script_data.args[0]]();
}

/* Script opcode: waits forever (returns 0x80). */
s32 script_op_stall_415410_0(void) {
    return 0x80;
}

/* Script opcode: skips 2 operand bytes; returns 1. */
s32 script_op_nop_415410_1(void) {
    g_script_data.pos += 2;
    return 1;
}

/* Script opcode: skips 1 operand byte; returns 1. */
s32 script_op_nop_415410_2(void) {
    g_script_data.pos += 1;
    return 1;
}

/* Script opcode: skips 2 operand bytes; returns 1. */
s32 script_op_nop_415410_3(void) {
    g_script_data.pos += 2;
    return 1;
}

/* Script opcode: skips 4 operand bytes; returns 1. */
s32 script_op_nop_415410_4(void) {
    g_script_data.pos += 4;
    return 1;
}

/* Script opcode: skips 12 operand bytes; returns 1. */
s32 script_op_nop_415410_5(void) {
    g_script_data.pos += 12;
    return 1;
}

/* Script opcode: removes light op[0] of g_light_set (stage_lights_remove), or with 0xFF all 64 except
 * the one of g_board's current index at 0x40; returns 1. */
s32 script_op_light_remove(void) {
    s32 index = g_script_data.code[g_script_data.pos];
    s32 i = 0;
    if (index != 0xFF) {
        stage_lights_remove(g_light_set, index);
    } else {
        do {
            if (i != g_board->lightIndex) {
                stage_lights_remove(g_light_set, i);
            }
            i++;
        } while (i < 0x40);
    }
    g_script_data.pos += 1;
    return 1;
}

/* Script opcode: sets g_scene's clear colour to RGB op[0..2] (scene_set_clear_color); returns 1. */
s32 script_op_set_clear_color(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    ColorWord color;
    color.color.r = op[0];
    color.color.g = op[1];
    color.color.b = op[2];
    color.color.a = 0xFF;
    scene_set_clear_color(g_light_set, color.word);
    g_script_data.pos += 3;
    return 1;
}

/* Script opcode: fades light g_board 0x40 of g_light_set to RGB op[0..2] (stage_light_set_color_rgb), when
 * that light exists; returns 1. */
s32 script_op_light_set_color(void) {
    void *obj = g_light_set[g_board->lightIndex];
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 color[4];
    color[0] = op[0];
    color[1] = op[1];
    color[2] = op[2];
    color[3] = 0xFF;
    if (obj != NULL) {
        stage_light_set_color_rgb(obj, color, 0, 0);
    }
    g_script_data.pos += 3;
    return 1;
}

/* Script opcode: skips 2 operand bytes; returns 1. */
s32 script_op_nop_415410_9(void) {
    g_script_data.pos += 2;
    return 1;
}

/* Script opcode: skips 6 operand bytes; returns 1. */
s32 script_op_nop_415410_10(void) {
    g_script_data.pos += 6;
    return 1;
}

/* Script opcode: skips 13 operand bytes; returns 1. */
s32 script_op_nop_415410_11(void) {
    g_script_data.pos += 13;
    return 1;
}
