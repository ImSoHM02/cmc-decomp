/* Actor script opcodes: entries 77-82 of the main opcode table, the actor sub-table jtbl_00415750
 * (move range display, moves and turns of the current actor, the sorted actor list, actor selection)
 * and entries 0-25 of jtbl_004157B0 (actor clones and effects, the card and item lists), plus the
 * battle actor's constructor pieces and its deleting destructor. */
#include "common.h"
#include "game/shop.h"
#include "game/script.h"
#include "game/actor.h"
#include "game/stage.h"
#include "game/battle.h"
#include "game/board.h"
#include "game/options.h"
#include "game/worldpos.h"
#include "game/card.h"
#include "game/scene.h"
#include "game/flags.h"
#include "alchemy/igMemoryPool.h"
#include "game/clock.h"
#include "game/pad.h"

/* Event-script opcode handlers (docs/game-engine.md, "Event scripts"): entries 77-82 of
 * the main table jtbl_004155F0 (moving, turning and spawning actors), the whole sub-table
 * jtbl_00415750 (moving the current actor on the board by pad, saving its transform, building and
 * walking sorted actor lists) and entries 0-25 of jtbl_004157B0 (cloning actors, the card and item
 * lists in g_menu_list with their sort key, camera clips from an actor, the attack
 * pair's saved pose). The file ends with the actor's constructors and destructor. Compiled as C++,
 * so the func_XXXXXXXX names are declared extern "C" below. */

/* Six angles in degrees (g_actor_shake_angles, the shake of script_op_actor_shake) and the two qsort
 * comparators of the actor lists (g_actor_list_compare): copied whole to the stack. */
typedef struct ShakeAngles {
    f32 v[6];
} ShakeAngles;
typedef struct ActorListCompare {
    u32 v[2];
} ActorListCompare;

extern "C" {
/* The dispatchers' handler tables. */
extern s32 (*jtbl_00415750[])(void);
extern s32 (*jtbl_004157B0[])(void);


/* A list of slots (cards, items or actors) that the list opcodes fill, sort and walk; its cursor
 * and count are in D_004934D0 (game/shop.h) and its sort key in D_004934ED. */

f32 func_0032B480(Actor *actor, s32 index);
s32 actor_effect_add(Actor *actor, u8 kind, u8 index, s8 arg3);
s32 actor_effect_remove(Actor *actor, u8 kind, u8 index);
void actor_show(u8 slot, s32 on);
s32 actor_clip_owner(StageEntry *entry);
void board_move_range_show(u8 slot);
void func_0014F780(void *p);
IntList *__dt__7IntListFv(void *list, s32 flags);

void xform_get_rotation_matrix(Actor *actor, igMatrix44f *m);
void func_001DD370(igVec4f *dst, igVec4f *src, igMatrix44f *m);
void xform_move_by(Actor *actor, igVec4f *pos, u16 time, s32 mode);
void board_set_flags(Board *board, s32 arg1, s32 arg2);
void scene_attrset_add_node(Scene *scene, s32 kind, igObject *object);
void scene_attrset_remove_node(Scene *scene, s32 kind, igObject *object);
s32 stage_entry_create(Stage *stage, s32 slot, s32 owner, s32 arg3, s32 arg4, s32 arg5, u32 flags);
s32 actor_find_free(s32 start);
u32 scene_is_built(StageEntry *entry);
u8 actor_spawn(u8 slot, s32 entryIndex, s32 flags);
s32 actor_set_clip(StageEntry *entry, s32 anim);
void actor_play_clip_object(Actor *actor, s32 slot, s32 index, s32 rangeEnd, s32 mode, f32 start, f32 endFallback, f32 value90, f32 end);
void actor_set_card(Actor *actor, s32 arg1, s32 arg2);

extern ShakeAngles g_actor_shake_angles;
extern u8 D_005098F1;
extern u8 D_005098F2;
s32 func_0032D6E0(void);
s32 actor_step_to_free_cell(u8 slot, f32 range);
s32 script_jump_switch(s32 n);
extern u16 D_00486652;
void func_0032D640(u8 cell, f32 *pos, f32 angle);
s32 board_cursor_mark_actor(void);
CamNode *camera_nodes_get(CamNodes *slots, s32 index);
IntList *__ct__7IntListFv(void *list);
void actor_add_tile_bonus(Actor *actor, u8 arg1, s32 arg2);
void actor_add_cell_bonus_at(Actor *actor, s32 arg1, u8 x, u8 z, s32 arg4);
void sort_alloc(u16 count);
void sort_add(u8 slot, u16 a, u16 b, u8 c);
void sort_run(s32 a, s32 b, s32 c);
void sort_read_u8(u8 *list);
void sort_free(void);
extern u8 *g_spawn_file;
extern s32 g_spawn_index;
extern s32 g_spawn_entry;
extern igVec4f g_attack_saved_pos[2];
extern igVec4f g_attack_saved_scale[2];
extern igVec3f g_attack_saved_angles[2];
extern s8 D_004937F0;
extern s8 D_00493820;
extern s8 D_00493848;
void board_cell_from_pos(CellPos *out, void *pos);
s32 file_load_start(s32 a, s32 b, s32 c);
s32 file_load_done(s32 handle);
u8 *file_load_take(s32 index);
s32 stage_entry_create_data(Stage *stage, s32 slot, s32 owner, u32 flags, void *data, s32 size);
void __construct_array(void *array, void *ctor, void *dtor, u32 size, u32 count);
void xform_scale_to(void *pose, void *scale, s32 time, s32 mode);
extern ActorListCompare g_actor_list_compare;
extern Pads g_pads;
extern Pad D_004866A8; /* g_pads.pads[1] */
u8 *actor_id_table(Actor *actor, s32 kind);
s32 actor_find_by_owner(s32 owner, s32 start);
s32 actor_in_attack(Actor *actor);
s32 actor_is_visible(Actor *actor);
s32 script_vars_alloc(u8 slot, s32 size);
void *memset(void *dst, s32 value, u32 size);
void qsort(void *base, u32 count, u32 size, u32 compare);
s32 stage_find_id(Stage *stage, s32 id, s32 start);
u32 stage_find_clip(Stage *stage, s32 owner);
s32 rand_n(s32 range);
void entry_set_flags(StageEntry *entry, s32 arg1, s32 arg2);
void entry_show(StageEntry *entry, s32 on);
void func_0033BB80(StageEntry *entry);
void *xform_move_to(void *a, void *b, s32 c, s32 d);
void xform_move_from_to(void *obj, igVec3f *from, igVec3f *to, s32 time, s32 mode);
igVec4f *board_point_at(igVec4f *out, igVec3f *pos);
igVec4f *xform_get_angles(void *pose);
void xform_turn_to_angles(void *pose, f32 *angles, s32 time, s32 mode);
void pad_vibrate(Pad *obj, s32 index, s64 delay, s32 value);
s32 actor_card_variant_id(Actor *actor, s32 id);
s32 actor_element_variant_id(Actor *actor, u16 id);
s32 cam_anim_set_clip(s32 a, s32 b, s32 c, s32 d);
s32 cam_anim_clear_clips(s32 a);
void camera_set_state(s32 a, s32 b);

s32 script_op_nop_4155F0_78(void);
s32 script_op_actor_move_local(void);
s32 script_op_move_range_fade_out(void);
s32 script_op_actor_clone(void);
s32 script_op_actor_read_card(void);
s32 script_op_nop_4155F0_80(void);
s32 func_002D2A80(void);
s32 script_op_move_range_fade_in(void);
s32 script_op_actor_set_bobbing(void);
s32 script_op_nop_415750_9(void);
s32 script_op_nop_415750_10(void);
s32 script_op_nop_415750_11(void);
s32 script_op_nop_415750_12(void);
s32 script_op_nop_415750_13(void);
s32 script_op_actor_save_transform(void);
s32 actor_list_cmp_slot(u8 *a, u8 *b);
s32 script_op_actor_list_next(void);
s32 script_op_actor_list_end(void);
s32 script_op_actor_select(void);
s32 script_op_actor_select_find(void);
s32 func_002D57C0(void);
s32 script_op_actor_effect(void);
s32 script_op_actor_code_resolve(void);
s32 script_op_nop_4157B0_6(void);
s32 script_op_actor_read_clip(void);
void *actor_delete(void *object, s32 flags);
void *__ct__9ActorBaseFv(u8 *object);
void *__ct__4Vec4Fv(void *object);
void *__ct__10UnkFloat12Fv(void *object);
u8 *__ct__12UnkPlacementFv(u8 *object);
s32 script_op_card_list_show(void);
s32 script_op_list_sort_key_step(void);
void *__ct__7igVec3fFv(void *object);

s32 script_op_actor_turn(void); s32 script_op_actor_view_angle(void); s32 script_op_actors_spawn_from_file(void);
s32 script_op_415750_2(void); s32 script_op_actor_move_to_cell(void); s32 script_op_actor_turn_by_pad(void);
s32 script_op_actor_copy_transform(void); s32 script_op_actor_raise_over_cell(void); s32 script_op_actor_lower_to_cell(void); s32 script_op_actor_move_pad_choice(void);
s32 script_op_actor_list_sort(void); s32 actor_list_cmp_camera_distance(u8 *a, u8 *b); s32 script_op_slot_list_nearest(void);
s32 script_op_actor_select_next_other(void); s32 script_op_cam_anim_from_actor(void); s32 script_op_actor_entry_set_id(void); s32 script_op_actor_shake(void);
s32 script_op_actor_second_entry_show(void); s32 script_op_actors_move_onto_board(void); s32 script_op_parts_reset_starting_set(void); s32 script_op_card_list_sort(void);
s32 script_op_card_list_pick(void); s32 script_op_actor_place_at_cursor(void); s32 script_op_actor_card_reload(void); s32 script_op_jump_no_unplaced_cards(void);
s32 script_op_item_list_sort(void); s32 script_op_item_list_toggle(void); s32 script_op_battle_cards_from_items(void);
s32 script_op_actor_add_card_model(void); s32 script_op_jump_no_items_selected(void); s32 script_op_attack_pose_save(void);

}

/* Moves actor op[1] by the s16 offset op[2..7], turned into the actor's own frame (its matrix from
 * xform_get_rotation_matrix), over time op[8..9] with mode op[10..13] (xform_move_by). Returns 1. */
#ifdef NON_MATCHING
s32 script_op_actor_move_local(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 code = op[1];
    igMatrix44f m;
    u16 time = (op[9] << 8) | op[8];
    s32 flags = op[10] | (op[11] << 8) | (op[12] << 16) | (op[13] << 24);
    Actor *actor = &g_board_actors[(u8)actor_resolve_code(code, 0)];
    igVec4f pos;

    pos.x = (s16)((op[3] << 8) | op[2]);
    pos.y = (s16)((op[5] << 8) | op[4]);
    pos.z = (s16)((op[7] << 8) | op[6]);
    pos.w = 1.0f;
    xform_get_rotation_matrix(actor, &m);
    func_001DD370(&pos, &pos, &m);
    xform_move_by(actor, &pos, time, flags);
    g_script_data.pos += 14;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", script_op_actor_move_local);
#endif

/* Does nothing but step over a one-byte operand. Returns 1. */
s32 script_op_nop_4155F0_78(void) {
    g_script_data.pos += 1;
    return 1;
}

/* Turns actor op[0] to the angle op[1..2] / 1000; with op[3..4] zero the angle is relative to
 * its stage entry's rotation and wrapped into [-pi, pi]. */
#ifdef NON_MATCHING
s32 script_op_actor_turn(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 absolute = (u16)(op[4] << 8 | op[3]);
    s32 index = actor_resolve_code(op[0], 0);
    Actor *actor = &g_board_actors[index];
    StageEntry *entry = g_stage->entries[actor->entry];
    f32 angle = (s16)(op[2] << 8 | op[1]) / 1000.0f;

    if (absolute == 0) {
        angle += entry->pose.t.rot.y;
        while (angle < -3.141592f) {
            angle += 6.283184f;
        }
        while (angle > 3.141592f) {
            angle -= 6.283184f;
        }
    }
    func_0032D640(index, &actor->cur.pos.x, angle);
    g_script_data.pos += 7;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", script_op_actor_turn);
#endif

/* Empty handler: returns 1 without moving the script position. */
s32 script_op_nop_4155F0_80(void) {
    return 1;
}

/* Reads an angle of actor op[0]: mode op[1] 2 stores 1000 * func_0032B480(actor, op[2]) (the actor's
 * heading seen from camera node op[2]), wrapped into [0, 2pi), in g_script_vars[8]; modes 0 and 1 do nothing. */
#ifdef NON_MATCHING
s32 script_op_actor_view_angle(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    Actor *actor = &g_board_actors[actor_resolve_code(op[0], 0)];

    switch (op[1]) {
    case 0:
        break;
    case 1:
        break;
    case 2: {
        f32 angle = func_0032B480(actor, op[2]);

        while (angle < 0.0f) {
            angle += 6.283184f;
        }
        g_script_vars[8] = (s32)(1000.0f * angle);
    } break;
    }
    g_script_data.pos += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", script_op_actor_view_angle);
#endif

/* Over several steps, loads the file (kind op[4], id op[5..6], or registers 0-2 when both are all ones)
 * and for each record n in it creates a stage entry and spawns actor op[2] + n on it (flags op[3]).
 * Returns 0x81 when the records end, 0x80 while working. */
#ifdef NON_MATCHING
s32 script_op_actors_spawn_from_file(void) {
    u8 *op = g_script_data.code;
    u8 flags = op[3];
    u8 kind = op[4];
    s32 id = (u16)((op[6] << 8) | op[5]);
    u8 base = op[2];

    if (kind == 0xFF && (u16)id == 0xFFFF) {
        kind = g_script_data.regs[0].w;
        id = (u16)g_script_data.regs[1].w;
        flags = g_script_data.regs[2].w;
    }
    switch (g_script_data.step) {
    case 0:
        g_script_data.regs[7].w = file_load_start(0, kind, id);
        g_script_data.step++;
    case 1:
        if (file_load_done(g_script_data.regs[7].w) == 0) {
            break;
        }
        g_spawn_index = 0;
        g_spawn_file = file_load_take(g_script_data.regs[7].w);
        g_script_data.step++;
    case 2: {
        u8 *entry = g_spawn_file + g_spawn_index * 4;
        u8 *start = entry + (entry[0] | (entry[1] << 8) | (entry[2] << 16) | (entry[3] << 24));
        s32 next = entry[4] | (entry[5] << 8) | (entry[6] << 16) | (entry[7] << 24);
        u8 *end = entry + next + 4;

        if (next == 0) {
            if (g_spawn_file != NULL) {
                func_0014F610(g_spawn_file);
            }
            g_script_data.pos += 5;
            return 0x81;
        }
        if (start == end) {
            g_script_data.step++;
        } else {
            g_spawn_entry = stage_entry_create_data(g_stage, -1, ((u16)id | ((g_spawn_index << 24) | (kind << 16))) & 0x7FFFFFFF, 0x20000000, start, end - start);
            g_script_data.step++;
        }
    } break;
    case 3:
        if (scene_is_built(g_stage->entries[g_spawn_entry]) != 0) {
            actor_spawn(base + g_spawn_index, g_spawn_entry, flags);
            actor_set_clip(g_stage->entries[g_spawn_entry], 6);
            actor_set_clip(g_stage->entries[g_spawn_entry], -1);
            actor_play_clip_object(&g_board_actors[base + g_spawn_index], 0, 0, 0, 0, 0.0f, -1.0f, 0.0f, -1.0f);
            g_script_data.step = 2;
            g_spawn_index++;
        }
        break;
    default:
        return 0x80;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", script_op_actors_spawn_from_file);
#endif

/* Dispatches sub-opcode g_script_subop through jtbl_00415750 (22 handlers, all in this file). */
s32 func_002D2A80(void) {
    return jtbl_00415750[g_script_data.args[0]]();
}

/* Unless the current actor's kind is 3 (then it sets flag 0x493), calls board_move_range_show for it and raises
 * g_board->highlightAlpha from 0 to 255 at 32 per second. Returns 1 when done, 0x80 while rising. */
#ifdef NON_MATCHING
s32 script_op_move_range_fade_in(void) {
    switch (g_script_data.step) {
    case 0: {
        Actor *actor = &g_board_actors[g_actor_selection.current];

        if (actor->info->fields11b.kind == 3) {
            flag_set(0x493);
            return 1;
        }
        board_move_range_show(g_actor_selection.current);
        g_board->highlightAlpha = 0.0f;
        g_script_data.step++;
        break;
    }
    case 1:
        g_board->highlightAlpha += 32.0f * g_frame_time;
        if (!(g_board->highlightAlpha < 255.0f)) {
            g_board->highlightAlpha = 255.0f;
            return 1;
        }
        break;
    default:
        break;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", script_op_move_range_fade_in);
#endif

/* Counterpart of script_op_move_range_fade_in: lowers g_board->highlightAlpha to 0, then removes the board's two scene
 * nodes refC0 and refB8 (script_op_board_new_ref builds refB8 with board_attack_highlight_build) and calls
 * board_set_flags(12, 0). Returns 0x80 until done. */
#ifdef NON_MATCHING
s32 script_op_move_range_fade_out(void) {
    switch (g_script_data.step) {
    case 0: {
        Actor *actor = &g_board_actors[g_actor_selection.current];

        if (actor->info->fields11b.kind == 3) {
            return 1;
        }
        g_board->highlightAlpha -= 32.0f * g_frame_time;
        if (g_board->highlightAlpha <= 0.0f) {
            g_board->highlightAlpha = 0.0f;
            g_script_data.step++;
        }
        g_script_data.step++;
        break;
    }
    case 1: {
        Board *board;

        if (g_board->moveRangeHighlight != NULL) {
            scene_attrset_remove_node(g_scene, 9, g_board->moveRangeHighlight);
            board = g_board;
            board->moveRangeHighlight = NULL;
        }
        if (g_board->attackRangeHighlight != NULL) {
            scene_attrset_remove_node(g_scene, 9, g_board->attackRangeHighlight);
            board = g_board;
            board->attackRangeHighlight = NULL;
        }
        board_set_flags(g_board, 12, 0);
        return 1;
    }
    default:
        break;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", script_op_move_range_fade_out);
#endif

/* Tests the board cell g_board_marker.cell (op[0] 0) or D_005098F1/D_005098F2 against the current actor's
 * cell; steps over three bytes when the test passes, else jumps (script_jump_table(0, 3)). */
#ifdef NON_MATCHING
s32 script_op_415750_2(void) {
    u8 first = g_script_data.code[g_script_data.pos] != 0 ? 0 : 1;
    Actor *actor;

    if (first) {
        BoardCell *cell = &g_board->cells[g_board_marker.cell.x + g_board_marker.cell.z * g_board->grids[g_board->gridIndex]->w];

        if ((cell->flags & 1) && !(cell->bits.bit0)) {
            g_script_data.pos += 3;
            return 1;
        }
        actor = &g_board_actors[g_actor_selection.current];
        if (actor->info->fields11b.kind == 3 && g_board_marker.cell.x == (s32)(actor->cur.pos.x / 10.0f) && g_board_marker.cell.z == (s32)(actor->cur.pos.z / 10.0f)) {
            g_script_data.pos += 3;
            return 1;
        }
    } else {
        actor = &g_board_actors[g_actor_selection.current];
        if (D_005098F1 != (u16)(actor->cur.pos.x / 10.0f) || D_005098F2 != (u16)(actor->cur.pos.z / 10.0f)) {
            g_script_data.pos += 3;
            return 1;
        }
    }
    return script_jump_table(0, 3);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", script_op_415750_2);
#endif

/* Script opcode, run in steps: moves the current actor (g_current_actor) in an arc
 * to a cell, the cursor cell when its operand byte is 0, else the cell in D_005098F1/D_005098F2;
 * at the end restores the camera state and skips the operand (returns 0x81).
 * 0: start and target positions and cell heights; board_move_path_steep_ends fills D_00493748-D_00493760
 *   for the actor's move pattern.
 * 4: camera state 0x10, actor flag 0x4000, the landing kind from board_cell_kind; with bit 0 of
 *   D_00493748 the top of the arc is 10 above 1.25 * (start height + D_00493750).
 * 5-9: animates the height up and down (anim_start twice), the camera follows when the target is
 *   the AI's cell (cam_move_target), and the actor lands on the cell (xform_move_to).
 * 10-15: by the landing kind, stage entries along an entry chain (stage_entry_create,
 *   entry_chain_track_setup, rand_n), a sound and func_0036C180 on the cell.
 * 16: camera state back from g_board 0x46 (camera_set_state), flag 0x4000 cleared. */
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", script_op_actor_move_to_cell);

/* Turns the current actor to the next quarter turn when the buttons just pressed (D_00486652) have
 * 0x820 (-90 degrees) or 0x480 (+90). Returns 0x81. */
#ifdef NON_MATCHING
s32 script_op_actor_turn_by_pad(void) {
    s32 angle;
    Actor *actor = &g_board_actors[g_actor_selection.current];
    f32 pos[3];

    if (D_00486652 & 0x820) {
        angle = -90;
    } else if (D_00486652 & 0x480) {
        angle = 90;
    } else {
        return 0x81;
    }
    angle += (s32)(180.0f * xform_get_angles(actor)->y / 3.141592f);
    angle += angle < 0 ? -45 : 45;
    pos[0] = actor->cur.pos.x;
    pos[1] = actor->cur.pos.y;
    pos[2] = actor->cur.pos.z;
    func_0032D640(g_actor_selection.current, pos, 3.141592f * (angle - angle % 90) / 180.0f);
    board_cursor_mark_actor();
    return 0x81;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", script_op_actor_turn_by_pad);
#endif

/* For each actor op[0] names, copies one transform (op[1] high nibble: 0 cur, 1 prev, 2 saved) into
 * another (low nibble); a copy into cur also moves the actor there at once (xform_move_to). */
#ifdef NON_MATCHING
s32 script_op_actor_copy_transform(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 code = op[0];
    u8 which = op[1];
    s32 i;

    if (code == 0xFF) {
        i = 0;
    } else {
        i = actor_resolve_code(code, 0);
    }
    while (i >= 0) {
        Actor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !(actor->flags & 0x8000)) {
            Transform *src = NULL;
            Transform *dst = NULL;

            switch (which & 0xF0) {
            case 0x00:
                src = &actor->cur;
                break;
            case 0x10:
                src = &actor->prev;
                break;
            case 0x20:
                src = &actor->saved;
                break;
            }
            switch (which & 0xF) {
            case 0:
                dst = &actor->cur;
                xform_move_to(actor, actor, 0, 0);
                break;
            case 1:
                dst = &actor->prev;
                break;
            case 2:
                dst = &actor->saved;
                break;
            }
            if (src != NULL && dst != NULL) {
                dst->pos.x = src->pos.x;
                dst->pos.y = src->pos.y;
                dst->pos.z = src->pos.z;
                dst->pos.w = src->pos.w;
                dst->rot.x = src->rot.x;
                dst->rot.y = src->rot.y;
                dst->rot.z = src->rot.z;
                dst->rot.w = src->rot.w;
                dst->scale.x = src->scale.x;
                dst->scale.y = src->scale.y;
                dst->scale.z = src->scale.z;
                dst->scale.w = src->scale.w;
                dst->flags = src->flags;
            }
        }
        i++;
        if (code == 0xFF) {
            if (i >= 32) {
                break;
            }
        } else if (code >= 0x40 && code < 0x80) {
            i = actor_find_by_owner(code - 0x40, i);
        } else {
            break;
        }
    }
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", script_op_actor_copy_transform);
#endif

/* Script opcode that lifts the current actor above its cell (script_op_actor_lower_to_cell lowers it again),
 * run in steps (returns 0x80 until the last): step 0 points the camera (time 10)
 * 0.4 above 1.25 times the height of the cell under the current actor's snapped position
 * (cell_snap), keeps that cell's centre (board_cell_point) in D_00493770-D_00493778 and the
 * landing height, the centre's y plus 8, 2 or 4 for op[0] 0, 1 or 2 (else 2), in D_00493780 and
 * the actor's baseY; steps 1-3 wait; step 4 selects the actor (g_board_marker.selectedActor),
 * clears flags 0x1010 and unk200, sets 0x800, moves its y there over 0x28 frames (op[0] 2) or
 * 0x14 (xform_move_y_to), clears D_00493788, skips op[0] and returns 0x81. */
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", script_op_actor_raise_over_cell);

/* Script opcode in steps (0x80 until the last), the way back from script_op_actor_raise_over_cell: it lowers
 * the current actor onto the surface of its cell. No operands.
 * - Step 0 points the camera (cam_move_target, time 10) and keeps in D_00493798-D_004937A0 the
 *   actor's x and z with the cell's surface height, 0.4 above 1.25 times the height of the cell
 *   under the snapped position (cell_snap); it sets g_board's camera state 0x45 to 0x10
 *   (camera_set_state). Steps 1-3 wait.
 * - Step 4 selects the actor (g_board_marker.selectedActor), clears flags 0x1000 and 0x800 and moves its y to that
 *   height over 0x14 frames (xform_move_y_to); step 5 waits 30 frames of g_frame_time and then
 *   sets the y outright; step 6 restores the camera state from 0x46 and returns 0x81. */
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", script_op_actor_lower_to_cell);

/* Sets flag 0x1000 on the current actor, which makes actors_update_float bob it up and down. Returns 0x81. */
s32 script_op_actor_set_bobbing(void) {
    Actor *actor = &g_board_actors[g_actor_selection.current];

    actor->flags |= 0x1000;
    return 0x81;
}

/* Empty handler: returns 0x81. */
s32 script_op_nop_415750_9(void) {
    return 0x81;
}

/* Empty handler: returns 0x81. */
s32 script_op_nop_415750_10(void) {
    return 0x81;
}

/* Empty handler: returns 0x81. */
s32 script_op_nop_415750_11(void) {
    return 0x81;
}

/* Empty handler: returns 0x81. */
s32 script_op_nop_415750_12(void) {
    return 0x81;
}

/* Empty handler: returns 0x81. */
s32 script_op_nop_415750_13(void) {
    return 0x81;
}

/* Copies g_board_marker.selectedActor's current transform into its saved one and clears unk1F8. */
s32 script_op_actor_save_transform(void) {
    Actor *actor = &g_board_actors[g_board_marker.selectedActor];

    actor->saved.pos.x = actor->cur.pos.x;
    actor->saved.pos.y = actor->cur.pos.y;
    actor->saved.pos.z = actor->cur.pos.z;
    actor->saved.pos.w = actor->cur.pos.w;
    actor->saved.rot.x = actor->cur.rot.x;
    actor->saved.rot.y = actor->cur.rot.y;
    actor->saved.rot.z = actor->cur.rot.z;
    actor->saved.rot.w = actor->cur.rot.w;
    actor->saved.scale.x = actor->cur.scale.x;
    actor->saved.scale.y = actor->cur.scale.y;
    actor->saved.scale.z = actor->cur.scale.z;
    actor->saved.scale.w = actor->cur.scale.w;
    actor->saved.flags = actor->cur.flags;
    actor->unk1F8 = 0;
    return 1;
}

/* Pad choice while the selected actor (g_board_marker.selectedActor) is being moved; on step 0 it
 * picks a branch from the buttons just pressed (D_00486652) and jumps through
 * script_jump_switch(step - 10):
 * - 0x4000 on a cell without the occupied mark (cell bit 0): branch 0 after actor_step_to_free_cell
 *   has settled the actor, or branch 1 when its cell (position / 10) is still the saved one;
 * - 0x2000: branch 1, first starting clip 0 when no clip plays; 0x300: branch 2;
 * - func_0032D6E0 above 0 gives branch 3 and below 0 one actor_step_to_free_cell step, but that
 *   function is a stub returning -1, so branch 3 never happens. */
#ifdef NON_MATCHING
s32 script_op_actor_move_pad_choice(void) {
    Actor *actor = &g_board_actors[g_board_marker.selectedActor];

    if (g_script_data.step == 0) {
        s32 result = func_0032D6E0();

        if (result > 0) {
            g_script_data.step = 13;
        } else if (D_00486652 & 0x4000) {
            Board *board = g_board;
            Vec4 pos;

            pos.x = actor->cur.pos.x;
            pos.y = actor->cur.pos.y;
            pos.z = actor->cur.pos.z;
            pos.w = actor->cur.pos.w;
            if (!(board->cells[board_cell_index_at(board, pos)].bits.bit0)) {
                g_script_data.step = 10;
                {
                    u16 from = actor->saved.pos.x / 10.0f;

                    if (from == (u16)(actor->cur.pos.x / 10.0f)) {
                        from = actor->saved.pos.z / 10.0f;
                        if (from == (u16)(actor->cur.pos.z / 10.0f)) {
                            g_script_data.step = 11;
                        }
                    }
                }
                actor->unk1F8 = 0;
            }
        } else if (D_00486652 & 0x2000) {
            s32 idle = actor->clip.slot == 0;

            if (idle) {
                idle = actor->clip.index == 0;
            }
            if (idle) {
                actor_play_clip_object(actor, 0, 0, 0xF, 0, 0.0f, -1.0f, 0.0f, -1.0f);
            }
            g_script_data.step = 11;
        } else if (D_00486652 & 0x300) {
            g_script_data.step = 12;
        } else if (result < 0) {
            actor_step_to_free_cell(g_board_marker.selectedActor, 1.0f);
        }
    }
    switch (g_script_data.step) {
    case 10:
        if (actor_step_to_free_cell(g_board_marker.selectedActor, 1.0f) != 0) {
            return 0x80;
        }
    case 11:
    case 12:
    case 13:
        return script_jump_switch(g_script_data.step - 10);
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", script_op_actor_move_pad_choice);
#endif

/* Lists the present actors (op[0] bit 0 drops those in an attack, bit 1 keeps visible ones) in a
 * 32-byte script-vars buffer (0xFF empty) and sorts it with the comparator g_actor_list_compare[op[1]]. */
#ifdef NON_MATCHING
s32 script_op_actor_list_sort(void) {
    ActorListCompare modes;
    u8 *op;
    s32 i;
    u8 kinds;
    u8 mode;
    u8 *list;

    modes = g_actor_list_compare;
    op = g_script_data.code + g_script_data.pos;
    kinds = op[0];
    mode = op[1];
    list = (u8 *)script_vars_alloc(0, 0x20);

    memset(list, 0xFF, 0x20);
    for (i = 0; i < 32; i++) {
        Actor *actor;

        actor = &g_board_actors[i];

        if (actor->flags & 1) {
            if ((kinds & 1) && actor_in_attack(actor) != 0) {
                continue;
            }
            if ((kinds & 2) && actor_is_visible(actor) == 0) {
                continue;
            }
            list[i] = i;
        }
    }
    qsort(list, 0x20, 1, modes.v[mode]);
    g_script_vars[1] = 0;
    script_vars_switch(1);
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", script_op_actor_list_sort);
#endif

/* qsort comparator (g_actor_list_compare[0]): actor slot bytes in ascending order. */
#ifdef NON_MATCHING
s32 actor_list_cmp_slot(u8 *a, u8 *b) {
    s32 x = *a;
    s32 y = *b;

    if (x == y) {
        return 0;
    }
    return x < y ? -1 : y < x;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", actor_list_cmp_slot);
#endif

/* qsort comparator (g_actor_list_compare[1]): empty slots (0xFF) last, then actors by squared x/z distance
 * to the current camera node. */
#ifdef NON_MATCHING
s32 actor_list_cmp_camera_distance(u8 *a, u8 *b) {
    CamNode *cam = camera_nodes_get(g_camera_nodes, g_camera_nodes->current);
    f32 camX = cam->cur.target.x;
    f32 camZ = cam->cur.target.z;
    s32 slotA = *a;
    s32 slotB = *b;
    Actor *pa;
    Actor *pb;
    f32 da;
    f32 db;

    if (slotA == 0xFF && slotB == 0xFF) {
        return 0;
    }
    if (slotA != 0xFF && slotB == 0xFF) {
        return -1;
    }
    if (slotA == 0xFF && slotB != 0xFF) {
        return 1;
    }
    pa = &g_board_actors[slotA];
    pb = &g_board_actors[slotB];
    da = (pa->cur.pos.x - camX) * (pa->cur.pos.x - camX) + (pa->cur.pos.z - camZ) * (pa->cur.pos.z - camZ);
    db = (pb->cur.pos.x - camX) * (pb->cur.pos.x - camX) + (pb->cur.pos.z - camZ) * (pb->cur.pos.z - camZ);
    if (da == db) {
        return 0;
    }
    if (da < db) {
        return -1;
    }
    return da > db ? 1 : 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", actor_list_cmp_camera_distance);
#endif

/* Takes the next slot of script_op_actor_list_sort's list into g_board_marker.selectedActor; jumps (script_jump_table(0, 2))
 * at the end of the list. */
s32 script_op_actor_list_next(void) {
    script_vars_switch(-1);
    {
        s32 *regs = g_script_vars;
        u8 *data = (u8 *)regs[0];
        s32 *pos = &regs[1];
        u32 index = *pos;
        u8 value;

        if (index >= 0x20 || (value = data[index]) == 0xFF) {
            script_vars_switch(1);
            return script_jump_table(0, 2);
        }
        g_actor_selection.selected = value;
        *pos += 1;
        script_vars_switch(1);
    }
    g_script_data.pos += 2;
    return 1;
}

/* Ends a walk of script_op_actor_list_sort's list: switches the script vars back and resets the buffer. */
s32 script_op_actor_list_end(void) {
    script_vars_switch(-1);
    script_vars_reset(3);
    return 1;
}

/* Selects actor op[0] (actor_resolve_code) into g_board_marker.selectedActor. */
s32 script_op_actor_select(void) {
    g_actor_selection.selected = actor_resolve_code(g_script_data.code[g_script_data.pos], 0);
    g_script_data.pos += 1;
    return 1;
}

/* Selects the first actor of code op[0], after the selected one when op[1] is set, and jumps through
 * entry 0 when one is found, entry 1 when not. */
s32 script_op_actor_select_find(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 code = op[0];
    s32 on = op[1] != 0 ? 1 : 0;
    s32 slot;

    if (on) {
        slot = actor_resolve_code(code, g_actor_selection.selected + 1);
    } else {
        slot = actor_resolve_code(code, 0);
    }
    g_actor_selection.selected = slot;
    if (slot >= 0) {
        return script_jump_table(0, 4);
    }
    return script_jump_table(1, 4);
}

/* Works the slot list g_menu_list: op[0] 0 rewinds it, 1 takes the next slot into g_board_marker.selectedActor (jumping
 * by op[1..2] at the end), 2 sorts it by board distance (Manhattan) from actor op[1]. */
#ifdef NON_MATCHING
s32 script_op_slot_list_nearest(void) {
    u8 *op = g_script_data.code + g_script_data.pos;

    switch (op[0]) {
    case 0:
        g_script_data.pos += 1;
        D_004934D0.index = 0;
        break;
    case 1:
        if ((s32)D_004934D0.index < D_004934D0.count) {
            g_actor_selection.selected = g_menu_list.entries[D_004934D0.index];
            g_script_data.pos += 3;
        } else {
            g_script_data.pos = (s16)((op[2] << 8) | op[1]);
            g_script_data.pos += 3;
        }
        D_004934D0.index++;
        break;
    case 2: {
        Actor *actor = &g_board_actors[actor_resolve_code(op[1], 0)];
        s32 i;

        for (i = 0; i < D_004934D0.count; i++) {
            s32 best = 10000;
            s32 found = -1;
            s32 j;

            for (j = i; j < D_004934D0.count; j++) {
                Actor *other = &g_board_actors[g_menu_list.entries[j]];

                if (actor != other) {
                    CellPos a;
                    CellPos b;
                    CellPos c;
                    CellPos d;
                    s32 dx;
                    s32 dz;
                    s32 dist;

                    board_cell_from_pos(&a, actor);
                    board_cell_from_pos(&b, other);
                    dx = a.x - b.x;
                    board_cell_from_pos(&c, actor);
                    board_cell_from_pos(&d, other);
                    dz = c.z - d.z;
                    if (dx < 0) {
                        dx = -dx;
                    }
                    if (dz < 0) {
                        dz = -dz;
                    }
                    dist = dx + dz;
                    if (dist < best) {
                        best = dist;
                        found = j;
                    }
                }
            }
            if (found >= 0) {
                u8 swap = g_menu_list.entries[i];

                g_menu_list.entries[i] = g_menu_list.entries[found];
                g_menu_list.entries[found] = swap;
            }
        }
        g_script_data.pos += 2;
    } break;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", script_op_slot_list_nearest);
#endif

/* Dispatches sub-opcode g_script_subop through jtbl_004157B0 (this file has entries 0-25; the table goes
 * on into game_2D9980). */
s32 func_002D57C0(void) {
    return jtbl_004157B0[g_script_data.args[0]]();
}

/* Over two steps, creates a stage entry with actor op[5]'s model and spawns a new actor on it (slot
 * op[2], or the first free one) with that actor's card, attack index and pose; op[3] is the copy's owner byte. */
#ifdef NON_MATCHING
s32 script_op_actor_clone(void) {
    u8 *op;
    s32 clip;
    s32 slot;
    s32 copyOwner;
    s32 param;
    s32 srcSlot;
    Actor *src;
    StageEntry *entry;
    s32 id;
    s32 unit;

    op = g_script_data.code;
    clip = g_script_data.regs[0].w;
    slot = op[2];
    copyOwner = op[3];
    param = g_script_data.regs[1].w;
    srcSlot = (u8)actor_resolve_code(op[5], 0);
    src = &g_board_actors[srcSlot];
    entry = g_stage->entries[src->entry];
    id = actor_clip_owner(entry) & 0xFFFF;
    unit = actor_clip_owner(entry);

    switch (g_script_data.step) {
    case 0:
        clip = stage_entry_create(g_stage, -1, unit, -2, 0, 0, 0);
        g_script_data.step++;
        break;
    case 1:
        if (scene_is_built(g_stage->entries[clip]) != 0) {
            Actor *dst;
            s32 made;

            if ((u8)slot == 0xFF) {
                slot = (u8)actor_find_free(0);
            }
            made = (u8)actor_spawn(slot, clip, src->info->owner);
            dst = &g_board_actors[made];
            dst->owner = (u8)copyOwner;
            dst->unk1FA = (u8)srcSlot;
            actor_set_clip(g_stage->entries[clip], 6);
            actor_set_clip(g_stage->entries[clip], -1);
            actor_play_clip_object(dst, 0, 0, 0, 0, 0.0f, -1.0f, 0.0f, -1.0f);
            dst->nextClip.slot = 0;
            dst->nextClip.index = 0;
            g_battle_state.cards[(u8)made].unk8 = id;
            actor_set_card(dst, made, 1);
            dst->attackIndex = src->attackIndex;
            UnkActor_copyPose(dst, src);
            dst->info->fields11b.kind = g_board_actors[(u8)srcSlot].info->fields11b.kind;
            g_script_data.pos += 4;
            return 1;
        }
        break;
    }
    g_script_data.regs[0].w = clip;
    g_script_data.regs[1].w = param;
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", script_op_actor_clone);
#endif

/* Selects the next shown actor after g_board_marker.selectedActor (from 0 when op[0] is set), skipping the current
 * actor or the attack's attacker and target as flags 0x49A, 0x481 and 0x4A3 say; jumps when none is left. */
#ifdef NON_MATCHING
s32 script_op_actor_select_next_other(void) {
    s32 i;

    if (g_script_data.code[g_script_data.pos] != 0) {
        i = 0;
    } else {
        i = g_actor_selection.selected + 1;
    }
    for (; i < 32; i++) {
        Actor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && (actor->flags & 2)) {
            if (flag_test(0x49A) != 0) {
                if (i == g_actor_selection.current) {
                    continue;
                }
            } else if (flag_test(0x481) != 0) {
                if (flag_test(0x4A3) != 0) {
                    if (actor == g_attack.attacker || actor == g_attack.target) {
                        continue;
                    }
                } else if (actor == g_attack.attacker) {
                    continue;
                }
            } else if (actor == g_attack.attacker || actor == g_attack.target) {
                continue;
            }
            g_actor_selection.selected = i;
            g_script_data.pos += 3;
            return 1;
        }
    }
    return script_jump_table(0, 3);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", script_op_actor_select_next_other);
#endif

/* Gives camera-animation slot op[3] a clip from actor op[0]'s entry list (kind op[1], index op[2],
 * a random entry of the chain when op[4] < 0); op[4] 0 clears the slot's clips instead. */
#ifdef NON_MATCHING
s32 script_op_cam_anim_from_actor(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s8 on = op[4];
    u8 kind = op[1];
    u8 index = op[2];
    u8 target = op[3];
    Clip *clip = NULL;

    if (on != 0) {
        Actor *actor = &g_board_actors[(u8)actor_resolve_code(op[0], 0)];

        if (kind & 0x80) {
            clip = (Clip *)actor->unk108[kind & 0x7F];
        } else {
            u8 *list = actor_id_table(actor, kind);
            s32 entryIndex;

            if (kind == 0) {
                entryIndex = list[0];
            } else {
                entryIndex = list[index];
            }
            if ((u8)entryIndex != 0xFF) {
                StageEntry *entry = g_stage->entries[(u8)entryIndex];

                if (on < 0) {
                    StageEntry *next = entry->next;
                    s32 count = 0;
                    s32 pick;

                    while (next != NULL) {
                        next = next->next;
                        count++;
                    }
                    pick = rand_n(count + 1);
                    while (entry != NULL && pick-- != 0) {
                        entry = entry->next;
                    }
                    if (pick > 0) {
                        entry = NULL;
                    }
                }
                index = 0;
                clip = &g_stage->clips[entry->clip];
            }
        }
        if (clip != NULL) {
            cam_anim_set_clip(target, stage_find_clip(g_stage, clip->owner), index, 1);
        }
    } else {
        cam_anim_clear_clips(target);
        camera_set_state(0, 0);
    }
    g_script_data.pos += 5;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", script_op_cam_anim_from_actor);
#endif

/* Adds (op[4] set) or removes effect (op[1], op[2]) on actor op[0] (actor_effect_add, actor_effect_remove). */
s32 script_op_actor_effect(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 code = op[0];
    s32 kind = op[1];
    s32 index = op[2];
    s8 arg = op[3];
    s32 on = op[4] != 0 ? 1 : 0;
    Actor *actor = &g_board_actors[(u8)actor_resolve_code(code, 0)];

    if ((u8)on) {
        actor_effect_add(actor, kind, index, arg);
    } else {
        actor_effect_remove(actor, kind, index);
    }
    g_script_data.pos += 5;
    return 1;
}

/* With op[4] set, gives id op[3] to a new copy of entry op[2] of actor op[0]'s list kind op[1] (under flag
 * 0x4AC the entry itself, flagged 0x01000000); with op[4] 0, clears id op[3] from the entry that has it. */
s32 script_op_actor_entry_set_id(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 code = op[0];
    u8 kind = op[1];
    u8 index = op[2];
    u8 value = op[3];
    u8 on = op[4] != 0 ? 1 : 0;

    if (on) {
        switch (g_script_data.step) {
        case 0: {
            s32 entryIndex = actor_id_table(&g_board_actors[(u8)actor_resolve_code(code, 0)], kind)[index];

            if (entryIndex != 0xFF) {
                if (flag_test(0x4AC) == 0) {
                    entryIndex = stage_entry_create(g_stage, -1, actor_clip_owner(g_stage->entries[entryIndex]), -2, 0, 0, 0x20000000);
                } else {
                    entry_set_flags(g_stage->entries[entryIndex], 0x01000000, 1);
                }
            }
            if (entryIndex == 0xFF) {
                g_script_data.pos += 5;
                return 1;
            }
            g_script_data.regs[7].w = entryIndex;
            g_script_data.step++;
        }
        case 1: {
            StageEntry *entry = g_stage->entries[g_script_data.regs[7].w];

            if (scene_is_built(entry) != 0) {
                entry->id = value;
                func_0033BB80(entry);
                g_script_data.pos += 5;
                return 1;
            }
        } break;
        }
        return 0x80;
    } else {
        s32 slot = stage_find_id(g_stage, value, 0);

        if (slot >= 0) {
            g_stage->entries[slot]->id = 0xFFFF;
        }
        g_script_data.pos += 5;
        return 1;
    }
}

/* Resolves actor code op[0] and drops the result (only actor_resolve_code's side effects remain, if any);
 * steps over two bytes. */
s32 script_op_actor_code_resolve(void) {
    actor_resolve_code(g_script_data.code[g_script_data.pos], 0);
    g_script_data.pos += 2;
    return 1;
}

/* Does nothing but step over six operand bytes. */
s32 script_op_nop_4157B0_6(void) {
    g_script_data.pos += 6;
    return 1;
}

/* Registers 0-2 = op[0], the clip owner of actor op[1]'s entry (low byte when op[0] is 10), the actor's side. */
s32 script_op_actor_read_clip(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    Actor *actor = &g_board_actors[actor_resolve_code(op[1], 0)];
    StageEntry *entry = g_stage->entries[actor->entry];

    g_script_data.regs[0].w = op[0];
    if (op[0] == 10) {
        g_script_data.regs[1].w = actor_clip_owner(entry) & 0xFF;
    } else {
        g_script_data.regs[1].w = actor_clip_owner(entry) & 0xFFFF;
    }
    g_script_data.regs[2].w = actor->info->owner;
    g_script_data.pos += 2;
    return 1;
}

/* Rolls actor op[0] through the six angles of g_actor_shake_angles, one per step, and vibrates the pad (the actor's
 * side's in a two-player game) at step 0 when vibration is on. Returns 1 after step 5. */
#ifdef NON_MATCHING
s32 script_op_actor_shake(void) {
    ShakeAngles angles;
    u8 *op;
    Actor *actor;
    f32 rot[4];
    igVec4f *pos;

    angles = g_actor_shake_angles;
    op = g_script_data.code + g_script_data.pos;
    actor = &g_board_actors[actor_resolve_code(*op, 0)];
    pos = xform_get_angles(actor);
    rot[0] = pos->x;
    rot[1] = pos->y;
    rot[2] = 3.141592f * angles.v[g_script_data.step] / 180.0f;
    rot[3] = 1.0f;
    xform_turn_to_angles(actor, rot, 0, 0);
    if (g_script_data.step == 0 && g_settings.bit2) {
        if (flag_get_number(0x445, 2) == 2) {
            if (actor->info->owner == 0) {
                pad_vibrate(&g_pads.pads[0], 0, 0x0EE6B280, 0xFF);
            } else {
                pad_vibrate(&D_004866A8, 0, 0x0EE6B280, 0xFF);
            }
        } else {
            pad_vibrate(&g_pads.pads[0], 0, 0x0EE6B280, 0xFF);
        }
    }
    if (g_script_data.step == 5) {
        g_script_data.pos++;
        return 1;
    }
    g_script_data.step++;
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", script_op_actor_shake);
#endif

/* Sets (op[0] set) or clears actor flag 0x400 on each actor op[1] names and shows or hides its entry
 * at +0x204 (entry_show), placing it on the actor when shown. */
#ifdef NON_MATCHING
s32 script_op_actor_second_entry_show(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u32 code = op[1];
    s32 i;

    if (code == 0xFF) {
        i = 0;
    } else {
        i = actor_resolve_code(code, 0);
    }
    while (i >= 0) {
        Actor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !(actor->flags & 0x8000)) {
            if (op[0] != 0) {
                if ((actor->flags & 1) && actor->unk204 >= 0) {
                    StageEntry *entry;

                    actor->flags |= 0x400;
                    entry = g_stage->entries[actor->unk204];
                    entry_show(entry, 1);
                    xform_move_to(entry, actor, 0, 0);
                }
            } else if (actor->flags & 1) {
                actor->flags &= ~0x400;
                if (actor->unk204 >= 0) {
                    entry_show(g_stage->entries[actor->unk204], 0);
                }
            }
        }
        i++;
        if (code == 0xFF) {
            if (i >= 32) {
                break;
            }
        } else if (code >= 0x40 && code < 0x80) {
            i = actor_find_by_owner(code - 0x40, i);
        } else {
            break;
        }
    }
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", script_op_actor_second_entry_show);
#endif

/* Script opcode (8 operand bytes): moves actors onto the board point under them (board_point_at)
 * when their height is 1 or more off it. Returns 1.
 * - op[0] picks the actors as other opcodes do: 0xFF all 32, 0x40-0x7F those of owner op[0] - 0x40
 *   (actor_find_by_owner), else one code (actor_resolve_code); actors not in use or frozen (0x78
 *   bits 0 and 0x8000) are skipped.
 * - op[1..2] is the time in frames, op[3..6] the move flags, op[7] a speed. A height step of 1.25,
 *   or a time of 0, moves in the given time; any other step takes time * |step| / (1.25 * op[7])
 *   frames.
 * - Going up in less than the time, the actor first holds still (xform_move_to 0.01 higher, flag
 *   0x800000) for the rest of the time and then rises (flags | 0x802000), so it ends on time;
 *   otherwise it makes one move from where it is (xform_move_from_to). */
#ifdef NON_MATCHING
s32 script_op_actors_move_onto_board(void) {
    u8 *op;
    s32 code;
    u16 time;
    u32 flags;
    u8 speed;
    s32 i;

    op = g_script_data.code + g_script_data.pos;
    time = op[2] << 8 | op[1];
    flags = op[6] << 24 | op[5] << 16 | op[4] << 8 | op[3];
    code = op[0];
    speed = op[7];

    if (code == 0xFF) {
        i = 0;
    } else {
        i = actor_resolve_code(code, 0);
    }
    while (i >= 0) {
        Actor *actor;

        actor = &g_board_actors[i];

        if ((actor->flags & 1) && !(actor->flags & 0x8000)) {
            igVec4f hold;
            igVec4f ground;
            igVec3f target;
            f32 step;

            board_point_at(&ground, (igVec3f *)&actor->cur.pos);
            target.set(ground.x, ground.y, ground.z);
            step = target.y - actor->cur.pos.y;
            if (step <= -1.0f || step >= 1.0f) {
                if (step != 1.25f && time != 0) {
                    s32 moveTime;

                    if (step < 0.0f) {
                        step *= -1.0f;
                    }
                    moveTime = (u16)(s32)(time * (step / (1.25f * speed)));
                    if (moveTime < time && target.y > actor->cur.pos.y) {
                        igVec4f dest;

                        hold.x = actor->cur.pos.x;
                        hold.y = actor->cur.pos.y;
                        hold.z = actor->cur.pos.z;
                        hold.w = actor->cur.pos.w;
                        hold.y += 0.01f;
                        xform_move_to(actor, &hold, (u16)(time - moveTime), flags | 0x800000);
                        dest.set(target.x, target.y, target.z, 1.0f);
                        xform_move_to(actor, &dest, moveTime, flags | 0x802000);
                    } else {
                        igVec3f from(*(igVec3f *)&actor->cur.pos);

                        xform_move_from_to(actor, &from, &target, moveTime, flags);
                    }
                } else {
                    igVec3f from(*(igVec3f *)&actor->cur.pos);

                    xform_move_from_to(actor, &from, &target, time, flags);
                }
            }
        }
        i++;
        if (code == 0xFF) {
            if (i >= 32) {
                break;
            }
        } else if (code >= 0x40 && code < 0x80) {
            i = actor_find_by_owner(code - 0x40, i);
        } else {
            break;
        }
    }
    g_script_data.pos += 8;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", script_op_actors_move_onto_board);
#endif

/* Resets the player's card parts and item slots and gives the starting set (returns 1).
 * Two card lists come first from the battle manager's message table (msg_get group 9, messages 9
 * and 8; u16 card ids ended by 0xFFFF). Then every item slot (state + 0x2D8) loses present and
 * flag1 and gets level 1, every card record (+0x198) level 1, every part record (+0xF08) loses
 * present, and g_money becomes 1000. With game flag 0x461 set, each card of list 8 gets all five
 * of its part records (present, kind 1, value 0, not slotted); with 0x46B set (and 0x461 clear)
 * only the first two. Each card of list 9 then has its first present, unslotted part marked
 * slotted and put in the next item slot (id, sub = part number, up to 50). With neither flag set
 * nothing is given. What the two flags stand for is open. */
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", script_op_parts_reset_starting_set);

/* Fills g_menu_list with the present card slots of the side whose turn it is (op[0] < 0x80; 0 also
 * rewinds the cursor D_004934D0) and sorts entries 1.. by the key D_004934ED, reading each card's
 * stats through a stack actor. */
#ifdef NON_MATCHING
s32 script_op_card_list_sort(void) {
    UnkTempActor temp;
    Actor *actor = (Actor *)&temp;
    u8 *op;
    u8 i;

    __ct__9ActorBaseFv((u8 *)&temp);
    __ct__7IntListFv(temp.list);
    temp.info = &temp.infoData;
    op = g_script_data.code + g_script_data.pos;
    if (*op < 0x80) {
        u8 count = 0;
        u8 end = 16;

        i = 0;
        if (g_battle_state.vars.side == 1) {
            i = 16;
            end = 32;
        }
        for (; i < end; i++) {
            if (g_battle_state.cards[i].flags & 1) {
                g_menu_list.entries[count] = i;
                count++;
            }
        }
        if (*op == 0) {
            D_004934D0.index = 0;
            D_004934D0.unk04 = 0;
        } else if (D_004934D0.index >= count) {
            D_004934D0.index = count - 1;
            if (D_004934D0.unk04 + 4 > D_004934D0.index) {
                if (D_004934D0.index >= 5) {
                    D_004934D0.unk04 = D_004934D0.index - 4;
                } else {
                    D_004934D0.unk04 = 0;
                }
            }
        }
        D_004934D0.count = count;
    }
    sort_alloc(D_004934D0.count);
    for (i = 1; i < D_004934D0.count; i++) {
        u8 slot = g_menu_list.entries[i];

        actor->info->level = g_battle_state.cards[slot].word.level;
        actor->info->owner = g_battle_state.vars.side;
        actor->info->bits10.bit3 = 0;
        actor_set_card(actor, g_battle_state.cards[slot].word.id, 0);
        actor_add_tile_bonus(actor, g_battle_state.vars.unk14E, 0);
        actor_add_cell_bonus_at(actor, 0, g_board_marker.cell.x, g_board_marker.cell.z, 0);
        switch (D_004934ED.value) {
        case 0:
            sort_add(slot, actor->value, actor->info->id, actor->info->level);
            break;
        case 1:
            sort_add(slot, actor->info->level, actor->value, actor->info->id);
            break;
        case 2:
            sort_add(slot, actor->element, actor->value, actor->info->id);
            break;
        case 3:
            sort_add(slot, actor->unk13E, actor->value, actor->info->id);
            break;
        default:
            sort_add(slot, actor->cost, actor->value, actor->info->id);
            break;
        }
    }
    switch (D_004934ED.value) {
    case 0:
        sort_run(0, 0, 1);
        break;
    case 1:
        sort_run(1, 0, 0);
        break;
    case 2:
        sort_run(0, 0, 0);
        break;
    case 3:
        sort_run(1, 0, 0);
        break;
    case 4:
    default:
        sort_run(1, 0, 0);
        break;
    }
    sort_read_u8(g_menu_list.entries + 1);
    sort_free();
    g_script_data.pos += 1;
    __dt__7IntListFv(temp.list, -1);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", script_op_card_list_sort);
#endif

/* Deleting destructor of the 0x240-byte actor (board_actors_destroy): destroys the id list at 0x210 and
 * frees the object when flags > 0. Returns the object. */
void *actor_delete(void *object, s32 flags) {
    if (object != NULL) {
        __dt__7IntListFv((u8 *)object + 0x210, -1);
        if ((s16)flags > 0) {
            func_0014F780(object);
        }
    }
    return object;
}

void *__ct__9ActorBaseFv(u8 *object) {
    __ct__12UnkPlacementFv(object);
    __ct__10UnkFloat12Fv(object + 0x80);
    __ct__10UnkFloat12Fv(object + 0xB4);
    __ct__4Vec4Fv(object + 0xE8);
    __ct__4Vec4Fv(object + 0xF8);
    func_001D9A20((igMatrix44f *)(object + 0x178));
    *(s32 *)(object + 0x1C0) = -1;
    *(s32 *)(object + 0x1B8) = 0;
    return object;
}

void *__ct__4Vec4Fv(void *object) {
    return object;
}

void *__ct__10UnkFloat12Fv(void *object) {
    return object;
}

u8 *__ct__12UnkPlacementFv(u8 *object) {
    func_001D9A20((igMatrix44f *)(object + 0x34));
    return object;
}

/* Puts the card of list entry D_004934D0.index on its actor (id 0x115 for the leader slots 0 and 16),
 * makes it the current actor and fills registers 0-3. */
#ifdef NON_MATCHING
s32 script_op_card_list_pick(void) {
    Actor *actor;
    s32 slot = g_menu_list.entries[D_004934D0.index];
    u8 owner;

    actor = &g_board_actors[slot];
    owner = slot / 16;
    g_script_data.regs[0].w = 1;
    if (slot == 0 || slot == 16) {
        actor->info->owner = owner;
        actor_set_card(actor, 0x115, 1);
        g_script_data.regs[1].w = actor_card_variant_id(actor, 0x115);
    } else {
        actor_set_card(actor, g_battle_state.cards[(u8)slot].word.id, 1);
        g_script_data.regs[1].w = actor_element_variant_id(actor, actor->info->id);
    }
    g_actor_selection.current = slot;
    g_script_data.regs[3].w = (u8)slot;
    g_script_data.regs[2].w = g_battle_state.vars.side;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", script_op_card_list_pick);
#endif

extern "C" {
extern ActorInfo *D_00503120;
}
extern "C" {
extern u8 D_004934EF;
extern u8 D_004934F0;
}

/* Colour only: op and the actor slot in swapped s0/s1 (docs/hard-functions.md). */
#ifdef NON_MATCHING
/* Places an actor on the centre of the cursor cell g_board_marker.cell at 1.25 times the cell's
 * height and turns it to its side's angle (g_battle_state.vars.unk190, swapped by bits18A.bit1)
 * through func_0032D640. op[0] & 0x7F picks the actor and the cell: 0 the card list entry
 * g_menu_list.entries[D_004934D0.index], 1 actor code op[1], 2 that actor with the cursor moved to its
 * own cell (the old cell saved in D_004934EF/D_004934F0), 3 that actor with the saved cell put
 * back. With op[0] & 0x80 the height is raised by 2 and kept in the actor's baseY. */
s32 script_op_actor_place_at_cursor(void) {
    u8 slot;
    f32 pos[3];
    s16 angle;
    u8 *op = g_script_data.code + 2;

    switch (op[0] & 0x7F) {
    case 0:
        slot = g_menu_list.entries[D_004934D0.index];
        break;
    case 1:
        slot = actor_resolve_code(op[1], 0);
        break;
    case 2: {
        Actor *actor;

        slot = actor_resolve_code(op[1], 0);
        actor = &g_board_actors[slot];
        D_004934EF = g_board_marker.cell.x;
        D_004934F0 = g_board_marker.cell.z;
        g_board_marker.cell.x = actor->cur.pos.x / 10.0f;
        g_board_marker.cell.z = actor->cur.pos.z / 10.0f;
        break;
    }
    case 3:
        slot = actor_resolve_code(op[1], 0);
        g_board_marker.cell.x = D_004934EF;
        g_board_marker.cell.z = D_004934F0;
        break;
    }
    pos[0] = g_board_marker.cell.x * 10 + 5;
    if (op[0] & 0x80) {
        Board *board = g_board;

        pos[1] = 2.0f + 1.25f * board->cells[g_board_marker.cell.x + g_board_marker.cell.z * board->grids[board->gridIndex]->w].height;
        g_board_actors[slot].baseY = pos[1];
    } else {
        Board *board = g_board;

        pos[1] = 1.25f * board->cells[g_board_marker.cell.x + g_board_marker.cell.z * board->grids[board->gridIndex]->w].height;
    }
    pos[2] = g_board_marker.cell.z * 10 + 5;
    if (slot < 0x10) {
        if (g_battle_state.vars.bits18A.bit1 == 0) {
            angle = g_battle_state.vars.unk190[0];
        } else {
            angle = g_battle_state.vars.unk190[1];
        }
    } else if (g_battle_state.vars.bits18A.bit1 == 0) {
        angle = g_battle_state.vars.unk190[1];
    } else {
        angle = g_battle_state.vars.unk190[0];
    }
    func_0032D640(slot, pos, 3.141592f * angle / 180.0f);
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", script_op_actor_place_at_cursor);
#endif

/* Resets actor op[1]'s card record bits and copies its level and exp back, then re-applies the card
 * (actor_set_card) in one of four ways chosen by op[0]. */
#ifdef NON_MATCHING
s32 script_op_actor_card_reload(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 index = (u8)actor_resolve_code(op[1], 0);
    Actor *actor = &g_board_actors[index];

    if (op[0] == 0) {
        if (index == 0 || index == 0x10) {
            g_battle_state.cards[(u8)index].word.unk6_5 = 0;
            g_battle_state.cards[(u8)index].word.flag4 = 0;
            actor->info->level = g_battle_state.cards[(u8)index].word.level;
            actor->info->exp = g_battle_state.cards[(u8)index].exp;
            actor->info->bits10.bit4 = 0;
            actor->info->bits10.bit3 = 0;
            actor->info->fields11b.kind = 0;
        } else {
            g_battle_state.cards[index].word.unk6_5 = 1;
            g_battle_state.cards[index].word.flag4 = 0;
            actor->info->level = g_battle_state.cards[index].word.level;
            actor->info->exp = g_battle_state.cards[index].exp;
            actor->info->bits10.bit4 = 0;
            actor->info->bits10.bit3 = 1;
            actor->info->fields11b.kind = 0;
        }
        actor_set_card(actor, g_battle_state.cards[(u8)index].word.id, 1);
    } else if (op[0] == 1) {
        BattleCard *card = &g_battle_state.cards[index];

        card->word.unk6_5 = 0;
        card->word.flag4 = 0;
        actor->info->level = card->word.level;
        actor->info->exp = g_battle_state.cards[index].exp;
        actor->info->bits10.bit4 = 0;
        actor->fields155.mode = 3;
        actor->info->bits10.bit3 = 0;
        actor->info->fields11b.kind = D_00503120->fields11b.kind;
        actor_set_card(actor, card->word.id, 3);
    } else if (op[0] == 2) {
        BattleCard *card = &g_battle_state.cards[index];
        s8 count = actor->info->unk15;
        u16 id;

        card->word.unk6_5 = 1;
        card->word.flag4 = 0;
        actor->info->bits10.bit4 = 0;
        actor->info->level = card->word.level;
        actor->info->exp = g_battle_state.cards[index].exp;
        actor->info->bits10.bit3 = 1;
        actor_set_card(actor, card->word.id, 1);
        id = actor->info->id;
        if (id == 0x115) {
            u8 level = actor->info->level;
            u8 step;

            if (level < 3) {
                step = 0;
            } else if (level < 6) {
                step = 1;
            } else if (level < 8) {
                step = 2;
            } else {
                step = 3;
            }
            id = step + actor->element * 4 + 0x136;
        }
        if (D_0041AB90[id].sub == 1) {
            card->word.unk6_5 = 0;
            card->word.flag4 = 0;
            actor->info->bits10.bit4 = 0;
            actor->fields155.mode = 3;
            actor->info->bits10.bit3 = 0;
            actor_set_card(actor, card->word.id, 3);
        }
        count = count - 1;
        if (count < 0) {
            count = 0;
        }
        actor->info->unk15 = count;
        actor->info->fields11b.kind = D_00503120->fields11b.kind;
    } else if (op[0] == 3) {
        BattleCard *card = &g_battle_state.cards[index];
        s8 count = actor->info->unk15;

        card->word.unk6_5 = 1;
        card->word.flag4 = 0;
        actor->info->bits10.bit4 = 0;
        actor->info->level = card->word.level;
        actor->info->exp = g_battle_state.cards[index].exp;
        actor->info->bits10.bit3 = 1;
        actor_set_card(actor, card->word.id, 1);
        actor->info->bits10.bit3 = 1;
        actor->info->unk15 = count;
        actor->info->fields11b.kind = D_00503120->fields11b.kind;
    }
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", script_op_actor_card_reload);
#endif

/* Shows the actor of the list slot under the cursor (g_menu_list.entries[D_004934D0.index]). */
s32 script_op_card_list_show(void) {
    actor_show(g_menu_list.entries[D_004934D0.index], 1);
    return 1;
}

/* Jumps by op[0..1] when the side has no present card whose actor is not on the board. */
#ifdef NON_MATCHING
s32 script_op_jump_no_unplaced_cards(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 count = 0;
    u8 i = 0;
    u8 end = 16;

    if (g_battle_state.vars.side == 1) {
        i = 16;
        end = 32;
    }
    for (; i < end; i++) {
        if (g_battle_state.cards[i].flags & 1) {
            if (!(g_board_actors[i].flags & 1)) {
                count++;
            }
        }
    }
    if (count == 0) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
    } else {
        g_script_data.pos += 2;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", script_op_jump_no_unplaced_cards);
#endif

/* Registers 0-3 = 1, actor op[0]'s card id (+0x200 for side 1), its owner | 0x80, its slot. */
s32 script_op_actor_read_card(void) {
    s32 slot = (u8)actor_resolve_code(g_script_data.code[g_script_data.pos], 0);
    Actor *actor = &g_board_actors[slot];

    g_script_data.regs[0].w = 1;
    g_script_data.regs[1].w = g_battle_state.cards[slot].word.id;
    actor->info->fields11.state = 0;
    if (slot >= 0x10) {
        g_script_data.regs[1].w += 0x200;
    }
    g_script_data.regs[2].w = actor->info->owner;
    g_script_data.regs[2].w |= 0x80;
    g_script_data.regs[3].w = slot;
    g_script_data.pos += 1;
    return 1;
}

/* script_op_card_list_sort for the 50 battle items: lists the present ones in g_menu_list and sorts them. */
#ifdef NON_MATCHING
s32 script_op_item_list_sort(void) {
    UnkTempActor temp;
    Actor *actor = (Actor *)&temp;
    s32 i;

    __ct__9ActorBaseFv((u8 *)&temp);
    __ct__7IntListFv(temp.list);
    temp.info = &temp.infoData;
    if (g_script_data.code[g_script_data.pos] < 0x80) {
        s32 count = 0;

        for (i = 0; i < 50; i++) {
            if (g_battle_state.items[i].present) {
                g_menu_list.entries[count] = i;
                count++;
            }
        }
        D_004934D0.index = 0;
        D_004934D0.unk04 = 0;
        D_004934D0.count = count;
    }
    sort_alloc(D_004934D0.count);
    for (i = 0; i < D_004934D0.count; i++) {
        u8 slot = g_menu_list.entries[i];

        actor->info->level = g_battle_state.items[slot].level;
        actor->info->owner = g_battle_state.vars.side;
        actor->info->bits10.bit3 = 0;
        actor_set_card(actor, g_battle_state.items[slot].id, 0);
        actor_add_tile_bonus(actor, g_battle_state.vars.unk14E, 0);
        switch (D_004934ED.value) {
        case 0:
            sort_add(slot, actor->value, actor->info->id, actor->info->level);
            break;
        case 1:
            sort_add(slot, actor->info->level, actor->value, actor->info->id);
            break;
        case 2:
            sort_add(slot, actor->element, actor->value, actor->info->id);
            break;
        case 3:
            sort_add(slot, actor->maxHp, actor->value, actor->info->id);
            break;
        default:
            sort_add(slot, actor->cost, actor->value, actor->info->id);
            break;
        }
    }
    switch (D_004934ED.value) {
    case 0:
        sort_run(0, 0, 1);
        break;
    case 1:
        sort_run(1, 0, 0);
        break;
    case 2:
        sort_run(0, 0, 0);
        break;
    case 3:
        sort_run(1, 0, 0);
        break;
    case 4:
    default:
        sort_run(1, 0, 0);
        break;
    }
    sort_read_u8(g_menu_list.entries);
    sort_free();
    g_script_data.pos += 1;
    __dt__7IntListFv(temp.list, -1);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", script_op_item_list_sort);
#endif

extern "C" s32 battle_side_items_value(u8 side);
/* Selects or unselects (flag1) the item under the list cursor, checking flag 0x476 and the player's
 * count and cost limits, and jumps by one of the operand offsets for each outcome. */
#ifdef NON_MATCHING
s32 script_op_item_list_toggle(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 side = g_battle_state.vars.side;
    UnkTempActor temp;
    void *list;
    Actor *actor;
    BattleItem *item;
    s32 count;
    s32 total;
    s32 i;

    __ct__9ActorBaseFv((u8 *)&temp);
    list = temp.list;
    __ct__7IntListFv(list);
    temp.info = &temp.infoData;
    item = &g_battle_state.items[g_menu_list.entries[D_004934D0.index]];
    actor = (Actor *)&temp;
    if (item->flag1) {
        item->flag1 = 0;
        g_script_data.pos += 10;
        __dt__7IntListFv(list, -1);
        return 1;
    }
    if (flag_test(0x476) == 0) {
        g_script_data.pos += (s16)((op[9] << 8) | op[8]);
        g_script_data.pos += 8;
        __dt__7IntListFv(list, -1);
        return 1;
    }
    count = 0;
    total = battle_side_items_value(side);
    actor->info->level = item->level;
    actor->info->owner = side;
    actor_set_card(actor, item->id, 1);
    total += actor->value;
    for (i = 0; i < 50; i++) {
        if (g_battle_state.items[i].present && g_battle_state.items[i].flag1) {
            count++;
        }
    }
    if (count < g_battle_state.players[side].cardLimit) {
        if (g_battle_state.players[side].valueLimit < total) {
            g_script_data.pos += (s16)((op[1] << 8) | op[0]);
            __dt__7IntListFv(list, -1);
        } else if (item->unk0_14) {
            g_script_data.pos += (s16)((op[7] << 8) | op[6]);
            g_script_data.pos += 6;
            __dt__7IntListFv(list, -1);
        } else {
            item->flag1 = 1;
            if (count + 1 == g_battle_state.players[side].cardLimit) {
                g_script_data.pos += (s16)((op[5] << 8) | op[4]);
                g_script_data.pos += 4;
                __dt__7IntListFv(list, -1);
            } else {
                g_script_data.pos += 10;
                __dt__7IntListFv(list, -1);
            }
        }
    } else {
        g_script_data.pos += (s16)((op[3] << 8) | op[2]);
        g_script_data.pos += 2;
        __dt__7IntListFv(list, -1);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", script_op_item_list_toggle);
#endif

/* Script opcode: fills the 16 battle cards of side g_battle_player (g_battle_state.cards, 0-15 or
 * 16-31) from the items selected for battle. Returns 1 and reads no operands.
 * - Clears the side's 16 records; the first becomes card 0x115, present, and in two-player play
 *   (game flag 0x445 is 2) takes the level nibble and the exp (byte 3) of the first card of the player's
 *   g_battle_state_copies entry.
 * - Then every item of the 50 (BattleItem at 0x2D8) that is present and selected (flag1, set by
 *   script_op_item_list_toggle) adds a present card in order: the item's id and level, its bits
 *   4-11 at 0x2 as the exp and the item's index as byte 4 (unk4). */
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", script_op_battle_cards_from_items);

/* Steps the list sort key D_004934ED up (op[0] 0) or down (1), wrapping over 0-4, or resets it. */
s32 script_op_list_sort_key_step(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 value;

    if (op[0] == 0) {
        value = (u8)D_004934ED.value;
        if (value < 4) {
            D_004934ED.value = value + 1;
        } else {
            D_004934ED.value = 0;
        }
    } else if (op[0] == 1) {
        value = (u8)D_004934ED.value;
        if (value > 0) {
            D_004934ED.value = value - 1;
        } else {
            D_004934ED.value = 4;
        }
    } else {
        D_004934ED.value = 0;
    }
    g_script_data.pos += 1;
    return 1;
}

extern "C" {
extern u16 g_card_model_clip;
extern s32 g_card_model_entry;
s32 stage_entry_create_short(Stage *stage, s32 slot, s32 owner, u32 flags);
s32 pose_follow(Pose *pose, StageEntry *src);
void actor_reapply_state(StageEntry *entry);
void __dt__7IntNodeFv(void *node, s32 flags);
s32 intlist_append(void *list, s32 value);
}

/* Script opcode: puts the card's model (clip 0x160-0x166 by the card's kind, +0x200 for side
 * 1) on the stage, chains it after the actor's entry and makes it follow, then sets the
 * actor's id list to the two entries. */
s32 script_op_actor_add_card_model(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    Actor *actor = &g_board_actors[actor_resolve_code(op[0], 0)];
    CardData *rec = &g_card_data[g_battle_state.cards[actor_resolve_code(op[0], 0)].word.id];
    StageEntry *leader;
    StageEntry *entry;

    if (rec->unk00 == 0) {
        g_script_data.pos++;
        return 1;
    }
    switch (g_script_data.step) {
    case 0:
        switch (rec->kind & 0x1F) {
        case 0:
        case 1:
        case 4:
            g_card_model_clip = 0x163;
            break;
        case 2:
            g_card_model_clip = 0x164;
            break;
        case 3:
            g_card_model_clip = 0x165;
            break;
        case 5:
        case 6:
        case 9:
            g_card_model_clip = 0x160;
            break;
        case 7:
            g_card_model_clip = 0x161;
            break;
        case 8:
            g_card_model_clip = 0x162;
            break;
        case 10:
        case 11:
        case 12:
        default:
            g_card_model_clip = 0x166;
            break;
        }
        if (actor->info->owner == 1) {
            g_card_model_clip += 0x200;
        }
        g_card_model_entry = stage_entry_create_short(g_stage, -1, (g_card_model_clip | 0x10000) & 0x7FFFFFFF, 0);
        g_script_data.step++;
    case 1:
        if (scene_is_built(g_stage->entries[g_card_model_entry]) != 0) {
            leader = g_stage->entryAt(actor->entry);
            entry = g_stage->entryAt(g_card_model_entry);
            if (leader->next != NULL) {
                leader->next->prev = entry;
                entry->next = leader->next;
            }
            entry->prev = leader;
            leader->next = entry;
            actor_reapply_state(g_stage->entries[g_card_model_entry]);
            entry = g_stage->entries[g_card_model_entry];
            entry->follow = pose_follow;
            entry->leader = leader;
            entry->pose.t.flags |= 3;
            __dt__7IntNodeFv(actor->list.head, 1);
            actor->list.head = NULL;
            actor->list.count = 0;
            intlist_append(&actor->list, actor_clip_owner(leader));
            intlist_append(&actor->list, actor_clip_owner(g_stage->entries[g_card_model_entry]));
            g_script_data.pos++;
            return 1;
        }
        break;
    }
    return 0x80;
}

/* Jumps by op[0..1] when none of the 50 battle items is selected (flag1). */
#ifdef NON_MATCHING
s32 script_op_jump_no_items_selected(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 count = 0;
    s32 i;

    for (i = 0; i < 50; i++) {
        if (g_battle_state.items[i].present && g_battle_state.items[i].flag1) {
            count++;
        }
    }
    if (count > 0) {
        g_script_data.pos += 2;
    } else {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", script_op_jump_no_items_selected);
#endif

/* op[0] 0 saves the attacker's and target's positions, angles and scales in g_attack_saved_pos, g_attack_saved_angles and
 * g_attack_saved_scale; otherwise it puts them back. */
#ifdef NON_MATCHING
s32 script_op_attack_pose_save(void) {
    f32 rot[4];
    f32 rot2[4];

    if (D_004937F0 == 0) {
        __construct_array(g_attack_saved_pos, (void *)__ct__4Vec4Fv, NULL, 0x10, 2);
        D_004937F0 = 1;
    }
    if (D_00493820 == 0) {
        __construct_array(g_attack_saved_scale, (void *)__ct__4Vec4Fv, NULL, 0x10, 2);
        D_00493820 = 1;
    }
    if (D_00493848 == 0) {
        __construct_array(g_attack_saved_angles, (void *)__ct__7igVec3fFv, NULL, 0xC, 2);
        D_00493848 = 1;
    }
    if (g_script_data.code[g_script_data.pos] != 0) {
        xform_move_to(g_attack.attacker, &g_attack_saved_pos[0], 0, 0);
        rot[0] = g_attack_saved_angles[0].x;
        rot[1] = g_attack_saved_angles[0].y;
        rot[2] = g_attack_saved_angles[0].z;
        rot[3] = 1.0f;
        xform_turn_to_angles(g_attack.attacker, rot, 0, 0);
        xform_scale_to(g_attack.attacker, &g_attack_saved_scale[0], 0, 0);
        xform_move_to(g_attack.target, &g_attack_saved_pos[1], 0, 0);
        rot2[0] = g_attack_saved_angles[1].x;
        rot2[1] = g_attack_saved_angles[1].y;
        rot2[2] = g_attack_saved_angles[1].z;
        rot2[3] = 1.0f;
        xform_turn_to_angles(g_attack.target, rot2, 0, 0);
        xform_scale_to(g_attack.target, &g_attack_saved_scale[1], 0, 0);
    } else {
        igVec4f *v;

        g_attack_saved_pos[0].x = g_attack.attacker->cur.pos.x;
        g_attack_saved_pos[0].y = g_attack.attacker->cur.pos.y;
        g_attack_saved_pos[0].z = g_attack.attacker->cur.pos.z;
        g_attack_saved_pos[0].w = g_attack.attacker->cur.pos.w;
        v = xform_get_angles(g_attack.attacker);
        g_attack_saved_angles[0].x = v->x;
        g_attack_saved_angles[0].y = v->y;
        g_attack_saved_angles[0].z = v->z;
        g_attack_saved_scale[0].x = g_attack.attacker->cur.scale.x;
        g_attack_saved_scale[0].y = g_attack.attacker->cur.scale.y;
        g_attack_saved_scale[0].z = g_attack.attacker->cur.scale.z;
        g_attack_saved_scale[0].w = g_attack.attacker->cur.scale.w;
        g_attack_saved_pos[1].x = g_attack.target->cur.pos.x;
        g_attack_saved_pos[1].y = g_attack.target->cur.pos.y;
        g_attack_saved_pos[1].z = g_attack.target->cur.pos.z;
        g_attack_saved_pos[1].w = g_attack.target->cur.pos.w;
        v = xform_get_angles(g_attack.target);
        g_attack_saved_angles[1].x = v->x;
        g_attack_saved_angles[1].y = v->y;
        g_attack_saved_angles[1].z = v->z;
        g_attack_saved_scale[1].x = g_attack.target->cur.scale.x;
        g_attack_saved_scale[1].y = g_attack.target->cur.scale.y;
        g_attack_saved_scale[1].z = g_attack.target->cur.scale.z;
        g_attack_saved_scale[1].w = g_attack.target->cur.scale.w;
    }
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D2310", script_op_attack_pose_save);
#endif

/* igVec3f's empty constructor emitted out of line (its name would be __ct__7igVec3fFv): the
 * __construct_array of g_attack_saved_angles here and of game_3B1960's array use this one copy. */
void *__ct__7igVec3fFv(void *object) {
    return object;
}

