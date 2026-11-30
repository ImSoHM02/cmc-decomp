/* The script interpreter's core and the second half of the 4157B0 opcode table. Opcodes 26-57 of
 * jtbl_004157B0 place and link battle actors and their stage entries (the ring of eight actors, cell
 * placement, linked entry pairs, cursor stats); jtbl_004158D8 sets an actor's colour. From
 * script_start on: the run loop (script_run), jumps, calls and script runs, the four variable
 * blocks and the script threads that g_script_threads holds. */
#include "common.h"
#include "game/modelfit.h"
#include "game/shop.h"
#include "game/scriptstate.h"
#include "game/scriptthreads.h"
#include "game/actor.h"
#include "game/battle.h"
#include "game/stage.h"
#include "game/card.h"
#include "game/board.h"
#include "game/flags.h"
#include "alchemy/igMemoryPool.h"
extern "C" {
extern u16 D_00493860;
extern s32 D_00493868;
extern u8 g_current_actor;
s32 stage_entry_create_short(Stage *stage, s32 slot, s32 owner, u32 flags);
void __dt__7IntNodeFv(void *node, s32 flags);
s32 intlist_append(IntList *list, s32 value);
}

/* Event-script opcode handlers (docs/game-engine.md, "Event scripts") and the script threads:
 * g_script_threads holds up to 255 saved interpreter states, one per script window.
 * Compiled as C++, so the func_XXXXXXXX names are declared extern "C" below. */

extern "C" {
extern u16 g_script_file_id;
extern s32 g_script_file_handle;
s32 file_load_start(s32 dest, s32 table, u16 index);
s32 file_load_done(s32 handle);
}

/* Six angles in degrees, one per step of script_op_marked_actors_rotate_z, copied to the stack whole
 * (D_004158C0; game_3AC190 has the same shape for g_target_turn_angles). */
typedef struct AngleTable {
    f32 values[6];
} AngleTable;

/* The one-object view of three members of the attack's name block. */
typedef struct UnkAttackNames {
    /* 0x0 */ u16 unk0;
    /* 0x2 */ u16 unk2;
    /* 0x4 */ char pad4[2];
    /* 0x6 */ u16 unk6;
} UnkAttackNames;

/* One block of script variables (11 words), the unit of g_script_vars from g_script_var_blocks. */
typedef struct ScriptVarBlock {
    s32 words[11];
} ScriptVarBlock;

extern "C" {

s32 actor_fade_color(StageEntry *entry, u8 *color, u16 time, u32 mode);
void actor_fade_diffuse(StageEntry *entry, u8 *color, u16 time, u32 mode);

extern s32 (*jtbl_004158D8[])(void);
/* The scripts' file: a table of offsets from its own start. */
extern s32 D_0044D070[];
extern s32 *g_script_var_blocks;
extern char D_00493890[];
extern char D_0049A890[];

void *operator_new(u32 size);
void func_0014F780(void *p);
inline void release(void *p) {
    if (p != NULL) {
        func_0014F780(p);
    }
}
void *operator_new(u32 size);
void *memcpy(void *dst, const void *src, u32 size);
extern UnkAttackNames D_00504090;
extern AngleTable D_004158C0;
extern void *g_effect_list;
f32 *xform_get_angles(Actor *actor);
void xform_turn_to_angles(Actor *actor, igVec4f *rot, s32 c, s32 d);
void func_0032D640(s32 id, igVec4f *pos, f32 angle);
void effect_list_remove_id(void *a, u16 b);
void effect_list_set_entry(void *a, u16 b, s32 c);
void effect_list_show(void *a, u16 b, s32 c);
void effect_list_set_value(void *a, u16 b, f32 c);
void anim_stop_in_range(Actor *actor, f32 *y);
s32 anim_update_in_range(Actor *actor, f32 *y, s32 c, f32 d);
void anim_start(u32 value, s32 arg1, u32 base, u32 target, s32 type, u16 count, s32 mode, f32 time);
void actor_fade_alpha(Actor *actor, s32 b, s32 c, s32 d, s32 e);
s32 actor_can_pay_cost(Actor *actor);
void actor_dim_if_cannot_act(Actor *actor, s32 b);
f64 sin(f64 x);
f64 cos(f64 x);
void *xform_move_to(void *a, void *b, s32 c, s32 d);
void xform_scale_to(void *a, void *b, s32 c, s32 d);
u8 actor_spawn(s32 a, s32 b, s32 c);
void actor_clip_slot_clear(Actor *actor, s32 i);
void actor_remove(s32 i);
u16 file_entry_check_small(u16 id);
void *memset(void *p, s32 value, u32 size);
s32 actor_find_by_owner(s32 code, s32 start);
s32 track_check_end(Track *track);
s32 func_0033AFB0(StageEntry *entry);
void actor_refresh_dim(Actor *actor);
void actor_set_card(Actor *actor, s32 id, s32 c);
s32 actor_element_variant_id(Actor *actor, s32 id);
void script_start(s32 which);
void script_vars_free(void);
s32 script_thread_find_owner(ScriptThreads *threads, s32 owner);
s32 script_thread_find_same(ScriptThreads *threads, s32 i);
s32 actor_card_variant_id(Actor *actor, s32 id);
void actor_clip_slot_set(Actor *actor, s32 slot, void *clip);
s32 script_jump_switch(s32 n);
s32 script_vars_alloc(u8 slot, s32 size);
void script_thread_set_value(ScriptThreads *threads, s32 i, s32 value);
s32 script_thread_value_reached(ScriptThreads *threads, s32 i, s32 value);
void script_thread_set_owner(ScriptThreads *threads, s32 i, u8 owner);
s32 script_thread_find_free(ScriptThreads *threads, s32 i, s32 end);
s32 script_op_actor_ring_place(void); s32 script_op_actor_ring_turn(void); s32 script_op_cursor_save(void); s32 script_op_cursor_restore(void);
s32 script_op_player_read_leader(void); s32 script_op_actor_add_linked_entry(void); s32 script_op_4157B0_32(void); s32 script_op_actor_read_card_group(void);
typedef struct UnkTime2D9 {
    f32 value;
} UnkTime2D9;

extern "C" {
extern const UnkTime2D9 D_004158B8;
extern igMatrix44f D_004FE8C0;
void func_001DA270(igMatrix44f *m, igVec3f *scale);
s32 actor_build_remap(StageEntry *entry, UnkTime2D9 *time, s32 count);
void entry_set_object_matrix(StageEntry *entry, void *arg1, igMatrix44f *matrix);
}
extern "C" {
void board_cell_nearest_free(u8 *x, u8 *z);
void board_marker_move_to_cell(void *marker, u8 x, u8 z);
}
s32 script_op_actor_assign_card(void); s32 script_op_4157B0_35(void); s32 script_op_actor_swap_hp_variant(void); s32 battle_fit_target_model(void);
s32 script_op_actor_wait_track(void); s32 script_op_4157B0_39(void); s32 script_op_4157B0_40(void); s32 script_op_actor_copy_or_remove(void);
s32 script_op_4157B0_42(void); s32 script_op_select_unplaced_card(void); s32 script_op_actor_place_on_cell(void);
s32 script_op_menu_cell_from_leader(void); s32 script_op_actors_refresh_dim(void); s32 script_op_actors_fader(void); s32 script_op_actors_effect(void);
s32 script_op_actor_restore_read_card(void); s32 script_op_actor_clip_slot_set(void); s32 script_op_marked_actors_rotate_z(void); s32 script_op_cards_store_actor_levels(void);
s32 script_op_4157B0_53(void); s32 script_op_actor_flag_set(void); s32 script_op_jump_if_leader_flag(void); s32 script_op_actor_card_restore(void);
s32 script_op_actor_create_linked_pair(void); s32 script_op_actor_color(void); s32 script_op_actor_fade_color(void); s32 script_op_actor_fade_diffuse(void);
s32 script_op_4158D8_2(void); s32 script_run(void); 
void script_thread_run(ScriptThread *thread, ScriptState *parent);
void script_threads_run(ScriptThreads *threads);

s32 script_op_halt(void); s32 script_op_goto(void); s32 script_op_goto_far(void); s32 script_op_call(void);
s32 script_op_call_return(void); s32 script_op_call_drop(void); s32 script_op_run_file_script(void); s32 script_op_run_script(void);

}

/* The pool set at g_pool_set (view; game_317E20 has the full one). */
typedef struct UnkSlotSet2D9 {
    /* 0x00 */ char pad00[0x50];
    /* 0x50 */ void *slots[4];
} UnkSlotSet2D9;
extern "C" {
extern UnkSlotSet2D9 *g_pool_set;
void mem_set_resource_pool(void *slot);
s32 stage_clips_loading(Stage *stage);
s32 stage_entry_create(Stage *stage, s32 slot, s32 owner, s32, s32, s32, u32 flags);
s32 intlist_get(IntList *list, s32 i);
u32 scene_is_built(StageEntry *entry);
void actor_reapply_state(StageEntry *entry);
s32 pose_follow(Pose *pose, StageEntry *src);
StageEntry *entry_link_next(void *link);
s32 entry_link_flags(void *link);
void entry_chain_track_setup(StageEntry *entry, s32 arg, s32 mode, f32 r, f32 g, f32 b, f32 a);
u32 actor_clip_owner(StageEntry *entry);
s32 actor_set_clip(StageEntry *entry, s32 anim);
}
/* Puts the eight actors of row op[0] (actors 0, 10 or 20 on) on a circle of radius 80 around the
 * origin, 45 degrees apart, the first at the cursor's direction. script_op_actor_ring_turn turns it. */
s32 script_op_actor_ring_place(void) {
    WindowMenu *cursor = g_battle_mgr->menus[3];
    s32 code = g_script_data.code[g_script_data.pos];
    s32 i;
    Actor *actor;
    u8 dir;

    if (code == 0) {
        actor = g_board_actors;
    } else if (code == 1) {
        actor = &g_board_actors[10];
    } else {
        actor = &g_board_actors[20];
    }
    dir = cursor->cursor % 8;
    for (i = 0; i < 8; i++, dir += 7) {
        f64 angle;

        dir %= 8;
        actor->cur.pos.x = 80.0 * sin(angle = 3.141592f + 3.141592f * (45.0 * dir) / 180.0);
        actor->cur.pos.z = 80.0 * cos(angle);
        actor++;
    }
    g_script_data.pos += 1;
    return 1;
}

/* Points g_pad at the turn player's pad and turns that player's ring of eight actors (see
 * script_op_actor_ring_place) by 45 degrees from the pad, over several steps; handbook 3.1, gamenear3. */
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", script_op_actor_ring_turn);

#ifdef NON_MATCHING
/* Stores the cursor in the player's stat op[0] (unk13, unk11 or unk12) and makes actor cursor + 0,
 * 10 or 20 current; script_op_cursor_restore reads it back. */
s32 script_op_cursor_save(void) {
    s8 value = g_battle_mgr->menus[3]->index;
    u8 player = g_battle_state.vars.side;
    s32 code = g_script_data.code[g_script_data.pos];

    if (code == 0) {
        g_battle_state.players[player].unk13 = value;
        g_actor_selection.current = value;
    } else if (code == 1) {
        g_battle_state.players[player].element = value;
        g_actor_selection.current = value + 10;
    } else if (code == 2) {
        g_battle_state.players[player].unk12 = value;
        g_actor_selection.current = value + 20;
    }
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", script_op_cursor_save);
#endif

/* Sets the cursor to the player's stat op[0]. */
s32 script_op_cursor_restore(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 player = g_battle_state.vars.side;
    WindowMenu *cursor = g_battle_mgr->menus[3];

    g_script_data.regs[0].w = 1;
    if (op[0] == 0) {
        cursor->cursor = g_battle_state.players[player].unk13;
    } else if (op[0] == 1) {
        cursor->cursor = g_battle_state.players[player].element;
    } else {
        cursor->cursor = g_battle_state.players[player].unk12;
    }
    g_script_data.pos += 1;
    return 1;
}

/* Registers 0-2 = 1, the leader's file id 0x400 + 8 * the turn player's unk13 + op[1], and the
 * player. script_op_actor_restore_read_card forms the leaders' id the same way with unk12 in place of op[1].
 * The registers are the (group, id, owner) that script_op_actor_add and
 * script_op_actors_spawn_from_file take when their own operands are all ones. */
s32 script_op_player_read_leader(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 player = g_battle_state.vars.side;

    g_script_data.regs[0].w = 1;
    g_script_data.regs[1].w = 0x180;
    g_script_data.regs[1].w = op[1] + (g_battle_state.players[player].unk13 * 8 + 0x400);
    g_script_data.regs[2].w = player;
    g_script_data.pos += 2;
    return 1;
}

#ifdef NON_MATCHING
/* Calls setup(0, 0, 0, 0, b, 0) on an entry's track, and entry_chain_track_setup the same way on its
 * linked entry when the link flags have bit 1. */
inline void UnkStageEntry_fade(StageEntry *entry, f32 b) {
    if (entry_link_next(entry->unk120) != NULL && (entry_link_flags(entry_link_next(entry->unk120)->unk120) & 2)) {
        entry_chain_track_setup(entry_link_next(entry->unk120), 0, 0, 0.0f, 0.0f, b, 0.0f);
    }
    if (entry->track != NULL) {
        entry->track->setup(0, 0, 0.0f, 0.0f, b, 0.0f);
    }
}

/* NonMatching (docs/hard-functions.md): the prologue's load order and temporaries, one mov.s
 * group. Opcode: for actor op[0] other than 0 and 0x10 with op[1] == 0, creates the stage
 * entry 0x150 + its card record's byte 0x11 (+0x200 for owner 1), links it after the actor's
 * entry and refills the actor's id list with both; otherwise creates entry 0x1A0 + the owner
 * record's byte (players[].unk11) into regs[0], links it, fades it (-1) and gives it animation 9.
 * Returns 0x80 while waiting, 1 when done (pos += 2). */
s32 script_op_actor_add_linked_entry(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 i = actor_resolve_code(op[0], 0);
    Actor *actor;
    StageEntry **entries = g_stage->entries;
    StageEntry *lead = entries[(actor = &g_board_actors[i])->entry];
    CardData *record = &g_card_data[g_battle_state.cards[g_current_actor].word.id];

    if (i != 0 && i != 0x10 && op[1] == 0) {
        switch (g_script_data.step) {
        case 0:
            D_00493860 = record->unk11 + 0x150;
            if (actor->info->owner == 1) {
                D_00493860 += 0x200;
            }
            D_00493868 = stage_entry_create_short(g_stage, -1, (D_00493860 | 0x10000) & 0x7FFFFFFF, 0);
            g_script_data.step++;
        case 1:
            if (scene_is_built(g_stage->entries[D_00493868]) != 0) {
                StageEntry *first = g_stage->entryAt(actor->entry);
                StageEntry *second = g_stage->entryAt(D_00493868);

                if (first->next != NULL) {
                    first->next->prev = second;
                    second->next = first->next;
                }
                second->prev = first;
                first->next = second;
                actor_reapply_state(first);
                second->follow = pose_follow;
                second->leader = first;
                second->pose.t.flags |= 3;
                __dt__7IntNodeFv(actor->list.head, 1);
                actor->list.head = NULL;
                actor->list.count = 0;
                intlist_append(&actor->list, actor_clip_owner(first));
                intlist_append(&actor->list, actor_clip_owner(second));
                g_script_data.pos += 2;
                return 1;
            }
        }
        return 0x80;
    } else {
        switch (g_script_data.step) {
        case 0:
            D_00493860 = g_battle_state.players[actor->info->owner].element + 0x1A0;
            g_script_data.regs[0].w = stage_entry_create(g_stage, -1, (D_00493860 | 0x10000) & 0x7FFFFFFF, -2, 0, 0, 0);
            g_script_data.step++;
            break;
        case 1:
            if (scene_is_built(entries[g_script_data.regs[0].w]) != 0) {
                StageEntry *entry = g_stage->entries[g_script_data.regs[0].w];

                if (lead->next != NULL) {
                    lead->next->prev = entry;
                    entry->next = lead->next;
                }
                entry->prev = lead;
                lead->next = entry;
                actor_reapply_state(lead);
                entry->follow = pose_follow;
                entry->leader = lead;
                entry->pose.t.flags |= 3;
                UnkStageEntry_fade(entry, -1.0f);
                actor_set_clip(entry, 9);
                __dt__7IntNodeFv(actor->list.head, 1);
                actor->list.head = NULL;
                actor->list.count = 0;
                intlist_append(&actor->list, actor_clip_owner(lead));
                intlist_append(&actor->list, actor_clip_owner(entry));
                g_script_data.pos += 2;
                return 1;
            }
            break;
        }
        return 0x80;
    }
}

#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", script_op_actor_add_linked_entry);
#endif

/* Moves actors 20-29 (the ring row whose cursor is the turn player's stat unk12, then actors 28
 * and 29) to x = 90: step 0 starts each one's 40-frame animation there and fades the row's
 * actors other than the cursor's to 0x63 and actor 28 to 0x64; step 1 waits for the animations
 * and returns 0x81. What the move shows on screen is open. */
#ifdef NON_MATCHING
s32 script_op_4157B0_32(void) {
    u8 side = (s8)g_battle_state.vars.side & 1;
    f32 angle = 90.0f;
    u8 moving = 0;
    s32 i;

    switch (g_script_data.step) {
    case 0: {
        Actor *actor;

        for (i = 20; i < 28; i++) {
            actor = &g_board_actors[i];
            anim_stop_in_range(actor, &actor->cur.pos.y);
            anim_start((u32)actor, 0, (u32)actor, (u32)&angle, 7, 0, 0, 40.0f);
            if (g_battle_state.players[side].unk12 + 20 != i) {
                actor_fade_alpha(actor, 0x63, 0, 0x14, 0);
            }
        }
        actor = &g_board_actors[28];
        anim_stop_in_range(actor, &actor->cur.pos.y);
        anim_start((u32)actor, 0, (u32)actor, (u32)&angle, 7, 0, 0, 40.0f);
        actor_fade_alpha(actor, 0x64, 0, 0x14, 0);
        actor = &g_board_actors[29];
        anim_stop_in_range(actor, &actor->cur.pos.y);
        anim_start((u32)actor, 0, (u32)actor, (u32)&angle, 7, 0, 0, 40.0f);
        g_script_data.step++;
        return 0x80;
    }
    case 1:
        for (i = 20; i < 30; i++) {
            Actor *actor = &g_board_actors[i];

            if (anim_update_in_range(actor, &actor->cur.pos.y, 0, 0.0f) != 0) {
                moving = 1;
            } else {
                actor->cur.pos.x = 90.0f;
            }
        }
        if (moving) {
            return 0x80;
        }
        return 0x81;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", script_op_4157B0_32);
#endif

/* Registers 0-2 for actor op[1], in the (group, id, owner) form script_op_actor_add takes from
 * them: op[0], an id for its card (bit 3 cards 0x120 + 5 * the
 * record's low nibble + byte 0x11, card 0x115 0x180 + the nibble, else the card id; for the attacker
 * under flag 0x43A or with op[0] == 10 the id from D_00504090/file_entry_check_small) and its owner. */
s32 script_op_actor_read_card_group(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 i = actor_resolve_code(op[1], 0);
    CardData *record;
    Actor *actor = &g_board_actors[i];

    record = &g_card_data[i];

    if (flag_test(0x43A) != 0) {
        g_script_data.regs[0].w = op[0];
        g_script_data.regs[2].w = actor->info->owner;
        if (actor == g_attack.attacker) {
            g_script_data.regs[1].w = D_00504090.unk2;
        } else {
            ActorInfo *info = actor->info;

            if (info->bits10.bit3) {
                g_script_data.regs[1].w = record->element * 5 + 0x120 + record->unk11;
            } else {
                u16 id = info->id;

                if (id == 0x115) {
                    g_script_data.regs[1].w = record->element + 0x180;
                } else {
                    g_script_data.regs[1].w = id;
                }
            }
            D_00504090.unk6 = g_script_data.regs[1].w;
        }
        g_script_data.pos += 2;
        return 1;
    } else {
        ActorInfo *info;

        g_script_data.regs[0].w = op[0];
        info = actor->info;
        if (info->bits10.bit3) {
            g_script_data.regs[1].w = record->element * 5 + 0x120 + record->unk11;
        } else {
            u16 id = info->id;

            if (id == 0x115) {
                g_script_data.regs[1].w = record->element + 0x180;
            } else if (g_script_data.regs[0].w == 10) {
                if (actor == g_attack.attacker) {
                    if (flag_test(0x481) != 0) {
                        D_00504090.unk2 = file_entry_check_small(actor->info->id);
                    } else {
                        D_00504090.unk2 = file_entry_check_small(actor->info->id);
                    }
                    D_00504090.unk0 = D_00504090.unk2;
                    g_script_data.regs[1].w = D_00504090.unk2;
                } else {
                    g_script_data.regs[1].w = id;
                    D_00504090.unk6 = g_script_data.regs[1].w;
                }
            } else {
                g_script_data.regs[1].w = id;
            }
        }
        g_script_data.regs[2].w = actor->info->owner;
        g_script_data.pos += 2;
        return 1;
    }
}

/* Gives actor op[0] the card op[2..3] (owner = actor / 16; leaders 0 and 0x10 through
 * actor_card_variant_id and card 0x115) and marks its battle card slot present; registers 0-3 get op[1],
 * the call's result, the turn side and the actor. */
s32 script_op_actor_assign_card(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 id;
    s32 i = op[0];
    id = (u16)((op[3] << 8) | op[2]);
    Actor *actor = &g_board_actors[i];

    actor->info->owner = i / 16;
    g_script_data.regs[0].w = op[1];
    if (i == 0 || i == 0x10) {
        g_script_data.regs[1].w = actor_card_variant_id(actor, id);
        g_battle_state.cards[(u8)i].flags = 1;
        g_battle_state.cards[(u8)i].word.id = 0x115;
    } else {
        g_script_data.regs[1].w = actor_element_variant_id(actor, id);
        g_battle_state.cards[(u8)i].flags = 1;
        g_battle_state.cards[(u8)i].word.id = id;
    }
    g_actor_selection.current = i;
    g_script_data.regs[2].w = g_battle_state.vars.side;
    g_script_data.regs[3].w = (u8)i;
    g_script_data.pos += 4;
    return 1;
}

#ifdef NON_MATCHING
/* With op[0] set, gives the turn player's present actors that can pay their cost mode 1 at 0x155
 * and dims those that cannot act (actor_dim_if_cannot_act); with op[0] clear, every present actor
 * that can pay and has a mode gets mode 3. */
s32 script_op_4157B0_35(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 first = 0;
    s32 last = 0x10;
    s32 i;

    if (g_battle_state.vars.side == 1) {
        first += 0x10;
        last += 0x10;
    }
    if (op[0] != 0) {
        for (i = first; i < last; i++) {
            Actor *actor = &g_board_actors[i];

            if ((actor->flags & 1) && actor_can_pay_cost(actor) != 0) {
                actor->fields155.mode = 1;
            }
        }
    } else {
        for (i = 0; i < 0x20; i++) {
            Actor *actor = &g_board_actors[i];

            if ((actor->flags & 1) && actor_can_pay_cost(actor) != 0 && actor->fields155.mode != 0) {
                actor->fields155.mode = 3;
            }
        }
    }
    if (op[0] != 0) {
        for (i = first; i < last; i++) {
            Actor *actor = &g_board_actors[i];

            if (actor->flags & 1) {
                actor_dim_if_cannot_act(actor, 0x1E);
            }
        }
    }
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", script_op_4157B0_35);
#endif

/* Script opcode (2 bytes, 4 with op[0] 2): swaps actor op[1]'s stage entry for the one of its HP variant (the ids of
 * actor_card_variant_id_pct, or actor_element_variant_id_pct with info bit 3 of byte 0x10, which add
 * 0x800 or 2 under 50% HP). The HP percent is info hp over maxHp, after the attacker state's damage
 * (code 0xFB) or its 0x0A (code 0xFC); game flag 0x49A forces hp 1 and maxHp 100. By op[0]:
 * - 2: clears g_hp_variant_entry and steps 4 when the variant must change (state field of info byte 0x11
 *   0 and under 50%: g_hp_variant_state = 2; above 0 and 50% or more: 0); else jumps by op[2..3].
 * - 1: waits for stage_clips_loading, creates the variant's entry (stage_entry_create, id | 0x10000)
 *   into g_hp_variant_entry and puts it in the actor's id list at 0x210; then waits for scene_is_built.
 * - 0: rebinds the actor to that entry (actor_remove, actor_spawn with its owner | 0x80), moving over
 *   the object linked at 0x128 (actor_reapply_state, pose_follow), its place and angle, then
 *   actor_show, actor_set_clip(6), actor_set_card and the info state g_hp_variant_state. Returns 0x80 while
 *   waiting, else 1. */
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", script_op_actor_swap_hp_variant);

/* Fits the model of actor code 0x1E to the attack target's card: unless the target's info has
 * bit 3, a card below 0x115 with a g_card_model_fit record other than the default scales it by
 * scale / 100 (through its entry's matrix when actor_build_remap succeeds) and moves it to the
 * record's offsets / 10 (z less 95). Returns 1. */
#ifdef NON_MATCHING
s32 battle_fit_target_model(void) {
    ActorInfo *info = g_attack.target->info;

    if (info->bits10.bit3) {
        return 1;
    }
    if (info->id < 0x115) {
        CardModelFit *fit = &g_card_model_fit[info->id];
        f32 scale = (u32)fit->scale / 100.0f;
        f32 x = -(f32)fit->offsetX / 10.0f;
        f32 y = fit->offsetY / 10.0f;
        f32 z = fit->offsetZ / 10.0f - 95.0f;

        if (scale != 1.0f || x != 0.0f || y != 0.0f || z != 0.0f) {
            UnkTime2D9 time = D_004158B8;
            Actor *actor = &g_board_actors[actor_resolve_code(0x1E, 0)];
            igVec3f size;
            StageEntry *entry;
            igVec4f pos;

            size.x = scale;
            size.y = scale;
            size.z = scale;
            func_001DA270(&D_004FE8C0, &size);
            entry = g_stage->entries[actor->entry];
            if (entry->model) {
                if (actor_build_remap(entry, &time, 1) > 0) {
                    igMatrix44f matrix(D_004FE8C0);
                    entry_set_object_matrix(entry, NULL, &matrix);
                } else {
                    igVec4f s;
                    s.x = size.x;
                    s.y = size.y;
                    s.z = size.z;
                    s.w = 1.0f;
                    xform_scale_to(actor, &s, 0, 0);
                }
            }
            pos.x = x;
            pos.y = y;
            pos.z = z;
            pos.w = 1.0f;
            xform_move_to(actor, &pos, 0, 0);
        }
        return 1;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", battle_fit_target_model);
#endif

/* Waits until the track of actor op[0] ends or the timer passes op[1..2]. */
s32 script_op_actor_wait_track(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    Actor *actor = &g_board_actors[(u8)actor_resolve_code(op[0], 0)];
    s16 time = (op[2] << 8) | op[1];

    if (track_check_end(g_stage->entries[actor->entry]->track) != 0 || g_script_data.timer >= time) {
        g_script_data.pos += 3;
        return 1;
    }
    return 0x80;
}

/* Stores the signed 16-bit op[1..2] at 0x9C of actor op[0]'s entry track, when it has one. */
s32 script_op_4157B0_39(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    Actor *actor = &g_board_actors[actor_resolve_code(op[0], 0)];
    Track *track = g_stage->entries[actor->entry]->track;

    if (track != NULL) {
        track->unk9C = (s16)((op[2] << 8) | op[1]);
    }
    g_script_data.pos += 3;
    return 1;
}

/* Fills registers 0-2 with 1, 0x190 + the turn player's stat unk13, and the player (the group, id and
 * owner script_op_actor_add reads; see script_op_player_read_leader). Takes no operands. */
s32 script_op_4157B0_40(void) {
    u8 player;

    g_script_data.regs[0].w = 1;
    player = g_battle_state.vars.side;
    g_script_data.regs[1].w = g_battle_state.players[player].unk13 + 0x190;
    g_script_data.regs[2].w = player;
    return 1;
}

#ifdef NON_MATCHING
/* With op[0] set, spawns actor op[2] as a copy of actor op[1] (same entry and owner, state from
 * 0x134 and info copied, same pose); otherwise removes actor op[1], dropping its four attachments
 * and resetting its entry's colour to white. */
s32 script_op_actor_copy_or_remove(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    if (op[0] != 0) {
        Actor *src = &g_board_actors[actor_resolve_code(op[1], 0)];
        s32 i = actor_resolve_code(op[2], 0);
        Actor *dst;

        actor_spawn((u8)i, src->entry, src->info->owner);
        dst = &g_board_actors[i];
        memcpy(&dst->pad134, &src->pad134, 0x3C);
        memcpy(dst->info, src->info, 0x24);
        xform_move_to(dst, src, 0, 0);
        g_script_data.pos += 3;
        return 1;
    } else {
        s32 i = actor_resolve_code(op[1], 0);
        Actor *actor = &g_board_actors[i];
        s32 j;
        igVec4f color;

        for (j = 0; j < 4; j++) {
            if (actor->unk108[j] != NULL) {
                actor_clip_slot_clear(actor, j);
            }
        }
        color.x = 1.0f;
        color.y = 1.0f;
        color.z = 1.0f;
        color.w = 1.0f;
        xform_scale_to(g_stage->entries[actor->entry], &color, 0, 0);
        actor->entry = 0xFFFF;
        actor_remove((u8)i);
        g_script_data.pos += 2;
        return 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", script_op_actor_copy_or_remove);
#endif

/* Jumps to op[1..2] when actor op[0] has bit 3 set or is a leader (0 or 0x10). */
s32 script_op_4157B0_42(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 i = actor_resolve_code(op[0], 0);
    Actor *actor = &g_board_actors[i];

    if (actor->info->bits10.bit3 || i == 0 || i == 0x10) {
        g_script_data.pos = (s16)((op[2] << 8) | op[1]);
    }
    g_script_data.pos += 3;
    return 1;
}

/* Moves the cell (*x, *z) to the nearest free cell with the turn player's side flag when an actor
 * stands on it; script_op_select_unplaced_card places the next card there.
 * - Clears bit 0 of every cell's bits, then sets it under each of the 32 board actors present
 *   (flags 0x78 bit 0; cell from the position x and z over 10).
 * - When the given cell is marked, picks among the unmarked cells that board_cell_solid_at accepts
 *   and that have flag 0x200 (g_battle_player 0) or 0x400 (player 1) the one nearest by squared
 *   distance; a free given cell is kept. The two flags most likely mark each side's own cells
 *   (read38, game_37E970). */
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", board_cell_nearest_free);

/* Picks the turn player's next card that has no actor on the board yet: for the first card slot
 * whose card is present and whose actor has flags bit 0 clear, it makes that slot the one-entry
 * list g_menu_list (menu count 1), moves the two board markers to the cell board_cell_nearest_free
 * picks from (op[2], op[3]) (0xFF: the menu's cell) and returns 0x81; with none left, jumps by
 * op[0..1]. */
s32 script_op_select_unplaced_card(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i = 0;
    s32 last = 0x10;
    u8 x = op[2];
    u8 z = op[3];

    if (g_battle_state.vars.side == 1) {
        i += 0x10;
        last += 0x10;
    }
    x = op[2] == 0xFF ? g_actor_set.menu.unk1F : op[2];
    z = op[3] == 0xFF ? g_actor_set.menu.unk20 : op[3];
    for (; i < last; i++) {
        if ((g_battle_state.cards[i].flags & 1) && !(g_board_actors[i].flags & 1)) {
            igVec4f pos;
            igVec4f pos2;

            g_menu_list.entries[0] = i;
            g_actor_set.menu.index = 0;
            g_actor_set.menu.unk04 = 0;
            g_actor_set.menu.count = 1;
            board_cell_nearest_free(&x, &z);
            board_marker_move_to_cell(&g_board_marker, x, z);
            pos.x = g_board_marker.pos.x;
            pos.y = g_board_marker.pos.y;
            pos.z = g_board_marker.pos.z;
            pos.w = 1.0f;
            xform_move_to(g_board_marker.entries[0], &pos, 0, 0);
            pos2.x = g_board_marker.pos.x;
            pos2.y = g_board_marker.pos.y;
            pos2.z = g_board_marker.pos.z;
            pos2.w = 1.0f;
            xform_move_to(g_board_marker.entries[1], &pos2, 0, 0);
            g_script_data.pos += 4;
            return 0x81;
        }
    }
    g_script_data.pos += (s16)((op[1] << 8) | op[0]);
    return 1;
}

#ifdef NON_MATCHING
/* Puts actor op[0] at the centre of cell (op[1], op[2]), at the cell's height (byte 0xC * 1.25),
 * facing its side's angle from the battle state (swapped by bit 1 of 0x18A). */
s32 script_op_actor_place_on_cell(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 x = op[1];
    u8 y = op[2];
    u8 id = actor_resolve_code(op[0], 0);
    Board *table = g_board;
    igVec4f pos;
    s32 angle;

    pos.x = x * 10 + 5;
    pos.z = y * 10 + 5;
    pos.y = 1.25f * table->cells[x + y * table->grids[table->gridIndex]->w].height;
    g_board_actors[id].baseY = pos.y;
    if (id < 0x10) {
        if (!g_battle_state.vars.bits18A.bit1) {
            angle = g_battle_state.vars.unk190[0];
        } else {
            angle = g_battle_state.vars.unk190[1];
        }
    } else {
        if (!g_battle_state.vars.bits18A.bit1) {
            angle = g_battle_state.vars.unk190[1];
        } else {
            angle = g_battle_state.vars.unk190[0];
        }
    }
    func_0032D640(id, &pos, 3.141592f * (f32)angle / 180.0f);
    g_script_data.pos += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", script_op_actor_place_on_cell);
#endif

/* Stores the turn player's leader's cell (position / 10) in the menu's cell bytes 0x1F and 0x20,
 * which script_op_select_unplaced_card starts from. */
s32 script_op_menu_cell_from_leader(void) {
    u8 i = 0;
    Actor *actor;

    if (g_battle_state.vars.side != 0) {
        i += 0x10;
    }
    actor = &g_board_actors[i];
    g_actor_set.menu.unk1F = actor->cur.pos.x / 10.0f;
    g_actor_set.menu.unk20 = actor->cur.pos.z / 10.0f;
    g_script_data.pos += 2;
    return 1;
}

#ifdef NON_MATCHING
/* Calls actor_refresh_dim on each present actor (flags bit 0, not 0x8000) that op[0] names: all 32 for
 * 0xFF, every actor of an owner for 0x40-0x7F, else the one actor_resolve_code gives. */
s32 script_op_actors_refresh_dim(void) {
    u8 code = g_script_data.code[g_script_data.pos];
    s32 i;

    for (i = code == 0xFF ? 0 : actor_resolve_code(code, 0); i >= 0;) {
        Actor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !(actor->flags & 0x8000)) {
            actor_refresh_dim(actor);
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
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", script_op_actors_refresh_dim);
#endif

/* Drives the entry faders (the trail of fading copies at a stage entry's 0x144) of each present
 * actor op[1] names (0xFF all, as script_op_actors_refresh_dim): op[0] 1 makes the fader on first use and
 * starts it with the times op[2] and op[3] and the count op[4], 0 deletes it, 2 restarts it and 3
 * clears its bit 0. Asm only. */
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", script_op_actors_fader);

#ifdef NON_MATCHING
/* For each present actor op[1] names (as script_op_actors_refresh_dim), calls one of four g_effect_list
 * functions on its entry by op[0] (effect_list_remove_id, effect_list_set_entry, effect_list_show, effect_list_set_value; the
 * last three with op[2]). */
s32 script_op_actors_effect(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 code = op[1];
    s32 i;

    for (i = code == 0xFF ? 0 : actor_resolve_code(code, 0); i >= 0;) {
        Actor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !(actor->flags & 0x8000)) {
            u16 entry = actor->entry;

            switch (op[0]) {
            case 1:
                effect_list_set_entry(g_effect_list, entry, op[2]);
                break;
            case 0:
                effect_list_remove_id(g_effect_list, entry);
                break;
            case 2:
                effect_list_show(g_effect_list, entry, op[2]);
                break;
            case 3:
                effect_list_set_value(g_effect_list, entry, (u32)op[2]);
                break;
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
    switch (op[0]) {
    case 0:
        g_script_data.pos += 2;
        break;
    case 1:
    case 2:
    case 3:
        g_script_data.pos += 3;
        break;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", script_op_actors_effect);
#endif

#ifdef NON_MATCHING
/* Registers 0-3 (group, id, owner, slot; the form script_op_actor_add takes) for actor op[0] as
 * script_op_actor_card_restore fills them (card restored, actor_card_variant_id
 * or actor_element_variant_id by the D_0041AB90 record's bit), with a stat-based value for the leaders 0 and
 * 0x10 instead. */
s32 script_op_actor_restore_read_card(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 id = actor_resolve_code(op[0], 0);
    Actor *actor = &g_board_actors[id];
    u8 side = id / 16;

    g_script_data.regs[0].w = 1;
    g_script_data.regs[2].w = g_battle_state.vars.side;
    if (id == 0 || id == 0x10) {
        g_script_data.regs[1].w = (g_battle_state.players[side].unk13 << 3) + 0x400 + g_battle_state.players[side].unk12;
    } else {
        u16 card = actor->info->id;

        if (card == 0x115) {
            s32 level = actor->info->level;
            u8 rank;

            if (level < 3) {
                rank = 0;
            } else if (level < 6) {
                rank = 1;
            } else if (level < 8) {
                rank = 2;
            } else {
                rank = 3;
            }
            card = rank + (actor->element << 2) + 0x136;
        }
        if (D_0041AB90[card].sub == 0) {
            actor_set_card(actor, g_battle_state.cards[id].word.id, 1);
            g_script_data.regs[1].w = actor_element_variant_id(actor, actor->info->id);
            g_script_data.regs[2].w = actor->info->owner;
            g_script_data.regs[2].w |= 0x80;
        } else {
            actor_set_card(actor, g_battle_state.cards[id].word.id, 1);
            g_script_data.regs[1].w = actor_card_variant_id(actor, actor->info->id);
            g_script_data.regs[2].w = actor->info->owner;
            g_script_data.regs[2].w |= 0x80;
        }
    }
    g_script_data.regs[3].w = id;
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", script_op_actor_restore_read_card);
#endif

/* Calls actor_clip_slot_set on actor op[0]'s attachment slot op[1] with the clip of a stage entry from
 * one of the actor's id lists (op[3] picks the list, op[4] the item). */
s32 script_op_actor_clip_slot_set(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 index = actor_resolve_code(op[0], 0);
    u8 slot = op[1];
    s32 id = op[4];
    Actor *actor = &g_board_actors[index];

    switch (op[3]) {
    case 0:
        id = actor->ids0;
        break;
    case 1:
        id = actor->ids1.v[(u8)id];
        break;
    case 2:
        id = actor->ids2.v[(u8)id];
        break;
    case 3:
        id = actor->ids3.v[(u8)id];
        break;
    case 4:
        id = actor->ids4.v[(u8)id];
        break;
    }
    actor_clip_slot_set(actor, slot, &g_stage->clips[g_stage->entries[(u8)id]->clip]);
    g_script_data.pos += 5;
    return 1;
}

#ifdef NON_MATCHING
/* Over six steps, sets the third rotation angle of every actor in g_actor_set's mask to the step's
 * angle (degrees) from D_004158C0, keeping the other two; returns 1 after step 5. */
s32 script_op_marked_actors_rotate_z(void) {
    AngleTable angles = D_004158C0;
    igVec4f rot;
    s32 i;

    for (i = 0; i < 0x20; i++) {
        if (g_actor_set.mask & (1 << i)) {
            Actor *actor = &g_board_actors[i];
            f32 *cur = xform_get_angles(actor);

            rot.x = cur[0];
            rot.y = cur[1];
            rot.z = 3.141592f * angles.values[g_script_data.step] / 180.0f;
            rot.w = 1.0f;
            xform_turn_to_angles(actor, &rot, 0, 0);
        }
    }
    if (g_script_data.step == 5) {
        return 1;
    }
    g_script_data.step++;
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", script_op_marked_actors_rotate_z);
#endif

#ifdef NON_MATCHING
/* Copies the level and experience of each of the first 16 board actors back into its battle card
 * record, the card's item record and that item's part record (cards with id 0x115 have no item:
 * their part record is the fixed 0x115 * 5). */
s32 script_op_cards_store_actor_levels(void) {
    Actor *actor = g_board_actors;
    s32 i;
    ActorInfo *info;
    BattleItem *item;
    BattlePart *part;
    u8 level;
    u8 exp;

    for (i = 0; i < 16; i++, actor++) {
        if (g_battle_state.cards[i].flags & 1) {
            if (g_battle_state.cards[i].word.id == 0x115) {
                info = actor->info;
                level = info->level;
                exp = info->exp;
                g_battle_state.cards[i].word.level = level;
                g_battle_state.cards[i].exp = exp;
                g_battle_state.parts[0x115 * 5].unk0_8 = level;
                g_battle_state.parts[0x115 * 5].unk0_1 = exp;
            } else {
                info = actor->info;
                item = &g_battle_state.items[g_battle_state.cards[i].unk4];
                level = info->level;
                exp = info->exp;
                g_battle_state.cards[i].word.level = level;
                g_battle_state.cards[i].exp = exp;
                part = &g_battle_state.parts[item->sub + item->id * 5];
                item->level = level;
                item->unk2_4 = exp;
                part->unk0_8 = level;
                part->unk0_1 = exp;
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", script_op_cards_store_actor_levels);
#endif

/* Byte for byte the same code as script_op_4157B0_32 (see there). */
#ifdef NON_MATCHING
s32 script_op_4157B0_53(void) {
    u8 side = (s8)g_battle_state.vars.side & 1;
    f32 angle = 90.0f;
    u8 moving = 0;
    s32 i;

    switch (g_script_data.step) {
    case 0: {
        Actor *actor;

        for (i = 20; i < 28; i++) {
            actor = &g_board_actors[i];
            anim_stop_in_range(actor, &actor->cur.pos.y);
            anim_start((u32)actor, 0, (u32)actor, (u32)&angle, 7, 0, 0, 40.0f);
            if (g_battle_state.players[side].unk12 + 20 != i) {
                actor_fade_alpha(actor, 0x63, 0, 0x14, 0);
            }
        }
        actor = &g_board_actors[28];
        anim_stop_in_range(actor, &actor->cur.pos.y);
        anim_start((u32)actor, 0, (u32)actor, (u32)&angle, 7, 0, 0, 40.0f);
        actor_fade_alpha(actor, 0x64, 0, 0x14, 0);
        actor = &g_board_actors[29];
        anim_stop_in_range(actor, &actor->cur.pos.y);
        anim_start((u32)actor, 0, (u32)actor, (u32)&angle, 7, 0, 0, 40.0f);
        g_script_data.step++;
        return 0x80;
    }
    case 1:
        for (i = 20; i < 30; i++) {
            Actor *actor = &g_board_actors[i];

            if (anim_update_in_range(actor, &actor->cur.pos.y, 0, 0.0f) != 0) {
                moving = 1;
            } else {
                actor->cur.pos.x = 90.0f;
            }
        }
        if (moving) {
            return 0x80;
        }
        return 0x81;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", script_op_4157B0_53);
#endif

/* Sets (op[1] set) or clears flag 0x160 + actor. */
s32 script_op_actor_flag_set(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 i = actor_resolve_code(op[0], 0);

    if (op[1] != 0) {
        flag_set(i + 0x160);
    } else {
        flag_clear(i + 0x160);
    }
    g_script_data.pos += 2;
    return 1;
}

/* Jumps by op[1..2] when actor op[0] is leader 0 with flag 0x15C or leader 0x10 with flag 0x15D. */
s32 script_op_jump_if_leader_flag(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 i = actor_resolve_code(op[0], 0);

    if ((i == 0 && flag_test(0x15C)) || (i == 0x10 && flag_test(0x15D))) {
        g_script_data.pos += 1;
        g_script_data.pos += (s16)((op[2] << 8) | op[1]);
        return 1;
    } else {
        g_script_data.pos += 3;
        return 1;
    }
}

/* Gives actor op[0] its battle card slot's card again (actor_set_card), sets info bit 3 and fills
 * registers 0-3 with 1, actor_element_variant_id's result, the owner | 0x80 and the actor. */
s32 script_op_actor_card_restore(void) {
    Actor *actor;
    s32 i = (u8)actor_resolve_code(g_script_data.code[g_script_data.pos], 0);

    actor = &g_board_actors[i];

    g_script_data.regs[0].w = 1;
    actor_set_card(actor, g_battle_state.cards[i].word.id, 1);
    actor->info->bits10.bit3 = 1;
    g_script_data.regs[1].w = actor_element_variant_id(actor, actor->info->id);
    g_script_data.regs[2].w = actor->info->owner;
    g_script_data.regs[2].w |= 0x80;
    g_script_data.regs[3].w = i;
    g_script_data.pos += 1;
    return 1;
}

#ifdef NON_MATCHING
/* NonMatching (docs/hard-functions.md): known difference 15 (ori/and mask), case 0's slot
 * index and two mov.s. Opcode: creates two stage entries from op[1]'s actor's id list (items 0
 * and 1; the first becomes op[0]'s actor's entry, the second is kept in regs[1]), then links
 * the second after the first, makes it follow it, fades both (track setup) and gives the
 * second animation 9 when its owner id is 0x1A0-0x1A7. Returns 0x80 while waiting, 1 when
 * done (pos += 3). */
s32 script_op_actor_create_linked_pair(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 i = actor_resolve_code(op[0], 0);
    s32 n = actor_resolve_code(op[1], 0);
    Actor *actor = &g_board_actors[i];
    Actor *src = &g_board_actors[n];
    StageEntry *lead;
    StageEntry *entry;

    switch (g_script_data.step) {
    case 0:
        mem_set_resource_pool(g_pool_set->slots[op[2]]);
        g_script_data.step++;
    case 1:
        if (stage_clips_loading(g_stage) != 0) {
            return 0x80;
        }
        actor->entry = stage_entry_create(g_stage, -1, intlist_get(&src->list, 0), -2, 0, 0, 0x08000000);
        g_script_data.step++;
    case 2:
        if (scene_is_built(g_stage->entries[actor->entry]) == 0) {
            break;
        }
        g_script_data.step++;
    case 3:
        if (stage_clips_loading(g_stage) != 0) {
            return 0x80;
        }
        g_script_data.regs[1].w = stage_entry_create(g_stage, -1, intlist_get(&src->list, 1), -2, 0, 0, 0x08000000);
        g_script_data.step++;
    case 4:
        if (scene_is_built(g_stage->entries[g_script_data.regs[1].w]) != 0) {

            lead = g_stage->entryAt(actor->entry);
            entry = g_stage->entryAt(g_script_data.regs[1].w);

            if (lead->next != NULL) {
                lead->next->prev = entry;
                entry->next = lead->next;
            }
            entry->prev = lead;
            lead->next = entry;
            actor_reapply_state(entry);
            entry->follow = pose_follow;
            entry->leader = lead;
            entry->pose.t.flags |= 3;
            if (entry_link_next(lead->unk120) != NULL && (entry_link_flags(entry_link_next(lead->unk120)->unk120) & 2)) {
                entry_chain_track_setup(entry_link_next(lead->unk120), 0, 0, 0.0f, 0.0f, -2.0f, 0.0f);
            }
            if (lead->track != NULL) {
                lead->track->setup(0, 0, 0.0f, 0.0f, -2.0f, 0.0f);
            }
            if (entry_link_next(entry->unk120) != NULL && (entry_link_flags(entry_link_next(entry->unk120)->unk120) & 2)) {
                entry_chain_track_setup(entry_link_next(entry->unk120), 0, 0, 0.0f, 0.0f, -2.0f, 0.0f);
            }
            if (entry->track != NULL) {
                entry->track->setup(0, 0, 0.0f, 0.0f, -2.0f, 0.0f);
            }
            if ((actor_clip_owner(entry) & 0xFFFF) >= 0x1A0 && (actor_clip_owner(entry) & 0xFFFF) < 0x1A8) {
                actor_set_clip(entry, 9);
            }
            actor_spawn((u8)i, actor->entry, src->info->owner);
            mem_set_resource_pool(g_pool_set->slots[0]);
            g_script_data.pos += 3;
            return 1;
        }
        break;
    }
    return 0x80;
}

#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", script_op_actor_create_linked_pair);
#endif

/* Sub-opcode dispatcher: runs handler g_script_subop of jtbl_004158D8 (the colour of actor op[0]'s
 * entry) and returns its result. */
s32 script_op_actor_color(void) {
    return jtbl_004158D8[g_script_data.args[0]]();
}

#ifdef NON_MATCHING
/* Sets the tint of actor op[0]'s entry: to op[1..4] at once, then to op[5..8] over the time
 * op[9..10] with the mode op[11..14]. Colours are offset by the current grid's and saturate. */
s32 script_op_actor_fade_color(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 from[4];
    u8 to[4];
    s32 i = actor_resolve_code(op[0], 0);
    u32 mode = (op[14] << 24) | (op[13] << 16) | (op[12] << 8) | op[11];
    Actor *actor = &g_board_actors[i];
    BoardGrid *grid = g_board->grids[g_board->gridIndex];
    u16 time = (op[10] << 8) | op[9];
    s32 sum;

    sum = op[1] + grid->clearColor.r;
    from[0] = sum >= 0x100 ? 0xFF : sum;
    sum = op[2] + grid->clearColor.g;
    from[1] = sum >= 0x100 ? 0xFF : sum;
    sum = op[3] + grid->clearColor.b;
    from[2] = sum >= 0x100 ? 0xFF : sum;
    from[3] = op[4];
    sum = op[5] + grid->clearColor.r;
    to[0] = sum >= 0x100 ? 0xFF : sum;
    sum = op[6] + grid->clearColor.g;
    to[1] = sum >= 0x100 ? 0xFF : sum;
    sum = op[7] + grid->clearColor.b;
    to[2] = sum >= 0x100 ? 0xFF : sum;
    to[3] = op[8];
    actor_fade_color(g_stage->entries[actor->entry], from, 0, 0);
    actor_fade_color(g_stage->entries[actor->entry], to, time, mode);
    g_script_data.pos += 15;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", script_op_actor_fade_color);
#endif

#ifdef NON_MATCHING
/* The diffuse twin of script_op_actor_fade_color: sets the diffuse light colour of actor op[0]'s
 * entry (actor_fade_diffuse) to op[1..4] at once, then fades it to op[5..8] over the time
 * op[9..10] with the mode op[11..14]. Red, green and blue are offset by the current grid's
 * lightColor and saturate at 0xFF; alpha is taken as it is. Takes 15 bytes. */
s32 script_op_actor_fade_diffuse(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 from[4];
    u8 to[4];
    s32 i = actor_resolve_code(op[0], 0);
    u32 mode = (op[14] << 24) | (op[13] << 16) | (op[12] << 8) | op[11];
    Actor *actor = &g_board_actors[i];
    BoardGrid *grid = g_board->grids[g_board->gridIndex];
    u16 time = (op[10] << 8) | op[9];
    s32 sum;

    sum = op[1] + grid->lightColor.r;
    from[0] = sum >= 0x100 ? 0xFF : sum;
    sum = op[2] + grid->lightColor.g;
    from[1] = sum >= 0x100 ? 0xFF : sum;
    sum = op[3] + grid->lightColor.b;
    from[2] = sum >= 0x100 ? 0xFF : sum;
    from[3] = op[4];
    sum = op[5] + grid->lightColor.r;
    to[0] = sum >= 0x100 ? 0xFF : sum;
    sum = op[6] + grid->lightColor.g;
    to[1] = sum >= 0x100 ? 0xFF : sum;
    sum = op[7] + grid->lightColor.b;
    to[2] = sum >= 0x100 ? 0xFF : sum;
    to[3] = op[8];
    actor_fade_diffuse(g_stage->entries[actor->entry], from, 0, 0);
    actor_fade_diffuse(g_stage->entries[actor->entry], to, time, mode);
    g_script_data.pos += 15;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", script_op_actor_fade_diffuse);
#endif

/* Calls func_0033AFB0 on actor op[0]'s entry (another colour call of the same group; its effect is
 * open). */
s32 script_op_4158D8_2(void) {
    Actor *actor = &g_board_actors[actor_resolve_code(g_script_data.code[g_script_data.pos], 0)];

    func_0033AFB0(g_stage->entries[actor->entry]);
    g_script_data.pos += 1;
    return 1;
}

/* Starts script `which` of the file, with an empty call stack, and creates the thread table. */
void script_start(s32 which) {
    g_script_data.buf0 = D_00493890;
    g_script_data.buf1 = D_0049A890;
    g_script_data.code = (u8 *)D_0044D070 + D_0044D070[which & 3];
    g_script_data.pos = 0;
    g_script_data.timer2 = 0;
    g_script_data.depth = 0;
    g_script_data.op = 0xFF;
    g_script_data.unk4E = 0;
    g_script_data.unk70 = 0;
    g_script_data.unk71 = 0;
    if (g_script_threads == NULL) {
        ScriptThreads *threads = (ScriptThreads *)operator_new(0x40C);

        if (threads != NULL) {
            memset(threads, 0, 0x40C);
        }
        g_script_threads = threads;
    }
}

/* The interpreter's run loop, called once a frame (game_frame) and for each thread
 * (script_thread_run). While no instruction is held (op 0xFF) it copies the next g_script_op_sizes[op]
 * bytes into op and args; then it calls handler g_script_ops[op]. A result with bit 0 moves the code
 * past the instruction, one of 0x80 or more ends the loop until the next call. It also advances the
 * running timer and handles the skip bits of g_script_options from the pad. */
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", script_run);

/* A jump table in the script: goes to the signed offset in entry n of the 16-bit table at the
 * current position, counted from that entry. Returns 1. */
s32 script_jump_switch(s32 n) {
    u8 *entry = &g_script_data.code[g_script_data.pos] + n * 2;

    g_script_data.pos += (s16)((entry[1] << 8) | entry[0]);
    g_script_data.pos += n * 2;
    return 1;
}

/* Goes to the signed offset in entry n of the 16-bit table at position `base`, counted from that
 * entry. Returns 1. */
s32 script_jump_table(s32 n, s32 base) {
    s16 pos = base + n * 2;

    g_script_data.pos = pos + (s16)(g_script_data.code[pos] + (g_script_data.code[pos + 1] << 8));
    return 1;
}

/* Resets the variable blocks by mode: 0 clears all four, 1 frees every block's buffers and clears
 * them, 2 clears the current block, 3 frees and clears it, 4 only frees its buffers. */
void script_vars_reset(s32 mode) {
    s32 i;

    switch (mode) {
    case 0:
        memset(g_script_var_blocks, 0, 0xB0);
        g_script_vars = g_script_var_blocks;
        break;
    case 1:
        g_script_vars = g_script_var_blocks;
        for (i = 0; i < 4; i++) {
            script_vars_free();
            g_script_vars += 11;
        }
        memset(g_script_var_blocks, 0, 0xB0);
        g_script_vars = g_script_var_blocks;
        break;
    case 2:
        memset(g_script_vars, 0, 0x2C);
        break;
    case 3:
        script_vars_free();
        memset(g_script_vars, 0, 0x2C);
        break;
    case 4:
        script_vars_free();
        break;
    }
}

/* Moves to the next (or previous) of the four variable blocks of g_script_var_blocks, wrapping around;
 * the value at 0x20 goes along. */
void script_vars_switch(s32 n) {
    s32 *block = g_script_vars + n * 11;
    s32 value = g_script_vars[8];

    if (block < g_script_var_blocks) {
        g_script_vars = g_script_var_blocks + 33;
    } else if (block >= g_script_var_blocks + 44) {
        g_script_vars = g_script_var_blocks;
    } else {
        g_script_vars = block;
    }
    g_script_vars[8] = value;
}

/* Allocates the block's buffer `slot`, freeing the one it had; bit `slot` of 0x28 marks it. */
s32 script_vars_alloc(u8 slot, s32 size) {
    s32 mask = 1 << slot;

    if (g_script_vars[10] & mask) {
        if (g_script_vars[slot] != 0) {
            func_0014F610((void *)g_script_vars[slot]);
        }
    }
    g_script_vars[10] |= mask;
    g_script_vars[slot] = (s32)operator_new(size);
    return g_script_vars[slot];
}

/* Frees the buffers the current variable block owns (the bits of word 10) and clears their words. */
void script_vars_free(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        s32 mask = 1 << i;

        if (g_script_vars[10] & mask) {
            if (g_script_vars[i] != 0) {
                func_0014F610((void *)g_script_vars[i]);
            }
            g_script_vars[10] &= ~mask;
            g_script_vars[i] = 0;
        }
    }
}

/* Runs one script thread: loads its saved state (and, given a parent state, the parent's two work
 * buffers) into g_script_data and the current variable block, calls script_run, and saves the
 * state back into the thread. g_script_var_blocks is pointed at the thread's own variable copy.
 * The value and owner words (0x94, 0x98) stay out of the copy, and the registers are copied
 * twice each way, once as a block and once word by word, as the game does. */
void script_thread_run(ScriptThread *thread, ScriptState *parent) {
    if (parent != NULL) {
        thread->buf0 = parent->buf0;
        thread->buf1 = parent->buf1;
    }
    g_script_data.code = thread->code;
    g_script_data.buf0 = thread->buf0;
    g_script_data.buf1 = thread->buf1;
    D_0048FD4C = thread->stack;
    g_script_data.depth = thread->depth;
    g_script_data.unk4E = thread->unk4E;
    g_script_data.step = thread->step;
    g_script_data.timer2 = thread->timer2;
    g_script_data.timer = thread->timer;
    g_script_data.pos = thread->pos;
    D_0048FDA0 = thread->instr;
    g_script_data.unk70 = thread->unk70;
    g_script_data.unk71 = thread->unk71;
    D_0048FDB4 = thread->regs;
    g_script_var_blocks = thread->vars;
    g_script_vars = thread->curVars;
    g_script_data.regs[0].w = thread->regs.items[0].w;
    g_script_data.regs[1].w = thread->regs.items[1].w;
    g_script_data.regs[2].w = thread->regs.items[2].w;
    g_script_data.regs[3].w = thread->regs.items[3].w;
    g_script_data.regs[4].w = thread->regs.items[4].w;
    g_script_data.regs[5].w = thread->regs.items[5].w;
    g_script_data.regs[6].w = thread->regs.items[6].w;
    g_script_data.regs[7].w = thread->regs.items[7].w;
    script_run();
    thread->code = g_script_data.code;
    thread->buf0 = g_script_data.buf0;
    thread->buf1 = g_script_data.buf1;
    thread->stack = D_0048FD4C;
    thread->depth = g_script_data.depth;
    thread->unk4E = g_script_data.unk4E;
    thread->step = g_script_data.step;
    thread->timer2 = g_script_data.timer2;
    thread->timer = g_script_data.timer;
    thread->pos = g_script_data.pos;
    thread->instr = D_0048FDA0;
    thread->unk70 = g_script_data.unk70;
    thread->unk71 = g_script_data.unk71;
    thread->regs = D_0048FDB4;
    thread->curVars = g_script_vars;
    thread->regs.items[0].w = g_script_data.regs[0].w;
    thread->regs.items[1].w = g_script_data.regs[1].w;
    thread->regs.items[2].w = g_script_data.regs[2].w;
    thread->regs.items[3].w = g_script_data.regs[3].w;
    thread->regs.items[4].w = g_script_data.regs[4].w;
    thread->regs.items[5].w = g_script_data.regs[5].w;
    thread->regs.items[6].w = g_script_data.regs[6].w;
    thread->regs.items[7].w = g_script_data.regs[7].w;
}

/* Puts a new script thread for `code` in slot i (freeing the old one): an empty interpreter state
 * with no owner (0xFF), its start and a copy of the variable blocks. It becomes the last created. */
void script_thread_new(ScriptThreads *threads, s32 i, u8 *code) {
    ScriptThread *thread;

    if (threads->items[i] != NULL) {
        release(threads->items[i]);
    }
    thread = (ScriptThread *)operator_new(0x15C);
    if (thread != NULL) {
        memset(thread, 0, 0x15C);
        thread->code = code;
        thread->pos = 0;
        thread->timer2 = 0;
        thread->depth = 0;
        thread->instr.bytes[0] = 0xFF;
        thread->unk4E = 0;
        thread->unk70 = 0;
        thread->unk71 = 0;
        thread->owner = 0xFF;
        thread->start = code;
        memcpy(thread->vars, g_script_var_blocks, 0xB0);
        thread->curVars = thread->vars + ((ScriptVarBlock *)g_script_vars - (ScriptVarBlock *)g_script_var_blocks) * 11;
    }
    threads->items[i] = thread;
    threads->last = i;
}

/* Ends thread i (0xFE: the last created, 0xFF: the current one) by setting flag bit 0; the thread
 * pass of script_threads_run frees it. */
void script_thread_end(ScriptThreads *threads, s32 i) {
    if (i == 0xFE) {
        i = threads->last;
    } else if (i == 0xFF) {
        i = threads->cur;
    }
    if (threads->items[i] != NULL) {
        threads->items[i]->flags |= 1;
    }
}

/* What script_threads_run keeps of g_script_data around its pass, laid out as the head of
 * ScriptThread (0x00-0x93); code and the two buffers are kept in locals of their own. */
typedef struct ScriptThreadSave {
    /* 0x00 */ u8 *code;
    /* 0x04 */ void *buf0;
    /* 0x08 */ void *buf1;
    /* 0x0C */ ScriptStackCopy stack;
    /* 0x4C */ u16 depth;
    /* 0x4E */ u16 unk4E;
    /* 0x50 */ u16 step;
    /* 0x54 */ f32 timer2;
    /* 0x58 */ f32 timer;
    /* 0x5C */ s32 pos;
    /* 0x60 */ ScriptInstrCopy instr;
    /* 0x70 */ u8 unk70;
    /* 0x71 */ u8 unk71;
    /* 0x74 */ ScriptRegsCopy regs;
} ScriptThreadSave;

/* Runs every script thread once: saves g_script_data, runs script_thread_run on each thread without flag
 * bits 0 or 1 (the index being run in cur), then frees the threads with bit 0 and restores the
 * state. Called once a frame by game_frame. */
void script_threads_run(ScriptThreads *threads) {
    u8 *code;
    void *buf0;
    void *buf1;
    ScriptThreadSave saved;
    s32 *varBlocks;
    s32 *vars;
    s32 i;

    code = g_script_data.code;
    buf0 = g_script_data.buf0;
    buf1 = g_script_data.buf1;
    saved.stack = D_0048FD4C;
    saved.depth = g_script_data.depth;
    saved.unk4E = g_script_data.unk4E;
    saved.step = g_script_data.step;
    saved.timer2 = g_script_data.timer2;
    saved.timer = g_script_data.timer;
    saved.pos = g_script_data.pos;
    saved.instr = D_0048FDA0;
    saved.unk70 = g_script_data.unk70;
    saved.unk71 = g_script_data.unk71;
    saved.regs = D_0048FDB4;
    varBlocks = g_script_var_blocks;
    vars = g_script_vars;
    threads->flags |= 1;
    threads->savedVars = g_script_vars;
    for (i = 0; i < 255; i++) {
        threads->cur = i;
        if (threads->items[i] != NULL && !(threads->items[i]->flags & 1) && !(threads->items[i]->flags & 2)) {
            script_thread_run(threads->items[i], &g_script_data);
        }
    }
    threads->cur = -1;
    for (i = 0; i < 255; i++) {
        if (threads->items[i] != NULL && (threads->items[i]->flags & 1)) {
            release(threads->items[i]);
            threads->items[i] = NULL;
        }
    }
    g_script_data.code = code;
    g_script_data.buf0 = buf0;
    g_script_data.buf1 = buf1;
    D_0048FD4C = saved.stack;
    g_script_data.depth = saved.depth;
    g_script_data.unk4E = saved.unk4E;
    g_script_data.step = saved.step;
    g_script_data.timer2 = saved.timer2;
    g_script_data.timer = saved.timer;
    g_script_data.pos = saved.pos;
    D_0048FDA0 = saved.instr;
    g_script_data.unk70 = saved.unk70;
    g_script_data.unk71 = saved.unk71;
    D_0048FDB4 = saved.regs;
    g_script_var_blocks = varBlocks;
    g_script_vars = vars;
    threads->flags &= ~1;
}

/* Stores `value` in the value word (0x94) of thread i (0xFE: the last created, 0xFF: the current one). */
void script_thread_set_value(ScriptThreads *threads, s32 i, s32 value) {
    if ((u8)i == 0xFE) {
        i = (u8)threads->last;
    } else if ((u8)i == 0xFF) {
        i = (u8)threads->cur;
    }
    if (threads->items[(u8)i] != NULL) {
        threads->items[(u8)i]->value = value;
    }
}

/* Returns 1 when the value word (0x94) of thread i has reached `value` or the thread is gone. */
s32 script_thread_value_reached(ScriptThreads *threads, s32 i, s32 value) {
    ScriptThread *thread;

    if ((u8)i == 0xFE) {
        i = (u8)threads->last;
    } else if ((u8)i == 0xFF) {
        i = (u8)threads->cur;
    }
    thread = threads->items[(u8)i];
    if (thread == NULL) {
        return 1;
    }
    return thread->value >= value;
}

/* Sets the owner byte of thread i. */
void script_thread_set_owner(ScriptThreads *threads, s32 i, u8 owner) {
    if ((u8)i == 0xFE) {
        i = (u8)threads->last;
    } else if ((u8)i == 0xFF) {
        i = (u8)threads->cur;
    }
    threads->items[(u8)i]->owner = owner;
}

/* Returns the owner byte of thread i. */
s32 script_thread_get_owner(ScriptThreads *threads, u8 i) {
    if (i == 0xFE) {
        i = threads->last;
    } else if (i == 0xFF) {
        i = threads->cur;
    }
    return threads->items[i]->owner;
}

#ifdef NON_MATCHING
/* The first live thread of `owner`, other than the current one. */
s32 script_thread_find_owner(ScriptThreads *threads, s32 owner) {
    s32 i;

    for (i = 0; i < 0xFF; i++) {
        ScriptThread *thread = threads->items[i];

        if (thread != NULL && i != threads->cur && owner == thread->owner && !(thread->flags & 1)) {
            return i;
        }
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", script_thread_find_owner);
#endif

/* The first live thread running the same script as thread `i`, other than the current one. */
s32 script_thread_find_same(ScriptThreads *threads, s32 i) {
    ScriptThread *target;
    s32 n;

    if ((u8)i == 0xFE) {
        i = (u8)threads->last;
    } else if ((u8)i == 0xFF) {
        i = (u8)threads->cur;
    }
    target = threads->items[(u8)i];
    for (n = 0; n < 0xFF; n++) {
        ScriptThread *thread = threads->items[n];

        if (thread != NULL && n != threads->cur && target->start == thread->start) {
            return n;
        }
    }
    return -1;
}

/* The first free slot from `i` to `end`. */
s32 script_thread_find_free(ScriptThreads *threads, s32 i, s32 end) {
    for (; i <= end; i++) {
        if (threads->items[i] == NULL) {
            return i;
        }
    }
    return -1;
}

/* Returns 0x80 without moving on, so a script that reaches it waits there for good. */
s32 script_op_halt(void) {
    return 0x80;
}

/* Jump to a 16-bit offset. */
s32 script_op_goto(void) {
    g_script_data.pos = (s16)((g_script_data.args[1] << 8) | g_script_data.args[0]);
    g_script_data.pos += 1;
    return 1;
}

/* Jump to a 32-bit offset. */
s32 script_op_goto_far(void) {
    g_script_data.pos = (g_script_data.args[3] << 24) | (g_script_data.args[2] << 16) | (g_script_data.args[1] << 8) | g_script_data.args[0];
    g_script_data.pos += 1;
    return 1;
}

/* Call: pushes the position. An overflow restarts with script 2. */
s32 script_op_call(void) {
    if (g_script_data.depth == 16) {
        script_start(2);
    } else {
        u8 *ret = g_script_data.code + g_script_data.pos;

        g_script_data.stack[g_script_data.depth++] = ret;
        g_script_data.pos = (g_script_data.args[3] << 24) | (g_script_data.args[2] << 16) | (g_script_data.args[1] << 8) | g_script_data.args[0];
        g_script_data.pos += 1;
    }
    return 1;
}

/* Returns from a script call: pops the code pointer saved on the call stack and resumes it at
 * position 0. With an empty stack it starts script 2 of the file instead. */
s32 script_op_call_return(void) {
    if (g_script_data.depth == 0) {
        script_start(2);
    } else {
        g_script_data.pos = 0;
        g_script_data.code = g_script_data.stack[--g_script_data.depth];
    }
    return 1;
}

/* Drops the top of the call stack. */
s32 script_op_call_drop(void) {
    if (g_script_data.depth != 0) {
        g_script_data.depth--;
    }
    return 1;
}

#ifdef NON_MATCHING
/* Runs script n & 0x7F of the loaded script file (n = 0xFF: none) after loading file id of
 * group 4 (0xFFFF or the loaded one: no load; bit 15: relative to the loaded one); with the top
 * bit of n clear as a call. */
s32 script_op_run_file_script(void) {
    s16 hi = (u16)(g_script_data.args[2] << 8);
    u16 id = hi | g_script_data.args[1];
    u8 n = g_script_data.args[0];

    if (g_script_data.step == 0) {
        if (g_script_data.depth >= 16) {
            script_start(2);
        }
        if (flag_test(0x409) != 0) {
            return 1;
        }
        if (id == 0xFFFF || g_script_file_id == id) {
            g_script_data.step = 2;
        } else if (id & 0x8000) {
            id = (id & 0x7FFF) + g_script_file_id;
        }
    }
    switch (g_script_data.step) {
    case 0:
        g_script_file_id = id;
        g_script_file_handle = file_load_start((s32)g_script_data.buf0, 4, id);
        if (g_script_file_handle != -1) {
            g_script_data.step++;
        }
        break;
    case 1:
        if (file_load_done(g_script_file_handle) != 0) {
            g_script_data.step++;
        }
        break;
    case 2:
        if (n == 0xFF) {
            return 1;
        }
        if (n < 0x80) {
            u8 *ret = g_script_data.code + g_script_data.pos;

            g_script_data.stack[g_script_data.depth++] = ret;
        }
        g_script_data.code = (u8 *)g_script_data.buf0 + (n & 0x7F) * 4;
        g_script_data.code += (g_script_data.code[3] << 24) | (g_script_data.code[2] << 16) | (g_script_data.code[1] << 8) | g_script_data.code[0];
        g_script_data.pos = 0;
        return 1;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2D9980", script_op_run_file_script);
#endif

/* Runs script op[0] & 0x7F; with the top bit clear as a call, set as a jump that empties the
 * stack. */
s32 script_op_run_script(void) {
    if (g_script_data.depth == 16) {
        script_start(2);
    } else {
        s32 code = g_script_data.args[0];

        if (code < 0x80) {
            u8 *ret = g_script_data.code + g_script_data.pos;

            g_script_data.stack[g_script_data.depth++] = ret;
        } else {
            g_script_data.depth = 0;
        }
        g_script_data.code = (u8 *)D_0044D070 + D_0044D070[g_script_data.args[0] & 0x7F];
        g_script_data.pos = 0;
    }
    return 1;
}

