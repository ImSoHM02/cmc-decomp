/* Script opcodes of the battle's turn flow: entries 17-47 of jtbl_004174A0 (whose turn it is, the side
 * menus, the stage flags, the saved copies of the battle state for the deck screen) and entries 0-31 of
 * the sub-table jtbl_004594B0 (player records, points and costs, script files, actor removal and respawn). */
#include "common.h"
#include "game/fileload.h"
#include "game/scene.h"
#include "game/modelfit.h"
#include <string.h>
#include "game/shop.h"
#include "game/actor.h"
#include "game/battle.h"
#include "game/board.h"
#include "game/script.h"
#include "game/stage.h"
#include "game/card.h"
#include "game/flags.h"
#include "alchemy/igMemoryPool.h"
#include "game/pad.h"

/* Script opcodes of the battle flow, entries 17-47 of jtbl_004174A0 and 0-31 of the sub-opcode
 * table jtbl_004594B0: whose turn it is and the round, jumps on the cursor cell and the menu,
 * the two saved copies of the battle state per side (g_battle_state_copies), the part lists the deck screen
 * picks from, the players' points counted up or down on screen, and a few actor and file steps
 * (docs/game-engine.md 9.1). Compiled as C++ (configure.py), so
 * functions that keep their func_XXXXXXXX names are declared extern "C" here. */




extern "C" {

extern u16 D_00417590[][6];
extern u16 D_004175E0[][6];
extern u8 D_00417560[][6];
extern u8 D_00504128;
extern u8 D_00504130;
extern u8 g_turn_order_winner;
extern u8 g_card_records_backup[];
extern u8 g_item_records_backup[];
extern u8 g_part_records_backup[];
extern "C" {
}
typedef struct UnkTime37 {
    f32 value;
} UnkTime37;
extern "C" {
extern const UnkTime37 D_00417630;
extern igMatrix44f D_004FE880;
extern igMatrix44f D_004FE8C0;
void func_001DA270(igMatrix44f *matrix, const igVec3f *scale);
s32 actor_build_remap(StageEntry *entry, UnkTime37 *time, s32 count);
void entry_set_object_matrix(StageEntry *entry, void *index, igMatrix44f *matrix);
}
extern u8 *g_shop_card_list;
extern s32 g_script_file_request;
extern u16 D_00504092;
extern u8 D_005051CD;
extern Flags8 D_005051D1;
extern s32 (*jtbl_004594B0[])(void);

s32 file_load_start(s32 dest, s32 table, s32 index);
void *xform_move_to(void *pose, f32 *pos, s32 time, s32 mode);
s32 bitset_test(u8 *bits, u16 bit);
void board_move_range_show(u8 slot);
s32 cam_anim_play(u8 index, s16 speed, u8 flags);
void actors_clear_marks(void);


s32 script_op_cursor_cell_side_toggle(void); s32 script_op_jump_if_player0_first(void); s32 script_op_jump4_menu_side(void); s32 script_op_jump_menu_column(void);
s32 script_op_player_vars_set(void); s32 script_op_jump_cursor_cell_side(void); s32 script_op_bit1_load(void); s32 script_op_menu_values_reset(void);
s32 script_op_cam_anim_play_table(void); s32 script_op_card_marks_clear(void); s32 script_op_stage_flags_clear(void); s32 script_op_item_marks_rebuild(void);
s32 script_op_pick_least_owned_cards(void); s32 script_op_menu_parts_take(void); s32 script_op_stage_flag_count(void); s32 script_op_stage_values_load(void);
s32 script_op_two_player_setup_menu(void); s32 script_op_state_copies_alloc(void); s32 script_op_state_copies_free(void); s32 script_op_part_list_build(void);
s32 script_op_part_lists_free(void); s32 script_op_side_pick_part(void); s32 script_op_state_restore(void); s32 script_op_state_save(void);
s32 script_op_jump_if_stage_entry(void); s32 script_op_flags_merge_saved(void); s32 script_op_side_pick_clear(void); s32 script_op_nop_4174A0_44(void);
s32 script_op_nop_4174A0_45(void); s32 script_op_nop_4174A0_46(void); s32 script_op_nop_4174A0_47(void); s32 func_00381930(void);
s32 script_op_battle_cards_backup(void); s32 script_op_bonus_tile_set(void); s32 script_op_duelists_setup(void); s32 script_op_players_points_init(void);
s32 script_op_nop_4594B0_4(void); s32 script_op_player_values_set(void); s32 script_op_points_add_actor_gain(void); s32 script_op_actor_grow_slide_in(void);
s32 script_op_attack_pair_place(void); s32 script_op_jump_on_slot_count(void); s32 script_op_points_add_gain(void); s32 script_op_jump_on_cost(void);
s32 script_op_points_pay_cost(void); s32 script_op_jump_if_none_affordable(void); s32 script_op_script_file_load(void); s32 script_op_script_file_call(void);
s32 script_op_scale_matrix_set(void); s32 script_op_actor_move_card_pos(void); s32 script_next_player(void); s32 script_op_first_player_turn(void);
s32 script_op_set_player(void); s32 script_op_jump_on_bit1(void); s32 script_op_jump_if_first_player_turn(void); s32 script_op_file_actor_model_load(void);
s32 script_op_move_range_show(void); s32 script_op_card_value_to_reg(void); s32 script_op_actors_move_to_solid_cells(void); s32 script_op_actors_remove_by_clip(void);
s32 script_op_actors_respawn_removed(void); s32 script_op_actors_clear_stats(void); s32 script_op_attack_save(void); s32 script_op_attack_restore(void);

}

/* Frees a block of ig_free_block's heap (as game_30A050). */
static inline void Mem_free(void *p) {
    if (p != NULL) {
        ig_free_block(p);
    }
}

/* Script opcode: flips bit 1 of g_battle_state.vars.bits18A when the cursor cell (g_board_marker.cell.x,
 * g_board_marker.cell.z) has flag 0x200 while side 1 plays, or flag 0x400 while side 0 plays. Returns 1. */
#ifdef NON_MATCHING
s32 script_op_cursor_cell_side_toggle(void) {
    s32 side = g_battle_state.vars.side;
    Board *board = g_board;
    if ((board->cells[g_board_marker.cell.x + g_board_marker.cell.z * board->grids[board->gridIndex]->w].flags & 0x200) && side != 0) {
        g_battle_state.vars.bits18A.bit1 += 1;
        g_battle_state.vars.bits18A.bit1 = g_battle_state.vars.bits18A.bit1 & 1;
    }
    if ((board->cells[g_board_marker.cell.x + g_board_marker.cell.z * board->grids[board->gridIndex]->w].flags & 0x400) && side == 0) {
        g_battle_state.vars.bits18A.bit1 += 1;
        g_battle_state.vars.bits18A.bit1 = g_battle_state.vars.bits18A.bit1 & 1;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_cursor_cell_side_toggle);
#endif

/* Script opcode: jumps by the signed op[0..1] when the first player (bits18A bit 0) is player 0,
 * else steps over it. */
s32 script_op_jump_if_player0_first(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    if (!g_battle_state.vars.bits18A.bit0) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}

/* Script opcode: four-way jump. Game mode flag_get_number(0x445, 2) == 2 takes the offsets at
 * op[4..7], else op[0..3]; within each pair the menu side g_turn_order_winner picks the second. */
s32 script_op_jump4_menu_side(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    if (flag_get_number(0x445, 2) == 2) {
        if (g_turn_order_winner != 0) {
            g_script_data.pos += 6;
            g_script_data.pos += (s16)((op[7] << 8) | op[6]);
        } else {
            g_script_data.pos += 4;
            g_script_data.pos += (s16)((op[5] << 8) | op[4]);
        }
    } else if (g_turn_order_winner != 0) {
        g_script_data.pos += 2;
        g_script_data.pos += (s16)((op[3] << 8) | op[2]);
    } else {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
    }
    return 1;
}

/* Script opcode: jumps by op[0..1] when the menu column D_005051CD is 0, else by op[2..3] (+2). */
s32 script_op_jump_menu_column(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    if (D_005051CD != 0) {
        g_script_data.pos += 2;
        g_script_data.pos += (s16)((op[3] << 8) | op[2]);
    } else {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
    }
    return 1;
}

/* Script opcode: for player op[0], sets the bytes vars.unk18B and unk18D from op[1], op[2] and the
 * halfword vars.unk190 from op[3..4]. */
s32 script_op_player_vars_set(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 i = op[0];
    g_battle_state.vars.unk18B[i] = op[1];
    g_battle_state.vars.unk18D[i] = op[2];
    g_battle_state.vars.unk190[i] = (op[4] << 8) | op[3];
    g_script_data.pos += 5;
    return 1;
}

/* Script opcode: jumps by op[0..1] when the cursor cell has flag 0x400 while side 1 plays or flag
 * 0x200 while side 0 plays (the reverse pairing of script_op_cursor_cell_side_toggle), else steps over it. */
s32 script_op_jump_cursor_cell_side(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 side = g_battle_state.vars.side;
    Board *board = g_board;
    BoardCell *cell = &board->cells[g_board_marker.cell.x + g_board_marker.cell.z * board->grids[board->gridIndex]->w];
    if ((cell->flags & 0x400) && side != 0) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    cell = &board->cells[g_board_marker.cell.x + g_board_marker.cell.z * board->grids[board->gridIndex]->w];
    if ((cell->flags & 0x200) && side == 0) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}

/* Script opcode: copies bit 7 of D_005051D1 into bit 1 of vars.bits18A (the bit script_op_jump_on_bit1
 * tests). */
s32 script_op_bit1_load(void) {
    if (!D_005051D1.bit7) {
        g_battle_state.vars.bits18A.bit1 = 0;
    } else {
        g_battle_state.vars.bits18A.bit1 = 1;
    }
    return 1;
}

/* Script opcode: zeroes the menu values 0-4 and sets value 5 from the operand byte. */
s32 script_op_menu_values_reset(void) {
    g_actor_set.menu.values[0] = 0;
    g_actor_set.menu.values[1] = 0;
    g_actor_set.menu.values[2] = 0;
    g_actor_set.menu.values[3] = 0;
    g_actor_set.menu.values[4] = 0;
    g_actor_set.menu.values[5] = g_script_data.code[g_script_data.pos];
    g_script_data.pos += 1;
    return 1;
}

/* Script opcode: plays camera animation D_00417560[D_00504128][D_00504130] forward (1000) when the
 * D_00417590 entry is below the D_004175E0 entry, else backward (-1000). Both arms of the flag
 * 0x35F test do the same. */
s32 script_op_cam_anim_play_table(void) {
    if (flag_test(0x35F) != 0) {
        if (D_00417590[D_00504128][D_00504130] < D_004175E0[D_00504128][D_00504130]) {
            cam_anim_play(D_00417560[D_00504128][D_00504130], 0x3E8, 0);
        } else {
            cam_anim_play(D_00417560[D_00504128][D_00504130], -0x3E8, 0);
        }
    } else {
        if (D_00417590[D_00504128][D_00504130] < D_004175E0[D_00504128][D_00504130]) {
            cam_anim_play(D_00417560[D_00504128][D_00504130], 0x3E8, 0);
        } else {
            cam_anim_play(D_00417560[D_00504128][D_00504130], -0x3E8, 0);
        }
    }
    return 1;
}

/* Script opcode: for each present card record (16 at 0x198) clears its bit 4 at +6 and bit 14 of
 * the item record its byte +4 names. */
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_card_marks_clear);

/* Script opcode: clears the stage's five game flags, 0x320 + (stage - 1) * 5 onward. */
#ifdef NON_MATCHING
s32 script_op_stage_flags_clear(void) {
    s32 i = 0;
    u8 id = ((s8)g_battle_state.vars.stage - 1) * 5;
    do {
        flag_clear((u8)id + 0x320);
        id++;
        i++;
    } while (i < 5);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_stage_flags_clear);
#endif

/* Script opcode: clears bit 14 of all 50 item records (0x2D8), then sets it again on the item of
 * each present card record whose bit 4 is set (script_op_card_marks_clear clears both). */
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_item_marks_rebuild);

/* Script opcode: picks three cards of the eight in the u16 list of message group 9, entry 0xB
 * (one per bit 0-7, read with msg_get on the battle message table), preferring the cards the
 * player has the fewest parts of, and keeps them in g_actor_set.menu. One operand, the sub-op.
 * - 0 counts each card's present parts (g_battle_state.parts[card * 5 + 0..4]) and three times
 *   takes, among the cards not yet taken with the lowest count, the one at bit g_player_element,
 *   else the one at bit D_00416CB0[g_player_element], else one at random (rand_n). The three ids
 *   go to menu.values[0..5] as low and high byte pairs; then it does as 1.
 * - 1, 2 and 3 set menu.index to the first, second or third card id.
 * What the eight cards are (an element order, as bit g_player_element suggests) is not checked. */
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_pick_least_owned_cards);

/* Script opcode: for the three card ids in g_actor_set.menu.values (byte pairs) takes the first
 * free part record of the card (present, kind 1), as battle_part_take does. Jumps by op[0..1]
 * when all three got one; otherwise steps over it by adding 2 to g_script_data's code pointer. */
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_menu_parts_take);

/* Script opcode: sets flag 0x47D when fewer than two of the stage's five flags are set (0x341.. in
 * game mode 0 for stages 1 and 5, else 0x321..; flag 0x500 clears it), and moves vars.unk149 to
 * the stage's first set flag when its own is clear. */
s32 script_op_stage_flag_count(void) {
    flag_clear(0x47D);
    if (flag_get_number(0x445, 2) == 0) {
        if (g_battle_state.vars.stage == 1 || g_battle_state.vars.stage == 5) {
            s32 id = g_battle_state.vars.stage * 5 - 4;
            s32 i = 0;
            s32 count = 0;
            do {
                if (flag_test(id + 0x340) != 0) {
                    count++;
                }
                i++;
                id++;
            } while (i < 5);
            if (count < 2) {
                flag_set(0x47D);
            }
        }
    } else if (flag_test(0x500) != 0) {
        flag_clear(0x47D);
    } else {
        s32 id = g_battle_state.vars.stage * 5 - 4;
        s32 i = 0;
        s32 count = 0;
        do {
            if (flag_test(id + 0x320) != 0) {
                count++;
            }
            i++;
            id++;
        } while (i < 5);
        if (flag_test(g_battle_state.vars.unk149 + 0x321) == 0) {
            i = 0;
            count = 0;
            id = g_battle_state.vars.stage * 5 - 4;
            do {
                if (flag_test(id + 0x320) != 0) {
                    g_battle_state.vars.unk149 = id - 1;
                    break;
                }
                i++;
                id++;
            } while (i < 5);
        }
        if (count < 2) {
            flag_set(0x47D);
        }
    }
    return 1;
}

/* The battle limits table D_00424166 (6 bytes per stage, indexed by g_battle_state.vars.unk149). */
typedef struct StageValues {
    u16 unk0;
    u16 unk2;
    u8 unk4;
    u8 pad5;
} StageValues;
extern "C" {
extern StageValues D_00424166[];
extern StageValues D_00424168[];
extern StageValues D_0042416A[];
extern s8 D_004934E5;
extern s8 D_004934E6;
extern s8 D_004934E7;
extern s8 D_004934E8;
extern s8 D_004934E9;
extern s8 D_004934EA;
extern s8 D_004934EB;
extern s8 D_004934EC;
void *__ct__9ActorBaseFv(u8 *object);
IntList *__ct__7IntListFv(void *list);
IntList *__dt__7IntListFv(void *list, s32 flags);
void actor_set_level(Actor *actor, s32 level);
void actor_set_card(Actor *actor, s32 id, s32 mode);
}
/* Script opcode: loads player 0's values 0x0C, 0x02 and 0x0E from the D_00424166 tables at
 * vars.unk149 (0x0C capped at 1000), then raises 0x0C to the larger of the two sides' lowest
 * actor 0x158 over their saved items, computed on a stack actor. */
s32 script_op_stage_values_load(void) {
    UnkTempActor tmp;
    s32 i;
    s32 side;
    s32 min;
    Actor *actor;

    __ct__9ActorBaseFv((u8 *)&tmp);
    __ct__7IntListFv(tmp.list);
    D_004934E5 = 0;
    D_004934E6 = 0;
    D_004934E7 = 0;
    D_004934E8 = 0;
    D_004934E9 = 0;
    D_004934EA = 0;
    D_004934EB = 0;
    D_004934EC = 0;
    tmp.info = &tmp.infoData;
    g_battle_state.players[0].valueLimit = D_00424166[g_battle_state.vars.unk149].unk0;
    g_battle_state.players[0].pointsBound = D_00424168[g_battle_state.vars.unk149].unk0;
    g_battle_state.players[0].cardLimit = D_0042416A[g_battle_state.vars.unk149].unk0;
    actor = (Actor *)&tmp;
    if (g_battle_state.players[0].valueLimit > 1000) {
        g_battle_state.players[0].valueLimit = 1000;
    }
    g_battle_state_copies.picks[0] = 0xFFFF;
    g_battle_state_copies.picks[1] = 0xFFFF;
    g_battle_state_copies.lowestValue = 0;
    for (side = 0; side < 2; side++) {
        min = 999;
        for (i = 0; i < 50; i++) {
            if (g_battle_state_copies.cur[side]->items[i].present && !g_battle_state_copies.cur[side]->items[i].outOfUse) {
                actor->info->owner = side;
                actor_set_level(actor, g_battle_state_copies.cur[side]->items[i].level);
                actor->info->exp = g_battle_state_copies.cur[side]->items[i].unk2_4;
                actor->info->bits10.bit3 = 0;
                actor_set_card(actor, g_battle_state_copies.cur[side]->items[i].id, 1);
                if (actor->value < min) {
                    min = actor->value;
                }
            }
        }
        if (g_battle_state_copies.lowestValue < min) {
            g_battle_state_copies.lowestValue = min;
        }
    }
    if (g_battle_state_copies.lowestValue > g_battle_state.players[0].valueLimit) {
        g_battle_state.players[0].valueLimit = g_battle_state_copies.lowestValue;
    }
    __dt__7IntListFv(tmp.list, -1);
    return 1;
}

/* A menu that both controllers drive at once to set three values of player 0's record, copied
 * to player 1's when both are ready. Operands: four 16-bit script offsets. Returns 1.
 * Each pad (pressed bits D_00486652 for pad 1, D_004867AA for pad 2) has a cursor over rows 0-3
 *   (D_004934E5, D_004934E6; bits 0x10/0x40 move it with sound 0) and a state (D_004934E7,
 *   D_004934E8: 0 browsing, 1 editing, 2 ready).
 * Bit 0x4000 on rows 0-2 starts editing (sound 1); on row 3 it makes that pad's player
 *   g_battle_player and goes to offset 2. Bit 0x2000 goes to offset 1 (sound 2), or leaves the
 *   editing and ready states. Bit 8 sets g_battle_player and asks battle_items_any_within_value_limit: 0 plays sound 3
 *   and goes to offset 3, else the pad is ready.
 * Editing: bits 0x80/0x20 lower or raise the row's value by 1, by 10 from the tenth step in a
 *   row and by 100 from the twentieth (counters D_004934E9-D_004934EC; row 2 always by 1): row 0 the halfword at 0x0C (D_00493364 to 1000), row 1 the
 *   one at 0x02 (100 to 999), row 2 the byte at 0x0E (1 to D_0042416A[vars.unk149 * 6]).
 * Both ready: the three values go to player 1's record and the script goes to offset 0;
 *   otherwise it goes on after the operands (sound 0 when a value changed). */
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_two_player_setup_menu);

/* Script opcode: allocates two 0x2868-byte copies of g_battle_state per side in g_battle_state_copies, fills
 * the first with the current state and clears the side's pick (0xFFFF). */
#ifdef NON_MATCHING
s32 script_op_state_copies_alloc(void) {
    s32 i;
    for (i = 0; i < 2; i++) {
        BattleState **slot = &g_battle_state_copies.cur[i];
        slot[0] = (BattleState *)operator_new(0x2868);
        slot[2] = (BattleState *)operator_new(0x2868);
        memcpy(slot[0], &g_battle_state, 0x2868);
        g_battle_state_copies.picks[i] = 0xFFFF;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_state_copies_alloc);
#endif

/* Script opcode: frees both copies of each side in g_battle_state_copies; only the first pointer is cleared. */
s32 script_op_state_copies_free(void) {
    s32 i;
    for (i = 0; i < 2; i++) {
        BattleState **slot = &g_battle_state_copies.cur[i];
        if (slot[0] != 0) {
            Mem_free(slot[0]);
        }
        if (slot[2] != 0) {
            Mem_free(slot[2]);
        }
        slot[0] = 0;
    }
    return 1;
}

/* Script opcode: builds the part list: allocates g_part_counts, g_part_list and g_part_marks, lists
 * the present part records of the side's copy without bit 12, sorts them (sort_run) on a stack
 * actor's values and resets the menu position and count. Jumps by op[0..1] when there are none. */
extern "C" {
void sort_alloc(u16 count);
void sort_add(u16 key, u16 a, u16 b, u8 c);
void sort_run(s32 a, s32 b, s32 c);
void sort_read_u16(u16 *out);
void sort_free(void);
extern u8 g_battle_player;
}

#ifdef NON_MATCHING
s32 script_op_part_list_build(void) {
    UnkTempActor tmp;
    s32 side;
    s32 count;
    s32 i;
    u8 *op;
    s32 id;
    Actor *actor;

    side = g_battle_player;
    count = 0;

    __ct__9ActorBaseFv((u8 *)&tmp);
    __ct__7IntListFv(tmp.list);
    op = &g_script_data.code[g_script_data.pos];
    tmp.info = &tmp.infoData;
    actor = (Actor *)&tmp;
    g_part_counts = (PartCounts *)operator_new(0x22);
    memset(g_part_counts, 0, 0x22);
    g_part_list = (u16 *)operator_new(0xAF0);
    memset(g_part_list, 0, 0xAF0);
    g_part_marks = (PartMark *)operator_new(0x20D0);
    memset(g_part_marks, 0, 0x20D0);
    for (i = 0; i < 0x578; i++) {
        if (g_battle_state_copies.cur[side]->parts[i].present && !g_battle_state_copies.cur[side]->parts[i].flag12) {
            g_part_list[count] = i;
            count++;
        }
    }
    if (count == 0) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        __dt__7IntListFv(tmp.list, -1);
        return 1;
    }
    sort_alloc(count);
    for (i = 0; i < count; i++) {
        id = g_part_list[i];
        actor->info->bits10.bit3 = 0;
        actor->info->owner = side;
        actor_set_level(actor, g_battle_state_copies.cur[side]->parts[id].unk0_8);
        actor->info->exp = g_battle_state_copies.cur[side]->parts[id].unk0_1;
        actor_set_card(actor, (u16)(id / 5), 1);
        sort_add(id, actor->element, actor->info->id, actor->info->level);
    }
    sort_run(0, 0, 1);
    sort_read_u16(g_part_list);
    sort_free();
    g_actor_set.menu.index = 0;
    g_actor_set.menu.unk10 = 0;
    g_actor_set.menu.unk04 = 0;
    g_actor_set.menu.amount = 0;
    g_actor_set.menu.count = count;
    g_script_data.pos += 2;
    __dt__7IntListFv(tmp.list, -1);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_part_list_build);
#endif

/* Script opcode: frees g_shop_card_list and the part lists and clears their pointers. */
s32 script_op_part_lists_free(void) {
    if (g_shop_card_list != 0) {
        Mem_free(g_shop_card_list);
    }
    g_shop_card_list = 0;
    if (g_part_counts != 0) {
        Mem_free(g_part_counts);
    }
    g_part_counts = 0;
    if (g_part_list != 0) {
        Mem_free(g_part_list);
    }
    g_part_list = 0;
    if (g_part_marks != 0) {
        Mem_free(g_part_marks);
    }
    g_part_marks = 0;
    return 1;
}

#ifdef NON_MATCHING
/* Script opcode: takes the menu's chosen id (g_part_list at the menu index) and looks at its row
 * of five two-byte slots at 0xF08 of the other side's state; while any slot's bit 0 is clear,
 * stores the id as this side's and goes on, else jumps by the operand. */
extern "C" s32 script_op_side_pick_part(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 side = g_battle_state.vars.side;
    s32 count = 0;
    s32 i = 0;
    s32 id = g_part_list[g_actor_set.menu.index];
    s32 off = id / 5 * 10;

    for (; i < 5; i++, off += 2) {
        if (((u8 *)g_battle_state_copies.cur[1 - side])[0xF08 + off] & 1) {
            count++;
        }
    }
    if (count < 5) {
        g_battle_state_copies.picks[side] = id;
        g_script_data.pos += 2;
        return 1;
    }
    g_script_data.pos += (s16)((op[1] << 8) | op[0]);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_side_pick_part);
#endif

/* Script opcode: restores parts of g_battle_state from the side's copy at g_battle_state_copies, the operand
 * picking which (3 the card records; 1 the items; 0 the items, part records and the side's 0x54
 * bytes at 0x8A0). The reverse of script_op_state_save. */
#ifdef NON_MATCHING
s32 script_op_state_restore(void) {
    s32 side = g_battle_state.vars.side;
    switch (g_script_data.code[g_script_data.pos]) {
    case 3:
        memcpy((u8 *)&g_battle_state + side * 0xA0 + 0x198, g_battle_state_copies.cur[side]->cards, 0x140);
        break;
    case 1:
        memcpy(g_battle_state.items, g_battle_state_copies.cur[side]->items, 0xC8);
        break;
    case 0:
    default: {
        BattleState **saved = &g_battle_state_copies.cur[side];
        memcpy(g_battle_state.items, (*saved)->items, 0xC8);
        memcpy(g_battle_state.parts, (*saved)->parts, 0xAF0);
        memcpy((u8 *)&g_battle_state + side * 0x54 + 0x8A0, (*saved)->unk8A0, 0x54);
        break;
    }
    }
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_state_restore);
#endif

#ifdef NON_MATCHING
/* Script opcode: saves parts of the battle state into this side's copy (g_battle_state_copies.cur[side]):
 * op 0 the items, the part records and the side's 0x54 bytes at 0x8A0; op 1 the items; op 2 the
 * cards, items, part records, 0x8A0 block and header, then marks each present part with bit 12 set
 * by bit 13 (clearing it otherwise); op 3 the whole state into the second copy. */
s32 script_op_state_save(void) {
    s32 side = g_battle_state.vars.side;
    s32 i;

    switch (g_script_data.code[g_script_data.pos]) {
    case 3:
        memcpy(g_battle_state_copies.saved[side], &g_battle_state, 0x2868);
        break;
    case 2: {
        BattleState **cur = &g_battle_state_copies.cur[side];
        memcpy((*cur)->cards, g_battle_state.cards, 0x140);
        memcpy((*cur)->items, g_battle_state.items, 0xC8);
        memcpy((*cur)->parts, g_battle_state.parts, 0xAF0);
        memcpy((*cur)->unk8A0, g_battle_state.unk8A0, 0x54);
        memcpy(*cur, &g_battle_state, 0x198);
        for (i = 0; i < 0x578; i++) {
            if ((*cur)->parts[i].present && (*cur)->parts[i].flag12) {
                (*cur)->parts[i].flag13 = 1;
            } else {
                (*cur)->parts[i].flag13 = 0;
            }
        }
        break;
    }
    case 1:
        memcpy(g_battle_state_copies.cur[side]->items, g_battle_state.items, 0xC8);
        break;
    case 0:
    default: {
        BattleState **cur = &g_battle_state_copies.cur[side];
        memcpy((*cur)->items, g_battle_state.items, 0xC8);
        memcpy((*cur)->parts, g_battle_state.parts, 0xAF0);
        memcpy((*cur)->unk8A0, (u8 *)&g_battle_state + side * 0x54 + 0x8A0, 0x54);
        break;
    }
    }
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_state_save);
#endif

/* Script opcode: jumps by op[1..2] when vars.unk149 + 1 equals op[0], else steps over the three
 * bytes. */
s32 script_op_jump_if_stage_entry(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    if (g_battle_state.vars.unk149 + 1 == op[0]) {
        g_script_data.pos += 1;
        g_script_data.pos += (s16)((op[2] << 8) | op[1]);
        return 1;
    }
    g_script_data.pos += 3;
    return 1;
}

/* Script opcode: sets each game flag 0x321-0x339 that is set in either side's copy (the copies'
 * flag bits at +4); flag 0x500 in either copy sets them all. */
s32 script_op_flags_merge_saved(void) {
    s32 i;
    for (i = 0x321; i < 0x33A; i++) {
        if (bitset_test(g_battle_state_copies.cur[0]->vars.flags, i) != 0 || bitset_test(g_battle_state_copies.cur[1]->vars.flags, i) != 0) {
            flag_set(i);
        }
    }
    if (bitset_test(g_battle_state_copies.cur[0]->vars.flags, 0x500) != 0 || bitset_test(g_battle_state_copies.cur[1]->vars.flags, 0x500) != 0) {
        for (i = 0x321; i < 0x33A; i++) {
            flag_set(i);
        }
    }
    return 1;
}

/* Script opcode: clears the playing side's pick in g_battle_state_copies (0xFFFF). */
s32 script_op_side_pick_clear(void) {
    g_battle_state_copies.picks[g_battle_state.vars.side] = 0xFFFF;
    return 1;
}

/* Empty script opcode; returns 1. */
s32 script_op_nop_4174A0_44(void) {
    return 1;
}

/* Empty script opcode; returns 1. */
s32 script_op_nop_4174A0_45(void) {
    return 1;
}

/* Empty script opcode; returns 1. */
s32 script_op_nop_4174A0_46(void) {
    return 1;
}

/* Empty script opcode; returns 1. */
s32 script_op_nop_4174A0_47(void) {
    return 1;
}

/* Script opcode: runs entry g_script_subop of the sub-opcode table jtbl_004594B0 (entries 0-31 are
 * in this file, the rest in game_385700) and returns its result. */
s32 func_00381930(void) {
    return jtbl_004594B0[g_script_data.args[0]]();
}

/* Script opcode: copies the card records, item records and part records aside to g_card_records_backup,
 * g_item_records_backup and g_part_records_backup; outside game mode 2 it also sets both players' 0x0E to the operand. */
s32 script_op_battle_cards_backup(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    if (flag_get_number(0x445, 2) != 2) {
        g_battle_state.players[0].cardLimit = *op;
        g_battle_state.players[1].cardLimit = *op;
    }
    memcpy(g_card_records_backup, g_battle_state.cards, 0x140);
    memcpy(g_item_records_backup, g_battle_state.items, 0xC8);
    memcpy(g_part_records_backup, g_battle_state.parts, 0xAF0);
    g_script_data.pos += 1;
    return 1;
}

/* Script opcode: stores the operand in vars.unk14E; zero also clears g_side_bonus. */
s32 script_op_bonus_tile_set(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    g_battle_state.vars.unk14E = *op;
    if (*op == 0) {
        g_side_bonus[0] = 0;
        g_side_bonus[1] = 0;
        g_side_bonus[2] = 0;
        g_side_bonus[3] = 0;
        g_side_bonus[4] = 0;
        g_side_bonus[5] = 0;
        g_side_bonus[6] = 0;
        g_side_bonus[7] = 0;
    }
    g_script_data.pos += 1;
    return 1;
}

/* Script opcode (two operand bytes): sets up the two duelist records (Duelist, g_battle_state +
 * 0x8A0 + 0x54 * side) from the g_player_char_data records op[0] and op[1]. Returns 1.
 * - Player 0 gets kind op[0] at 0x38, the record's byte 8 at 0x45, at 0x3C that byte raised toward
 *   100 by tenths given by the low nibble of 0x4C, and the record's halfword 0 at 0x4A.
 * - With game flag 0x445 at 2 (under which script_op_side_player_name shows the typed names)
 *   player 1 is set the same way from op[0]'s record. Otherwise it takes op[1]'s: 0x39 from the
 *   low nibble of byte 6, 0x3B and 0x3A from bit fields of bytes 6 and 7 (each taking a second
 *   field when the first equals player 0's value), halfwords 2, 4 and 0 at 0x48, 0x46 and 0x4A,
 *   byte 8 at 0x45 and 0x3C; and side 1's cards (cards[16..31]) are cleared to level 1 with no
 *   experience.
 * - Both players' 0x3D, 0x40 and the bits of 0x44 are cleared. */
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_duelists_setup);

/* Script opcode: starts both players' points and gain at unk1E plus a tenth of (400 - unk1E) per
 * step of the unk24_4 nibble, with the operand word (op[2..3]) as both bounds (in game mode
 * flag_get_number(0x445, 2) == 2, the first player's points bound instead); flag 0x477 sets all
 * eight to 999. The gain is then clamped to its bound (points too) and vars.unk14E set to 1. */
#ifdef NON_MATCHING
s32 script_op_players_points_init(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u16 bound = (op[3] << 8) | op[2];

    if (flag_get_number(0x445, 2) == 2) {
        bound = g_battle_state.players[0].pointsBound;
        g_battle_state.players[0].points = (u16)g_battle_state.players[0].unk1E
            + (400 - (u16)g_battle_state.players[0].unk1E) * g_battle_state.players[0].unk24_4 / 10;
        g_battle_state.players[0].pointsBound = bound;
        g_battle_state.players[0].gain = (u16)g_battle_state.players[0].unk1E
            + (400 - (u16)g_battle_state.players[0].unk1E) * g_battle_state.players[0].unk24_4 / 10;
        g_battle_state.players[0].gainBound = bound;
        g_battle_state.players[1].points = (u16)g_battle_state.players[1].unk1E
            + (400 - (u16)g_battle_state.players[1].unk1E) * g_battle_state.players[1].unk24_4 / 10;
        g_battle_state.players[1].pointsBound = bound;
        g_battle_state.players[1].gain = (u16)g_battle_state.players[1].unk1E
            + (400 - (u16)g_battle_state.players[1].unk1E) * g_battle_state.players[1].unk24_4 / 10;
        g_battle_state.players[1].gainBound = bound;
    } else {
        g_battle_state.players[0].points = (u16)g_battle_state.players[0].unk1E
            + (400 - (u16)g_battle_state.players[0].unk1E) * g_battle_state.players[0].unk24_4 / 10;
        g_battle_state.players[0].pointsBound = bound;
        g_battle_state.players[0].gain = (u16)g_battle_state.players[0].unk1E
            + (400 - (u16)g_battle_state.players[0].unk1E) * g_battle_state.players[0].unk24_4 / 10;
        g_battle_state.players[0].gainBound = bound;
        g_battle_state.players[1].points = (u16)g_battle_state.players[1].unk1E
            + (400 - (u16)g_battle_state.players[1].unk1E) * g_battle_state.players[1].unk24_4 / 10;
        g_battle_state.players[1].pointsBound = bound;
        g_battle_state.players[1].gain = (u16)g_battle_state.players[1].unk1E
            + (400 - (u16)g_battle_state.players[1].unk1E) * g_battle_state.players[1].unk24_4 / 10;
        g_battle_state.players[1].gainBound = bound;
    }
    if (flag_test(0x477) != 0) {
        g_battle_state.players[0].points = 999;
        g_battle_state.players[0].pointsBound = 999;
        g_battle_state.players[0].gain = 999;
        g_battle_state.players[0].gainBound = 999;
        g_battle_state.players[1].points = 999;
        g_battle_state.players[1].pointsBound = 999;
        g_battle_state.players[1].gain = 999;
        g_battle_state.players[1].gainBound = 999;
    }
    if (g_battle_state.players[0].gainBound < g_battle_state.players[0].gain) {
        g_battle_state.players[0].points = g_battle_state.players[0].gainBound;
        g_battle_state.players[0].gain = g_battle_state.players[0].gainBound;
    }
    if (g_battle_state.players[1].gainBound < g_battle_state.players[1].gain) {
        g_battle_state.players[1].points = g_battle_state.players[1].gainBound;
        g_battle_state.players[1].gain = g_battle_state.players[1].gainBound;
    }
    g_battle_state.vars.unk14E = 1;
    g_script_data.pos += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_players_points_init);
#endif

/* Empty script opcode; returns 1. */
s32 script_op_nop_4594B0_4(void) {
    return 1;
}

extern "C" {
}

/* Script opcode: sets three halfwords of both player records from op[0..3] (the first 0). In game
 * mode 2 it zeroes the first two instead and sets the third to 0x7FFF when above 999; flag 0x472
 * then sets player 0's third to 999. */
s32 script_op_player_values_set(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    if (flag_get_number(0x445, 2) == 2) {
        g_battle_state.players[0].unk08 = 0;
        g_battle_state.players[0].unk0A = 0;
        g_battle_state.players[1].unk08 = 0;
        g_battle_state.players[1].unk0A = 0;
        if (g_battle_state.players[0].valueLimit > 999) {
            g_battle_state.players[0].valueLimit = 0x7FFF;
        }
        if (g_battle_state.players[1].valueLimit > 999) {
            g_battle_state.players[1].valueLimit = 0x7FFF;
        }
    } else {
        g_battle_state.players[0].unk08 = 0;
        g_battle_state.players[0].unk0A = (op[1] << 8) | op[0];
        g_battle_state.players[0].valueLimit = (op[3] << 8) | op[2];
        g_battle_state.players[1].unk08 = 0;
        g_battle_state.players[1].unk0A = (op[1] << 8) | op[0];
        g_battle_state.players[1].valueLimit = (op[3] << 8) | op[2];
    }
    if (flag_test(0x472) != 0) {
        g_battle_state.players[0].valueLimit = 999;
    }
    g_script_data.pos += 4;
    return 1;
}

extern "C" {
extern Pad *D_00486820;
extern u8 g_current_actor;
extern u16 D_00504138;
void anim_stop_in_range(void *start, void *end);
void anim_start(u32 value, s32 offset, u32 base, u32 target, s32 type, s32 count, s32 mode, f32 time);
s32 anim_update_in_range(void *start, void *end, s32 base, f32 time);
s32 snd_channel_play_scaled(u32 sound, u8 a, u8 b, f32 volume);
void battle_obj_show(BattleObj *obj, s32 on);
void battle_obj_move_to(BattleObj *obj, s32 x, s32 y, s32 time, s32 mode);
void script_op_points_panel(MsgBuf *text, MsgBuf *text2, s32 unused);
}

static inline void UnkPanel_close(BattleObj *obj) {
    battle_obj_clear_texts(obj);
    script_op_points_panel(g_battle_mgr->texts[1], g_battle_mgr->texts2[1], 0);
    battle_obj_load_msg(obj);
    obj->flags |= 2;
}
/* Script command: adds the current actor's 0x15A to its owner's points, up to their bound, counted
 * up on screen with the icon and sound 5 and finished at once by pad 0x6800. Returns 0x80 while
 * running, 0x81 when done. */
s32 script_op_points_add_actor_gain(void) {
    Actor *actor = &g_board_actors[g_current_actor];
    u8 owner = actor->info->owner;
    BattleObj *panel = g_battle_mgr->objs[1];
    BattleObj *icon = g_battle_mgr->objs[14];
    s32 diff;

    switch (g_script_data.step) {
    case 0:
        if (g_battle_state.players[owner].gain + (u16)actor->unk15A < g_battle_state.players[owner].gainBound) {
            D_00504138 = g_battle_state.players[owner].gain + (u16)actor->unk15A;
        } else {
            D_00504138 = g_battle_state.players[owner].gainBound;
        }
        if (icon != NULL) {
            if (owner) {
                battle_obj_move_to(icon, 0x242, 0x48, 0, 0);
            } else {
                battle_obj_move_to(icon, 0x14A, 0x48, 0, 0);
            }
            battle_obj_show(icon, 1);
        }
        snd_channel_play_scaled(5, 0x40, 0, 120.0f);
        {
            u32 points = (u32)&g_battle_state.players[owner].gain;
            f32 time = 40.0f;
            anim_start(points, 0, points, (u32)&D_00504138, 4, 5, 0, time);
        }
        g_script_data.step++;
        break;
    default:
        if (D_00486820->pressed & 0x6800) {
            anim_stop_in_range(&g_battle_state.players[owner].gain, &g_battle_state.players[owner].gainBound);
            diff = D_00504138 - g_battle_state.players[owner].gain;
            if (diff > 20) {
                anim_start((u32)&g_battle_state.players[owner].gain, 0, (u32)&g_battle_state.players[owner].gain, (u32)&D_00504138, 4, 5, 0, 10.0f);
            } else if (diff > 4) {
                f32 time = 2.0f;
                anim_start((u32)&g_battle_state.players[owner].gain, 0, (u32)&g_battle_state.players[owner].gain, (u32)&D_00504138, 4, 5, 0, time);
            } else {
                g_battle_state.players[owner].gain = D_00504138;
                if (panel != NULL) {
                    UnkPanel_close(panel);
                }
                return 0x81;
            }
        }
        if (anim_update_in_range(&g_battle_state.players[owner].gain, &g_battle_state.players[owner].gainBound, 0, 0.0f) != 0) {
            if (panel != NULL) {
                UnkPanel_close(panel);
            }
            break;
        }
        g_battle_state.players[owner].gain = D_00504138;
        if (panel != NULL) {
            UnkPanel_close(panel);
        }
        return 0x81;
    }
    return 0x80;
}

extern "C" void xform_scale_to(void *pose, f32 *scale, s32 time, s32 flags);

/* Script opcode: brings in the actor of code 0x1F (op[0] set) or 0x1E: it shrinks to 0.1 at once and
 * grows over the time op[1..2] to 2.5 with its stage entry (info bit 3 or card 0x115), 0.3 (op[0]
 * clear and actor code 0xFB holds card 0x48) or 1.0, and jumps to z +95 (op[0] set) or -95 to slide
 * back to its place over the same time, 2.5 lower for info bit 3 or cards from 0x120. */
s32 script_op_actor_grow_slide_in(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    Actor *actor;
    u16 time = (op[2] << 8) | op[1];
    f32 x, z, y;
    f32 small[4];
    f32 entryBig[4];
    f32 big[4];
    f32 mid[4];
    f32 unit[4];
    f32 away[4];
    f32 toward[4];
    f32 pos[4];

    if (op[0]) {
        actor = &g_board_actors[actor_resolve_code(0x1F, 0)];
    } else {
        actor = &g_board_actors[actor_resolve_code(0x1E, 0)];
    }
    small[0] = 0.1f;
    small[1] = 0.1f;
    small[2] = 0.1f;
    small[3] = 1.0f;
    xform_scale_to(actor, small, 0, 0);
    if (actor->info->bits10.bit3 || actor->info->id == 0x115) {
        StageEntry *entry = g_stage->entries[actor->entry];
        entryBig[0] = 2.5f;
        entryBig[1] = 2.5f;
        entryBig[2] = 2.5f;
        entryBig[3] = 1.0f;
        xform_scale_to(entry, entryBig, time, 4);
        big[0] = 2.5f;
        big[1] = 2.5f;
        big[2] = 2.5f;
        big[3] = 1.0f;
        xform_scale_to(actor, big, time, 4);
    } else {
        Actor *other = &g_board_actors[actor_resolve_code(0xFB, 0)];
        if (!op[0] && other->info->id == 0x48) {
            mid[0] = 0.3f;
            mid[1] = 0.3f;
            mid[2] = 0.3f;
            mid[3] = 1.0f;
            xform_scale_to(actor, mid, time, 4);
        } else {
            unit[0] = 1.0f;
            unit[1] = 1.0f;
            unit[2] = 1.0f;
            unit[3] = 1.0f;
            xform_scale_to(actor, unit, time, 4);
        }
    }
    x = actor->cur.pos.x;
    z = actor->cur.pos.z;
    y = actor->cur.pos.y;
    if (actor->info->bits10.bit3 || actor->info->id >= 0x120) {
        y -= 2.5f;
    }
    if (op[0]) {
        away[0] = 0.0f;
        away[1] = 0.0f;
        away[2] = 95.0f;
        away[3] = 1.0f;
        xform_move_to(actor, away, 0, 0);
    } else {
        toward[0] = 0.0f;
        toward[1] = 0.0f;
        toward[2] = -95.0f;
        toward[3] = 1.0f;
        xform_move_to(actor, toward, 0, 0);
    }
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    pos[3] = 1.0f;
    xform_move_to(actor, pos, time, 4);
    g_script_data.pos += 3;
    return 1;
}

/* Script opcode without operands, returns 1; only while bit 16 of g_board's first word is set it
 * places actors 31 and 30 for the attacker's (code 0xFC) and target's (0xFB) cards, facing
 * each other.
 * - Skips a side whose actor is card 0x115 or has info bit 3 of byte 0x10.
 * - Scale: halfword 0 of the card's g_card_model_fit record in percent (for the target side and card
 *   0x48 three tenths of it, and actor 30 is also scaled by 0.3 through xform_scale_to when the
 *   target's 0x12C is 0x48), built into D_004FE880 (actor 31) or D_004FE8C0 (actor 30) by
 *   func_001DA270, then given to the actor's entry objects (actor_build_remap,
 *   entry_set_object_matrix) as script_op_scale_matrix_set does.
 * - Position (xform_move_to): the record's x, y, 95 - z in tenths for actor 31, and -x, y, z - 95 for
 *   actor 30 (y times 0.3 for card 0x48). */
#ifdef NON_MATCHING
extern const UnkTime37 D_00417628;

s32 script_op_attack_pair_place(void) {
    UnkTime37 time = D_00417628;
    Actor *card;
    Actor *actor;
    s32 i;
    s32 id;
    f32 size;
    CardModelFit *fit;
    igVec3f scale;
    igMatrix44f *matrix;
    StageEntry *entry;

    if (!(g_board->flags & 0x10000)) {
        return 1;
    }
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            card = &g_board_actors[actor_resolve_code(0xFC, 0)];
        } else {
            card = &g_board_actors[actor_resolve_code(0xFB, 0)];
        }
        if (i == 0) {
            actor = &g_board_actors[actor_resolve_code(0x1F, 0)];
        } else {
            actor = &g_board_actors[actor_resolve_code(0x1E, 0)];
        }
        id = card->info->id;
        if (card->info->bits10.bit3 || id == 0x115) {
            continue;
        }
        fit = &g_card_model_fit[id];
        if (i != 0 && id == 0x48) {
            size = 0.3f * (u32)fit->unk0 / 100.0f;
            scale.x = size;
            scale.y = size;
            scale.z = size;
            if (card->index == 0x48) {
                f32 shrink[4];
                shrink[0] = 0.3f;
                shrink[1] = 0.3f;
                shrink[2] = shrink[0];
                shrink[3] = 1.0f;
                xform_scale_to(actor, shrink, 0, 0);
            }
        } else {
            size = (u32)fit->unk0 / 100.0f;
            scale.x = size;
            scale.y = size;
            scale.z = size;
        }
        if (i == 0) {
            f32 pos[4];
            pos[0] = fit->x / 10.0f;
            pos[1] = fit->y / 10.0f;
            pos[2] = 95.0f - fit->z / 10.0f;
            pos[3] = 1.0f;
            xform_move_to(actor, pos, 0, 0);
            func_001DA270(&D_004FE880, &scale);
            matrix = &D_004FE880;
        } else {
            if (card->info->id == 0x48) {
                f32 pos[4];
                pos[0] = -(f32)fit->x / 10.0f;
                pos[1] = 0.3f * fit->y / 10.0f;
                pos[2] = -95.0f + fit->z / 10.0f;
                pos[3] = 1.0f;
                xform_move_to(actor, pos, 0, 0);
            } else {
                f32 pos[4];
                pos[0] = -(f32)fit->x / 10.0f;
                pos[1] = fit->y / 10.0f;
                pos[2] = -95.0f + fit->z / 10.0f;
                pos[3] = 1.0f;
                xform_move_to(actor, pos, 0, 0);
            }
            func_001DA270(&D_004FE8C0, &scale);
            matrix = &D_004FE8C0;
        }
        entry = g_stage->entries[actor->entry];
        if (entry->model && actor_build_remap(entry, &time, 1) > 0) {
            igMatrix44f copy(*matrix);
            entry_set_object_matrix(entry, NULL, &copy);
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_attack_pair_place);
#endif

extern "C" {
extern u16 D_00504140;
extern Actor D_00502FF0;
}
/* Script opcode: counts the used slots of D_00502FF0's ids3 (0xFF is free); with fewer than
 * five, goes to the signed offset op[0..1] plus 2, else to op[2..3] plus 4. */
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_jump_on_slot_count);

/* Script command: adds player (arg & 1)'s gain to its points, up to their bound. With arg 2 or
 * more at once; otherwise counted up on screen with the icon and a sound, skipped by a button. */
s32 script_op_points_add_gain(void) {
    s32 arg = g_script_data.code[g_script_data.pos];
    u8 side = arg & 1;
    BattleObj *panel = g_battle_mgr->objs[1];
    BattleObj *icon = g_battle_mgr->objs[14];
    s32 diff;

    switch (g_script_data.step) {
    case 0: {

        if (g_battle_state.players[side].points >= g_battle_state.players[side].pointsBound) {
            g_script_data.pos++;
            return 0x81;
        }
        if (arg >= 2) {
            s32 sum = g_battle_state.players[side].points + (s16)g_battle_state.players[side].gain;

            D_00504140 = sum;
            if (g_battle_state.players[side].pointsBound < D_00504140) {
                D_00504140 = g_battle_state.players[side].pointsBound;
            }
            g_battle_state.players[side].points = D_00504140;
            g_script_data.pos++;
            return 0x81;
        }
        if (icon != NULL) {
            if (side) {
                battle_obj_move_to(icon, 0x1FA, 0x48, 0, 0);
            } else {
                battle_obj_move_to(icon, 0x102, 0x48, 0, 0);
            }
            battle_obj_show(icon, 1);
        }
        snd_channel_play_scaled(5, 0x40, 0, 120.0f);
        s16 sum = g_battle_state.players[side].points + (s16)g_battle_state.players[side].gain;

        D_00504140 = sum;
        if (D_00504140 > g_battle_state.players[side].pointsBound) {
            D_00504140 = g_battle_state.players[side].pointsBound;
        }
        {
            u32 points = (u32)&g_battle_state.players[side].points;
            anim_start(points, 0, points, (u32)&D_00504140, 4, 5, 0, 40.0f);
        }
        g_script_data.step++;
        break;
    }
    case 1:
        if (D_00486820->pressed & 0x6800) {
            anim_stop_in_range(&g_battle_state.players[side].points, &g_battle_state.players[side].pointsBound);
            diff = D_00504140 - g_battle_state.players[side].points;
            if (diff > 20) {
                anim_start((u32)&g_battle_state.players[side].points, 0, (u32)&g_battle_state.players[side].points, (u32)&D_00504140, 4, 5, 0, 10.0f);
            } else if (diff > 4) {
                f32 time = 2.0f;
                anim_start((u32)&g_battle_state.players[side].points, 0, (u32)&g_battle_state.players[side].points, (u32)&D_00504140, 4, 5, 0, time);
            } else {
                g_battle_state.players[side].points = D_00504140;
                if (panel != NULL) {
                    UnkPanel_close(panel);
                }
                g_script_data.pos++;
                return 0x81;
            }
        }
        if (anim_update_in_range(&g_battle_state.players[side].points, &g_battle_state.players[side].pointsBound, 0, 0.0f) != 0) {
            if (panel != NULL) {
                UnkPanel_close(panel);
            }
            break;
        }
        g_battle_state.players[side].points = D_00504140;
        if (panel != NULL) {
            UnkPanel_close(panel);
        }
        g_script_data.pos++;
        return 0x81;
    default:
        g_script_data.step++;
        break;
    }
    return 0x80;
}

/* The player whose turn it is under its split name (g_battle_state.vars.side). */
extern "C" {
extern u8 g_battle_player;
}

extern "C" {
extern u16 D_00504148;
extern s16 D_005051AC;
}

/* The card record of id `id`: all 159 reads of D_0041AB90 in the game add the field offset at
 * the load, never to the symbol (needs a ruling). */
static inline CardForm *Card_row(u16 id) {
    return &D_0041AB90[id];
}

/* Script opcode: tests whether the current actor is live, belongs to the player whose turn it is,
 * has info bit 0 of 0x11 clear and costs more than that player's points; op[0] 0 jumps by
 * op[1..2] when it does, op[0] 1 when it does not. */
s32 script_op_jump_on_cost(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    Actor *actor = &g_board_actors[g_current_actor];
    ActorInfo *info = actor->info;
    s32 owner = info->owner;

    if ((actor->flags & 1) && (u8)owner == g_battle_player && !info->bits11.bit0 &&
        g_battle_state.players[(u8)owner].points < (u16)actor->cost) {
        if (op[0] == 0) {
            g_script_data.pos += 1;
            g_script_data.pos += (s16)((op[2] << 8) | op[1]);
            return 1;
        }
        g_script_data.pos += 3;
        return 1;
    }
    if (op[0] == 0) {
        g_script_data.pos += 3;
        return 1;
    }
    g_script_data.pos += (s16)((op[2] << 8) | op[1]);
    g_script_data.pos += 1;
    return 1;
}

#ifdef NON_MATCHING
/* Script command: takes a cost from the current actor's owner's points (arg 3: D_005051AC,
 * arg 2: the card record's cost, which also uses up one of the card's charges; otherwise the
 * actor's 0x140), counted down on screen and skipped by a button. Arg 0 only for a card with
 * bit 1 of its 0x11 flags; game flag 0x402 or any other arg skips it. */
s32 script_op_points_pay_cost(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    BattleObj *panel;
    Actor *actor = &g_board_actors[g_current_actor];
    u8 owner;
    s32 diff;

    panel = g_battle_mgr->objs[1];
    owner = actor->info->owner;
    if (flag_test(0x402) != 0) {
        g_script_data.pos++;
        return 1;
    }
    if ((op[0] != 0 || actor->info->bits11.bit1 != 1) && op[0] - 1U >= 3) {
        g_script_data.pos++;
        return 1;
    }
    switch (g_script_data.step) {
    case 0:
        if (op[0] == 3) {
            s16 left = g_battle_state.players[owner].points - D_005051AC;

            D_00504148 = left;
        } else if (op[0] == 2) {
            s16 cost = Card_row(Actor_cardRecordId(actor))->cost;
            s16 left = g_battle_state.players[owner].points - cost;

            D_00504148 = left;
            actor->info->unk15--;
        } else {
            s16 left = g_battle_state.players[owner].points - actor->cost;

            D_00504148 = left;
        }
        anim_start((u32)&g_battle_state.players[owner].points, 0, (u32)&g_battle_state.players[owner].points, (u32)&D_00504148, 4, 5, 0, 20.0f);
        g_script_data.step++;
        break;
    default:
        if (D_00486820->pressed & 0x6800) {
            anim_stop_in_range(&g_battle_state.players[owner].points, &g_battle_state.players[owner].pointsBound);
            diff = g_battle_state.players[owner].points - D_00504148;
            if (diff > 20) {
                anim_start((u32)&g_battle_state.players[owner].points, 0, (u32)&g_battle_state.players[owner].points, (u32)&D_00504148, 4, 5, 0, 4.0f);
            } else if (diff > 4) {
                anim_start((u32)&g_battle_state.players[owner].points, 0, (u32)&g_battle_state.players[owner].points, (u32)&D_00504148, 4, 5, 0, 2.0f);
            } else {
                g_battle_state.players[owner].points = D_00504148;
                if (panel != NULL) {
                    UnkPanel_close(panel);
                }
                g_script_data.pos++;
                return 0x81;
            }
        }
        if (anim_update_in_range(&g_battle_state.players[owner].points, &g_battle_state.players[owner].pointsBound, 0, 0.0f) != 0) {
            UnkPanel_close(panel);
            break;
        }
        g_battle_state.players[owner].points = D_00504148;
        UnkPanel_close(panel);
        g_script_data.pos++;
        return 0x81;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_points_pay_cost);
#endif

/* NonMatching: the game keeps `found` in v0 and re-masks it after the loop (an inlined bool
 * helper?); see docs/hard-functions.md */
#ifdef NON_MATCHING
/* Script opcode: skips the 2-byte operand when the side to play (0 or 1) has an actor on the
 * field (flag bit 0, info bit 0 of 0x11 clear) whose cost at 0x140 is within the player's
 * 0x00, else jumps by it. */
s32 script_op_jump_if_none_affordable(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 found = 0;
    u8 side = g_battle_state.vars.side;
    Actor *actor;
    s32 i;

    if (side < 2) {
        actor = g_board_actors;
        for (i = 0; i < 32; i++, actor++) {
            if ((actor->flags & 1) && actor->info->owner == side && !actor->info->bits11.bit0 &&
                g_battle_state.players[side].points >= (u16)actor->cost) {
                found = 1;
            }
        }
    }
    if (!found) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_jump_if_none_affordable);
#endif

/* Script opcode: requests file D_00504092 of table 0x16 (300 further under flag 0x481) and keeps
 * the handle in g_script_file_request. */
s32 script_op_script_file_load(void) {
    if (flag_test(0x481) != 0) {
        g_script_file_request = file_load_start(0, 0x16, (u16)(D_00504092 + 0x12C));
    } else {
        g_script_file_request = file_load_start(0, 0x16, D_00504092);
    }
    return 1;
}

extern "C" {
void *func_0014F490(u32 count, s32 size);
u8 *file_load_take(s32 handle);
s32 actor_clip_load_step(Actor *actor, s32 kind, s32 *key, u8 *data, s32 index, s32 withFlags);
extern Actor D_00502FF0;
extern u8 *D_00504150;
extern void *g_script_file_copy;
extern u16 D_00504090;
}
#ifdef NON_MATCHING
/* Script opcode: with op[0] clear, loads the file g_script_file_request (step 0-1), copies its first part into
 * g_script_file_copy and runs the rest through actor_clip_load_step for the actor D_00502FF0 until it returns -1
 * (step 2); with op[0] set, copies g_script_file_copy back to buf1 and calls the script there. */
s32 script_op_script_file_call(void) {
    Actor *actor = &D_00502FF0;

    if (g_script_data.code[g_script_data.pos] == 0) {
        switch (g_script_data.step) {
        case 0:
            if (file_load_done(g_script_file_request) == 0) {
                break;
            }
            g_script_data.step++;
        case 1: {
            s32 start;
            s32 end;
            void *dst;

            D_00504150 = file_load_take(g_script_file_request);
            start = ((s32 *)D_00504150)[0];
            end = ((s32 *)D_00504150)[1] + 4;
            if (g_script_file_copy == NULL) {
                g_script_file_copy = func_0014F490(0x1000, 1);
            }
            dst = g_script_file_copy;
            memcpy(dst, D_00504150 + start, end - start);
            g_script_data.step++;
            g_script_data.regs[1].w = 0;
        } break;
        case 2: {
            u8 *data = D_00504150 + (((s32 *)D_00504150)[1] + 4);
            s32 off = *(s32 *)data;

            if (flag_test(0x43A) != 0) {
                s32 key = D_00504090 | 0x160000;
                g_script_data.regs[1].w = actor_clip_load_step(actor, 3, &key, data + off, g_script_data.regs[1].w, 1);
            } else {
                s32 key = actor->info->id | 0x160000;
                g_script_data.regs[1].w = actor_clip_load_step(actor, 3, &key, data + off, g_script_data.regs[1].w, 1);
            }
            if (g_script_data.regs[1].w == -1) {
                if (D_00504150 != NULL) {
                    ig_free_block(D_00504150);
                }
                g_script_data.pos++;
                return 1;
            }
        } break;
        }
        return 0x80;
    }
    {
        u8 *buf;

        memcpy(g_script_data.buf1, g_script_file_copy, 0x1000);
        if (g_script_file_copy != NULL) {
            ig_free_block(g_script_file_copy);
        }
        g_script_file_copy = NULL;
        buf = (u8 *)g_script_data.buf1;
        g_script_data.stack[g_script_data.depth++] = g_script_data.code + g_script_data.pos + 1;
        g_script_data.code = buf + (buf[0] | buf[1] << 8 | buf[2] << 16 | buf[3] << 24);
        g_script_data.pos = 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_script_file_call);
#endif

#ifdef NON_MATCHING
/* Script opcode: sets the scale op[1..2] / 100 (all three axes) on one of the two matrices
 * D_004FE880 (op[0] set, actor code 0x1F) or D_004FE8C0 (actor code 0x1E) and, when that actor's
 * stage entry has an object list, applies a copy of the matrix to the entry. */
s32 script_op_scale_matrix_set(void) {
    UnkTime37 time = D_00417630;
    u8 *op = g_script_data.code + g_script_data.pos;
    igVec3f scale;
    Actor *actor;
    igMatrix44f *matrix;
    StageEntry *entry;

    scale.x = (u32)(u16)((op[2] << 8) | op[1]) / 100.0f;
    scale.y = (u32)(u16)((op[2] << 8) | op[1]) / 100.0f;
    scale.z = (u32)(u16)((op[2] << 8) | op[1]) / 100.0f;
    if (op[0]) {
        actor = &g_board_actors[actor_resolve_code(0x1F, 0)];
        func_001DA270(&D_004FE880, &scale);
        matrix = &D_004FE880;
    } else {
        actor = &g_board_actors[actor_resolve_code(0x1E, 0)];
        func_001DA270(&D_004FE8C0, &scale);
        matrix = &D_004FE8C0;
    }
    entry = g_stage->entries[actor->entry];
    if (entry->model && actor_build_remap(entry, &time, 1) > 0) {
        igMatrix44f copy(*matrix);
        entry_set_object_matrix(entry, NULL, &copy);
    }
    g_script_data.pos += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_scale_matrix_set);
#endif

/* Script opcode: moves the actor of code op[0] to its card's g_card_model_fit position (tenths) through
 * xform_move_to. */
#ifdef NON_MATCHING
s32 script_op_actor_move_card_pos(void) {
    Actor *actor = &g_board_actors[actor_resolve_code(g_script_data.code[g_script_data.pos], 0)];
    CardModelFit *fit = &g_card_model_fit[actor->info->id];
    f32 pos[4];
    pos[0] = fit->x / 10.0f;
    pos[1] = fit->y / 10.0f;
    pos[2] = fit->z / 10.0f;
    pos[3] = 1.0f;
    xform_move_to(actor, pos, 0, 0);
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_actor_move_card_pos);
#endif

/* Script opcode: passes the turn to the other player, adding a round when play is back at the
 * first player, then jumps through the two offsets after the opcode by player. */
#ifdef NON_MATCHING
s32 script_next_player(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 side;
    actors_clear_marks();
    g_battle_state.vars.side += 1;
    g_battle_state.vars.side &= 1;
    if (g_battle_state.vars.side == g_battle_state.vars.bits18A.bit0) {
        g_battle_state.vars.round += 1;
    }
    side = g_battle_state.vars.side * 2;
    g_script_data.pos += side;
    g_script_data.pos += (s16)((op[side + 1] << 8) | op[side]);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_next_player);
#endif

/* Script opcode: gives the turn to the first player and jumps through the two offsets after the
 * opcode by player. */
#ifdef NON_MATCHING
s32 script_op_first_player_turn(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 side;
    g_battle_state.vars.side = g_battle_state.vars.bits18A.bit0;
    side = g_battle_state.vars.side * 2;
    g_script_data.pos += side;
    g_script_data.pos += (s16)((op[side + 1] << 8) | op[side]);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_first_player_turn);
#endif

/* Script opcode: sets the player whose turn it is to the operand & 1. */
s32 script_op_set_player(void) {
    s8 side = g_script_data.code[g_script_data.pos];
    g_script_data.pos += 1;
    g_battle_state.vars.side = side & 1;
    return 1;
}

/* Script opcode: two-way jump on bit 1 of vars.bits18A (op[0] set inverts the test): set takes
 * op[3..4], clear op[1..2]. */
s32 script_op_jump_on_bit1(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 on;
    if (op[0] != 0) {
        on = (u8)(1 - g_battle_state.vars.bits18A.bit1);
    } else {
        on = g_battle_state.vars.bits18A.bit1;
    }
    if (on != 0) {
        g_script_data.pos += 3;
        g_script_data.pos += (s16)((op[4] << 8) | op[3]);
        return 1;
    }
    g_script_data.pos += 1;
    g_script_data.pos += (s16)((op[2] << 8) | op[1]);
    return 1;
}

/* Script opcode: jumps by op[1..2] when the player whose turn it is is (op[0] 0) or is not
 * (op[0] 1) the first player, else steps over three bytes. */
s32 script_op_jump_if_first_player_turn(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 mine = g_battle_state.vars.side == g_battle_state.vars.bits18A.bit0 ? 1 : 0;
    if (op[0] == 0) {
        if (mine) {
            g_script_data.pos += 1;
            g_script_data.pos += (s16)((op[2] << 8) | op[1]);
            return 1;
        }
    } else if (!mine) {
        g_script_data.pos += 1;
        g_script_data.pos += (s16)((op[2] << 8) | op[1]);
        return 1;
    }
    g_script_data.pos += 3;
    return 1;
}

extern "C" {
void *func_0014F490(u32 count, s32 size);
s32 stage_entry_create_parts(Stage *stage, s32 slot, s32 id, u32 flags, u8 *data, s32 size);
u8 *file_load_take(s32 handle);
extern Actor D_00502FF0;
extern u8 *D_00504158;
extern void *g_script_file_copy;
extern u16 D_00504090;
}
/* Script command (multi-step): waits for g_script_file_request, copies its script part to
 * g_script_file_copy, makes a stage entry from the file's model for D_00502FF0 (id D_00504090, or
 * the actor's card under flag 0x43A) and waits until the scene is built. */
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_file_actor_model_load);

/* Script opcode: board_move_range_show on the current actor (g_actor_selection.current). */
s32 script_op_move_range_show(void) {
    board_move_range_show(g_actor_selection.current);
    return 1;
}

/* Script opcode: puts the card byte unk1B of actor code 0xFC (op set) or 0xFB into script register
 * 0, plus 0xAF (0xB0 when zero). */
s32 script_op_card_value_to_reg(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 slot;
    Actor *actor;
    CardData *stats;
    s32 value;
    actor_resolve_code(0xFC, 0);
    if (*op != 0) {
        slot = actor_resolve_code(0xFC, 0);
    } else {
        slot = actor_resolve_code(0xFB, 0);
    }
    actor = &g_board_actors[slot];
    stats = &g_card_data[actor->info->id];
    value = stats->unk1B;
    if (value == 0) {
        g_script_data.regs[0].w = 0xB0;
    } else {
        g_script_data.regs[0].w = value + 0xAF;
    }
    g_script_data.pos += 1;
    return 1;
}

/* Script opcode: clears bit 0 of every cell's byte 0x0E, sets it on the cells of the live
 * actors, then moves each live actor whose cell board_cell_solid_at gives 0 to the nearest unmarked cell where
 * it gives more than 0 (squared distance), at the cell's centre and 1.25 times its height byte 0x0C; the bit
 * moves with it. Returns 1. */
#ifdef NON_MATCHING
extern "C" {
s32 board_cell_solid_at(Board *board, s32 x, s32 y);
}
extern "C" s32 script_op_actors_move_to_solid_cells(void) {
    s32 bestX = 0;
    s32 bestZ = 0;
    BoardCell *cell = g_board->cells;
    Actor *actor;
    s32 i;

    for (i = 0; i < g_board->grids[g_board->gridIndex]->w * g_board->grids[g_board->gridIndex]->h; i++, cell++) {
        cell->bits.bit0 = 0;
    }
    actor = g_board_actors;
    for (i = 0; i < 32; i++, actor++) {
        if (actor->flags & 1) {
            g_board->cells[(s32)(actor->cur.pos.x / 10.0f) +
                           (s32)(actor->cur.pos.z / 10.0f) * g_board->grids[g_board->gridIndex]->w].bits.bit0 = 1;
        }
    }
    actor = g_board_actors;
    for (i = 0; i < 32; i++, actor++) {
        if (actor->flags & 1) {
            s32 x = actor->cur.pos.x / 10.0f;
            s32 z = actor->cur.pos.z / 10.0f;

            if (board_cell_solid_at(g_board, x, z) == 0) {
                s32 best = 9999;
                BoardCell *c = g_board->cells;
                s32 cz;
                s32 cx;

                for (cz = 0; cz < g_board->grids[g_board->gridIndex]->h; cz++) {
                    for (cx = 0; cx < g_board->grids[g_board->gridIndex]->w; cx++, c++) {
                        if (!c->bits.bit0 && board_cell_solid_at(g_board, cx, cz) > 0) {
                            s32 dist = (cx - x) * (cx - x) + (cz - z) * (cz - z);

                            if (dist < best) {
                                best = dist;
                                bestX = cx;
                                bestZ = cz;
                            }
                        }
                    }
                }
                g_board->cells[x + z * g_board->grids[g_board->gridIndex]->w].bits.bit0 = 0;
                g_board->cells[bestX + bestZ * g_board->grids[g_board->gridIndex]->w].bits.bit0 = 1;
                actor->cur.pos.x = bestX * 10 + 5;
                actor->cur.pos.y = 1.25f * g_board->cells[bestX + bestZ * g_board->grids[g_board->gridIndex]->w].height;
                actor->cur.pos.z = bestZ * 10 + 5;
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_actors_move_to_solid_cells);
#endif

extern "C" {
s32 actor_clip_owner(StageEntry *entry);
void actor_remove(s32 i);
}

/* Script command (multi-step): step 0 lists in a new 0x40-byte block (register 2, count in
 * register 3) the distinct actor_clip_owner values of the live actors other than codes 0x1C-0x1F;
 * each later frame takes the next listed owner (index in register 0) and removes every live actor
 * with it except codes 0x1C/0x1D (entry flag 0x02000000, actor_remove, actor flag 0x8000). Returns
 * 0x80 until the list is done, then frees it and returns 1. */
#ifdef NON_MATCHING
s32 script_op_actors_remove_by_clip(void) {
    s32 i;
    s32 *owners;
    Actor *actor;
    StageEntry *entry;
    u32 j;

    actor_resolve_code(0xFC, 0);
    actor_resolve_code(0xFB, 0);
    switch (g_script_data.step) {
    case 0:
        g_script_data.regs[0].w = 0;
        g_script_data.regs[1].w = 0;
        g_script_data.regs[2].w = (s32)operator_new(0x40);
        owners = (s32 *)g_script_data.regs[2].w;
        g_script_data.regs[3].w = 0;
        for (i = 0; i < 32; i++) {
            if (i != actor_resolve_code(0x1F, 0) && i != actor_resolve_code(0x1E, 0)
                && i != actor_resolve_code(0x1D, 0) && i != actor_resolve_code(0x1C, 0)) {
                actor = &g_board_actors[i];
                if (actor->flags & 1) {
                    entry = g_stage->entries[actor->entry];
                    for (j = 0; j < g_script_data.regs[3].w; j++) {
                        if (owners[j] == actor_clip_owner(entry)) {
                            break;
                        }
                    }
                    if (j == g_script_data.regs[3].w) {
                        owners[g_script_data.regs[3].w++] = actor_clip_owner(entry);
                    }
                }
            }
        }
        g_script_data.step++;
    case 1:
        owners = (s32 *)g_script_data.regs[2].w;
        if ((u32)g_script_data.regs[0].w < (u32)g_script_data.regs[3].w) {
            for (i = 0; i < 32; i++) {
                actor = &g_board_actors[i];
                if (i != actor_resolve_code(0x1D, 0) && i != actor_resolve_code(0x1C, 0)
                    && (actor->flags & 1)) {
                    entry = g_stage->entries[actor->entry];
                    if (owners[g_script_data.regs[0].w] == actor_clip_owner(entry)) {
                        entry->flags |= 0x02000000;
                        actor_remove((u8)i);
                        actor->flags |= 0x8000;
                    }
                }
            }
        } else {
            Mem_free((void *)g_script_data.regs[2].w);
            return 1;
        }
        g_script_data.regs[0].w++;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_actors_remove_by_clip);
#endif

/* Script command (asm, multi-step; unverified): walks actor slots 0-31 (D_0048FDB4; with op[0] set only
 * codes 0xFC and 0xFB): a live actor not marked 0x8000 gets entry_chain_set_alpha on its entry (codes 0x1E, 0x1F,
 * 0xFC, 0xFB excepted); one removed by script_op_actors_remove_by_clip (0x8000) gets two stage entries again from its
 * id list at 0x210 (stage_entry_create, waiting on scene_is_built), linked as a pair, then actor_spawn and
 * actor_show. Returns 0 per skipped slot, 0x80 while loading, 1 after slot 31. */
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_actors_respawn_removed);

/* Script opcode: clears the hit points, maximum, values at 0x13C/0x13E, info 0x0C/0x0E, two bit
 * flags and effect flags of all 32 board actors. */
s32 script_op_actors_clear_stats(void) {
    s32 i;
    Actor *actor = g_board_actors;
    i = 0;
    do {
        actor->maxHp = 0;
        i++;
        actor->info->hp = 0;
        actor->unk13E = 0;
        actor->info->unk0E = 0;
        actor->unk13C = 0;
        actor->info->unk0C = 0;
        actor->bits134.bit1 = 0;
        actor->info->bits10.bit4 = 0;
        actor->info->bits10.bit6 = 0;
        actor->info->effectFlags = 0;
        actor++;
    } while (i < 0x20);
    return 1;
}

/* Script opcode: saves the attack's attacker and target in g_actor_selection. */
s32 script_op_attack_save(void) {
    g_actor_selection.savedAttacker = g_attack.attacker;
    g_actor_selection.savedTarget = g_attack.target;
    return 1;
}

/* Script opcode: restores the attack's attacker and target saved by script_op_attack_save. */
s32 script_op_attack_restore(void) {
    g_attack.attacker = g_actor_selection.savedAttacker;
    g_attack.target = g_actor_selection.savedTarget;
    return 1;
}
