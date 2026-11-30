/* Script opcodes of two step tables: handlers 15 to 47 of jtbl_00459650 (tests on the placed
 * actors and their cells, jumps, and many that only return 1), then func_0038C100, which calls
 * the handler of jtbl_00459710 picked by g_script_subop, and that table's handlers 0 to 29
 * (docs/game-engine.md, "Event scripts"). */
#include "common.h"
#include "game/script.h"
#include "game/actor.h"
#include "game/shop.h"
#include "game/battle.h"
#include "game/board.h"

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

extern "C" {

/* Handlers of func_0038C100, one per state. */
extern s32 (*jtbl_00459710[])(void);

s32 script_op_actors_unmask_sides(void);
s32 func_0038C100(void);
/* return-1 stubs */
s32 script_op_nop_459650_21(void);
s32 script_op_nop_459650_22(void);
s32 script_op_nop_459650_23(void);
s32 script_op_nop_459650_24(void);
s32 script_op_nop_459650_25(void);
s32 script_op_nop_459650_26(void);
s32 script_op_nop_459650_27(void);
s32 script_op_nop_459650_28(void);
s32 script_op_nop_459650_29(void);
s32 script_op_nop_459650_30(void);
s32 script_op_nop_459650_31(void);
s32 script_op_nop_459650_35(void);
s32 script_op_nop_459650_36(void);
s32 script_op_nop_459650_37(void);
s32 script_op_nop_459650_38(void);
s32 script_op_nop_459650_39(void);
s32 script_op_nop_459650_40(void);
s32 script_op_nop_459650_41(void);
s32 script_op_nop_459650_42(void);
s32 script_op_nop_459650_43(void);
s32 script_op_nop_459650_44(void);
s32 script_op_nop_459650_45(void);
s32 script_op_nop_459650_46(void);
s32 script_op_nop_459650_47(void);
s32 script_op_nop_459710_0(void);
s32 script_op_nop_459710_2(void);
s32 script_op_nop_459710_3(void);
s32 script_op_nop_459710_4(void);
s32 script_op_nop_459710_5(void);
s32 script_op_nop_459710_6(void);
s32 script_op_nop_459710_7(void);
s32 script_op_nop_459710_8(void);
s32 script_op_nop_459710_9(void);
s32 script_op_nop_459710_10(void);
s32 script_op_nop_459710_11(void);
s32 script_op_nop_459710_12(void);
s32 script_op_nop_459710_13(void);
s32 script_op_nop_459710_14(void);
s32 script_op_nop_459710_15(void);
s32 script_op_nop_459710_16(void);
s32 script_op_nop_459710_17(void);
s32 script_op_nop_459710_18(void);
s32 script_op_nop_459710_19(void);
s32 script_op_nop_459710_20(void);
s32 script_op_nop_459710_21(void);
s32 script_op_nop_459710_22(void);
s32 script_op_nop_459710_23(void);
s32 script_op_nop_459710_24(void);
s32 script_op_nop_459710_25(void);
s32 script_op_nop_459710_26(void);
s32 script_op_nop_459710_27(void);
s32 script_op_nop_459710_28(void);
s32 script_op_nop_459710_29(void);
void actor_mask_sides(void *obj, s32 value, s32 arg2);
s32 script_op_side_actor_list_sort(void);
/* The actor sort of game_3D6B00 (sort_alloc opens it for count entries). */
void sort_alloc(u16 count);
void sort_add(u16 id, s32 key0, s32 key1, s32 key2);
void sort_run(s32 a, s32 b, s32 c);
void sort_read_u8(u8 *out);
void sort_read_u16(u16 *out);
void sort_free(void);
void actor_set_card(ActorBase *actor, s32 id, s32 mode);
u16 actor_card_price(Actor *actor);
void *__ct__9ActorBaseFv(u8 *object);
IntList *__ct__7IntListFv(void *list);
IntList *__dt__7IntListFv(void *list, s32 flags);

}

/* Script opcode: jumps by the signed 16-bit offset read from the script (low byte first) when
 * the current actor is a leader (actor 0 or 16) whose bit is set in g_actor_set.mask; otherwise
 * steps over the offset. */
extern "C" s32 script_op_jump_if_leader_masked(void) {
    u8 *p = &g_script_data.code[g_script_data.pos];

    if ((g_actor_set.mask & 1) && g_actor_selection.current == 0) {
        g_script_data.pos += (s16)((p[1] << 8) | p[0]);
        return 1;
    }
    if ((g_actor_set.mask & 0x10000) && g_actor_selection.current == 16) {
        g_script_data.pos += (s16)((p[1] << 8) | p[0]);
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}

/* Sets in g_actor_set.mask the bits of the actors in use whose side bit is in op[0]
 * (actor_mask_sides). */
extern "C" s32 script_op_actors_mask_sides(void) {
    actor_mask_sides(&g_actor_set, g_script_data.code[g_script_data.pos], 1);
    g_script_data.pos++;
    return 1;
}

/* Clears in g_actor_set.mask the bits of the actors whose side bit is in op[0] (actor_mask_sides). */
s32 script_op_actors_unmask_sides(void) {
    actor_mask_sides(&g_actor_set.mask, g_script_data.code[g_script_data.pos], 0);
    g_script_data.pos++;
    return 1;
}

/* Script opcode: sets bit i of g_actor_set for each placed actor i whose cell has the id read
 * from the script (two bytes, low first). */
extern "C" s32 script_op_actors_mask_cell_id(void) {
    Actor *actor = g_board_actors;
    s32 i;
    u8 *p = &g_script_data.code[g_script_data.pos];
    Board *board = g_board;
    s32 id = (u16)((p[1] << 8) | p[0]);
    BoardCell *cells = board->cells;
    s32 w = board->grids[board->gridIndex]->w;

    for (i = 0; i < 32; i++, actor++) {
        if (actor->flags & 1) {
            if ((&cells[(s32)(actor->cur.pos.z / 10.0f) * w])[(s32)(actor->cur.pos.x / 10.0f)].id == (u16)id) {
                g_actor_set.mask |= 1 << i;
            }
        }
    }
    g_script_data.pos += 2;
    return 1;
}

/* Sets bit i of g_actor_set for each placed actor i whose cell is not blocked. */
extern "C" s32 script_op_actors_mask_unblocked_cell(void) {
    Actor *actor = g_board_actors;
    s32 i;
    Board *board = g_board;
    BoardCell *cells = board->cells;
    s32 w = board->grids[board->gridIndex]->w;

    for (i = 0; i < 32; i++, actor++) {
        if (actor->flags & 1) {
            if (!(&cells[(s32)(actor->cur.pos.z / 10.0f) * w])[(s32)(actor->cur.pos.x / 10.0f)].bits.blocked) {
                g_actor_set.mask |= 1 << i;
            }
        }
    }
    return 1;
}

/* Script opcode: jumps by the two-byte offset after its first byte when that byte is the
 * owner of the selected actor's card, else steps over the three bytes. */
extern "C" s32 script_op_jump_if_selected_owner(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 slot = actor_resolve_code(g_actor_selection.selected, 0);

    if (op[0] == g_board_actors[slot].info->owner) {
        g_script_data.pos += (u16)((op[2] << 8) | op[1]);
        g_script_data.pos++;
        return 1;
    }
    g_script_data.pos += 3;
    return 1;
}

s32 script_op_nop_459650_21(void) {
    return 1;
}

s32 script_op_nop_459650_22(void) {
    return 1;
}

s32 script_op_nop_459650_23(void) {
    return 1;
}

s32 script_op_nop_459650_24(void) {
    return 1;
}

s32 script_op_nop_459650_25(void) {
    return 1;
}

s32 script_op_nop_459650_26(void) {
    return 1;
}

s32 script_op_nop_459650_27(void) {
    return 1;
}

s32 script_op_nop_459650_28(void) {
    return 1;
}

s32 script_op_nop_459650_29(void) {
    return 1;
}

s32 script_op_nop_459650_30(void) {
    return 1;
}

s32 script_op_nop_459650_31(void) {
    return 1;
}

/* Script opcode: sorts the placed actors of the side whose turn it is (16 slots each) into the
 * list g_menu_list and stores their count as the menu's.
 * - op[0] 0 first rewinds the menu and resets the sort key D_004934ED, and afterwards selects the
 *   list's first actor.
 * - The key picks the sort value: 0 level, 1 element (8 minus it), 2 maximum HP, 3 and up cost;
 *   card 0x115 sorts in its own group (sort_add's second value). */
s32 script_op_side_actor_list_sort(void) {
    u8 *p = &g_script_data.code[g_script_data.pos];
    u8 i;
    u8 start;
    u8 end;
    u8 count;
    Actor *actor;

    if (*p == 0) {
        g_actor_set.menu.index = 0;
        g_actor_set.menu.unk04 = 0;
        D_004934ED.value = 0;
    }
    start = 0;
    end = 16;
    if (g_battle_state.vars.side) {
        start = end;
        end += 16;
    }
    sort_alloc(32);
    count = 0;
    actor = &g_board_actors[start];
    for (i = start; i < end; i++, actor++) {
        if (actor->flags & 1) {
            ActorInfo *info = actor->info;
            s32 id = info->id;
            s32 special;

            count++;
            special = id == 0x115 ? 1 : 0;
            switch (D_004934ED.value) {
            case 0:
                sort_add(i, special, info->level, id);
                break;
            case 1:
                sort_add(i, special, 8 - actor->element, id);
                break;
            case 2:
                sort_add(i, special, actor->maxHp, id);
                break;
            case 3:
            default:
                sort_add(i, special, (u16)actor->cost, id);
                break;
            }
        }
    }
    sort_run(1, 1, 0);
    sort_read_u8(g_menu_list.entries);
    sort_free();
    if (*p == 0) {
        g_actor_selection.current = g_menu_list.entries[g_actor_set.menu.index];
    }
    g_actor_set.menu.count = count;
    g_script_data.pos++;
    return 1;
}

#ifdef NON_MATCHING
typedef struct UnkCardListItem {
    /* 0x0 */ u16 id;
    /* 0x2 */ char pad2[4];
} UnkCardListItem;
extern "C" {
extern UnkCardListItem *g_shop_card_list;
void actor_set_card(ActorBase *actor, s32 id, s32 arg2);
void sort_run(s32 a, s32 b, s32 c);
void sort_read_u8(u8 *order);
void sort_free(void);
}
/* Script opcode: sorts the g_actor_set.menu.count cards of the list g_shop_card_list by a key of the
 * side op[0]'s sort mode (0xFF: mode 0): modes 0-7 rank the card's 0x136 byte from that mode,
 * 8 to 12 pick a stat; writes the order to g_menu_list and resets the menu position. */
extern "C" s32 script_op_shop_card_list_sort(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    TempActor temp;
    u8 mode;
    s32 i;

    if (op[0] == 0xFF) {
        mode = 0;
    } else {
        mode = g_battle_mgr->menus[op[0]]->cursor;
    }
    temp.info = &temp.infoData;
    sort_alloc(g_actor_set.menu.count);
    for (i = 0; i < g_actor_set.menu.count; i++) {
        u16 id = g_shop_card_list[i].id;

        temp.info->id = id;
        temp.info->level = 1;
        temp.info->exp = 0;
        temp.info->owner = 0;
        temp.info->bits10.bit3 = 0;
        actor_set_card(&temp, id, 1);
        if (mode < 8) {
            sort_add(i, 8 - (temp.element + 8 - mode) % 8, temp.value, id);
        } else {
            switch (mode) {
            case 8:
                sort_add(i, temp.value, id, 0);
                break;
            case 9:
                sort_add(i, temp.cost, temp.value, id);
                break;
            case 10:
                sort_add(i, temp.unk14A, temp.value, id);
                break;
            case 11:
                sort_add(i, temp.unk14C, temp.value, id);
                break;
            case 12:
            default:
                sort_add(i, temp.unk13E, temp.value, id);
                break;
            }
        }
    }
    g_actor_set.menu.index = 0;
    g_actor_set.menu.unk04 = 0;
    sort_run(1, 0, 0);
    sort_read_u8(g_menu_list.entries);
    sort_free();
    g_script_data.pos++;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_38B320", script_op_shop_card_list_sort);
#endif

/* Script opcode: sorts the part list g_part_list (u16 part numbers, card = part / 5; count
 * D_004934D6) by the sort mode of side op[0] as script_op_shop_card_list_sort sorts g_shop_card_list, and
 * writes the order back into g_part_list (sort_read_u16). Returns 1.
 * - Each part becomes a stack actor of its card (actor_set_card, mode 1), its info bytes 6 and
 *   5 taken from the part record's bits 1-7 and 8-11 (BattlePart at g_battle_state + 0xF08).
 * - Keys after the part: modes 0-7 the 0x136 rank from the mode, then actor_card_price and the
 *   card; mode 8 the price and the card; 9-11 the stats 0x140, 0x14A, 0x14C and 12 and above 0x13E,
 *   each then the price and the card.
 * - The list position (D_004934D2, D_004934D4) resets. */
#ifdef NON_MATCHING
extern "C" s32 script_op_part_list_sort(void) {
    u8 *op;
    UnkTempActor temp;
    Actor *actor;
    s32 i;
    u8 mode;

    op = g_script_data.code + g_script_data.pos;
    __ct__9ActorBaseFv((u8 *)&temp);
    __ct__7IntListFv(temp.list);
    actor = (Actor *)&temp;
    if (op[0] == 0xFF) {
        mode = 0;
    } else {
        mode = g_battle_mgr->menus[op[0]]->cursor;
    }
    actor->info = &temp.infoData;
    sort_alloc(g_actor_set.menu.count);
    for (i = 0; i < g_actor_set.menu.count; i++) {
        s32 part;
        s32 card;
        BattlePart *rec;

        part = g_part_list[i];
        card = part / 5;
        rec = &g_battle_state.parts[part];

        actor->info->id = card;
        actor->info->level = rec->unk0_8;
        actor->info->exp = rec->unk0_1;
        actor->info->owner = 0;
        actor->info->bits10.bit3 = 0;
        actor_set_card(actor, card, 1);
        if (mode < 8) {
            sort_add(part, 8 - (actor->element + 8 - mode) % 8, actor_card_price(actor), card);
        } else {
            switch (mode) {
            case 8:
                sort_add(part, actor_card_price(actor), card, 0);
                break;
            case 9:
                sort_add(part, (u16)actor->cost, actor_card_price(actor), card);
                break;
            case 10:
                sort_add(part, actor->unk14A, actor_card_price(actor), card);
                break;
            case 11:
                sort_add(part, actor->unk14C, actor_card_price(actor), card);
                break;
            default:
            case 12:
                sort_add(part, actor->unk13E, actor_card_price(actor), card);
                break;
            }
        }
    }
    g_actor_set.menu.index = 0;
    g_actor_set.menu.unk04 = 0;
    sort_run(1, 0, 0);
    sort_read_u16(g_part_list);
    sort_free();
    g_script_data.pos++;
    __dt__7IntListFv(temp.list, -1);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_38B320", script_op_part_list_sort);
#endif

s32 script_op_nop_459650_35(void) {
    return 1;
}

s32 script_op_nop_459650_36(void) {
    return 1;
}

s32 script_op_nop_459650_37(void) {
    return 1;
}

s32 script_op_nop_459650_38(void) {
    return 1;
}

s32 script_op_nop_459650_39(void) {
    return 1;
}

s32 script_op_nop_459650_40(void) {
    return 1;
}

s32 script_op_nop_459650_41(void) {
    return 1;
}

s32 script_op_nop_459650_42(void) {
    return 1;
}

s32 script_op_nop_459650_43(void) {
    return 1;
}

s32 script_op_nop_459650_44(void) {
    return 1;
}

s32 script_op_nop_459650_45(void) {
    return 1;
}

s32 script_op_nop_459650_46(void) {
    return 1;
}

s32 script_op_nop_459650_47(void) {
    return 1;
}

s32 func_0038C100(void) {
    return jtbl_00459710[g_script_data.args[0]]();
}

s32 script_op_nop_459710_0(void) {
    return 1;
}

/* Script opcode: steps the list sort key D_004934ED (the key script_op_side_actor_list_sort sorts
 * by) up (op[0] == 0) or down, wrapping within op[1] values; script_op_list_sort_key_step with
 * the count as an operand. */
extern "C" s32 script_op_list_sort_key_cycle(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 next;

    if (op[0] == 0) {
        next = (u8)D_004934ED.value + 1;
        if (next < op[1]) {
            D_004934ED.value = next;
        } else {
            D_004934ED.value = 0;
        }
    } else {
        next = (u8)D_004934ED.value;
        if (next > 0) {
            D_004934ED.value = next - 1;
        } else {
            D_004934ED.value = op[1] - 1;
        }
    }
    g_script_data.pos += 2;
    return 1;
}

s32 script_op_nop_459710_2(void) {
    return 1;
}

s32 script_op_nop_459710_3(void) {
    return 1;
}

s32 script_op_nop_459710_4(void) {
    return 1;
}

s32 script_op_nop_459710_5(void) {
    return 1;
}

s32 script_op_nop_459710_6(void) {
    return 1;
}

s32 script_op_nop_459710_7(void) {
    return 1;
}

s32 script_op_nop_459710_8(void) {
    return 1;
}

s32 script_op_nop_459710_9(void) {
    return 1;
}

s32 script_op_nop_459710_10(void) {
    return 1;
}

s32 script_op_nop_459710_11(void) {
    return 1;
}

s32 script_op_nop_459710_12(void) {
    return 1;
}

s32 script_op_nop_459710_13(void) {
    return 1;
}

s32 script_op_nop_459710_14(void) {
    return 1;
}

s32 script_op_nop_459710_15(void) {
    return 1;
}

s32 script_op_nop_459710_16(void) {
    return 1;
}

s32 script_op_nop_459710_17(void) {
    return 1;
}

s32 script_op_nop_459710_18(void) {
    return 1;
}

s32 script_op_nop_459710_19(void) {
    return 1;
}

s32 script_op_nop_459710_20(void) {
    return 1;
}

s32 script_op_nop_459710_21(void) {
    return 1;
}

s32 script_op_nop_459710_22(void) {
    return 1;
}

s32 script_op_nop_459710_23(void) {
    return 1;
}

s32 script_op_nop_459710_24(void) {
    return 1;
}

s32 script_op_nop_459710_25(void) {
    return 1;
}

s32 script_op_nop_459710_26(void) {
    return 1;
}

s32 script_op_nop_459710_27(void) {
    return 1;
}

s32 script_op_nop_459710_28(void) {
    return 1;
}

s32 script_op_nop_459710_29(void) {
    return 1;
}
