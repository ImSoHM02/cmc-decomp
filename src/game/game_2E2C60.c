#include "common.h"
#include <string.h>
#include "game/script.h"
#include "game/actor.h"
#include "game/ai.h"
#include "game/battle.h"
#include "game/ranks.h"
#include "game/board.h"
#include "game/flags.h"
#include "game/stage.h"
#include "game/scene.h"
#include "game/color.h"
#include "game/clock.h"

/* Event-script opcode handlers for battles: entries 114-127 of the battle opcode's table
 * jtbl_004410D0 (dispatcher script_op_battle; the battle sound and a live-actor count), the whole
 * attack sub-table jtbl_00415E10 (dispatcher script_op_attack: setting up an attack, picking attacker
 * and target, waits and jumps on the attack's result), the AI sub-table jtbl_00415E80 (dispatcher
 * script_op_ai: the actors' AI settings, the AI's order list and the AI's turn) and two pad-test
 * gotos of the main table g_script_ops (docs/game-engine.md, "Event scripts"). Compiled as C++,
 * so the func_XXXXXXXX names are declared extern "C" below. */

/* The part of a screen sprite this unit reads: its four corner colours. */
struct Sprite {
    /* 0x00 */ char pad00[0x90];
    /* 0x90 */ ColorRGBA colors[4];
};

extern "C" {

extern s32 g_remove_effect_entry;
extern f32 g_remove_effect_timer;
s32 stage_entry_create(Stage *stage, s32 slot, s32 owner, s32, s32, s32, u32 flags);
void entry_set_flags(StageEntry *entry, u32 mask, s32 on);
void entry_show(StageEntry *entry, s32 on);
StageEntry *entry_link_next(EntryLink *link);
s32 entry_link_flags(EntryLink *link);
void entry_chain_track_setup(StageEntry *entry, s32 arg, s32 mode, f32 r, f32 g, f32 b, f32 a);
void entry_chain_set_alpha(StageEntry *entry, s32 alpha, s32 frames, s32 mode);
s32 snd_channel_play_scaled(s32 sound, f32 volume, u8 pan, u16 delay);
igVec4f *xform_get_angles(Pose *pose);
void xform_turn_to_angles(CamNode *cam, igVec4f *angles, s32 time, s32 mode);
void cam_move_target_vec4(CamNode *cam, igVec4f *target, s32 time, s32 mode);
f32 cam_set_distance(CamNode *cam, s32 time, s32 mode, f32 target);
void sprite_animate_corner_color(Sprite *sprite, s32 corner, ColorRGBA *color, s32 frames, s32 mode);
void xform_scale_to(Sprite *sprite, igVec4f *scale, s32 time, s32 mode);

extern s32 (*jtbl_00415E10[])(void);
extern s32 (*jtbl_00415E80[])(void);

extern u16 g_pad_held;
extern u32 D_004FEAA8[];
extern Actor D_00502DB0;
extern s16 D_00504090;
extern BattleAI *g_battle_ai;
extern u8 D_005097C1[];
extern u8 D_005097C2[];
extern u8 D_005097C3[];
extern u16 D_005097C4[];
extern u16 D_005097C6[];
extern u16 D_00509840;
extern u16 g_ai_order_count;
extern u16 g_ai_weight_none;
extern u16 g_ai_weight_attack;
extern u16 g_ai_weight_walk;
extern u16 g_ai_weight_effect;
extern u8 D_005098AC;
extern u8 D_005098AD;
extern u8 g_ai_exchange_actor;
extern u8 D_005098EF;
extern u8 D_005098F0;
extern u8 g_current_actor;

s32 func_0032C5C0(u16 id, s32);
s32 battle_attack_side(Actor *actor, Actor *target);
s32 func_0032DE20(s32 unused);
void actor_remove(s32 slot);
s32 ai_test_area_condition(BattleAI *ai, s32 a, s32 b, s32 c, s8 x, s8 z, s8 x2, s8 z2);
void snd_sound_play(s32 sound, s32 volume);

s32 script_op_nop_4410D0_114(void); s32 script_op_nop_4410D0_115(void); s32 script_op_nop_4410D0_116(void); s32 script_op_battle_sound_from_attacker(void);
s32 script_op_goto_if_actor_card(void); s32 script_op_battle_sound_from_attacker_alt(void); s32 script_op_nop_4410D0_120(void); s32 script_op_nop_4410D0_121(void);
s32 script_op_nop_4410D0_122(void); s32 script_op_nop_4410D0_123(void); s32 script_op_nop_4410D0_124(void); s32 script_op_nop_4410D0_125(void);
s32 script_op_nop_4410D0_126(void); s32 script_op_count_live_actors(void); s32 script_op_attack(void); s32 script_op_attack_setup(void);
s32 script_op_nop_415E10_1(void); s32 script_op_nop_415E10_2(void); s32 script_op_stall_415E10_3(void); s32 script_op_nop_415E10_4(void);
s32 script_op_nop_415E10_5(void); s32 script_op_attack_select(void); s32 script_op_attack_call_by_actor(void); s32 script_op_attack_face_actors(void);
s32 script_op_attack_show_damage(void); s32 script_op_actor_remove_effect(void); s32 script_op_attack_timer_wait(void); s32 script_op_jump_if_attack_flag0(void);
s32 script_op_stall_415E10_13(void); s32 script_op_415E10_14(void); s32 script_op_stall_415E10_15(void); s32 script_op_stall_415E10_16(void);
s32 script_op_stall_415E10_17(void); s32 script_op_stall_415E10_18(void); s32 script_op_attack_remove_actor(void); s32 script_op_stall_415E10_20(void);
s32 script_op_attack_each(void); s32 script_op_attack_switch_attr(void); s32 script_op_jump_unless_counter_damage(void); s32 script_op_nop_415E10_24(void);
s32 func_002E4CA0(void); s32 script_op_ai(void); s32 script_op_ai_turn(void); s32 script_op_ai_set_kind(void);
s32 script_op_ai_set_kind_anchor(void); s32 script_op_ai_set_kind_arg(void); s32 script_op_415E80_4(void); s32 script_op_jump_if_ai_kind(void);
s32 script_op_ai_reset(void); s32 script_op_415E80_7(void); s32 script_op_ai_pick_actor(void); s32 script_op_ai_tuning_menu(void);
s32 script_op_ai_set_level(void); s32 script_op_ai_add_order(void); s32 script_op_ai_find_on_board(void); s32 script_op_ai_find_in_cell(void);
s32 script_op_ai_find_in_rect(void); s32 script_op_ai_find_near_actor(void); s32 script_op_ai_lists_clear(void); s32 script_op_ai_list_add(void);
s32 script_op_ai_list_set_end(void); s32 script_op_nop_415E80_19(void); s32 script_op_goto_if_flag_and_pad_bit0(void); s32 script_op_goto_if_flag_and_pad_held(void);
}

/* Empty battle opcode: returns 1. */
s32 script_op_nop_4410D0_114(void) {
    return 1;
}

/* Battle opcode that only skips its one operand byte. */
s32 script_op_nop_4410D0_115(void) {
    g_script_data.pos += 1;
    return 1;
}

/* Battle opcode that only skips its two operand bytes. */
s32 script_op_nop_4410D0_116(void) {
    g_script_data.pos += 2;
    return 1;
}

/* Sets the battle sound g_battle_sound (script sound bank 0xFE) to bank 0x83, variant 0, sound 0x100 plus
 * the attacker's card id (the low 10 bits of D_00504090 under flag 0x43A, id + 0x22C under flag 0x481). */
s32 script_op_battle_sound_from_attacker(void) {
    g_battle_sound.bank = 0x83;
    g_battle_sound.variant = 0;
    if (flag_test(0x43A)) {
        g_battle_sound.sound = (D_00504090 & 0x3FF) + 0x100;
    } else {
        g_battle_sound.sound = (s16)g_attack.attacker->info->id + 0x100;
    }
    if (flag_test(0x481)) {
        g_battle_sound.sound = (s16)g_attack.attacker->info->id + 0x22C;
    }
    return 1;
}

/* Goes to op[3..4] when the card id of actor code op[0] is op[1..2]; then skips the 5 operand bytes. */
s32 script_op_goto_if_actor_card(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 index = actor_resolve_code(op[0], 0);
    s32 id = (u16)((op[2] << 8) | op[1]);
    Actor *actor = &g_board_actors[index];

    if (id == actor->info->id) {
        g_script_data.pos = (s16)((op[4] << 8) | op[3]);
    }
    g_script_data.pos += 5;
    return 1;
}

/* The same as script_op_battle_sound_from_attacker with variant 1. */
s32 script_op_battle_sound_from_attacker_alt(void) {
    g_battle_sound.bank = 0x83;
    g_battle_sound.variant = 1;
    if (flag_test(0x43A)) {
        g_battle_sound.sound = (D_00504090 & 0x3FF) + 0x100;
    } else {
        g_battle_sound.sound = (s16)g_attack.attacker->info->id + 0x100;
    }
    if (flag_test(0x481)) {
        g_battle_sound.sound = (s16)g_attack.attacker->info->id + 0x22C;
    }
    return 1;
}

s32 script_op_nop_4410D0_120(void) {
    return 1;
}

s32 script_op_nop_4410D0_121(void) {
    return 1;
}

s32 script_op_nop_4410D0_122(void) {
    return 1;
}

s32 script_op_nop_4410D0_123(void) {
    return 1;
}

s32 script_op_nop_4410D0_124(void) {
    return 1;
}

s32 script_op_nop_4410D0_125(void) {
    return 1;
}

s32 script_op_nop_4410D0_126(void) {
    return 1;
}

#ifdef NON_MATCHING
/* Counts the live actors (flags bit 0) of each side, slots 0-15 and 16-31, into the two player
 * records (byte 0x0F). */
s32 script_op_count_live_actors(void) {
    u8 count = 0;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (g_board_actors[i].flags & 1) {
            count++;
        }
    }
    g_battle_state.players[0].liveActorCount = count;
    count = 0;
    for (i = 16; i < 32; i++) {
        if (g_board_actors[i].flags & 1) {
            count++;
        }
    }
    g_battle_state.players[1].liveActorCount = count;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_count_live_actors);
#endif

/* The attack opcode: runs handler args[0] of the attack sub-table jtbl_00415E10 and returns its result. */
s32 script_op_attack(void) {
    return jtbl_00415E10[g_script_data.args[0]]();
}

/* Starts an attack: attacker actor code op[0] with attack index op[2], target op[1] with op[3]
 * (0xFF: no counter-attack, mode 2), after clearing both side states (battle_attack_states_reset); the side
 * comes from battle_attack_side. Returns 1. */
s32 script_op_attack_setup(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 attackerSlot = actor_resolve_code(op[0], 0);
    s32 targetSlot = actor_resolve_code(op[1], 0);
    u8 attack = op[2];
    s32 counter = op[3];
    Actor *attacker = &g_board_actors[attackerSlot];
    Actor *target;

    g_attack.attacker = attacker;
    target = &g_board_actors[targetSlot];
    g_attack.target = target;
    g_attack.attacker2 = attacker;
    g_attack.target2 = target;
    attacker->attackIndex = attack;
    target->attackIndex = counter;
    battle_attack_states_reset();
    g_attack.flags.side = battle_attack_side(attacker, target);
    attacker->unk1C5 = 0;
    target->unk1C5 = g_attack.flags.side;
    if (counter < 0xFF) {
        g_attack.flags.mode = 0;
    } else {
        g_attack.flags.mode = 2;
    }
    g_script_data.pos += 4;
    return 1;
}

/* Empty attack opcode: returns 1. */
s32 script_op_nop_415E10_1(void) {
    return 1;
}

/* Empty attack opcode: returns 1. */
s32 script_op_nop_415E10_2(void) {
    return 1;
}

/* Attack opcode that stops the script for this frame (0x80) without moving on. */
s32 script_op_stall_415E10_3(void) {
    return 0x80;
}

/* Empty attack opcode: returns 1. */
s32 script_op_nop_415E10_4(void) {
    return 1;
}

/* Attack opcode that only skips its two operand bytes. */
s32 script_op_nop_415E10_5(void) {
    g_script_data.pos += 2;
    return 1;
}

/* Sets the attack's actors by op[0]: 0 target = the selected actor (D_00502DB0 when g_board_marker.id2
 * is 0xFFFF), 1 attacker = the current actor, 2 swaps attacker and target (both pairs), 4 target =
 * the selected actor. */
s32 script_op_attack_select(void) {
    Actor *a;
    Actor *b;

    switch (g_script_data.code[g_script_data.pos]) {
    case 0:
        if (g_board_marker.id2 != 0xFFFF) {
            g_attack.target = &g_board_actors[g_board_marker.selectedActor];
        } else {
            g_attack.target = &D_00502DB0;
        }
        break;
    case 1:
        g_attack.attacker = &g_board_actors[g_actor_selection.current];
        break;
    case 2:
        a = g_attack.attacker;
        b = g_attack.target;
        g_attack.attacker = b;
        g_attack.target = a;
        a = g_attack.attacker2;
        b = g_attack.target2;
        g_attack.attacker2 = b;
        g_attack.target2 = a;
        break;
    case 3:
        break;
    case 4:
        g_attack.target = &g_board_actors[g_board_marker.selectedActor];
        break;
    }
    g_script_data.pos += 1;
    return 1;
}

#ifdef NON_MATCHING
/* Calls into a table of 16-bit offsets (ended by 0xFFFF) by the index of the attacker (op[0] set) or
 * the target, pushing the address after the table, when the attacker state's damage (D_004FE112)
 * is below the attacker's hp; otherwise skips the table. */
s32 script_op_attack_call_by_actor(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u32 index;
    s32 count;
    s32 i;

    if (op[0]) {
        index = ((u32)g_attack.attacker - (u32)g_board_actors) / sizeof(Actor);
    } else {
        index = ((u32)g_attack.target - (u32)g_board_actors) / sizeof(Actor);
    }
    count = 0;
    i = 0;
    for (;;) {
        if (op[i + 1] == 0xFF && op[i + 2] == 0xFF) {
            break;
        }
        i += 2;
        count++;
    }
    if (g_attack.attackerState.damage < g_attack.attacker->info->hp) {
        s32 next = index * 2;

        g_script_data.stack[g_script_data.depth++] = op + (count + 1) * 2 + 1;
        g_script_data.pos += next + (((s16)(op[next + 2] << 8)) | op[next + 1]) + 1;
    } else {
        g_script_data.pos += (count + 1) * 2 + 1;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_attack_call_by_actor);
#endif

/* Turns the attacker and the target to face each other (battle_attack_face_actors; actor code 0x1D too, when
 * live). Returns 1. */
s32 script_op_attack_face_actors(void) {
    battle_attack_face_actors();
    return 1;
}

/* Shows a hit's damage and runs the target's HP down; the step g_script_subop follows a frame
 * counter (D_0049B8D0). The operand picks the damage: the attack state's +0x0A on the attacker,
 * else its +0x06 on the target. Without the hit bit (state 0x14 bit 0) it only steps over
 * the operand.
 * Step 0: keeps the HP (info 0x08) and HP less damage (at least 0), makes twelve 2D layer units at
 * D_0049B8F0 and puts the number over the actor's screen point (camera_node_get_projection,
 * 640 x 448) with a start value D_0049B8E0 by its digit count; layer2d_draw_number_pop draws it each frame
 * with that value, and the number fades out while it goes from 60 to 90.
 * Steps 0xB4-0xBE: the battle object at g_battle_mgr 0x0C moves to that point
 * (battle_obj_move_to) and anim_start runs the HP halfword down to the new value. Step 0xBF: waits
 * for the animation (anim_find_value) or a press of 0x6800, which sets the HP at once; the units
 * are freed and a message (msg_get) shown, returning 0x81 (step 0xC0 does the same once the
 * animation has ended). */
INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_attack_show_damage);

extern "C" {
}
/* Removes the actor of code op[0] (actor_resolve_code) behind a stage effect, in steps on
 * g_script_subop; an actor whose info owner is 3 is removed at once (actor_remove). Returns 0x80
 * while it runs and 1 when the actor is gone (g_script_pos += 2).
 * - 0-2: creates stage entry 0x300C2 (stage_entry_create, index in g_remove_effect_entry) and waits 30 frames
 *   (g_remove_effect_timer, g_frame_time);
 * - 3: once the entry's scene is built (scene_is_built 0x12) places it on the actor
 *   (entry_place_in_frame at 0x118, the actor's 0x74 at 0x12C) and starts its tracks
 *   (entry_chain_track_setup), fades the entries of flag 0x800000 that belong to the actor to
 *   alpha 0 over 20 (entry_chain_set_alpha), hides the actor (actor_show 0, actor flag 0x400 cleared) and
 *   its entry at 0x204; plays sound 0x1A, or 0xE01 and goes to step 10 when op[1] is set;
 * - 10-12 (op[1] only): scene_light_fade(3, 0x12), then turns g_camera back to its saved pose at
 *   0x234 over 14 frames (xform_turn_to_angles, cam_move_target_vec4, cam_set_distance) and recolours
 *   the four g_scene sprites at 0x185DC (sprite_animate_corner_color, alpha 0x58);
 * - 4: once the entry has gone, actor_remove(actor). */
#ifdef NON_MATCHING
s32 script_op_actor_remove_effect(void) {
    s32 slot;
    u8 *op = &g_script_data.code[g_script_data.pos];
    Actor *actor;
    s32 i;

    slot = actor_resolve_code(op[0], 0);
    actor = &g_board_actors[slot];

    if (actor->info->owner == 3) {
        actor_remove((u8)slot);
        g_script_data.pos += 2;
        return 1;
    }
    switch (g_script_data.step) {
    case 0:
        if (actor == NULL) {
            g_script_data.pos += 2;
            return 1;
        }
        g_script_data.step++;
        break;
    case 1:
        g_remove_effect_timer = 0.0f;
        g_remove_effect_entry = stage_entry_create(g_stage, -1, 0x300C2, -2, 0, 0, 0);
        g_script_data.step++;
        break;
    case 2:
        g_remove_effect_timer += g_frame_time;
        if (!(g_remove_effect_timer < 30.0f)) {
            g_script_data.step++;
        }
        break;
    case 3: {
        StageEntry *entry;
        u16 leader;

        if (scene_is_built(g_stage->entries[g_remove_effect_entry])) {
            leader = actor->entry;
            entry = g_stage->entries[g_remove_effect_entry];
            entry->follow = (s32 (*)(Pose *, StageEntry *))entry_place_in_frame;
            entry->actor = leader;
            entry->pose.t.flags |= 3;
            entry_set_flags(entry, 0x10000, 1);
            entry_show(entry, 1);
            if (entry_link_next((EntryLink *)entry->unk120) != NULL &&
                (entry_link_flags((EntryLink *)entry_link_next((EntryLink *)entry->unk120)->unk120) & 2)) {
                entry_chain_track_setup(entry_link_next((EntryLink *)entry->unk120), 0, 1, 0.0f, 0.0f, -1.0f,
                                        0.0f);
            }
            if (entry->track != NULL) {
                entry->track->setup(0, 1, 0.0f, 0.0f, -1.0f, 0.0f);
            }
            entry_set_flags(entry, 0x40000, 1);
            for (i = 0; i < 0x100; i++) {
                StageEntry *other = g_stage->entryAt(i);
                if (other != NULL && (other->flags & 0x800000) && actor == &g_board_actors[other->actor17E]) {
                    entry_chain_set_alpha(other, 0, 20, 0);
                }
            }
            actor_show((u8)slot, 0);
            actor->flags &= ~0x400;
            if (actor->unk204 >= 0) {
                entry_show(g_stage->entries[actor->unk204], 0);
            }
            if (op[1]) {
                snd_channel_play_scaled(0xE01, 120.0f, 0x40, 0);
                g_script_data.step = 10;
            } else {
                snd_channel_play_scaled(0x1A, 120.0f, 0x40, 0);
                g_script_data.step++;
            }
        }
        break;
    }
    case 4:
        if (g_stage->entries[g_remove_effect_entry] == NULL) {
            actor_remove((u8)slot);
            g_script_data.pos += 2;
            return 1;
        }
        break;
    case 12:
        if (op[1]) {
            CamPose *saved;

            xform_turn_to_angles(g_camera, xform_get_angles(&g_camera->saved.pose), 14, 0);
            saved = &g_camera->saved;
            cam_move_target_vec4(g_camera, &saved->target, 14, 0);
            cam_set_distance(g_camera, 14, 0, g_camera->saved.distance);
            if (g_scene->overlay != NULL) {
                for (i = 0; i < 4; i++) {
                    ColorRGBA *from = &g_scene->overlay->colors[i];
                    ColorRGBA color;
                    Sprite *sprite;
                    igVec4f scale;

                    color.r = from->r;
                    color.g = from->g;
                    color.b = from->b;
                    color.a = from->a;
                    color.a = 0x58;
                    sprite_animate_corner_color(g_scene->overlay, i, &color, 4, 0);
                    sprite = g_scene->overlay;
                    scale.x = 1.09f;
                    scale.y = 1.09f;
                    scale.z = 1.0f;
                    scale.w = 1.0f;
                    xform_scale_to(sprite, &scale, 4, 0);
                }
            }
        }
        g_script_data.step = 4;
        break;
    case 10:
        scene_light_fade(3, 0x12);
        g_script_data.step++;
        break;
    default:
        g_script_data.step++;
        break;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_actor_remove_effect);
#endif

/* Waits on the attack timer: with op[0] set, returns 0x80 (wait) until g_attack.timer reaches
 * op[1..2]; with op[0] clear, resets the timer. */
s32 script_op_attack_timer_wait(void) {
    u8 *op = g_script_data.code + g_script_data.pos;

    if (op[0]) {
        if (g_attack.timer < (u16)((op[2] << 8) | op[1])) {
            return 0x80;
        }
        g_script_data.pos += 3;
        return 1;
    }
    g_script_data.pos += 1;
    g_attack.timer = 0;
    return 1;
}

/* Jumps by op[0..1] when bit 0 of the attack flags is set, else skips the two bytes. */
s32 script_op_jump_if_attack_flag0(void) {
    u8 *op = g_script_data.code + g_script_data.pos;

    if (g_attack.flags.bit0) {
        g_script_data.pos += ((s16)op[1] << 8) | op[0];
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}

/* Attack opcode that stops the script for this frame (0x80). */
s32 script_op_stall_415E10_13(void) {
    return 0x80;
}

/* Stops for this frame and moves on (0x81) when func_0032DE20 accepts the target's entry - 0x10,
 * else only stops (0x80). */
s32 script_op_415E10_14(void) {
    return func_0032DE20((u8)(g_attack.target->entry - 0x10)) != 0 ? 0x81 : 0x80;
}

/* Attack opcode that stops the script for this frame (0x80). */
s32 script_op_stall_415E10_15(void) {
    return 0x80;
}

/* Attack opcode that stops the script for this frame (0x80). */
s32 script_op_stall_415E10_16(void) {
    return 0x80;
}

/* Attack opcode that stops the script for this frame (0x80). */
s32 script_op_stall_415E10_17(void) {
    return 0x80;
}

/* Attack opcode that stops the script for this frame (0x80). */
s32 script_op_stall_415E10_18(void) {
    return 0x80;
}

/* Removes actor op[0] (0xFF: the target): at once when its card's owner is 3, otherwise once
 * g_script_subop is 0, with sound 0x201 when bit 0 of its D_004FEAA8 record is set. Waits (0x80)
 * while the step is not 0. */
s32 script_op_attack_remove_actor(void) {
    s32 i = g_script_data.code[g_script_data.pos];
    Actor *actor;

    if (i == 0xFF) {
        actor = g_attack.target;
        i = ((u32)actor - (u32)g_board_actors) / sizeof(Actor);
    } else {
        actor = &g_board_actors[i];
    }
    if (actor->info->owner == 3) {
        actor_remove((u8)i);
        g_script_data.pos += 1;
        return 1;
    }
    if (g_script_data.step != 0) {
        return 0x80;
    }
    if (!(D_004FEAA8[i * 0x90] & 1)) {
        g_script_data.pos += 1;
        return 1;
    }
    snd_sound_play(0x201, 0x78);
    actor_remove((u8)i);
    g_script_data.pos += 1;
    return 1;
}

/* Attack opcode that stops the script for this frame (0x80). */
s32 script_op_stall_415E10_20(void) {
    return 0x80;
}

#ifdef NON_MATCHING
/* Script opcode: runs the attack on each actor of g_attack.order in turn, by sub-op op[0]:
 * 0 starts at the first; 1 takes the next one as the target (op[2..1] jumps when none is left,
 * skips 2 more bytes when actor_is_idle accepts it, returns 0 to stop otherwise); 2 computes
 * the attack of the attacker on it (mode 1 or 2 by which of the two works better); 3 saves the
 * two states for the entry, 4 restores them. */
s32 script_op_attack_each(void) {
    u8 *op = g_script_data.code + g_script_data.pos;

    switch (op[0]) {
    case 0:
        g_script_data.pos += 1;
        g_attack.index = 0;
        break;
    case 1:
        if (g_attack.index == g_attack.count) {
            g_script_data.pos += ((s16)op[2] << 8) | op[1];
            g_script_data.pos += 1;
            break;
        }
        g_attack.target = &g_board_actors[g_attack.order[g_attack.index]];
        g_attack.index++;
        if (actor_is_idle(g_attack.target)) {
            g_script_data.pos += 3;
            break;
        }
        return 0;
    case 2: {
        Actor *attacker = g_attack.attacker;
        Actor *target = g_attack.target;
        AttackSideState first;
        AttackSideState second;
        s32 attack;

        memset(&g_attack.attackerState, 0, 0x1C);
        memset(&g_attack.targetState, 0, 0x1C);
        g_attack.flags.bit1 = 0;
        g_attack.flags.side = battle_attack_side(attacker, target);
        attack = attacker->skills[attacker->attackIndex].id;
        if (g_attack.flags.side == 2) {
            g_attack.flags.mode = 1;
        } else {
            g_attack.flags.mode = 1;
            battle_attack_calc(&first, attacker, target, attack, 0);
            g_attack.flags.mode = 2;
            battle_attack_calc(&second, attacker, target, attack, 0);
            if (first.hitChance >= 100) {
                g_attack.flags.mode = 2;
            } else if (second.damage >= target->info->hp) {
                g_attack.flags.mode = 1;
            } else if (second.damage * second.hitChance > first.damage * first.hitChance) {
                g_attack.flags.mode = 1;
            } else {
                g_attack.flags.mode = 2;
            }
        }
        battle_attack_calc(&g_attack.attackerState, g_attack.attacker, g_attack.target, attack, 0);
        battle_attack_roll(&g_attack.attackerState, g_attack.attacker, g_attack.target, attack, 0);
        g_script_data.pos += 1;
        break;
    }
    case 3:
        memcpy(&g_attack.saved[g_attack.index - 1], &g_attack.attackerState, 0x1C);
        memcpy(&g_attack.saved2[g_attack.index - 1], &g_attack.targetState, 0x1C);
        g_script_data.pos += 1;
        break;
    case 4:
        memcpy(&g_attack.attackerState, &g_attack.saved[g_attack.index - 1], 0x1C);
        memcpy(&g_attack.targetState, &g_attack.saved2[g_attack.index - 1], 0x1C);
        g_script_data.pos += 1;
        break;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_attack_each);
#endif

/* Jumps through the 16-bit offset table after the opcode by attribute 0x11 of the current actor's
 * chosen attack (func_0032C5C0). */
s32 script_op_attack_switch_attr(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    Actor *actor = &g_board_actors[g_actor_selection.current];
    s32 n = (u16)func_0032C5C0(actor->skills[actor->attackIndex].id, 0x11) * 2;

    g_script_data.pos += ((s16)op[n + 1] << 8) | op[n];
    g_script_data.pos += n;
    return 1;
}

#ifdef NON_MATCHING
/* Jumps by op[0..1] when the attacker's counter damage (state word 0x0A) is zero or the hit bit is clear,
 * else skips the two bytes. */
s32 script_op_jump_unless_counter_damage(void) {
    AttackSideState *state = &g_attack.attackerState;
    u8 *op = g_script_data.code + g_script_data.pos;

    if (state->counterDamage == 0 || !state->hit) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_jump_unless_counter_damage);
#endif

/* Attack opcode that only skips its two operand bytes. */
s32 script_op_nop_415E10_24(void) {
    g_script_data.pos += 2;
    return 1;
}

/* Main-table opcode: sets the battle variables at 0x186 and 0x187 to args[0] and args[1], each
 * only when it is not 0xFF. What the two bytes mean is not known yet. */
s32 func_002E4CA0(void) {
    if (g_script_data.args[0] != 0xFF) {
        g_battle_state.vars.unk186 = g_script_data.args[0];
    }
    if (g_script_data.args[1] != 0xFF) {
        g_battle_state.vars.unk187 = g_script_data.args[1];
    }
    return 1;
}

/* The AI opcode: runs handler args[0] of the AI sub-table jtbl_00415E80 and returns its result. */
s32 script_op_ai(void) {
    return jtbl_00415E80[g_script_data.args[0]]();
}

/* The AI's turn for side 1: one AI stage per frame (g_script_subop, 0x80), then it picks an actor and
 * an action, makes the actor current and goes to one of the offsets in op[] by the action's kind
 * (bits 12-15 of the choice): 0 nothing (AI byte 8 |= 1), 0x1000 an attack (attacker, target and
 * cell D_005098F0-D_005098F2 set; byte 8 |= 2, one offset when the actor is already on the cell),
 * 0x2000 a move to a cell (|= 3), 0x3000 a third kind (|= 4); no choice goes to op[12..13].
 * The details of the stages are not worked out yet. */
INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_ai_turn);

#ifdef NON_MATCHING
/* Sets the AI kind op[1] of actor op[0] (live, card without bit 4 of bits10). */
s32 script_op_ai_set_kind(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i = op[0];
    u8 kind = op[1];

    if (i < 0x20) {
        Actor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !actor->info->bits10.bit4) {
            s32 k = kind;

            if (k >= 0x15) {
                g_battle_state.ai.params[i].targetMode = kind;
                g_battle_state.ai.params[i].target = 0xFF;
            } else {
                if (k == 3) {
                    s32 old = g_battle_state.ai.params[i].kind;

                    if (old < 10 || old > 0xF) {
                        f32 ten = 10.0f;

                        g_battle_state.ai.params[i].x = actor->cur.pos.x / ten;
                        g_battle_state.ai.params[i].z = actor->cur.pos.z / ten;
                    }
                }
                g_battle_state.ai.params[i].kind = kind;
                g_battle_state.ai.params[i].arg = 0xFF;
            }
        }
    }
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_ai_set_kind);
#endif

/* Sets the AI kind op[1] and anchor cell (op[2], op[3]) of actor op[0] (live, card without bit 4). */
s32 script_op_ai_set_kind_anchor(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i = op[0];
    u8 kind = op[1];
    s32 x = (s8)op[2];
    s32 z = (s8)op[3];

    if (i < 0x20) {
        Actor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !actor->info->bits10.bit4) {
            g_battle_state.ai.params[i].kind = kind;
            g_battle_state.ai.params[i].x = x;
            g_battle_state.ai.params[i].z = z;
        }
    }
    g_script_data.pos += 4;
    return 1;
}

/* Sets the AI kind op[1] and its argument op[2] of actor op[0] (live, card without bit 4). */
s32 script_op_ai_set_kind_arg(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i = op[0];
    u8 kind = op[1];
    u8 arg = op[2];

    if (i < 0x20) {
        Actor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !actor->info->bits10.bit4) {
            g_battle_state.ai.params[i].kind = kind;
            g_battle_state.ai.params[i].arg = arg;
        }
    }
    g_script_data.pos += 3;
    return 1;
}

/* Sets byte 2 of actor op[0]'s AI settings to op[1] (live, card without bit 4). */
s32 script_op_415E80_4(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i = op[0];
    u8 value = op[1];

    if (i < 0x20) {
        Actor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !actor->info->bits10.bit4) {
            g_battle_state.ai.params[i].byte2 = value;
        }
    }
    g_script_data.pos += 2;
    return 1;
}

/* Jumps by op[0..1] when the AI kind of actor op[2] is op[3], else skips the 4 bytes. */
s32 script_op_jump_if_ai_kind(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i = op[2];
    s32 kind = op[3];

    if (g_battle_state.ai.params[i].kind == kind) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    g_script_data.pos += 4;
    return 1;
}

#ifdef NON_MATCHING
/* Resets every actor's AI settings (level 6, no orders) and the AI order list. */
s32 script_op_ai_reset(void) {
    s32 i;

    for (i = 0; i < 32; i++) {
        AISettings *param = &g_battle_state.ai.params[i];

        param->kind = 0;
        param->targetMode = 0;
        param->byte2 = 0;
        param->level = 6;
        param->arg = 0;
        param->target = 0;
        param->x = 0;
        param->z = 0;
        param->actionBits = 0;
        param->condCounts = 0;
        param->needA = 0xFF;
        param->needB = 0xFF;
        param->modeA = 0;
        param->modeB = 0;
        g_ai_orders.unk8C[i] = 0;
        g_ai_orders.unkAC[i] = 0;
        g_ai_orders.unkCC[i] = 0xFF;
    }
    g_ai_weight_none = 100;
    g_ai_weight_attack = 100;
    g_ai_weight_walk = 100;
    g_ai_weight_effect = 100;
    D_005098AD = 99;
    D_005098AC = 0;
    D_005098F0 = 0xFF;
    D_005098EF = 0xFF;
    g_ai_exchange_actor = 0xFF;
    D_00509840 = 0;
    g_ai_order_count = 0;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_ai_reset);
#endif

#ifdef NON_MATCHING
/* Shifts each actor's AI byte 8 left by 4, which keeps the action bits script_op_ai_turn set
 * this turn (low nibble) as the last turn's (high nibble), and moves D_005098AC to D_005098AD. */
s32 script_op_415E80_7(void) {
    s32 i;

    for (i = 0; i < 32; i++) {
        g_battle_state.ai.params[i].actionBits <<= 4;
    }
    D_005098AD = D_005098AC;
    D_005098AC = 0;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_415E80_7);
#endif

/* Lets the AI pick side 1's next actor (actor 16 is side 1's master), one AI stage per frame
 * (g_script_data.step 0-6, returning 0x80): step 7 passes the first decision
 * (ai_decide_actor_action) through ai_decide_exchange_move, ai_decide_queued_order,
 * ai_decide_target_attack and ai_decide_tied_actors, each asked only while there is no choice or
 * the choice is a bare actor (below 0x8000). With no choice it destroys the AI and goes to op[0..1]
 * (0x81); else the actor, or the actor of move choice & 0xFFF, becomes the current actor. Step 8
 * (actor 16 for an index of 32 or more) selects it on the board, puts it in register 0 and its four
 * second action scores, scaled by the percentages g_ai_weight_none-g_ai_weight_effect, in registers 1-4, clears
 * register 7 and moves on (0x81).
 * NonMatching: scheduling of step 8's four scaled scores; see docs/hard-functions.md */
#ifdef NON_MATCHING
s32 script_op_ai_pick_actor(void) {
    u8 *op = g_script_data.code + g_script_data.pos;

    switch (g_script_data.step) {
    case 0:
        ai_create();
        ai_reset(g_battle_ai);
        ai_build_threat_map(g_battle_ai, 0x10, 0);
        g_script_data.step++;
        break;
    case 1:
        ai_weigh_criteria(g_battle_ai);
        g_script_data.step++;
        break;
    case 2:
        ai_build_side1_moves(g_battle_ai);
        g_script_data.step++;
        break;
    case 3:
        ai_weigh_attack_criteria(g_battle_ai);
        g_script_data.step++;
        break;
    case 4:
        ai_weigh_walk_criteria(g_battle_ai);
        g_script_data.step++;
        break;
    case 5:
        func_003C45C0(g_battle_ai);
        g_script_data.step++;
        break;
    case 6:
        ai_build_threat_map(g_battle_ai, 0x10, 0);
        ai_update_setting_kinds(g_battle_ai, 0x10);
        g_script_data.step++;
        break;
    case 7: {
        u16 choice = ai_decide_exchange_move(g_battle_ai, 0x10, ai_decide_actor_action(g_battle_ai));

        if (choice == 0xFFFF || choice < 0x8000) {
            choice = ai_decide_queued_order(g_battle_ai, 0x10, choice);
        }
        if (choice == 0xFFFF || choice < 0x8000) {
            choice = ai_decide_target_attack(g_battle_ai, 0x10, choice);
        }
        if (choice == 0xFFFF || choice < 0x8000) {
            choice = ai_decide_tied_actors(g_battle_ai, 0x10, choice);
        }
        if (choice == 0xFFFF) {
            ai_destroy();
            g_script_data.pos = (s16)(op[1] << 8 | op[0]);
            g_script_data.pos += 2;
            return 0x81;
        }
        if (choice < 0x8000) {
            g_current_actor = choice;
        } else {
            g_current_actor = g_battle_ai->moves[choice & 0xFFF].actor;
        }
        g_script_data.step++;
        break;
    }
    case 8:
        if (g_current_actor >= 0x20) {
            g_current_actor = 0x10;
        }
        g_board_marker.selectedActor = g_current_actor;
        g_script_data.regs[0].w = g_current_actor;
        g_script_data.regs[1].w = g_battle_ai->actionScores[g_current_actor].none[1] * g_ai_weight_none / 100;
        g_script_data.regs[2].w = g_battle_ai->actionScores[g_current_actor].attack[1] * g_ai_weight_attack / 100;
        g_script_data.regs[3].w = g_battle_ai->actionScores[g_current_actor].walk[1] * g_ai_weight_walk / 100;
        g_script_data.regs[4].w = g_battle_ai->actionScores[g_current_actor].effect[1] * g_ai_weight_effect / 100;
        g_script_data.regs[7].w = 0;
        g_script_data.pos += 2;
        return 0x81;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_ai_pick_actor);
#endif

/* A pad-driven AI tuning screen over five rows (row in D_0048FDD0), on the buttons just pressed
 * D_00486652: 0x10/0x40 change the row; 0x80/0x20 cycle the live actor in D_0048FDB4 on row 0 and
 * move the percentages g_ai_weight_none-g_ai_weight_effect (0-200) on rows 1-4. On a change it reloads the scaled
 * scores as script_op_ai_pick_actor does and goes to op[4..5] or op[6..7] by whether the actor changed;
 * 0x2000 or 0x4000 destroys the AI and goes to op[0..1] or op[2..3]. Otherwise it waits (0x80). */
INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_ai_tuning_menu);

/* Sets byte 3 (`level`, 6 after script_op_ai_reset) of actor op[0]'s AI settings to op[1]
 * (live, card without bit 4). */
s32 script_op_ai_set_level(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i = op[0];
    u8 value = op[1];

    if (i < 0x20) {
        Actor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !actor->info->bits10.bit4) {
            g_battle_state.ai.params[i].level = value;
        }
    }
    g_script_data.pos += 2;
    return 1;
}

#ifdef NON_MATCHING
/* Appends an order to the AI's list: actor op[0], kind op[1], arguments op[2..4]. */
s32 script_op_ai_add_order(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 actor = op[0];
    u8 a = op[2];
    u8 b = op[3];
    u8 c = op[4];
    s32 kind = op[1];

    if (actor < 0x20) {
        u16 n = g_ai_order_count;

        g_ai_orders.orders[n][0] = actor;
        D_005097C1[n * 8] = a;
        D_005097C2[n * 8] = b;
        D_005097C3[n * 8] = c;
        switch (kind) {
        case 0:
            D_005097C4[n * 4] = 0x21;
            D_005097C6[n * 4] = 1;
            break;
        case 1:
            D_005097C4[n * 4] = 0x25;
            D_005097C6[n * 4] = 2;
            break;
        case 2:
            D_005097C4[n * 4] = 0x23;
            D_005097C6[n * 4] = 3;
            break;
        case 3:
            D_005097C4[n * 4] = 0x29;
            D_005097C6[n * 4] = 4;
            break;
        case 4:
            D_005097C4[n * 4] = 0x21;
            D_005097C6[n * 4] = 5;
            break;
        case 5:
            D_005097C4[n * 4] = 0x21;
            D_005097C6[n * 4] = 6;
            break;
        }
        g_ai_order_count++;
    }
    g_script_data.pos += 5;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_ai_add_order);
#endif

/* Goes to op[2..3] (op[2] is also the third search argument) when ai_test_area_condition finds something
 * for op[0..2] on the whole board, else skips the 5 operand bytes. What it looks for is not known
 * yet. */
s32 script_op_ai_find_on_board(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    Board *board = g_board;
    BoardGrid *size = board->grids[board->gridIndex];

    if (ai_test_area_condition(g_battle_ai, op[0], op[1], op[2], 0, 0, size->w, size->h)) {
        g_script_data.pos = (s16)((op[3] << 8) | op[2]);
        g_script_data.pos += 4;
        return 1;
    }
    g_script_data.pos += 5;
    return 1;
}

#ifdef NON_MATCHING
/* The same on the one cell (op[5], op[6]), clamped to the board. */
s32 script_op_ai_find_in_cell(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    Board *board = g_board;
    s8 left = op[5];
    s8 top = op[6];
    s32 a = op[0];
    s32 b = op[1];
    s32 c = op[2];
    BoardGrid *size = board->grids[board->gridIndex];
    s8 x = left;
    s8 z = top;
    s8 w = size->w;
    s8 h = size->h;
    s8 x2 = x + 1;
    s8 z2 = z + 1;

    if (x < 0) {
        x = 0;
    }
    if (z < 0) {
        z = 0;
    }
    if (x > w - 1) {
        x = w - 1;
    }
    if (z > h - 1) {
        z = h - 1;
    }
    if (x2 > w) {
        x2 = w;
    }
    if (z2 > h) {
        z2 = h;
    }
    if (ai_test_area_condition(g_battle_ai, a, b, c, x, z, x2, z2)) {
        g_script_data.pos = (s16)((op[4] << 8) | op[3]);
        g_script_data.pos += 5;
        return 1;
    }
    g_script_data.pos += 7;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_ai_find_in_cell);
#endif

#ifdef NON_MATCHING
/* The same on the rectangle op[5..8] clamped to the board. */
s32 script_op_ai_find_in_rect(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    Board *board = g_board;
    s8 x = op[5];
    s8 z = op[6];
    s8 x2 = (s8)op[7] + 1;
    s8 z2 = (s8)op[8] + 1;
    BoardGrid *size = board->grids[board->gridIndex];
    s8 w = size->w;
    s8 h = size->h;

    if (x < 0) {
        x = 0;
    }
    if (z < 0) {
        z = 0;
    }
    if (x > w - 1) {
        x = w - 1;
    }
    if (z > h - 1) {
        z = h - 1;
    }
    if (x2 > w) {
        x2 = w;
    }
    if (z2 > h) {
        z2 = h;
    }
    if (ai_test_area_condition(g_battle_ai, op[0], op[1], op[2], x, z, x2, z2)) {
        g_script_data.pos = (s16)((op[4] << 8) | op[3]);
        g_script_data.pos += 5;
        return 1;
    }
    g_script_data.pos += 9;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_ai_find_in_rect);
#endif

#ifdef NON_MATCHING
/* The same around actor op[5] within op[6] cells; the actor must be live and not bit 4. */
s32 script_op_ai_find_near_actor(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    Board *board = g_board;
    s32 i = op[5];
    s32 range = op[6];
    BoardGrid *size = board->grids[board->gridIndex];
    s8 w = size->w;
    s8 h = size->h;

    if (i < 0x20) {
        Actor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !actor->info->bits10.bit4) {
            f32 ten = 10.0f;
            s8 cx = actor->cur.pos.x / ten;
            s8 cz = actor->cur.pos.z / ten;
            s8 x = cx - (u8)range;
            s8 x2 = (u8)range + cx + 1;
            s8 z = cz - (u8)range;
            s8 z2 = (u8)range + cz + 1;

            if (x < 0) {
                x = 0;
            }
            if (z < 0) {
                z = 0;
            }
            if (x > w - 1) {
                x = w - 1;
            }
            if (z > h - 1) {
                z = h - 1;
            }
            if (x2 > w) {
                x2 = w;
            }
            if (z2 > h) {
                z2 = h;
            }
            if (ai_test_area_condition(g_battle_ai, op[0], op[1], op[2], x, z, x2, z2)) {
                g_script_data.pos = (s16)((op[4] << 8) | op[3]);
                g_script_data.pos += 5;
                return 1;
            }
        }
    }
    g_script_data.pos += 7;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_ai_find_near_actor);
#endif

#ifdef NON_MATCHING
/* Clears an actor's two order lists and their end values. */
s32 script_op_ai_lists_clear(void) {
    s32 i = g_script_data.code[g_script_data.pos];

    if (i < 0x20) {
        Actor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !actor->info->bits10.bit4) {
            s32 j;

            g_battle_state.ai.params[i].condCounts = 0;
            g_battle_state.ai.params[i].needA = 0xFF;
            g_battle_state.ai.params[i].needB = 0xFF;
            g_battle_state.ai.params[i].modeA = 0;
            g_battle_state.ai.params[i].modeB = 0;
            for (j = 0; j < 8; j++) {
                g_battle_state.ai.params[i].conds[0][j] = 0xFF;
                g_battle_state.ai.params[i].conds[1][j] = 0xFF;
                g_battle_state.ai.params[i].condArgs[0][j] = 0;
                g_battle_state.ai.params[i].condArgs[1][j] = 0;
            }
        }
    }
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_ai_lists_clear);
#endif

/* Adds (op[1], op[2]) to an actor's first order list, or to its second with bit 7 of op[0]. */
s32 script_op_ai_list_add(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 order = op[1];
    u8 value = op[2];
    s32 code = op[0];
    s32 i = code & 0x7F;

    if (i < 0x20) {
        Actor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !actor->info->bits10.bit4) {
            s32 n;

            if (code < 0x80) {
                n = g_battle_state.ai.params[i].condCounts & 0xF;

                if (n < 8) {
                    g_battle_state.ai.params[i].conds[0][n] = order;
                    g_battle_state.ai.params[i].condArgs[0][n] = value;
                    g_battle_state.ai.params[i].condCounts++;
                }
            } else {
                n = g_battle_state.ai.params[i].condCounts >> 4;

                if (n < 8) {
                    g_battle_state.ai.params[i].conds[1][n] = order;
                    g_battle_state.ai.params[i].condArgs[1][n] = value;
                    g_battle_state.ai.params[i].condCounts += 0x10;
                }
            }
        }
    }
    g_script_data.pos += 3;
    return 1;
}

/* Sets the end order and value of actor op[0]'s first order list, or of its second when op[1] has
 * bit 7; only when that list is not empty. */
s32 script_op_ai_list_set_end(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 order = op[1];
    u8 value = op[2];
    s32 i = op[0] & 0x7F;

    if (i < 0x20) {
        Actor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !actor->info->bits10.bit4) {
            s32 o = order;

            if (o < 0x80) {
                if ((g_battle_state.ai.params[i].condCounts & 0xF) > 0) {
                    g_battle_state.ai.params[i].needA = value;
                    g_battle_state.ai.params[i].modeA = order;
                }
            } else {
                if ((g_battle_state.ai.params[i].condCounts & 0xF0) > 0) {
                    g_battle_state.ai.params[i].needB = value;
                    g_battle_state.ai.params[i].modeB = order;
                }
            }
        }
    }
    g_script_data.pos += 3;
    return 1;
}

/* Empty AI opcode: returns 1. */
s32 script_op_nop_415E80_19(void) {
    return 1;
}

/* Main-table opcode: goes to args[0..1] when pad button bit 0 is held and flag args[2..3] is set. */
s32 script_op_goto_if_flag_and_pad_bit0(void) {
    if (g_pad_held & 1) {
        if (flag_test((u16)((g_script_data.args[3] << 8) | g_script_data.args[2]))) {
            g_script_data.pos = (s16)((g_script_data.args[1] << 8) | g_script_data.args[0]);
            g_script_data.pos += 1;
        }
    }
    return 1;
}

#ifdef NON_MATCHING
/* Main-table opcode: goes to args[0..1] when flag args[2..3] is set and every button of the mask
 * args[4..5] is held. */
s32 script_op_goto_if_flag_and_pad_held(void) {
    if (flag_test((u16)((g_script_data.args[3] << 8) | g_script_data.args[2]))) {
        s32 mask = (u16)((g_script_data.args[5] << 8) | g_script_data.args[4]);

        if ((mask & g_pad_held) == mask) {
            g_script_data.pos = (s16)((g_script_data.args[1] << 8) | g_script_data.args[0]);
            g_script_data.pos += 1;
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_goto_if_flag_and_pad_held);
#endif

