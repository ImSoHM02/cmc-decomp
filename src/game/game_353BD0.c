#include "common.h"
#include "game/message.h"
#include "game/shop.h"
#include "game/battle.h"
#include "game/actor.h"
#include "game/script.h"
#include "game/card.h"
#include "game/flags.h"

/* Script command handlers of the table at g_battle_screen_ops (docs/units.md): each builds the command
 * packet or the text of a battle screen in its two byte streams and returns 1. This unit has the
 * side's part counts and part status lines, the ring texts, the settings marks, a four-row number
 * menu, battle item status and the attack preview with its stat-difference lines.
 *
 * Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

extern "C" {
extern u8 D_00416CD0[];
extern u8 D_00416CD8[];
extern u8 D_00416CE0[];
extern u8 D_00416CE8[];
extern u8 D_00416CF0[];
extern u8 D_00416CF8[];
extern u8 D_00416D00[];
extern u8 D_00416D08[];
extern u8 D_00416D10[];
extern u8 D_00416D18[];
extern u8 g_battle_player;
/* Message functions declared per unit (game/message.h says why); the definitions take s32. */
u8 *msg_get(MsgTable *table, s32 group, s32 n, s32 *size);
/* View: game_30A050 defines it with an s32 value. */
void msg_buf_put_u16(MsgBuf *buf, u16 value);

extern u8 *g_shop_card_list;
extern Flags8 g_settings;
extern u8 D_0042416A[];
extern u16 g_ai_weight_none;
extern u16 g_ai_weight_attack;
extern u16 g_ai_weight_walk;
extern u16 g_ai_weight_effect;
void actor_set_card(Actor *actor, s32 id, s32 mode);
void actor_add_tile_bonus(Actor *actor, u8 id, s32 setElement);
s32 script_op_current_actor_stat_diff(MsgBuf *pkt);
s32 script_op_target_stat_diff(MsgBuf *pkt);
s32 script_op_attack_preview(MsgBuf *pkt);
extern u8 D_00424268[];
extern u8 g_element_glyph[];
extern u8 D_00424260[];
extern u8 D_00416CB0[];
extern u8 D_00505220;
extern u16 D_00504076;
extern u16 D_00504078;
extern s32 D_00504080;
extern u16 D_00504088;
/* g_battle_state.players[0].unk11 under its split name: script_op_side_colour_name adds a
 * premultiplied side to it, and the field spelling folds 0x8D9 into the load instead. */
extern u8 g_player_element[];

s32 script_op_selected_choice_element(MsgBuf *pkt);
s32 script_op_side_part_counts(MsgBuf *pkt);
s32 script_op_element_glyph_ring(MsgBuf *pkt);
s32 script_op_settings_marks(MsgBuf *pkt);
s32 limits_menu_row_value_limit(MsgBuf *pkt);
s32 script_op_ai_tuning_text(MsgBuf *pkt, MsgBuf *text);
s32 func_00353C30(MsgBuf *pkt);
s32 script_op_side_player_name(MsgBuf *pkt, MsgBuf *text);
s32 func_00353E80(MsgBuf *pkt);
s32 func_00354F90(MsgBuf *pkt);
s32 func_00355020(MsgBuf *pkt);
s32 func_00356930(MsgBuf *pkt);
s32 script_op_side_colour_name(MsgBuf *pkt, MsgBuf *text);
void shop_put_cursor(MsgBuf *pkt, s32 which);
void shop_put_arrows(MsgBuf *pkt, s32 which, s32 value);
s32 limits_menu_row_points_bound(MsgBuf *pkt);
s32 limits_menu_row_card_limit(MsgBuf *pkt);
s32 func_00357950(MsgBuf *pkt);
s32 func_00357BF0(MsgBuf *pkt);
s32 func_00357C50(MsgBuf *pkt, MsgBuf *text);
s32 func_00357CE0(MsgBuf *pkt, MsgBuf *text);
s32 func_00358160(MsgBuf *pkt);
s32 func_00358AD0(MsgBuf *pkt);
s32 func_003597E0(MsgBuf *pkt);
s32 script_op_element_relation(MsgBuf *pkt);
s32 script_op_element_relation_reverse(MsgBuf *pkt);
 s32 script_op_part_list_page(MsgBuf *pkt);  s32 script_op_part_list_status(MsgBuf *pkt);
s32 script_op_ring_text(MsgBuf *pkt); s32 script_op_battle_item_status(MsgBuf *pkt); s32 script_op_slot_row_first_half(MsgBuf *pkt); s32 script_op_slot_row_second_half(MsgBuf *pkt);
 s32 script_op_ring_text_ids(MsgBuf *pkt); s32 script_op_ring_text_ids_two_before(MsgBuf *pkt); s32 script_op_nop_417200_108(void);
s32 func_003569F0(void); s32 script_op_nop_417200_111(void);  s32 script_op_nop_417200_116(void);
s32 func_00357A50(MsgBuf *pkt);  s32 script_op_nop_417200_122(void); s32 script_op_nop_417200_123(void);
s32 script_op_nop_417200_124(void); s32 script_op_nop_417200_125(void); s32 script_op_nop_417200_126(void); s32 script_op_song_list_text(MsgBuf *pkt);
s32 script_op_side_part_list_window(MsgBuf *pkt); s32 script_op_status_preview_side_part(MsgBuf *pkt); s32 script_op_part_count_percent(MsgBuf *pkt, MsgBuf *num); s32 script_op_part_list_full(void);
s32 func_00359380(MsgBuf *pkt, MsgBuf *text, u8 *flag); s32 script_op_nop_417200_136(void); s32 script_op_nop_417200_137(void); s32 script_op_nop_417200_138(void);
s32 script_op_nop_417200_139(void); s32 script_op_nop_417200_140(void); s32 script_op_nop_417200_141(void); s32 script_op_nop_417200_142(void);
s32 script_op_nop_417200_143(void);   
s32 script_op_nop_417200_149(void); s32 script_op_nop_417200_150(void); s32 script_op_nop_417200_151(void);

}

/* Writes the element of the element choice entry under the cursor: the low byte of its
 * g_shop_card_list id less 0x11C, the value script_op_element_choice_apply puts in
 * g_player_element when that entry is chosen. Returns 1. */
s32 script_op_selected_choice_element(MsgBuf *pkt) {
    s32 code = (s8)g_shop_card_list[g_menu_list.entries[g_actor_set.menu.index] * 6];
    pkt->data[pkt->writePos++] = code - 0x11C;
    return 1;
}

/* Writes 6 for side 0 (g_battle_state.vars.side), 7 for side 1. Returns 1. */
s32 func_00353C30(MsgBuf *pkt) {
    if (g_battle_state.vars.side == 0) {
        pkt->data[pkt->writePos++] = 6;
    } else {
        pkt->data[pkt->writePos++] = 7;
    }
    return 1;
}

/* The part counts of player vars.side (g_part_counts): the slotted and the free totals, then for each of
 * the eight elements its slotted and free count, then the player's two colour glyphs (g_element_glyph
 * and D_00424268 of g_battle_state.players[side].unk11). Returns 1. */
s32 script_op_side_part_counts(MsgBuf *pkt) {
    s32 i;
    u8 who;

    who = g_battle_state.vars.side;
    msg_buf_put_digits(pkt, g_part_counts->slottedTotal, 3);
    msg_buf_put_digits(pkt, g_part_counts->freeTotal, 4);
    for (i = 0; i < 8; i++) {
        msg_buf_put_digits(pkt, g_part_counts->slotted[i], 3);
        msg_buf_put_digits(pkt, g_part_counts->free[i], 3);
    }
    {
        u8 *rec;

        rec = g_player_element + who * 0x54;
        pkt->data[pkt->writePos++] = g_element_glyph[*rec];
        pkt->data[pkt->writePos++] = D_00424268[*rec];
    }
    return 1;
}

/* The name of player vars.side (g_battle_state + 0x8A0 + 0x54 * side) as text after command 0x3F when
 * switch 0x445 is 2, else the halfword 1. Returns 1. */
s32 script_op_side_player_name(MsgBuf *pkt, MsgBuf *text) {
    u8 who = g_battle_state.vars.side;
    if (flag_get_number(0x445, 2) == 2) {
        msg_buf_put_u16(pkt, 0x3F);
        msg_buf_put_text(text, (u8 *)&g_battle_state + who * 0x54 + 0x8A0);
        text->data[text->writePos++] = 0x1F;
    } else {
        msg_buf_put_u16(pkt, 1);
    }
    return 1;
}

/* Writes 0xD for side 0 (g_battle_state.vars.side), 0xE for side 1. Returns 1. */
s32 func_00353E80(MsgBuf *pkt) {
    if (g_battle_state.vars.side == 0) {
        pkt->data[pkt->writePos++] = 0xD;
    } else {
        pkt->data[pkt->writePos++] = 0xE;
    }
    return 1;
}

/* Message text (entry 95 of the 0x417200 table) of one page of 30 entries of g_part_list, the page
 * that holds the list cursor (g_actor_set.menu.index). Returns 1.
 * - A frame of 17 glyphs that alternate the colours menu value 0 + 0x28 and + 0x30.
 * - Each entry below the list's count whose part record (g_battle_state parts[], bit 0
 *   present) is set as the glyph pair of its card (part / 5: % 56, / 56 + 0x14), else 0x1B 3; the
 *   gap 0xF0 3 goes before the cursor's entry and after the others.
 * - The page number (from 1) and the page count (count + 29) / 30, each plus 0xE, then 0x22,
 *   or 0x23 when g_battle_player is set.
 * NonMatching: register colouring; see docs/hard-functions.md */
#ifdef NON_MATCHING
s32 script_op_part_list_page(MsgBuf *pkt) {
    u8 colour = g_actor_set.menu.values[0];
    u8 who = g_battle_player;
    s8 dark = colour + 0x28;
    s8 light = colour + 0x30;
    s32 i;
    s32 index;

    pkt->data[pkt->writePos++] = dark;
    pkt->data[pkt->writePos++] = light;
    pkt->data[pkt->writePos++] = dark;
    pkt->data[pkt->writePos++] = light;
    pkt->data[pkt->writePos++] = dark;
    pkt->data[pkt->writePos++] = light;
    pkt->data[pkt->writePos++] = dark;
    pkt->data[pkt->writePos++] = light;
    pkt->data[pkt->writePos++] = dark;
    pkt->data[pkt->writePos++] = light;
    pkt->data[pkt->writePos++] = dark;
    pkt->data[pkt->writePos++] = light;
    pkt->data[pkt->writePos++] = dark;
    pkt->data[pkt->writePos++] = light;
    pkt->data[pkt->writePos++] = dark;
    pkt->data[pkt->writePos++] = light;
    pkt->data[pkt->writePos++] = dark;
    index = g_actor_set.menu.index / 30 * 30;
    for (i = 0; i < 30; i++, index++) {
        s32 part;

        if (index == g_actor_set.menu.index) {
            pkt->data[pkt->writePos++] = 0xF0;
            pkt->data[pkt->writePos++] = 3;
        }
        part = g_part_list[index];
        if (index < g_actor_set.menu.count && part != 0xFFFF) {
            if (g_battle_state.parts[part].present) {
                s32 card = part / 5;

                pkt->data[pkt->writePos++] = card % 56;
                pkt->data[pkt->writePos++] = card / 56 + 0x14;
            } else {
                pkt->data[pkt->writePos++] = 0x1B;
                pkt->data[pkt->writePos++] = 3;
            }
        } else {
            pkt->data[pkt->writePos++] = 0x1B;
            pkt->data[pkt->writePos++] = 3;
        }
        if (index != g_actor_set.menu.index) {
            pkt->data[pkt->writePos++] = 0xF0;
            pkt->data[pkt->writePos++] = 3;
        }
    }
    pkt->data[pkt->writePos++] = index / 30 + 0xE;
    pkt->data[pkt->writePos++] = (g_actor_set.menu.count + 29) / 30 + 0xE;
    if (who == 0) {
        pkt->data[pkt->writePos++] = 0x22;
    } else {
        pkt->data[pkt->writePos++] = 0x23;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_353BD0", script_op_part_list_page);
#endif

/* Five element glyphs centred on the element in menu value 0 (from two before to two after, wrapping over
 * the eight elements), then 0x1E for side 0 (vars.side) or 0x1F. Returns 1. */
#ifdef NON_MATCHING
s32 script_op_element_glyph_ring(MsgBuf *pkt) {
    s32 i;
    u8 pos = (g_actor_set.menu.values[0] + 6) % 8;
    for (i = 0; i < 5; i++) {
        pos &= 7;
        pkt->data[pkt->writePos++] = g_element_glyph[pos];
        pos++;
    }
    if (g_battle_state.vars.side == 0) {
        pkt->data[pkt->writePos++] = 0x1E;
    } else {
        pkt->data[pkt->writePos++] = 0x1F;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_353BD0", script_op_element_glyph_ring);
#endif

extern "C" {
extern u8 D_00424270[];
extern u8 D_00424280[];
extern s8 D_004215D0[];
extern s8 D_004215F0[];
void *__ct__9ActorBaseFv(u8 *object);
IntList *__ct__7IntListFv(void *list);
IntList *__dt__7IntListFv(void *list, s32 flags);
}

#ifdef NON_MATCHING
/* Message text for the part at the list cursor, g_part_list[g_actor_set.menu.index]: the side mark
 * (0x9D/0x9E by g_battle_player), then from a stack actor made of that part's card (actor_set_card
 * with its level and exp, owner g_battle_player) its number (id / 5 + 30, escaped with 0xF1/0xF2
 * above 0x80/0x100), its element glyph and D_00424268 letter, level, exp (blank from level 9),
 * four stats, cost, and for its move and attack patterns a D_00424280 letter and a two-digit
 * number (D_004215D0, D_004215F0); a 0xFF0 text and a
 * row of blanks when the entry is 0xFFFF. */
s32 script_op_part_list_status(MsgBuf *pkt) {
    Actor *copy;
    UnkTempActor tmp;
    BattlePart *part;
    u8 who;
    s32 id;
    u16 num;
    s32 code;
    s8 n;

    __ct__9ActorBaseFv((u8 *)&tmp);
    __ct__7IntListFv(tmp.list);
    who = g_battle_player;
    copy = (Actor *)&tmp;
    if (who == 0) {
        pkt->data[pkt->writePos++] = 0x9D;
    } else {
        pkt->data[pkt->writePos++] = 0x9E;
    }
    id = g_part_list[g_actor_set.menu.index];
    if (id == 0xFFFF) {
        pkt->data[pkt->writePos++] = 0xF0;
        msg_buf_put_u16(pkt, 0xFF0);
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0x9B;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0x9B;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0x9B;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0x9B;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0x9B;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0x9B;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0x9B;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0x9B;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0x9B;
        pkt->data[pkt->writePos++] = 0xF0;
        __dt__7IntListFv(tmp.list, -1);
        return 1;
    }
    copy->info = &tmp.infoData;
    part = &g_battle_state.parts[id];
    copy->info->level = part->level;
    copy->info->exp = part->exp;
    copy->info->owner = who;
    copy->info->bits10.bit3 = 0;
    num = id / 5;
    actor_set_card(copy, num, 1);
    actor_clamp_stats(copy);
    code = (u16)(num + 30);
    pkt->data[pkt->writePos++] = 0xF0;
    if (code > 0x100) {
        pkt->data[pkt->writePos++] = 0xF2;
        pkt->data[pkt->writePos++] = code - 0x100;
    } else if (code > 0x80) {
        pkt->data[pkt->writePos++] = 0xF1;
        pkt->data[pkt->writePos++] = code - 0x80;
    } else {
        pkt->data[pkt->writePos++] = 0;
        pkt->data[pkt->writePos++] = code;
    }
    pkt->data[pkt->writePos++] = g_element_glyph[copy->element];
    pkt->data[pkt->writePos++] = D_00424268[copy->element];
    n = copy->info->level;
    pkt->data[pkt->writePos++] = n + 0x56;
    pkt->data[pkt->writePos++] = 0xF0;
    if (copy->info->level < 9) {
        msg_buf_put_digits(pkt, copy->info->exp, 3);
    } else {
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0x9B;
        pkt->data[pkt->writePos++] = 0xF0;
    }
    msg_buf_put_digits(pkt, copy->cardMaxHp, 4);
    msg_buf_put_digits(pkt, copy->cardAttack, 4);
    msg_buf_put_digits(pkt, copy->cardDefense, 4);
    msg_buf_put_digits(pkt, copy->value, 3);
    msg_buf_put_digits(pkt, (u16)copy->cost, 3);
    pkt->data[pkt->writePos++] = D_00424280[copy->movePattern];
    msg_buf_put_digits(pkt, (u8)D_004215D0[copy->movePattern], 2);
    pkt->data[pkt->writePos++] = D_00424280[copy->attackPattern];
    msg_buf_put_digits(pkt, (u8)D_004215F0[copy->attackPattern], 2);
    __dt__7IntListFv(tmp.list, -1);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_353BD0", script_op_part_list_status);
#endif

/* Message text: a ring of five entries (six once flag 0x4DC is set) from five letter tables,
 * centred on the first side's base: the one before it, it, and the one after it. */
s32 script_op_ring_text(MsgBuf *pkt) {
    WindowMenu *side = g_battle_mgr->menus[0];
    u8 count;
    u8 *mid;
    u8 *prevA;
    u8 *prevB;
    u8 *curA;
    u8 *curB;

    if (flag_test(0x4DC)) {
        mid = D_00416CF8;
        prevA = D_00416D00;
        prevB = D_00416D08;
        curA = D_00416D10;
        curB = D_00416D18;
        count = 6;
    } else {
        mid = D_00416CD0;
        prevA = D_00416CD8;
        prevB = D_00416CE0;
        curA = D_00416CE8;
        curB = D_00416CF0;
        count = 5;
    }
    if (side != NULL) {
        s32 pos = side->chosen;

        if (pos == 0) {
            u16 offset = -0x10;

            pkt->data[pkt->writePos++] = 0xF0;
            msg_buf_put_u16(pkt, offset);
            pkt->data[pkt->writePos++] = 0xF0;
            msg_buf_put_u16(pkt, 0xFFF0);
            pkt->data[pkt->writePos++] = prevA[count - 1];
            msg_buf_put_u16(pkt, 0xFFF0);
            pkt->data[pkt->writePos++] = prevB[count - 1];
            msg_buf_put_u16(pkt, 0xFFF0);
            pkt->data[pkt->writePos++] = curA[0];
            msg_buf_put_u16(pkt, 0xFFF0);
            pkt->data[pkt->writePos++] = curB[0];
            msg_buf_put_u16(pkt, 0xFFF0);
            pkt->data[pkt->writePos++] = mid[0];
            msg_buf_put_u16(pkt, 0xFFF0);
            pkt->data[pkt->writePos++] = prevA[1];
            msg_buf_put_u16(pkt, 0xFFF0);
            pkt->data[pkt->writePos++] = prevB[1];
            msg_buf_put_u16(pkt, 0xFFF0);
        } else {
            u8 prev = (pos + count - 1) % count;
            u8 next;
            u16 offset = -0x10;

            pkt->data[pkt->writePos++] = 0xF0;
            msg_buf_put_u16(pkt, offset);
            pkt->data[pkt->writePos++] = 0xF0;
            msg_buf_put_u16(pkt, 0xFFF0);
            pkt->data[pkt->writePos++] = prevA[prev];
            msg_buf_put_u16(pkt, 0xFFF0);
            pkt->data[pkt->writePos++] = prevB[prev];
            msg_buf_put_u16(pkt, 0xFFF0);
            pkt->data[pkt->writePos++] = curA[pos];
            msg_buf_put_u16(pkt, 0xFFF0);
            pkt->data[pkt->writePos++] = curB[pos];
            msg_buf_put_u16(pkt, 0xFFF0);
            pkt->data[pkt->writePos++] = mid[pos];
            msg_buf_put_u16(pkt, 0xFFF0);
            next = (pos + 1) % count;
            pkt->data[pkt->writePos++] = prevA[next];
            msg_buf_put_u16(pkt, 0xFFF0);
            pkt->data[pkt->writePos++] = prevB[next];
            msg_buf_put_u16(pkt, 0xFFF0);
        }
    } else {
        u16 offset = -0x10;

        pkt->data[pkt->writePos++] = 0xF0;
        msg_buf_put_u16(pkt, offset);
        pkt->data[pkt->writePos++] = 0xF0;
        msg_buf_put_u16(pkt, 0xFFF0);
        pkt->data[pkt->writePos++] = prevA[count - 1];
        msg_buf_put_u16(pkt, 0xFFF0);
        pkt->data[pkt->writePos++] = prevB[count - 1];
        msg_buf_put_u16(pkt, 0xFFF0);
        pkt->data[pkt->writePos++] = curA[0];
        msg_buf_put_u16(pkt, 0xFFF0);
        pkt->data[pkt->writePos++] = curB[0];
        msg_buf_put_u16(pkt, 0xFFF0);
        pkt->data[pkt->writePos++] = mid[0];
        msg_buf_put_u16(pkt, 0xFFF0);
        pkt->data[pkt->writePos++] = prevA[1];
        msg_buf_put_u16(pkt, 0xFFF0);
        pkt->data[pkt->writePos++] = prevB[1];
        msg_buf_put_u16(pkt, 0xFFF0);
    }
    return 1;
}

/* 0xD or 0xE by side (as func_00353E80), then menu value 1 + 0xF and the byte 0x13. Returns 1. */
s32 func_00354F90(MsgBuf *pkt) {
    if (g_battle_state.vars.side == 0) {
        pkt->data[pkt->writePos++] = 0xD;
    } else {
        pkt->data[pkt->writePos++] = 0xE;
    }
    s32 value = (s8)g_actor_set.menu.values[1];
    pkt->data[pkt->writePos++] = value + 0xF;
    pkt->data[pkt->writePos++] = 0x13;
    return 1;
}

/* Writes 0x17 for side 0 (g_battle_state.vars.side), 0x18 for side 1, the side bytes
 * script_op_player_name_line also uses. Returns 1. */
s32 func_00355020(MsgBuf *pkt) {
    if (g_battle_state.vars.side == 0) {
        pkt->data[pkt->writePos++] = 0x17;
    } else {
        pkt->data[pkt->writePos++] = 0x18;
    }
    return 1;
}

/* Message text: a stack actor made from item menu.values[1] * 10 + menu.values[2] of the battle
 * state (its card part's level and exp, owner g_battle_player), then its table letters, level, exp,
 * elements, four stats and two more values; a row of blanks when the item is empty. */
s32 script_op_battle_item_status(MsgBuf *pkt) {
    Actor *copy;
    UnkTempActor tmp;
    BattleItem *item;
    BattlePart *part;
    u8 who;
    s32 id;

    __ct__9ActorBaseFv((u8 *)&tmp);
    __ct__7IntListFv(tmp.list);
    who = g_battle_player;
    item = &g_battle_state.items[g_actor_set.menu.values[1] * 10 + g_actor_set.menu.values[2]];
    copy = (Actor *)&tmp;
    if (!item->present) {
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0x9B;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0x9B;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0x9B;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0x9B;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0x9B;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0x9B;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0x9B;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0x9B;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0x9B;
        pkt->data[pkt->writePos++] = 0xF0;
        __dt__7IntListFv(tmp.list, -1);
        return 1;
    }
    copy->info = &tmp.infoData;
    id = item->id;
    part = &g_battle_state.parts[id * 5 + item->sub];
    copy->info->level = part->level;
    copy->info->exp = part->exp;
    copy->info->owner = who;
    copy->info->bits10.bit3 = 0;
    actor_set_card(copy, id, 1);
    actor_clamp_stats(copy);
    pkt->data[pkt->writePos++] = g_element_glyph[copy->element];
    pkt->data[pkt->writePos++] = D_00424260[copy->element];
    msg_buf_put_digits(pkt, copy->info->level, 1);
    if (copy->info->level < 9) {
        msg_buf_put_digits(pkt, copy->info->exp, 3);
    } else {
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0x9B;
        pkt->data[pkt->writePos++] = 0xF0;
    }
    pkt->data[pkt->writePos++] = D_00424280[copy->movePattern];
    msg_buf_put_digits(pkt, (u8)D_004215D0[copy->movePattern], 2);
    pkt->data[pkt->writePos++] = D_00424280[copy->attackPattern];
    msg_buf_put_digits(pkt, (u8)D_004215F0[copy->attackPattern], 2);
    msg_buf_put_digits(pkt, copy->cardMaxHp, 4);
    msg_buf_put_digits(pkt, copy->cardAttack, 4);
    msg_buf_put_digits(pkt, copy->cardDefense, 4);
    msg_buf_put_digits(pkt, copy->value, 3);
    msg_buf_put_digits(pkt, (u16)copy->cost, 3);
    __dt__7IntListFv(tmp.list, -1);
    return 1;
}

/* Message text (entry 102 of the 0x417200 table) of the slot cursor's row (D_004934E6) of the 50
 * item slots, columns 0-4; script_op_slot_row_second_half (entry 103) writes columns 5-9 the same way. Returns 1.
 * - A filled slot (BattleItem present) shows its card's number (id + 0x1E, prefix 0xF2 above
 *   0x100, 0xF1 above 0x80, else 0) and then the colour bytes 7F 7F 7F 80 when the slot's bit 14
 *   is set, else FF FF FF 80; an empty slot shows 0x19 2 and FF FF FF 80.
 * - The code 0xFF0 (msg_buf_put_u16) with FF FF FF 80 goes before the slot of the column cursor
 *   D_004934E7 and after the others. */
#ifdef NON_MATCHING
extern "C" {
extern u8 D_004934E6;
extern u8 D_004934E7;
}
extern "C" s32 script_op_slot_row_first_half(MsgBuf *pkt) {
    s32 column = D_004934E7;
    s32 first = D_004934E6 * 10;
    s32 i;

    for (i = 0; i < 5; i++) {
        BattleItem *item;

        if (column == i) {
            msg_buf_put_u16(pkt, 0xFF0);
            pkt->data[pkt->writePos++] = 0xFF;
            pkt->data[pkt->writePos++] = 0xFF;
            pkt->data[pkt->writePos++] = 0xFF;
            pkt->data[pkt->writePos++] = 0x80;
        }
        item = &g_battle_state.items[first + i];
        if (item->present == 1) {
            u16 code = (s16)item->id + 0x1E;

            if (code > 0x100) {
                pkt->data[pkt->writePos++] = 0xF2;
                pkt->data[pkt->writePos++] = code - 0x100;
            } else if (code > 0x80) {
                pkt->data[pkt->writePos++] = 0xF1;
                pkt->data[pkt->writePos++] = code - 0x80;
            } else {
                pkt->data[pkt->writePos++] = 0;
                pkt->data[pkt->writePos++] = code;
            }
            if (item->outOfUse) {
                pkt->data[pkt->writePos++] = 0x7F;
                pkt->data[pkt->writePos++] = 0x7F;
                pkt->data[pkt->writePos++] = 0x7F;
                pkt->data[pkt->writePos++] = 0x80;
            } else {
                pkt->data[pkt->writePos++] = 0xFF;
                pkt->data[pkt->writePos++] = 0xFF;
                pkt->data[pkt->writePos++] = 0xFF;
                pkt->data[pkt->writePos++] = 0x80;
            }
        } else {
            pkt->data[pkt->writePos++] = 0x19;
            pkt->data[pkt->writePos++] = 2;
            pkt->data[pkt->writePos++] = 0xFF;
            pkt->data[pkt->writePos++] = 0xFF;
            pkt->data[pkt->writePos++] = 0xFF;
            pkt->data[pkt->writePos++] = 0x80;
        }
        if (column != i) {
            msg_buf_put_u16(pkt, 0xFF0);
            pkt->data[pkt->writePos++] = 0xFF;
            pkt->data[pkt->writePos++] = 0xFF;
            pkt->data[pkt->writePos++] = 0xFF;
            pkt->data[pkt->writePos++] = 0x80;
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_353BD0", script_op_slot_row_first_half);
#endif

/* Columns 5-9 of the slot cursor's row, as script_op_slot_row_first_half (entry 103 of the 0x417200 table). */
INCLUDE_ASM("asm/nonmatchings/game/game_353BD0", script_op_slot_row_second_half);

/* The settings screen's three two-way choices: for bits 0-2 of g_settings (bit 0 the stereo bit, bit 1
 * the voice switch) the marker 0x16 goes in the first slot when the bit is set, else in the second.
 * Returns 1. */
s32 script_op_settings_marks(MsgBuf *pkt) {
    if (g_settings.bit0) {
        pkt->data[pkt->writePos++] = 0x16;
        pkt->data[pkt->writePos++] = 0xF0;
    } else {
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0x16;
    }
    if (g_settings.bit1) {
        pkt->data[pkt->writePos++] = 0x16;
        pkt->data[pkt->writePos++] = 0xF0;
    } else {
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0x16;
    }
    if (g_settings.bit2) {
        pkt->data[pkt->writePos++] = 0x16;
        pkt->data[pkt->writePos++] = 0xF0;
    } else {
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0x16;
    }
    return 1;
}

/* Message text: script_op_ring_text's ring with two entries after the base, each letter followed by
 * its own text id (0x328-0x32F, 0x331 for the base's middle letter). */
s32 script_op_ring_text_ids(MsgBuf *pkt) {
    WindowMenu *side = g_battle_mgr->menus[0];
    u8 count;
    u8 *mid;
    u8 *prevA;
    u8 *prevB;
    u8 *curA;
    u8 *curB;

    if (flag_test(0x4DC)) {
        mid = D_00416CF8;
        prevA = D_00416D00;
        prevB = D_00416D08;
        curA = D_00416D10;
        curB = D_00416D18;
        count = 6;
    } else {
        mid = D_00416CD0;
        prevA = D_00416CD8;
        prevB = D_00416CE0;
        curA = D_00416CE8;
        curB = D_00416CF0;
        count = 5;
    }
    if (side != NULL) {
        s32 pos = side->chosen;

        if (pos == 0) {
            pkt->data[pkt->writePos++] = prevA[count - 1];
            msg_buf_put_u16(pkt, 0x328);
            pkt->data[pkt->writePos++] = prevB[count - 1];
            msg_buf_put_u16(pkt, 0x329);
            pkt->data[pkt->writePos++] = curA[0];
            msg_buf_put_u16(pkt, 0x32A);
            pkt->data[pkt->writePos++] = curB[0];
            msg_buf_put_u16(pkt, 0x32B);
            pkt->data[pkt->writePos++] = mid[0];
            msg_buf_put_u16(pkt, 0x331);
            pkt->data[pkt->writePos++] = prevA[1];
            msg_buf_put_u16(pkt, 0x32C);
            pkt->data[pkt->writePos++] = prevB[1];
            msg_buf_put_u16(pkt, 0x32D);
            pkt->data[pkt->writePos++] = prevA[2];
            msg_buf_put_u16(pkt, 0x32E);
            pkt->data[pkt->writePos++] = prevB[2];
            msg_buf_put_u16(pkt, 0x32F);
        } else {
            u8 i = (pos + count - 1) % count;

            pkt->data[pkt->writePos++] = prevA[i];
            msg_buf_put_u16(pkt, 0x328);
            pkt->data[pkt->writePos++] = prevB[i];
            msg_buf_put_u16(pkt, 0x329);
            i = pos;
            pkt->data[pkt->writePos++] = curA[i];
            msg_buf_put_u16(pkt, 0x32A);
            pkt->data[pkt->writePos++] = curB[i];
            msg_buf_put_u16(pkt, 0x32B);
            pkt->data[pkt->writePos++] = mid[i];
            msg_buf_put_u16(pkt, 0x331);
            i = (pos + 1) % count;
            pkt->data[pkt->writePos++] = prevA[i];
            msg_buf_put_u16(pkt, 0x32C);
            pkt->data[pkt->writePos++] = prevB[i];
            msg_buf_put_u16(pkt, 0x32D);
            i = (pos + 2) % count;
            pkt->data[pkt->writePos++] = prevA[i];
            msg_buf_put_u16(pkt, 0x32E);
            pkt->data[pkt->writePos++] = prevB[i];
            msg_buf_put_u16(pkt, 0x32F);
        }
    } else {
        pkt->data[pkt->writePos++] = prevA[count - 1];
        msg_buf_put_u16(pkt, 0x328);
        pkt->data[pkt->writePos++] = prevB[count - 1];
        msg_buf_put_u16(pkt, 0x329);
        pkt->data[pkt->writePos++] = curA[0];
        msg_buf_put_u16(pkt, 0x32A);
        pkt->data[pkt->writePos++] = curB[0];
        msg_buf_put_u16(pkt, 0x32B);
        pkt->data[pkt->writePos++] = mid[0];
        msg_buf_put_u16(pkt, 0x331);
        pkt->data[pkt->writePos++] = prevA[1];
        msg_buf_put_u16(pkt, 0x32C);
        pkt->data[pkt->writePos++] = prevB[1];
        msg_buf_put_u16(pkt, 0x32D);
        pkt->data[pkt->writePos++] = prevA[2];
        msg_buf_put_u16(pkt, 0x32E);
        pkt->data[pkt->writePos++] = prevB[2];
        msg_buf_put_u16(pkt, 0x32F);
    }
    return 1;
}

/* Message text (entry 106 of the 0x417200 table): script_op_ring_text's ring with two entries
 * before the base, each letter after its own text id, the counterpart of script_op_ring_text_ids.
 * Five entries, six when game flag 0x4DC is set (the byte tables D_00416CD0-D_00416CF0, or
 * D_00416CF8-D_00416D18), around menus[0]->chosen of g_battle_mgr (0 without the menu). Codes
 * 0x320-0x323 take the two table bytes of each of the two entries before it, 0x324/0x325 its own
 * bytes from two other tables, 0x330 a fifth table's byte (0x28-0x2D) and 0x326/0x327 the bytes
 * of the entry after it, all wrapping round the ring (msg_buf_put_u16 code, byte). */
s32 script_op_ring_text_ids_two_before(MsgBuf *pkt) {
    WindowMenu *side = g_battle_mgr->menus[0];
    u8 count;
    u8 *mid;
    u8 *prevA;
    u8 *prevB;
    u8 *curA;
    u8 *curB;

    if (flag_test(0x4DC)) {
        mid = D_00416CF8;
        prevA = D_00416D00;
        prevB = D_00416D08;
        curA = D_00416D10;
        curB = D_00416D18;
        count = 6;
    } else {
        mid = D_00416CD0;
        prevA = D_00416CD8;
        prevB = D_00416CE0;
        curA = D_00416CE8;
        curB = D_00416CF0;
        count = 5;
    }
    if (side != NULL) {
        s32 pos = side->chosen;

        if (pos == 0) {
            pkt->data[pkt->writePos++] = prevA[count - 2];
            msg_buf_put_u16(pkt, 0x320);
            pkt->data[pkt->writePos++] = prevB[count - 2];
            msg_buf_put_u16(pkt, 0x321);
            pkt->data[pkt->writePos++] = prevA[count - 1];
            msg_buf_put_u16(pkt, 0x322);
            pkt->data[pkt->writePos++] = prevB[count - 1];
            msg_buf_put_u16(pkt, 0x323);
            pkt->data[pkt->writePos++] = curA[0];
            msg_buf_put_u16(pkt, 0x324);
            pkt->data[pkt->writePos++] = curB[0];
            msg_buf_put_u16(pkt, 0x325);
            pkt->data[pkt->writePos++] = mid[0];
            msg_buf_put_u16(pkt, 0x330);
            pkt->data[pkt->writePos++] = prevA[1];
            msg_buf_put_u16(pkt, 0x326);
            pkt->data[pkt->writePos++] = prevB[1];
            msg_buf_put_u16(pkt, 0x327);
        } else {
            s32 shifted = pos + count;
            u8 i = (shifted - 2) % count;

            pkt->data[pkt->writePos++] = prevA[i];
            msg_buf_put_u16(pkt, 0x320);
            pkt->data[pkt->writePos++] = prevB[i];
            msg_buf_put_u16(pkt, 0x321);
            i = (shifted - 1) % count;
            pkt->data[pkt->writePos++] = prevA[i];
            msg_buf_put_u16(pkt, 0x322);
            pkt->data[pkt->writePos++] = prevB[i];
            msg_buf_put_u16(pkt, 0x323);
            i = pos;
            pkt->data[pkt->writePos++] = curA[i];
            msg_buf_put_u16(pkt, 0x324);
            pkt->data[pkt->writePos++] = curB[i];
            msg_buf_put_u16(pkt, 0x325);
            pkt->data[pkt->writePos++] = mid[i];
            msg_buf_put_u16(pkt, 0x330);
            i = (pos + 1) % count;
            pkt->data[pkt->writePos++] = prevA[i];
            msg_buf_put_u16(pkt, 0x326);
            pkt->data[pkt->writePos++] = prevB[i];
            msg_buf_put_u16(pkt, 0x327);
        }
    } else {
        pkt->data[pkt->writePos++] = prevA[count - 2];
        msg_buf_put_u16(pkt, 0x320);
        pkt->data[pkt->writePos++] = prevB[count - 2];
        msg_buf_put_u16(pkt, 0x321);
        pkt->data[pkt->writePos++] = prevA[count - 1];
        msg_buf_put_u16(pkt, 0x322);
        pkt->data[pkt->writePos++] = prevB[count - 1];
        msg_buf_put_u16(pkt, 0x323);
        pkt->data[pkt->writePos++] = curA[0];
        msg_buf_put_u16(pkt, 0x324);
        pkt->data[pkt->writePos++] = curB[0];
        msg_buf_put_u16(pkt, 0x325);
        pkt->data[pkt->writePos++] = mid[0];
        msg_buf_put_u16(pkt, 0x330);
        pkt->data[pkt->writePos++] = prevA[1];
        msg_buf_put_u16(pkt, 0x326);
        pkt->data[pkt->writePos++] = prevB[1];
        msg_buf_put_u16(pkt, 0x327);
    }
    return 1;
}

/* Writes 0 in modes 1 and 2 of switch 0x445; in mode 0, 0 when game flag 0x48B is set, else 1; nothing in
 * mode 3. Returns 1. */
s32 func_00356930(MsgBuf *pkt) {
    switch ((u8)flag_get_number(0x445, 2)) {
    case 1:
    case 2:
        pkt->data[pkt->writePos++] = 0;
        break;
    case 0:
        if (flag_test(0x48B) != 0) {
            pkt->data[pkt->writePos++] = 0;
        } else {
            pkt->data[pkt->writePos++] = 1;
        }
        break;
    }
    return 1;
}

s32 script_op_nop_417200_108(void) {
    return 1;
}

/* Message text (entry 109 of the 0x417200 table): op[0] rows of a five-row menu with a highlight
 * that fades in and out. The row list is D_00416D28 (0, -, -, 1, 2: rows 1 and 2 hidden) when the
 * two-bit game flag 0x445 is 1, else D_00416D20 (0-4); 0xFF rows are skipped.
 * - Each row writes three glyphs in the side's colours (0x16/0x15, 6/7, 8/9 for g_battle_player
 *   0/1) between msg_buf_put_u16 codes that say how it is lit: the cursor's row D_004934EA gets
 *   0x264/0x268 the first time and 0x266 while it stays, a row that was lit gets 0x265/0x269
 *   once, the others 0xFFF0/0x26A. The lit state of row r is the byte D_004934E5[r].
 * - Then the side's cursor glyph (4 or 5) at y = cursor * 0x30 + 0x84, and the script position
 *   moves past op[0]. Which screen's menu this is (the flag 0x445 stage) is open. */
INCLUDE_ASM("asm/nonmatchings/game/game_353BD0", func_003569F0);

/* The two colour glyphs of player vars.side (g_element_glyph and D_00424260 of its byte 0x39), then its
 * name as script_op_side_player_name writes it. Returns 1. */
s32 script_op_side_colour_name(MsgBuf *pkt, MsgBuf *text) {
    s32 who = g_battle_state.vars.side * 0x54;
    u8 *rec = g_player_element + who;
    pkt->data[pkt->writePos++] = g_element_glyph[*rec];
    pkt->data[pkt->writePos++] = D_00424260[*rec];
    if (flag_get_number(0x445, 2) == 2) {
        msg_buf_put_u16(pkt, 0x3F);
        msg_buf_put_text(text, (u8 *)&g_battle_state + who + 0x8A0);
        text->data[text->writePos++] = 0x1F;
    } else {
        msg_buf_put_u16(pkt, 1);
    }
    return 1;
}

s32 script_op_nop_417200_111(void) {
    return 1;
}

void shop_put_cursor(MsgBuf *pkt, s32 which) {
    if (g_actor_set.menu.values[0] == which) {
        if (g_actor_set.menu.values[2] == 2 || g_actor_set.menu.values[3] == 1) {
            pkt->data[pkt->writePos++] = 0xF0;
            pkt->data[pkt->writePos++] = 0x1C;
        } else {
            pkt->data[pkt->writePos++] = 0x1C;
            pkt->data[pkt->writePos++] = 0xF0;
        }
    } else {
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0xF0;
    }
    if (g_actor_set.menu.values[1] == which) {
        if (g_actor_set.menu.values[3] == 2 || g_actor_set.menu.values[2] == 1) {
            pkt->data[pkt->writePos++] = 0xF0;
            pkt->data[pkt->writePos++] = 0x1D;
        } else {
            pkt->data[pkt->writePos++] = 0x1D;
            pkt->data[pkt->writePos++] = 0xF0;
        }
    } else {
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0xF0;
    }
}

#ifdef NON_MATCHING
void shop_put_arrows(MsgBuf *pkt, s32 which, s32 value) {
    u16 low;
    u16 high;
    if (which == 0) {
        low = g_battle_state_copies.lowestValue;
        high = 0x3E8;
    } else if (which == 1) {
        high = 0x3E7;
        low = 0x64;
    } else {
        low = 1;
        high = D_0042416A[g_battle_state.vars.stageEntry * 6];
    }
    if (g_actor_set.menu.values[2] == 1) {
        if (g_actor_set.menu.values[0] == which) {
            if (low < value) {
                pkt->data[pkt->writePos++] = 0x38;
            } else {
                pkt->data[pkt->writePos++] = 0xF0;
            }
            if (value >= 0x64) {
                msg_buf_put_u16(pkt, 0xD8);
            } else if (value >= 0xA) {
                msg_buf_put_u16(pkt, 0xE8);
            } else {
                msg_buf_put_u16(pkt, 0xF8);
            }
            if (value < high) {
                pkt->data[pkt->writePos++] = 0x39;
            } else {
                pkt->data[pkt->writePos++] = 0xF0;
            }
        } else {
            pkt->data[pkt->writePos++] = 0xF0;
            msg_buf_put_u16(pkt, 0);
            pkt->data[pkt->writePos++] = 0xF0;
        }
    } else if (g_actor_set.menu.values[3] == 1) {
        if (g_actor_set.menu.values[1] == which) {
            if (low < value) {
                pkt->data[pkt->writePos++] = 0x38;
            } else {
                pkt->data[pkt->writePos++] = 0xF0;
            }
            if (value >= 0x64) {
                msg_buf_put_u16(pkt, 0xD8);
            } else if (value >= 0xA) {
                msg_buf_put_u16(pkt, 0xE8);
            } else {
                msg_buf_put_u16(pkt, 0xF8);
            }
            if (value < high) {
                pkt->data[pkt->writePos++] = 0x39;
            } else {
                pkt->data[pkt->writePos++] = 0xF0;
            }
        } else {
            pkt->data[pkt->writePos++] = 0xF0;
            msg_buf_put_u16(pkt, 0);
            pkt->data[pkt->writePos++] = 0xF0;
        }
    } else {
        pkt->data[pkt->writePos++] = 0xF0;
        msg_buf_put_u16(pkt, 0);
        pkt->data[pkt->writePos++] = 0xF0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_353BD0", shop_put_arrows);
#endif

/* Row 0 of a four-row number menu (shop_put_cursor/shop_put_arrows): players[0].valueLimit (digits below 1000,
 * else flag 1; arrows between g_battle_state_copies.lowestValue and 1000), then 1 while another row is being edited, else 0.
 * Returns 1. */
s32 limits_menu_row_value_limit(MsgBuf *pkt) {
    s32 value;
    shop_put_cursor(pkt, 0);
    value = g_battle_state.players[0].valueLimit;
    if (value < 0x3E8) {
        pkt->data[pkt->writePos++] = 0;
        msg_buf_put_number(pkt, 6, g_battle_state.players[0].valueLimit, 3);
    } else {
        pkt->data[pkt->writePos++] = 1;
    }
    shop_put_arrows(pkt, 0, g_battle_state.players[0].valueLimit);
    if (g_actor_set.menu.values[2] == 1) {
        if (g_actor_set.menu.values[0] == 0) {
            pkt->data[pkt->writePos++] = 0;
        } else {
            pkt->data[pkt->writePos++] = 1;
        }
    } else if (g_actor_set.menu.values[3] == 1) {
        if (g_actor_set.menu.values[1] == 0) {
            pkt->data[pkt->writePos++] = 0;
        } else {
            pkt->data[pkt->writePos++] = 1;
        }
    } else {
        pkt->data[pkt->writePos++] = 0;
    }
    return 1;
}

/* Row 1 of limits_menu_row_value_limit's menu: players[0].pointsBound (100 to 999). Returns 1. */
s32 limits_menu_row_points_bound(MsgBuf *pkt) {
    shop_put_cursor(pkt, 1);
    msg_buf_put_number(pkt, 6, g_battle_state.players[0].pointsBound, 3);
    shop_put_arrows(pkt, 1, g_battle_state.players[0].pointsBound);
    if (g_actor_set.menu.values[2] == 1) {
        if (g_actor_set.menu.values[0] == 1) {
            pkt->data[pkt->writePos++] = 0;
        } else {
            pkt->data[pkt->writePos++] = 1;
        }
    } else if (g_actor_set.menu.values[3] == 1) {
        if (g_actor_set.menu.values[1] == 1) {
            pkt->data[pkt->writePos++] = 0;
        } else {
            pkt->data[pkt->writePos++] = 1;
        }
    } else {
        pkt->data[pkt->writePos++] = 0;
    }
    return 1;
}

/* Row 2 of limits_menu_row_value_limit's menu: players[0].cardLimit (1 to the limit in D_0042416A by vars.unk149).
 * Returns 1. */
s32 limits_menu_row_card_limit(MsgBuf *pkt) {
    shop_put_cursor(pkt, 2);
    msg_buf_put_number(pkt, 6, g_battle_state.players[0].cardLimit, 3);
    shop_put_arrows(pkt, 2, g_battle_state.players[0].cardLimit);
    if (g_actor_set.menu.values[2] == 1) {
        if (g_actor_set.menu.values[0] == 2) {
            pkt->data[pkt->writePos++] = 0;
        } else {
            pkt->data[pkt->writePos++] = 1;
        }
    } else if (g_actor_set.menu.values[3] == 1) {
        if (g_actor_set.menu.values[1] == 2) {
            pkt->data[pkt->writePos++] = 0;
        } else {
            pkt->data[pkt->writePos++] = 1;
        }
    } else {
        pkt->data[pkt->writePos++] = 0;
    }
    return 1;
}

/* Row 3 of limits_menu_row_value_limit's menu: only the cursor and the 0/1 mark. Returns 1. */
s32 func_00357950(MsgBuf *pkt) {
    shop_put_cursor(pkt, 3);
    if (g_actor_set.menu.values[2] == 1) {
        if (g_actor_set.menu.values[0] == 3) {
            pkt->data[pkt->writePos++] = 0;
        } else {
            pkt->data[pkt->writePos++] = 1;
        }
    } else if (g_actor_set.menu.values[3] == 1) {
        if (g_actor_set.menu.values[1] == 3) {
            pkt->data[pkt->writePos++] = 0;
        } else {
            pkt->data[pkt->writePos++] = 1;
        }
    } else {
        pkt->data[pkt->writePos++] = 0;
    }
    return 1;
}

s32 script_op_nop_417200_116(void) {
    return 1;
}

#ifdef NON_MATCHING
/* NonMatching: the game keeps the else head (lui) as a pad after its copy in the bne slot, and orders the 156 divisor first; see docs/hard-functions.md */
/* Packet writer: each side's id (0xF0 when unset, else id / 5 as hundred-fifty-sixes and the
 * rest), then 0 or 1 as func_00357950 writes it for option 3. */
s32 func_00357A50(MsgBuf *pkt) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (g_battle_state_copies.picks[i] == 0xFFFF) {
            msg_buf_put_u16(pkt, 0xF0);
        } else {
            u16 n = g_battle_state_copies.picks[i] / 5;
            msg_buf_put_u16(pkt, (n / 156) << 8 | n % 156);
        }
    }
    if (g_actor_set.menu.values[2] == 1) {
        if (g_actor_set.menu.values[0] == 3) {
            pkt->data[pkt->writePos++] = 0;
        } else {
            pkt->data[pkt->writePos++] = 1;
        }
    } else if (g_actor_set.menu.values[3] == 1) {
        if (g_actor_set.menu.values[1] == 3) {
            pkt->data[pkt->writePos++] = 0;
        } else {
            pkt->data[pkt->writePos++] = 1;
        }
    } else {
        pkt->data[pkt->writePos++] = 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_353BD0", func_00357A50);
#endif

/* For limits_menu_row_value_limit's number menu: 0x20A when menu value 2 or 3 (the mode) is 1, else 0xFFF0. Returns 1. */
s32 func_00357BF0(MsgBuf *pkt) {
    if (g_actor_set.menu.values[2] == 1 || g_actor_set.menu.values[3] == 1) {
        msg_buf_put_u16(pkt, 0x20A);
    } else {
        msg_buf_put_u16(pkt, 0xFFF0);
    }
    return 1;
}

/* Three numbers into the text through msg_buf_put_signed_number (D_00504078, D_00504080, D_00504088 with tags 0x4584,
 * 0x4585, 0x4584) and a height of D_00504076 * 0x18 + 0x20 into the packet. Returns 1. */
s32 func_00357C50(MsgBuf *pkt, MsgBuf *text) {
    msg_buf_put_signed_number(text, 0x4584, D_00504078);
    msg_buf_put_signed_number(text, 0x4585, D_00504080);
    msg_buf_put_signed_number(text, 0x4584, D_00504088);
    msg_buf_put_u16(pkt, D_00504076 * 0x18 + 0x20);
    return 1;
}

/* Script registers 4, 5 and 6 into the text through msg_buf_put_signed_number, register 5 and a height of
 * register 7 * 0x18 + 0x20 into the packet. script_op_ai_tuning_text writes registers 0-4 and four values split
 * into hundreds and the rest the same way. Returns 1. */
s32 func_00357CE0(MsgBuf *pkt, MsgBuf *text) {
    msg_buf_put_signed_number(text, 0x4282, g_script_data.regs[4].w);
    msg_buf_put_signed_number(text, 0x4283, g_script_data.regs[5].w);
    msg_buf_put_u16(pkt, g_script_data.regs[5].w);
    msg_buf_put_signed_number(text, 0x4281, g_script_data.regs[6].w);
    msg_buf_put_u16(pkt, g_script_data.regs[7].w * 0x18 + 0x20);
    return 1;
}

/* Text of script_op_ai_tuning_menu's screen: register 0 (the actor), then each of the four scaled
 * AI scores (registers 1-4) with its percentage g_ai_weight_none-g_ai_weight_effect split into hundreds and the
 * rest (100 shows as 1 and 00); the packet gets the cursor height from the row in register 7. */
s32 script_op_ai_tuning_text(MsgBuf *pkt, MsgBuf *text) {
    msg_buf_put_signed_number(text, 0x4282, g_script_data.regs[0].w);
    msg_buf_put_signed_number(text, 0x4283, g_script_data.regs[1].w);
    msg_buf_put_signed_number(text, 0x4281, g_ai_weight_none / 100);
    msg_buf_put_signed_number(text, 0x4182, g_ai_weight_none % 100);
    msg_buf_put_signed_number(text, 0x4283, g_script_data.regs[2].w);
    msg_buf_put_signed_number(text, 0x4281, g_ai_weight_attack / 100);
    msg_buf_put_signed_number(text, 0x4182, g_ai_weight_attack % 100);
    msg_buf_put_signed_number(text, 0x4283, g_script_data.regs[3].w);
    msg_buf_put_signed_number(text, 0x4281, g_ai_weight_walk / 100);
    msg_buf_put_signed_number(text, 0x4182, g_ai_weight_walk % 100);
    msg_buf_put_signed_number(text, 0x4283, g_script_data.regs[4].w);
    msg_buf_put_signed_number(text, 0x4281, g_ai_weight_effect / 100);
    msg_buf_put_signed_number(text, 0x4182, g_ai_weight_effect % 100);
    msg_buf_put_u16(pkt, g_script_data.regs[7].w * 0x18 + 0x20);
    return 1;
}

s32 script_op_nop_417200_122(void) {
    return 1;
}

s32 script_op_nop_417200_123(void) {
    return 1;
}

s32 script_op_nop_417200_124(void) {
    return 1;
}

s32 script_op_nop_417200_125(void) {
    return 1;
}

/* Entry 126 of g_battle_screen_ops: only returns 1. */
s32 script_op_nop_417200_126(void) {
    return 1;
}

#ifdef NON_MATCHING
/* Text code: writes the four 2-byte names of the current page (menu 2's cursor / 4) from message
 * group 0xB, n 1 (3-byte entries, at most 0x33), padding with 0xF0 0x21, then the page number
 * and a 0xD. These are the 51 songs of script_op_song_select_menu, which redraws this list as its
 * cursor moves and reads the chosen song's group from the same 3-byte entries. */
s32 script_op_song_list_text(MsgBuf *pkt) {
    WindowMenu *side = g_battle_mgr->menus[2];
    u8 *names = msg_get(g_battle_mgr->msgs, 0xB, 1, 0);
    s32 pos = 0;
    s32 page;
    s32 n;
    s32 i;

    if (side != NULL) {
        pos = side->cursor;
    }
    page = pos / 4;
    n = page * 4;
    for (i = 0; i < 4 && n < 0x33; i++, n++) {
        pkt->data[pkt->writePos++] = names[n * 3 + 1];
        pkt->data[pkt->writePos++] = names[n * 3 + 2];
    }
    for (; i < 4; i++) {
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0x21;
    }
    msg_buf_put_number(pkt, 2, page + 1, 2);
    msg_buf_put_number(pkt, 2, 0xD, 2);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_353BD0", script_op_song_list_text);
#endif

/* Writes 0x20 for side 0 (g_battle_state.vars.side), 0x21 for side 1. Returns 1. */
s32 func_00358160(MsgBuf *pkt) {
    if (g_battle_state.vars.side == 0) {
        pkt->data[pkt->writePos++] = 0x20;
    } else {
        pkt->data[pkt->writePos++] = 0x21;
    }
    return 1;
}

/* Message text (entry 130 of the 0x417200 table): a window of up to six rows of g_part_list for the
 * side g_battle_player, from the top row D_004934D4, wrapping by the count D_004934D6.
 * - Each row: a stack actor of the part (card part / 5, level and exp from the part record of the
 *   side's copy in g_battle_state_copies, actor_set_card), then 0, the side mark 0x9D or 0x9E, the
 *   card's glyph pair (card % 56, card / 56 + 0x14; card 0x115 shows (the player's element, 0x19)
 *   instead), its number as card / 156 and card % 156, and the actor's g_element_glyph; the gap
 *   0xF0 0x14 goes before the cursor's row (D_004934D2) and after the others.
 * - Missing rows as 1; scroll arrows 0x8A 0x8B when the count is over six.
 * - "cursor + 1 / count" with msg_buf_put_number_marked (style 6 for side 0, 0x11 for side 1). */
#ifdef NON_MATCHING
s32 script_op_side_part_list_window(MsgBuf *pkt) {
    Actor *copy;
    UnkTempActor tmp;
    u8 who;
    u16 rows;
    s32 row;
    s32 i;
    u16 card;

    __ct__9ActorBaseFv((u8 *)&tmp);
    __ct__7IntListFv(tmp.list);
    who = g_battle_player;
    tmp.info = &tmp.infoData;
    copy = (Actor *)&tmp;
    rows = g_actor_set.menu.count < 6 ? g_actor_set.menu.count : 6;
    row = g_actor_set.menu.unk04;
    for (i = 0; i < rows; i++, row++) {
        BattlePart *part;
        u16 id;

        if (row >= g_actor_set.menu.count) {
            row -= g_actor_set.menu.count;
        }
        id = g_part_list[row];
        part = &g_battle_state_copies.cur[who]->parts[id];
        copy->info->level = part->level;
        copy->info->exp = part->exp;
        card = id / 5;
        copy->info->owner = who;
        copy->info->bits10.bit3 = 0;
        actor_set_card(copy, card, 0);
        pkt->data[pkt->writePos++] = 0;
        if (who == 0) {
            pkt->data[pkt->writePos++] = 0x9D;
        } else {
            pkt->data[pkt->writePos++] = 0x9E;
        }
        if (g_actor_set.menu.index == row) {
            pkt->data[pkt->writePos++] = 0xF0;
            pkt->data[pkt->writePos++] = 0x14;
        }
        if (card == 0x115) {
            pkt->data[pkt->writePos++] = g_battle_state.players[who].element;
            pkt->data[pkt->writePos++] = 0x19;
        } else {
            pkt->data[pkt->writePos++] = card % 56;
            pkt->data[pkt->writePos++] = card / 56 + 0x14;
        }
        if (g_actor_set.menu.index != row) {
            pkt->data[pkt->writePos++] = 0xF0;
            pkt->data[pkt->writePos++] = 0x14;
        }
        msg_buf_put_u16(pkt, (card / 156) << 8 | card % 156);
        pkt->data[pkt->writePos++] = g_element_glyph[copy->element];
    }
    for (; i < 6; i++) {
        pkt->data[pkt->writePos++] = 1;
    }
    if (g_actor_set.menu.count > 6) {
        pkt->data[pkt->writePos++] = 0x8A;
        pkt->data[pkt->writePos++] = 0x8B;
        msg_buf_put_u16(pkt, rows * 0x30 + 0x28);
    } else {
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0xF0;
        msg_buf_put_u16(pkt, 0);
    }
    if (who == 0) {
        s16 y = rows * 0x30 + 0x2C;

        pkt->data[pkt->writePos++] = 0x22;
        pkt->data[pkt->writePos++] = 0x23;
        msg_buf_put_number_marked(pkt, 6, g_actor_set.menu.index + 1, 4, y);
        pkt->data[pkt->writePos++] = 0x10;
        msg_buf_put_u16(pkt, y);
        msg_buf_put_number_marked(pkt, 6, g_actor_set.menu.count, 0x204, y);
    } else {
        s16 y = rows * 0x30 + 0x2C;

        pkt->data[pkt->writePos++] = 0x24;
        pkt->data[pkt->writePos++] = 0x25;
        msg_buf_put_number_marked(pkt, 0x11, g_actor_set.menu.index + 1, 4, y);
        pkt->data[pkt->writePos++] = 0x1B;
        msg_buf_put_u16(pkt, y);
        msg_buf_put_number_marked(pkt, 0x11, g_actor_set.menu.count, 0x204, y);
    }
    __dt__7IntListFv(tmp.list, -1);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_353BD0", script_op_side_part_list_window);
#endif

#ifdef NON_MATCHING
/* Message text: a stack actor made from the current player's card part g_part_list[menu.index]
 * (level, exp, id / 5), then its side mark, level, exp and four stats, and its table letters. */
s32 script_op_status_preview_side_part(MsgBuf *pkt) {
    UnkTempActor tmp;
    Actor *copy;
    s32 side;
    s32 id;
    s8 n;
    BattlePart *part;

    __ct__9ActorBaseFv((u8 *)&tmp);
    __ct__7IntListFv(tmp.list);
    side = g_battle_state.vars.side;
    tmp.info = &tmp.infoData;
    id = g_part_list[g_actor_set.menu.index];
    part = &g_battle_state_copies.cur[side]->parts[id];
    tmp.info->level = part->level;
    tmp.info->exp = part->exp;
    tmp.info->owner = side;
    tmp.info->bits10.bit3 = 0;
    copy = (Actor *)&tmp;
    actor_set_card(copy, (u16)(id / 5), 0);
    if (side == 0) {
        pkt->data[pkt->writePos++] = 0x9D;
    } else {
        pkt->data[pkt->writePos++] = 0x9E;
    }
    pkt->data[pkt->writePos++] = 0xA;
    n = copy->info->level;
    pkt->data[pkt->writePos++] = n + 0x56;
    if (copy->info->level < 9) {
        msg_buf_put_digits(pkt, copy->info->exp, 3);
    } else {
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0x9B;
        pkt->data[pkt->writePos++] = 0xF0;
    }
    msg_buf_put_digits(pkt, (u16)copy->cost, 3);
    msg_buf_put_digits(pkt, copy->cardMaxHp, 4);
    msg_buf_put_digits(pkt, copy->cardAttack, 4);
    msg_buf_put_digits(pkt, copy->cardDefense, 4);
    pkt->data[pkt->writePos++] = g_element_glyph[copy->element];
    pkt->data[pkt->writePos++] = D_00424270[copy->element];
    pkt->data[pkt->writePos++] = D_00424280[copy->movePattern];
    n = D_004215D0[copy->movePattern];
    pkt->data[pkt->writePos++] = n + 1;
    pkt->data[pkt->writePos++] = D_00424280[copy->attackPattern];
    n = D_004215F0[copy->attackPattern];
    pkt->data[pkt->writePos++] = n + 1;
    __dt__7IntListFv(tmp.list, -1);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_353BD0", script_op_status_preview_side_part);
#endif

/* Writes the byte 0xA. Returns 1. */
s32 func_00358AD0(MsgBuf *pkt) {
    pkt->data[pkt->writePos++] = 0xA;
    return 1;
}

#ifdef NON_MATCHING
/* The ten digit glyphs (script_op_part_count_percent copies it to the stack). */
typedef struct UnkDigitGlyphs {
    u8 glyphs[10];
} UnkDigitGlyphs;
extern "C" const UnkDigitGlyphs D_00416D38;
/* Writes the part-count status line: 0xD or 0xE by g_battle_player, then three three-digit numbers
 * (g_part_counts->unk1E * 100 / unk20, unk1E, unk20) formatted in num and copied to pkt through the
 * digit glyph table, 0xF0 bytes kept as they are. Returns 1. */
s32 script_op_part_count_percent(MsgBuf *pkt, MsgBuf *num) {
    UnkDigitGlyphs digits = D_00416D38;
    s32 i;

    if (g_battle_player == 0) {
        pkt->data[pkt->writePos++] = 0xD;
    } else {
        pkt->data[pkt->writePos++] = 0xE;
    }
    msg_buf_put_number(num, 0, g_part_counts->unk1E * 100 / g_part_counts->unk20, 3);
    for (i = 0; i < 3; i++) {
        u8 c = num->data[num->readPos++];
        if (c == 0xF0) {
            pkt->data[pkt->writePos++] = c;
        } else {
            pkt->data[pkt->writePos++] = digits.glyphs[c];
        }
    }
    msg_buf_put_number(num, 0, g_part_counts->unk1E, 3);
    for (i = 0; i < 3; i++) {
        u8 c = num->data[num->readPos++];
        if (c == 0xF0) {
            pkt->data[pkt->writePos++] = c;
        } else {
            pkt->data[pkt->writePos++] = digits.glyphs[c];
        }
    }
    msg_buf_put_number(num, 0, g_part_counts->unk20, 3);
    for (i = 0; i < 3; i++) {
        u8 c = num->data[num->readPos++];
        if (c == 0xF0) {
            pkt->data[pkt->writePos++] = c;
        } else {
            pkt->data[pkt->writePos++] = digits.glyphs[c];
        }
    }
    for (; i < 3; i++) {
        pkt->data[pkt->writePos++] = 0xF0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_353BD0", script_op_part_count_percent);
#endif

/* Message text (entry 133 of the 0x417200 table) of the whole list g_part_list, up to 28 entries.
 * - A frame of glyphs in the two colours D_004934E5 + 0x28 and + 0x30, placed with
 *   msg_buf_put_u16 at offsets that grow with the list count D_004934D6 less 21.
 * - The colour's two letters (g_element_glyph, D_00424260 at D_004934E5).
 * - The number of the entry at the cursor D_004934D2 plus 0x1E, in one of three pages (prefix 0xF2
 *   above 0x100, 0xF1 above 0x80, else 0), or 0xF0 0x0F when the cursor is past the list or the
 *   entry is 0xFFFF.
 * - Each entry below the count as its card glyph pair (value % 56, value / 56 + 0x14), 0x1B 3 for 0xFFFF, with
 *   the gap 0xF0 3 after it, or before it for the cursor's entry; the rest of the 28 as two gaps. */
INCLUDE_ASM("asm/nonmatchings/game/game_353BD0", script_op_part_list_full);

#ifdef NON_MATCHING
/* Message text: a row of glyphs in the colour of the menu's first value, its two table letters,
 * the current card part's number (g_part_list[menu.index] + 0x1E in one of three pages, or none
 * past the list), then one of two endings by *flag. */
s32 func_00359380(MsgBuf *pkt, MsgBuf *text, u8 *flag) {
    u8 on = *flag;
    u8 sel = g_actor_set.menu.values[0];
    u8 lo = sel + 0x28;
    u8 hi = sel + 0x30;
    u16 id;
    u16 n;

    pkt->data[pkt->writePos++] = lo;
    pkt->data[pkt->writePos++] = lo;
    pkt->data[pkt->writePos++] = lo;
    pkt->data[pkt->writePos++] = lo;
    pkt->data[pkt->writePos++] = hi;
    pkt->data[pkt->writePos++] = hi;
    pkt->data[pkt->writePos++] = hi;
    pkt->data[pkt->writePos++] = hi;
    pkt->data[pkt->writePos++] = lo;
    pkt->data[pkt->writePos++] = lo;
    pkt->data[pkt->writePos++] = lo;
    pkt->data[pkt->writePos++] = lo;
    pkt->data[pkt->writePos++] = lo;
    pkt->data[pkt->writePos++] = lo;
    pkt->data[pkt->writePos++] = lo;
    pkt->data[pkt->writePos++] = lo;
    pkt->data[pkt->writePos++] = lo;
    pkt->data[pkt->writePos++] = lo;
    pkt->data[pkt->writePos++] = lo;
    pkt->data[pkt->writePos++] = hi;
    pkt->data[pkt->writePos++] = hi;
    pkt->data[pkt->writePos++] = hi;
    pkt->data[pkt->writePos++] = hi;
    pkt->data[pkt->writePos++] = hi;
    pkt->data[pkt->writePos++] = hi;
    pkt->data[pkt->writePos++] = hi;
    pkt->data[pkt->writePos++] = g_element_glyph[sel];
    pkt->data[pkt->writePos++] = D_00424260[sel];
    id = g_part_list[g_actor_set.menu.index];
    n = id + 0x1E;
    if (id != 0xFFFF && g_actor_set.menu.index < g_actor_set.menu.count) {
        if (n > 0x100) {
            pkt->data[pkt->writePos++] = 0xF2;
            pkt->data[pkt->writePos++] = n - 0x100;
        } else if (n > 0x80) {
            pkt->data[pkt->writePos++] = 0xF1;
            pkt->data[pkt->writePos++] = n - 0x80;
        } else {
            pkt->data[pkt->writePos++] = 0;
            pkt->data[pkt->writePos++] = n;
        }
    } else {
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0;
    }
    if (on == 0) {
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0xF;
        pkt->data[pkt->writePos++] = 0x16;
    } else {
        pkt->data[pkt->writePos++] = 0xE;
        pkt->data[pkt->writePos++] = 0x15;
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0xF0;
    }
    g_script_data.pos++;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_353BD0", func_00359380);
#endif

#ifdef NON_MATCHING
s32 func_003597E0(MsgBuf *pkt) {
    u16 id = g_part_list[g_actor_set.menu.index];
    u8 *tab = msg_get(g_battle_mgr->msgs, 0xB, 0, 0);
    s32 off;
    msg_buf_put_digits(pkt, id, 3);
    off = id * 8;
    msg_buf_put_digits(pkt, ((s16 *)(off + tab))[1], 3);
    msg_buf_put_digits(pkt, ((s16 *)(off + tab))[2], 3);
    msg_buf_put_digits(pkt, ((s16 *)(off + tab))[3], 3);
    msg_buf_put_digits(pkt, *(u16 *)(tab + off), 3);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_353BD0", func_003597E0);
#endif

s32 script_op_nop_417200_136(void) {
    return 1;
}

s32 script_op_nop_417200_137(void) {
    return 1;
}

s32 script_op_nop_417200_138(void) {
    return 1;
}

s32 script_op_nop_417200_139(void) {
    return 1;
}

s32 script_op_nop_417200_140(void) {
    return 1;
}

s32 script_op_nop_417200_141(void) {
    return 1;
}

s32 script_op_nop_417200_142(void) {
    return 1;
}

s32 script_op_nop_417200_143(void) {
    return 1;
}

/* The current actor's (g_actor_selection.current) stat line after refreshing its stats: owner + 0xA, the code 0x59,
 * the stats at 0x14A and 0x162, then the sign (0x9B below, 0xF0 equal, 0x7F above) and size of the
 * difference, placed right-aligned from x = 0xE0 (owner 0) or 0x48. Returns 1. */
#ifdef NON_MATCHING
s32 script_op_current_actor_stat_diff(MsgBuf *pkt) {
    Actor *actor = &g_board_actors[g_actor_selection.current];
    ActorInfo *info = actor->info;
    s32 id = info->id;
    s32 diff; /* the game reads it unset when the card has bit 3 set */
    s32 x;
    s32 owner;
    if (info->bits10.bit3 == 0) {
        actor_set_card(actor, (u16)id, 0);
        actor_add_tile_bonus(actor, g_battle_state.vars.bonusTile, 1);
        actor_add_cell_bonus(actor, 1);
        actor_effect_apply(actor);
        actor_clamp_stats(actor);
        owner = (s8)actor->info->owner;
        pkt->data[pkt->writePos++] = owner + 0xA;
        pkt->data[pkt->writePos++] = 0x59;
        msg_buf_put_digits(pkt, actor->cardAttack, 4);
        msg_buf_put_digits(pkt, actor->cardBaseAttack, 4);
        diff = actor->cardAttack - actor->cardBaseAttack;
    }
    if (diff < 0) {
        pkt->data[pkt->writePos++] = 0x9B;
        diff = -diff;
    } else if (diff == 0) {
        pkt->data[pkt->writePos++] = 0xF0;
    } else {
        pkt->data[pkt->writePos++] = 0x7F;
    }
    x = actor->info->owner == 0 ? 0xE0 : 0x48;
    if (diff >= 0x3E8) {
        msg_buf_put_u16(pkt, x);
    } else if (diff >= 0x64) {
        msg_buf_put_u16(pkt, x + 0xC);
    } else if (diff >= 0xA) {
        msg_buf_put_u16(pkt, x + 0x18);
    } else {
        msg_buf_put_u16(pkt, x + 0x24);
    }
    msg_buf_put_digits(pkt, diff, 4);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_353BD0", script_op_current_actor_stat_diff);
#endif

/* script_op_current_actor_stat_diff's line for actor D_00505220 (the target of script_op_attack_preview) with the code 0x5A and
 * the stats at 0x14C and 0x164, or, for a card with info bit 3 of 0x10, 0x148 against word 8 of card
 * record g_card_data[0x116 + byte 0x11 of its own record]. Returns 1. */
#ifdef NON_MATCHING
s32 script_op_target_stat_diff(MsgBuf *pkt) {
    Actor *actor = &g_board_actors[D_00505220];
    ActorInfo *info = actor->info;
    u16 id = info->id;
    s32 diff;
    s32 x;
    s32 owner;
    if (info->bits10.bit3 == 0) {
        actor_set_card(actor, id, 0);
        actor_add_tile_bonus(actor, g_battle_state.vars.bonusTile, 1);
        actor_add_cell_bonus(actor, 1);
        actor_effect_apply(actor);
        actor_clamp_stats(actor);
        owner = (s8)actor->info->owner;
        pkt->data[pkt->writePos++] = owner + 0xA;
        pkt->data[pkt->writePos++] = 0x5A;
        msg_buf_put_digits(pkt, actor->cardDefense, 4);
        msg_buf_put_digits(pkt, actor->cardBaseDefense, 4);
        diff = actor->cardDefense - actor->cardBaseDefense;
    } else {
        CardData *card = &g_card_data[g_card_data[id].unk11 + 0x116];
        actor_set_card(actor, id, 0);
        actor_add_tile_bonus(actor, g_battle_state.vars.bonusTile, 1);
        actor_add_cell_bonus(actor, 1);
        actor_effect_apply(actor);
        actor_clamp_stats(actor);
        owner = (s8)actor->info->owner;
        pkt->data[pkt->writePos++] = owner + 0xA;
        pkt->data[pkt->writePos++] = 0x5A;
        msg_buf_put_digits(pkt, actor->variantDefense, 4);
        msg_buf_put_digits(pkt, card->defense, 4);
        diff = actor->variantDefense - card->defense;
    }
    x = actor->info->owner == 0 ? 0xE0 : 0x48;
    if (diff < 0) {
        pkt->data[pkt->writePos++] = 0x9B;
        diff = -diff;
    } else if (diff == 0) {
        pkt->data[pkt->writePos++] = 0xF0;
    } else {
        pkt->data[pkt->writePos++] = 0x7F;
    }
    if (diff >= 0x3E8) {
        msg_buf_put_u16(pkt, x);
    } else if (diff >= 0x64) {
        msg_buf_put_u16(pkt, x + 0xC);
    } else if (diff >= 0xA) {
        msg_buf_put_u16(pkt, x + 0x18);
    } else {
        msg_buf_put_u16(pkt, x + 0x24);
    }
    msg_buf_put_digits(pkt, diff, 4);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_353BD0", script_op_target_stat_diff);
#endif

/* The element relation of the current actor (g_actor_selection.current) to actor D_00505220 through the table
 * D_00416CB0: 0 0 when the table maps the current actor's element to the other's, 0 1 for the other way
 * round, 1 0 for neither. Returns 1. */
#ifdef NON_MATCHING
s32 script_op_element_relation(MsgBuf *pkt) {
    Actor *p = &g_board_actors[g_actor_selection.current];
    Actor *q = &g_board_actors[D_00505220];
    u8 a = p->element;
    u8 b = q->element;
    if (D_00416CB0[a] == b) {
        pkt->data[pkt->writePos++] = 0;
        pkt->data[pkt->writePos++] = 0;
    } else if (D_00416CB0[b] == a) {
        pkt->data[pkt->writePos++] = 0;
        pkt->data[pkt->writePos++] = 1;
    } else {
        pkt->data[pkt->writePos++] = 1;
        pkt->data[pkt->writePos++] = 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_353BD0", script_op_element_relation);
#endif

/* script_op_element_relation with the two actors swapped (actor D_00505220 against the current one). Returns 1. */
#ifdef NON_MATCHING
s32 script_op_element_relation_reverse(MsgBuf *pkt) {
    Actor *p = &g_board_actors[D_00505220];
    Actor *q = &g_board_actors[g_actor_selection.current];
    u8 a = p->element;
    u8 b = q->element;
    if (D_00416CB0[a] == b) {
        pkt->data[pkt->writePos++] = 0;
        pkt->data[pkt->writePos++] = 0;
    } else if (D_00416CB0[b] == a) {
        pkt->data[pkt->writePos++] = 0;
        pkt->data[pkt->writePos++] = 1;
    } else {
        pkt->data[pkt->writePos++] = 1;
        pkt->data[pkt->writePos++] = 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_353BD0", script_op_element_relation_reverse);
#endif

/* The attack preview of the current actor (g_actor_selection.current) on actor D_00505220: the attacker's side,
 * both element glyphs, the values battle_attack_calc and battle_attack_roll give (hit.unk04 twice and
 * the damage, the field layout by the attacker's side), then the target's HP and maximum HP. Returns 1. */
#ifdef NON_MATCHING
s32 script_op_attack_preview(MsgBuf *pkt) {
    Actor *attacker = &g_board_actors[g_actor_selection.current];
    Actor *target = &g_board_actors[D_00505220];
    AttackSideState hit;
    if (attacker->info->owner == 0) {
        pkt->data[pkt->writePos++] = 0;
    } else {
        pkt->data[pkt->writePos++] = 1;
    }
    pkt->data[pkt->writePos++] = g_element_glyph[attacker->element];
    pkt->data[pkt->writePos++] = g_element_glyph[target->element];
    battle_attack_calc(&hit, attacker, target, 0, 0);
    battle_attack_roll(&hit, attacker, target, 0, 0);
    if (attacker->info->owner == 0) {
        msg_buf_put_number(pkt, 0, hit.effectiveAttack, 4);
        msg_buf_put_number(pkt, 0, hit.effectiveAttack, 4);
        msg_buf_put_number(pkt, 0xA, hit.damage, 0x204);
    } else {
        msg_buf_put_number(pkt, 0, hit.effectiveAttack, 0x204);
        msg_buf_put_number(pkt, 0, hit.effectiveAttack, 0x204);
        msg_buf_put_number(pkt, 0xA, hit.damage, 4);
    }
    msg_buf_put_digits(pkt, target->info->hp, 4);
    msg_buf_put_digits(pkt, target->maxHp, 4);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_353BD0", script_op_attack_preview);
#endif

s32 script_op_nop_417200_149(void) {
    return 1;
}

s32 script_op_nop_417200_150(void) {
    return 1;
}

s32 script_op_nop_417200_151(void) {
    return 1;
}
