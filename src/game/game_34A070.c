#include "common.h"
#include "game/message.h"
#include "alchemy/igMemoryPool.h"
#include "game/shop.h"
#include "game/battle.h"
#include "game/actor.h"
#include "game/cardman.h"
#include "game/card.h"
#include "game/board.h"
#include "game/flags.h"

/* Script command handlers of the table at g_battle_screen_ops (docs/units.md): each builds the command
 * packet or the text of a battle screen in its two byte streams and returns 1. This unit has the
 * battle name boxes, the card and part list windows, name entry, the actor status and level-up lines,
 * the reward money, the player's points and the shop's part counts.
 *
 * Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

extern "C" {
extern u8 g_battle_player;
}
extern "C" {
extern u8 D_00424220[];
extern u8 D_00424240[];
extern u8 D_00424270[];
extern u8 D_00424280[];
extern s8 D_004215D0[];
extern s8 D_004215F0[];
void actor_set_card(Actor *actor, u16 id, s32 mode);
void actor_add_tile_bonus(Actor *actor, u8 id, s32 setElement);
}
extern "C" {
extern u16 D_005051A8;
void *xform_move_to(Actor *actor, Actor *target, s32 c, s32 d);
}
extern "C" {
extern u8 D_00424260[];
}
extern "C" {
extern u8 g_turn_order_page;
}
typedef struct UnkShopItem {
    /* 0x0 */ u16 id;
    /* 0x2 */ Flags8 mark; /* bit 1 marked, bit 2 newly changed (script_op_element_choice_list_rows) */
    /* 0x3 */ char pad3[3];
} UnkShopItem;

extern "C" {
/* Message functions declared per unit (game/message.h says why); the definitions take s32. */
u8 *msg_get(MsgTable *table, s32 group, s32 n, s32 *size);
/* View: game_30A050 defines it with an s32 value. */
void msg_buf_put_u16(MsgBuf *buf, u16 value);

extern UnkShopItem *g_shop_card_list;
extern u8 D_00416BC0[];
extern u8 D_00416CB0[];
extern u8 D_00416CC0[];
extern u8 g_element_glyph[];
extern u8 D_00424268[];
extern u8 D_00505220;
extern s8 D_00504180;
extern u16 g_side_level_sum;
extern u16 g_money_reward_base;
extern u16 g_money_reward_bonus;
extern u16 g_money_reward;
extern u8 D_005051AA;
extern u8 D_005051C0[];
extern u8 g_turn_order_winner;
extern u8 g_turn_order_column;

s32 script_op_attacker_name(MsgBuf *pkt, MsgBuf *text);
s32 script_op_target_name(MsgBuf *pkt, MsgBuf *text);
s32 func_0034A3B0(MsgBuf *pkt, MsgBuf *text);
s32 func_0034A4F0(MsgBuf *pkt, MsgBuf *text);
s32 func_0034A6D0(MsgBuf *pkt);
s32 func_0034BA70(MsgBuf *pkt);
s32 script_op_name_entry_text(MsgBuf *pkt, MsgBuf *text);
s32 script_op_name_entry_cursor(MsgBuf *pkt);
s32 func_0034C5D0(MsgBuf *pkt);
s32 script_op_target_side_elements(MsgBuf *pkt);
s32 script_op_side_level_sum_text(MsgBuf *pkt);
s32 script_op_selected_actor_exp(MsgBuf *pkt);
s32 script_op_selected_next_level_change(MsgBuf *pkt);
s32 script_op_selected_actor_exp_gain(MsgBuf *pkt);
s32 script_op_selected_actor_card(MsgBuf *pkt);
s32 func_0034DF70(MsgBuf *pkt);
s32 func_0034F110(MsgBuf *pkt);
s32 func_0034F770(MsgBuf *pkt);
s32 script_op_money_reward_base(MsgBuf *pkt);
s32 script_op_money_reward_bonus(MsgBuf *pkt);
s32 script_op_money_reward_total(MsgBuf *pkt);
s32 script_op_list_sort_key(MsgBuf *pkt);
s32 script_op_list_window_height(MsgBuf *pkt);
s32 func_0034FFD0(MsgBuf *pkt);
s32 func_00350A70(MsgBuf *pkt);
s32 script_op_menu_cursor_pos(MsgBuf *pkt);
s32 script_op_menu_column_pos(MsgBuf *pkt);
s32 script_op_player_points_bar(MsgBuf *pkt);
s32 script_op_player_points_gain(MsgBuf *pkt);
s32 script_op_shop_card_stats(MsgBuf *pkt);
s32 script_op_player_name(MsgBuf *pkt, MsgBuf *text);
s32 script_op_part_counts_money(MsgBuf *pkt);
s32 func_003525C0(MsgBuf *pkt);
void textbuf_put_digits5(MsgBuf *pkt, s32 value);
s32 script_op_money_after_pay(MsgBuf *pkt);
s32 func_00353100(MsgBuf *pkt);
s32 script_op_money_after_receive(MsgBuf *pkt);
s32 script_op_item_list_window(void); s32 script_op_player_name_line(MsgBuf *pkt, MsgBuf *text); s32 script_op_card_list_window(MsgBuf *pkt); s32 script_op_item_list_window_at_cursor(void);
s32 script_op_target_status(void); s32 script_op_nop_417200_42(void); s32 script_op_nop_417200_43(void); s32 script_op_player_first_actor_level(MsgBuf *pkt);
s32 script_op_player_field_actor_list(MsgBuf *pkt); s32 script_op_nop_417200_50(void); s32 script_op_level_up_stats(MsgBuf *pkt);
s32 battle_screen_points_setup_panel(void); s32 script_op_nop_417200_55(void); s32 script_op_points_edit_status(void); s32 script_op_nop_417200_59(void);
s32 script_op_nop_417200_63(void); s32 script_op_card_list_rows(void); s32 script_op_selected_actor_status(MsgBuf *pkt); s32 script_op_status_preview_cell(MsgBuf *pkt);
s32 script_op_status_preview_card(MsgBuf *pkt); s32 script_op_turn_order_tiles(void); s32 script_op_menu_cursor_frames(MsgBuf *pkt); s32 script_op_element_choice_list_rows(MsgBuf *pkt);
s32 script_op_shop_card_list_rows(MsgBuf *pkt); s32 script_op_status_preview_list_card(MsgBuf *pkt); s32 script_op_part_list_rows(void); s32 script_op_status_preview_part(MsgBuf *pkt);

}

/* A box as wide as the name of g_attack.attacker's monster (message group 2: its card id, or for card
 * 0x115 the tier name 0x136 + 4 * element + tier), centred at x = 0x140, and the name as text. Returns 1. */
s32 script_op_attacker_name(MsgBuf *pkt, MsgBuf *text) {
    s32 msg;
    Actor *actor = g_attack.attacker;
    MsgWindow *mem = (MsgWindow *)operator_new(0x1A64);
    MsgWindow *font = mem;
    ActorInfo *info;
    u16 id;
    s32 width;
    s32 box;

    if (mem != NULL) {
        font = msg_window_init(mem, 0x280, 0x20);
    }
    info = actor->info;
    id = info->id;
    if (id == 0x115) {
        s32 level = info->level;
        u8 tier;
        if (level < 3) {
            tier = 0;
        } else if (level < 6) {
            tier = 1;
        } else if (level < 8) {
            tier = 2;
        } else {
            tier = 3;
        }
        msg = (u16)(tier + (actor->element * 4 + 0x136));
    } else {
        msg = id;
    }
    width = (u16)(msg_line_width(font, msg_get(g_battle_mgr->msgs, 2, msg, 0), 0) + 0x2A);
    box = (width + 0x47) / 8 * 8;
    packet_put_box(pkt, 0x140 - box / 2, 0, box, 0x30);
    msg_buf_put_u16(pkt, 0x140 - width / 2);
    msg_buf_put_u16(pkt, 0);
    msg_buf_put_msg(text, 2, msg, 0);
    msg_window_delete(font, 1);
    return 1;
}

/* script_op_attacker_name for the attack's target (g_attack.target). Returns 1. */
s32 script_op_target_name(MsgBuf *pkt, MsgBuf *text) {
    s32 msg;
    Actor *actor = g_attack.target;
    MsgWindow *mem = (MsgWindow *)operator_new(0x1A64);
    MsgWindow *font = mem;
    ActorInfo *info;
    u16 id;
    s32 width;
    s32 box;

    if (mem != NULL) {
        font = msg_window_init(mem, 0x280, 0x20);
    }
    info = actor->info;
    id = info->id;
    if (id == 0x115) {
        s32 level = info->level;
        u8 tier;
        if (level < 3) {
            tier = 0;
        } else if (level < 6) {
            tier = 1;
        } else if (level < 8) {
            tier = 2;
        } else {
            tier = 3;
        }
        msg = (u16)(tier + (actor->element * 4 + 0x136));
    } else {
        msg = id;
    }
    width = (u16)(msg_line_width(font, msg_get(g_battle_mgr->msgs, 2, msg, 0), 0) + 0x2A);
    box = (width + 0x47) / 8 * 8;
    packet_put_box(pkt, 0x140 - box / 2, 0, box, 0x30);
    msg_buf_put_u16(pkt, 0x140 - width / 2);
    msg_buf_put_u16(pkt, 0);
    msg_buf_put_msg(text, 2, msg, 0);
    msg_window_delete(font, 1);
    return 1;
}

/* A box as wide as message info->unk16 (group 2) of the attack's target, centred at x = 0x140, and that
 * message as text; what unk16 names is not known yet. Returns 1. */
s32 func_0034A3B0(MsgBuf *pkt, MsgBuf *text) {
    Actor *actor = g_attack.target;
    MsgWindow *mem = (MsgWindow *)operator_new(0x1A64);
    MsgWindow *font = mem;
    s32 msg;
    s32 width;
    s32 box;

    if (mem != NULL) {
        font = msg_window_init(mem, 0x280, 0x20);
    }
    msg = actor->info->effectCard;
    width = (u16)(msg_line_width(font, msg_get(g_battle_mgr->msgs, 2, msg, 0), 0) + 0x2A);
    box = (width + 0x47) / 8 * 8;
    packet_put_box(pkt, 0x140 - box / 2, 0, box, 0x30);
    msg_buf_put_u16(pkt, 0x140 - width / 2);
    msg_buf_put_u16(pkt, 0);
    msg_buf_put_msg(text, 2, msg, 0);
    msg_window_delete(font, 1);
    return 1;
}

/* A two-line box for the attack's target: message 0x402 of group 6 above message info->unk16 (group 2)
 * followed by 0x404, as wide as the wider line and centred at x = 0x140. Returns 1. */
s32 func_0034A4F0(MsgBuf *pkt, MsgBuf *text) {
    u16 width1;
    Actor *actor = g_attack.target;
    MsgWindow *mem = (MsgWindow *)operator_new(0x1A64);
    MsgWindow *font = mem;
    s32 msg;
    u16 width2;
    u16 width;
    s32 box;

    if (mem != NULL) {
        font = msg_window_init(mem, 0x280, 0x20);
    }
    msg = actor->info->effectCard;
    width1 = (u16)msg_line_width(font, msg_get(g_battle_mgr->msgs, 6, 0x402, 0), 0);
    width2 = (u16)msg_line_width(font, msg_get(g_battle_mgr->msgs, 2, msg, 0), 0);
    width2 += (u16)msg_line_width(font, msg_get(g_battle_mgr->msgs, 6, 0x404, 0), 0);
    width = width2 < width1 ? width1 : width2;
    box = (width + 0x47) / 8 * 8;
    packet_put_box(pkt, 0x140 - box / 2, 0, box, 0x50);
    msg_buf_put_u16(pkt, 0x140 - width1 / 2);
    msg_buf_put_msg(text, 2, msg, 0);
    msg_buf_put_u16(pkt, 0x140 - width2 / 2);
    msg_window_delete(font, 1);
    return 1;
}

/* Writes 1 when the memory card manager has a slot set (g_card_manager.slot), else 2. Returns 1. */
s32 func_0034A6D0(MsgBuf *pkt) {
    if (g_card_manager.slot != 0) {
        msg_buf_put_u16(pkt, 1);
    } else {
        msg_buf_put_u16(pkt, 2);
    }
    return 1;
}

/* The part list window: like script_op_card_list_window over the list g_menu_list with the same cursor, top row, count
 * and sort key, but each row is a stack actor built from part slot n of player g_battle_player's record
 * (actor_set_card, actor_add_tile_bonus), with a mark from the slot's bit at g_battle_state + 0x2D8 + 4n. Which
 * screen shows it is not confirmed. Returns 1. */
INCLUDE_ASM("asm/nonmatchings/game/game_34A070", script_op_item_list_window);

/* The name line of player g_battle_player: a window as wide as the player's name (or its message
 * when switch 0x445 is not 2), the side's colour bytes and the player's two counters. */
s32 script_op_player_name_line(MsgBuf *pkt, MsgBuf *text) {
    s32 who = g_battle_player;
    s32 width;
    u8 msg0 = g_battle_state.players[0].character;
    u8 msg1 = g_battle_state.players[1].character;
    MsgWindow *mem = (MsgWindow *)operator_new(0x1A64);
    MsgWindow *font = mem;
    s32 height;

    if (mem != NULL) {
        font = msg_window_init(mem, 0x140, 0x40);
    }
    if (who == 0) {
        if (flag_get_number(0x445, 2) == 2) {
            width = msg_line_width(font, g_battle_state.player0Name, 0);
        } else {
            width = msg_line_width(font, msg_get(g_battle_mgr->msgs, 1, msg0, 0), 0);
        }
        msg_window_delete(font, 1);
        pkt->data[pkt->writePos++] = 0x9D;
        pkt->data[pkt->writePos++] = 0x9D;
    } else {
        if (flag_get_number(0x445, 2) == 2) {
            width = msg_line_width(font, g_battle_state.players[0].unk2C, 0);
        } else {
            width = msg_line_width(font, msg_get(g_battle_mgr->msgs, 1, msg1, 0), 0);
        }
        msg_window_delete(font, 1);
        pkt->data[pkt->writePos++] = 0x9E;
        pkt->data[pkt->writePos++] = 0x9E;
    }
    msg_buf_put_u16(pkt, (width + 0x30) * 256 / 8);
    height = (width + 0x28) * 256 / 8;
    msg_buf_put_u16(pkt, height);
    msg_buf_put_u16(pkt, height);
    if (who == 0) {
        pkt->data[pkt->writePos++] = 0x17;
    } else {
        pkt->data[pkt->writePos++] = 0x18;
    }
    msg_buf_put_u16(pkt, width + 0x30);
    msg_buf_put_u16(pkt, width + 0x28);
    msg_buf_put_u16(pkt, width + 0x28);
    pkt->data[pkt->writePos++] = g_element_glyph[g_battle_state.players[who].element];
    pkt->data[pkt->writePos++] = D_00424260[g_battle_state.players[who].element];
    msg_buf_put_digits(pkt, g_battle_state.players[who].gain, 3);
    if (who == 0) {
        if (flag_get_number(0x445, 2) == 2) {
            msg_buf_put_u16(pkt, 0x3F);
            msg_buf_put_text(text, g_battle_state.player0Name);
            text->data[text->writePos++] = 0x1F;
        } else {
            msg_buf_put_u16(pkt, msg0);
        }
    } else {
        if (flag_get_number(0x445, 2) == 2) {
            msg_buf_put_u16(pkt, 0x3F);
            msg_buf_put_text(text, g_battle_state.players[0].unk2C);
            text->data[text->writePos++] = 0x1F;
        } else {
            msg_buf_put_u16(pkt, msg1);
        }
    }
    if (who == 0) {
        pkt->data[pkt->writePos++] = 0x86;
    } else {
        pkt->data[pkt->writePos++] = 0x87;
    }
    msg_buf_put_digits(pkt, g_battle_state.players[who].pointsBound, 3);
    return 1;
}

/* The card list window (list g_menu_list, cursor D_004934D2, top row D_004934D4, count D_004934D6, sort
 * key D_004934ED): the sort key, a height for up to five rows, "cursor + 1 / count" in digits, then the
 * visible rows from the top row (wrapping) with mark 0x6F for an actor that actor_can_act allows, its
 * level, card id and stats. Returns 1. */
#ifdef NON_MATCHING
s32 script_op_card_list_window(MsgBuf *pkt) {
    u16 count = g_actor_set.menu.count;
    u16 rows = 5;
    MsgBuf *digits = UnkTextBuf_create();
    s32 row;
    s32 base;
    s32 height;
    s32 i;

    if (count < 5) {
        rows = count;
    }
    row = g_actor_set.menu.unk04;
    base = rows * 0x38;
    height = base + 0x64;
    pkt->data[pkt->writePos++] = g_actor_set.menu.sortKey.value;
    msg_buf_put_u16(pkt, height);
    msg_buf_put_digits(digits, g_actor_set.menu.index + 1, 2);
    pkt->data[pkt->writePos++] = digits->data[digits->readPos++];
    msg_buf_put_u16(pkt, height);
    pkt->data[pkt->writePos++] = digits->data[digits->readPos++];
    msg_buf_put_u16(pkt, height);
    msg_buf_put_digits(digits, count, 2);
    pkt->data[pkt->writePos++] = digits->data[digits->readPos++];
    msg_buf_put_u16(pkt, height);
    pkt->data[pkt->writePos++] = digits->data[digits->readPos++];
    msg_buf_put_u16(pkt, base + 0x6C);
    msg_buf_put_u16(pkt, base + 0x80);
    msg_buf_put_u16(pkt, base + 0x88);
    for (i = 0; i < rows; i++) {
        Actor *actor;
        u16 id;

        row %= count;
        actor = &g_board_actors[g_menu_list.entries[row]];
        id = actor->info->id;
        pkt->data[pkt->writePos++] = 0;
        if (actor_can_act(actor)) {
            pkt->data[pkt->writePos++] = 0x6F;
            if (row == g_actor_set.menu.index) {
                pkt->data[pkt->writePos++] = 0xF0;
            } else {
                pkt->data[pkt->writePos++] = 0x6F;
            }
            pkt->data[pkt->writePos++] = 0xF0;
        } else {
            pkt->data[pkt->writePos++] = 0x6F;
            pkt->data[pkt->writePos++] = 0xF0;
            if (row == g_actor_set.menu.index) {
                pkt->data[pkt->writePos++] = 0xF0;
            } else {
                pkt->data[pkt->writePos++] = 0x6F;
            }
        }
        if (row == g_actor_set.menu.index) {
            msg_buf_put_u16(pkt, 0xF0);
        }
        if (id == 0x115) {
            pkt->data[pkt->writePos++] = g_battle_state.players[actor->info->owner].element;
            pkt->data[pkt->writePos++] = 0x19;
        } else if (actor->info->bits10.bit3) {
            pkt->data[pkt->writePos++] = actor->element + 8;
            pkt->data[pkt->writePos++] = 0x19;
        } else {
            pkt->data[pkt->writePos++] = id % 56;
            pkt->data[pkt->writePos++] = id / 56 + 0x14;
        }
        if (row != g_actor_set.menu.index) {
            msg_buf_put_u16(pkt, 0xF0);
        }
        msg_buf_put_number(pkt, 0x56, actor->info->level, 1);
        msg_buf_put_u16(pkt, (id / 156) << 8 | id % 156);
        pkt->data[pkt->writePos++] = g_element_glyph[actor->element];
        msg_buf_put_number_capped(pkt, actor->info->hp, 4, -1);
        msg_buf_put_u16(pkt, actor->info->hp * 0x600 / actor->maxHp);
        msg_buf_put_number_capped(pkt, (u16)actor->cost, 3, -1);
        row++;
    }
    for (; i < 5; i++) {
        pkt->data[pkt->writePos++] = 1;
    }
    msg_buf_delete(digits, 1);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_34A070", script_op_card_list_window);
#endif

/* Writes 1 when game flag 0x441 or 0x4A7 is set, else 0. Returns 1. */
s32 func_0034BA70(MsgBuf *pkt) {
    if (flag_test(0x441) != 0 || flag_test(0x4A7) != 0) {
        pkt->data[pkt->writePos++] = 1;
    } else {
        pkt->data[pkt->writePos++] = 0;
    }
    return 1;
}

/* script_op_item_list_window's part list window with each row's stack actor also placed at the board cursor cell
 * g_board_marker.cell through actor_add_cell_bonus_at before its stats are written. Returns 1. */
INCLUDE_ASM("asm/nonmatchings/game/game_34A070", script_op_item_list_window_at_cursor);

/* The name-entry field: the pixel width of player 0's name g_battle_state.unk8A0 (+0x28), led by the caret
 * command 0x2D while the name is under 0x108 pixels and menu value 5 is 0 (0xF0 otherwise), and the
 * name as text. Returns 1. */
s32 script_op_name_entry_text(MsgBuf *pkt, MsgBuf *text) {
    u8 *name = g_battle_state.player0Name;
    MsgWindow *mem = (MsgWindow *)operator_new(0x1A64);
    MsgWindow *font = mem;
    s32 width;

    if (mem != NULL) {
        font = msg_window_init(mem, 0x280, 0x28);
    }
    width = (u16)msg_line_width(font, name, 0);
    if (width < 0x108 && g_actor_set.menu.values[5] == 0) {
        pkt->data[pkt->writePos++] = 0x2D;
        msg_buf_put_u16(pkt, width + 0x28);
    } else {
        pkt->data[pkt->writePos++] = 0xF0;
        msg_buf_put_u16(pkt, width + 0x28);
    }
    msg_buf_put_text(text, name);
    text->data[text->writePos++] = 0x1F;
    msg_window_delete(font, 1);
    return 1;
}

/* The name-entry cursor on the letter grid D_00416BC0 (17 columns; menu value 1 is the column, 2 the
 * row): command 0x31 at x = 0x202 on a blank (0x20) cell, else 0x30 at the column's x in one of three
 * blocks of six. Returns 1. */
s32 script_op_name_entry_cursor(MsgBuf *pkt) {
    s32 col = g_actor_set.menu.values[1];
    s32 row = g_actor_set.menu.values[2];
    if (*(D_00416BC0 + col + row * 0x11) == 0x20) {
        pkt->data[pkt->writePos++] = 0x31;
        msg_buf_put_u16(pkt, 0x202);
        msg_buf_put_u16(pkt, row * 0x2C + 0x24);
    } else if (col < 6) {
        pkt->data[pkt->writePos++] = 0x30;
        msg_buf_put_u16(pkt, col * 0x1C + 0x30);
        msg_buf_put_u16(pkt, row * 0x2C + 0x24);
    } else if (col < 0xC) {
        pkt->data[pkt->writePos++] = 0x30;
        msg_buf_put_u16(pkt, (col - 6) * 0x1C + 0xE8);
        msg_buf_put_u16(pkt, row * 0x2C + 0x24);
    } else {
        pkt->data[pkt->writePos++] = 0x30;
        msg_buf_put_u16(pkt, (col - 0xC) * 0x1C + 0x1A0);
        msg_buf_put_u16(pkt, row * 0x2C + 0x24);
    }
    return 1;
}

/* Writes 0xAD when game flag 0x43C is set, else 0xAC. Returns 1. */
s32 func_0034C5D0(MsgBuf *pkt) {
    if (flag_test(0x43C) != 0) {
        pkt->data[pkt->writePos++] = 0xAD;
    } else {
        pkt->data[pkt->writePos++] = 0xAC;
    }
    return 1;
}

/* The status line of actor D_00505220 (the target of script_op_attack_preview), in the layout of
 * the status-line commands above; operand byte 0 is a mode 0-4. Returns 1.
 * Starts with the side mark (0x9D for owner 0, else 0x9E), then refreshes the actor's stats in
 *   place: actor_set_card (mode 0), the tile bonus of vars.unk14E (vars.unk146 9 and 0xE on cells
 *   with byte 0x0E bit 6) and actor_clamp_stats; modes other than 4 add actor_add_cell_bonus and
 *   actor_effect_apply.
 * The line: owner + 0xA, the element glyphs (g_element_glyph/D_00424260 with code 0xF60, or
 *   0xF9C for a card with info bit 3 that is not 0x115), the level glyph (level + 0x56), the cost
 *   (0x140) in 3 digits and 4-digit values from 0x142, 0x144, the HP and 0x138 (or 0x15A, 0x148,
 *   the HP and 0x13C; mode 4 shows the maximum 0x138 or 0x13C twice), then the move and attack
 *   pattern bytes (D_00424280, D_004215D0/D_004215F0 + 1; the masters 0 and 16 show 0xF0 0x9B
 *   for the attack).
 * Ends by mode: 0xF0 (modes 0 and 4, or 1 when the target is not owned by g_battle_player) or
 *   0x2E, and the codes 0xF0 0x54 (mode 1), 0xA4 0x6C (2), 0xF0 0x6C (3) or 0 0. */
INCLUDE_ASM("asm/nonmatchings/game/game_34A070", script_op_target_status);

/* The side mark of actor D_00505220 (0x9D twice for owner 0, 0x9E for the other side), then the glyphs
 * of its element through the tables D_00416CB0 and D_00416CC0. Returns 1. */
s32 script_op_target_side_elements(MsgBuf *pkt) {
    Actor *actor = &g_board_actors[D_00505220];
    if (actor->info->owner == 0) {
        pkt->data[pkt->writePos++] = 0x9D;
        pkt->data[pkt->writePos++] = 0x9D;
    } else {
        pkt->data[pkt->writePos++] = 0x9E;
        pkt->data[pkt->writePos++] = 0x9E;
    }
    pkt->data[pkt->writePos++] = g_element_glyph[D_00416CB0[actor->element]];
    pkt->data[pkt->writePos++] = g_element_glyph[D_00416CC0[actor->element]];
    return 1;
}

s32 script_op_nop_417200_42(void) {
    return 1;
}

s32 script_op_nop_417200_43(void) {
    return 1;
}

/* Writes g_side_level_sum, the sum script_op_side_level_sum_transfer hands out to the side's
 * actors, as a three-digit number with glyph base 0x56. Returns 1. */
s32 script_op_side_level_sum_text(MsgBuf *pkt) {
    msg_buf_put_number(pkt, 0x56, g_side_level_sum, 3);
    return 1;
}

/* The level line of player g_battle_player's first actor (16 actors a side): its level and exp, or
 * the maximum-level text at level 9, then the two positions by the actor's word 0x156 (1 is
 * set to 2 here). */
s32 script_op_player_first_actor_level(MsgBuf *pkt) {
    u8 who = g_battle_player;
    Actor *actor = &g_board_actors[who * 16];
    u8 value;

    if (actor->listMark > 0) {
        pkt->data[pkt->writePos++] = 0;
    } else {
        pkt->data[pkt->writePos++] = 1;
    }
    value = g_battle_state.players[who].element;
    pkt->data[pkt->writePos++] = value;
    pkt->data[pkt->writePos++] = 0x19;
    msg_buf_put_u16(pkt, 0x179);
    if (actor->info->level < 9) {
        msg_buf_put_digits(pkt, actor->info->exp + actor->expGain, 3);
    } else {
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0x9B;
        pkt->data[pkt->writePos++] = 0xF0;
    }
    if (actor->listMark == 0) {
        u16 offset = -0x10;

        pkt->data[pkt->writePos++] = 0xF0;
        msg_buf_put_u16(pkt, offset);
        pkt->data[pkt->writePos++] = 0xF0;
        msg_buf_put_u16(pkt, 0xFFF0);
    } else if (actor->listMark == 1) {
        actor->listMark = 2;
        pkt->data[pkt->writePos++] = 3;
        msg_buf_put_u16(pkt, 0x215);
        pkt->data[pkt->writePos++] = 4;
        msg_buf_put_u16(pkt, 0x214);
    } else {
        u16 offset = -0x10;

        pkt->data[pkt->writePos++] = 3;
        msg_buf_put_u16(pkt, offset);
        pkt->data[pkt->writePos++] = 4;
        msg_buf_put_u16(pkt, 0xFFF0);
    }
    return 1;
}

#ifdef NON_MATCHING
/* NonMatching: colouring (ours: end, count, i, stride, actor in s0-s4; the game: actor, count, i, end, stride) and the order of the two division constants; see docs/hard-functions.md */
/* The list of player g_battle_player's ten field actors (slots 1 to 10 of the side's 16): for each
 * one on the board (flags bit 0), the same mark as script_op_player_first_actor_level, its card id as id % 56 and
 * id / 56 + 20 and as text (id / 156, id % 156), its level and exp line and two blank
 * positions; the rest of the ten rows are padded with 1, 1. */
s32 script_op_player_field_actor_list(MsgBuf *pkt) {
    Actor *actor;
    s32 end;
    s32 count;
    s32 i;

    i = 1;
    end = 11;

    if (g_battle_player != 0) {
        i += 16;
        end += 16;
    }
    count = 0;
    if (i < end) {
        do {
            actor = &g_board_actors[i];
            if (actor->flags & 1) {
                u16 card;

                card = actor->info->id;

                if (actor->listMark > 0) {
                    pkt->data[pkt->writePos++] = 0;
                } else {
                    pkt->data[pkt->writePos++] = 1;
                }
                pkt->data[pkt->writePos++] = 0;
                pkt->data[pkt->writePos++] = card % 56;
                pkt->data[pkt->writePos++] = card / 56 + 20;
                msg_buf_put_u16(pkt, (card / 156) << 8 | card % 156);
                if (actor->info->level < 9) {
                    msg_buf_put_digits(pkt, actor->info->exp + actor->expGain, 3);
                } else {
                    pkt->data[pkt->writePos++] = 0xF0;
                    pkt->data[pkt->writePos++] = 0x9B;
                    pkt->data[pkt->writePos++] = 0xF0;
                }
                u16 offset = -0x10;
                pkt->data[pkt->writePos++] = 0xF0;
                msg_buf_put_u16(pkt, offset);
                pkt->data[pkt->writePos++] = 0xF0;
                msg_buf_put_u16(pkt, 0xFFF0);
                count++;
            }
            i++;
        } while (i < end);
    }
    if (count < 10) {
        do {
            count++;
            pkt->data[pkt->writePos++] = 1;
            pkt->data[pkt->writePos++] = 1;
        } while (count < 10);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_34A070", script_op_player_field_actor_list);
#endif

/* The exp of actor g_board_marker.selectedActor (info->exp + byte 0x15C): an x of 0x1E, 0x14 or 0xE by its digit count,
 * the value and 100. Returns 1. */
s32 script_op_selected_actor_exp(MsgBuf *pkt) {
    Actor *actor = &g_board_actors[g_board_marker.selectedActor];
    s32 value = (u16)(actor->info->exp + actor->expGain);
    if (value < 0xA) {
        msg_buf_put_u16(pkt, 0x1E);
    } else if (value < 0x64) {
        msg_buf_put_u16(pkt, 0x14);
    } else {
        msg_buf_put_u16(pkt, 0xE);
    }
    msg_buf_put_u32(pkt, (u16)value);
    msg_buf_put_u32(pkt, 0x64);
    return 1;
}

/* The experience gain of actor g_board_marker.selectedActor (expGain, the part script_op_selected_actor_exp adds to the
 * exp), with an x of 0x1E, 0x16 or 0xE by its digit count. Returns 1. */
s32 script_op_selected_actor_exp_gain(MsgBuf *pkt) {
    Actor *actor = &g_board_actors[g_board_marker.selectedActor];
    s32 value = actor->expGain;
    if (value < 0xA) {
        msg_buf_put_u16(pkt, 0x1E);
    } else if (value < 0x64) {
        msg_buf_put_u16(pkt, 0x16);
    } else {
        msg_buf_put_u16(pkt, 0xE);
    }
    msg_buf_put_u32(pkt, (u16)value);
    return 1;
}

/* Command 3, the card id and the level of actor g_board_marker.selectedActor. Returns 1. */
s32 script_op_selected_actor_card(MsgBuf *pkt) {
    Actor *actor = &g_board_actors[g_board_marker.selectedActor];
    u16 id = actor->info->id;
    pkt->data[pkt->writePos++] = 3;
    msg_buf_put_u16(pkt, id);
    msg_buf_put_u32(pkt, actor->info->level);
    return 1;
}

s32 script_op_nop_417200_50(void) {
    return 1;
}

#include "string.h"

extern "C" {
void *__ct__9ActorBaseFv(u8 *object);
IntList *__ct__7IntListFv(void *list);
IntList *__dt__7IntListFv(void *list, s32 flags);
void actor_calc_base_stats(Actor *actor, s32 infoBit3);
}
/* Writes 0 and the card record when actor g_board_marker.selectedActor crosses a level threshold at the next level
 * (actor_level_reached is false for it and true for a stack copy one level up) and the low nibble of
 * its card row in D_0041AB90 is nonzero, else 1. Returns 1. */
s32 script_op_selected_next_level_change(MsgBuf *pkt) {
    UnkTempActor tmp;
    Actor *actor = &g_board_actors[g_board_marker.selectedActor];
    Actor *copy;
    ActorInfo *info;
    s32 id;
    s32 type;
    u16 record;
    s8 oldLevel;

    __ct__9ActorBaseFv((u8 *)&tmp);
    __ct__7IntListFv(tmp.list);
    copy = (Actor *)&tmp;
    info = actor->info;
    id = info->id;
    if (id == 0x115) {
        s32 level = info->level;
        u8 tier;

        if (level < 3) {
            tier = 0;
        } else if (level < 6) {
            tier = 1;
        } else if (level < 8) {
            tier = 2;
        } else {
            tier = 3;
        }
        record = tier + (actor->element * 4 + 0x136);
    } else {
        record = id;
    }
    type = D_0041AB90[Actor_cardRecordId(actor)].type;
    copy->info = &tmp.infoData;
    memcpy((u8 *)copy + 0x134, (u8 *)actor + 0x134, 0x3C);
    memcpy(copy->info, actor->info, 0x24);
    oldLevel = actor->info->level;
    copy->info->level = oldLevel + 1;
    actor_calc_base_stats(copy, 0);
    if (type != 0 && actor_level_reached(actor) == 0 && actor_level_reached(copy) != 0) {
        pkt->data[pkt->writePos++] = 0;
        msg_buf_put_u16(pkt, record);
        __dt__7IntListFv(tmp.list, -1);
        return 1;
    } else {
        pkt->data[pkt->writePos++] = 1;
        __dt__7IntListFv(tmp.list, -1);
        return 1;
    }
}

/* The bytes level + 2 and level + 3 from actor g_board_marker.selectedActor's info record (what the two codes stand
 * for is not known). Returns 1. */
s32 func_0034DF70(MsgBuf *pkt) {
    Actor *actor = &g_board_actors[g_board_marker.selectedActor];
    u8 level = actor->info->level;
    pkt->data[pkt->writePos++] = level + 2;
    pkt->data[pkt->writePos++] = level + 3;
    return 1;
}

/* script_op_level_up_stats's line for one stat: the value now and after the level-up, then an arrow by
 * which is larger. */
static inline void func_0034DFD0_line(MsgBuf *pkt, s32 now, s32 next, u16 digits) {
    msg_buf_put_digits(pkt, now, digits);
    msg_buf_put_digits(pkt, next, digits);
    if (now < next) {
        pkt->data[pkt->writePos++] = 0x10;
        msg_buf_put_u16(pkt, 0x218);
    } else if (next < now) {
        pkt->data[pkt->writePos++] = 0x18;
        msg_buf_put_u16(pkt, 0x219);
    } else {
        pkt->data[pkt->writePos++] = 0x20;
        msg_buf_put_u16(pkt, 0x21A);
    }
}

/* The level-up screen of actor g_board_marker.selectedActor: two stack copies of it recomputed at its level and
 * the next (actor_calc_base_stats), then each stat of the two side by side. */
s32 script_op_level_up_stats(MsgBuf *pkt) {
    UnkTempActor tmp;
    UnkTempActor tmpNext;
    Actor *actor = &g_board_actors[g_board_marker.selectedActor];
    Actor *copy;
    Actor *next;
    s8 n;

    __ct__9ActorBaseFv((u8 *)&tmp);
    __ct__7IntListFv(tmp.list);
    copy = (Actor *)&tmp;
    __ct__9ActorBaseFv((u8 *)&tmpNext);
    __ct__7IntListFv(tmpNext.list);
    next = (Actor *)&tmpNext;
    tmp.info = &tmp.infoData;
    memcpy(tmp.state, &actor->bits134, 0x3C);
    memcpy(tmp.info, actor->info, 0x24);
    tmp.info->level = actor->info->level;
    actor_calc_base_stats(copy, 0);
    tmpNext.info = &tmpNext.infoData;
    memcpy(tmpNext.state, &actor->bits134, 0x3C);
    memcpy(tmpNext.info, actor->info, 0x24);
    n = actor->info->level;
    tmpNext.info->level = n + 1;
    actor_calc_base_stats(next, 0);
    n = actor->info->owner;
    pkt->data[pkt->writePos++] = n + 10;
    {
        s32 now = tmp.stats.unk140;
        s32 later = tmpNext.stats.unk140;

        func_0034DFD0_line(pkt, now, later, 3);
    }
    {
        s32 now = (u16)copy->gain;
        s32 later = (u16)next->gain;

        func_0034DFD0_line(pkt, now, later, 3);
    }
    {
        s32 now = copy->value;
        s32 later = next->value;

        func_0034DFD0_line(pkt, now, later, 3);
    }
    {
        s32 now = copy->cardBaseHp;
        s32 later = next->cardBaseHp;

        func_0034DFD0_line(pkt, now, later, 4);
    }
    {
        s32 now = copy->cardBaseAttack;
        s32 later = next->cardBaseAttack;

        func_0034DFD0_line(pkt, now, later, 4);
    }
    {
        s32 now = copy->cardBaseDefense;
        s32 later = next->cardBaseDefense;

        func_0034DFD0_line(pkt, now, later, 4);
    }
    {
        s32 now = copy->elementBonusScale;
        s32 later = next->elementBonusScale;

        func_0034DFD0_line(pkt, now, later, 3);
    }
    {
        s32 now = copy->cellBonusScale;
        s32 later = next->cellBonusScale;

        func_0034DFD0_line(pkt, now, later, 3);
    }
    {
        s32 now = copy->tileBonusScale;
        s32 later = next->tileBonusScale;

        func_0034DFD0_line(pkt, now, later, 3);
    }
    __dt__7IntListFv(tmpNext.list, -1);
    __dt__7IntListFv(tmp.list, -1);
    return 1;
}

/* Battle screen op 54 (entry 54 of the table at 0x417200): the panel of the starting points setup
 * (script_op_points_edit_setup) from g_point_alloc; returns 1. It writes the points left
 * (pointsLeft) out of 200, then three rows, each with its value, its base and two bars scaled to
 * the row's maximum (width value * 0x110 / max, 0x2200 / max for the second unit): money 400 +
 * unk04 (at most 999, max 999), row0Base + row0Points (max 400) and row1Base + row1Points (max
 * 999). The row under the cursor unk0E gets the label glyphs 0x16 0x23 0x25, its number and the
 * mark 0x28; the others 0xF0 padding. */
INCLUDE_ASM("asm/nonmatchings/game/game_34A070", battle_screen_points_setup_panel);

s32 script_op_nop_417200_55(void) {
    return 1;
}

/* The byte level + 3 from actor g_board_marker.selectedActor's info record, the second byte func_0034DF70 writes.
 * Returns 1. */
s32 func_0034F110(MsgBuf *pkt) {
    Actor *actor = &g_board_actors[g_board_marker.selectedActor];
    s32 level = (s8)actor->info->level;
    pkt->data[pkt->writePos++] = level + 3;
    return 1;
}

/* Message text for the points editor (g_point_alloc, script_op_points_edit): for the player
 * g_board_marker 0x56 / 2 (first byte: its actor's owner + 10), three rows, each a stat of the
 * player record (g_battle_state 0x8C8 + 0x54 each) that a nibble raises in tenths of the way to
 * a cap: 0x1E to 400 by the high nibble of 0x24, 0x20 to 999 by the low nibble of 0x25, 0x1D to 100
 * by the low nibble of 0x24. Each row shows the value now and with the row's new points
 * (g_point_alloc +2, +0 and +0xC), text 0x21C when it rises or 0x21D when it stays, and a bar
 * of ten: 0x32 per nibble step, 0x33 per new point, blanks after. */
INCLUDE_ASM("asm/nonmatchings/game/game_34A070", script_op_points_edit_status);

/* The byte D_00504180 + 1. Returns 1. */
s32 func_0034F770(MsgBuf *pkt) {
    s32 value = D_00504180;
    pkt->data[pkt->writePos++] = value + 1;
    return 1;
}

s32 script_op_nop_417200_59(void) {
    return 1;
}

/* The battle reward screen's base money (g_money_reward_base) in three digits from glyph 0xF. Returns 1. */
s32 script_op_money_reward_base(MsgBuf *pkt) {
    msg_buf_put_number(pkt, 0xF, g_money_reward_base, 3);
    return 1;
}

/* The reward's bonus (g_money_reward_bonus) in three digits from glyph 0xF. Returns 1. */
s32 script_op_money_reward_bonus(MsgBuf *pkt) {
    msg_buf_put_number(pkt, 0xF, g_money_reward_bonus, 3);
    return 1;
}

/* The reward's total (g_money_reward, the amount added to the money) in four digits from glyph 0xF.
 * Returns 1. */
s32 script_op_money_reward_total(MsgBuf *pkt) {
    msg_buf_put_number(pkt, 0xF, g_money_reward, 4);
    return 1;
}

s32 script_op_nop_417200_63(void) {
    return 1;
}

/* The list's sort key D_004934ED as a byte, or 5 when switch 0x445 is 2. Returns 1. */
s32 script_op_list_sort_key(MsgBuf *pkt) {
    if (flag_get_number(0x445, 2) == 2) {
        pkt->data[pkt->writePos++] = 5;
        return 1;
    } else {
        pkt->data[pkt->writePos++] = D_004934ED.value;
        return 1;
    }
}

/* Message text: the four visible rows of the card list g_menu_list (count D_004934D6, the window
 * from D_004934D4 wrapping round, the cursor row D_004934D2). Each row's actor is refreshed first
 * (owner g_battle_player, card bit 3 cleared, actor_set_card with its own card); the row shows a
 * mark that differs for the cursor row or a picked actor (0x134 bit 1), its number, its card glyph
 * (or the owner's byte 0x8D9 of g_battle_state for card 0x115), the element letter, the level,
 * the values at 0x158, 0x13E and 0x140, and the one-time text 0x216 (picked) or 0x217 when 0x156 is 1, which it then
 * sets to 2. Empty rows are padded; it ends with g_menu_pick_count and g_menu_pick_max at row
 * positions from the number of rows, and an arrow pair when the list has more than four cards. */
INCLUDE_ASM("asm/nonmatchings/game/game_34A070", script_op_card_list_rows);

/* A height for the list window by the list's count (g_actor_set.menu.count, D_004934D6): 0x1A0 for four
 * rows or more, 0x38 less for each missing row. Returns 1. */
s32 script_op_list_window_height(MsgBuf *pkt) {
    s32 count = g_actor_set.menu.count;
    if (count > 3) {
        msg_buf_put_u16(pkt, 0x1A0);
    } else {
        msg_buf_put_u16(pkt, 0x1A0 - (4 - count) * 0x38);
    }
    return 1;
}

s32 func_0034FFD0(MsgBuf *pkt) {
    switch (D_005051AA) {
    case 2:
        pkt->data[pkt->writePos++] = 0x16;
        msg_buf_put_u16(pkt, 0xA0);
        msg_buf_put_u16(pkt, 0xA0);
        break;
    case 3:
        pkt->data[pkt->writePos++] = 0x17;
        msg_buf_put_u16(pkt, 0xA0);
        msg_buf_put_u16(pkt, 0xA0);
        break;
    default:
        pkt->data[pkt->writePos++] = 0x18;
        msg_buf_put_u16(pkt, 0xA0);
        msg_buf_put_u16(pkt, 0xA0);
        break;
    }
    return 1;
}

/* The status line of actor g_board_marker.selectedActor after refreshing its stats: level, exp (or the
 * maximum-level text from level 100), the four values at 0x140-0x144 and the card's word 8,
 * then the glyphs of its bytes 0x135, 0x136, 0x152 and 0x153. */
s32 script_op_selected_actor_status(MsgBuf *pkt) {
    Actor *actor = &g_board_actors[g_board_marker.selectedActor];
    s32 n;

    actor_set_card(actor, actor->info->id, 0);
    actor_add_tile_bonus(actor, g_battle_state.vars.bonusTile, 0);
    actor_add_cell_bonus(actor, 1);
    actor_effect_apply(actor);
    actor_clamp_stats(actor);
    pkt->data[pkt->writePos++] = 0xA;
    n = (s8)actor->info->level;
    pkt->data[pkt->writePos++] = n + 0x56;
    if (actor->info->level < 100) {
        msg_buf_put_digits(pkt, actor->info->exp, 3);
    } else {
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0x9B;
        pkt->data[pkt->writePos++] = 0xF0;
    }
    msg_buf_put_digits(pkt, (u16)actor->cost, 3);
    msg_buf_put_digits(pkt, actor->info->hp, 4);
    msg_buf_put_digits(pkt, (u16)actor->attack, 4);
    msg_buf_put_digits(pkt, actor->defense, 4);
    pkt->data[pkt->writePos++] = D_00424220[actor->unk135];
    pkt->data[pkt->writePos++] = D_00424240[actor->unk135];
    pkt->data[pkt->writePos++] = g_element_glyph[actor->element];
    pkt->data[pkt->writePos++] = D_00424270[actor->element];
    pkt->data[pkt->writePos++] = D_00424280[actor->movePattern];
    n = D_004215D0[actor->movePattern];
    pkt->data[pkt->writePos++] = n + 1;
    pkt->data[pkt->writePos++] = D_00424280[actor->attackPattern];
    n = D_004215F0[actor->attackPattern];
    pkt->data[pkt->writePos++] = n + 1;
    return 1;
}

/* script_op_selected_actor_status's status line for a level-1 copy of actor g_board_marker.selectedActor at its position, as the
 * card actor_cell_rule_result picks for it (a stack actor). */
s32 script_op_status_preview_cell(MsgBuf *pkt) {
    UnkTempActor tmp;
    Actor *actor = &g_board_actors[g_board_marker.selectedActor];
    Actor *copy;
    u16 id;
    s32 n;

    __ct__9ActorBaseFv((u8 *)&tmp);
    __ct__7IntListFv(tmp.list);
    copy = (Actor *)&tmp;
    id = actor_cell_rule_result(actor);
    tmp.info = &tmp.infoData;
    tmp.pos.x = actor->cur.pos.x;
    tmp.pos.y = actor->cur.pos.y;
    tmp.pos.z = actor->cur.pos.z;
    tmp.pos.w = actor->cur.pos.w;
    tmp.info->level = 1;
    tmp.info->exp = 0;
    tmp.info->owner = actor->info->owner;
    tmp.info->bits10.bit3 = 0;
    actor_set_card(copy, id, 1);
    actor_add_tile_bonus(copy, g_battle_state.vars.bonusTile, 0);
    actor_add_cell_bonus(copy, 1);
    actor_clamp_stats(copy);
    pkt->data[pkt->writePos++] = 0xB;
    n = (s8)tmp.info->level;
    pkt->data[pkt->writePos++] = n + 0x56;
    if (tmp.info->level < 9) {
        msg_buf_put_digits(pkt, copy->info->exp, 3);
    } else {
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0x9B;
        pkt->data[pkt->writePos++] = 0xF0;
    }
    msg_buf_put_digits(pkt, (u16)copy->cost, 3);
    msg_buf_put_digits(pkt, copy->cardMaxHp, 4);
    msg_buf_put_digits(pkt, (u16)copy->attack, 4);
    msg_buf_put_digits(pkt, copy->defense, 4);
    pkt->data[pkt->writePos++] = D_00424220[copy->unk135];
    pkt->data[pkt->writePos++] = D_00424240[copy->unk135];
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

/* script_op_selected_actor_status's status line for a level-1 copy of actor g_board_marker.selectedActor (its state and card record
 * copied as script_op_selected_next_level_change does) as card D_005051A8, aimed at the current actor. */
s32 script_op_status_preview_card(MsgBuf *pkt) {
    UnkTempActor tmp;
    Actor *actor = &g_board_actors[g_board_marker.selectedActor];
    Actor *copy;
    s32 id;
    s32 n;

    __ct__9ActorBaseFv((u8 *)&tmp);
    __ct__7IntListFv(tmp.list);
    id = D_005051A8;
    copy = (Actor *)&tmp;
    tmp.info = &tmp.infoData;
    memcpy(tmp.state, (u8 *)actor + 0x134, 0x3C);
    memcpy(tmp.info, actor->info, 0x24);
    tmp.info->level = 1;
    tmp.info->exp = 0;
    actor_set_card(copy, id, 0);
    actor_add_tile_bonus(copy, g_battle_state.vars.bonusTile, 0);
    xform_move_to(copy, &g_board_actors[g_actor_selection.current], 0, 0);
    actor_add_cell_bonus(copy, 1);
    actor_effect_apply(copy);
    actor_clamp_stats(copy);
    pkt->data[pkt->writePos++] = 0xB;
    n = (s8)tmp.info->level;
    pkt->data[pkt->writePos++] = n + 0x56;
    if (tmp.info->level < 9) {
        msg_buf_put_digits(pkt, copy->info->exp, 3);
    } else {
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0x9B;
        pkt->data[pkt->writePos++] = 0xF0;
    }
    msg_buf_put_digits(pkt, (u16)copy->cost, 3);
    msg_buf_put_digits(pkt, copy->cardMaxHp, 4);
    msg_buf_put_digits(pkt, (u16)copy->attack, 4);
    msg_buf_put_digits(pkt, copy->defense, 4);
    pkt->data[pkt->writePos++] = D_00424220[copy->unk135];
    pkt->data[pkt->writePos++] = D_00424240[copy->unk135];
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

/* Writes the byte 0. Returns 1. */
s32 func_00350A70(MsgBuf *pkt) {
    pkt->data[pkt->writePos++] = 0;
    return 1;
}

/* Draws the turn-order game of script_op_turn_order_pick: the eight tiles (four columns, 0x78 apart) and
 * the two sides' cursors D_005051C0/D_005051C1, by its page g_turn_order_page. Returns 1.
 * Tiles: page 0 frames 0x244 + i, page 1 none (0xFFF0), page 2 the two picked tiles turned over
 * (0x24F, number 0x250 + g_turn_order_tiles[2 * i]), page 3 every tile (0x25C top row, 0x25D bottom row,
 * the picked ones with byte number + 4).
 * Cursors: page 1 shows a side's cursor (0x25E/0x258, 0x25F/0x259 or 0x25A by switch 0x445) until
 * it has picked (D_005051C2/C3), then a frame on its tile; pages 2 and 3 frames on both picks;
 * the winner's mark (0x24E on side g_turn_order_winner's tile) on page 2. */
INCLUDE_ASM("asm/nonmatchings/game/game_34A070", script_op_turn_order_tiles);

/* The cursor frames of the menu at D_005051C0 by its page g_turn_order_page (0, 1 or other) and side
 * g_turn_order_winner, at column g_turn_order_column; the second side's frame byte follows switch 0x445. */
s32 script_op_menu_cursor_frames(MsgBuf *pkt) {
    if (g_turn_order_page == 0) {
        msg_buf_put_u16(pkt, 0x244);
        pkt->data[pkt->writePos++] = 2;
        msg_buf_put_u16(pkt, 0x244);
        msg_buf_put_u16(pkt, 0x24B);
        pkt->data[pkt->writePos++] = 3;
        msg_buf_put_u16(pkt, 0x24B);
        if (g_turn_order_winner == 0) {
            pkt->data[pkt->writePos++] = 0xF0;
            msg_buf_put_u16(pkt, g_turn_order_column * 0x98 + 0xB8);
            msg_buf_put_u16(pkt, 0x70);
            u16 offset = -0x10;
            msg_buf_put_u16(pkt, offset);
            pkt->data[pkt->writePos++] = 0xF0;
            msg_buf_put_u16(pkt, 0xFFF0);
        } else {
            pkt->data[pkt->writePos++] = 0xF0;
            msg_buf_put_u16(pkt, g_turn_order_column * 0x98 + 0x128);
            msg_buf_put_u16(pkt, 0x70);
            u16 offset = -0x10;
            msg_buf_put_u16(pkt, offset);
            pkt->data[pkt->writePos++] = 0xF0;
            msg_buf_put_u16(pkt, 0xFFF0);
        }
    } else if (g_turn_order_page == 1) {
        u16 offset = -0x10;

        msg_buf_put_u16(pkt, offset);
        pkt->data[pkt->writePos++] = 2;
        msg_buf_put_u16(pkt, 0xFFF0);
        msg_buf_put_u16(pkt, 0xFFF0);
        pkt->data[pkt->writePos++] = 3;
        msg_buf_put_u16(pkt, 0xFFF0);
        if (g_turn_order_winner == 0) {
            pkt->data[pkt->writePos++] = 1;
            msg_buf_put_u16(pkt, g_turn_order_column * 0x98 + 0xB8);
            msg_buf_put_u16(pkt, 0x70);
            msg_buf_put_u16(pkt, 0x24C);
            pkt->data[pkt->writePos++] = 3;
            msg_buf_put_u16(pkt, 0x24C);
        } else {
            pkt->data[pkt->writePos++] = 2;
            msg_buf_put_u16(pkt, g_turn_order_column * 0x98 + 0x128);
            msg_buf_put_u16(pkt, 0x70);
            msg_buf_put_u16(pkt, 0x24D);
            if (flag_get_number(0x445, 2) == 2) {
                pkt->data[pkt->writePos++] = 4;
            } else {
                pkt->data[pkt->writePos++] = 5;
            }
            msg_buf_put_u16(pkt, 0x24D);
        }
    } else {
        msg_buf_put_u16(pkt, 0x25C);
        pkt->data[pkt->writePos++] = 2;
        msg_buf_put_u16(pkt, 0x25C);
        msg_buf_put_u16(pkt, 0x25D);
        pkt->data[pkt->writePos++] = 3;
        msg_buf_put_u16(pkt, 0x25D);
        if (g_turn_order_winner == 0) {
            pkt->data[pkt->writePos++] = 1;
            msg_buf_put_u16(pkt, g_turn_order_column * 0x98 + 0xB8);
            msg_buf_put_u16(pkt, 0x70);
            msg_buf_put_u16(pkt, 0x25C);
            pkt->data[pkt->writePos++] = 3;
            msg_buf_put_u16(pkt, 0x25C);
        } else {
            pkt->data[pkt->writePos++] = 2;
            msg_buf_put_u16(pkt, g_turn_order_column * 0x98 + 0xC8);
            msg_buf_put_u16(pkt, 0x128);
            msg_buf_put_u16(pkt, 0x25D);
            if (flag_get_number(0x445, 2) == 2) {
                pkt->data[pkt->writePos++] = 4;
            } else {
                pkt->data[pkt->writePos++] = 5;
            }
            msg_buf_put_u16(pkt, 0x25D);
        }
    }
    return 1;
}

/* The position of side g_turn_order_winner's entry in the menu D_005051C0 on a grid four wide: x = 0x8C + 0x78 *
 * (entry & 3), y = 0x4C + 0x78 * (entry >> 2). Returns 1. */
s32 script_op_menu_cursor_pos(MsgBuf *pkt) {
    msg_buf_put_u16(pkt, (D_005051C0[g_turn_order_winner] & 3) * 0x78 + 0x8C);
    msg_buf_put_u16(pkt, (D_005051C0[g_turn_order_winner] >> 2) * 0x78 + 0x4C);
    return 1;
}

/* The position of column g_turn_order_column of script_op_menu_cursor_frames's menu: x = 0xF4 + 0x98 * column, y = 0x8C.
 * Returns 1. */
s32 script_op_menu_column_pos(MsgBuf *pkt) {
    msg_buf_put_u16(pkt, g_turn_order_column * 0x98 + 0xF4);
    msg_buf_put_u16(pkt, 0x8C);
    return 1;
}

/* Three times the same pair: player 0's points (g_battle_state.players[0].points) in three digits and a bar
 * length of points * 0x1400 / their bound (unk02). Returns 1. */
s32 script_op_player_points_bar(MsgBuf *pkt) {
    msg_buf_put_digits(pkt, g_battle_state.players[0].points, 3);
    msg_buf_put_u16(pkt, g_battle_state.players[0].points * 0x1400 / g_battle_state.players[0].pointsBound);
    msg_buf_put_digits(pkt, g_battle_state.players[0].points, 3);
    msg_buf_put_u16(pkt, g_battle_state.players[0].points * 0x1400 / g_battle_state.players[0].pointsBound);
    msg_buf_put_digits(pkt, g_battle_state.players[0].points, 3);
    msg_buf_put_u16(pkt, g_battle_state.players[0].points * 0x1400 / g_battle_state.players[0].pointsBound);
    return 1;
}

/* Player 0's points gain (g_battle_state.players[0].gain, which script_op_points_add_gain adds to the points)
 * in three digits, three times. Returns 1. */
s32 script_op_player_points_gain(MsgBuf *pkt) {
    msg_buf_put_digits(pkt, g_battle_state.players[0].gain, 3);
    msg_buf_put_digits(pkt, g_battle_state.players[0].gain, 3);
    msg_buf_put_digits(pkt, g_battle_state.players[0].gain, 3);
    return 1;
}

/* The selected card list entry's stats (g_shop_card_list by g_menu_list.entries[menu.index]): the
 * byte 0, the low byte of its card id less 0xFE, then its card's gain (three digits), hp and defense
 * (four digits each). Returns 1. */
#ifdef NON_MATCHING
s32 script_op_shop_card_stats(MsgBuf *pkt) {
    CardData *card;
    u16 id = g_shop_card_list[g_menu_list.entries[g_actor_set.menu.index]].id;
    pkt->data[pkt->writePos++] = 0;
    card = &g_card_data[id];
    {
        s32 code = (s8)id;
        pkt->data[pkt->writePos++] = code - 0xFE;
    }
    msg_buf_put_digits(pkt, card->gain, 3);
    msg_buf_put_digits(pkt, card->hp, 4);
    msg_buf_put_digits(pkt, card->defense, 4);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_34A070", script_op_shop_card_stats);
#endif

extern "C" {
extern u16 D_004934D2;
extern u16 D_004934D4;
extern u16 D_004934D6;
}

/* Message text (entry 79 of the 0x417200 table): the same four rows of g_shop_card_list as
 * script_op_shop_card_list_rows (top row D_004934D4, cursor D_004934D2, count D_004934D6, "cursor + 1 / count",
 * arrows 0x8A 0x8B over four, the cursor row's gaps and tint, the 3 digits at g_card_data 0x0E and
 * the element glyph), for ids from 0x11C: the glyph pair is (id - 0x11C) % 56 + 0x10 and 0x14 and
 * the number id + 0x5E. The mark: bit 2 of byte 2 set draws 0x2A 2 with code 0x260 (bit 1 set) or
 * 0x261 and clears bit 2; else bit 1 draws 0x2A 2 0xFFF0 and no bit draws 0xF0 2 0xFFF0.
 * The ids from 0x11C are the element choice's entries: script_op_element_choice_apply takes the
 * entry with bit 1 (this mark) and sets g_player_element to its id - 0x11C, and
 * script_op_selected_choice_element writes the cursor entry's id - 0x11C. Whether other ids from
 * 0x11C (g_card_data has 29 records past it) ever reach this list is not checked. Fewer than four
 * rows are padded with a byte 1 each. Returns 1. */
#ifdef NON_MATCHING
s32 script_op_element_choice_list_rows(MsgBuf *pkt) {
    s32 row = D_004934D4;
    s32 i;
    CardData *card;
    s32 rows;
    s32 entry;
    u16 id;

    if (D_004934D6 < 4) {
        rows = D_004934D6;
    } else {
        rows = 4;
    }
    pkt->data[pkt->writePos++] = 2;
    msg_buf_put_digits(pkt, D_004934D2 + 1, 3);
    msg_buf_put_digits(pkt, D_004934D6, 0x203);
    if (D_004934D6 > 4) {
        pkt->data[pkt->writePos++] = 0x8A;
        pkt->data[pkt->writePos++] = 0x8B;
    } else {
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0xF0;
    }
    for (i = 0; i < rows; i++, row++) {
        pkt->data[pkt->writePos++] = 0;
        if (row >= D_004934D6) {
            row = 0;
        }
        entry = g_menu_list.entries[row];
        id = g_shop_card_list[entry].id;
        card = &g_card_data[id];
        if (row == D_004934D2) {
            pkt->data[pkt->writePos++] = 0xF0;
            pkt->data[pkt->writePos++] = 0;
            pkt->data[pkt->writePos++] = (id - 0x11C) % 56 + 0x10;
            pkt->data[pkt->writePos++] = 0x14;
        } else {
            pkt->data[pkt->writePos++] = (id - 0x11C) % 56 + 0x10;
            pkt->data[pkt->writePos++] = 0x14;
            pkt->data[pkt->writePos++] = 0xF0;
            pkt->data[pkt->writePos++] = 0;
        }
        msg_buf_put_u16(pkt, id + 0x5E);
        if (row == D_004934D2) {
            pkt->data[pkt->writePos++] = 0xF0;
            pkt->data[pkt->writePos++] = 0xF0;
            pkt->data[pkt->writePos++] = 0xF0;
            pkt->data[pkt->writePos++] = 0x70;
        } else {
            pkt->data[pkt->writePos++] = 0x40;
            pkt->data[pkt->writePos++] = 0x40;
            pkt->data[pkt->writePos++] = 0x40;
            pkt->data[pkt->writePos++] = 0x80;
        }
        msg_buf_put_digits(pkt, card->price, 3);
        pkt->data[pkt->writePos++] = g_element_glyph[card->element];
        if (g_shop_card_list[entry].mark.bit2 == 1) {
            if (g_shop_card_list[entry].mark.bit1 == 1) {
                pkt->data[pkt->writePos++] = 0x2A;
                pkt->data[pkt->writePos++] = 2;
                msg_buf_put_u16(pkt, 0x260);
            } else {
                pkt->data[pkt->writePos++] = 0x2A;
                pkt->data[pkt->writePos++] = 2;
                msg_buf_put_u16(pkt, 0x261);
            }
            g_shop_card_list[entry].mark.bit2 = 0;
        } else if (g_shop_card_list[entry].mark.bit1 == 1) {
            pkt->data[pkt->writePos++] = 0x2A;
            pkt->data[pkt->writePos++] = 2;
            msg_buf_put_u16(pkt, 0xFFF0);
        } else {
            pkt->data[pkt->writePos++] = 0xF0;
            pkt->data[pkt->writePos++] = 2;
            msg_buf_put_u16(pkt, 0xFFF0);
        }
    }
    for (; i < 4; i++, row++) {
        pkt->data[pkt->writePos++] = 1;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_34A070", script_op_element_choice_list_rows);
#endif

/* Player 0's name (g_battle_state.unk8A0) as text after command 0x3F when switch 0x445 is 2, else the halfword 1.
 * Returns 1. */
s32 script_op_player_name(MsgBuf *pkt, MsgBuf *text) {
    if (flag_get_number(0x445, 2) == 2) {
        msg_buf_put_u16(pkt, 0x3F);
        msg_buf_put_text(text, g_battle_state.player0Name);
        text->data[text->writePos++] = 0x1F;
    } else {
        msg_buf_put_u16(pkt, 1);
    }
    return 1;
}

/* The part counts (g_part_counts: slotted and free totals, then each element's slotted and free count),
 * player 0's two colour glyphs and its money in five digits. script_op_side_part_counts writes the counts for player
 * vars.side without the money. Returns 1. */
s32 script_op_part_counts_money(MsgBuf *pkt) {
    s32 i;
    msg_buf_put_digits(pkt, g_part_counts->slottedTotal, 3);
    msg_buf_put_digits(pkt, g_part_counts->freeTotal, 4);
    for (i = 0; i < 8; i++) {
        msg_buf_put_digits(pkt, g_part_counts->slotted[i], 3);
        msg_buf_put_digits(pkt, g_part_counts->free[i], 3);
    }
    pkt->data[pkt->writePos++] = g_element_glyph[g_battle_state.players[0].element];
    pkt->data[pkt->writePos++] = D_00424268[g_battle_state.players[0].element];
    msg_buf_put_number(pkt, 9, g_battle_state.players[0].money, 5);
    return 1;
}

/* The shop's part counts (g_part_counts): the slotted and the free totals, the byte 0x29, then the count
 * marked for sale from glyph 0x56. func_00353100 writes the same line with 0x38 in the middle. Returns 1. */
s32 func_003525C0(MsgBuf *pkt) {
    msg_buf_put_digits(pkt, g_part_counts->slottedTotal, 0x202);
    msg_buf_put_digits(pkt, g_part_counts->freeTotal, 0x204);
    pkt->data[pkt->writePos++] = 0x29;
    msg_buf_put_number(pkt, 0x56, g_part_counts->markedCount, 0x203);
    return 1;
}

/* Message text (entry 83 of the 0x417200 table): the four visible rows of the shop's card list,
 * g_menu_list indexes into g_shop_card_list, from the top row D_004934D4 wrapping by the count
 * D_004934D6, with the cursor D_004934D2.
 * - "cursor + 1 / count" (msg_buf_put_digits), then scroll arrows 0x8A 0x8B when the count is
 *   over four (else 0xF0 0xF0).
 * - Each row: the card's glyph pair (card % 56, card / 56 + 0x14) with the gap 0xF0 0 before it
 *   on the cursor's row and after it on the others, its number as card / 156 and card % 156, a
 *   tint (0xF0 0xF0 0xF0 0x70 on the cursor's row, 0x40 0x40 0x40 0x80 elsewhere), the card's
 *   value at 0x0E of g_card_data (3 digits) and its element glyph (g_element_glyph of byte 1).
 * - When the item's bit 2 (byte 2) says its mark bit 1 changed, the mark 0x2A 2
 *   is drawn in (codes 0x260, 0x261) if bit 1 is set or blanked (0xFFF0) if not, and bit 2 is
 *   cleared. Missing rows are padded up to four. */
#ifdef NON_MATCHING
s32 script_op_shop_card_list_rows(MsgBuf *pkt) {
    s32 row = g_actor_set.menu.unk04;
    s32 i;
    CardData *card;
    u8 rows;
    s32 entry;
    u16 id;

    rows = g_actor_set.menu.count < 4 ? g_actor_set.menu.count : 4;
    pkt->data[pkt->writePos++] = 0;
    msg_buf_put_digits(pkt, g_actor_set.menu.index + 1, 3);
    msg_buf_put_digits(pkt, g_actor_set.menu.count, 0x203);
    if (g_actor_set.menu.count > 4) {
        pkt->data[pkt->writePos++] = 0x8A;
        pkt->data[pkt->writePos++] = 0x8B;
    } else {
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0xF0;
    }
    for (i = 0; i < rows; i++, row++) {
        pkt->data[pkt->writePos++] = 0;
        if (row >= g_actor_set.menu.count) {
            row = 0;
        }
        entry = g_menu_list.entries[row];
        id = g_shop_card_list[entry].id;
        card = &g_card_data[id];
        if (row == g_actor_set.menu.index) {
            pkt->data[pkt->writePos++] = 0xF0;
            pkt->data[pkt->writePos++] = 0;
            pkt->data[pkt->writePos++] = id % 56;
            pkt->data[pkt->writePos++] = id / 56 + 0x14;
        } else {
            pkt->data[pkt->writePos++] = id % 56;
            pkt->data[pkt->writePos++] = id / 56 + 0x14;
            pkt->data[pkt->writePos++] = 0xF0;
            pkt->data[pkt->writePos++] = 0;
        }
        msg_buf_put_u16(pkt, (id / 156) << 8 | id % 156);
        if (row == g_actor_set.menu.index) {
            pkt->data[pkt->writePos++] = 0xF0;
            pkt->data[pkt->writePos++] = 0xF0;
            pkt->data[pkt->writePos++] = 0xF0;
            pkt->data[pkt->writePos++] = 0x70;
        } else {
            pkt->data[pkt->writePos++] = 0x40;
            pkt->data[pkt->writePos++] = 0x40;
            pkt->data[pkt->writePos++] = 0x40;
            pkt->data[pkt->writePos++] = 0x80;
        }
        msg_buf_put_digits(pkt, card->price, 3);
        pkt->data[pkt->writePos++] = g_element_glyph[card->element];
        if (g_shop_card_list[entry].mark.bit2 == 1) {
            if (g_shop_card_list[entry].mark.bit1 == 1) {
                pkt->data[pkt->writePos++] = 0x2A;
                pkt->data[pkt->writePos++] = 2;
                msg_buf_put_u16(pkt, 0x260);
            } else {
                pkt->data[pkt->writePos++] = 0x2A;
                pkt->data[pkt->writePos++] = 2;
                msg_buf_put_u16(pkt, 0x261);
            }
            g_shop_card_list[entry].mark.bit2 = 0;
        } else if (g_shop_card_list[entry].mark.bit1 == 1) {
            pkt->data[pkt->writePos++] = 0x2A;
            pkt->data[pkt->writePos++] = 2;
            msg_buf_put_u16(pkt, 0xFFF0);
        } else {
            pkt->data[pkt->writePos++] = 0xF0;
            pkt->data[pkt->writePos++] = 2;
            msg_buf_put_u16(pkt, 0xFFF0);
        }
    }
    for (; i < 4; i++, row++) {
        pkt->data[pkt->writePos++] = 1;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_34A070", script_op_shop_card_list_rows);
#endif

/* script_op_selected_actor_status's status line for a level-1 copy of the selected list card, built in a stack
 * actor (script_op_selected_next_level_change's layout); the values here are 0x140, 0x13E, 0x14A and 0x14C. */
s32 script_op_status_preview_list_card(MsgBuf *pkt) {
    UnkTempActor tmp;
    Actor *actor;
    u16 id;
    s32 n;

    __ct__9ActorBaseFv((u8 *)&tmp);
    __ct__7IntListFv(tmp.list);
    tmp.info = &tmp.infoData;
    id = g_shop_card_list[g_menu_list.entries[g_actor_set.menu.index]].id;
    actor = (Actor *)&tmp;
    tmp.info->level = 1;
    tmp.info->exp = 0;
    tmp.info->owner = 0;
    tmp.info->bits10.bit3 = 0;
    actor_set_card(actor, id, 1);
    actor_clamp_stats(actor);
    pkt->data[pkt->writePos++] = 0xA;
    n = (s8)tmp.info->level;
    pkt->data[pkt->writePos++] = n + 0x56;
    if (tmp.info->level < 9) {
        msg_buf_put_digits(pkt, actor->info->exp, 3);
    } else {
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0x9B;
        pkt->data[pkt->writePos++] = 0xF0;
    }
    msg_buf_put_digits(pkt, (u16)actor->cost, 3);
    msg_buf_put_digits(pkt, actor->cardMaxHp, 4);
    msg_buf_put_digits(pkt, actor->cardAttack, 4);
    msg_buf_put_digits(pkt, actor->cardDefense, 4);
    pkt->data[pkt->writePos++] = g_element_glyph[actor->element];
    pkt->data[pkt->writePos++] = D_00424270[actor->element];
    pkt->data[pkt->writePos++] = D_00424280[actor->movePattern];
    n = D_004215D0[actor->movePattern];
    pkt->data[pkt->writePos++] = n + 1;
    pkt->data[pkt->writePos++] = D_00424280[actor->attackPattern];
    n = D_004215F0[actor->attackPattern];
    pkt->data[pkt->writePos++] = n + 1;
    __dt__7IntListFv(tmp.list, -1);
    return 1;
}

#ifdef NON_MATCHING
void textbuf_put_digits5(MsgBuf *pkt, s32 value) {
    u8 digits[5];
    s32 i;
    if (value > 99999) {
        value = 99999;
    }
    digits[0] = 0xF0;
    digits[1] = 0xF0;
    digits[2] = 0xF0;
    digits[3] = 0xF0;
    digits[4] = 0xF0;
    for (i = 4; i >= 0; i--) {
        digits[i] = value % 10 + 9;
        value /= 10;
        if (value == 0) {
            break;
        }
    }
    pkt->data[pkt->writePos++] = digits[0];
    pkt->data[pkt->writePos++] = digits[1];
    pkt->data[pkt->writePos++] = digits[2];
    pkt->data[pkt->writePos++] = digits[3];
    pkt->data[pkt->writePos++] = digits[4];
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_34A070", textbuf_put_digits5);
#endif

/* Player 0's money after paying the menu amount (players[0].money - menu.amount, five digits), after
 * a byte for game flag 0x463 and the two colour glyphs of players[0].unk11. Returns 1. */
s32 script_op_money_after_pay(MsgBuf *pkt) {
    pkt->data[pkt->writePos++] = 0;
    if (flag_test(0x463) != 0) {
        pkt->data[pkt->writePos++] = 1;
    } else {
        pkt->data[pkt->writePos++] = 0;
    }
    pkt->data[pkt->writePos++] = g_element_glyph[g_battle_state.players[0].element];
    pkt->data[pkt->writePos++] = D_00424268[g_battle_state.players[0].element];
    textbuf_put_digits5(pkt, g_battle_state.players[0].money - g_actor_set.menu.amount);
    return 1;
}

/* func_003525C0's part-count line with the byte 0x38 between the totals and the marked count. Returns 1. */
s32 func_00353100(MsgBuf *pkt) {
    msg_buf_put_digits(pkt, g_part_counts->slottedTotal, 0x202);
    msg_buf_put_digits(pkt, g_part_counts->freeTotal, 0x204);
    pkt->data[pkt->writePos++] = 0x38;
    msg_buf_put_number(pkt, 0x56, g_part_counts->markedCount, 0x203);
    return 1;
}

/* Message text: the shop's part list g_part_list in rows like script_op_card_list_rows. First the
 * cursor row + 1 (D_004934D2) and the count D_004934D6, with an arrow pair when there are more
 * than four; then up to four rows from D_004934D4 (wrapping round), each from a stack actor made of
 * the part's card at its level (actor_set_card): card number, a cursor mark, the price
 * (actor_card_price) and the element letter, then the part's g_part_marks entry: bit 1 (marked by
 * script_op_shop_toggle_sell) shows a mark, and bit 2 shows the text 0x260 or 0x261 (by bit 1) once
 * and is cleared. Empty rows are padded. */
INCLUDE_ASM("asm/nonmatchings/game/game_34A070", script_op_part_list_rows);

/* script_op_selected_actor_status's status line for a stack actor made from the listed part g_part_list[menu.index]: card
 * part / 5, level and exp from the part record in g_battle_state.parts, owner 0. Returns 1. */
#ifdef NON_MATCHING
s32 script_op_status_preview_part(MsgBuf *pkt) {
    UnkTempActor tmp;
    Actor *actor;
    s32 id;
    s32 n;

    __ct__9ActorBaseFv((u8 *)&tmp);
    __ct__7IntListFv(tmp.list);
    tmp.info = &tmp.infoData;
    id = g_part_list[g_actor_set.menu.index];
    tmp.info->level = g_battle_state.parts[id].level;
    tmp.info->exp = g_battle_state.parts[id].exp;
    tmp.info->owner = 0;
    tmp.info->bits10.bit3 = 0;
    actor = (Actor *)&tmp;
    actor_set_card(actor, id / 5, 1);
    actor_clamp_stats(actor);
    pkt->data[pkt->writePos++] = 0xA;
    n = (s8)tmp.info->level;
    pkt->data[pkt->writePos++] = n + 0x56;
    if (tmp.info->level < 9) {
        msg_buf_put_digits(pkt, actor->info->exp, 3);
    } else {
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0x9B;
        pkt->data[pkt->writePos++] = 0xF0;
    }
    msg_buf_put_digits(pkt, (u16)actor->cost, 3);
    msg_buf_put_digits(pkt, actor->cardMaxHp, 4);
    msg_buf_put_digits(pkt, actor->cardAttack, 4);
    msg_buf_put_digits(pkt, actor->cardDefense, 4);
    pkt->data[pkt->writePos++] = g_element_glyph[actor->element];
    pkt->data[pkt->writePos++] = D_00424270[actor->element];
    pkt->data[pkt->writePos++] = D_00424280[actor->movePattern];
    n = D_004215D0[actor->movePattern];
    pkt->data[pkt->writePos++] = n + 1;
    pkt->data[pkt->writePos++] = D_00424280[actor->attackPattern];
    n = D_004215F0[actor->attackPattern];
    pkt->data[pkt->writePos++] = n + 1;
    __dt__7IntListFv(tmp.list, -1);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_34A070", script_op_status_preview_part);
#endif

/* Player 0's money after receiving the menu amount (players[0].money + menu.amount, five digits), after
 * the bytes 1, 0 and the two colour glyphs of players[0].unk11. Returns 1. */
s32 script_op_money_after_receive(MsgBuf *pkt) {
    pkt->data[pkt->writePos++] = 1;
    pkt->data[pkt->writePos++] = 0;
    pkt->data[pkt->writePos++] = g_element_glyph[g_battle_state.players[0].element];
    pkt->data[pkt->writePos++] = D_00424268[g_battle_state.players[0].element];
    textbuf_put_digits5(pkt, g_battle_state.players[0].money + g_actor_set.menu.amount);
    return 1;
}
