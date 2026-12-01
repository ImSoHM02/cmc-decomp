/* Battle script steps 5-68 of jtbl_004243C0 (dispatched by func_003A55B0 in game_39B9F0): steps
 * that edit the board's cells and grids (heights, ids, flag bits, tile swaps), move or fade stage
 * entries by script slot, walk the actor list g_menu_list with its cursor g_actor_set.menu.index,
 * branch on card records (D_0041AB90) and actor effects, and set up the attacker and target. */
#include "common.h"
#include "game/shop.h"
#include "game/script.h"
#include "game/actor.h"
#include "game/stage.h"
#include "game/board.h"
#include "game/battle.h"
#include "game/worldpos.h"
#include "game/card.h"
#include "game/hitarea.h"

/* Eight cell ids picked by a script operand's low nibble (g_cell_id_choices, script_op_board_cells_from_grid1). */
typedef struct CellIdChoices {
    u16 ids[8];
} CellIdChoices;
extern "C" CellIdChoices g_cell_id_choices;

extern "C" {
s32 script_op_switch_card_kind(void);
}

extern "C" {
void actor_list_foes_on_cells(Actor *actor, u8 *list, u16 *count);
s32 battle_effect_defeats_any(Actor *actor, u8 *list, u16 count);
s32 script_op_jump_unless_list_player(void);
s32 script_op_call_if_defeats_any(void);
void *xform_move_to(void *a, void *b, s32 c, s32 d);
void xform_move_y_to(void *anim, s32 time, s32 mode, f32 target);
s32 script_op_entry_to_actor(void);
s32 actor_can_evolve(Actor *actor);
s32 script_op_jump_if_can_evolve(void);
s32 board_cell_is_solid(BoardCell *cell);
}

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */
#include "game/hitarea.h"
#include "game/flags.h"

extern "C" {

extern char D_004934C0[];
void func_00364D50(u8 index);
void actor_card_effect_target_mask(Actor *actor, char *mask);

void board_set_flags(Board *board, s32 mask, s32 mode);
void board_highlight_clear(Board *board);
extern void *g_scene;
void actor_effect_tick(Actor *record);
s32 script_op_nop_4243C0_13(void);
s32 script_op_nop_4243C0_14(void);
s32 script_op_board_flag15_set(void);
s32 script_op_jump(void);
s32 script_op_nop_4243C0_20(void);
s32 script_op_board_highlight_reset(void);
s32 script_op_list_next(void);
s32 script_op_list_effect_tick_next(void);

}

extern "C" {
extern u8 g_snd_queue_count;
extern u16 D_0049C030;
void cell_snap(UnkActorVec4 *out, UnkActorVec4 *pos);
void hit_grid_test_point(HitGrid *area, s32 x, s32 y);
s32 snd_queue_command(s32 command);
s32 snd_channel_play_scaled(s32 sound, f32 volume, s32 pan, s32 delay);
s32 func_0039AEE0(Actor *actor, s32 mode);
s32 board_cursor_hit_test(void);
extern u16 D_004934E2;
}

/* Script opcode: attaches stage entry op[0] (0xFF: the first of g_board_marker) to actor op[1] and
 * moves it to 2 below the actor's height. */
s32 script_op_entry_to_actor(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 index = actor_resolve_code(op[1], 0);
    Actor *actor = &g_board_actors[index];
    u8 slot = op[0];
    StageEntry *entry;

    if (slot == 0xFF) {
        entry = g_board_marker.entries[0];
    } else {
        entry = g_stage->entries[g_board_marker.slots[slot]];
    }
    xform_move_to(entry, actor, 0, 0);
    xform_move_y_to(entry, 0, 0, actor->cur.pos.y - 2.0f);
    g_script_data.pos += 2;
    return 1;
}

/* The scale script_op_entry_scale_xz passes to xform_scale_from_to: x and z, y fixed at 1. */
typedef struct EntryScale {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
    /* 0xC */ f32 w;
} EntryScale;
extern "C" void xform_scale_from_to(void *obj, EntryScale *from, EntryScale *to, s32 time, s32 mode);

/* Script opcode: scales stage entry op[0] (0xFF: the first of g_board_marker) from op[1..2] / 100 to
 * op[3..4] / 100 in x and z over op[5..6] frames, mode op[7..10] (xform_scale_from_to). */
extern "C" s32 script_op_entry_scale_xz(void) {
    EntryScale from;
    EntryScale to;
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 slot = op[0];
    StageEntry *entry;

    if (slot == 0xFF) {
        entry = g_board_marker.entries[0];
    } else {
        entry = g_stage->entries[g_board_marker.slots[slot]];
    }
    from.x = (s16)(op[2] << 8 | op[1]) / 100.0f;
    from.y = 1.0f;
    from.z = from.x;
    to.x = (s16)(op[4] << 8 | op[3]) / 100.0f;
    to.y = 1.0f;
    to.z = to.x;
    xform_scale_from_to(entry, &from, &to, (u16)(op[6] << 8 | op[5]),
                  op[10] << 24 | op[9] << 16 | op[8] << 8 | op[7]);
    g_script_data.pos += 11;
    return 1;
}

/* Script opcode: two entry_chain_set_alpha calls (the alpha setter board_set_alpha uses) on stage entry
 * op[0] (0xFF: the first of g_board_marker), the first with op[1], the second with op[2] and the
 * 16-bit op[3..4] and op[5..6] (likely a fade's time and mode); 7 operand bytes. */
INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", script_op_slot_entry_alpha);

#ifdef NON_MATCHING
/* Script opcode: copies the grid's stored cells of the rectangle x op[0]..op[2], z op[1]..op[3]
 * (clamped to the grid) into the board, each height raised by op[4]. */
extern "C" s32 script_op_board_rect_from_grid(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 x0 = (s8)op[0];
    s32 z = (s8)op[1];
    s32 x1 = (s8)op[2];
    s32 z1 = (s8)op[3];
    s8 delta = op[4];
    BoardGrid *active;

    if (x0 < 0) {
        x0 = 0;
    }
    active = g_board->grids[g_board->gridIndex];
    if (x1 > active->w || x1 < 0) {
        x1 = active->w;
    }
    if (z < 0) {
        z = 0;
    }
    if (z1 > active->h || z1 < 0) {
        z1 = active->h;
    }
    for (; z < z1; z++) {
        s32 x = x0;
        BoardGrid *grid = g_board->grids[g_board->gridIndex];
        BoardCell *src = &grid->cells[x0 + z * grid->w];
        BoardCell *cell = &g_board->cells[x0 + z * grid->w];

        for (; x < x1; x++, cell++, src++) {
            cell->height = src->height + delta;
            cell->id = src->id;
        }
    }
    g_script_data.pos += 5;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", script_op_board_rect_from_grid);
#endif

extern "C" s32 func_00366360(BoardCell *cell);

#ifdef NON_MATCHING
/* Script opcode: raises the board cells of the rectangle x op[0]..op[2], z op[1]..op[3] (clamped
 * to the grid) that are lower than op[4] to that height and id op[5..6], setting flag 0x20 when
 * func_00366360 holds for the cell and board_cell_is_solid does not. */
extern "C" s32 script_op_board_rect_raise(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 x0 = (s8)op[0];
    s32 z = (s8)op[1];
    s32 x1 = (s8)op[2];
    s32 z1 = (s8)op[3];
    s8 height = op[4];
    u16 id = op[6] << 8 | op[5];
    BoardGrid *active;

    if (x0 < 0) {
        x0 = 0;
    }
    active = g_board->grids[g_board->gridIndex];
    if (x1 > active->w || x1 < 0) {
        x1 = active->w;
    }
    if (z < 0) {
        z = 0;
    }
    if (z1 > active->h || z1 < 0) {
        z1 = active->h;
    }
    for (; z < z1; z++) {
        s32 x = x0;
        BoardCell *cell = &g_board->cells[x0 + z * g_board->grids[g_board->gridIndex]->w];

        for (; x < x1; x++, cell++) {
            if (cell->height < height) {
                cell->height = height;
                cell->id = id;
                cell->flags &= ~0x20;
                if (func_00366360(cell) && !board_cell_is_solid(cell)) {
                    cell->flags |= 0x20;
                }
            }
        }
    }
    g_script_data.pos += 7;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", script_op_board_rect_raise);
#endif

/* Sets the 2-bit scriptBits (cell byte 0xE, bits 4-5) of each shown cell from a script byte list (0xFF ends it); NonMatching: loop nops (difference 33), see docs/hard-functions.md */
#ifdef NON_MATCHING
extern "C" s32 script_op_4243C0_10(void) {
    u8 *op = g_script_data.code;
    s32 pos = g_script_data.pos;
    BoardCell *cell;
    u16 count;

    cell = g_board->cells;
    count = g_board->grids[0]->w * g_board->grids[0]->h;
    op = op + (s16)((op[pos + 1] << 8) | op[pos]) + pos;
    while (*op != 0xFF) {
        if (board_cell_is_solid(cell)) {
            cell->bits.scriptBits = *op;
        }
        count--;
        cell++;
        op++;
        if (count == 0) {
            break;
        }
    }
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", script_op_4243C0_10);
#endif

/* Script step: on step 0 sets the board's flag 0x40, keeps its cell flags 0xF9FF and rebuilds and
 * shows the highlight (variants picked by the operands and bit 1 of vars.bits18A); step 1 raises
 * g_board's value at 0xF4 by 32 per second to 255 and waits (0x80); step 2 skips 2 operand bytes.
 * script_op_board_highlight_fade_out fades the same value back to 0. */
INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", script_op_board_highlight_fade_in);

/* Script step: lowers g_board's value at 0xF4 by 32 per second (g_frame_time) and waits (0x80)
 * until it reaches 0; on the next step clears the board's flags 0x4C and its highlight. */
INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", script_op_board_highlight_fade_out);

/* Script opcodes 13 and 14: they only skip a one-byte operand. */
s32 script_op_nop_4243C0_13(void) {
    g_script_data.pos++;
    return 1;
}

s32 script_op_nop_4243C0_14(void) {
    g_script_data.pos++;
    return 1;
}

/* Script opcode: sets or clears bit 15 of the board's flags from a one-byte operand. */
s32 script_op_board_flag15_set(void) {
    if (g_script_data.code[g_script_data.pos] != 0) {
        g_board->flags |= 0x8000;
    } else {
        g_board->flags &= ~0x8000;
    }
    g_script_data.pos++;
    return 1;
}

/* Script opcodes 16, 18, 35, 67 and 68 do nothing and return 1. */
extern "C" s32 script_op_nop_4243C0_16(void) {
    return 1;
}

/* Script opcode: sets or clears bit 19 of the board's flags from a one-byte operand. */
extern "C" s32 script_op_board_flag19_set(void) {
    if (g_script_data.code[g_script_data.pos] != 0) {
        g_board->flags |= 0x80000;
    } else {
        g_board->flags &= ~0x80000;
    }
    g_script_data.pos++;
    return 1;
}

extern "C" s32 script_op_nop_4243C0_18(void) {
    return 1;
}

/* Script opcode: relative jump by a signed 16-bit little-endian operand. */
s32 script_op_jump(void) {
    u8 *operand = &g_script_data.code[g_script_data.pos];

    g_script_data.pos += (s16)((operand[1] << 8) | operand[0]);
    return 1;
}

/* Script opcode: only skips four operand bytes. */
s32 script_op_nop_4243C0_20(void) {
    g_script_data.pos += 4;
    return 1;
}

extern "C" void board_marker_move_to_cell(void *marker, u8 x, u8 z);
extern "C" void board_marker_move_entries(s32 index, void *pos, s32 time, s32 mode);
extern "C" s32 board_cursor_mark_actor(void);

/* Script opcode: moves the marker g_board_marker to the cell of the player in bit 1 of the battle
 * flags (operand 0) or of the other player. */
extern "C" s32 script_op_marker_to_player_cell(void) {
    u8 side;

    if (g_script_data.code[g_script_data.pos] == 0) {
        if (!g_battle_state.vars.bits18A.bit1) {
            side = 0;
        } else {
            side = 1;
        }
    } else {
        if (!g_battle_state.vars.bits18A.bit1) {
            side = 1;
        } else {
            side = 0;
        }
    }
    board_marker_move_to_cell(&g_board_marker, g_battle_state.vars.unk18B[side], g_battle_state.vars.unk18D[side]);
    board_marker_move_entries(-1, &g_board_marker.pos, 0, 0);
    board_cursor_mark_actor();
    g_script_data.pos++;
    return 1;
}

/* Script opcode: func_00364D50 with the current actor's index (g_actor_selection.current), then
 * actor_card_effect_target_mask on that actor with D_004934C0; what the two do is not known yet. */
extern "C" s32 script_op_4243C0_22(void) {
    Actor *actor = &g_board_actors[g_actor_selection.current];

    func_00364D50(g_actor_selection.current);
    actor_card_effect_target_mask(actor, D_004934C0);
    return 1;
}

/* Script opcode: clears the board's highlight and its flags 0x18C. */
s32 script_op_board_highlight_reset(void) {
    board_highlight_clear(g_board);
    board_set_flags(g_board, 0x18C, 0);
    return 1;
}

#ifdef NON_MATCHING
extern "C" void actor_card_effect_list_targets_at(Actor *actor, u8 *list, u16 *count, u8 a, u8 b);

/* Script opcode: fills the list g_menu_list for the current actor (actor_card_effect_list_targets_at) and jumps by
 * op[0..1] when it is not empty and, for a card record of attribute 1, some listed actor has
 * another owner; otherwise by op[2..3] after the operands. */
extern "C" s32 script_op_jump_if_list_at_cursor(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    Actor *actor = &g_board_actors[g_actor_selection.current];
    u8 attr = D_0041AB90[Actor_cardRecordId(actor)].type;
    u8 owner = actor->info->owner;
    s32 other = 1;

    g_actor_set.menu.index = 0;
    g_actor_set.menu.count = 0;
    actor_card_effect_list_targets_at(actor, g_menu_list.entries, &g_actor_set.menu.count, g_board_marker.cell.x, g_board_marker.cell.z);
    if (attr == 1) {
        s32 i;
        other = 0;
        for (i = 0; i < g_actor_set.menu.count; i++) {
            if (owner != g_board_actors[g_menu_list.entries[i]].info->owner) {
                other = 1;
            }
        }
    }
    if (g_actor_set.menu.count != 0 && other) {
        g_script_data.pos += (s16)(op[1] << 8 | op[0]);
    } else {
        g_script_data.pos += 2;
        g_script_data.pos += (s16)(op[3] << 8 | op[2]);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", script_op_jump_if_list_at_cursor);
#endif

/* Script opcode: shows an actor's HP falling after an attack. Operand byte 0 picks the actor and
 * the loss: non-zero the attacker (g_attack) with the attacker state's u16 at +0xA, zero the
 * target with the one at +6. Steps run on a frame counter (D_00505600, g_frame_time):
 * - 0: keeps the old HP (info hp) and the new one, at least 0, and turns the actor's position into
 *   screen coordinates (640 x 448, less 96 and 32) for the text object at g_battle_mgr 0x0C;
 * - then puts the text there (msg_get item 0xF), starts a value animation of the HP towards the
 *   new value over 40 (anim_start, anim_find_value) and redraws while it runs;
 * - a pad press in 0x6800 or the end of the animation stores the new HP into the info, redraws
 *   the text and steps over the operand. */
INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", script_op_actor_hp_drop);

extern "C" s32 entry_set_depth_off(StageEntry *entry, s32 data);

/* Script opcode: entry_set_depth_off(entry, 0) on the stage entry of the one-byte slot operand, which
 * through scene_node_set_depth_off (flag 0) removes the igDepthStateAttrs of its attribute sets. */
extern "C" s32 script_op_slot_entry_depth_reset(void) {
    entry_set_depth_off(g_stage->entries[g_board_marker.slots[g_script_data.code[g_script_data.pos]]], 0);
    g_script_data.pos++;
    return 1;
}

/* Script opcode: steps through the actor list g_menu_list. While entries are left, the current
 * actor becomes the attacker and the next listed one the target (past the two-byte operand);
 * at the end, a relative jump by the signed 16-bit operand. */
extern "C" s32 script_op_list_next_target(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    Actor *actor = &g_board_actors[g_actor_selection.current];
    s32 next = g_menu_list.entries[g_actor_set.menu.index];

    if (g_actor_set.menu.index >= g_actor_set.menu.count) {
        g_script_data.pos += (s16)(op[1] << 8 | op[0]);
        return 1;
    }
    g_attack.attacker = actor;
    g_script_data.pos += 2;
    g_board_marker.selectedActor = next;
    g_attack.target = &g_board_actors[next];
    return 1;
}

/* Script opcode: a jump by the kind of the player's card (actor 0xFE), id 0x115 mapped to its
 * level tier first; the operands are a table of 16-bit offsets indexed by the kind. */
s32 script_op_switch_card_kind(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    Actor *actor = &g_board_actors[actor_resolve_code(0xFE, 0)];
    u16 kind = D_0041AB90[Actor_cardRecordId(actor)].kind;

    g_script_data.pos += (s16)(op[kind * 2 + 1] << 8 | kind * 2 + op[kind * 2]);
    return 1;
}

/* Works out the card effect of the current actor (code 0xFE) on the attack's target (0xFB) into the
 * attack state D_004FE10C (damage D_004FE112, bit 0 of D_004FE120); returns 1. The record is the
 * D_0041AB90 entry of the user's card (for card 0x115, 0x136 + 4 * element + level tier); its low
 * nibble picks the case and bits 4-11 the variant. The power is the user's 0x168, split over the
 * D_004934D6 listed targets (rounded up) for variant 3.
 * 1: damage; variants 1 and 4 run battle_attack_calc/battle_attack_roll (mode 1), the others deal
 *    the power capped at the target's HP (D_004FE121 set when it reaches it); none when bit 6 of the
 *    target info's 0x10 is set.
 * 2: healing as negative damage, cut so the HP stays within the maximum at target 0x138.
 * 3: clears the target info's 0x18 and 0x1C. 8: sets bit 6 of its 0x10.
 * 7, 9: actor_effect_start on the target with the variant, the power and record bytes 0x07 and 0x0B.
 * 10: variant 5 deals the power, variant 6 the value D_00423AC0[record 0x07], capped at the HP. */
INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", script_op_card_effect_result);

extern "C" {
s32 rand_n(s32 range);
void actor_card_effect_list_targets(Actor *actor, u8 *list, u16 *count);
}

#ifdef NON_MATCHING
/* Script opcode: for the current actor, flag 0x456 is set or cleared at random (rand_n(2)),
 * and so is 0x45C when its card record has attribute 1 and value 5; then actor_card_effect_list_targets fills
 * the list g_menu_list for it from an empty one. */
extern "C" s32 script_op_list_fill_roll(void) {
    Actor *actor = &g_board_actors[g_actor_selection.current];

    if (rand_n(2) == 0) {
        flag_clear(0x456);
    } else {
        flag_set(0x456);
    }
    if (D_0041AB90[Actor_cardRecordId(actor)].type == 1) {
        if (D_0041AB90[Actor_cardRecordId(actor)].sub == 5) {
            if (rand_n(2) == 0) {
                flag_clear(0x45C);
            } else {
                flag_set(0x45C);
            }
        }
    }
    g_actor_set.menu.index = 0;
    g_actor_set.menu.count = 0;
    actor_card_effect_list_targets(actor, g_menu_list.entries, &g_actor_set.menu.count);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", script_op_list_fill_roll);
#endif

/* Script opcode: moves the cursor of the actor list g_menu_list (g_actor_set.menu.index) on. */
s32 script_op_list_next(void) {
    g_actor_set.menu.index++;
    return 1;
}

/* Script opcode: a call through a jump table. The card record of actor op[1] gives the index:
 * its low nibble (op[0] 0) or its next byte (else); the return address is the byte after the
 * table's 0xFFFF end, the jump the index's 16-bit offset. */
extern "C" s32 script_op_call_switch_card_type(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    Actor *actor = &g_board_actors[actor_resolve_code(op[1], 0)];
    u8 value;
    s32 i;

    if (op[0] == 0) {
        value = D_0041AB90[Actor_cardRecordId(actor)].type;
    } else {
        value = D_0041AB90[Actor_cardRecordId(actor)].sub;
    }
    i = 0;
    while (op[i * 2 + 3] != 0xFF || op[i * 2 + 2] != 0xFF) {
        i++;
    }
    g_script_data.stack[g_script_data.depth++] = g_script_data.code + g_script_data.pos + i * 2 + 4;
    g_script_data.pos += value * 2 + (s16)(op[value * 2 + 3] << 8 | op[value * 2 + 2]) + 2;
    return 1;
}

/* Script opcode: when actor_can_evolve holds for the actor, relative jump by a signed 16-bit
 * operand; else skip it. */
s32 script_op_jump_if_can_evolve(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 index = actor_resolve_code(op[0], 0);

    if (actor_can_evolve(&g_board_actors[index])) {
        g_script_data.pos++;
        g_script_data.pos += (s16)((op[2] << 8) | op[1]);
        return 1;
    }
    g_script_data.pos += 3;
    return 1;
}

extern "C" u8 *msg_get(MsgTable *table, s32 group, s32 n, s32 *size);
extern "C" s32 script_op_player_card_flags(void);
#ifdef NON_MATCHING
/* Script opcode: sets the flags of the player's card (actor 0xFE) from byte 2 * id of message
 * 2 of group 11: 0x49E from bit 7, 0x4A2 unless the low 3 bits are 1, 3 or 4, and the low bits
 * into 0x49F; then the target and flags 0x4A3 and 0x4CA from the card record's kind. */
s32 script_op_player_card_flags(void) {
    Actor *actor = &g_board_actors[actor_resolve_code(0xFE, 0)];
    u16 id = actor->info->id;
    u16 kind = D_0041AB90[Actor_cardRecordId(actor)].kind;
    u8 entry = msg_get(g_battle_mgr->msgs, 0xB, 2, NULL)[id * 2];
    u8 mode = entry & 7;

    if (entry & 0x80) {
        flag_clear(0x49E);
    } else {
        flag_set(0x49E);
    }
    switch (mode) {
    case 4:
    case 3:
    case 1:
        flag_set(0x4A2);
        break;
    default:
        flag_clear(0x4A2);
        break;
    }
    flag_set_number(0x49F, 3, mode);
    if (kind == 0) {
        g_attack.target = &g_board_actors[actor_resolve_code(0xF8, 0)];
        flag_set(0x4A3);
    } else {
        g_attack.target = &g_board_actors[g_menu_list.entries[0]];
        flag_clear(0x4A3);
    }
    switch (kind) {
    case 0:
    case 3:
        flag_clear(0x4CA);
        break;
    default:
        flag_set(0x4CA);
        break;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", script_op_player_card_flags);
#endif

extern "C" s32 script_op_nop_4243C0_35(void) {
    return 1;
}

#ifdef NON_MATCHING
/* Script opcode: counts down bit 6 of actor op[0]'s card flags (clears it). */
extern "C" s32 script_op_4243C0_36(void) {
    Actor *actor = &g_board_actors[actor_resolve_code(g_script_data.code[g_script_data.pos], 0)];
    ActorInfo *info = actor->info;
    u8 n = info->bits10.bit6;

    if (n > 0) {
        info->bits10.bit6 = n - 1;
    }
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", script_op_4243C0_36);
#endif

/* Script opcode: walks the actors from g_actor_set.menu.index (op[0] == 0: from 0, up to 0x20)
 * and stops at the first live one whose card has unk18 0x10 or unk1C 1, keeping its index in
 * g_board_marker.selectedActor (operand size 3); each other live actor goes through actor_effect_tick. With none left,
 * jumps by the s16 offset in op[1..2] + 1. menu.unk12 (D_004934E2) is cleared for each actor. */
extern "C" s32 script_op_list_effects_tick(void) {
    u8 *op = g_script_data.code + g_script_data.pos;

    if (op[0] == 0) {
        g_actor_set.menu.index = 0;
        g_actor_set.menu.count = 0x20;
    }
    while (g_actor_set.menu.index < g_actor_set.menu.count) {
        Actor *actor;

        g_actor_set.menu.unk12 = 0;
        actor = &g_board_actors[g_actor_set.menu.index];
        if (actor->flags & 1) {
            ActorInfo *info = actor->info;

            if (info->effectFlags == 0x10) {
                g_board_marker.selectedActor = g_actor_set.menu.index;
                g_script_data.pos += 3;
                return 1;
            }
            if (info->effectCounter == 1) {
                g_board_marker.selectedActor = g_actor_set.menu.index;
                g_script_data.pos += 3;
                return 1;
            }
            actor_effect_tick(actor);
        }
        g_actor_set.menu.index++;
    }
    g_script_data.pos += 1;
    g_script_data.pos += (s16)((op[2] << 8) | op[1]);
    return 1;
}

/* Script opcode: actor_effect_tick on the actor at the list cursor, then the cursor moves on. */
s32 script_op_list_effect_tick_next(void) {
    actor_effect_tick(&g_board_actors[g_actor_set.menu.index]);
    g_actor_set.menu.index++;
    return 1;
}

/* Script opcode: when the chosen menu entry's card number (info unk18) equals the u16 operand,
 * pushes the return position when op[4] is set and jumps by the s16 first operand; otherwise
 * skips the operands. */
extern "C" s32 script_op_branch_if_effect_flags(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 card = (u16)(op[3] << 8 | op[2]);
    Actor *actor = &g_board_actors[g_actor_set.menu.index];
    if (card == actor->info->effectFlags) {
        if (op[4] != 0) {
            g_script_data.stack[g_script_data.depth++] = op + 5;
        }
        g_script_data.pos += (s16)(op[1] << 8 | op[0]);
        return 1;
    }
    g_script_data.pos += 5;
    return 1;
}

/* Script opcode: when op[2] is the card value (info unk1C) of the actor at the menu index, pushes
 * the address after the operands and jumps by the signed offset op[0..1] (low byte first);
 * otherwise skips the three operand bytes. */
extern "C" s32 script_op_call_if_effect_counter(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    Actor *actor = &g_board_actors[g_actor_set.menu.index];

    if (op[2] == actor->info->effectCounter) {
        g_script_data.stack[g_script_data.depth++] = op + 3;
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    g_script_data.pos += 3;
    return 1;
}

/* Script opcode: sets bit 0 of the attacker's flags at D_004FE120 and stores the smaller of the
 * current actor's info 0x1A and 0x08 at D_004FE112 (members of the attack state D_004FE10C). */
extern "C" s32 script_op_effect_damage(void) {
    extern Flags8 D_004FE120;
    extern s16 D_004FE112;
    Actor *actor = &g_board_actors[g_actor_set.menu.index];
    u16 a;
    u16 b;

    a = actor->info->effectAmount;
    D_004FE120.bit0 = 1;
    b = actor->info->hp;
    if (b - a > 0) {
        D_004FE112 = a;
    } else {
        D_004FE112 = b;
    }
    return 1;
}

/* Script opcode: when the card form of actor code 0xFE's card record has type 6, takes the first
 * free board timer record (of 128), fills it from the actor (its cell, the form's unk0B_0 * 2, the
 * card id, the card record id and the power), runs board_timer_step on it, and makes the actor
 * the one entry of the list g_menu_list (menu.count 1). Returns 1. */
#ifdef NON_MATCHING
extern "C" void board_timer_step(Board *board, BoardTimer *timer);
extern "C" s32 script_op_board_timer_add_card(void) {
    s32 i = 0;
    Actor *actor = &g_board_actors[actor_resolve_code(0xFE, 0)];

    if (D_0041AB90[Actor_cardRecordId(actor)].type == 6) {
        for (i = 0; i < 0x80; i++) {
            if (!g_board->timers[i].used) {
                g_board->timers[i].used = 1;
                g_board->timers[i].cellX = actor->cur.pos.x / 10.0f;
                g_board->timers[i].cellZ = actor->cur.pos.z / 10.0f;
                g_board->timers[i].count = D_0041AB90[Actor_cardRecordId(actor)].unk0B_0 * 2;
                g_board->timers[i].card = actor->info->id;
                g_board->timers[i].record = Actor_cardRecordId(actor);
                g_board->timers[i].power = actor->power;
                break;
            }
        }
        board_timer_step(g_board, &g_board->timers[i]);
        g_menu_list.entries[0] = actor_resolve_code(0xFE, 0);
        g_actor_set.menu.count = 1;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", script_op_board_timer_add_card);
#endif

#ifdef NON_MATCHING
/* Script opcode: jumps by op[0..1] when the cursor cell g_board_marker.cell has
 * flag 0x40 and no live actor stands on it; otherwise jumps by op[2..3] past the first offset. */
extern "C" s32 script_op_jump_if_cursor_cell_free(void) {
    u8 *operand = &g_script_data.code[g_script_data.pos];
    s32 x = g_board_marker.cell.x;
    s32 z = g_board_marker.cell.z;
    Actor *actor;
    s32 i;
    BoardCell *cell = &g_board->cells[x + z * g_board->grids[g_board->gridIndex]->w];

    if (!(cell->flags & 0x40)) {
        g_script_data.pos += 2;
        g_script_data.pos += (s16)((operand[3] << 8) | operand[2]);
        return 1;
    }
    for (i = 0, actor = g_board_actors; i < 32; i++, actor++) {
        if (actor->flags & 1) {
            s32 cellZ = (s32)(actor->cur.pos.z / 10.0f);
            s32 cellX = (s32)(actor->cur.pos.x / 10.0f);
            if (cellX == x && cellZ == z) {
                g_script_data.pos += 2;
                g_script_data.pos += (s16)((operand[3] << 8) | operand[2]);
                return 1;
            }
        }
    }
    g_script_data.pos += (s16)((operand[1] << 8) | operand[0]);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", script_op_jump_if_cursor_cell_free);
#endif

/* Script opcode: when battle_effect_defeats_any holds for actor 0xFE and the list, calls the signed 16-bit
 * relative target (the return address pushed); else skips the operand. */
s32 script_op_call_if_defeats_any(void) {
    s32 index = actor_resolve_code(0xFE, 0);
    u8 *op = g_script_data.code + g_script_data.pos;
    Actor *actor = &g_board_actors[index];

    if (battle_effect_defeats_any(actor, g_menu_list.entries, g_actor_set.menu.count)) {
        u8 *ret = g_script_data.code + g_script_data.pos + 2;

        g_script_data.stack[g_script_data.depth++] = ret;
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}

extern "C" s32 script_op_jump_if_card_type(void);
/* Script opcode: a jump when the low nibble (op[0] 0) or the next byte (else) of the card
 * record of actor op[1] equals op[2]; id 0x115 is mapped to its level tier first. */
s32 script_op_jump_if_card_type(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    Actor *actor = &g_board_actors[actor_resolve_code(op[1], 0)];
    s32 value;

    if (op[0] == 0) {
        value = D_0041AB90[Actor_cardRecordId(actor)].type;
    } else {
        value = (u8)D_0041AB90[Actor_cardRecordId(actor)].sub;
    }
    if ((u8)value == op[2]) {
        g_script_data.pos += (s16)(op[4] << 8 | 3 + op[3]);
        return 1;
    }
    g_script_data.pos += 5;
    return 1;
}

/* Script opcode: when board_cursor_hit_test holds, jumps by the operand's first offset if the target
 * actor (g_board_marker.selectedActor) belongs to another owner than the current one, is not card 0x115 and stands
 * on a cell with flag 0x40 (counting D_004934E2 up); otherwise jumps by the second offset + 2. */
extern "C" s32 script_op_jump_if_target_enemy_cell(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    Actor *self = &g_board_actors[g_actor_selection.current];

    if (board_cursor_hit_test()) {
        Actor *target = &g_board_actors[g_board_marker.selectedActor];
        ActorInfo *info = target->info;

        if (self->info->owner == info->owner) {
            g_script_data.pos += (s16)((op[3] << 8) | op[2]);
            g_script_data.pos += 2;
            return 1;
        }
        if (info->id == 0x115) {
            g_script_data.pos += (s16)((op[3] << 8) | op[2]);
            g_script_data.pos += 2;
            return 1;
        }
        BoardCell *cell = &g_board->cells[(s32)(target->cur.pos.x / 10.0f) +
                                                (s32)(target->cur.pos.z / 10.0f) * g_board->grids[g_board->gridIndex]->w];

        if (cell->flags & 0x40) {
            D_004934E2++;
            g_script_data.pos += (s16)((op[1] << 8) | op[0]);
            return 1;
        }
    }
    g_script_data.pos += (s16)((op[3] << 8) | op[2]);
    g_script_data.pos += 2;
    return 1;
}

/* Script opcode: while g_actor_set.menu.unk12 is below 2, actor_list_foes_on_cells fills the list for the actor
 * 0xFE; an empty list (or unk12 2 or more) takes the signed 16-bit relative jump. */
s32 script_op_jump_unless_list_player(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 index = actor_resolve_code(0xFE, 0);
    Actor *actor = &g_board_actors[index];

    if (g_actor_set.menu.unk12 >= 2) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    actor_list_foes_on_cells(actor, g_menu_list.entries, &g_actor_set.menu.count);
    if (g_actor_set.menu.count == 0) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}

extern "C" Actor D_00500E30[];
/* Script opcode: saves the actor of operand op[0] as g_actor_selection's attacker, and the first actor of
 * a side as its target: the actor's own side's opposite (D_00500E30 for owner 1, else
 * g_board_actors), or for a card record of value 5 the reverse (D_00500E30 for owner 0). */
extern "C" s32 script_op_save_attacker_side(void) {
    Actor *actor = &g_board_actors[actor_resolve_code(g_script_data.code[g_script_data.pos], 0)];

    g_actor_selection.savedAttacker = actor;
    if (D_0041AB90[Actor_cardRecordId(actor)].sub == 5) {
        if (actor->info->owner == 0) {
            g_actor_selection.savedTarget = D_00500E30;
        } else {
            g_actor_selection.savedTarget = g_board_actors;
        }
    } else if (actor->info->owner == 1) {
        g_actor_selection.savedTarget = D_00500E30;
    } else {
        g_actor_selection.savedTarget = g_board_actors;
    }
    g_script_data.pos++;
    return 1;
}

/* A card's 4-byte entry at D_00423AC2, picked by the card record's byte 7. */
typedef struct UnkCardRange {
    /* 0x00 */ s16 value;
    /* 0x02 */ char pad02[2];
} UnkCardRange;

extern "C" {
extern UnkCardRange D_00423AC2[];
extern Actor D_00500E30[];
}

#ifdef NON_MATCHING
/* Script opcode: makes the actor of operand op[0] the attacker; when its card record's value is
 * 6, the target is the first actor of the other side (D_00500E30 for owner 1, else g_board_actors),
 * bit 0 of D_004FE120 is set and D_004FE112 gets the record's D_00423AC2 entry, negated, or the
 * target's info 0x08 less its 0x138 when the sum reaches it. */
extern "C" s32 script_op_set_attacker_card_value(void) {
    extern Flags8 D_004FE120;
    extern s16 D_004FE112;
    extern s16 D_004FE116;
    Actor *actor = &g_board_actors[actor_resolve_code(g_script_data.code[g_script_data.pos], 0)];

    g_attack.attacker = actor;
    if (D_0041AB90[Actor_cardRecordId(actor)].sub == 6) {
        Actor *target;
        CardForm *def;
        s16 range;
        u16 hp;
        u16 max;

        if (actor->info->owner == 1) {
            target = D_00500E30;
        } else {
            target = g_board_actors;
        }
        g_attack.target = target;
        def = &D_0041AB90[Actor_cardRecordId(actor)];
        range = D_00423AC2[def->unk07].value;
        D_004FE120.bit0 = 1;
        hp = target->info->hp;
        max = target->maxHp;
        if (range + hp < max) {
            D_004FE112 = -range;
            D_004FE116 = 0;
        } else {
            D_004FE112 = hp - max;
            D_004FE116 = 0;
        }
    }
    g_script_data.pos++;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", script_op_set_attacker_card_value);
#endif

extern "C" s32 board_cell_solid_at(Board *board, s32 x, s32 y);

/* Script branch: skips the 2-byte offset when board_cell_solid_at holds for the cell (g_board_marker.cell.x,
 * g_board_marker.cell.z), else jumps by it. */
extern "C" s32 script_op_jump_unless_cursor_solid(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    if (board_cell_solid_at(g_board, g_board_marker.cell.x, g_board_marker.cell.z)) {
        g_script_data.pos += 2;
        return 1;
    } else {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
}

extern "C" {
HitGrid *hit_area_init(HitGrid *area, s16 left, s16 top, s16 right, s16 bottom, u16 count);
void *func_003A5010(void *p, s32 flags);
}

/* Script opcode: with a non-zero operand, replaces the hit area at g_hit_grid with a new
 * (1, 2)-(8, 9) one; with zero, deletes it. */
extern "C" s32 script_op_hit_area_set(void) {
    if (g_script_data.code[g_script_data.pos] != 0) {
        HitGrid *area;
        void *mem;

        if (g_hit_grid != NULL) {
            func_003A5010(g_hit_grid, 1);
            g_hit_grid = NULL;
        }
        mem = operator new(0x32);
        area = (HitGrid *)mem;
        if (mem != NULL) {
            area = hit_area_init((HitGrid *)mem, 1, 2, 8, 9, 0);
        }
        g_hit_grid = area;
    } else if (g_hit_grid != NULL) {
        func_003A5010(g_hit_grid, 1);
        g_hit_grid = NULL;
    }
    g_script_data.pos++;
    return 1;
}

#ifdef NON_MATCHING
/* Script step: queues sound command 0x9030085 when the hit area g_hit_grid exists, then waits
 * (0x80) for the sound queue to empty; tests the current actor's snapped cell against the hit
 * area (hit_grid_test_point) and plays sound D_0049C030 when it is inside. Returns 1 when done. */
extern "C" s32 script_op_hit_area_test_current(void) {
    UnkActorVec4 cell;
    f32 x;
    f32 z;

    cell_snap(&cell, &g_board_actors[g_actor_selection.current].cur.pos);
    x = cell.x;
    z = cell.z;
    if (g_script_data.step == 0) {
        if (g_hit_grid != NULL) {
            snd_queue_command(0x9030085);
        }
        g_script_data.step++;
    } else {
        if (g_snd_queue_count != 0) {
            return 0x80;
        }
        hit_grid_test_point(g_hit_grid, (s16)x / 10, (s16)z / 10);
        if (g_hit_grid->hit != 0) {
            snd_channel_play_scaled(D_0049C030 << 8, 120.0f, 0x40, 0);
        }
        return 1;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", script_op_hit_area_test_current);
#endif

/* Script opcode 53: stores the 16-bit op[1..2] as value op[0] of the hit area g_hit_grid, when
 * there is one. */
extern "C" s32 script_op_hit_area_set_value(void) {
    u8 *operand = &g_script_data.code[g_script_data.pos];

    if (g_hit_grid != NULL) {
        g_hit_grid->values[operand[0]] = (operand[2] << 8) | operand[1];
    }
    g_script_data.pos += 3;
    return 1;
}

#ifdef NON_MATCHING
#include "alchemy/igMatrixStack.h"

extern "C" {
s32 ig_object_is_of_type(igObject *object, igMetaObject *meta);
u8 ray_probe_cast(igVec3f *origin, igVec3f *direction, void *node, f32 radius, s32 (*visit)(s32, s32));
s32 func_003B0DD0(s32 node, s32 geometry);
void xform_build_matrix(Actor *actor, igMatrix44f *out);
igResult func_001DB2E0(igMatrix44f *dst, const igMatrix44f *src);
}

/* The ray probe at g_ray_probe as this opcode reads it: the hit list it clears before the cast,
 * and the hit node with its world matrix the cast leaves behind. */
typedef struct UnkRayProbeHit {
    /* 0x00 */ void *hits;
    /* 0x04 */ char pad04[0x58];
    /* 0x5C */ igMatrix44f matrix;
    /* 0x9C */ igNode *node;
} UnkRayProbeHit;
extern "C" UnkRayProbeHit *g_ray_probe;

/* Script opcode: attaches every live actor standing on one of the listed stage entries to that
 * entry's node, over several frames (returns 0x80 until done). The operands are slots of
 * g_board's entrySlots, ending with 0xFF.
 * - Step 0 clears the slot index (register 0) and the actor index (register 1).
 * - Step 1 takes four actors a frame for the current slot, when entrySlots gives the slot a stage
 *   entry (with none it waits; 0xFF ends the list); on board 10 (vars.unk146) only actors on
 *   cells for which func_00366360 returns 0. It casts a ray (ray_probe_cast) at the actor's x and
 *   z from height 10 down by 20 against the entry's model, else its root node, walks from the
 *   hit up to the first igTransform, stores it at actor 0x1B8, the actor's matrix relative to
 *   the hit's world matrix at 0x178, the slot at 0x1C0 and flag 0x400, and stops the follow of
 *   the actor's entry chain. actor_attached_node_update then carries the actor.
 * - Step 2 skips the operands. script_op_actors_detach_nodes lets them go.
 * NonMatching: register colouring and one alignment nop; see docs/hard-functions.md */
extern "C" s32 script_op_actors_attach_to_entry_nodes(void) {
    u8 *op = g_script_data.code + g_script_data.pos;

    switch (g_script_data.step) {
    case 0:
        g_script_data.regs[0].w = 0;
        g_script_data.regs[1].w = 0;
        g_script_data.step++;
        break;
    case 1: {
        u32 i;
        u8 slot = op[g_script_data.regs[0].w];

        if (slot != 0xFF) {
            if (g_board->entrySlots[slot] >= 0) {
                if (g_script_data.regs[1].w < 32U) {
                    for (i = g_script_data.regs[1].w; i < g_script_data.regs[1].w + 4; i++) {
                        Actor *actor = &g_board_actors[i];
                        StageEntry *entry;
                        StageEntry *follower;
                        void *geometry;
                        igVec3f origin;
                        igVec3f direction;

                        if (!(actor->flags & 1)) {
                            continue;
                        }
                        if (g_battle_state.vars.unk146 == 10 && func_00366360(g_board->cellAt(actor->cur.pos))) {
                            continue;
                        }
                        entry = g_stage->entries[g_board->entrySlots[op[g_script_data.regs[0].w]]];
                        origin.set(actor->cur.pos.x, 10.0f, actor->cur.pos.z);
                        direction.set(0.0f, -20.0f, 0.0f);
                        g_ray_probe->hits = NULL;
                        if (entry->model) {
                            geometry = entry->model;
                        } else {
                            geometry = entry->root;
                        }
                        if (ray_probe_cast(&origin, &direction, geometry, 3.0f, func_003B0DD0)) {
                            igNode *node = g_ray_probe->node;
                            igTransform *transform = NULL;
                            igMatrix44f world;
                            igMatrix44f inverse;

                            while (node->getParentCount()) {
                                transform = igDynamicCast<igTransform>(node);
                                if (transform != NULL) {
                                    break;
                                }
                                node = node->getParent(0);
                            }
                            actor->unk1B8 = (s32)transform;
                            xform_build_matrix(actor, &world);
                            func_001DB2E0(&inverse, &g_ray_probe->matrix);
                            func_001D9B90((igMatrix44f *)actor->unk178, &world, &inverse);
                            actor->flags |= 0x400;
                            actor->unk1C0 = op[g_script_data.regs[0].w];
                            for (follower = g_stage->entries[actor->entry]->next; follower; follower = follower->next) {
                                follower->follow = NULL;
                                follower->leader = NULL;
                                follower->pose.t.flags |= 3;
                            }
                        }
                    }
                    g_script_data.regs[1].w += 4;
                } else {
                    g_script_data.regs[1].w = 0;
                    g_script_data.regs[0].w++;
                }
            }
        } else {
            g_script_data.step++;
        }
        break;
    }
    case 2:
        g_script_data.pos += g_script_data.regs[0].w + 1;
        return 1;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", script_op_actors_attach_to_entry_nodes);
#endif

#ifdef NON_MATCHING
extern "C" {
BoardGrid *board_grid_init(void *mem, u8 *data);
void board_grid_resize(BoardGrid *grid, s32 w, s32 h);
}
/* Script opcode: builds the board's second grid (board_grid_init, board_grid_resize) as large as
 * the first, and copies into it every cell of tile 0x604, as tile 0xA14. NonMatching: the copy
 * reuses the compared id where the game reads it again; see docs/hard-functions.md */
extern "C" s32 script_op_board_grid1_build(void) {
    BoardGrid *from = g_board->grids[0];
    s32 w = from->w;
    s32 h = from->h;
    void *mem = operator_new(0x58);
    BoardGrid *made = (BoardGrid *)mem;
    BoardGrid *to;
    s32 z;
    s32 x;

    if (mem != NULL) {
        made = board_grid_init(mem, 0);
    }
    g_board->grids[1] = made;
    to = g_board->grids[1];
    board_grid_resize(to, w, h);
    for (z = 0; z < h; z++) {
        for (x = 0; x < w; x++) {
            BoardCell *cell = &from->cells[x + z * from->w];

            if (cell->id == 0x604) {
                BoardCell *copy = &to->cells[x + z * to->w];

                copy->id = cell->id;
                copy->flags = cell->flags;
                copy->threatCount = cell->threatCount;
                copy->threatActor = cell->threatActor;
                copy->threatDamage = cell->threatDamage;
                copy->unk08 = cell->unk08;
                copy->unk0A = cell->unk0A;
                copy->height = cell->height;
                copy->unk0D = cell->unk0D;
                copy->bits = cell->bits;
                to->cells[x + z * to->w].id = 0xA14;
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", script_op_board_grid1_build);
#endif

#ifdef NON_MATCHING
extern "C" s32 pose_follow(Pose *pose, StageEntry *src);

/* Script opcode: for every actor in use with unk1B8 set, clears it, sets unk1C0 to -1 and drops
 * flag 0x400, moves the actor to the position of its entry's next entry and makes that chain
 * follow the entry again (pose_follow). */
extern "C" s32 script_op_actors_detach_nodes(void) {
    s32 i;

    for (i = 0; i < 32; i++) {
        Actor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && actor->unk1B8) {
            StageEntry *entry;

            actor->unk1B8 = 0;
            actor->unk1C0 = -1;
            actor->flags &= ~0x400;
            entry = g_stage->entries[actor->entry]->next;
            {
                igMatrix44f matrix(entry->sceneTransform->_m);
                igVec4f pos;

                pos.x = matrix.m[3][0];
                pos.y = matrix.m[3][1];
                pos.z = matrix.m[3][2];
                pos.w = 1.0f;
                xform_move_to(actor, &pos, 0, 0);
            }
            for (; entry; entry = entry->next) {
                entry->follow = 0;
                entry->leader = 0;
                entry->pose.t.flags |= 3;
                entry->follow = pose_follow;
                entry->leader = g_stage->entries[actor->entry];
                entry->pose.t.flags |= 3;
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", script_op_actors_detach_nodes);
#endif

extern "C" {
s32 func_00366360(BoardCell *cell);
}

/* Script opcode: marks every actor in use whose board cell func_00366360 rejects. */
extern "C" s32 script_op_actors_mask_bad_cell(void) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (g_board_actors[i].flags & 1) {
            Board *board = g_board;
            Vec4 pos;

            pos.x = g_board_actors[i].cur.pos.x;
            pos.y = g_board_actors[i].cur.pos.y;
            pos.z = g_board_actors[i].cur.pos.z;
            pos.w = g_board_actors[i].cur.pos.w;
            if (!func_00366360(&board->cells[board_cell_index_at(board, pos)])) {
                g_actor_set.mask |= 1 << i;
            }
        }
    }
    return 1;
}

#ifdef NON_MATCHING
/* Script opcode: func_0039AEE0(actor, -1) for each live actor of one side (16-31 when the operand
 * is 1, else 0-15) on a cell of id 0x820, 0x826 or 0x82D, then sound 0xA601 when any ran; see the
 * handbook for the kind-3 result quirk. */
extern "C" s32 script_op_side_tile_effects(void) {
    u8 first = 0;
    u8 last = 16;
    u8 result;
    s32 played = 0;
    s32 i;
    Actor *actor;

    if (g_script_data.code[g_script_data.pos] == 1) {
        first = last;
        last += 16;
    }
    for (i = first, actor = &g_board_actors[i]; i < last; i++, actor++) {
        if (actor->flags & 1) {
            Board *board = g_board;
            s32 id = board->cells[(s32)(actor->cur.pos.x / 10.0f) + (s32)(actor->cur.pos.z / 10.0f) * board->grids[board->gridIndex]->w].id;
            if (id == 0x820 || id == 0x826 || id == 0x82D) {
                if (actor->info->fields11b.kind != 3) {
                    result = func_0039AEE0(actor, -1);
                    played = 1;
                }
                if ((g_battle_state.vars.unk146 == 14 || g_battle_state.vars.unk146 == 20) && result == 3) {
                    g_actor_set.mask |= 1 << i;
                }
            }
        }
    }
    if (played) {
        snd_channel_play_scaled(0xA601, 120.0f, 0x40, 0);
    }
    g_script_data.pos++;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", script_op_side_tile_effects);
#endif

/* Script opcode: runs func_0039AEE0 (mode 0) on the current actor when it is live and its card
 * has bits11 bit 1 set. */
extern "C" s32 script_op_4243C0_59(void) {
    Actor *actor = &g_board_actors[g_actor_selection.current];
    if ((actor->flags & 1) && actor->info->bits11.bit1) {
        func_0039AEE0(actor, 0);
    }
    return 1;
}

/* Script opcode for one board's mechanism, unverified: when g_current_actor (live,
 * card bit 1 of 0x11) stands on board cell 0x13-0x73, the byte table D_00424500 (copied to the
 * stack) gives that cell a board entry slot; for a slot with an entry it keeps the slot in
 * D_0048FDD0, queues sound command 0x09040084 and, the first time (flag 0x180, then set), turns
 * the camera to the cell (camera_set_state 5, cam_move_target, xform_turn_to_angles_wrapped,
 * cam_set_distance by row from D_00424568). Then it plays a sound, moves the slot's entry
 * down 6.25 over 40 (xform_move_by), sets the actor's cell height to -5 and its tile to 0x325, and
 * redraws the highlights (board_highlight_show). Which board and what the entry is (a floor
 * piece that sinks) is not checked in game, so it keeps its placeholder. */
INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", script_op_4243C0_60);

/* Script opcode: walks the board's 125 entries and calls entry_chain_set_color (the colour setter of
 * board_set_color) on those over 0x303 cells whose other grid's cell is not 0x325; 10 operand
 * bytes. The exact cell test is not worked out yet. */
INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", script_op_4243C0_61);

/* NonMatching: count and the source cells swap registers, and the game's loop-end nop
 * (difference 33); see docs/hard-functions.md */
#ifdef NON_MATCHING
/* Script opcode: copies over every cell of grid 1 whose id is g_cell_id_choices's entry for the
 * operand's low nibble into the board's cells, as 0x303 when the high nibble is set. */
extern "C" s32 script_op_board_cells_from_grid1(void) {
    CellIdChoices table = g_cell_id_choices;
    BoardGrid *grid = g_board->grids[1];
    BoardCell *dst = g_board->cells;
    s32 count = grid->w * grid->h;
    u32 op = g_script_data.code[g_script_data.pos];
    BoardCell *src = grid->cells;
    s32 i;

    if (op & 0xF0) {
        for (i = 0; i < count; i++, src++, dst++) {
            if (src->id == table.ids[op & 0xF]) {
                dst->id = 0x303;
            }
        }
    } else {
        for (i = 0; i < count; i++, src++, dst++) {
            if (src->id == table.ids[op & 0xF]) {
                dst->id = src->id;
            }
        }
    }
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", script_op_board_cells_from_grid1);
#endif

#ifdef NON_MATCHING
/* NonMatching: the id compare constants are reused in the second loop (the game loads them
 * again there); see docs/hard-functions.md */
/* Script opcode: swaps the 0x32B/0x32C cells of grid 0 on the board (0x32B when the first
 * operand is set, else 0x32C); with another id in the 16-bit operand, those cells become it. */
extern "C" s32 script_op_board_tiles_32B_set(void) {
    BoardCell *src;
    BoardCell *dst;
    s32 i;
    u8 flag;
    s32 count;
    s32 id;
    BoardGrid *grid;
    u8 *op;

    op = g_script_data.code + g_script_data.pos;
    flag = op[0];
    id = (u16)((op[2] << 8) | op[1]);
    grid = g_board->grids[0];
    dst = g_board->cells;
    count = grid->w * grid->h;
    src = grid->cells;

    if (id == 0x32B || id == 0x32C) {
        for (i = 0; i < count; i++, src++, dst++) {
            if (flag) {
                if (src->id == 0x32B) {
                    dst->id = 0x32B;
                }
            } else {
                if (src->id == 0x32C) {
                    dst->id = 0x32C;
                }
            }
        }
    } else {
        for (i = 0; i < count; i++, src++, dst++) {
            if (flag) {
                if (src->id == 0x32B) {
                    dst->id = id;
                }
            } else {
                if (src->id == 0x32C) {
                    dst->id = id;
                }
            }
        }
    }
    g_script_data.pos += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", script_op_board_tiles_32B_set);
#endif

extern "C" {
void actor_set_card(Actor *actor, u16 id, s32 mode);
void board_cells_keep_flags(Board *board, s32 mask);
void scene_attrset_add_node(void *scene, s32 kind, igObject *object);
igRef<igObject> board_move_highlight_build(Board *board, s32 mask, s32 unused, s32 texId, u32 blendFlags, f32 heightOffset);
igRef<igObject> board_attack_highlight_build(Board *board, s32 mask, s32 unused, s32 texId, u32 blendFlags, f32 heightOffset);
}
/* Script opcode: the actor in the list slot at the cursor takes owner slot / 16 and the level and
 * card of g_battle_state.cards[slot]; then the board view is switched on (flag 0x100000) and
 * the two board objects refC0 and refB8 are built and added to g_scene (kind 9). */
extern "C" s32 script_op_list_actor_load_card(void) {
    s32 slot = g_menu_list.entries[g_actor_set.menu.index];
    Actor *actor = &g_board_actors[slot];

    actor->info->owner = slot / 16;

    actor->info->level = g_battle_state.cards[(u8)slot].word.level;
    actor_set_card(actor, g_battle_state.cards[(u8)slot].word.id, 1);
    if (g_battle_state.cards[(u8)slot].word.id == 0x115) {
        actor->info->bits10.bit3 = 0;
    } else {
        actor->info->bits10.bit3 = 1;
    }
    board_set_flags(g_board, 0x100000, 1);
    board_cells_keep_flags(g_board, 0xFFEE);
    g_board->moveRangeHighlight = board_move_highlight_build(g_board, 1, 0, -1, 0x20000000, 0.1f);
    scene_attrset_add_node(g_scene, 9, g_board->moveRangeHighlight);
    g_board->attackRangeHighlight = board_attack_highlight_build(g_board, 0x10, 0, -1, 0x20000000, 0.1f);
    scene_attrset_add_node(g_scene, 9, g_board->attackRangeHighlight);
    return 1;
}
extern "C" {
void scene_attrset_remove_node(void *scene, s32 kind, igObject *object);
}

#ifdef NON_MATCHING
/* Script opcode: resets the board view (board_set_flags mode 0x100000), then hands the board's
 * two counted objects at 0xC0 and 0xB8 to scene_attrset_remove_node (kind 9) and drops them. */
extern "C" s32 script_op_board_overlays_remove(void) {
    Board *board;

    board_set_flags(g_board, 0x100000, 0);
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
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", script_op_board_overlays_remove);
#endif

#ifdef NON_MATCHING
/* Script opcode: sets or clears bit 6 of unk0E in every board cell of the rectangle
 * (op[0], op[1])-(op[2], op[3]) by op[4] (hard-functions.md: 2.3 hoists the mask and the
 * shifted bit out of the loop, the game does not). */
extern "C" s32 script_op_board_rect_block(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 right = op[2];
    u8 bottom = op[3];
    u8 on = op[4];
    s32 y = op[1];
    u8 left = op[0];
    s32 x;

    for (; y <= bottom; y++) {
        for (x = left; x <= right; x++) {
            BoardCell *cell = &g_board->cells[x + y * g_board->grids[g_board->gridIndex]->w];
            cell->bits.blocked = on & 1;
        }
    }
    g_script_data.pos += 5;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", script_op_board_rect_block);
#endif

extern "C" s32 script_op_nop_4243C0_67(void) {
    return 1;
}

extern "C" s32 script_op_nop_4243C0_68(void) {
    return 1;
}
