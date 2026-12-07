#include "common.h"
#include "game/ai.h"
#include "game/shop.h"
#include "game/script.h"
#include "game/actor.h"
#include "game/battle.h"
#include "game/ranks.h"
#include "game/filequeue.h"
#include "game/board.h"
#include "game/flags.h"
#include "game/sort.h"
extern "C" Actor D_004FEC70[];

/* Event-script opcode handlers: entries 5-47 of script_op_exp's table jtbl_00424660 (level-ups,
 * the shop and the actor sets) and the table jtbl_00424B70 with its dispatcher script_op_actor_info
 * (actor level, experience, info bits, hp); then the creation, per-frame step and load buffer
 * of the file request queue g_file_queue (game_3B8680). Compiled as C++, so the func_XXXXXXXX
 * names are declared extern "C" below. */

extern "C" u16 D_00486652;
extern "C" s32 snd_channel_play_scaled(u32 sound, u8 a, u8 b, f32 volume);
/* g_point_alloc (view): points the player spreads over three rows of a menu (script_op_points_edit).
 * After a level-up (script_op_points_reset: 3 points) the rows add to the player's nibbles at 0x24
 * and 0x25 (script_op_points_apply); script_op_points_init/_42 use the same state with 200 points,
 * row bases 0x32 and 0xA0 and the count at 0x04 for the money. */
typedef struct PointAlloc {
    /* 0x00 */ u16 row1Points;
    /* 0x02 */ u16 row0Points;
    /* 0x04 */ u16 unk04;
    /* 0x06 */ char pad06[2];
    /* 0x08 */ s16 row1Base;
    /* 0x0A */ s16 row0Base;
    /* 0x0C */ u16 row2Points;
    /* 0x0E */ u8 unk0E;
    /* 0x0F */ char pad0F;
    /* 0x10 */ u16 pointsLeft;
    /* 0x12 */ char pad12;
    /* 0x13 */ u8 unk13;
} PointAlloc;

/* A 0x54-byte record of the battle state (from players[0].unk18 at 0x8E0; view). */
typedef struct UnkScriptRecord {
    /* 0x00 */ char pad00[6];
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ char pad0A[6];
    /* 0x10 */ u32 money;
} UnkScriptRecord;

/* Two 0x158-byte entries with three settings at 0x00, 0x04 and 0x06 (D_00486672; view). */
typedef struct UnkScreenEntry {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ char pad02[2];
    /* 0x04 */ u16 unk04;
    /* 0x06 */ u16 unk06;
    /* 0x08 */ char pad08[0x150];
} UnkScreenEntry;

extern "C" {
extern Actor g_board_actors[];
extern PointAlloc g_point_alloc;
extern u16 g_money_reward;
extern u8 g_menu_pick_count;
extern u8 g_menu_pick_max;
extern u8 g_battle_pick_max[]; /* the most actors a battle lets the player pick, by stage entry */
void actor_set_card(Actor *actor, u32 id, s32 mode);
void sort_add(u8 slot, u16 key0, u16 key1, u16 key2);
extern UnkScreenEntry D_00486672[2];
extern FileQueue *g_file_queue;
extern u8 D_005051AA;
extern u8 D_005051AB;
extern u8 D_005051A3[];
extern s32 (*jtbl_00424B70[])(void);

s32 battle_card_set_level(u8 actor, u16 id, u8 level, u8 exp);
void *__nw__FUi(u32 size);
void file_queue_update(FileQueue *queue);

s32 script_op_exp_level_up(void);
s32 script_op_jump_if_leader_selected(void);
s32 script_op_points_reset(void);
s32 script_op_exp_clear(void);
s32 script_op_money_add_reward(void);
s32 script_op_menu_actor_make_current(void);
s32 script_op_actor_card_mark(void);
s32 script_op_card_marks_clear_all(void);
s32 script_op_add_marked_actor_parts(void);
s32 script_op_pick_list_build(void);
s32 script_op_card_set_level(void);
s32 script_op_actor_clear_effects(void);
s32 script_op_actor_card_mark_first_side(void);
s32 script_op_jump_if_pick_count_below_max(void);
s32 script_op_card_store_level(void);
s32 script_op_find_card_combos(void);
s32 script_op_group_cycle_selected(void);
s32 script_op_jump_by_group_size(void);
s32 script_op_nop_424660_33(void);
s32 script_op_nop_424660_34(void);
s32 script_op_nop_424660_38(void);
s32 script_op_nop_424660_39(void);
s32 script_op_points_init(void);
s32 script_op_points_store_player(void);
s32 script_op_menu_actor_jump_if_live(void);
s32 script_op_424660_44(void);
s32 script_op_jump_if_leader_live(void);
s32 script_op_jump_if_actor_owned(void);
s32 script_op_actor_info(void);
s32 script_op_nop_424B70_0(void);
s32 script_op_actor_set_info_bit5(void);
s32 script_op_actor_heal(void);
s32 script_op_nop_424B70_9(void);
s32 script_op_nop_424B70_10(void);
s32 script_op_nop_424B70_11(void);
s32 script_op_nop_424B70_12(void);
s32 script_op_nop_424B70_13(void);
s32 script_op_nop_424B70_14(void);
s32 script_op_flag_clear_470(void);
FileQueue *file_queue_init(FileQueue *queue);
}

/* Script opcode: turns an actor's experience into levels (100 a level) for the attacker (op[0] 0),
 * the target (1) or the selected actor; flag 0x4C9 ends set when the actor reaches level 9. */
s32 script_op_exp_level_up(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    Actor *actor;
    flag_clear(0x4C9);
    if (*op == 0) {
        actor = g_attack.attacker;
    } else if (*op == 1) {
        actor = g_attack.target;
    } else {
        actor = &g_board_actors[g_board_marker.selectedActor];
    }
    while (actor->info->exp >= 100) {
        actor->info->exp -= 100;
        actor->info->level += 1;
        if (actor->info->level >= 9) {
            flag_set(0x4C9);
        }
    }
    g_script_data.pos += 1;
    return 1;
}

/* Script opcode: jumps by the s16 operand when the selected actor is a leader (actor 0 or 0x10). */
s32 script_op_jump_if_leader_selected(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    if (g_board_marker.selectedActor == 0 || g_board_marker.selectedActor == 0x10) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    } else {
        g_script_data.pos += 2;
        return 1;
    }
}

/* Script opcode: clears the counts at 0x00-0x04 and 0x0C of g_point_alloc and sets 0x10 to 3. */
s32 script_op_points_reset(void) {
    g_point_alloc.unk04 = 0;
    g_point_alloc.row0Points = 0;
    g_point_alloc.row1Points = 0;
    g_point_alloc.row2Points = 0;
    g_point_alloc.pointsLeft = 3;
    return 1;
}

/* Script opcode: the pad edits g_point_alloc's row points: up and down move the menu cursor over
 * three rows, right spends a point on the row (the row plus the player's nibble stays below 10),
 * left takes it back; start ends with a jump by op[0..1] when no points are left, else by
 * op[2..3] plus 2. Waits (0x80) while nothing is pressed. */
#ifdef NON_MATCHING
extern "C" s32 script_op_points_edit(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    WindowMenu *cursor = g_battle_mgr->menus[3];
    u8 idx = g_board_marker.selectedActor / 2;
    u8 changed = 0;

    if (D_00486652 & 0x10) {
        changed = 1;
        if (cursor->cursor > 0) {
            cursor->cursor--;
        } else {
            cursor->cursor = 2;
        }
        cursor->chosen = cursor->cursor;
        snd_channel_play_scaled(0, 0x40, 0, 120.0f);
    } else if (D_00486652 & 0x40) {
        changed = 1;
        if (cursor->cursor < 2) {
            cursor->cursor++;
        } else {
            cursor->cursor = 0;
        }
        cursor->chosen = cursor->cursor;
        snd_channel_play_scaled(0, 0x40, 0, 120.0f);
    } else if (D_00486652 & 0x20) {
        if (g_point_alloc.pointsLeft > 0) {
            switch (cursor->cursor) {
            case 0:
                if (g_point_alloc.row0Points + g_battle_state.players[idx].gainLevel < 10) {
                    g_point_alloc.row0Points++;
                    changed = 1;
                    g_point_alloc.pointsLeft--;
                    snd_channel_play_scaled(0, 0x40, 0, 120.0f);
                } else {
                    snd_channel_play_scaled(3, 0x40, 0, 120.0f);
                }
                break;
            case 1:
                if (g_point_alloc.row1Points + g_battle_state.players[idx].hpLevel < 10) {
                    g_point_alloc.row1Points++;
                    changed = 1;
                    g_point_alloc.pointsLeft--;
                    snd_channel_play_scaled(0, 0x40, 0, 120.0f);
                } else {
                    snd_channel_play_scaled(3, 0x40, 0, 120.0f);
                }
                break;
            case 2:
                if (g_point_alloc.row2Points + g_battle_state.players[idx].elementLevel < 10) {
                    g_point_alloc.row2Points++;
                    g_point_alloc.pointsLeft--;
                    changed = 1;
                    snd_channel_play_scaled(0, 0x40, 0, 120.0f);
                } else {
                    snd_channel_play_scaled(3, 0x40, 0, 120.0f);
                }
                break;
            }
        } else {
            snd_channel_play_scaled(3, 0x40, 0, 120.0f);
        }
    } else if (D_00486652 & 0x80) {
        switch (cursor->cursor) {
        case 0:
            if (g_point_alloc.row0Points > 0) {
                g_point_alloc.row0Points--;
                changed = 1;
                g_point_alloc.pointsLeft++;
                snd_channel_play_scaled(0, 0x40, 0, 120.0f);
            } else {
                snd_channel_play_scaled(3, 0x40, 0, 120.0f);
            }
            break;
        case 1:
            if (g_point_alloc.row1Points > 0) {
                g_point_alloc.row1Points--;
                changed = 1;
                g_point_alloc.pointsLeft++;
                snd_channel_play_scaled(0, 0x40, 0, 120.0f);
            } else {
                snd_channel_play_scaled(3, 0x40, 0, 120.0f);
            }
            break;
        case 2:
            if (g_point_alloc.row2Points > 0) {
                g_point_alloc.row2Points--;
                g_point_alloc.pointsLeft++;
                changed = 1;
                snd_channel_play_scaled(0, 0x40, 0, 120.0f);
            } else {
                snd_channel_play_scaled(3, 0x40, 0, 120.0f);
            }
            break;
        }
    } else if (D_00486652 & 8) {
        if (g_point_alloc.pointsLeft == 0) {
            g_script_data.pos += (s16)((op[1] << 8) | op[0]);
            return 1;
        }
        g_script_data.pos += (s16)((op[3] << 8) | op[2]);
        g_script_data.pos += 2;
        return 1;
    }
    if (changed) {
        g_script_data.pos += 4;
        return 1;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_points_edit);
#endif

/* NonMatching (docs/hard-functions.md): the actor address is scheduled before the first
 * nibble's load. Script opcode: adds the row points of g_point_alloc to the current player's
 * nibbles at 0x24/0x25, then levels the current actor up while its experience is 100 or more (as
 * script_op_exp_level_up). */
#ifdef NON_MATCHING
extern "C" s32 script_op_points_apply(void) {
    BattlePlayer *player = &g_battle_state.players[(u8)(g_board_marker.selectedActor / 2)];
    Actor *actor = &g_board_actors[g_board_marker.selectedActor];

    player->gainLevel += g_point_alloc.row0Points;
    player->hpLevel += g_point_alloc.row1Points;
    player->elementLevel += g_point_alloc.row2Points;
    flag_clear(0x4C9);
    while (actor->info->exp >= 100) {
        actor->info->exp -= 100;
        actor->info->level += 1;
        if (actor->info->level >= 9) {
            flag_set(0x4C9);
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_points_apply);
#endif

extern "C" u16 g_side_level_sum;
extern "C" u8 D_004242E0[];

/* Script opcode: clears 0x156 of all 32 board actors, then sets g_side_level_sum to the stage's base
 * D_004242E0[stage] plus level + 1 for each live actor of the active side after its first slot
 * whose info bit 3 of 0x10 is clear, at most 100. The game unrolls the clear loop by 8. */
#ifdef NON_MATCHING
extern "C" s32 script_op_side_level_sum(void) {
    s32 start = 0;
    s32 end = 16;
    s32 i;

    if (g_battle_state.vars.side) {
        start += 16;
        end += 16;
    }
    for (i = 0; i < 32; i++) {
        g_board_actors[i].listMark = 0;
    }
    g_side_level_sum = D_004242E0[g_battle_state.vars.stage];
    for (i = start + 1; i < end; i++) {
        Actor *actor = &g_board_actors[i];
        if ((actor->flags & 1) && !actor->info->bits10.bit3) {
            g_side_level_sum += actor->info->level;
            g_side_level_sum += 1;
        }
    }
    if (g_side_level_sum > 100) {
        g_side_level_sum = 100;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_side_level_sum);
#endif

extern "C" {
extern u16 g_side_level_sum_start; /* g_side_level_sum when the transfer starts */
void *anim_start(u32 value, s32 offset, u32 base, u32 target, s32 type, u16 count, s32 mode, f32 time);
s32 anim_update_in_range(void *start, void *end, s32 base, f32 time);
s32 script_op_side_level_sum_text(MsgBuf *pkt, MsgBuf *text, s32 unused);
s32 script_op_player_first_actor_level(MsgBuf *pkt, MsgBuf *text, s32 unused);
s32 script_op_player_field_actor_list(MsgBuf *pkt, MsgBuf *text, s32 unused);
extern u8 g_battle_player;
}

/* Counts g_side_level_sum (script_op_side_level_sum) over to the active side's actors (slots 0-15,
 * or 16-31 when g_battle_player is set), in steps on g_script_data.step:
 * - 0: keeps the sum in g_side_level_sum_start, animates g_side_level_sum down to 0 over 60 frames (anim_start)
 *   and, for each live actor whose level is below 9, its expGain up to the sum (for level 8 at
 *   most 100 - its exp) over that share of the 60 frames;
 * - 1: runs those animations (anim_update_in_range); while the sum moves, plays sound 0x1001 and
 *   refreshes the battle manager's three panels 7-9 (script_op_side_level_sum_text,
 *   script_op_player_first_actor_level, script_op_player_field_actor_list, battle_obj_load_msg),
 *   returning 0x80; when it has ended, sets each such actor's expGain to its share, clears the sum,
 *   refreshes the panels and returns 0x81. */
#ifdef NON_MATCHING
extern "C" s32 script_op_side_level_sum_transfer(void) {
    s32 start = 0;
    s32 end = 16;
    BattleObj *sum = g_battle_mgr->objs[7];
    BattleObj *level = g_battle_mgr->objs[8];
    BattleObj *list = g_battle_mgr->objs[9];
    s32 i;
    u8 share;

    if (g_battle_player) {
        start += 16;
        end += 16;
    }
    switch (g_script_data.step) {
    case 0:
        g_side_level_sum_start = g_side_level_sum;
        share = 0;
        anim_start((u32)&g_side_level_sum, 0, (u32)&g_side_level_sum, (u32)&share, 1, 5, 0, 60.0f);
        for (i = start; i < end; i++) {
            Actor *actor = &g_board_actors[i];
            if ((actor->flags & 1) && actor->info->level < 9) {
                u16 total = g_side_level_sum_start;

                share = total;
                if (actor->info->level == 8 && share + actor->info->exp > 100) {
                    share = 100 - actor->info->exp;
                }
                anim_start((u32)&actor->expGain, 0, (u32)&actor->expGain, (u32)&share, 1, 5, 0,
                           share * 59 / total + 1);
            }
        }
        g_script_data.step++;
        break;
    case 1:
        for (i = start; i < end; i++) {
            Actor *actor = &g_board_actors[i];
            if ((actor->flags & 1) && actor->info->level < 9) {
                anim_update_in_range(&actor->expGain, &actor->elementBonusScale, 0, 0.0f);
            }
        }
        if (anim_update_in_range(&g_side_level_sum, &g_side_level_sum_start, 0, 0.0f) != 0) {
            snd_channel_play_scaled(0x1001, 0x40, 0, 120.0f);
            if (sum != NULL) {
                battle_obj_clear_texts(sum);
                script_op_side_level_sum_text(g_battle_mgr->texts[7], g_battle_mgr->texts2[7], 0);
                battle_obj_load_msg(sum);
                sum->flags |= 2;
            }
            if (level != NULL) {
                battle_obj_clear_texts(level);
                script_op_player_first_actor_level(g_battle_mgr->texts[8], g_battle_mgr->texts2[8], 0);
                battle_obj_load_msg(level);
                level->flags |= 2;
            }
            if (list != NULL) {
                battle_obj_clear_texts(list);
                script_op_player_field_actor_list(g_battle_mgr->texts[9], g_battle_mgr->texts2[9], 0);
                battle_obj_load_msg(list);
                list->flags |= 2;
            }
            break;
        }
        g_side_level_sum = 0;
        share = g_side_level_sum_start;
        for (i = start; i < end; i++) {
            Actor *actor = &g_board_actors[i];
            if ((actor->flags & 1) && actor->info->level < 9) {
                share = g_side_level_sum_start;
                if (actor->info->level == 8 && share + actor->info->exp > 100) {
                    share = 100 - actor->info->exp;
                }
                if (actor->info->level < 9) {
                    actor->expGain = share;
                }
            }
        }
        if (sum != NULL) {
            battle_obj_clear_texts(sum);
            script_op_side_level_sum_text(g_battle_mgr->texts[7], g_battle_mgr->texts2[7], 0);
            battle_obj_load_msg(sum);
            sum->flags |= 2;
        }
        if (level != NULL) {
            battle_obj_clear_texts(level);
            script_op_player_first_actor_level(g_battle_mgr->texts[8], g_battle_mgr->texts2[8], 0);
            battle_obj_load_msg(level);
            level->flags |= 2;
        }
        if (list != NULL) {
            battle_obj_clear_texts(list);
            script_op_player_field_actor_list(g_battle_mgr->texts[9], g_battle_mgr->texts2[9], 0);
            battle_obj_load_msg(list);
            list->flags |= 2;
        }
        return 0x81;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_side_level_sum_transfer);
#endif

extern "C" {
extern u8 D_00505630; /* script_op_side_exp_commit's actor index, kept across its steps */
extern u8 g_battle_player;
s32 script_op_player_first_actor_level(MsgBuf *pkt, MsgBuf *text, s32 unused);
s32 script_op_player_field_actor_list(MsgBuf *pkt, MsgBuf *text, s32 unused);
s32 script_op_side_exp_commit(void);
}
/* Commits the shares script_op_side_level_sum_transfer counted (its byte 0x15C) to the exp of the
 * active side's actors (slots 0-15, or 16-31 when g_battle_player is set), in steps on
 * g_script_data.step:
 * - 0: clears each actor's 0x156 and adds a live actor's 0x15C to its exp (info 0x06);
 * - 1: from D_00505630 on, the side's first actor (slot 0 or 16) when it is live with 100 exp or
 *   more plays sound 0x700, gets 0x156 = 1 and refreshes panels 8 and 9 (as in
 *   script_op_side_level_sum_transfer), then the step goes on; with none it refreshes the panels
 *   and returns 0x81;
 * - 2 and 3 count on, 4 goes back to 1. Other steps return 0x80. */

s32 script_op_side_exp_commit(void) {
    s32 start = 0;
    BattleObj *level = g_battle_mgr->objs[8];
    BattleObj *list = g_battle_mgr->objs[9];
    s32 end = 16;
    u8 found;

    if (g_battle_player) {
        start += 16;
        end += 16;
    }
    switch (g_script_data.step) {
    case 0:
        for (D_00505630 = start; D_00505630 < end; D_00505630++) {
            Actor *actor = &g_board_actors[D_00505630];
            actor->listMark = 0;
            if (actor->flags & 1) {
                actor->info->exp += actor->expGain;
                actor->expGain = 0;
            }
        }
        D_00505630 = start;
        g_script_data.step++;
        break;
    case 1:
        found = 0;
        for (; D_00505630 < end; D_00505630++) {
            Actor *actor = &g_board_actors[D_00505630];
            if ((actor->flags & 1) && actor->info->exp >= 100 && (D_00505630 == 0 || D_00505630 == 16)) {
                snd_channel_play_scaled(0x700, 0x40, 0, 120.0f);
                actor->listMark = 1;
                if (level != NULL) {
                    battle_obj_clear_texts(level);
                    script_op_player_first_actor_level(g_battle_mgr->texts[8], g_battle_mgr->texts2[8], 0);
                    battle_obj_load_msg(level);
                    level->flags |= 2;
                }
                if (list != NULL) {
                    battle_obj_clear_texts(list);
                    script_op_player_field_actor_list(g_battle_mgr->texts[9], g_battle_mgr->texts2[9], 0);
                    battle_obj_load_msg(list);
                    list->flags |= 2;
                }
                found = 1;
                D_00505630++;
                break;
            }
        }
        if (found) {
            g_script_data.step++;
            break;
        }
        if (level != NULL) {
            battle_obj_clear_texts(level);
            script_op_player_first_actor_level(g_battle_mgr->texts[8], g_battle_mgr->texts2[8], 0);
            battle_obj_load_msg(level);
            level->flags |= 2;
        }
        if (list != NULL) {
            battle_obj_clear_texts(list);
            script_op_player_field_actor_list(g_battle_mgr->texts[9], g_battle_mgr->texts2[9], 0);
            battle_obj_load_msg(list);
            list->flags |= 2;
        }
        return 0x81;
    case 4:
        g_script_data.step = 1;
        break;
    default:
        g_script_data.step++;
        break;
    }
    return 0x80;
}

#ifdef NON_MATCHING
/* Script opcode: the first live actor of this side's sixteen with 100 experience or more, which
 * is a level's worth (script_op_exp_level_up), becomes g_board_marker.selectedActor and the
 * script goes on; with none it jumps by the operand (hard-functions.md: the offset and actor
 * registers swap). */
extern "C" s32 script_op_select_actor_to_level_up(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 start = 0;
    s32 end = 16;
    u8 i;

    if (g_battle_state.vars.side) {
        start += 16;
        end += 16;
    }
    for (i = start; i < end; i++) {
        Actor *actor = &g_board_actors[i];
        if ((actor->flags & 1) && actor->info->exp >= 100) {
            g_board_marker.selectedActor = i;
            g_script_data.pos += 2;
            return 1;
        }
    }
    g_script_data.pos += (s16)((op[1] << 8) | op[0]);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_select_actor_to_level_up);
#endif

/* Script opcode: sets the selected actor's experience to 0. */
s32 script_op_exp_clear(void) {
    Actor *actor = &g_board_actors[g_board_marker.selectedActor];
    actor->info->exp = 0;
    return 1;
}

/* Script opcode: jumps by the s16 operand when the chosen menu entry is 0 with flag 0x15C set,
 * or 0x10 with flag 0x15D set. */
extern "C" s32 script_op_jump_if_menu_leader_flagged(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 id = g_menu_list.entries[g_actor_set.menu.index];
    if ((id == 0 && flag_test(0x15C)) || (id == 0x10 && flag_test(0x15D))) {
        g_script_data.pos += (s16)(op[1] << 8 | op[0]);
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}

/* Script opcode: works out the money reward g_money_reward (paid by script_op_money_add_reward): the base
 * g_money_reward_base from the u16 table g_money_reward_bases by vars.stage, plus g_money_reward_bonus = the second side's
 * live actors (16-31, flags bit 0) times 5% of the base, plus players[].unk08, at most 999. */
INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_money_reward_compute);

/* Script opcode: adds g_money_reward (set by script_op_money_reward_compute) to the first player's money,
 * capped at 99999. */
#ifdef NON_MATCHING
s32 script_op_money_add_reward(void) {
    u32 limit = 99999;
    g_battle_state.players[0].money += g_money_reward;
    if (g_battle_state.players[0].money > limit) {
        g_battle_state.players[0].money = limit;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_money_add_reward);
#endif

/* Script opcode: makes the actor chosen in the menu (g_menu_list.entries) the current one and sets
 * flag 0x4A9 when it is live; otherwise clears the flag. */
s32 script_op_menu_actor_make_current(void) {
    u8 id = g_menu_list.entries[g_actor_set.menu.index];
    Actor *actor = &g_board_actors[id];
    if (actor->flags & 1) {
        g_actor_selection.current = id;
        flag_set(0x4A9);
    } else {
        flag_clear(0x4A9);
    }
    return 1;
}

/* Script opcode: clears flag4 in the card records of the first side's 16 actors and bit 14
 * (outOfUse) in all 50 item records, the two marks script_op_actor_card_mark sets one actor at a time;
 * the actors' info bit 4 is left as it is. Returns 1. An item with bit 14 set is out of use:
 * script_op_item_list_toggle refuses to select it, script_op_battle_item_status draws it grey
 * (0x7F), battle_items_any_within_value_limit and script_op_stage_values_load skip it, and
 * battle_item_take clears it. */
#ifdef NON_MATCHING
s32 script_op_card_marks_clear_all(void) {
    s32 i;
    for (i = 0; i < 16; i++) {
        g_battle_state.cards[i].word.flag4 = 0;
    }
    for (i = 0; i < 50; i++) {
        g_battle_state.items[i].outOfUse = 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_card_marks_clear_all);
#endif

/* Script opcode: sets flag4 of the operand actor's card record and its info bit 4, and, for the
 * first side unless flag number 0x445 is 2, bit 14 of its item record, which takes that card out
 * of use (see script_op_card_marks_clear_all). What flag4 and info bit 4 stand for is not known. */
s32 script_op_actor_card_mark(void) {
    s32 index = actor_resolve_code(g_script_data.code[g_script_data.pos], 0);
    Actor *actor;
    g_battle_state.cards[index].word.flag4 = 1;
    actor = &g_board_actors[index];
    actor->info->bits10.bit4 = 1;
    if (flag_get_number(0x445, 2) != 2 && index < 16) {
        g_battle_state.items[g_battle_state.cards[index].unk4].outOfUse = 1;
    }
    g_script_data.pos += 1;
    return 1;
}

/* Script opcode (3 bytes): builds the list g_menu_list of the actors the player may pick (the picks
 * that script_op_add_marked_actor_parts later turns into parts). op[0] 0 builds it; any other value only sorts the
 * list again (outside the 0x445 mode) and steps one byte. op[1..2] is the jump taken when there is nothing to pick.
 * - Game flag 0x445 is 2 (state copy per side): actor 0 takes the other side's pick from
 *   g_battle_state_copies.picks (0xFFFF jumps): its card (pick / 5, actor_set_card), level and exp
 *   from that part record (copy + 0xF08); it is marked picked (byte 0x134 bit 1), the list holds
 *   only it, and g_menu_pick_count and g_menu_pick_max are both 1.
 * - Otherwise actors 17-31 lose their pick marks and those of owner 1 with info bit 4 set (the bit
 *   script_op_actor_card_mark sets; the AI skips such actors) are listed; g_menu_pick_count is 0 and
 *   g_menu_pick_max is g_battle_pick_max[battle number at g_battle_state + 0x149]. A listed actor gets
 *   owner 0, info bit 3 cleared and its card again from g_battle_state, then the list is sorted by
 *   the key D_004934ED (sort_alloc, sort_add, sort_run, sort_read_u8, sort_free) as
 *   script_op_card_list_sort sorts. The cursor, top and key are reset. Returns 1. */
#ifdef NON_MATCHING
s32 script_op_pick_list_build(void) {
    s32 count;
    u8 *op;
    s32 i;
    Actor *actor;

    count = 0;
    op = &g_script_data.code[g_script_data.pos];

    if (flag_get_number(0x445, 2) == 2) {
        if (*op == 0) {
            s32 other;
            s32 pick;

            actor = &g_board_actors[0];
            other = 1 - g_battle_player;
            pick = g_battle_state_copies.picks[other];

            if (pick == 0xFFFF) {
                g_script_data.pos += 1;
                g_script_data.pos += (s16)((op[2] << 8) | op[1]);
                return 1;
            }
            actor->info->level = g_battle_state_copies.cur[other]->parts[pick].level;
            actor->info->exp = g_battle_state_copies.cur[other]->parts[pick].exp;
            actor_set_card(actor, (u16)(pick / 5), 1);
            actor->bits134.bit1 = 1;
            actor->listMark = 1;
            g_menu_pick_count = 1;
            g_menu_pick_max = 1;
            g_menu_list.marks.menu.sortKey.value = 0;
            g_script_data.pos += 3;
            g_menu_list.entries[0] = 0;
            g_menu_list.marks.menu.index = 0;
            g_menu_list.marks.menu.unk04 = 0;
            g_menu_list.marks.menu.count = 1;
            return 1;
        }
    } else {
        if (*op == 0) {

            actor = &g_board_actors[17];

            for (i = 17; i < 32; i++, actor++) {
                actor->listMark = 0;
                actor->bits134.bit1 = 0;
                if (actor->info->bits10.bit4 && actor->info->owner == 1) {
                    g_menu_list.entries[count] = i;
                    count++;
                }
            }
            g_menu_pick_count = 0;
            g_menu_list.marks.menu.sortKey.value = 0;
            g_menu_list.marks.menu.index = 0;
            g_menu_list.marks.menu.unk04 = 0;
            g_menu_list.marks.menu.count = count;
            g_menu_pick_max = g_battle_pick_max[g_battle_state.vars.stageEntry];
            if (count == 0) {
                g_script_data.pos += 1;
                g_script_data.pos += (s16)((op[2] << 8) | op[1]);
                return 1;
            }
        }
        sort_alloc(g_menu_list.marks.menu.count);
        for (i = 0; i < g_menu_list.marks.menu.count; i++) {
            u16 card;
            Actor *listed;
            u8 slot;

            slot = g_menu_list.entries[i];
            card = g_battle_state.cards[slot].word.id;
            listed = &g_board_actors[slot];

            listed->info->bits10.bit3 = 0;
            listed->info->owner = 0;
            actor_set_card(listed, card, 1);
            switch (g_menu_list.marks.menu.sortKey.value) {
            case 0:
                sort_add(slot, listed->element, listed->value, listed->info->id);
                break;
            case 1:
                sort_add(slot, listed->info->level, listed->value, listed->info->id);
                break;
            case 2:
                sort_add(slot, listed->value, listed->info->id, listed->info->level);
                break;
            case 3:
                sort_add(slot, listed->cardMaxHp, listed->value, listed->info->id);
                break;
            case 4:
            default:
                sort_add(slot, listed->cost, listed->value, listed->info->id);
                break;
            }
        }
        switch (g_menu_list.marks.menu.sortKey.value) {
        case 0:
            sort_run(0, 0, 0);
            break;
        case 1:
            sort_run(1, 0, 0);
            break;
        case 2:
            sort_run(0, 0, 1);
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
        if (*op == 0) {
            g_script_data.pos += 3;
            return 1;
        }
    }
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_pick_list_build);
#endif

/* Script opcode: toggles the pick of the actor chosen in the menu (bit 1 at 0x134 of its record):
 * a picked actor is unpicked and g_menu_pick_count counted down; otherwise it is picked and counted up
 * while g_menu_pick_count is below the limit g_menu_pick_max (script_op_pick_list_build sets both), with jumps by the
 * operands: op[4..5] under game flag 0x476 when the actor's card already has five (its present parts
 * in g_battle_state.parts[id * 5 ..] plus the picked menu actors of the same card), op[2..3] when
 * the pick reaches the limit or the menu's count, op[0..1] when the limit was already reached. */
extern "C" s32 script_op_menu_actor_toggle_pick(void);

#ifdef NON_MATCHING
s32 script_op_menu_actor_toggle_pick(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    Actor *actor = &g_board_actors[g_menu_list.entries[g_actor_set.menu.index]];
    s32 count;
    s32 i;
    s32 id;

    if (actor->bits134.bit1) {
        snd_channel_play_scaled(2, 0x40, 0, 120.0f);
        actor->bits134.bit1 = 0;
        actor->listMark = 1;
        g_menu_pick_count--;
        g_script_data.pos += 6;
        return 1;
    }
    if (flag_test(0x476)) {
        count = 0;
        id = actor->info->id;
        for (i = id * 5; i < (id + 1) * 5; i++) {
            if (g_battle_state.parts[i].present) {
                count++;
            }
        }
        for (i = 0; i < g_actor_set.menu.count; i++) {
            Actor *other = &g_board_actors[g_menu_list.entries[i]];
            if (other->bits134.bit1 && other->info->id == id) {
                count++;
            }
        }
        if (count >= 5) {
            g_script_data.pos += 4;
            g_script_data.pos += (s16)((op[5] << 8) | op[4]);
            return 1;
        }
        if (g_menu_pick_count < g_menu_pick_max) {
            snd_channel_play_scaled(1, 0x40, 0, 120.0f);
            actor->bits134.bit1 = 1;
            actor->listMark = 1;
            g_menu_pick_count++;
            if (g_menu_pick_count >= g_menu_pick_max || g_menu_pick_count >= g_actor_set.menu.count) {
                g_script_data.pos += 2;
                g_script_data.pos += (s16)((op[3] << 8) | op[2]);
                return 1;
            }
        } else {
            g_script_data.pos += (s16)((op[1] << 8) | op[0]);
            return 1;
        }
    }
    g_script_data.pos += 6;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_menu_actor_toggle_pick);
#endif

/* Script opcode: jumps by the s16 operand while fewer actors are picked (g_menu_pick_count) than the limit
 * g_menu_pick_max allows (script_op_menu_actor_toggle_pick). */
s32 script_op_jump_if_pick_count_below_max(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    if (g_menu_pick_count < g_menu_pick_max) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
    }
    g_script_data.pos += 2;
    return 1;
}

/* Adds the card parts of the actors marked with bit 1 of byte 0x134 to a part collection, then
 * clears that mark on all 32 actors. Adding a part takes the first of the card's five part records
 * without bit 0 (state + 0xF08), sets it present with the level (byte 5) and 7-bit value (byte 6)
 * of the actor's info at 0x130, and puts it in the first free of the 50 slots (state + 0x2D8:
 * sub, level, card) with the record's slotted bit 4.
 * - When the two-bit game flag 0x445 is 2 (the mode with a state copy per side): actor 0's card
 *   goes into the state copy of side g_battle_player (g_battle_state_copies), and the other side
 *   loses its pick
 *   (its slots holding that part are freed and the part record's bit 0 cleared).
 * - Otherwise: the cards of actors 16-31 go into g_battle_state itself. Returns 1. */
#ifdef NON_MATCHING
s32 script_op_add_marked_actor_parts(void) {
    s32 i;
    s32 k;
    s32 j;
    s32 part;

    if (flag_get_number(0x445, 2) == 2) {
        Actor *actor = &g_board_actors[0];

        if (actor->bits134.bit1) {
            s32 side = g_battle_player;
            s32 other;

            part = actor->info->id * 5;
            for (k = 0; k < 5; k++, part++) {
                if (g_battle_state_copies.cur[side]->parts[part].present) {
                    continue;
                }
                g_battle_state_copies.cur[side]->parts[part].present = 1;
                g_battle_state_copies.cur[side]->parts[part].level = actor->info->level;
                g_battle_state_copies.cur[side]->parts[part].exp = actor->info->exp;
                g_battle_state_copies.cur[side]->parts[part].slotted = 0;
                for (j = 0; j < 50; j++) {
                    if (g_battle_state_copies.cur[side]->items[j].present) {
                        continue;
                    }
                    g_battle_state_copies.cur[side]->items[j].present = 1;
                    g_battle_state_copies.cur[side]->items[j].selected = 0;
                    g_battle_state_copies.cur[side]->items[j].sub = k;
                    g_battle_state_copies.cur[side]->items[j].level = actor->info->level;
                    g_battle_state_copies.cur[side]->items[j].exp = actor->info->exp;
                    g_battle_state_copies.cur[side]->items[j].id = actor->info->id;
                    g_battle_state_copies.cur[side]->parts[part].slotted = 1;
                    break;
                }
                other = 1 - side;
                for (j = 0; j < 50; j++) {
                    BattleItem *item = &g_battle_state_copies.cur[other]->items[j];

                    if (item->present && g_battle_state_copies.picks[other] == item->sub + item->id * 5) {
                        item->present = 0;
                    }
                }
                g_battle_state_copies.cur[other]->parts[g_battle_state_copies.picks[other]].present = 0;
                break;
            }
        }
    } else {
        for (i = 16; i < 32; i++) {
            Actor *actor = &g_board_actors[i];

            if (!actor->bits134.bit1) {
                continue;
            }
            part = actor->info->id * 5;
            for (k = 0; k < 5; k++, part++) {
                if (g_battle_state.parts[part].present) {
                    continue;
                }
                g_battle_state.parts[part].present = 1;
                g_battle_state.parts[part].level = actor->info->level;
                g_battle_state.parts[part].exp = actor->info->exp;
                g_battle_state.parts[part].slotted = 0;
                for (j = 0; j < 50; j++) {
                    if (g_battle_state.items[j].present) {
                        continue;
                    }
                    g_battle_state.items[j].present = 1;
                    g_battle_state.items[j].selected = 0;
                    g_battle_state.items[j].sub = k;
                    g_battle_state.items[j].level = actor->info->level;
                    g_battle_state.items[j].exp = actor->info->exp;
                    g_battle_state.items[j].id = actor->info->id;
                    g_battle_state.parts[part].slotted = 1;
                    break;
                }
                break;
            }
        }
    }
    for (i = 0; i < 32; i++) {
        g_board_actors[i].bits134.bit1 = 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_add_marked_actor_parts);
#endif

extern "C" {
extern u16 D_005051AC;
s32 script_op_actor_cell_rule_apply(void);
}

extern "C" {
extern u8 g_current_actor;
extern u8 g_battle_player;
extern u16 D_005051A8;
void actor_add_tile_bonus(Actor *actor, u8 id, s32 setElement);
void battle_card_remove(u16 actor);
s32 battle_card_add(u8 actor, u16 id, u8 level, u8 exp);
s32 script_op_group_combo_apply(void);
}

#ifdef NON_MATCHING
/* Script opcode: turns the selected actor (g_board_marker.selectedActor) into the result card of
 * its board cell rule (actor_cell_rule_result, the command menu's entry 0x40) and returns 1.
 * - Keeps the old cost in D_005051AC (script_op_points_pay_cost's arg 3), makes the actor the new
 *   card at level 1 with no experience (actor_set_card, the tile and cell bonuses, full HP, its
 *   effect fields and state cleared, actor_clamp_stats).
 * - Replaces its card record (battle_card_remove, battle_card_add at level 1); in game mode 2 the
 *   part record's bit 13 in g_battle_state_copies carries over to the new record.
 * - Sets script registers 0-2 to 10, the new card id and the actor's owner. */
s32 script_op_actor_cell_rule_apply(void) {
    Actor *actor;
    u16 id;
    bool found;
    u8 side;

    actor = &g_board_actors[g_board_marker.selectedActor];
    id = actor_cell_rule_result(actor);
    side = g_battle_player;
    D_005051AC = actor->cost;
    found = false;
    actor->info->level = 1;
    actor->info->exp = 0;
    actor_set_card(actor, id, 1);
    actor_add_tile_bonus(actor, g_battle_state.vars.bonusTile, 0);
    actor_add_cell_bonus(actor, 1);
    actor->info->variantHp = actor->variantMaxHp;
    actor->info->cardHp = actor->cardMaxHp;
    actor->info->hp = actor->maxHp;
    actor->info->bits10.bit6 = 0;
    actor->info->effectCard = 0;
    actor->info->effectFlags = 0;
    actor->info->effectAmount = 0;
    actor->info->effectCounter = 0;
    actor->info->fields11.state = 0;
    actor_clamp_stats(actor);
    if (flag_get_number(0x445, 2) == 2) {
        BattleState *state = g_battle_state_copies.cur[side];
        BattleItem *item = &state->items[g_battle_state.cards[g_board_marker.selectedActor].unk4];
        if (item->present && state->parts[item->sub + item->id * 5].flag13) {
            found = true;
        }
    }
    battle_card_remove(g_board_marker.selectedActor);
    battle_card_add(g_board_marker.selectedActor, id, 1, 0);
    if (flag_get_number(0x445, 2) == 2 && found) {
        BattleState *state = g_battle_state_copies.cur[side];
        s32 k = g_battle_state.cards[g_board_marker.selectedActor].unk4;
        if (state->items[k].present) {
            state->parts[state->items[k].sub + state->items[k].id * 5].flag13 = 1;
        }
    }
    g_script_data.regs[0].w = 10;
    g_script_data.regs[1].w = id;
    g_script_data.regs[2].w = actor->info->owner;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_actor_cell_rule_apply);
#endif

/* Script opcode: clears the operand actor's effect fields and state, then fills script registers
 * 0-3 with 1, its card id (+0x200 on the second side), its owner | 0x80 and its index. */
s32 script_op_actor_clear_effects(void) {
    s32 index = (u8)actor_resolve_code(g_script_data.code[g_script_data.pos], 0);
    Actor *actor = &g_board_actors[index];
    actor->info->bits10.bit6 = 0;
    actor->info->effectCard = 0;
    actor->info->effectFlags = 0;
    actor->info->effectAmount = 0;
    actor->info->effectCounter = 0;
    actor->info->fields11.state = 0;
    g_script_data.regs[0].w = 1;
    g_script_data.regs[1].w = actor->info->id;
    if (index >= 16) {
        g_script_data.regs[1].w += 0x200;
    }
    g_script_data.regs[2].w = actor->info->owner;
    g_script_data.regs[2].w |= 0x80;
    g_script_data.regs[3].w = (u8)index;
    g_script_data.pos += 1;
    return 1;
}

/* Script opcode: writes the operand actor's level and experience back to its card record
 * (battle_card_set_level). */
s32 script_op_card_store_level(void) {
    u8 id = actor_resolve_code(g_script_data.code[g_script_data.pos], 0);
    Actor *actor = &g_board_actors[id];
    ActorInfo *info = actor->info;
    battle_card_set_level(id, info->id, info->level, info->exp);
    g_script_data.pos += 1;
    return 1;
}

/* Script opcode: lists the moving side's card combination groups in g_actor_groups
 * (battle_find_card_combos); takes no operand and returns 1. */
s32 script_op_find_card_combos(void) {
    battle_find_card_combos();
    return 1;
}

/* A group of actors, one 0x10-byte entry of g_actor_groups (script_op_group_find_selected): a 64-bit mask of
 * actors and two halfwords. Which code fills the groups is still open. */
typedef struct ActorGroup {
    /* 0x00 */ u64 mask;
    /* 0x08 */ u16 unk08;
    /* 0x0A */ u16 unk0A;
    /* 0x0C */ char pad0C[4];
} ActorGroup;

/* g_actor_groups: the actor groups and the group found from them (script_op_group_find_selected); D_005051AA,
 * D_005051AB and D_005051A3 are its actorCount, current and actors fields under their own symbols. */
typedef struct ActorGroups {
    /* 0x0000 */ ActorGroup sets[0x100];
    /* 0x1000 */ u8 count;
    /* 0x1001 */ u8 chosen;
    /* 0x1002 */ u8 hits;
    /* 0x1003 */ u8 actors[5];
    /* 0x1008 */ u16 unk1008;
    /* 0x100A */ u8 actorCount;
    /* 0x100B */ u8 current;
    /* 0x100C */ u16 unk100C;
} ActorGroups;

extern "C" ActorGroups g_actor_groups;

#ifdef NON_MATCHING
extern "C" s32 script_op_group_find_selected(void);
/* Finds the first set of g_actor_groups holding the current actor (g_board_marker.selectedActor): lists the set's
 * actors (actorCount of them, the current one at index current) and counts in hits the sets
 * from there on that hold the current actor. */
s32 script_op_group_find_selected(void) {
    s32 i;
    s32 j;
    s32 n;
    u64 bit;

    g_actor_groups.actorCount = 0;
    g_actor_groups.hits = 0;
    bit = 1 << g_board_marker.selectedActor;
    for (i = 0; i < g_actor_groups.count; i++) {
        if (bit & g_actor_groups.sets[i].mask) {
            n = 0;
            for (j = 0; j < 32; j++) {
                if ((1 << j) & g_actor_groups.sets[i].mask) {
                    if (g_board_marker.selectedActor == j) {
                        g_actor_groups.current = n;
                    }
                    g_actor_groups.actors[n] = j;
                    n++;
                }
            }
            g_actor_groups.unk100C = g_actor_groups.sets[i].unk0A;
            g_actor_groups.chosen = i;
            g_actor_groups.hits++;
            g_actor_groups.unk1008 = g_actor_groups.sets[i].unk08;
            g_actor_groups.actorCount = n;
            break;
        }
    }
    for (; i < g_actor_groups.count; i++) {
        if (bit & g_actor_groups.sets[i].mask) {
            for (j = 0; j < 32; j++) {
                if ((1 << j) & g_actor_groups.sets[i].mask) {
                    g_actor_groups.hits++;
                    break;
                }
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_group_find_selected);
#endif

#ifdef NON_MATCHING
/* Script opcode: steps through the actors of the group script_op_group_find_selected found: index D_005051AB
 * goes back (op[0] 0) or forward, wrapping at the group's actor count D_005051AA, and that actor
 * becomes g_board_marker.selectedActor. */
s32 script_op_group_cycle_selected(void) {
    if (g_script_data.code[g_script_data.pos] == 0) {
        if (D_005051AB > 0) {
            D_005051AB -= 1;
        } else {
            D_005051AB = D_005051AA - 1;
        }
    } else {
        if (D_005051AB + 1 < D_005051AA) {
            D_005051AB += 1;
        } else {
            D_005051AB = 0;
        }
    }
    g_board_marker.selectedActor = D_005051A3[D_005051AB];
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_group_cycle_selected);
#endif

/* Script opcode: picks one of three s16 jumps by the found group's actor count D_005051AA (2: the
 * first, 3: the second, 5: the third); any other count skips all three. */
s32 script_op_jump_by_group_size(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    switch (D_005051AA) {
    case 2:
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        break;
    case 3:
        g_script_data.pos += 2;
        g_script_data.pos += (s16)((op[3] << 8) | op[2]);
        break;
    case 5:
        g_script_data.pos += 4;
        g_script_data.pos += (s16)((op[5] << 8) | op[4]);
        break;
    default:
        g_script_data.pos += 6;
        break;
    }
    return 1;
}

#ifdef NON_MATCHING
/* Script opcode: carries out the card combination script_op_group_find_selected found: the
 * current actor (g_current_actor) becomes card D_005051A8 (g_actor_groups' word at 0x1008) at
 * level 1 with no experience (actor_set_card, the tile and cell bonuses, full HP, its effect
 * fields cleared), the card records of all the group's members (D_005051A3, D_005051AA of them)
 * are removed and the new card is added in the current actor's slot; in game mode 2 a member's
 * part record bit 13 in g_battle_state_copies carries over. Sets script registers 0-2 to 10, the
 * new card id and the actor's owner; returns 1. */
s32 script_op_group_combo_apply(void) {
    Actor *actor;
    u16 id;
    s32 i;
    bool found;
    u8 side;

    actor = &g_board_actors[g_current_actor];
    found = false;
    id = D_005051A8;
    side = g_battle_player;

    actor->info->level = 1;
    actor->info->exp = 0;
    actor_set_card(actor, id, 1);
    actor_add_tile_bonus(actor, g_battle_state.vars.bonusTile, 0);
    actor_add_cell_bonus(actor, 1);
    actor->info->hp = actor->maxHp;
    actor->info->cardHp = actor->cardMaxHp;
    actor->info->bits10.bit6 = 0;
    actor->info->effectCard = 0;
    actor->info->effectFlags = 0;
    actor->info->effectAmount = 0;
    actor->info->effectCounter = 0;
    for (i = 0; i < g_actor_groups.actorCount; i++) {
        if (flag_get_number(0x445, 2) == 2) {
            BattleState *state = g_battle_state_copies.cur[side];
            s32 k = g_battle_state.cards[g_actor_groups.actors[i]].unk4;
            if (state->items[k].present && state->parts[state->items[k].sub + state->items[k].id * 5].flag13) {
                found = true;
            }
        }
        battle_card_remove(g_actor_groups.actors[i]);
    }
    battle_card_add(g_current_actor, id, 1, 0);
    if (flag_get_number(0x445, 2) == 2 && found) {
        BattleState *state = g_battle_state_copies.cur[side];
        s32 k = g_battle_state.cards[g_current_actor].unk4;
        if (state->items[k].present) {
            state->parts[state->items[k].sub + state->items[k].id * 5].flag13 = 1;
        }
    }
    g_script_data.regs[0].w = 10;
    g_script_data.regs[1].w = id;
    g_script_data.regs[2].w = actor->info->owner;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_group_combo_apply);
#endif

/* Script opcodes 33, 34, 38 and 39 do nothing and go on (they read no operand). */
s32 script_op_nop_424660_33(void) {
    return 1;
}

s32 script_op_nop_424660_34(void) {
    return 1;
}

/* Script opcode: as script_op_actor_card_mark (marks the actor's card) for a first-side actor only, the
 * item bit only when flag number 0x445 is 0. */
s32 script_op_actor_card_mark_first_side(void) {
    s32 index = actor_resolve_code(g_script_data.code[g_script_data.pos], 0);
    Actor *actor;
    if (index < 16) {
        g_battle_state.cards[index].word.flag4 = 1;
        actor = &g_board_actors[index];
        actor->info->bits10.bit4 = 1;
        if (flag_get_number(0x445, 2) == 0 && index < 16) {
            g_battle_state.items[g_battle_state.cards[index].unk4].outOfUse = 1;
        }
    }
    g_script_data.pos += 1;
    return 1;
}

/* The animation of the found actor group (D_005051A3[], D_005051AA actors; the card combination
 * group of battle_find_card_combos): a step machine on g_script_subop that returns 0x80 while it
 * runs and 1 when done.
 * Steps 0-2: makes eight stage entries of id 0x300A6 per member (stage_entry_create, kept in the
 *   IntList D_00505650) and waits until their scenes are built (scene_is_built).
 * Step 4: puts each member's entries on it, 5 units towards the camera (xform_move_to), with
 *   falling alphas (entry_chain_set_alpha: (8 - k) * 16 over 120) and sets the timer D_00505658 to 90.
 * Step 5: fades the members out (actor_set_alpha to 0 over 30) and works out from the entries'
 *   centre a circle per member (centre D_005056A0, radius D_00505680, start angle D_00505660).
 * Steps 6-8: turns the entries along those circles each frame (g_frame_time), moves the camera
 *   to the centre (cam_move_target, 90) and fades the scene light (scene_light_fade(2, 60)); at
 *   the end it stops the entries (stage_entry_stop) and empties the list. */
INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_group_combo_anim);

/* Script opcode: places the model of an actor (operand byte 1, actor_resolve_code) at the spot a
 * per-card table gives for its card (20-byte rows: card id, x, y, z, scale, as floats, ended by a
 * negative id), offset by its g_card_model_fit record and scaled by the row's scale times the
 * record's scale in percent (a matrix through entry_set_object_matrix when actor_build_remap finds
 * the node, else xform_scale_to).
 * - Operand byte 0 non-zero: the 35-row table D_00424720; turns the actor to (0, pi, 0) and moves
 *   it there over the time in operands 2-3. Four operand bytes.
 * - Byte 0 zero: the 19-row table D_004249E0 (offset x and z the other way); puts the actor 20
 *   below the spot, raises it to 2 below over the time in operands 2-3 (flags 0x800004) and then
 *   onto it over the time in operands 4-5 (flag 0x2000). Six operand bytes. */
INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_actor_place_card_model);

s32 script_op_nop_424660_38(void) {
    return 1;
}

s32 script_op_nop_424660_39(void) {
    return 1;
}

/* Script opcode: sets up g_point_alloc for a starting setup (200 points to spend, row bases 0x32 and
 * 0xA0, counts 0), the first player's money to 400 and both D_00486672 entries to 0xCF0, 10, 3. */
s32 script_op_points_init(void) {
    g_point_alloc.row1Base = 0xA0;
    g_point_alloc.row0Base = 0x32;
    g_point_alloc.unk04 = 0;
    g_point_alloc.row0Points = 0;
    g_point_alloc.row1Points = 0;
    g_point_alloc.row2Points = 0;
    g_battle_state.players[0].money = 0x190;
    g_point_alloc.pointsLeft = 0xC8;
    g_point_alloc.unk0E = 0;
    g_point_alloc.unk13 = 0;
    D_00486672[0].unk00 = 0xCF0;
    D_00486672[0].unk04 = 0xA;
    D_00486672[0].unk06 = 3;
    D_00486672[1].unk00 = 0xCF0;
    D_00486672[1].unk04 = 0xA;
    D_00486672[1].unk06 = 3;
    return 1;
}

/* The pad step of the 200-point setup that script_op_points_init starts and
 * script_op_points_store_player stores: up/down (0x10/0x40) move the row of the menu at
 * g_battle_mgr 0x174 (0-2, copied to unk0E), right (0x20) spends a point on the row and left (0x80)
 * takes one back; after ten presses of the same direction a press moves up to ten points at once.
 * Row 0 adds 3 to unk04 (the money, kept below 400 + unk04 = 1000), row 1 adds 1 to row0Points
 * (row0Base + row0Points stays below 400), row 2 adds 4 to row1Points (row1Base + row1Points below
 * 999); pointsLeft counts them. Cross (0x4000) jumps by the first offset when no points are left,
 * else by the second; circle (0x2000) by the third. A move or change steps over the offsets and
 * returns 1, else 0x80. */
INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_points_edit_setup);

/* Script opcode: stores g_point_alloc's two sums in the first player's leaderGain and leaderHp and
 * sets its money to 400 plus the count at 0x04, at most 999. */
s32 script_op_points_store_player(void) {
    s32 v;
    g_battle_state.players[0].leaderGain = g_point_alloc.row0Base + g_point_alloc.row0Points;
    g_battle_state.players[0].leaderHp = g_point_alloc.row1Base + g_point_alloc.row1Points;
    v = g_point_alloc.unk04 + 400;
    if (v < 999) {
        g_battle_state.players[0].money = v;
    } else {
        g_battle_state.players[0].money = 999;
    }
    return 1;
}

/* Script opcode: when the actor chosen in the menu is live, makes it the current one and jumps
 * by the s16 operand; otherwise goes on. */
s32 script_op_menu_actor_jump_if_live(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 id = g_menu_list.entries[g_actor_set.menu.index];
    Actor *actor = &g_board_actors[id];
    if (actor->flags & 1) {
        g_actor_selection.current = id;
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    } else {
        g_script_data.pos += 2;
        return 1;
    }
}

/* Script opcode: clears the six menu values, sets g_battle_state.unk8A0[0] to 0x1F and the first D_00486672
 * entry to 0xF0, 0x1E, 4. */
s32 script_op_424660_44(void) {
    g_actor_set.menu.values[0] = 0;
    g_actor_set.menu.values[1] = 0;
    g_actor_set.menu.values[2] = 0;
    g_actor_set.menu.values[3] = 0;
    g_actor_set.menu.values[4] = 0;
    g_actor_set.menu.values[5] = 0;
    g_battle_state.player0Name[0] = 0x1F;
    D_00486672[0].unk00 = 0xF0;
    D_00486672[0].unk04 = 0x1E;
    D_00486672[0].unk06 = 4;
    return 1;
}

/* Script opcode: the pad input of the name entry screen, typing player 0's name (D_00490680,
 * 0x1F-terminated) from the 17 x 5 letter grid D_00416BC0. Returns 0x80 while no button is new.
 * - The arrows (0x10/0x20/0x40/0x80 of D_00486652) move the grid cursor, column D_004934E6 and
 *   row D_004934E7, wrapping; with sound 0 (snd_channel_play_scaled) it returns 1 past its
 *   2-byte operand.
 * - Button 0x4000 types the letter under the cursor at length D_004934E8 when the name, measured
 *   in a 0x280 x 0x28 message window (msg_window_init, msg_line_width), is under 0x100 pixels
 *   and the length + 2 under 0x28 (sound 1); at the width limit the press ends the entry.
 * - Button 0x2000 deletes the last letter (sound 2; sound 3 when the name is empty).
 * - Start (8) ends the entry: a name of spaces only, or none, becomes a 16-letter default.
 * Ending sets D_004934EA and jumps by the s16 operand; the next call steps 2 bytes on. */
INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_name_entry_input);

/* Script opcode: jumps by the s16 operand when this side's leader (actor 0 or 16) is live. */
s32 script_op_jump_if_leader_live(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 side = 0;
    if (g_battle_state.vars.side != 0) {
        side += 0x10;
    }
    Actor *actor = &g_board_actors[side];
    if (actor->flags & 1) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    } else {
        g_script_data.pos += 2;
        return 1;
    }
}

/* Script opcode: jumps by the s16 operand after the actor byte when that actor has an owner,
 * unless flag number 0x445 is 2. */
s32 script_op_jump_if_actor_owned(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    Actor *actor = &g_board_actors[actor_resolve_code(op[0], 0)];
    if (flag_get_number(0x445, 2) == 2) {
        g_script_data.pos += 3;
        return 1;
    } else if (actor->info->owner != 0) {
        g_script_data.pos += 1;
        g_script_data.pos += (s16)((op[2] << 8) | op[1]);
        return 1;
    } else {
        g_script_data.pos += 3;
        return 1;
    }
}

/* Dispatcher of jtbl_00424B70 by the sub-opcode g_script_subop; returns the handler's result.
 * Most handlers set an actor's level, experience, info bits, byte 7 or hp. */
s32 script_op_actor_info(void) {
    return jtbl_00424B70[g_script_data.args[0]]();
}

/* Script opcode: skips its 2-byte operand. */
s32 script_op_nop_424B70_0(void) {
    g_script_data.pos += 2;
    return 1;
}

/* Script opcode: sets the operand actor's card level to op[1], adds op[2] to its experience (or
 * sets it when 0), and copies both to the actor's info. */
s32 script_op_card_set_level(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 index = actor_resolve_code(op[0], 0);
    Actor *actor;
    g_battle_state.cards[index].word.level = op[1];
    if (g_battle_state.cards[index].exp != 0) {
        g_battle_state.cards[index].exp += op[2];
    } else {
        g_battle_state.cards[index].exp = op[2];
    }
    actor = &g_board_actors[index];
    actor->info->level = g_battle_state.cards[index].word.level;
    actor->info->exp = g_battle_state.cards[index].exp;
    g_script_data.pos += 3;
    return 1;
}

/* Script opcode: sets info bit 5 of the operand actor to op[1]. */
s32 script_op_actor_set_info_bit5(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 index = actor_resolve_code(op[0], 0);
    u8 flag = op[1];
    Actor *actor = &g_board_actors[index];
    ActorInfo *info = actor->info;
    info->bits10.bit5 = flag;
    g_script_data.pos += 2;
    return 1;
}

/* Script opcode: on every live actor op[1] selects (0xFF: all 32; 0x40..0x7F: the matches of
 * actor_find_by_owner; else the one actor_resolve_code finds), clears (op[0] 0), raises (1, up to 0xFF) or
 * lowers (2, down to 0) its info byte 7. */
extern "C" s32 script_op_actor_counter_change(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i;

    if (op[1] == 0xFF) {
        i = 0;
    } else {
        i = actor_resolve_code(op[1], 0);
    }
    while (i >= 0) {
        Actor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !(actor->flags & 0x8000)) {
            switch (op[0]) {
            case 0:
                actor->info->scriptCounter = 0;
                break;
            case 1: {
                u8 *count = &actor->info->scriptCounter;
                s32 n = *count;

                if (n < 0xFF) {
                    *count = n + 1;
                }
                break;
            }
            case 2: {
                u8 *count = &actor->info->scriptCounter;
                s32 n = *count;

                if (n > 0) {
                    *count = n - 1;
                }
                break;
            }
            }
        }
        i++;
        if (op[1] == 0xFF) {
            if (i >= 32) {
                break;
            }
        } else if (op[1] >= 0x40) {
            if (op[1] < 0x80) {
                i = actor_find_by_owner(op[1] - 0x40, i);
            } else {
                break;
            }
        } else {
            break;
        }
    }
    g_script_data.pos += 2;
    return 1;
}

#ifdef NON_MATCHING
/* Script opcode: selects the live actor with the highest info byte 7 (none: 0xFF). When one was
 * found the operand is taken as an absolute script position (pos = operand + 2, as the game's
 * asm stores it), where the other jumps add it to pos. */
extern "C" s32 script_op_select_highest_counter(void) {
    s32 i;
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 best = 0;

    g_actor_selection.selected = 0xFF;
    for (i = 0; i < 32; i++) {
        if (g_board_actors[i].flags & 1) {
            if (best < g_board_actors[i].info->scriptCounter) {
                best = g_board_actors[i].info->scriptCounter;
                g_actor_selection.selected = i;
            }
        }
    }
    if (g_actor_selection.selected == 0xFF) {
        g_script_data.pos += 2;
    } else {
        g_script_data.pos = (s16)((op[1] << 8) | op[0]);
        g_script_data.pos += 2;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_select_highest_counter);
#endif

/* Script opcode (4 bytes): compares the stats of actor op[0] at its previous cell (prev at 0x80) and
 * at its current one, and jumps by op[2..3] on the change op[1] asks for; otherwise, and when bit 1
 * of the actor's info byte 0x11 is clear, it steps 4 bytes.
 * - Two scratch actors copy its bytes 0x134-0x16F and info with its card, owner and level, and get
 *   their stats as the battle screen does (actor_set_card, actor_recalc_stats_mode,
 *   actor_add_tile_bonus_mode, actor_add_cell_bonus_at for the cell); the current-cell one also
 *   keeps the eight flag bytes actor_add_cell_bonus_at writes.
 * - op[1] 1: jumps when stats 0x13E, 0x142 and 0x144 are each at least as high at the current cell
 *   and a flag byte has a bit of 0x2A (0x22 for card 0x115); op[1] 2: when each is at least as high
 *   at the previous cell and a flag byte has a bit of 0x15 (0x11 for card 0x115). What the flag
 *   bits stand for is not read. Returns 1. */
INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", script_op_jump_by_move_stat_change);

/* Script opcode: sets (op[1] != 0) or clears info bit 7 of an actor: the selected one (op[0]
 * 0xFD), the current one (0xFE) or actor op[0]. */
extern "C" s32 script_op_actor_set_info_bit7(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 which = op[0];
    Actor *actor;

    if (which == 0xFD) {
        actor = &g_board_actors[g_actor_selection.selected];
    } else if (which == 0xFE) {
        actor = &g_board_actors[g_actor_selection.current];
    } else {
        actor = &g_board_actors[which];
    }
    if (op[1]) {
        actor->info->bits11.bit7 = 1;
    } else {
        actor->info->bits11.bit7 = 0;
    }
    g_script_data.pos += 2;
    return 1;
}

/* Script opcode: picks the actor in slots 1-15 (flag bit 0 set, info bit 4 clear) with the
 * lowest byte at g_ai_orders.ranks[slot], then skips the 2-byte operand when its info word 8
 * is above 0, else jumps by it. */
extern "C" s32 script_op_jump_if_top_ranked_down(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u16 found;
    Actor *actor;
    s32 i;
    u16 best;

    ai_rank_attackers();
    best = 0xFFFF;
    found = best;
    actor = D_004FEC70;
    for (i = 1; i < 16; i++, actor++) {
        if ((actor->flags & 1) && !actor->info->bits10.bit4 && best > g_ai_orders.ranks[i]) {
            best = g_ai_orders.ranks[i];
            found = i;
        }
    }
    actor = &g_board_actors[found];
    if (actor->info->hp <= 0) {
        g_script_data.pos += (u16)((op[1] << 8) | op[0]);
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}

/* Script opcode: restores the operand actor's hp to its maximum and clears its state. */
s32 script_op_actor_heal(void) {
    Actor *actor = &g_board_actors[actor_resolve_code(g_script_data.code[g_script_data.pos], 0)];
    actor->info->hp = actor->maxHp;
    actor->info->fields11.state = 0;
    g_script_data.pos += 1;
    return 1;
}

/* Script opcodes 9-14 do nothing and go on. */
s32 script_op_nop_424B70_9(void) {
    return 1;
}

s32 script_op_nop_424B70_10(void) {
    return 1;
}

s32 script_op_nop_424B70_11(void) {
    return 1;
}

s32 script_op_nop_424B70_12(void) {
    return 1;
}

s32 script_op_nop_424B70_13(void) {
    return 1;
}

s32 script_op_nop_424B70_14(void) {
    return 1;
}

/* Script opcode: clears flag 0x470. */
s32 script_op_flag_clear_470(void) {
    flag_clear(0x470);
    return 1;
}

/* Creates the file request queue g_file_queue (an empty 0x30-byte queue, file_queue_init) when
 * there is none; called once from game_init. */
void file_queue_create(void) {
    if (g_file_queue == 0) {
        FileQueue *queue = (FileQueue *)__nw__FUi(0x30);
        if (queue != 0) {
            queue = file_queue_init(queue);
        }
        g_file_queue = queue;
    }
}

/* Steps g_file_queue each frame (file_queue_update) once it exists; called from game_frame. */
void file_queue_frame(void) {
    if (g_file_queue != 0) {
        file_queue_update(g_file_queue);
    }
}

/* Constructor of the file request queue: clears all twelve words (no requests, no buffer) and
 * returns the queue. */
FileQueue *file_queue_init(FileQueue *queue) {
    queue->flags = 0;
    queue->state = 0;
    queue->loadedCount = 0;
    queue->count = 0;
    queue->bufUsed = 0;
    queue->items = 0;
    queue->capacity = 0;
    queue->buf = 0;
    queue->bufBlock = 0;
    queue->bufSize = 0;
    queue->pool = 0;
    queue->delay = 0;
    return queue;
}

/* Gives the queue its shared load buffer: `size` bytes (allocated rounded up to 0x40, aligned
 * to 0x40) from pool `pool` (clamped to -2 at least; 0 when mem_can_alloc says it will not fit),
 * keeping size and pool at 0x24 and 0x28 and setting state 3. Returns 1, 0 when the allocation
 * fails (pool -1, no buffer), or -1 when flags bit 0 is set or a buffer is already there.
 * The caller anim2d_file_queue_alloc asks for 0x600000 bytes from pool 0. mem_alloc_zeroed's allocator
 * does not use the pool argument, so what the pool number selects is not confirmed. */
INCLUDE_ASM("asm/nonmatchings/game/game_3B1960", file_queue_alloc_buffer);

