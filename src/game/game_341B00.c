#include "common.h"
#include "game/shop.h"
#include "game/script.h"
#include "game/actor.h"
#include "game/battle.h"
#include "game/cardman.h"
#include "game/layer2d.h"
#include "game/board.h"
#include "game/flags.h"

/* Battle-screen file: an int list (0x341B00-intlist_get), then the handlers that fill the
 * battle screens' message buffers. func_00341DC0-msg_field_save_entry_details are the table g_msg_field_handlers,
 * which battle_obj_run_msg calls for message code 0x10 (byte 2 picks the handler) to append a
 * field's bytes; script_op_player0_name_box on are the first entries of g_battle_screen_ops, which script_op_battle_screen
 * calls by g_script_subop with a battle-screen slot's buffer, its text buffer and the
 * script operands. A buffer is a MsgBuf (game/message.h): a byte stream with a read
 * position at 0x00 and a write position at 0x04; msg_buf_put_u16 (a u16),
 * msg_buf_put_u32 (a number) and msg_buf_put_digits (a value of n digits) append to it.
 *
 * Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

extern "C" {
/* The battle menu's entries (bits) and their count, the selected actor and the side to play,
 * under the split's names. */
extern u16 g_command_menu_entries;
extern u8 g_command_menu_count;
extern u8 g_current_actor;
extern u8 D_0050323C;
extern u8 g_battle_player;

Layer2DUnit *layer2d_unit_copy(Layer2DUnit *unit, Layer2DUnit *other);
Layer2DUnit *layer2d_unit_delete(Layer2DUnit *unit, s32 flags);
s32 board_cursor_mark_actor(void);
void battle_find_card_combos(void);
s32 actor_can_use_card_effect(Actor *actor);
s32 actor_cell_rule_met(Actor *actor);
}
extern "C" void func_0014F780(void *p);

/* A node of the int list: the value, then the previous and next nodes. */
struct IntNode {
    /* 0x00 */ s32 value;
    /* 0x04 */ IntNode *prev;
    /* 0x08 */ IntNode *next;
    ~IntNode(); /* 0x341B00, deleting (short flag) */ /* hand */
    void operator delete(void *p) { func_0014F780(p); }
};

/* The int list (IntList) is in game/actor.h. */

/* What player_char_data_get returns for a card number. */
typedef struct UnkCardData {
    /* 0x00 */ char pad00[6];
    /* 0x06 */ u8 unk06;
} UnkCardData;

extern "C" {
/* Message functions declared per unit (game/message.h says why); the definitions take s32. */
u8 *msg_get(MsgTable *table, s32 group, u16 n, s32 *size);
/* View: game_30A050 defines it with an s32 value. */
void msg_buf_put_u16(MsgBuf *buf, u16 value);

/* The text window of an object of the manager. */
MsgWindow *battle_mgr_get_panel(BattleMgr *mgr, BattleObj *obj);

extern const u8 g_element_glyph[];
extern const u8 D_00424260[];
extern const u8 g_stage_chars[];
extern const s8 D_00424270[];

void *operator_new(u32 size);
void func_0014F780(void *p);
s32 actor_resolve_code(s32 code, s32 start);
UnkCardData *player_char_data_get(u8 card);
s32 board_cell_tile_at(void *board, s32 x, s32 y);

IntNode *__dt__7IntNodeFv(IntNode *node, s32 flags);
void intnode_delete_tail(IntNode *node);
void __dl__7IntNodeFPv(void *p);
IntList *__ct__7IntListFv(IntList *list);
IntList *__dt__7IntListFv(IntList *list, s32 flags);
s32 intlist_append(IntList *list, s32 value);
s32 intlist_get(IntList *list, s32 index);
void func_00341DC0(MsgBuf *pkt, u8 *op);
void msg_field_save_entries(MsgBuf *pkt);
void msg_field_panel_size(MsgBuf *pkt);
void msg_field_side(MsgBuf *pkt);
void func_00342740(MsgBuf *pkt);
void msg_field_cursor_element(MsgBuf *pkt);
void func_003427A0(MsgBuf *pkt);
void msg_field_target_gauge(MsgBuf *pkt);
void msg_field_attacker_gauge(MsgBuf *pkt);
void msg_field_element_table(MsgBuf *pkt);
void msg_field_cell_elements(MsgBuf *pkt);
void msg_field_cursor_cell(MsgBuf *pkt);
void func_00342AD0(MsgBuf *pkt);
void func_00342BC0(MsgBuf *pkt);
void func_00342C10(MsgBuf *pkt);
s32 func_00343C40(MsgBuf *pkt);
s32 func_00343C70(MsgBuf *pkt);
s32 func_00343CE0(MsgBuf *pkt);
s32 func_00343D10(MsgBuf *pkt);
s32 func_00343DB0(MsgBuf *pkt);
s32 func_00343E00(MsgBuf *pkt);
s32 func_00343EC0(MsgBuf *pkt);
s32 func_003444D0(MsgBuf *pkt);
s32 func_003444F0(MsgBuf *pkt);
s32 func_00344510(MsgBuf *pkt);
s32 script_op_menu_box_width(MsgBuf *pkt);
void func_00342C40(MsgBuf *pkt, u8 *side);
void func_00342ED0(MsgBuf *pkt, u8 *side);
void func_00343050(MsgBuf *pkt);
void msg_field_card_slot(MsgBuf *pkt);
s32 func_00349090(MsgBuf *pkt);
void battle_screen_put_actor_effect_text(MsgBuf *pkt, s32 arg1, Actor *rec);
s32 battle_screen_actor_effect_text(MsgBuf *pkt, s32 arg1);
s32 script_op_framed_box(MsgBuf *pkt, s32 arg1, u8 *ops);
s32 script_op_box(MsgBuf *pkt, s32, u8 *ops);
s32 script_op_player0_name_box(MsgBuf *pkt, MsgBuf *text);
s32 script_op_player0_name(MsgBuf *pkt, MsgBuf *text);
s32 func_00344110(MsgBuf *pkt);
s32 script_op_opponent_name(MsgBuf *pkt, MsgBuf *text);
s32 func_00345340(MsgBuf *pkt);
s32 script_op_points_panel(MsgBuf *pkt, MsgBuf *text);
s32 script_op_round_number(MsgBuf *pkt);
void func_003453C0(MsgBuf *pkt, s32, u8 flags, s32 id);
void func_003455E0(MsgBuf *pkt, s32, u8 flags, s32 id, s32 pos);
void packet_put_box(MsgBuf *pkt, s32 x, s32 y, s32 w, s32 h);

}

/* The node's (deleting) destructor. */
#ifdef NON_MATCHING
IntNode::~IntNode() {
    intnode_delete_tail(this);
    value = 0;
    prev = 0;
    next = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", __dt__7IntNodeFv);
#endif

/* Deletes every node after this one (recursing through next) and clears next. */
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", intnode_delete_tail);

/* The node's operator delete. */
void __dl__7IntNodeFPv(void *p) {
    func_0014F780(p);
}

/* The list's constructor: no nodes, count 0. Returns the list. */
IntList *__ct__7IntListFv(IntList *list) {
    list->head = 0;
    list->count = 0;
    return list;
}

/* The list's deleting destructor. */
IntList *__dt__7IntListFv(IntList *list, s32 flags) {
    if (list != NULL) {
        if (list->head != NULL) {
            __dt__7IntNodeFv(list->head, 1);
            list->head = 0;
        }
        list->count = 0;
        if ((s16)flags > 0) {
            func_0014F780(list);
        }
    }
    return list;
}

/* Appends a node holding value. */
s32 intlist_append(IntList *list, s32 value) {
    IntNode *node = list->head;
    IntNode *added;

    if (node != NULL) {
        while (node->next != NULL) {
            node = node->next;
        }
        added = (IntNode *)operator_new(sizeof(IntNode));
        if (added != NULL) {
            added->value = value;
            added->prev = 0;
            added->next = 0;
        }
        node->next = added;
        node->next->prev = node;
    } else {
        added = (IntNode *)operator_new(sizeof(IntNode));
        if (added != NULL) {
            added->value = value;
            added->prev = 0;
            added->next = 0;
        }
        list->head = added;
    }
    return ++list->count;
}

/* The value of node index, or -1. */
s32 intlist_get(IntList *list, s32 index) {
    s32 i;
    IntNode *node;

    node = list->head;

    for (i = 0; i < index; i++) {
        if (node == NULL) {
            return -1;
        }
        node = node->next;
    }
    if (node == NULL) {
        return -1;
    }
    return node->value;
}

/* Field: text 1 or 2 of message group 1, by byte 3 of the field's code. */
void func_00341DC0(MsgBuf *pkt, u8 *op) {
    if (op[3] == 0) {
        msg_buf_put_text(pkt, msg_get(g_battle_mgr->msgs, 1, 1, 0));
    } else {
        msg_buf_put_text(pkt, msg_get(g_battle_mgr->msgs, 1, 2, 0));
    }
}

/* Field: the side's four save entries (base + save slot * 3): each entry's number, then two
 * bytes from the entry or 0xF0 when the entry is unused. The side is the next byte read. */
void msg_field_save_entries(MsgBuf *pkt) {
    u8 side = pkt->data[pkt->readPos++];
    s32 base;
    s32 i;

    s32 state;
    s32 value;

    battle_mgr_get_panel(g_battle_mgr, g_battle_mgr->objs[side]);
    base = g_battle_mgr->menus[side]->chosen + g_card_manager.saveSlot * 3;
    for (i = 0; i < 4; i++) {
        msg_buf_put_u32(pkt, base + 1 + i);
        state = g_save_image.entries[base + i].round;
        if (state == 0xFE || (state > 0 && state < 100)) {
            value = g_save_image.entries[base + i].unk0B[4];
            if (value < 25) {
                pkt->data[pkt->writePos++] = value;
            } else {
                pkt->data[pkt->writePos++] = 0xF0;
            }
            value = g_save_image.entries[base + i].unk40;
            if (value < 8) {
                pkt->data[pkt->writePos++] = value + 8;
            } else {
                pkt->data[pkt->writePos++] = 0xF0;
            }
        } else {
            pkt->data[pkt->writePos++] = 0xF0;
            pkt->data[pkt->writePos++] = 0xF0;
        }
    }
}

/* Field: the size of the side's text window, width / 32 and height / 8 in 8.8 fixed point. */
void msg_field_panel_size(MsgBuf *pkt) {
    u8 side = pkt->data[pkt->readPos++];
    MsgWindow *unit = battle_mgr_get_panel(g_battle_mgr, g_battle_mgr->objs[side]);

    msg_buf_put_u16(pkt, (unit->width << 8) / 32);
    msg_buf_put_u16(pkt, (unit->height << 8) / 8);
}

/* Builds the selected actor's command menu packet: the entries the actor allows (bits of
 * g_command_menu_entries, counted in g_command_menu_count), the window size from the count, one byte per entry
 * (0x13-0x17, 0xA5, 0xA6, 0x61) and 0xF0 up to eight. */
extern "C" void msg_field_command_menu(MsgBuf *pkt) {
    Layer2DUnit unit;
    Actor *actor;
    ActorInfo *info;
    u8 notMine;
    u8 over;
    s32 i;

    layer2d_unit_copy(&unit, g_layer2d->units[0x2D]);
    actor = &g_board_actors[g_current_actor];
    over = 0;
    notMine = g_battle_player == actor->info->owner ? 0 : 1;
    g_command_menu_entries = 0;
    g_command_menu_count = 0;
    board_cursor_mark_actor();
    info = actor->info;
    if ((u16)actor->cost > g_battle_state.players[info->owner].points) {
        over = 1;
    }
    if (notMine != 0 || info->bits11.bit0) {
        g_command_menu_entries |= 0x100;
        g_command_menu_count++;
    } else if (info->bits10.bit3 == 1) {
        if (!info->bits11.bit1 && over == 0) {
            D_0050323C = 0;
            g_command_menu_entries |= 4;
            g_command_menu_count++;
        }
        g_command_menu_entries |= 0x100;
        g_command_menu_count++;
    } else {
        battle_find_card_combos();
        info = actor->info;
        if (!info->bits11.bit1 && over == 0) {
            D_0050323C = 0;
            g_command_menu_entries |= 8;
            g_command_menu_count++;
        }
        if (actor->bits155.bit0 && over == 0 && actor->info->fields11b.kind != 3 && g_current_actor != 0 &&
            g_current_actor != 0x10) {
            g_command_menu_entries |= 0x10;
            g_command_menu_count++;
        }
        info = actor->info;
        if (!info->bits11.bit1 && info->fields11b.kind != 3 && actor_can_use_card_effect(actor)) {
            g_command_menu_entries |= 0x20;
            g_command_menu_count++;
        }
        info = actor->info;
        if (!info->bits11.bit1 && info->fields11b.kind != 3 && over == 0 &&
            actor_cell_rule_met(actor)) {
            g_command_menu_entries |= 0x40;
            g_command_menu_count++;
        }
        info = actor->info;
        if (!info->bits11.bit1 && info->fields11b.kind != 3 && actor->bits134.bit7) {
            g_command_menu_entries |= 0x80;
            g_command_menu_count++;
        }
        info = actor->info;
        if (!info->bits11.bit1) {
            g_command_menu_entries |= 0x100;
            g_command_menu_count++;
        }
        info = actor->info;
        if (info->bits11.bit1 == 1 || flag_test(0x404)) {
            g_command_menu_entries |= 0x400;
            g_command_menu_count++;
        }
    }
    msg_buf_put_u16(pkt, g_command_menu_count * 0x300 - 0x200);
    msg_buf_put_u16(pkt, g_command_menu_count * 0x300 - 0x200);
    msg_buf_put_u16(pkt, g_command_menu_count * 0x18);
    msg_buf_put_u16(pkt, g_command_menu_count * 0x18);
    msg_buf_put_u16(pkt, g_command_menu_count * 0x18);
    msg_buf_put_u16(pkt, g_command_menu_count * 0x300);
    if (g_command_menu_entries & 4) {
        pkt->data[pkt->writePos++] = 0x13;
    }
    if (g_command_menu_entries & 8) {
        pkt->data[pkt->writePos++] = 0x14;
    }
    if (g_command_menu_entries & 0x10) {
        pkt->data[pkt->writePos++] = 0x15;
    }
    if (g_command_menu_entries & 0x20) {
        pkt->data[pkt->writePos++] = 0x16;
    }
    if (g_command_menu_entries & 0x40) {
        pkt->data[pkt->writePos++] = 0xA6;
    }
    if (g_command_menu_entries & 0x80) {
        pkt->data[pkt->writePos++] = 0xA5;
    }
    if (g_command_menu_entries & 0x100) {
        pkt->data[pkt->writePos++] = 0x17;
    }
    if (g_command_menu_entries & 0x400) {
        pkt->data[pkt->writePos++] = 0x61;
    }
    for (i = g_command_menu_count; i < 8; i++) {
        pkt->data[pkt->writePos++] = 0xF0;
    }
    layer2d_unit_delete(&unit, 0);
}

/* Field: code 0x40 or 0x41 for the side to play. */
void msg_field_side(MsgBuf *pkt) {
    if (g_battle_state.vars.side == 0) {
        msg_buf_put_u16(pkt, 0x40);
    } else {
        msg_buf_put_u16(pkt, 0x41);
    }
}

/* Field: the cursor index + 0x30 as a u16 (what the code stands for is not known). */
void func_00342740(MsgBuf *pkt) {
    msg_buf_put_u16(pkt, g_battle_mgr->menus[3]->index + 0x30);
}

/* Field: the element glyph of the cursor index, then the index + 0x20. */
void msg_field_cursor_element(MsgBuf *pkt) {
    u8 index = g_battle_mgr->menus[3]->index;

    pkt->data[pkt->writePos++] = g_element_glyph[index];
    msg_buf_put_u16(pkt, index + 0x20);
}

/* Field: the cursor index + 0x28 as a u16. */
void func_003427A0(MsgBuf *pkt) {
    msg_buf_put_u16(pkt, g_battle_mgr->menus[3]->index + 0x28);
}

/* Field: a gauge for the target actor: owner mark 0x22 or 0x24, the bar length
 * (value * 0x1400 / maximum, value at info 0x08, maximum at 0x138), then both in 4 digits. */
void msg_field_target_gauge(MsgBuf *pkt) {
    Actor *state = g_attack.target;

    if (state->info->owner != 0) {
        pkt->data[pkt->writePos++] = 0x24;
    } else {
        pkt->data[pkt->writePos++] = 0x22;
    }
    msg_buf_put_u16(pkt, state->info->hp * 0x1400 / state->maxHp);
    msg_buf_put_digits(pkt, state->info->hp, 4);
    msg_buf_put_digits(pkt, state->maxHp, 4);
}

/* Field: msg_field_target_gauge's gauge for the attacking actor. */
void msg_field_attacker_gauge(MsgBuf *pkt) {
    Actor *state = g_attack.attacker;

    if (state->info->owner != 0) {
        pkt->data[pkt->writePos++] = 0x24;
    } else {
        pkt->data[pkt->writePos++] = 0x22;
    }
    msg_buf_put_u16(pkt, state->info->hp * 0x1400 / state->maxHp);
    msg_buf_put_digits(pkt, state->info->hp, 4);
    msg_buf_put_digits(pkt, state->maxHp, 4);
}

/* Field: the eight element glyphs, each with its 3-digit value from row vars.unk14E of
 * g_tile_side_bonus. */
void msg_field_element_table(MsgBuf *pkt) {
    s32 i;

    for (i = 0; i < 8; i++) {
        pkt->data[pkt->writePos++] = g_element_glyph[i];
        msg_buf_put_digits(pkt, g_tile_side_bonus[g_battle_state.vars.unk14E][i], 3);
    }
}

/* Field: the eight element glyphs, each with its 3-digit value from the g_tile_side_value row that
 * board_cell_tile_at gives for the cell at g_board_marker.cell. */
void msg_field_cell_elements(MsgBuf *pkt) {
    s32 i;

    for (i = 0; i < 8; i++) {
        pkt->data[pkt->writePos++] = g_element_glyph[i];
        msg_buf_put_digits(pkt, g_tile_side_value[board_cell_tile_at(g_board, g_board_marker.cell.x, g_board_marker.cell.z)][i], 3);
    }
}

/* Field: the cell coordinates g_board_marker.cell.x and .z as two numbers. */
void msg_field_cursor_cell(MsgBuf *pkt) {
    msg_buf_put_u32(pkt, g_board_marker.cell.x);
    msg_buf_put_u32(pkt, g_board_marker.cell.z);
}

/* Field: the element glyph of the current player's first actor (code 0 or 0x10), then the
 * player's byte at 0x14 in 3 digits. */
void func_00342AD0(MsgBuf *pkt) {
    s32 player = g_actor_selection.current == 0 ? 0 : 1;
    Actor *rec;

    if (g_actor_selection.current == 0) {
        rec = &g_board_actors[actor_resolve_code(0, 0)];
    } else {
        rec = &g_board_actors[actor_resolve_code(0x10, 0)];
    }
    pkt->data[pkt->writePos++] = g_element_glyph[rec->element];
    msg_buf_put_digits(pkt, g_battle_state.players[player].unk14, 3);
}

/* Field: three numbers of player 0 (0x0E, 0x02, 0x0C). */
void func_00342BC0(MsgBuf *pkt) {
    msg_buf_put_u32(pkt, g_battle_state.players[0].cardLimit);
    msg_buf_put_u32(pkt, g_battle_state.players[0].pointsBound);
    msg_buf_put_u32(pkt, g_battle_state.players[0].valueLimit);
}

/* Field: the number at 0x02 of the side to play. */
void func_00342C10(MsgBuf *pkt) {
    msg_buf_put_u32(pkt, g_battle_state.players[g_battle_state.vars.side].pointsBound);
}

/* Field: three glyph pairs for the side's choice `base` out of six, as a ring: the previous
 * and the next choice from one glyph set (16-27), the chosen one from another (2-6 and 14 with
 * 9-13 and 15). With no side it shows choice 0 between 5 and 1. */
#ifdef NON_MATCHING
void func_00342C40(MsgBuf *pkt, u8 *side) {
    WindowMenu *s = g_battle_mgr->menus[*side];
    u8 a[6] = {2, 3, 4, 5, 6, 14};
    u8 b[6] = {9, 10, 11, 12, 13, 15};
    u8 c[6] = {16, 18, 20, 22, 24, 26};
    u8 d[6] = {17, 19, 21, 23, 25, 27};
    s32 i;
    u8 prev;
    u8 next;

    if (s != NULL) {
        i = s->chosen;
        if (i == 0) {
            pkt->data[pkt->writePos++] = c[5];
            pkt->data[pkt->writePos++] = d[5];
            pkt->data[pkt->writePos++] = a[0];
            pkt->data[pkt->writePos++] = b[0];
            pkt->data[pkt->writePos++] = c[1];
            pkt->data[pkt->writePos++] = d[1];
        } else {
            prev = (i + 5) % 6;
            next = (i + 1) % 6;
            pkt->data[pkt->writePos++] = c[prev];
            pkt->data[pkt->writePos++] = d[prev];
            pkt->data[pkt->writePos++] = a[i];
            pkt->data[pkt->writePos++] = b[i];
            pkt->data[pkt->writePos++] = c[next];
            pkt->data[pkt->writePos++] = d[next];
        }
    } else {
        pkt->data[pkt->writePos++] = c[5];
        pkt->data[pkt->writePos++] = d[5];
        pkt->data[pkt->writePos++] = a[0];
        pkt->data[pkt->writePos++] = b[0];
        pkt->data[pkt->writePos++] = c[1];
        pkt->data[pkt->writePos++] = d[1];
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_00342C40);
#endif

/* Field: five byte pairs, glyph i + 2 then i + 9 for the side's choice `base` (0xF0, blank, for
 * the others and for every one when there is no side). */
#ifdef NON_MATCHING
void func_00342ED0(MsgBuf *pkt, u8 *side) {
    WindowMenu *s = g_battle_mgr->menus[*side];
    s32 i;

    if (s != NULL) {
        for (i = 0; i < 5; i++) {
            pkt->data[pkt->writePos++] = i + 2;
            if (i == s->chosen) {
                pkt->data[pkt->writePos++] = i + 9;
            } else {
                pkt->data[pkt->writePos++] = 0xF0;
            }
        }
    } else {
        for (i = 0; i < 5; i++) {
            pkt->data[pkt->writePos++] = i + 2;
            pkt->data[pkt->writePos++] = 0xF0;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", func_00342ED0);
#endif

/* Field: code 0xF22 (0xF24 in game mode 3) and the side's window frame sizes. */
void func_00343050(MsgBuf *pkt) {
    u8 side = pkt->data[pkt->readPos++];
    MsgWindow *unit = battle_mgr_get_panel(g_battle_mgr, g_battle_mgr->objs[side]);

    if (flag_get_number(0x445, 2) == 3) {
        msg_buf_put_u16(pkt, 0xF24);
    } else {
        msg_buf_put_u16(pkt, 0xF22);
    }
    msg_buf_put_u16(pkt, ((unit->width + 0x10) << 8) / 32);
    msg_buf_put_u16(pkt, ((unit->height + 0x10) << 8) / 8);
    msg_buf_put_u16(pkt, ((unit->width + 0x10) << 8) / 32);
    msg_buf_put_u16(pkt, unit->height - 2);
    msg_buf_put_u16(pkt, ((unit->width + 0x10) << 8) / 32);
}

/* Field: the memory-card screen's codes: by game mode and flag 0x490, by card port, then the
 * save slot (0x220 + slot) and offsets that change at the first and last slot. */
void msg_field_card_slot(MsgBuf *pkt) {
    u8 side = pkt->data[pkt->readPos++];

    battle_mgr_get_panel(g_battle_mgr, g_battle_mgr->objs[side]);
    if (flag_get_number(0x445, 2) == 3) {
        msg_buf_put_u16(pkt, 0xF9E);
    } else {
        msg_buf_put_u16(pkt, 0xF9D);
    }
    if (flag_test(0x490)) {
        if (flag_get_number(0x445, 2) == 3) {
            msg_buf_put_u16(pkt, 0x234);
            msg_buf_put_u16(pkt, 0x232);
            msg_buf_put_u16(pkt, 0x18);
        } else if (flag_get_number(0x445, 2) == 2) {
            msg_buf_put_u16(pkt, 0x233);
            msg_buf_put_u16(pkt, 0x232);
            msg_buf_put_u16(pkt, 0x18);
        } else {
            msg_buf_put_u16(pkt, 0x232);
            msg_buf_put_u16(pkt, 0x233);
            msg_buf_put_u16(pkt, 0xFFD0);
        }
    } else if (flag_get_number(0x445, 2) == 3) {
        msg_buf_put_u16(pkt, 0x234);
        msg_buf_put_u16(pkt, 0x200);
        msg_buf_put_u16(pkt, 0x18);
    } else if (flag_get_number(0x445, 2) == 2) {
        msg_buf_put_u16(pkt, 0x233);
        msg_buf_put_u16(pkt, 0x200);
        msg_buf_put_u16(pkt, 0x18);
    } else {
        msg_buf_put_u16(pkt, 0x200);
        msg_buf_put_u16(pkt, 0x233);
        msg_buf_put_u16(pkt, 0xFFD0);
    }
    if (g_card_manager.port == 0) {
        msg_buf_put_u16(pkt, 0x201);
        msg_buf_put_u16(pkt, 0x18);
    } else if (g_card_manager.port == 1) {
        msg_buf_put_u16(pkt, 0x202);
        msg_buf_put_u16(pkt, 0x18);
    } else {
        msg_buf_put_u16(pkt, 0x201);
        msg_buf_put_u16(pkt, 0xFFE8);
    }
    msg_buf_put_u16(pkt, g_card_manager.saveSlot + 0x220);
    msg_buf_put_u16(pkt, 0x228);
    if (g_card_manager.saveSlot == 0) {
        msg_buf_put_u16(pkt, 0xFFBC);
        msg_buf_put_u16(pkt, 0x44);
    } else if (g_card_manager.saveSlot == 8) {
        msg_buf_put_u16(pkt, 0x44);
        msg_buf_put_u16(pkt, 0xFFBC);
    } else {
        msg_buf_put_u16(pkt, 0x44);
        msg_buf_put_u16(pkt, 0x44);
    }
}

/* Misses: the game keeps the digit index constant through the first three digit loops
 * (docs/hard-functions.md). */
#ifdef NON_MATCHING
/* The largest value msg_buf_put_clamped_digits writes with 1 to 4 digits. */
typedef struct UnkDigitLimits {
    u16 v[4];
} UnkDigitLimits;
extern "C" {
extern const UnkDigitLimits D_00416CA0;
void msg_buf_put_clamped_digits(MsgBuf *pkt, u16 base, u16 count, u16 value);
}

/* Writes `value` to `pkt` as `count` decimal digits, most significant first, each as the u16
 * `base` + digit (a message field's number in glyph codes; msg_field_save_entry_details). A value too big for
 * 1 to 4 digits is clamped to 9, 99, 999 or 9999 (D_00416CA0). */
extern "C" void msg_buf_put_clamped_digits(MsgBuf *pkt, u16 base, u16 count, u16 value) {
    u8 digits[5];
    UnkDigitLimits limits = D_00416CA0;
    s32 i;

    if (count == 0) {
        return;
    }
    digits[0] = 0;
    digits[1] = 0;
    digits[2] = 0;
    digits[3] = 0;
    digits[4] = 0;
    if (count < 5 && limits.v[count - 1] < value) {
        value = limits.v[count - 1];
    }
    i = 4;
    for (;;) {
        if (value < 10000) {
            break;
        }
        value -= 10000;
        digits[i]++;
    }
    i--;
    for (;;) {
        if (value < 1000) {
            break;
        }
        value -= 1000;
        digits[i]++;
    }
    i--;
    for (;;) {
        if (value < 100) {
            break;
        }
        value -= 100;
        digits[i]++;
    }
    i--;
    for (;;) {
        if (value < 10) {
            break;
        }
        value -= 10;
        digits[i]++;
    }
    i--;
    digits[i] = value;
    for (i = count; i > 0; i--) {
        msg_buf_put_u16(pkt, base + digits[i - 1]);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", msg_buf_put_clamped_digits);
#endif

/* Field (the last entry of g_msg_field_handlers): the details of one save entry for the battle
 * manager object code[0], entry (object - 4) + 3 * D_0050A25C of g_save_image's entries, as
 * msg_field_save_entries numbers them (three per page). It puts fixed codes (0x215 + entry,
 * 0x22B-0x22D for the entry the object at 0x160 marks, else 0x22E-0x230) and the entry's number;
 * when the entry is used (byte 0x08 not 0xFF) the text copied at 0x18 (into the object's own
 * MsgBuf at 0x3988, made on first use), the bytes 0x0B-0x0D and the eight from 0x10 as numbers,
 * a code from byte 0x40, codes from byte 0x0F when it is below 0x1A (grouped by fives) and, by
 * byte 0x09 and later bytes, more fixed codes. Which screen shows it is not checked. */
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", msg_field_save_entry_details);

/* Screen op: on player 0's turn (vars.side 0) a box sized to player 0's name (g_battle_state.unk8A0;
 * it grows with names wider than 0x74 pixels) with the name as its text, on the other side's turn a fixed box with
 * code 0x41. Returns 1. */
#ifdef NON_MATCHING
s32 script_op_player0_name_box(MsgBuf *pkt, MsgBuf *text) {
    MsgWindow *mem = (MsgWindow *)operator_new(0x1A64);
    MsgWindow *font = mem;
    s32 len;
    u16 width;

    if (mem != NULL) {
        font = msg_window_init(mem, 0x280, 0x28);
    }
    if (g_battle_state.vars.side == 0) {
        len = (u16)msg_line_width(font, g_battle_state.unk8A0, 0);
        width = len < 0x74 ? 0x10 : (u16)(len - 0x64);
        msg_buf_put_u16(pkt, width * 16);
        msg_buf_put_u16(pkt, width + 0xA0);
        msg_buf_put_u16(pkt, width * 8 + 0x500);
        msg_buf_put_u16(pkt, 0x3F);
        msg_buf_put_text(text, g_battle_state.unk8A0);
        text->data[text->writePos++] = 0x1F;
    } else {
        msg_buf_put_u16(pkt, 0x100);
        msg_buf_put_u16(pkt, 0xB0);
        msg_buf_put_u16(pkt, 0x580);
        msg_buf_put_u16(pkt, 0x41);
    }
    msg_window_delete(font, 1);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", script_op_player0_name_box);
#endif

/* Screen op: the cursor index + 8. Returns 1, like every handler of g_battle_screen_ops. */
s32 func_00343C40(MsgBuf *pkt) {
    s32 index = g_battle_mgr->menus[3]->sindex;

    pkt->data[pkt->writePos++] = index + 8;
    return 1;
}

/* Screen op: the element glyph of the cursor index and 0x10 + its D_00424270 offset. */
s32 func_00343C70(MsgBuf *pkt) {
    u8 index = g_battle_mgr->menus[3]->index;

    pkt->data[pkt->writePos++] = g_element_glyph[index];
    s32 offset = D_00424270[index];
    pkt->data[pkt->writePos++] = offset + 0x10;
    return 1;
}

/* Screen op: the cursor index as one byte. */
s32 func_00343CE0(MsgBuf *pkt) {
    pkt->data[pkt->writePos++] = g_battle_mgr->menus[3]->index;
    return 1;
}

/* Screen op: from the second cursor, 2 at index 0, 1 at index 5, else 0, 10, index + 11. */
s32 func_00343D10(MsgBuf *pkt) {
    s32 index = g_battle_mgr->menus[7]->index;

    if (index == 0) {
        pkt->data[pkt->writePos++] = 2;
    } else if (index == 5) {
        pkt->data[pkt->writePos++] = 1;
    } else {
        pkt->data[pkt->writePos++] = 0;
        pkt->data[pkt->writePos++] = 10;
        pkt->data[pkt->writePos++] = index + 11;
    }
    return 1;
}

/* Screen op: the second cursor's value + stage * 5 - 5, one byte. */
s32 func_00343DB0(MsgBuf *pkt) {
    s32 value = g_battle_mgr->menus[7]->cursor;

    pkt->data[pkt->writePos++] = value + g_battle_state.vars.stage * 5 - 5;
    return 1;
}

/* Screen op: 1 when flag 0x31C + value + stage * 5 is set in game mode 0, else 0; then the
 * second cursor's value + 0x1E. */
s32 func_00343E00(MsgBuf *pkt) {
    u16 value = g_battle_mgr->menus[7]->cursor;

    if (flag_test(value + g_battle_state.vars.stage * 5 + 0x31C) && flag_get_number(0x445, 2) == 0) {
        pkt->data[pkt->writePos++] = 1;
    } else {
        pkt->data[pkt->writePos++] = 0;
    }
    pkt->data[pkt->writePos++] = value + 0x1E;
    return 1;
}

/* Screen op: two bytes, 5 and 5 in game mode 2, else 0x14 and 0x14. */
s32 func_00343EC0(MsgBuf *pkt) {
    if (flag_get_number(0x445, 2) == 2) {
        pkt->data[pkt->writePos++] = 5;
        pkt->data[pkt->writePos++] = 5;
    } else {
        pkt->data[pkt->writePos++] = 0x14;
        pkt->data[pkt->writePos++] = 0x14;
    }
    return 1;
}

/* Screen op: player 0's element glyphs, then a title centred at x 0x98: the name at
 * g_battle_state.unk8A0 in game mode 2 (copied to text), else text 1 of message group 1. */
s32 script_op_player0_name(MsgBuf *pkt, MsgBuf *text) {
    MsgWindow *mem = (MsgWindow *)operator_new(0x1A64);
    MsgWindow *font = mem;

    if (mem != NULL) {
        font = msg_window_init(mem, 0x280, 0x28);
    }
    pkt->data[pkt->writePos++] = g_element_glyph[g_battle_state.players[0].element];
    pkt->data[pkt->writePos++] = D_00424260[g_battle_state.players[0].element];
    if (flag_get_number(0x445, 2) == 2) {
        msg_buf_put_u16(pkt, 0x98 - (u16)msg_line_width(font, g_battle_state.unk8A0, 0) / 2);
        msg_buf_put_u16(pkt, 0x3F);
        msg_buf_put_text(text, g_battle_state.unk8A0);
        text->data[text->writePos++] = 0x1F;
    } else {
        msg_buf_put_u16(pkt, 0x98 - (u16)msg_line_width(font, msg_get(g_battle_mgr->msgs, 1, 1, 0), 0) / 2);
        msg_buf_put_u16(pkt, 1);
    }
    msg_window_delete(font, 1);
    return 1;
}

/* Screen op: three bytes for the second cursor's column (value % 5) on this stage, with
 * flag 0x321 + column + stage * 5 - 5 deciding the first in game mode 0. */
s32 func_00344110(MsgBuf *pkt) {
    s32 index = g_battle_mgr->menus[7]->cursor % 5;
    s32 flag = index + g_battle_state.vars.stage * 5 - 5;

    if (flag_get_number(0x445, 2) == 2) {
        pkt->data[pkt->writePos++] = 0;
        pkt->data[pkt->writePos++] = 5;
        pkt->data[pkt->writePos++] = 5;
    } else {
        if (flag_test(flag + 0x321) && flag_get_number(0x445, 2) == 0) {
            pkt->data[pkt->writePos++] = 1;
        } else {
            pkt->data[pkt->writePos++] = 0;
        }
        pkt->data[pkt->writePos++] = index + 0x15;
        pkt->data[pkt->writePos++] = index + 0x15;
    }
    return 1;
}

/* Screen op: an element glyph pair and a name centred at x 0x98, for the player character
 * g_stage_chars gives for the second cursor's column and stage (five per stage; its name is its
 * message of group 1), or player 1's own in game mode 2, so most likely the opponent being
 * picked. Returns 1. */
s32 script_op_opponent_name(MsgBuf *pkt, MsgBuf *text) {
    UnkCardData *data;
    WindowMenu *cursor = g_battle_mgr->menus[7];
    MsgWindow *mem = (MsgWindow *)operator_new(0x1A64);
    MsgWindow *font = mem;
    s32 card;

    if (mem != NULL) {
        font = msg_window_init(mem, 0x280, 0x28);
    }
    card = g_stage_chars[(u8)(cursor->cursor % 5 + (g_battle_state.vars.stage * 5 - 5))];
    if (flag_get_number(0x445, 2) == 2) {
        pkt->data[pkt->writePos++] = g_element_glyph[g_battle_state.players[1].element];
        pkt->data[pkt->writePos++] = D_00424260[g_battle_state.players[1].element];
        msg_buf_put_u16(pkt, 0x98 - (u16)msg_line_width(font, g_battle_state.players[0].unk2C, 0) / 2);
        msg_buf_put_u16(pkt, 0x3F);
        msg_buf_put_text(text, g_battle_state.players[0].unk2C);
        text->data[text->writePos++] = 0x1F;
    } else {
        u8 id;
        s32 width;

        data = player_char_data_get(card);
        id = card;
        width = (u16)msg_line_width(font, msg_get(g_battle_mgr->msgs, 1, id, 0), 0);

        pkt->data[pkt->writePos++] = g_element_glyph[data->unk06 & 0xF];
        pkt->data[pkt->writePos++] = D_00424260[data->unk06 & 0xF];
        msg_buf_put_u16(pkt, 0x98 - width / 2);
        msg_buf_put_u16(pkt, id);
    }
    msg_window_delete(font, 1);
    return 1;
}

/* Screen ops func_003444D0, func_003444F0, func_00344510: one constant u16 each (0x30, 0x13C, 0x34). */
s32 func_003444D0(MsgBuf *pkt) {
    msg_buf_put_u16(pkt, 0x30);
    return 1;
}

s32 func_003444F0(MsgBuf *pkt) {
    msg_buf_put_u16(pkt, 0x13C);
    return 1;
}

s32 func_00344510(MsgBuf *pkt) {
    msg_buf_put_u16(pkt, 0x34);
    return 1;
}

/* Screen op: a width from the menu count of g_actor_set (count * 56 + 0x5C, 400 from 6 on). */
s32 script_op_menu_box_width(MsgBuf *pkt) {
    s32 n = g_actor_set.menu.countByte;

    if (n < 6) {
        msg_buf_put_u16(pkt, n * 56 + 0x5C);
    } else {
        msg_buf_put_u16(pkt, 400);
    }
    return 1;
}

/* Screen op: writes how two stats of g_current_actor (0x142 and 0x144) would change on the cursor
 * cell, as a signed number each.
 * - Two stack copies of the actor (its words from 0x134 and its record at 0x130) get the card
 *   (actor_set_card) and actor_recalc_stats_mode; only the second gets the tile bonus
 *   (actor_add_tile_bonus_mode with terrain D_0048FF2E, or with 9 / 0x30 on boards 9 / 0xE when
 *   the cursor cell has bit 6 of byte 0x0E) and the cell bonus at g_cursor_cell_x/_y
 *   (actor_add_cell_bonus_at); both then take actor_effect_apply and actor_clamp_stats.
 * - Each difference (second minus first; the first is 0 for card 0x115) is written as
 *   0xF0 0x9B 0x9B 0x9B 0xF0 when 0, else as four digits (msg_buf_put_digits) whose first
 *   non-blank one gets the sign glyph before it (0x7F above, 0x9B below), as the two
 *   stat-difference lines of the message opcodes do (docs/game-engine.md). */
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", script_op_cell_bonus_stat_diffs);

/* Screen op: the side bonuses of the cursor cell's tile (board_tile_side_bonus), one number per
 * side with the edited one marked (msg_buf_put_digits_marked). The board editor opcode
 * script_op_edit_tile_side_bonus redraws object 9 with it after each change. The tile is vars.unk14E, or 9 / 0x30
 * on boards 9 / 0xE when the cursor cell is blocked. Writes 0 when no side has a bonus; else 1, then
 * per side its element glyph, a position from D_00416C60 (the layout row for 1-5 sides) and the
 * bonus in 3 digits, then 0xF0 padding up to five entries (script_op_cell_side_values' layout). */
#ifdef NON_MATCHING
extern "C" {
s32 board_tile_side_bonus(Board *board, s32 tile, s32 side);
extern s16 D_00416C60[15];
}
extern "C" s32 script_op_tile_side_bonuses(MsgBuf *pkt) {
    u8 sides[8];
    u8 values[8];
    s32 tile = g_battle_state.vars.unk14E;
    s32 i;
    s32 count;
    s16 mark;

    count = 0;
    if (g_board != NULL) {
        if (g_board->cells != NULL) {
            if (g_battle_state.vars.unk146 == 9) {
                if (g_board->cells[g_board_marker.cell.x + g_board_marker.cell.z * g_board->grids[g_board->gridIndex]->w].bits.blocked) {
                    tile = g_battle_state.vars.unk146;
                }
            } else if (g_battle_state.vars.unk146 == 0xE) {
                if (g_board->cells[g_board_marker.cell.x + g_board_marker.cell.z * g_board->grids[g_board->gridIndex]->w].bits.blocked) {
                    tile = 0x30;
                }
            }
        }
        for (i = 0; i < 8; i++) {
            s32 bonus = board_tile_side_bonus(g_board, tile, i);

            if (bonus != 0) {
                values[count] = bonus;
                sides[count] = i;
                count++;
            }
        }
    }
    if (count == 0) {
        pkt->data[pkt->writePos++] = 0;
    } else {
        pkt->data[pkt->writePos++] = 1;
        for (i = 0; i < count; i++) {
            switch (count) {
            case 1:
                mark = D_00416C60[0];
                break;
            case 2:
                mark = D_00416C60[1 + i];
                break;
            case 3:
                mark = D_00416C60[3 + i];
                break;
            case 4:
                mark = D_00416C60[6 + i];
                break;
            case 5:
                mark = D_00416C60[10 + i];
                break;
            }
            pkt->data[pkt->writePos++] = g_element_glyph[sides[i]];
            msg_buf_put_u16(pkt, mark);
            if (values[i] >= 100) {
                msg_buf_put_digits_marked(pkt, values[i], 3, mark + 3);
            } else if (values[i] >= 10) {
                msg_buf_put_digits_marked(pkt, values[i], 3, mark - 3);
            } else {
                msg_buf_put_digits_marked(pkt, values[i], 3, mark - 9);
            }
        }
        for (; i < 5; i++) {
            pkt->data[pkt->writePos++] = 0xF0;
            msg_buf_put_u16(pkt, 0);
            pkt->data[pkt->writePos++] = 0xF0;
            msg_buf_put_u16(pkt, 0);
            pkt->data[pkt->writePos++] = 0xF0;
            pkt->data[pkt->writePos++] = 0xF0;
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", script_op_tile_side_bonuses);
#endif

extern "C" {
s32 board_cell_side_value(Board *board, s32 index, s32 side);
extern s16 D_00416C28[6];
}

/* Screen op: the side values of the cursor cell (board_cell_side_value; script_op_edit_tile_side_value redraws
 * object 8 with it after each change). Writes 0 when no side is above 0; else 1, then per such side its
 * element glyph, a position from D_00416C28 (the layout row for 1, 2 or 3 sides) and the value in 3
 * digits with msg_buf_put_digits_marked at that position shifted by its digit count; then 0xF0 padding
 * up to three entries. */
#ifdef NON_MATCHING
extern "C" void script_op_cell_side_values(MsgBuf *pkt) {
    u8 sides[8];
    u8 values[8];
    s32 cell;
    s32 i;
    s32 count;
    s16 mark;

    count = 0;
    cell = g_board_marker.cell.x + g_board_marker.cell.z * g_board->grids[g_board->gridIndex]->w;

    for (i = 0; i < 8; i++) {
        if (board_cell_side_value(g_board, cell, i) > 0) {
            sides[count] = i;
            values[count] = board_cell_side_value(g_board, cell, i);
            count++;
        }
    }
    if (count == 0) {
        pkt->data[pkt->writePos++] = 0;
        return;
    }
    pkt->data[pkt->writePos++] = 1;
    for (i = 0; i < count; i++) {
        switch (count) {
        case 1:
            mark = D_00416C28[0];
            break;
        case 2:
            mark = D_00416C28[1 + i];
            break;
        case 3:
            mark = D_00416C28[3 + i];
            break;
        }
        pkt->data[pkt->writePos++] = g_element_glyph[sides[i]];
        msg_buf_put_u16(pkt, mark);
        if (values[i] >= 100) {
            msg_buf_put_digits_marked(pkt, values[i], 3, mark + 3);
        } else if (values[i] >= 10) {
            msg_buf_put_digits_marked(pkt, values[i], 3, mark - 3);
        } else {
            msg_buf_put_digits_marked(pkt, values[i], 3, mark - 9);
        }
    }
    for (; i < 3; i++) {
        pkt->data[pkt->writePos++] = 0xF0;
        msg_buf_put_u16(pkt, 0);
        pkt->data[pkt->writePos++] = 0xF0;
        msg_buf_put_u16(pkt, 0);
        pkt->data[pkt->writePos++] = 0xF0;
        pkt->data[pkt->writePos++] = 0xF0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", script_op_cell_side_values);
#endif

/* Screen op: the number at 0x02 of the side to play, 3 digits from glyph 0x70. */
s32 func_00345340(MsgBuf *pkt) {
    msg_buf_put_number(pkt, 0x70, g_battle_state.players[g_battle_state.vars.side].pointsBound, 3);
    return 1;
}

/* Screen op: the round number (vars.round) in 2 digits through func_0030AC60. */
s32 script_op_round_number(MsgBuf *pkt) {
    func_0030AC60(pkt, g_battle_state.vars.round, 2);
    return 1;
}

/* Three marks from flags (bits 1/0, 3/2 or id 0x115, 5/4): 0x30 with 0x201, 0x39 with
 * 0x202, else 0x5C with 0xFFF0. */
void func_003453C0(MsgBuf *pkt, s32, u8 flags, s32 id) {
    if (flags & 2) {
        pkt->data[pkt->writePos++] = 0x30;
        msg_buf_put_u16(pkt, 0x201);
    } else if (flags & 1) {
        pkt->data[pkt->writePos++] = 0x39;
        msg_buf_put_u16(pkt, 0x202);
    } else {
        pkt->data[pkt->writePos++] = 0x5C;
        msg_buf_put_u16(pkt, 0xFFF0);
    }
    if ((u16)id == 0x115) {
        pkt->data[pkt->writePos++] = 0x5C;
        msg_buf_put_u16(pkt, 0xFFF0);
    } else if (flags & 8) {
        pkt->data[pkt->writePos++] = 0x30;
        msg_buf_put_u16(pkt, 0x201);
    } else if (flags & 4) {
        pkt->data[pkt->writePos++] = 0x39;
        msg_buf_put_u16(pkt, 0x202);
    } else {
        pkt->data[pkt->writePos++] = 0x5C;
        msg_buf_put_u16(pkt, 0xFFF0);
    }
    if (flags & 0x20) {
        pkt->data[pkt->writePos++] = 0x30;
        msg_buf_put_u16(pkt, 0x201);
    } else if (flags & 0x10) {
        pkt->data[pkt->writePos++] = 0x39;
        msg_buf_put_u16(pkt, 0x202);
    } else {
        pkt->data[pkt->writePos++] = 0x5C;
        msg_buf_put_u16(pkt, 0xFFF0);
    }
}

/* func_003453C0 with a position before the first mark. */
void func_003455E0(MsgBuf *pkt, s32, u8 flags, s32 id, s32 pos) {
    if (flags & 2) {
        pkt->data[pkt->writePos++] = 0x30;
        msg_buf_put_u16(pkt, pos);
        msg_buf_put_u16(pkt, 0x201);
    } else if (flags & 1) {
        pkt->data[pkt->writePos++] = 0x39;
        msg_buf_put_u16(pkt, pos);
        msg_buf_put_u16(pkt, 0x202);
    } else {
        pkt->data[pkt->writePos++] = 0x5C;
        msg_buf_put_u16(pkt, pos);
        msg_buf_put_u16(pkt, 0xFFF0);
    }
    if ((u16)id == 0x115) {
        pkt->data[pkt->writePos++] = 0x5C;
        msg_buf_put_u16(pkt, 0xFFF0);
    } else if (flags & 8) {
        pkt->data[pkt->writePos++] = 0x30;
        msg_buf_put_u16(pkt, 0x201);
    } else if (flags & 4) {
        pkt->data[pkt->writePos++] = 0x39;
        msg_buf_put_u16(pkt, 0x202);
    } else {
        pkt->data[pkt->writePos++] = 0x5C;
        msg_buf_put_u16(pkt, 0xFFF0);
    }
    if (flags & 0x20) {
        pkt->data[pkt->writePos++] = 0x30;
        msg_buf_put_u16(pkt, 0x201);
    } else if (flags & 0x10) {
        pkt->data[pkt->writePos++] = 0x39;
        msg_buf_put_u16(pkt, 0x202);
    } else {
        pkt->data[pkt->writePos++] = 0x5C;
        msg_buf_put_u16(pkt, 0xFFF0);
    }
}

/* Battle screen op 20 (g_battle_screen_ops): writes a card's stats panel into the packet buf,
 * from a scratch actor (ActorBase) given the card chosen by operand byte 0; returns 1.
 * Source: 0/1 a battle-state card list entry (g_menu_list.entries[D_004934D2]), 3 that actor's slot, 4,
 *   11 and others g_current_actor, 5 a g_shop_card_list entry, 6/7/9 the part lists
 *   (g_part_list), 8 entry D_004934E6 * 10 + D_004934E7; actor_set_card sets the card.
 * Stats: actor_recalc_stats_mode, the tile bonus (actor_add_tile_bonus_mode with vars.unk14E, or
 *   with vars.unk146 9/0xE when the cursor cell has bit 6 of byte 0x0E), for sources 1, 2, 4 and
 *   11 the cell bonus at the cursor or the actor's cell (actor_add_cell_bonus_at), then
 *   actor_effect_apply.
 * Packet: code 0x12 and 0x56 + the card byte 5, then the actor's values as digits
 *   (msg_buf_put_digits) and a gauge, 0xF00 * field 0x0E / 0x13E or 0x08 / 0x138
 *   (msg_buf_put_u16). */
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", battle_screen_card_stats);

/* Writes the text ids of the actor's card effect into the packet `buf` and the numbers the text
 * shows into `nums`; the last step of battle_screen_card_ranges.
 * Without a usable effect (record type 0 or actor_level_reached false) it writes 0x1FF twice.
 * Otherwise it writes the D_0041AB90 record index (card 0x115 mapped by element and level) and
 *   0x200 + the record's halfword 0x0C, then by that text number (a switch over about a hundred
 *   values, 0xC9 among them) the power (actor 0x168), the record's low nibble of byte 0x0B, both,
 *   or nothing to `nums` (msg_buf_put_signed_number with 0x4284 or 0x4285).
 * Pads the packet with 0x17F up to three entries. */
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", battle_screen_put_card_effect_text);

/* Writes the text ids of the actor's card effect into the packet `buf` and the numbers the text
 * shows into `nums`, like battle_screen_put_card_effect_text with two differences: it does not
 * check that the effect is usable (no 0x1FF pair) and it writes the record's halfword 0x0C as it
 * is, without the 0x200 that the range page adds. The same switch on that number writes the power
 * (actor 0x168), the low nibble of the record's byte 0x0B, both or nothing (msg_buf_put_signed_number with
 * 0x4284), then pads with 0x17F to three entries. Its only caller is battle_screen_actor_effect_text (battle screen
 * op 23, for the current actor 0xFE). Which message banks the record index and the halfword
 * 0x0C select in the screen's text drawing (and so what the 0x200 offset means) is not read. */
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", battle_screen_put_actor_effect_text);

/* Battle screen op 21: picks its card with the same operand sources as battle_screen_card_stats,
 * builds a scratch actor from it with the same bonuses, and writes the card's range panel; returns
 * 1.
 * Move range: a byte of D_00424280 and D_004215D0 + 1 for the move pattern (actor 0x152), then
 *   its 9 x 9 grid from the pattern rows D_00423B10 (0x28 a reached cell, 0x27 none).
 * Attack range: 1 for card 0x115, else 0, the attack pattern's (0x153) bytes of D_00424280 and
 *   D_004215F0 + 1 and its grid (0x29 reached).
 * Effect: when the card has a usable effect (record type set, actor_level_reached), 0 and the
 *   grid of the record's pattern (byte 6), its centre 0x2A unless byte 2 bit 0x10 (not the user)
 *   is set; uses left (info 0x15) over the record's uses (0x0A) and the cost (0x08), each shown
 *   as 0x9B with 0xF0 padding when 0; then the effect text (battle_screen_put_card_effect_text). */
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", battle_screen_card_ranges);

/* A box around text 2 of the message table, centred on the 640-pixel screen. */
s32 func_00349090(MsgBuf *pkt) {
    MsgWindow *mem;
    s32 x;
    s32 width;
    MsgWindow *font;
    s32 middle;
    s32 n;
    s32 right;

    mem = (MsgWindow *)operator_new(0x1A64);
    font = mem;

    if (mem != NULL) {
        font = msg_window_init(mem, 0x100, 0x20);
    }
    width = (msg_line_width(font, msg_get(g_battle_mgr->msgs, 2, 0, 0), 0) + 7) / 8 * 8;
    x = 0x140 - (width + 0x20) / 2;
    msg_buf_put_u16(pkt, x);
    msg_buf_put_u16(pkt, 0);
    msg_buf_put_u16(pkt, x + 0x10);
    msg_buf_put_u16(pkt, 0);
    n = width / 8;
    middle = n << 8;
    msg_buf_put_u16(pkt, middle);
    right = x + 0x10 + width;
    msg_buf_put_u16(pkt, right);
    msg_buf_put_u16(pkt, 0);
    msg_buf_put_u16(pkt, x);
    msg_buf_put_u16(pkt, 0x10);
    msg_buf_put_u16(pkt, 0x400);
    msg_buf_put_u16(pkt, right);
    msg_buf_put_u16(pkt, 0x10);
    msg_buf_put_u16(pkt, 0x400);
    msg_buf_put_u16(pkt, x);
    msg_buf_put_u16(pkt, 0x30);
    msg_buf_put_u16(pkt, x + 0x10);
    msg_buf_put_u16(pkt, 0x30);
    msg_buf_put_u16(pkt, middle);
    msg_buf_put_u16(pkt, right);
    msg_buf_put_u16(pkt, 0x30);
    msg_buf_put_u16(pkt, x + 8);
    msg_buf_put_u16(pkt, 8);
    msg_buf_put_u16(pkt, (n + 2) << 8);
    msg_buf_put_u16(pkt, 0x600);
    msg_buf_put_u16(pkt, x + 0x10);
    msg_buf_put_u16(pkt, 8);
    pkt->data[pkt->writePos++] = 2;
    msg_buf_put_u16(pkt, 0);
    msg_window_delete(font, 1);
    return 1;
}

/* Battle screen op 23: a box sized to the current actor's (code 0xFE) monster name (message
 * group 2 at Actor_cardRecordId, the record that gives card 0x115 one name per side and rank; the
 * first of its widths adds 8 except for records 0x1E and 0x21), then that card's effect text ids
 * and numbers through battle_screen_put_actor_effect_text. Returns 1. */
s32 battle_screen_actor_effect_text(MsgBuf *pkt, s32 arg1) {
    s32 width;
    s32 text;
    Actor *rec = &g_board_actors[actor_resolve_code(0xFE, 0)];
    MsgWindow *mem;
    MsgWindow *font;

    text = Actor_cardRecordId(rec);
    mem = (MsgWindow *)operator_new(0x1A64);
    font = mem;
    if (mem != NULL) {
        font = msg_window_init(mem, 0x100, 0x20);
    }
    pkt->data[pkt->writePos++] = 0;
    width = msg_line_width(font, msg_get(g_battle_mgr->msgs, 2, text, 0), 0);
    if (text == 0x1E || text == 0x21) {
        msg_buf_put_u16(pkt, (width << 8) / 8);
    } else {
        msg_buf_put_u16(pkt, ((width + 8) << 8) / 8);
    }
    msg_buf_put_u16(pkt, (width << 8) / 8);
    msg_buf_put_u16(pkt, width + 8);
    msg_buf_put_u16(pkt, width);
    battle_screen_put_actor_effect_text(pkt, arg1, rec);
    msg_window_delete(font, 1);
    return 1;
}

/* Screen op: the players' points panel (object 1): names (unk8A0, players[0].unk2C, with msg_get
 * and the game mode for another case), element glyphs and the points records at g_battle_state.players. The
 * points opcodes (script_op_points_add_gain and its two neighbours) redraw object 1 with it
 * while they count. */
#ifdef NON_MATCHING
s32 script_op_points_panel(MsgBuf *pkt, MsgBuf *text) {
    MsgWindow *mem;
    MsgWindow *font;
    Actor *actor;
    s32 width;
    s32 slot;
    u8 own;
    u8 other;
    u8 side;

    side = g_battle_state.vars.side;
    own = g_battle_state.players[0].character;
    other = g_battle_state.players[1].character;
    mem = (MsgWindow *)operator_new(0x1A64);
    font = mem;

    if (mem != NULL) {
        font = msg_window_init(mem, 0x100, 0x20);
    }
    if (side != 0) {
        slot = actor_resolve_code(0x10, 0);
    } else {
        slot = actor_resolve_code(0, 0);
    }
    actor = &g_board_actors[slot];
    if (side == 0) {
        if ((u16)flag_get_number(0x445, 2) == 2) {
            width = msg_line_width(font, g_battle_state.unk8A0, 0);
        } else {
            width = msg_line_width(font, msg_get(g_battle_mgr->msgs, 1, own, 0), 0);
        }
    } else if ((u16)flag_get_number(0x445, 2) == 2) {
        width = msg_line_width(font, g_battle_state.players[0].unk2C, 0);
    } else {
        width = msg_line_width(font, msg_get(g_battle_mgr->msgs, 1, other, 0), 0);
    }
    msg_buf_put_u16(pkt, ((width + 0x30) << 8) / 32);
    msg_buf_put_u16(pkt, ((width + 0x28) << 8) / 32);
    msg_buf_put_u16(pkt, ((width + 0x28) << 8) / 8);
    if (side == 0) {
        msg_buf_put_u16(pkt, width + 0x30);
        msg_buf_put_u16(pkt, width + 0x28);
        msg_buf_put_u16(pkt, width + 0x28);
        msg_buf_put_u16(pkt, 0x18);
    } else {
        msg_buf_put_u16(pkt, 0x180 - (width + 0x30));
        msg_buf_put_u16(pkt, 0x180 - (width + 0x28));
        msg_buf_put_u16(pkt, 0x180 - (width + 0x28));
        msg_buf_put_u16(pkt, 0x180 - (width + 0x18));
    }
    if (side == 0) {
        if ((u16)flag_get_number(0x445, 2) == 2) {
            msg_buf_put_u16(pkt, 0x3F);
            msg_buf_put_text(text, g_battle_state.unk8A0);
            text->data[text->writePos++] = 0x1F;
        } else {
            msg_buf_put_u16(pkt, own);
        }
    } else if ((u16)flag_get_number(0x445, 2) == 2) {
        msg_buf_put_u16(pkt, 0x3F);
        msg_buf_put_text(text, g_battle_state.players[0].unk2C);
        text->data[text->writePos++] = 0x1F;
    } else {
        msg_buf_put_u16(pkt, other);
    }
    pkt->data[pkt->writePos++] = g_element_glyph[actor->element];
    pkt->data[pkt->writePos++] = g_element_glyph[actor->element + 8];
    msg_buf_put_number_capped(pkt, g_battle_state.players[side].points, 3, -1);
    msg_buf_put_number_capped(pkt, g_battle_state.players[side].gain, 3, -1);
    msg_buf_put_u16(pkt, g_battle_state.players[side].points * 0x1400 / g_battle_state.players[side].pointsBound);
    msg_window_delete(font, 1);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", script_op_points_panel);
#endif

#ifdef NON_MATCHING
/* Script opcode: a framed box of the operands' size (rounded up to 8) centred on the screen,
 * with a 16-pixel border, then the operands' kind byte and text number. */
s32 script_op_framed_box(MsgBuf *pkt, s32 arg1, u8 *ops) {
    u8 kind;
    u16 text;
    s32 width;
    s32 x;
    s32 height;
    s32 columns;
    s32 rows;

    kind = ops[0];
    text = ops[2] << 8 | ops[1];
    width = ((ops[4] << 8 | ops[3]) + 7) / 8 * 8;
    height = ((ops[6] << 8 | ops[5]) + 7) / 8 * 8;
    x = 0x140 - (width + 0x20) / 2;

    msg_buf_put_u16(pkt, x);
    msg_buf_put_u16(pkt, 0);
    msg_buf_put_u16(pkt, x + 0x10);
    msg_buf_put_u16(pkt, 0);
    columns = width / 8;
    msg_buf_put_u16(pkt, columns << 8);
    width = x + 0x10 + width;
    msg_buf_put_u16(pkt, width);
    msg_buf_put_u16(pkt, 0);
    msg_buf_put_u16(pkt, x);
    msg_buf_put_u16(pkt, 0x10);
    rows = height / 8;
    msg_buf_put_u16(pkt, rows << 8);
    msg_buf_put_u16(pkt, width);
    msg_buf_put_u16(pkt, 0x10);
    msg_buf_put_u16(pkt, rows << 8);
    msg_buf_put_u16(pkt, x);
    msg_buf_put_u16(pkt, height + 0x10);
    msg_buf_put_u16(pkt, x + 0x10);
    msg_buf_put_u16(pkt, height + 0x10);
    msg_buf_put_u16(pkt, columns << 8);
    msg_buf_put_u16(pkt, width);
    msg_buf_put_u16(pkt, height + 0x10);
    msg_buf_put_u16(pkt, x + 8);
    msg_buf_put_u16(pkt, 8);
    msg_buf_put_u16(pkt, (columns + 2) << 8);
    msg_buf_put_u16(pkt, (rows + 2) << 8);
    msg_buf_put_u16(pkt, x + 0x10);
    msg_buf_put_u16(pkt, 8);
    pkt->data[pkt->writePos++] = kind;
    msg_buf_put_u16(pkt, text);
    g_script_data.pos += 7;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_341B00", script_op_framed_box);
#endif

/* Script opcode: a box of the operands' size (rounded up to 8) centred on the screen. */
s32 script_op_box(MsgBuf *pkt, s32, u8 *ops) {
    s32 x;
    u8 kind;
    s32 width;
    s32 columns;
    s32 height;
    u16 text;
    u16 dx;
    s32 y;

    kind = ops[0];
    text = ops[2] << 8 | ops[1];
    width = ((ops[4] << 8 | ops[3]) + 7) / 8 * 8;
    height = ((ops[6] << 8 | ops[5]) + 7) / 8 * 8;
    x = 0x140 - width / 2;
    dx = ops[8] << 8 | ops[7];
    y = (u16)(ops[10] << 8 | ops[9]);

    if (ops[11] == 0) {
        pkt->data[pkt->writePos++] = 0x9D;
    } else {
        pkt->data[pkt->writePos++] = 0x9E;
    }
    msg_buf_put_u16(pkt, x);
    msg_buf_put_u16(pkt, 0);
    columns = width / 8 << 8;
    msg_buf_put_u16(pkt, columns);
    msg_buf_put_u16(pkt, height / 8 << 8);
    msg_buf_put_u16(pkt, x);
    msg_buf_put_u16(pkt, 0);
    msg_buf_put_u16(pkt, columns);
    msg_buf_put_u16(pkt, x);
    msg_buf_put_u16(pkt, height - 8);
    msg_buf_put_u16(pkt, columns);
    msg_buf_put_u16(pkt, x + dx);
    msg_buf_put_u16(pkt, y);
    pkt->data[pkt->writePos++] = kind;
    msg_buf_put_u16(pkt, text);
    g_script_data.pos += 12;
    return 1;
}

/* A 16-pixel-cornered box at (x, y), w by h: its corners, edges and middle. */
void packet_put_box(MsgBuf *pkt, s32 x, s32 y, s32 w, s32 h) {
    s32 right;
    s32 height;
    s32 bottom;
    s32 width;

    msg_buf_put_u16(pkt, x);
    msg_buf_put_u16(pkt, y);
    msg_buf_put_u16(pkt, x + 0x10);
    msg_buf_put_u16(pkt, y);
    width = (w - 0x20) / 8 << 8;
    msg_buf_put_u16(pkt, width);
    right = x + w - 0x10;
    msg_buf_put_u16(pkt, right);
    msg_buf_put_u16(pkt, y);
    msg_buf_put_u16(pkt, x);
    msg_buf_put_u16(pkt, y + 0x10);
    height = (h - 0x20) / 8 << 8;
    msg_buf_put_u16(pkt, height);
    msg_buf_put_u16(pkt, right);
    msg_buf_put_u16(pkt, y + 0x10);
    msg_buf_put_u16(pkt, height);
    msg_buf_put_u16(pkt, x);
    bottom = y + h - 0x10;
    msg_buf_put_u16(pkt, bottom);
    msg_buf_put_u16(pkt, x + 0x10);
    msg_buf_put_u16(pkt, bottom);
    msg_buf_put_u16(pkt, width);
    msg_buf_put_u16(pkt, right);
    msg_buf_put_u16(pkt, bottom);
    msg_buf_put_u16(pkt, x + 8);
    msg_buf_put_u16(pkt, y + 8);
    msg_buf_put_u16(pkt, (w - 0x10) / 8 << 8);
    msg_buf_put_u16(pkt, (h - 0x10) / 8 << 8);
}
