#include "common.h"
#include "game/camera.h"
#include "game/options.h"
#include "game/script.h"
#include "game/actor.h"
#include "game/battle.h"
#include "game/stage.h"
#include "game/layer2d.h"
#include "game/image2d.h"
#include "game/keymgr.h"
#include "game/board.h"
#include "game/fileload.h"

extern "C" {
extern u8 g_current_actor;
/* The attack preview's target actor. */
extern u8 D_00505220;
extern u8 g_player_element[];
/* The card entry shown in each player's second image unit (script_op_4152E0_2). */
extern u16 D_004935C8[];
s32 file_load_start(s32 dir, s32 archive, s32 entry);
u8 *file_load_take(s32 handle);
s32 layer2d_unit_create(Layer2D *set, s32 index, s32 *key, void *data, u32 flags);
s32 layer2d_unit_free(Layer2D *set, s32 index);
void ig_free_block(void *block);
}

/* Event-script opcode handlers for the 2D animations of g_anim2d (game_36EB00; earlier notes
 * call them sound objects, but they are screen objects: opcodes move, scale, turn, colour and
 * parent them), the board's view mode and the camera (docs/game-engine.md, "Event scripts").
 * Compiled as C++, so the func_XXXXXXXX names are declared extern "C" below. */

/* A sound id with its group and kind bytes, passed by value (script_op_anim2d_borrow_object). */
typedef union UnkPlayKey {
    /* 0x0 */ s32 all;
    /* 0x0 */ u32 bits;
    /* 0x0 */ u16 id;
} UnkPlayKey;

extern "C" {

extern s32 (*jtbl_004152E0[])(void);
extern s32 (*jtbl_004152F0[])(void);
extern s32 (*jtbl_00415300[])(void);

void func_001DD3F0(UnkLayerVec4 *out, UnkLayerVec4 *in, igMatrix44f *m);
void xform_scale_to(Anim2D *item, UnkLayerVec4 *scale, s32 time, s32 mode);
void *xform_move_to(Anim2D *item, UnkLayerVec4 *pos, s32 time, s32 mode);
void xform_move_x_to(void *anim, s32 time, s32 mode, f32 target);
void xform_move_y_to(void *anim, s32 time, s32 mode, f32 target);
void xform_turn_to_angles(Anim2D *item, UnkLayerVec4 *angles, s32 time, s32 mode);
void cam_move_target(CamNode *cam, UnkLayerVec4 *pos, s32 time, s32 mode);
void cam_move_target_vec4(CamNode *cam, UnkLayerVec4 *pos, s32 time, s32 mode);
f32 cam_set_distance(CamNode *cam, f32 value, s32 time, s32 mode);
s32 func_00340270(Image2DBank *bank, s32 key);
void anim2d_set_layer(Anim2D *item, u8 value);
void anim2d_set_sort_key(Anim2D *item, u8 value);
void anim2d_set_flags(Anim2D *item, u32 bits, s32 mode);
void anim2d_update_battle_obj(Anim2D *item, s32 arg);
s32 anim2d_file_queue_alloc(Anim2DMgr *mgr);
s32 anim2d_file_queue_free(Anim2DMgr *mgr);
void anim2d_start(Anim2D *item, s32 flag);
void cam_set_focus_actors(u8 arg);
s32 cam_anim_clear_clips(s8 arg);
s32 cam_anim_play(u8 index, s16 speed, u8 flags);
s32 cam_anim_start(u8 arg);
void camera_set_state(u8 mode, s32 arg);
s32 script_op_anim2d_start(void); s32 script_op_anim2d_wait_end(void); s32 script_op_anim2d_enable(void); s32 script_op_nop_415250_5(void);
s32 script_op_nop_415250_6(void); s32 script_op_nop_415250_7(void); s32 script_op_anim2d_set_flags(void); s32 script_op_anim2d_move(void);
s32 script_op_anim2d_scale(void); s32 script_op_anim2d_rotate(void); s32 script_op_anim2d_set_origin(void); s32 script_op_anim2d_set_sort_key(void);
s32 script_op_anim2d_set_layer(void); s32 script_op_anim2d_move_to_actor(void); s32 script_op_anim2d_set_parent(void); s32 script_op_anim2d_clear_parent(void);
s32 script_op_nop_415250_18(void); s32 script_op_anim2d_set_play_marks(void); s32 script_op_anim2d_set_speed(void); s32 script_op_anim2d_fade_color(void);
s32 script_op_anim2d_refresh_battle_obj(void); s32 script_op_nop_415250_23(void); s32 script_op_anim2d_set_var(void); s32 script_op_anim2d_test_var_jump(void);
s32 script_op_anim2d_wait_var(void); s32 script_op_wait_file_queue_alloc(void); s32 script_op_wait_file_queue_free(void); s32 script_op_anim2d_borrow_object(void);
s32 script_op_nop_415250_30(void); s32 script_op_nop_415250_31(void); s32 script_op_anim2d_exists_jump(void); s32 script_op_anim2d_test_time_jump(void);
s32 script_op_anim2d_wait_time(void); s32 func_002BD3B0(void); s32 script_op_4152E0_0(void); s32 script_op_card_image_load(void);
s32 script_op_4152E0_2(void); s32 script_op_4152E0_3(void); s32 func_002BE190(void); s32 script_op_nop_4152F0_0(void);
s32 script_op_nop_4152F0_1(void); s32 script_op_nop_4152F0_2(void); s32 script_op_nop_4152F0_3(void); s32 script_op_camera(void);
s32 script_op_cam_set_state(void); s32 script_op_nop_415300_1(void); s32 script_op_cam_board_view(void); s32 script_op_nop_415300_3(void);
s32 script_op_cam_wait_anim(void); s32 script_op_camera_anim_wait_end(void); s32 script_op_cam_load_clips(void); s32 script_op_cam_anim_start(void);
s32 script_op_board_cam_next_view(void); s32 script_op_cam_restore_state(void); s32 script_op_cam_anim_clear_clips(void); s32 script_op_cam_move_target(void);
s32 script_op_nop_415300_12(void); s32 script_op_415300_13(void); s32 script_op_nop_415300_14(void); s32 script_op_cam_move_to_focus(void);
s32 script_op_415300_16(void); s32 script_op_cam_anim_play(void); s32 script_op_nop_415300_18(void); s32 script_op_cam_save(void);

}

/* Starts animation op[0] unless text is skipped: anim2d_start with 0x8000, then func_00373860
 * sets its flag 2 (what 0x8000 does there is not known yet). */
#ifdef NON_MATCHING
s32 script_op_anim2d_start(void) {
    u8 index = g_script_data.code[g_script_data.pos];
    if (g_script_options.skipText) {
        g_script_data.pos += 1;
        return 1;
    }
    if (g_anim2d->items[index] != NULL ? true : false) {
        anim2d_start(g_anim2d->items[index], 0x8000);
        func_00373860(g_anim2d->items[index], 1);
    }
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", script_op_anim2d_start);
#endif

/* Waits (0x80) while animation op[0] is active (flags bit 0) and its data position (0xF4) is not
 * 0, so until it has played to its end; anim2d_start treats position 0 as stopped. */
#ifdef NON_MATCHING
s32 script_op_anim2d_wait_end(void) {
    u8 index = g_script_data.code[g_script_data.pos];
    Anim2D *item = g_anim2d->items[index];
    if (g_anim2d->items[index] != NULL ? true : false) {
        if ((item->flags & 1) && item->dataPos) {
            return 0x80;
        }
    }
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", script_op_anim2d_wait_end);
#endif

/* Sets (op[1] != 0) or clears flag 2 of animation op[0] through func_00373860. */
#ifdef NON_MATCHING
s32 script_op_anim2d_enable(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 on = op[1] != 0 ? 1 : 0;
    Anim2D *item = g_anim2d->items[op[0]];
    if (item != NULL ? true : false) {
        func_00373860(item, on);
    }
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", script_op_anim2d_enable);
#endif

s32 script_op_nop_415250_5(void) {
    return 1;
}

s32 script_op_nop_415250_6(void) {
    return 1;
}

s32 script_op_nop_415250_7(void) {
    return 1;
}

/* Changes the flag word of animation op[0] through anim2d_set_flags: bits op[1..2] in the high
 * half, mode op[3] (set, clear or replace). */
s32 script_op_anim2d_set_flags(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    anim2d_set_flags(g_anim2d->items[op[0]], (u16)(op[1] | (op[2] << 8)) << 16, (s8)op[3]);
    g_script_data.pos += 4;
    return 1;
}

/* Moves animation op[0] to screen point (op[1..2], op[3..4]) at z 318 over op[5..6] frames. */
s32 script_op_anim2d_move(void) {
    UnkLayerVec4 pos;
    u8 *op = g_script_data.code + g_script_data.pos;
    f32 x = (s16)(op[1] | (op[2] << 8));
    f32 y = (s16)(op[3] | (op[4] << 8));
    s32 time = (u16)(op[5] | (op[6] << 8));
    s32 mode = (u16)(op[7] | (op[8] << 8));
    Anim2D *item = g_anim2d->items[op[0]];
    if (item != NULL ? true : false) {
        pos.x = x;
        pos.y = y;
        pos.z = 318.0f;
        pos.w = 1.0f;
        xform_move_to(item, &pos, time, mode);
    }
    g_script_data.pos += 9;
    return 1;
}

/* Scales animation op[0] to (op[3..4], op[5..6]) / op[1..2] over op[7..8] frames. */
s32 script_op_anim2d_scale(void) {
    UnkLayerVec4 scale;
    u8 *op = g_script_data.code + g_script_data.pos;
    f32 base = (u32)(u16)(op[1] | (op[2] << 8));
    f32 x = (s16)(op[3] | (op[4] << 8)) / base;
    f32 y = (s16)(op[5] | (op[6] << 8)) / base;
    s32 time = (u16)(op[7] | (op[8] << 8));
    s32 mode = (u16)(op[9] | (op[10] << 8));
    Anim2D *item = g_anim2d->items[op[0]];
    scale.x = x;
    scale.y = y;
    scale.z = 1.0f;
    scale.w = 1.0f;
    xform_scale_to(item, &scale, time, mode);
    g_script_data.pos += 11;
    return 1;
}

/* Turns animation op[0] to the angle op[1..2] / 1000 about z over op[3..4] frames. */
s32 script_op_anim2d_rotate(void) {
    UnkLayerVec4 angles;
    u8 *op = g_script_data.code + g_script_data.pos;
    f32 z = (s16)(u16)(op[1] | (op[2] << 8)) / 1000.0f;
    s32 time = (u16)(op[3] | (op[4] << 8));
    s32 mode = (u16)(op[5] | (op[6] << 8));
    Anim2D *item = g_anim2d->items[op[0]];
    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = z;
    angles.w = 1.0f;
    xform_turn_to_angles(item, &angles, time, mode);
    g_script_data.pos += 7;
    return 1;
}

/* Moves the animation's inner transform (0x60) to minus the point op[1..2], op[3..4] at once, so
 * that point of the content sits at the animation's position. */
s32 script_op_anim2d_set_origin(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    f32 b = (s16)(u16)(op[3] | (op[4] << 8));
    Anim2D *item = g_anim2d->items[op[0]];
    xform_move_x_to(&item->inner, 0, 0, -(f32)(s16)(u16)(op[1] | (op[2] << 8)));
    xform_move_y_to(&item->inner, 0, 0, -b);
    g_script_data.pos += 5;
    return 1;
}

/* Sets the sort key of animation op[0] to op[1] (anim2d_set_sort_key). */
s32 script_op_anim2d_set_sort_key(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    anim2d_set_sort_key(g_anim2d->items[op[0]], op[1]);
    g_script_data.pos += 2;
    return 1;
}

/* Sets the scene list animation op[0] is drawn in to op[1] (anim2d_set_layer). */
s32 script_op_anim2d_set_layer(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    anim2d_set_layer(g_anim2d->items[op[0]], op[1]);
    g_script_data.pos += 2;
    return 1;
}

/* Moves animation op[0] to the screen position of an actor (projected to 640x448) plus an
 * offset, over op[6..7] frames. */
#ifdef NON_MATCHING
s32 script_op_anim2d_move_to_actor(void) {
    UnkLayerVec4 v;
    UnkLayerVec4 pos;
    u8 *op = g_script_data.code + g_script_data.pos;
    Actor *actor = &g_board_actors[actor_resolve_code(op[1], 0)];
    s32 time = (u16)(op[6] | (op[7] << 8));
    s32 ox = op[2] | (op[3] << 8);
    s32 value = op[8] | (op[9] << 8) | (op[10] << 16) | (op[11] << 24);
    s16 oy = (s16)(op[4] | (op[5] << 8));
    v.x = actor->cur.pos.x;
    v.y = actor->cur.pos.y;
    v.z = actor->cur.pos.z;
    v.w = actor->cur.pos.w;
    func_001DD3F0(&v, &v, &g_camera->view);
    func_001DD3F0(&v, &v, camera_node_get_projection(g_camera));
    v.x = (s16)ox + (640.0f * (1.0f + (1.2f * v.x) / v.z)) / 2.0f;
    v.y = oy + (448.0f * (1.0f + (1.1f * v.y) / v.z)) / 2.0f;
    pos.x = (s32)v.x;
    pos.y = (s32)v.y;
    pos.z = 318.0f;
    pos.w = 1.0f;
    xform_move_to(g_anim2d->items[op[0]], &pos, time, value);
    g_script_data.pos += 12;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", script_op_anim2d_move_to_actor);
#endif

/* Sets the parent (0x34) of animation op[0]: g_layer2d unit (op[1] 0), image object of
 * g_image2d_bank (1) or another animation (2), number op[2..3]. */
s32 script_op_anim2d_set_parent(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 index = op[0];
    s32 value = (u16)(op[2] | (op[3] << 8));
    switch (op[1]) {
    case 0:
        g_anim2d->items[index]->xform.link = g_layer2d->units[value];
        break;
    case 1:
        g_anim2d->items[index]->xform.link = g_image2d_bank->items[value];
        break;
    case 2:
        g_anim2d->items[index]->xform.link = g_anim2d->items[value];
        break;
    }
    g_script_data.pos += 4;
    return 1;
}

/* Detaches 2D animation item op[0] from its parent: clears the link that
 * script_op_anim2d_set_parent sets. */
s32 script_op_anim2d_clear_parent(void) {
    g_anim2d->items[g_script_data.code[g_script_data.pos]]->xform.link = NULL;
    g_script_data.pos += 1;
    return 1;
}

s32 script_op_nop_415250_18(void) {
    g_script_data.pos += 4;
    return 1;
}

/* Sets the seek target, stop time or loop start of 2D animation item op[0]: sub-op op[1] with a
 * frame number (s16 op[2..3]) turned into a time by the item's factor at 0x54, while g_script_data step is 0.
 * - 0 and 3 store it as a target at 0xC8 (anim2d_rewind first when the play time 0x4C is already
 *   past it), change flag bits (0 clears 0x120000; 3 clears 0x20000 and sets 0x100000) and run
 *   anim2d_step_keys when the target lies between the play time and the time at 0xC4.
 * - 1 stores it at 0xC0; 2 stores it at 0xC4 and clears flag 0x20000 when the frame is outside
 *   0 to the play time.
 * - 4 rewinds, stores the target at 0xC8, clears 0x100000 and runs anim2d_step_keys.
 * anim2d_step_keys reads 0xC8 as a seek target, 0xC4 as a stop time and 0xC0 as a loop start
 * (its comment says how); a negative time is unset. */
INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", script_op_anim2d_set_play_marks);

/* Sets the play speed of animation op[0] (0xA0) to 100 / op[1..2]. */
#ifdef NON_MATCHING
s32 script_op_anim2d_set_speed(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    f32 rate = (u32)(u16)(op[1] | (op[2] << 8));
    f32 value = 100.0f / rate;
    Anim2D *item = g_anim2d->items[op[0]];
    if (item != NULL ? true : false) {
        item->speed = value;
    }
    g_script_data.pos += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", script_op_anim2d_set_speed);
#endif

/* Fades the colour of animation op[0] to (r, g, b) * 205 / 255 and alpha op[4]. */
#ifdef NON_MATCHING
s32 script_op_anim2d_fade_color(void) {
    ColorRGBA color;
    u8 *op = g_script_data.code + g_script_data.pos;
    Anim2D *item = g_anim2d->items[op[0]];
    color.r = (u32)(op[1] * 0xCD) / 255;
    color.g = (u32)(op[2] * 0xCD) / 255;
    color.b = (u32)(op[3] * 0xCD) / 255;
    color.a = op[4];
    colornode_set_color(&item->channel, &color, (u16)(op[5] | (op[6] << 8)), (u16)(op[7] | (op[8] << 8)));
    g_script_data.pos += 9;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", script_op_anim2d_fade_color);
#endif

/* Sets flag 0x1000 of animation op[0], which makes anim2d_update_battle_obj run the animation's callback at
 * 0xD4 for its battle object on its next pass, and when op[1] is not 0 runs that pass at once. */
s32 script_op_anim2d_refresh_battle_obj(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 index = op[0];
    s32 on = op[1] != 0 ? 1 : 0;
    g_anim2d->items[index]->flags |= 0x1000;
    if (on) {
        anim2d_update_battle_obj(g_anim2d->items[index], on);
    }
    g_script_data.pos += 2;
    return 1;
}

s32 script_op_nop_415250_23(void) {
    return 1;
}

/* Sets animation variable op[0] of g_anim2d (keys set them too, through key_store_slot). */
s32 script_op_anim2d_set_var(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    g_anim2d->data[op[0]] = op[1] | (op[2] << 8) | (op[3] << 16) | (op[4] << 24);
    g_script_data.pos += 5;
    return 1;
}

/* Compares animation variable op[0] with a word by compare code op[1]; jumps when true. */
s32 script_op_anim2d_test_var_jump(void) {
    s32 hit = 0;
    u8 *op = g_script_data.code + g_script_data.pos;
    u32 value = op[2] | (op[3] << 8) | (op[4] << 16) | (op[5] << 24);
    u32 cur = g_anim2d->data[op[0]];
    switch (op[1]) {
    case 0x00:
        if (cur == value) {
            hit = 1;
        }
        break;
    case 0x01:
        if (cur != value) {
            hit = 1;
        }
        break;
    case 0x10:
        if (cur < value) {
            hit = 1;
        }
        break;
    case 0x11:
        if (cur <= value) {
            hit = 1;
        }
        break;
    case 0x20:
        if (cur > value) {
            hit = 1;
        }
        break;
    case 0x21:
        if (cur >= value) {
            hit = 1;
        }
        break;
    case 0x30:
        if (cur & value) {
            hit = 1;
        }
        break;
    case 0x31:
        if (cur ^ value) {
            hit = 1;
        }
        break;
    }
    if (hit) {
        return script_jump_table(0, 8);
    }
    g_script_data.pos += 8;
    return 1;
}

/* Waits (0x80) while animation variable op[0] compares true with a word. */
s32 script_op_anim2d_wait_var(void) {
    s32 hit = 0;
    u8 *op = g_script_data.code + g_script_data.pos;
    u32 value = op[2] | (op[3] << 8) | (op[4] << 16) | (op[5] << 24);
    u32 cur = g_anim2d->data[op[0]];
    switch (op[1]) {
    case 0x00:
        if (cur == value) {
            hit = 1;
        }
        break;
    case 0x01:
        if (cur != value) {
            hit = 1;
        }
        break;
    case 0x10:
        if (cur < value) {
            hit = 1;
        }
        break;
    case 0x11:
        if (cur <= value) {
            hit = 1;
        }
        break;
    case 0x20:
        if (cur > value) {
            hit = 1;
        }
        break;
    case 0x21:
        if (cur >= value) {
            hit = 1;
        }
        break;
    case 0x30:
        if (cur & value) {
            hit = 1;
        }
        break;
    case 0x31:
        if (cur ^ value) {
            hit = 1;
        }
        break;
    }
    if (hit) {
        return 0x80;
    }
    g_script_data.pos += 6;
    return 1;
}

/* Waits (0x80) until anim2d_file_queue_alloc reports that file_queue_alloc_buffer(g_file_queue, 0x600000, 0)
 * succeeds. */
s32 script_op_wait_file_queue_alloc(void) {
    return anim2d_file_queue_alloc(g_anim2d) != 0 ? 1 : 0x80;
}

/* Waits (0x80) until anim2d_file_queue_free has shut g_file_queue down (file_queue_free). */
s32 script_op_wait_file_queue_free(void) {
    return anim2d_file_queue_free(g_anim2d) != 0 ? 1 : 0x80;
}

/* Gives resource op[1] of animation op[0] an existing g_layer2d unit or image object, found by
 * model id, and marks it borrowed (flags bit 1) so freeing the resource leaves it alone. */
#ifdef NON_MATCHING
s32 script_op_anim2d_borrow_object(void) {
    s32 result;
    u8 *op = g_script_data.code + g_script_data.pos;
    Anim2D *item = g_anim2d->items[op[0]];
    s32 group = op[2];
    s32 id = (u16)(op[3] | (op[4] << 8));
    s32 kind = op[5];
    Anim2DRes *sound = &item->res[op[1]];
    if (sound->handle.index == 0xFFFF) {
        switch (sound->kind) {
        case 0: {
            UnkPlayKey key;
            key.bits = (kind << 24) | (group << 16) | id;
            result = layer2d_find_slot_by_model_id(g_layer2d, key.all);
            break;
        }
        case 1: {
            UnkPlayKey key;
            key.bits = (kind << 24) | (group << 16) | id;
            result = func_00340270(g_image2d_bank, key.all);
            break;
        }
        default:
            result = -1;
            break;
        }
        if (result >= 0) {
            sound->handle.index = result;
            sound->flags |= 2;
        }
    }
    g_script_data.pos += 6;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", script_op_anim2d_borrow_object);
#endif

s32 script_op_nop_415250_30(void) {
    return 1;
}

s32 script_op_nop_415250_31(void) {
    return 1;
}

/* Jumps by whether animation op[0] exists. */
s32 script_op_anim2d_exists_jump(void) {
    if (g_anim2d->items[g_script_data.code[g_script_data.pos]] != NULL ? true : false) {
        return script_jump_table(0, 3);
    }
    return script_jump_table(1, 3);
}

/* Compares the play time of animation op[0] (0x4C) with a u16; jumps when true. */
s32 script_op_anim2d_test_time_jump(void) {
    s32 hit = 0;
    u8 *op = g_script_data.code + g_script_data.pos;
    f32 value = (u32)(u16)(op[2] | (op[3] << 8));
    f32 cur = g_anim2d->items[op[0]]->time;
    switch (op[1]) {
    case 0x00:
        if (cur == value) {
            hit = 1;
        }
        break;
    case 0x01:
        if (cur != value) {
            hit = 1;
        }
        break;
    case 0x10:
        if (cur < value) {
            hit = 1;
        }
        break;
    case 0x11:
        if (cur <= value) {
            hit = 1;
        }
        break;
    case 0x20:
        if (cur > value) {
            hit = 1;
        }
        break;
    case 0x21:
        if (cur >= value) {
            hit = 1;
        }
        break;
    }
    if (hit) {
        return script_jump_table(0, 6);
    }
    g_script_data.pos += 6;
    return 1;
}

/* Waits (0x80) while the play time of animation op[0] compares true with a u16. */
s32 script_op_anim2d_wait_time(void) {
    s32 hit = 0;
    u8 *op = g_script_data.code + g_script_data.pos;
    f32 value = (u32)(u16)(op[2] | (op[3] << 8));
    f32 cur = g_anim2d->items[op[0]]->time;
    switch (op[1]) {
    case 0x00:
        if (cur == value) {
            hit = 1;
        }
        break;
    case 0x01:
        if (cur != value) {
            hit = 1;
        }
        break;
    case 0x10:
        if (cur < value) {
            hit = 1;
        }
        break;
    case 0x11:
        if (cur <= value) {
            hit = 1;
        }
        break;
    case 0x20:
        if (cur > value) {
            hit = 1;
        }
        break;
    case 0x21:
        if (cur >= value) {
            hit = 1;
        }
        break;
    }
    if (hit) {
        return 0x80;
    }
    g_script_data.pos += 4;
    return 1;
}

/* Calls handler g_script_data.args[0] (the sub-opcode) of jtbl_004152E0, whose handlers build
 * g_layer2d units from loaded files for the battle and shop. */
s32 func_002BD3B0(void) {
    return jtbl_004152E0[g_script_data.args[0]]();
}

/* Stores the battle round minus 1 in g_layer2d unit 0x20 + code[2] and marks it for redraw (dirty
 * bits 0-1); code[2] is read at a fixed offset from the script start, not at the read position. */
#ifdef NON_MATCHING
s32 script_op_4152E0_0(void) {
    Layer2DUnit *unit = g_layer2d->units[(u16)(g_script_data.code[2] + 0x20)];
    if (unit != NULL ? true : false) {
        unit->record = g_battle_state.vars.round - 1;
        unit->dirty |= 3;
    }
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", script_op_4152E0_0);
#endif

/* Entry 1 of jtbl_004152E0, in steps (g_script_subop): loads a card's 2D image into g_layer2d unit
 * 0x32; 1 byte, returns 0x80 while loading.
 * - 0: picks the card by code[2] (a fixed offset, as script_op_4152E0_0 reads): 0-1 and 8 from
 *   the battle state's records at 0x2D8 and 0x19E, 3 an actor's info id, 4 D_005051A8, 5 the
 *   cursor's g_shop_card_list item, 6, 7 and 9 the cursor's g_part_list entry divided by 5 (five
 *   parts per card), 10 the cursor index D_004934D2, 11 actor_cell_rule_result on
 *   g_current_actor, any other the current actor's card; card 0x115 adds its player's
 *   g_player_element (side by owner bit 0);
 *   frees unit 0x32 and starts reading entry `card` of archive 7 (file_load_start);
 * - 1-2: once read (file_load_done), makes unit 0x32 from it with key 0x70000 | card
 *   (layer2d_unit_create) and frees the data; 3 steps over the byte (returns 1). The loader at 0x2F8650
 *   reads the same archive 7 entries into units 0x34-0x43. */
INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", script_op_card_image_load);

/* Entry 2 of jtbl_004152E0, in steps: loads an image of the second card set of archive 7
 * (D_FACE.BIN entries 0x200 + card) into g_layer2d unit 0x2A + the owner byte (info + 4) of
 * g_current_actor (code[2] bit 0x80 set) or of D_00505220 (the attack preview's target); returns
 * 0x80 while loading.
 * - 0: the entry is code[3..4], or for 0xFFFF the actor's card + 0x200 (card 0x115 adds its
 *   player's g_player_element); when the unit exists and D_004935C8[owner] already holds that
 *   entry it only steps over the operands, else it frees the unit and starts the read
 *   (file_load_start);
 * - 1-2: once read, makes the unit with key 0x70000 | entry (layer2d_unit_create), frees the data;
 * - 3: keeps the entry in D_004935C8[owner] and steps over the operands.
 * Not named: what picture the second set holds next to the first is open (handbook). */
#ifdef NON_MATCHING
s32 script_op_4152E0_2(void) {
    u8 *op = g_script_data.code + 2;
    u8 owner = g_script_data.regs[1].b;
    u16 entry = g_script_data.regs[2].hu;
    s32 handle = g_script_data.regs[0].w;

    switch (g_script_data.step) {
    case 0: {
        s32 current = op[0] & 0x80;
        Actor *actor;

        if (current) {
            actor = &g_board_actors[g_current_actor];
            owner = actor->info->owner;
        } else {
            actor = &g_board_actors[D_00505220];
            owner = actor->info->owner;
        }
        entry = (op[2] << 8) | op[1];
        if (entry == 0xFFFF) {
            u16 card;

            if (current) {
                actor = &g_board_actors[g_current_actor];
                card = actor->info->id;
            } else {
                actor = &g_board_actors[D_00505220];
                card = actor->info->id;
            }
            entry = card + 0x200;
            if (card == 0x115) {
                entry += g_player_element[(owner & 1) * 0x54];
            }
        }
        if (g_layer2d->units[owner + 0x2A] != NULL ? true : false) {
            if (entry == D_004935C8[owner]) {
                g_script_data.pos += 3;
                return 1;
            }
            layer2d_unit_free(g_layer2d, owner + 0x2A);
        }
        handle = file_load_start(0, 7, entry);
        g_script_data.regs[0].w = handle;
        g_script_data.regs[1].w = owner;
        g_script_data.regs[2].w = entry;
        g_script_data.step++;
    }
    case 1:
        if (!file_load_done(handle)) {
            break;
        }
        g_script_data.step++;
    case 2: {
        u8 *data = file_load_take(handle);
        s32 key = entry | 0x70000;

        layer2d_unit_create(g_layer2d, owner + 0x2A, &key, data, 3);
        if (data != NULL) {
            ig_free_block(data);
        }
        g_script_data.step++;
        break;
    }
    case 3:
        D_004935C8[owner] = entry;
        g_script_data.pos += 3;
        return 1;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", script_op_4152E0_2);
#endif

/* Entry 3 of jtbl_004152E0, in steps: loads the image 0x200 + card of archive 7 into g_layer2d unit
 * 0x2A + code[2], the card picked by the mode byte code[3]; returns 0x80 while loading.
 * - 0: mode 0 g_selected_actor's card, 1 actor_cell_rule_result on it, 2 D_005051A8 (owner from
 *   the selected actor), 3 the g_shop_card_list item at the cursor's g_menu_list entry, 4-5 the
 *   cursor's g_part_list entry divided by 5, 6 the cursor's g_part_list entry as a card id (0xFFFF:
 *   no image, steps over the operands), 7 the cursor index D_004934D2; card 0x115 adds its player's
 *   g_player_element; then it frees the unit and starts the read (file_load_start);
 * - 1-2: once read, makes the unit with key 0x70000 | entry (layer2d_unit_create), frees the data;
 * - 3: steps over the two operand bytes (returns 1).
 * Its modes follow script_op_card_image_load, which loads the first set into unit 0x32. Not named, as
 * entry 2. */
INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", script_op_4152E0_3);

/* Calls handler g_script_data.args[0] (the sub-opcode) of jtbl_004152F0; all four of its handlers
 * are empty. */
s32 func_002BE190(void) {
    return jtbl_004152F0[g_script_data.args[0]]();
}

s32 script_op_nop_4152F0_0(void) {
    return 1;
}

s32 script_op_nop_4152F0_1(void) {
    return 1;
}

s32 script_op_nop_4152F0_2(void) {
    return 1;
}

s32 script_op_nop_4152F0_3(void) {
    return 1;
}

s32 script_op_camera(void) {
    return jtbl_00415300[g_script_data.args[0]]();
}

/* Sets camera state op[0] (camera_set_state; state 6 takes one more operand byte as its argument)
 * and, when op[1] is not 0, also stores it as the board's camera mode. */
s32 script_op_cam_set_state(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 mode = op[0];
    s32 on = op[1];
    s32 arg = 0;
    switch (mode) {
    case 6:
        g_script_data.pos += 1;
        arg = (u8)on;
        break;
    }
    if (on) {
        if (g_board != NULL) {
            g_board->cameraMode = mode;
        }
    }
    camera_set_state(mode, arg);
    g_script_data.pos += 2;
    return 1;
}

s32 script_op_nop_415300_1(void) {
    g_script_data.pos += 1;
    return 1;
}

/* Turns the camera to the board view over op[0..1] frames: target g_board_marker.pos (height 0 unless
 * board flag 0 is set), pitch 40 degrees at distance 90 (state 11) when the board's next mode is
 * 11, else 50 degrees at distance 150 (state 12). */
#ifdef NON_MATCHING
s32 script_op_cam_board_view(void) {
    UnkLayerVec4 angles;
    UnkLayerVec4 angles2;
    UnkLayerVec4 pos;
    u8 *op = g_script_data.code + g_script_data.pos;
    u16 time = (op[1] << 8) | op[0];
    g_camera->unk2C0.value = 0.0f;
    camera_set_state(11, 0);
    g_board->cameraMode = 11;
    pos.x = g_board_marker.pos.x;
    pos.y = g_board_marker.pos.y;
    pos.z = g_board_marker.pos.z;
    if (!(g_board->flags & 1)) {
        pos.y = 0.0f;
    }
    cam_move_target(g_camera, &pos, time, 4);
    if (g_board->nextCameraMode == 11) {
        angles.x = 0.698131561f;
        angles.y = -2.35619402f;
        angles.z = 0.0f;
        angles.w = 1.0f;
        xform_turn_to_angles((Anim2D *)g_camera, &angles, time, 4);
        cam_set_distance(g_camera, 90.0f, time / 10, 4);
        camera_set_state(11, 0);
        g_board->cameraMode = 11;
    } else {
        angles2.x = 0.872664452f;
        angles2.y = -2.35619402f;
        angles2.z = 0.0f;
        angles2.w = 1.0f;
        xform_turn_to_angles((Anim2D *)g_camera, &angles2, time, 4);
        cam_set_distance(g_camera, 150.0f, time / 10, 4);
        camera_set_state(12, 0);
        g_board->cameraMode = 12;
    }
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", script_op_cam_board_view);
#endif

s32 script_op_nop_415300_3(void) {
    g_script_data.pos += 1;
    return 1;
}

/* Waits (0x80) until the current camera node's animation is done (cam_anim_is_done), keeping the
 * node that was current at the first step selected. */
s32 script_op_cam_wait_anim(void) {
    if ((s32)g_script_data.step <= 0) {
        g_script_data.regs[0].w = g_camera_nodes->current;
        g_script_data.step += 1;
    } else {
        s32 index = g_script_data.regs[0].w;
        camera_nodes_select(g_camera_nodes, index);
    }
    if (cam_anim_is_done() != 0) {
        return 1;
    }
    return 0x80;
}

/* Waits (0x80) until the current camera node's animation is at most op[0..1] frames from its
 * end, then steps over the operand and returns 1.
 * First step: saves the current camera node in register 0; later steps select that node again.
 * Test: the end and position of the node's g_cam_anims entry are in nanoseconds; times
 * 3 / 12500 / 4000 turns them into 60 Hz frames. */
#ifdef NON_MATCHING
s32 script_op_camera_anim_wait_end(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    f32 limit = (u32)(u16)(op[0] | (op[1] << 8));
    f32 a;
    u16 cur;
    if ((s32)g_script_data.step <= 0) {
        g_script_data.regs[0].w = g_camera_nodes->current;
        g_script_data.step += 1;
    } else {
        s32 index = g_script_data.regs[0].w;
        camera_nodes_select(g_camera_nodes, index);
    }
    cur = g_camera_nodes->current;
    a = (f32)(g_cam_anims[cur].end * 3 / 12500) / 4000.0f;
    if (a - (f32)(g_cam_anims[cur].pos * 3 / 12500) / 4000.0f <= limit) {
        g_script_data.pos += 2;
        return 1;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", script_op_camera_anim_wait_end);
#endif

/* Loads a camera clip file (file_load_start, file_load_take, file_load_done) and passes it to
 * cam_anim_load_clips for the camera node; asm only, its operands are not read yet. */
INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", script_op_cam_load_clips);

/* Sets the camera's focus actors from code op[1] (cam_set_focus_actors) and starts clip slot op[0]
 * (cam_anim_start). */
s32 script_op_cam_anim_start(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    cam_set_focus_actors(op[1]);
    cam_anim_start(op[0]);
    g_script_data.pos += 2;
    return 1;
}

/* Script opcode (two steps): moves the board camera on to its next view, by the camera state the
 * board asks for (g_board->cameraMode, next one at 0x46); each change turns and zooms g_camera over
 * 30 frames (xform_turn_to_angles, cam_set_distance), applies the state (camera_set_state) and
 * plays sound 0x0A.
 * - Step 0, state 11 -> 12: pitch 10 degrees higher (a fixed pitch and yaw when game flag 0x491 is
 *   set and vars.unk149 is 11), distance 150.
 * - 12 -> 13, the view from above: pitch 90 degrees over the grid's centre at 2.1 times its
 *   longer side, the yaw quarter kept in game flag 0x42E; the marker mode 0 and board_top_view_enter.
 * - 13 -> 14 (then 11): pitch 40 degrees, the yaw from flag 0x42E, the cursor cell as target,
 *   distance 90, the marker mode 1, a fade animation of board 0x50 and board_top_view_leave.
 * - Step 1 waits D_004935E0 (adding g_frame_time) to 30, fading board 0x50 from 20 on in state 13;
 *   then 14 sets 11 again (and board_border_hide), 12 keeps it, and 13 hands over to
 *   script_jump_table(0, 2). */
INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", script_op_board_cam_next_view);

/* Puts the camera back into the board's saved camera mode (camera_set_state). */
s32 script_op_cam_restore_state(void) {
    if (g_board != NULL) {
        camera_set_state(g_board->cameraMode, 0);
    }
    return 1;
}

/* Frees clip slot op[0] of the current camera node's animation, or all of them when it is negative
 * (cam_anim_clear_clips). */
s32 script_op_cam_anim_clear_clips(void) {
    cam_anim_clear_clips((s8)g_script_data.code[g_script_data.pos]);
    g_script_data.pos += 1;
    return 1;
}

/* Moves the camera target to the point op[0..5] taken from the board's centre (half the grid's
 * width and height times 10 added to the low bytes of x and z) over op[6..7] frames. */
s32 script_op_cam_move_target(void) {
    UnkLayerVec4 pos;
    s32 half;
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 time = (u16)((op[7] << 8) | op[6]);
    s32 mode = (u16)((op[9] << 8) | op[8]);
    pos.x = (s16)((op[1] << 8) | (op[0] + (g_board->grids[g_board->gridIndex]->w * 10) / 2));
    pos.y = (s16)((op[3] << 8) | op[2]);
    half = (g_board->grids[g_board->gridIndex]->h * 10) / 2;
    pos.z = (s16)((op[4] + half) | (op[5] << 8));
    cam_move_target(g_camera, &pos, time, mode);
    g_script_data.pos += 10;
    return 1;
}

/* Skips its operands: 8 bytes when op[0] is not 0, else 1. Does nothing else. */
s32 script_op_nop_415300_12(void) {
    if (g_script_data.code[g_script_data.pos] != 0) {
        g_script_data.pos += 8;
    } else {
        g_script_data.pos += 1;
    }
    return 1;
}

/* Advances the script step counter by one and returns 1. */
s32 script_op_415300_13(void) {
    g_script_data.step += 1;
    return 1;
}

s32 script_op_nop_415300_14(void) {
    return 1;
}

/* Sets the camera's focus actors from code op[0] and moves the camera target to the first focus
 * entry, or the midpoint of both when there are two (origin when none), over op[1..2] frames. */
#ifdef NON_MATCHING
s32 script_op_cam_move_to_focus(void) {
    UnkLayerVec4 pos;
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 time = (u16)(op[1] | (op[2] << 8));
    s32 mode = (u16)(op[3] | (op[4] << 8));
    cam_set_focus_actors(op[0]);
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = pos.x;
    pos.w = 1.0f;
    if (g_camera->unk2C0.indices[0] != 0xFF) {
        StageEntry *entry = g_stage->entries[g_camera->unk2C0.indices[0]];
        pos.x = entry->pose.t.pos.x;
        pos.y = entry->pose.t.pos.y;
        pos.z = entry->pose.t.pos.z;
        pos.w = entry->pose.t.pos.w;
        if (g_camera->unk2C0.indices[1] != 0xFF) {
            f32 x;
            f32 y;
            f32 z;
            f32 w;
            entry = g_stage->entries[g_camera->unk2C0.indices[1]];
            x = entry->pose.t.pos.x;
            y = entry->pose.t.pos.y;
            z = entry->pose.t.pos.z;
            w = entry->pose.t.pos.w;
            pos.x += x;
            pos.y += y;
            pos.z += z;
            pos.w += w;
            pos.x *= 0.5f;
            pos.y *= 0.5f;
            pos.z *= 0.5f;
            pos.w *= 0.5f;
        }
    }
    cam_move_target_vec4(g_camera, &pos, time, mode);
    g_script_data.pos += 5;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2BB7A0", script_op_cam_move_to_focus);
#endif

/* Sets the board's camera mode to 10 (op[0] bit 7 set) or 9 and enters it with argument op[0] &
 * 0x7F (camera_set_state). */
s32 script_op_415300_16(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    if (*op & 0x80) {
        g_board->cameraMode = 10;
    } else {
        g_board->cameraMode = 9;
    }
    camera_set_state(g_board->cameraMode, *op & 0x7F);
    g_script_data.pos += 1;
    return 1;
}

/* Plays clip slot op[0] of the current camera node's animation with speed op[1..2] and flags op[3]
 * (cam_anim_play). */
s32 script_op_cam_anim_play(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    cam_anim_play(op[0], (s16)((op[2] << 8) | op[1]), op[3]);
    g_script_data.pos += 4;
    return 1;
}

s32 script_op_nop_415300_18(void) {
    return 1;
}

s32 script_op_cam_save(void) {
    s32 bits = g_script_data.code[g_script_data.pos];
    if (bits == 0xFF) {
        cam_pose_copy(&g_camera->saved, &g_camera->cur);
    } else {
        if (bits & 1) {
            CamNode *cam = g_camera;
            cam->saved.pose.t.rot.x = cam->cur.pose.t.rot.x;
            cam->saved.pose.t.rot.y = cam->cur.pose.t.rot.y;
            cam->saved.pose.t.rot.z = cam->cur.pose.t.rot.z;
            cam->saved.pose.t.rot.w = cam->cur.pose.t.rot.w;
        }
        if (bits & 2) {
            CamNode *cam = g_camera;
            cam->saved.target.x = cam->cur.target.x;
            cam->saved.target.y = cam->cur.target.y;
            cam->saved.target.z = cam->cur.target.z;
            cam->saved.target.w = cam->cur.target.w;
        }
        if (bits & 4) {
            g_camera->saved.distance = g_camera->cur.distance;
        }
    }
    g_script_data.pos += 1;
    return 1;
}
