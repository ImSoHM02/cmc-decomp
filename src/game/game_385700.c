#include "common.h"
#include "game/fileload.h"
#include <string.h>
#include "game/shop.h"
#include "game/scriptstate.h"
#include "game/actor.h"
#include "game/battle.h"
#include "game/card.h"

/* Event-script opcode handlers of the card shop and deck screens, and the 32-bit set of actors
 * at g_actor_set (docs/game-engine.md, "Event scripts"). Entries 32-79 of jtbl_004594B0: the
 * shop's buffers and sale of parts, the parts menu and its item slots, count tests with a
 * compare mode, the saved board layout and knock-out jumps; then script_op_actorset and the
 * first 15 handlers of its table jtbl_00459650, which build and test the actor set.
 * Compiled as C++, so the func_XXXXXXXX names are declared extern "C" below. */

#include "game/worldpos.h"
#include "game/board.h"
#include "game/flags.h"
#include "alchemy/igMemoryPool.h"
#include "game/pad.h"
extern "C" {
void *xform_move_to(Actor *actor, igVec4f *pos, s32 time, s32 flags);
void xform_turn_to_angles(Actor *actor, igVec4f *rot, s32 time, s32 flags);
void __dt__7IntNodeFv(void *node, s32 flags);
s32 intlist_append(void *list, s32 value);
extern u16 g_current_song;
extern u8 D_0049D6BA;
extern u8 D_0049D6BB;
}
extern "C" {
u8 *msg_get(MsgTable *table, s32 group, s32 n, s32 *size);
}
extern "C" {

extern s32 (*jtbl_00459650[])(void);
extern s32 g_script_file_request;
extern void *g_shop_card_list;
extern char g_card_records_backup[];
extern char g_item_records_backup[];
extern char g_part_records_backup[];

inline void release(void *p) {
    if (p != NULL) {
        ig_free_block(p);
    }
}
extern Pads g_pads;
extern Pad *g_pad;
extern u8 D_005051AA;
s32 intlist_get(void *list, s32 i);
void *__ct__9ActorBaseFv(void *object);
IntList *__ct__7IntListFv(void *list);
IntList *__dt__7IntListFv(void *list, s32 flags);
void actor_set_card(Actor *actor, s32 id, s32 mode);
u16 actor_card_price(Actor *actor);
void pad_select(Pads *obj, u8 value);
s32 snd_channel_play_scaled(s32 a, s32 b, s32 c, f32 d);
s32 file_load_start(s32 a, s32 b, s32 c);
s32 battle_items_any_within_value_limit(void);
void actor_mask_cells(s64 *set, u8 *range, s32 on);
void actor_mask_rect(s64 *set, s32 x0, s32 y0, s32 x1, s32 y1, s32 on);
s32 script_op_script_file_request(void); s32 script_op_script_file_run(void); s32 script_op_attack_set_damage(void); s32 script_op_attack_apply_damage(void);
s32 script_op_shop_open(void); s32 script_op_shop_close(void); s32 script_op_shop_list_build(void); s32 script_op_shop_toggle_mark(void);
s32 script_op_shop_buy_marked(void); s32 script_op_shop_jump_unless_marked(void); s32 script_op_parts_list_free(void); s32 script_op_shop_toggle_sell(void);
s32 script_op_shop_sell_marked(void); s32 script_op_menu_jump_unless_moved(void); s32 script_op_jump_if_parts_under_10(void); s32 script_op_jump_if_no_slotted_part(void);
s32 script_op_parts_menu_open(void); s32 script_op_parts_menu_close(void); s32 script_op_parts_count_by_element(void); s32 script_op_parts_list_by_element(void);
s32 script_op_menu_cycle_element(void); s32 script_op_menu_cycle_slot_row(void); s32 script_op_slot_put_part(void); s32 script_op_slot_jump_on_confirm(void);
s32 script_op_jump_if_side_under_half(void); s32 script_op_jump_if_side_room(void); s32 script_op_jump_on_play_hours(void); s32 script_op_jump_on_slot_card_count(void);
s32 script_op_jump_on_part_count(void); s32 script_op_jump_on_element_part_count(void); s32 script_op_4594B0_62(void); s32 script_op_element_choice_apply(void);
s32 script_op_card_list_by_element(void); s32 script_op_list_card_to_regs(void); s32 script_op_card_model_spin(void); s32 script_op_actors_save_layout(void);
s32 script_op_actors_restore_layout(void); s32 script_op_jump_if_leader_knocked_out(void); s32 script_op_jump_if_one_card_left(void); s32 script_op_menu_jump_if_empty(void);
s32 script_op_jump_if_cursor_item_out_of_use(void); s32 script_op_jump_on_player_kind_mode(void); s32 script_op_jump_on_player_kind(void); s32 script_op_jump_unless_free_parts(void);
s32 script_op_jump_if_no_item_within_value_limit(void); s32 script_op_card_records_restore(void); s32 script_op_nop_4594B0_78(void); s32 script_op_nop_4594B0_79(void);
s32 script_op_actorset(void); s32 script_op_actor_set_clear(void); s32 script_op_actor_set_next(void); s32 script_op_actor_set_advance(void);
s32 script_op_actor_set_count_jump(void); s32 script_op_actor_set_add_cells(void); s32 script_op_actor_set_remove_cells(void); s32 script_op_actor_set_add_rect(void);
s32 script_op_actor_set_remove_rect(void); s32 script_op_actor_set_add_side(void); s32 script_op_actor_set_remove_side(void); s32 script_op_actor_set_pop(void);
s32 script_op_actor_set_add_around(void); s32 script_op_actor_set_jump_if_any_of(void); s32 script_op_actor_set_jump_if_has(void); s32 script_op_actor_set_jump_if_any(void);

}

/* Asks for file 900 of archive kind 0x16 (file_load_start) and keeps the load handle in g_script_file_request
 * for script_op_script_file_run. Returns 1. */
s32 script_op_script_file_request(void) {
    g_script_file_request = file_load_start(0, 0x16, 0x384);
    return 1;
}

extern "C" {
u8 *file_load_take(s32 handle);
void *func_0014F490(u32 count, s32 size);
s32 script_file_load_step(Actor *actor, s32 kind, s32 *arg, u8 *data, s32 state, u8 *file);
extern Actor D_00502FF0;
extern u8 *D_00504160;
extern void *g_script_file_copy;
}

/* The 0x1000-byte buffer a loaded script is copied to, allocated on first use. */
static inline void *scriptBuffer(void) {
    if (g_script_file_copy == NULL) {
        g_script_file_copy = func_0014F490(0x1000, 1);
    }
    return g_script_file_copy;
}
#ifdef NON_MATCHING
/* Loads a script file (handle g_script_file_request) in steps and runs it on D_00502FF0 (op[0] 0), or calls the
 * script copied to buf1, pushing the return address (op[0] not 0). */
s32 script_op_script_file_run(void) {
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

            D_00504160 = file_load_take(g_script_file_request);
            start = ((s32 *)D_00504160)[0];
            end = ((s32 *)D_00504160)[1] + 4;
            memcpy(scriptBuffer(), start + D_00504160, end - start);
            g_script_data.step++;
            g_script_data.regs[1].w = 0;
            break;
        }
        case 2: {
            s32 arg;
            u8 *data = D_00504160 + (((s32 *)D_00504160)[1] + 4);

            data += *(s32 *)data;
            arg = actor->info->id | 0x160000;
            g_script_data.regs[1].w = script_file_load_step(actor, 3, &arg, data,
                                                g_script_data.regs[1].w, D_00504160);
            if (g_script_data.regs[1].w == -1) {
                release(D_00504160);
                g_script_data.pos += 1;
                return 1;
            }
            break;
        }
        }
        return 0x80;
    } else {
        u8 *buf;

        memcpy(g_script_data.buf1, g_script_file_copy, 0x1000);
        release(g_script_file_copy);
        g_script_file_copy = NULL;
        buf = (u8 *)g_script_data.buf1;
        g_script_data.stack[g_script_data.depth++] = g_script_data.code + g_script_data.pos + 1;
        g_script_data.code = buf + (buf[0] | buf[1] << 8 | buf[2] << 16 | buf[3] << 24);
        g_script_data.pos = 0;
        return 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_script_file_run);
#endif

#ifdef NON_MATCHING
/* Takes op[1] percent off the target's value at 8 (op[0] 0), or sets the amount to op[1..2] (op[0]
 * 1), at most the value. */
s32 script_op_attack_set_damage(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    Actor *target = g_attack.target;

    switch (op[0]) {
    case 0: {
        s32 value = target->info->hp;

        g_script_data.pos += 2;
        g_attack.attackerState.damage = value - op[1] * value / 100;
        break;
    }
    case 1:
        g_attack.attackerState.damage = (op[2] << 8) | op[1];
        if (target->info->hp < g_attack.attackerState.damage) {
            g_attack.attackerState.damage = target->info->hp;
        }
        g_script_data.pos += 3;
        break;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_attack_set_damage);
#endif

/* Takes the attack's damage (g_attack.attackerState.damage) off the target's hp. Returns 1. */
#ifdef NON_MATCHING
s32 script_op_attack_apply_damage(void) {
    ActorInfo *info = g_attack.target->info;

    info->hp -= g_attack.attackerState.damage;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_attack_apply_damage);
#endif

/* Opens the shop: allocates and clears the card list g_shop_card_list, the part counts g_part_counts, the
 * list g_part_list and the sale marks g_part_marks; game flag 0x492 first sets player 0's money to 500. */
s32 script_op_shop_open(void) {
    if (flag_test(0x492) != 0) {
        g_battle_state.players[0].money = 0x1F4;
    }
    g_shop_card_list = operator_new(0x5A0);
    memset(g_shop_card_list, 0, 0x5A0);
    g_part_counts = (PartCounts *)operator_new(0x22);
    memset(g_part_counts, 0, 0x22);
    g_part_list = (u16 *)operator_new(0xAF0);
    memset(g_part_list, 0, 0xAF0);
    g_part_marks = (PartMark *)operator_new(0x20D0);
    memset(g_part_marks, 0, 0x20D0);
    return 1;
}

/* Closes the shop: frees the four buffers script_op_shop_open made and clears their pointers. */
s32 script_op_shop_close(void) {
    if (g_shop_card_list != NULL) {
        release(g_shop_card_list);
    }
    g_shop_card_list = NULL;
    if (g_part_counts != NULL) {
        release(g_part_counts);
    }
    g_part_counts = NULL;
    if (g_part_list != NULL) {
        release(g_part_list);
    }
    g_part_list = NULL;
    if (g_part_marks != NULL) {
        release(g_part_marks);
    }
    g_part_marks = NULL;
    return 1;
}

/* Builds the shop's card list g_shop_card_list (6-byte entries: card id, present bit) from card
 * lists in the battle manager's message table (msg_get group 9; u16 ids ended by 0xFFFF) and the
 * stock counts kept as 3-bit game values at flag 0x600 + card * 3 (returns 1).
 * Game flag 0x471 (a debug shop): g_money = 99999 and every card of message 8 once.
 * Flag 0x492: every card of message 15 once.
 * Otherwise it restocks first, adding one (flag_inc_number, below 5) to each card of a list:
 * message players[0].unk11 once (flag 0x370); message 0x10 + i once flag 0x361 + i is set (i < 4,
 * done flag 0x371 + i); message 0x17 + i while flag 0x36A + i is set (i < 5, done flag 0x37A + i),
 * taking that one back (flag_dec_number) and clearing the done flag when 0x36A + i is clear
 * again; card n of message 10 once flag 0x3A0 + n is set (done flag 0x3B0 + n). Then each card
 * of message 8 goes in as many times as its stock (at most 240 entries), and sort_alloc,
 * sort_add (keys: the low nibble of the card's g_card_data byte 1, then its id), sort_run and sort_read_u8 put
 * the sorted order in g_menu_list.
 * In every case it clears the menu fields D_004934D2, D_004934D4, g_shop_marked_total and D_004934E0,
 * sets the count D_004934D6 and adds every present part record (state + 0xF08) to
 * g_part_counts by that nibble: slotted parts to the byte per nibble and unk18, free ones to the
 * halfword per nibble at 0x08 and unk1A. */
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_shop_list_build);

/* Marks or unmarks the shop item under the cursor (g_shop_card_list entry g_menu_list.entries[D_004934D2],
 * bit 1 of its byte 2), keeping the marked count (g_part_counts 0x1C) and the marked total
 * g_shop_marked_total (the card's g_card_data halfword 0x0E) up to date; the operand holds three s16 jumps.
 * - marked: unmarks it, sound 2, steps over the 6 bytes;
 * - total plus this price above g_money: sound 3, jumps by op[2..3];
 * - five of this card already owned (part bit 0 of the battle state's 0xF08 records) or marked:
 *   sound 3, jumps by op[0..1];
 * - otherwise marks it with sound 1 and jumps by op[4..5] when no unmarked item is left that the
 *   money would still cover with fewer than five owned (else steps over the operand). */
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_shop_toggle_mark);

/* Buys the marked shop items: for each marked g_shop_card_list entry (unless game flag 0x471)
 * takes one from its counter flags card * 3 + 0x600 (flag_dec_number), gives the card's first free
 * part record (state 0xF08, five per card: present, level 1) and, with flag 0x463, also the first
 * free item record (0x2D8, 50) that it marks as slotted; then g_money -= g_shop_marked_total.
 * Returns 1. */
#ifdef NON_MATCHING
/* A 6-byte entry of g_shop_card_list. */
typedef struct ShopEntry {
    /* 0x0 */ u16 id;
    /* 0x2 */ u8 present : 1;
    /* 0x2 */ u8 marked : 1;
    /* 0x2 */ u8 unk2_2 : 6;
    /* 0x3 */ char pad3[3];
} ShopEntry;

extern "C" {
extern u16 D_004934D6;
extern s32 g_shop_marked_total;
extern s32 g_money;
}

extern "C" s32 script_op_shop_buy_marked(void) {
    s32 i;
    s32 k;
    s32 j;
    s32 card;
    s32 part;

    for (i = 0; i < D_004934D6; i++) {
        ShopEntry *entry = &((ShopEntry *)g_shop_card_list)[i];

        if (entry->marked != 1) {
            continue;
        }
        card = entry->id;
        part = card * 5;
        if (flag_test(0x471) == 0) {
            s32 flag = card * 3 + 0x600;

            if (flag_get_number(flag, 3) > 0) {
                flag_dec_number(flag, 3);
            }
        }
        for (k = 0; k < 5; k++, part++) {
            if (g_battle_state.parts[part].present) {
                continue;
            }
            g_battle_state.parts[part].present = 1;
            g_battle_state.parts[part].unk0_8 = 1;
            g_battle_state.parts[part].unk0_1 = 0;
            g_battle_state.parts[part].flag12 = 0;
            if (flag_test(0x463) != 0) {
                for (j = 0; j < 50; j++) {
                    if (g_battle_state.items[j].present) {
                        continue;
                    }
                    g_battle_state.parts[part].flag12 = 1;
                    g_battle_state.items[j].present = 1;
                    g_battle_state.items[j].sub = k;
                    g_battle_state.items[j].id = part / 5;
                    g_battle_state.items[j].level = g_battle_state.parts[part].unk0_8;
                    g_battle_state.items[j].unk2_4 = g_battle_state.parts[part].unk0_1;
                    break;
                }
            }
            break;
        }
    }
    g_money -= g_shop_marked_total;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_shop_buy_marked);
#endif

/* Jumps by op[0..1] when no part is marked for sale (g_part_counts->markedCount), else steps over the offset. */
s32 script_op_shop_jump_unless_marked(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    s32 count = g_part_counts->markedCount;

    if (count > 0) {
        g_script_data.pos += 2;
        return 1;
    }
    g_script_data.pos += (s16)((op[1] << 8) | op[0]);
    return 1;
}

/* Lists the free parts (present, bit 12 clear, so in no slot) into g_part_list and resets the menu
 * to that many entries. Returns 1. */
#ifdef NON_MATCHING
s32 script_op_parts_list_free(void) {
    s32 count = 0;
    s32 i;

    for (i = 0; i < 0x578; i++) {
        if (g_battle_state.parts[i].present && !g_battle_state.parts[i].flag12) {
            g_part_list[count] = i;
            count++;
        }
    }
    g_actor_set.menu.index = 0;
    g_actor_set.menu.unk10 = 0;
    g_actor_set.menu.unk04 = 0;
    g_actor_set.menu.amount = 0;
    g_actor_set.menu.count = count;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_parts_list_free);
#endif

/* Toggles the sale mark (bit 1 of g_part_marks[part]) of the listed part g_part_list[menu.index],
 * adding its price (actor_card_price on a temporary actor) to menu.amount or taking it off. Marking is
 * refused with sound 3 and a jump when fewer than 11 parts would stay. */
#ifdef NON_MATCHING
s32 script_op_shop_toggle_sell(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    UnkTempActor temp;
    s32 id;
    void *list;
    u32 price;
    s32 on = 0;
    PartMark *entry;

    __ct__9ActorBaseFv((u8 *)&temp);
    list = temp.list;
    __ct__7IntListFv(list);
    id = g_part_list[g_actor_set.menu.index];
    temp.info = &temp.infoData;
    temp.info->level = g_battle_state.parts[id].unk0_8;
    actor_set_card((Actor *)&temp, id / 5, 1);
    price = actor_card_price((Actor *)&temp);
    entry = &g_part_marks[id];
    if (!entry->flags.bit1) {
        if (g_part_counts->freeTotal + g_part_counts->slottedTotal - g_part_counts->markedCount < 11) {
            snd_channel_play_scaled(3, 0x40, 0, 120.0f);
            g_script_data.pos += (s16)(op[1] << 8 | op[0]);
            __dt__7IntListFv(list, -1);
            return 1;
        }
        entry->flags.bit1 = 1;
        g_part_marks[id].flags.bit2 = 1;
        g_part_counts->markedCount++;
        g_actor_set.menu.amount += price;
        snd_channel_play_scaled(1, 0x40, 0, 120.0f);
        g_script_data.pos += 2;
        __dt__7IntListFv(list, -1);
    } else {
        entry->flags.bit1 = on;
        g_part_marks[id].flags.bit2 = 1;
        g_part_counts->markedCount--;
        g_actor_set.menu.amount -= price;
        snd_channel_play_scaled(2, 0x40, 0, 120.0f);
        g_script_data.pos += 2;
        __dt__7IntListFv(list, -1);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_shop_toggle_sell);
#endif

/* Sells the marked parts: each marked part leaves its item slot and the part records, and
 * menu.amount goes to player 0's money, at most 99999. */
#ifdef NON_MATCHING
s32 script_op_shop_sell_marked(void) {
    s32 i;

    for (i = 0; i < 0x32; i++) {
        if (g_battle_state.items[i].present) {
            if (g_part_marks[g_battle_state.items[i].sub + g_battle_state.items[i].id * 5].flags.bit1 == 1) {
                g_battle_state.items[i].present = 0;
            }
        }
    }
    for (i = 0; i < 0x578; i++) {
        if (g_part_marks[i].flags.bit1 == 1) {
            g_battle_state.parts[i].present = 0;
            g_battle_state.parts[i].flag12 = 0;
        }
    }
    g_battle_state.players[0].money += g_actor_set.menu.amount;
    if (99999 < g_battle_state.players[0].money) {
        g_battle_state.players[0].money = 99999;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_shop_sell_marked);
#endif

/* Jumps by op[0..1] when the menu cursor has not moved since the last call (menu.unk10 keeps the
 * index), else records the new index and steps on. */
s32 script_op_menu_jump_unless_moved(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    if (g_actor_set.menu.index == g_actor_set.menu.unk10) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    g_actor_set.menu.unk10 = g_actor_set.menu.index;
    g_script_data.pos += 2;
    return 1;
}

/* Jumps by op[0..1] when game flag 0x463 is set and the part counts of g_part_counts (slotted, free
 * and marked) add up to less than 10. */
s32 script_op_jump_if_parts_under_10(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    if (flag_test(0x463) != 0 && g_part_counts->markedCount + g_part_counts->freeTotal + g_part_counts->slottedTotal < 10) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    } else {
        g_script_data.pos += 2;
        return 1;
    }
}

/* Jumps when no present part sits in a slot (bit 12). The offset's high byte is shifted by 2
 * instead of 8, so only offsets 0-0xFF go where the script means. */
s32 script_op_jump_if_no_slotted_part(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 i;
    s32 count = 0;

    for (i = 0; i < 0x578; i++) {
        if (g_battle_state.parts[i].present && g_battle_state.parts[i].flag12) {
            count++;
        }
    }
    if (count <= 0) {
        g_script_data.pos += (s16)((op[1] << 2) | op[0]);
        return 1;
    } else {
        g_script_data.pos += 2;
        return 1;
    }
}

/* Opens the parts menu: script_op_shop_open without the card list and the money. */
s32 script_op_parts_menu_open(void) {
    g_part_counts = (PartCounts *)operator_new(0x22);
    memset(g_part_counts, 0, 0x22);
    g_part_list = (u16 *)operator_new(0xAF0);
    memset(g_part_list, 0, 0xAF0);
    g_part_marks = (PartMark *)operator_new(0x20D0);
    memset(g_part_marks, 0, 0x20D0);
    return 1;
}

/* Closes the parts menu: frees the three buffers script_op_parts_menu_open made. */
s32 script_op_parts_menu_close(void) {
    if (g_part_counts != NULL) {
        release(g_part_counts);
    }
    g_part_counts = NULL;
    if (g_part_list != NULL) {
        release(g_part_list);
    }
    g_part_list = NULL;
    if (g_part_marks != NULL) {
        release(g_part_marks);
    }
    g_part_marks = NULL;
    return 1;
}

/* Resets the menu and counts the present parts by their card's element into g_part_counts: slotted
 * parts in slotted[] and slottedTotal, free ones in free[] and freeTotal. */
#ifdef NON_MATCHING
s32 script_op_parts_count_by_element(void) {
    s32 i;

    g_actor_set.menu.index = 0;
    g_actor_set.menu.unk10 = 0;
    g_actor_set.menu.unk04 = 0;
    g_actor_set.menu.amount = 0;
    g_actor_set.menu.count = 0;
    g_actor_set.menu.values[0] = 0;
    memset(g_part_counts, 0, 0x22);
    for (i = 0; i < 0x578; i++) {
        if (g_battle_state.parts[i].present) {
            CardData *record = &g_card_data[i / 5];

            if (g_battle_state.parts[i].flag12) {
                g_part_counts->slotted[record->element]++;
                g_part_counts->slottedTotal++;
            } else {
                g_part_counts->free[record->element]++;
                g_part_counts->freeTotal++;
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_parts_count_by_element);
#endif

/* Lists into g_part_list, five per row, the free part records (present, bit 12 clear) of every
 * card whose element is g_actor_set.menu.values[0] (rows padded with 0xFFFF, one empty row when
 * there are none, then empty rows up to a page of 30), sets menu.count to the length, and with
 * op[0] keeps menu.index (moved back a page at a time to fit) and its page start in unk04, else
 * resets the index. */
#ifdef NON_MATCHING
s32 script_op_parts_list_by_element(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 n = 0;
    s32 i;
    s32 j;
    s32 k;
    s32 rows;

    for (i = 0; i < 0x118; i++) {
        if (g_card_data[i].element == g_actor_set.menu.values[0]) {
            for (j = 0; j < 5; j++) {
                if (g_battle_state.parts[i * 5 + j].present && !g_battle_state.parts[i * 5 + j].flag12) {
                    k = 0;
                    for (j = 0; j < 5; j++) {
                        if (g_battle_state.parts[i * 5 + j].present && !g_battle_state.parts[i * 5 + j].flag12) {
                            g_part_list[n++] = i * 5 + j;
                            k++;
                        }
                    }
                    for (; k < 5; k++) {
                        g_part_list[n++] = 0xFFFF;
                    }
                    break;
                }
            }
        }
    }
    if (n == 0) {
        g_part_list[n++] = 0xFFFF;
        g_part_list[n++] = 0xFFFF;
        g_part_list[n++] = 0xFFFF;
        g_part_list[n++] = 0xFFFF;
        g_part_list[n++] = 0xFFFF;
    }
    rows = n / 5 % 6;
    if (rows > 0) {
        for (; rows < 6; rows++) {
            g_part_list[n++] = 0xFFFF;
            g_part_list[n++] = 0xFFFF;
            g_part_list[n++] = 0xFFFF;
            g_part_list[n++] = 0xFFFF;
            g_part_list[n++] = 0xFFFF;
        }
    }
    if (op[0] == 0) {
        g_actor_set.menu.index = 0;
        g_actor_set.menu.count = n;
    } else {
        g_actor_set.menu.count = n;
        while (g_actor_set.menu.index >= g_actor_set.menu.count) {
            g_actor_set.menu.index -= 30;
        }
        g_actor_set.menu.unk04 = g_actor_set.menu.index / 30 * 30;
    }
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_parts_list_by_element);
#endif

/* Pad bits 0x400 and 0x800 step menu.values[0] (the element filter, 0-7) down and up, wrapping;
 * jumps by op[0..1] when it changed. */
s32 script_op_menu_cycle_element(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 old = g_actor_set.menu.values[0];
    u16 *pressed;

    pad_select(&g_pads, 0x10);
    pressed = &g_pad->pressed;
    if (*pressed & 0x400) {
        s32 cur = g_actor_set.menu.values[0];

        if (cur > 0) {
            g_actor_set.menu.values[0] = cur - 1;
        } else {
            g_actor_set.menu.values[0] = 7;
        }
    }
    if (*pressed & 0x800) {
        s32 next = g_actor_set.menu.values[0] + 1;

        if (next < 8) {
            g_actor_set.menu.values[0] = next;
        } else {
            g_actor_set.menu.values[0] = 0;
        }
    }
    if ((u8)old != g_actor_set.menu.values[0]) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    } else {
        g_script_data.pos += 2;
        return 1;
    }
}

/* Pad bits 0x400 and 0x800 step menu.values[1] (the slot row, 0-4) down and up with sound 0. */
s32 script_op_menu_cycle_slot_row(void) {
    pad_select(&g_pads, 0x10);
    if (g_pad->pressed & 0x400) {
        s32 cur = g_actor_set.menu.values[1];

        if (cur > 0) {
            g_actor_set.menu.values[1] = cur - 1;
        } else {
            g_actor_set.menu.values[1] = 4;
        }
        snd_channel_play_scaled(0, 0x40, 0, 120.0f);
    }
    if (g_pad->pressed & 0x800) {
        if (g_actor_set.menu.values[1] + 1 < 5) {
            g_actor_set.menu.values[1] = g_actor_set.menu.values[1] + 1;
        } else {
            g_actor_set.menu.values[1] = 0;
        }
        snd_channel_play_scaled(0, 0x40, 0, 120.0f);
    }
    return 1;
}

/* Puts the listed part g_part_list[menu.index] into item slot values[2] + values[1] * 10, clearing
 * bit 12 of the part that was there; an empty list entry (0xFFFF) only empties the slot (sound 2). */
#ifdef NON_MATCHING
s32 script_op_slot_put_part(void) {
    s32 id = g_part_list[g_actor_set.menu.index];
    BattleItem *item = &g_battle_state.items[g_actor_set.menu.values[2] + g_actor_set.menu.values[1] * 10];
    s32 on = 0;

    if (item->present) {
        g_battle_state.parts[item->sub + item->id * 5].flag12 = on;
        item->present = on;
    }
    if (id != 0xFFFF) {
        snd_channel_play_scaled(1, 0x40, 0, 120.0f);
        item->present = 1;
        item->id = id / 5;
        item->level = g_battle_state.parts[id].unk0_8;
        item->unk2_4 = g_battle_state.parts[id].unk0_1;
        item->sub = id % 5;
        g_battle_state.parts[id].flag12 = 1;
    } else {
        snd_channel_play_scaled(2, 0x40, 0, 120.0f);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_slot_put_part);
#endif

/* On pad bit 0x1000 jumps by op[0..1] with sound 1 when the slot at the cursor is filled (op[2] 0)
 * or the list has a part at the cursor (op[2] not 0); otherwise sound 3. Without the button it steps on. */
s32 script_op_slot_jump_on_confirm(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 on = 0;
    s32 index = g_actor_set.menu.values[2] + g_actor_set.menu.values[1] * 10;
    s32 id = g_part_list[g_actor_set.menu.index];

    pad_select(&g_pads, 0x10);
    if (!(g_pad->pressed & 0x1000)) {
        g_script_data.pos += 3;
        return 1;
    }
    if (op[2] == 0) {
        if (g_battle_state.items[index].present) {
            on = 1;
        }
    } else if (id != 0xFFFF) {
        on = 1;
    }
    if (on) {
        snd_channel_play_scaled(1, 0x40, 0, 120.0f);
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    } else {
        snd_channel_play_scaled(3, 0x40, 0, 120.0f);
        g_script_data.pos += 3;
        return 1;
    }
}

/* Jumps by op[1..2] when twice the count of side op[0]'s placed actors (slots 1-15 or 17-31) is
 * below that player's unk0F. */
#ifdef NON_MATCHING
s32 script_op_jump_if_side_under_half(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 count = 0;
    u8 first = 1;
    u8 last = 0x10;
    u8 side = op[0];
    s32 i;

    if (side == 1) {
        first += 0x10;
        last += 0x10;
    }
    for (i = first; i < last; i++) {
        if (g_board_actors[i].flags & 1) {
            count++;
        }
    }
    if ((u8)count * 2 < g_battle_state.players[side].unk0F) {
        g_script_data.pos += 1;
        g_script_data.pos += (u16)((op[2] << 8) | op[1]);
        return 1;
    } else {
        g_script_data.pos += 3;
        return 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_jump_if_side_under_half);
#endif

/* Jumps by op[2..3] when the player's unk0F minus one minus side op[0]'s placed actors is at least
 * op[1], which reads as room for op[1] more cards. */
s32 script_op_jump_if_side_room(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 count = 0;
    u8 first = 1;
    u8 side = op[0];
    u8 last = 0x10;
    s32 i;

    if (side == 1) {
        first += 0x10;
        last += 0x10;
    }
    for (i = first; i < last; i++) {
        if (g_board_actors[i].flags & 1) {
            count++;
        }
    }
    if (g_battle_state.players[side].unk0F - 1 - count >= op[1]) {
        g_script_data.pos += 2;
        g_script_data.pos += (u16)((op[3] << 8) | op[2]);
        return 1;
    } else {
        g_script_data.pos += 4;
        return 1;
    }
}

/* Compares the play hours (g_battle_state.vars.playHours) with op[2..3] by mode op[4]: 0 equal,
 * 1 at least, 2 at most, 3 above, 4 below. Jumps by op[0..1] when the test fails, or when it
 * holds with bit 7 of the mode set; else steps over 6 bytes. */
#ifdef NON_MATCHING
s32 script_op_jump_on_play_hours(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 on = 0;
    u8 mode = op[4];
    s32 have = g_battle_state.vars.playHours;
    s32 want = (u16)((op[3] << 8) | op[2]);

    switch (mode & 0x7F) {
    case 0:
        if (have == want) {
            on = 1;
        }
        break;
    case 1:
        if (have >= want) {
            on = 1;
        }
        break;
    case 2:
        if (want >= have) {
            on = 1;
        }
        break;
    case 3:
        if (want < have) {
            on = 1;
        }
        break;
    case 4:
        if (have < want) {
            on = 1;
        }
        break;
    }
    if (mode & 0x80) {
        if (on) {
            g_script_data.pos += (s16)((op[1] << 8) | op[0]);
            return 1;
        }
    } else {
        if (!on) {
            g_script_data.pos += (s16)((op[1] << 8) | op[0]);
            return 1;
        }
    }
    g_script_data.pos += 6;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_jump_on_play_hours);
#endif

/* Counts the item slots that hold card op[2..3] and tests the count against op[5] the way
 * script_op_jump_on_play_hours tests the hours. */
#ifdef NON_MATCHING
s32 script_op_jump_on_slot_card_count(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 count = 0;
    u8 on = 0;
    s32 i;
    s32 id = (u16)((op[3] << 8) | op[2]);
    u8 mode = op[4];
    u8 want = op[5];

    for (i = 0; i < 50; i++) {
        if (g_battle_state.items[i].present && g_battle_state.items[i].id == id) {
            count++;
        }
    }
    switch (mode & 0x7F) {
    case 0:
        if (count == want) {
            on = 1;
        }
        break;
    case 1:
        if (count >= want) {
            on = 1;
        }
        break;
    case 2:
        if (want >= count) {
            on = 1;
        }
        break;
    case 3:
        if (want < count) {
            on = 1;
        }
        break;
    case 4:
        if (count < want) {
            on = 1;
        }
        break;
    }
    if (mode & 0x80) {
        if (on) {
            g_script_data.pos += (s16)((op[1] << 8) | op[0]);
            return 1;
        }
    } else {
        if (!on) {
            g_script_data.pos += (s16)((op[1] << 8) | op[0]);
            return 1;
        }
    }
    g_script_data.pos += 6;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_jump_on_slot_card_count);
#endif

/* Counts card op[2..3]'s present parts (five per card) and tests the count against op[5] the way
 * script_op_jump_on_play_hours tests the hours. */
#ifdef NON_MATCHING
s32 script_op_jump_on_part_count(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 count = 0;
    u8 on = 0;
    s32 i;
    s32 card = (u16)((op[3] << 8) | op[2]);
    u8 mode = op[4];
    u8 want = op[5];

    for (i = card * 5; i < (card + 1) * 5; i++) {
        if (g_battle_state.parts[i].present) {
            count++;
        }
    }
    switch (mode & 0x7F) {
    case 0:
        if (count == want) {
            on = 1;
        }
        break;
    case 1:
        if (count >= want) {
            on = 1;
        }
        break;
    case 2:
        if (want >= count) {
            on = 1;
        }
        break;
    case 3:
        if (want < count) {
            on = 1;
        }
        break;
    case 4:
        if (count < want) {
            on = 1;
        }
        break;
    }
    if (mode & 0x80) {
        if (on) {
            g_script_data.pos += (s16)((op[1] << 8) | op[0]);
            return 1;
        }
    } else {
        if (!on) {
            g_script_data.pos += (s16)((op[1] << 8) | op[0]);
            return 1;
        }
    }
    g_script_data.pos += 6;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_jump_on_part_count);
#endif

#ifdef NON_MATCHING
/* Counts the present parts (five per card) of every card of element op[2] and tests the count
 * against op[4..5] with the mode op[3] the way script_op_jump_on_part_count does: jumps by
 * op[0..1] when the test holds (mode bit 7 set) or fails (clear), else steps over the 6 bytes. */
s32 script_op_jump_on_element_part_count(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u16 count = 0;
    u8 on = 0;
    u16 card;
    s32 i;
    u16 want = (op[5] << 8) | op[4];
    u8 element = op[2];
    u8 mode = op[3];

    for (card = 0; card < 0x118; card++) {
        if (g_card_data[card].element == element) {
            for (i = card * 5; i < (card + 1) * 5; i++) {
                if (g_battle_state.parts[i].present) {
                    count++;
                }
            }
        }
    }
    switch (mode & 0x7F) {
    case 0:
        if (count == want) {
            on = 1;
        }
        break;
    case 1:
        if (count >= want) {
            on = 1;
        }
        break;
    case 2:
        if (want >= count) {
            on = 1;
        }
        break;
    case 3:
        if (want < count) {
            on = 1;
        }
        break;
    case 4:
        if (count < want) {
            on = 1;
        }
        break;
    }
    if (mode & 0x80) {
        if (on) {
            g_script_data.pos += (s16)((op[1] << 8) | op[0]);
            return 1;
        }
    } else {
        if (!on) {
            g_script_data.pos += (s16)((op[1] << 8) | op[0]);
            return 1;
        }
    }
    g_script_data.pos += 6;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_jump_on_element_part_count);
#endif

/* For each of the 16 game flags 0x3A0.. set without its twin at 0x3E0.., sets flag 0x385 (none of
 * 0x3E0..0x3EF set before) or 0x386, then copies flags 0x3A0-0x3BF into 0x3E0-0x3FF. */
#ifdef NON_MATCHING
s32 script_op_4594B0_62(void) {
    s32 i;
    s32 found = 0;

    for (i = 0; i < 0x10; i++) {
        if (flag_test(i + 0x3E0) != 0) {
            found = 1;
            break;
        }
    }
    for (i = 0; i < 0x10; i++) {
        if (flag_test(i + 0x3A0) != 0 && flag_test(i + 0x3E0) == 0) {
            if (!found) {
                flag_set(0x385);
            } else {
                flag_set(0x386);
            }
        }
    }
    for (i = 0; i < 0x20; i++) {
        if (flag_test(i + 0x3A0) != 0) {
            flag_set(i + 0x3E0);
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_4594B0_62);
#endif

/* Script opcode: applies the chosen entry of g_shop_card_list (the first one with bit 1 of its byte
 * 2) to player 0. Returns 1. What the screen calls the choice is open; the entries it handles are
 * cards 0x11C-0x123, one per element.
 * - Each card id in the u16 list of message group 9, entry card - 0xFC (msg_get on the battle
 *   message table, ended by 0xFFFF), gets its first absent part of five: the part record is set
 *   present at level 1 and put in the first free item slot of the 50 (BattleItem, bit 12 of the
 *   part set as for script_op_slot_put_part).
 * - Then g_money is cleared, the duelist halfwords 0x48 and 0x46 take halfwords 4 and 0xC of the
 *   card's g_card_data record, and the switch on the card (jtbl_00459620) sets g_player_element to
 *   card - 0x11C and 0x3B and 0x3A to a value of 0-7 fixed for each card. */
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_element_choice_apply);

/* Lists the card ids of message table 9/8 whose element is menu.values[0] into g_part_list (0xFFFF
 * when no part of the card is owned) and stores the owned and total counts in g_part_counts. op[0] 0
 * puts the cursor back at 0, else keeps it inside the list. */
#ifdef NON_MATCHING
s32 script_op_card_list_by_element(void) {
    u16 shown = 0;
    u16 owned = 0;
    u8 *op = g_script_data.code + g_script_data.pos;
    u16 total = 0;
    u16 *ids = (u16 *)msg_get(g_battle_mgr->msgs, 9, 8, NULL);
    s32 i;
    s32 j;

    for (i = 0; i < 0x118; i++) {
        u16 id = ids[i];

        if (id == 0xFFFF) {
            break;
        }
        if (g_card_data[id].element == g_actor_set.menu.values[0]) {
            g_part_list[shown] = 0xFFFF;
            for (j = 0; j < 5; j++) {
                if (g_battle_state.parts[id * 5 + j].present) {
                    owned++;
                    g_part_list[shown] = id;
                    break;
                }
            }
            shown++;
        } else {
            for (j = 0; j < 5; j++) {
                if (g_battle_state.parts[id * 5 + j].present) {
                    owned++;
                    break;
                }
            }
        }
        total++;
    }
    g_part_counts->unk1E = owned;
    g_part_counts->unk20 = total;
    if (op[0] == 0) {
        g_actor_set.menu.index = 0;
        g_actor_set.menu.count = shown;
    } else {
        g_actor_set.menu.count = shown;
        while (g_actor_set.menu.index >= g_actor_set.menu.count) {
            g_actor_set.menu.index = g_actor_set.menu.count - 1;
        }
    }
    g_script_data.pos++;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_card_list_by_element);
#endif

/* When the list has a card at the cursor, puts op[0], the card and the turn side into script
 * registers 0-2 and steps on; on 0xFFFF it jumps by op[1..2]. */
s32 script_op_list_card_to_regs(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 id = g_part_list[g_actor_set.menu.index];

    if (id != 0xFFFF) {
        g_script_data.regs[0].w = op[0];
        g_script_data.regs[1].w = id;
        g_script_data.regs[2].w = g_battle_state.vars.side;
    } else {
        g_script_data.pos += 1;
        g_script_data.pos += (s16)((op[2] << 8) | op[1]);
        return 1;
    }
    g_script_data.pos += 3;
    return 1;
}

/* Spins a card's model in place by 0.04 radians of yaw per call, placed and scaled by the card's
 * 8-byte fit record (u16 scale, then x, y, z as s16) in message 0 of the battle manager's message
 * group 0xB, the card being g_part_list[D_004934D2]; op[0] picks the placement, op[1] the actor
 * (actor_resolve_code). Returns 1 after pos += 2.
 * With game flag 0x482 (a developer tool) the pad edits the record first: g_pad pressed bits
 * 0x80/0x20 x -/+1, 0x10/0x40 z -/+1, 0x1000/0x8000 y +/-1, 0x100/0x200 scale -/+1, and 8 prints
 * the record as "%d,%d,%d,%d" (x, y, z, scale).
 * The actor's stage entry node (g_stage, by the actor's 0x74) gets the new angles, each kept in
 * -pi..pi. With op[0] 0 the node moves to the actor's position; otherwise the actor's offset at
 * 0xB4 is the record's x and z turned by the yaw (sin, cos) and y, each / 10 * scale / 110, and
 * the actor is scaled by scale / 110 (xform_scale_to). Last the actor turns to the same angles
 * (xform_turn_to_angles). */
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_card_model_spin);

/* Saves the board layout: for each of the 32 actors, info bit 2 says whether it is in use and its
 * info keeps the cell x and z and the first two values of its int list. */
#ifdef NON_MATCHING
s32 script_op_actors_save_layout(void) {
    s32 i;
    Actor *actor;

    for (i = 0; i < 0x20; i++) {
        if ((actor = &g_board_actors[i])->flags & 1) {
            actor->info->bits10.bit2 = 1;
            actor->info->x = (u8)(actor->cur.pos.x / 10.0f);
            actor->info->z = (u8)(actor->cur.pos.z / 10.0f);
            actor->info->unk20 = intlist_get(&actor->list, 0);
            actor->info->unk22 = intlist_get(&actor->list, 1);
        } else {
            actor->info->bits10.bit2 = 0;
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_actors_save_layout);
#endif

/* Restores the layout script_op_actors_save_layout saved: each saved actor is re-placed at the centre of its
 * cell on the board's height, unturned, at its info scale, with its two int-list values. It also
 * stores g_current_song into D_0049D6BA/D_0049D6BB. */
#ifdef NON_MATCHING
s32 script_op_actors_restore_layout(void) {
    s32 i;
    Actor *actor;

    for (i = 0; i < 0x20; i++) {
        if ((actor = &g_board_actors[i])->info->bits10.bit2) {
            igVec4f pos;
            f32 scale;

            actor->flags |= 0x8000;
            actor_set_card(actor, actor->info->id, 0);
            pos.x = actor->info->x * 10 + 5;
            pos.z = actor->info->z * 10 + 5;
            pos.y = 0.0f;
            Board *board = g_board;
            Vec4 copy(pos);
            pos.y = 1.25f * board_cell_height_at(board, copy);
            xform_move_to(actor, &pos, 0, 0);
            igVec4f rot;
            rot.x = 0.0f;
            rot.y = 0.0f;
            rot.z = 0.0f;
            rot.w = 1.0f;
            xform_turn_to_angles(actor, &rot, 0, 0);
            scale = (u32)(u16)actor->info->unk12 / 100.0f;
            actor->cur.scale.x = scale;
            actor->cur.scale.y = scale;
            actor->cur.scale.z = actor->cur.scale.x;
            actor->cur.scale.w = 1.0f;
            __dt__7IntNodeFv(actor->list.head, 1);
            actor->list.head = NULL;
            actor->list.count = 0;
            intlist_append(&actor->list, (actor->info->unk20 | 0x10000) & 0x7FFFFFFF);
            intlist_append(&actor->list, (actor->info->unk22 | 0x10000) & 0x7FFFFFFF);
        } else {
            actor->flags &= ~0x8000;
        }
    }
    s32 v = g_current_song;
    D_0049D6BB = v;
    D_0049D6BA = v >> 8;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_actors_restore_layout);
#endif

/* Jumps by op[1..2] when the attack knocked out card 0x115 (the leader): op[0] 0 on side 0's turn,
 * op[0] 0x81 on side 1's turn when game flags 0x445.. read 2. */
#ifdef NON_MATCHING
s32 script_op_jump_if_leader_knocked_out(void) {
    u8 *op = g_script_data.code;
    AttackSideState *side;
    Actor *target;
    s32 kind;

    op += g_script_data.pos;
    side = &g_attack.attackerState;
    target = g_attack.target;
    kind = op[0];

    if (kind == 0 && g_battle_state.vars.side == 0 && side->knockedOut != 0 && target->info->id == 0x115) {
        g_script_data.pos += 1;
        g_script_data.pos += (s16)((op[2] << 8) | op[1]);
        return 1;
    }
    if (kind == 0x81 && flag_get_number(0x445, 2) == 2 && g_battle_state.vars.side == 1 && side->knockedOut != 0 && target->info->id == 0x115) {
        g_script_data.pos += 1;
        g_script_data.pos += (s16)((op[2] << 8) | op[1]);
        return 1;
    }
    g_script_data.pos += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_jump_if_leader_knocked_out);
#endif

#ifdef NON_MATCHING
/* Script opcode: jumps when the attacker's state has unk15 set, the target is not card 0x115 and
 * exactly one actor of the side's range is on the board (operand 0: side 0, actors 17-26;
 * operand 0x81: side 1 with game flags 0x445.. at 2, actors 1-10). */
s32 script_op_jump_if_one_card_left(void) {
    u8 *op = g_script_data.code;
    s32 kind;
    AttackSideState *state;
    Actor *target;
    s32 i;
    s32 count;

    op += g_script_data.pos;
    kind = op[0];
    target = g_attack.target;
    state = &g_attack.attackerState;

    if (kind == 0 && g_battle_state.vars.side == 0 && state->knockedOut != 0 && target->info->id != 0x115) {
        count = 0;
        for (i = 0x11; i < 0x1B; i++) {
            if (g_board_actors[i].flags & 1) {
                count++;
            }
        }
        if (count == 1) {
            g_script_data.pos += 1;
            g_script_data.pos += (s16)((op[2] << 8) | op[1]);
            return 1;
        }
    }
    if (kind == 0x81 && flag_get_number(0x445, 2) == 2 && g_battle_state.vars.side == 1 &&
        state->knockedOut != 0 && target->info->id != 0x115) {
        count = 0;
        for (i = 1; i < 0xB; i++) {
            if (g_board_actors[i].flags & 1) {
                count++;
            }
        }
        if (count == 1) {
            g_script_data.pos += 1;
            g_script_data.pos += (s16)((op[2] << 8) | op[1]);
            return 1;
        }
    }
    g_script_data.pos += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_jump_if_one_card_left);
#endif

/* Jumps by op[0..1] when the menu list is empty. */
s32 script_op_menu_jump_if_empty(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    if (g_actor_set.menu.count == 0) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}

/* Jumps by op[0..1] when the item slot at the menu cursor (row values[1] of ten, column
 * values[2]) holds an item that is out of use (outOfUse, bit 14 of its record); otherwise steps
 * over the offset. Returns 1. */
s32 script_op_jump_if_cursor_item_out_of_use(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    if (g_battle_state.items[g_actor_set.menu.values[2] + g_actor_set.menu.values[1] * 10].present && g_battle_state.items[g_actor_set.menu.values[2] + g_actor_set.menu.values[1] * 10].outOfUse) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    } else {
        g_script_data.pos += 2;
        return 1;
    }
}

/* Jumps to one of ten offsets by the turn player's kind (byte 0x10 of the player record) and, for
 * some kinds, D_005051AA. */
s32 script_op_jump_on_player_kind_mode(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    switch (g_battle_state.players[g_battle_state.vars.side].character) {
    case 1:
        switch (D_005051AA) {
        case 2:
            g_script_data.pos += (s16)((op[1] << 8) | op[0]);
            return 1;
        case 3:
            g_script_data.pos += 2;
            g_script_data.pos += (s16)((op[3] << 8) | op[2]);
            return 1;
        case 5:
            g_script_data.pos += 4;
            g_script_data.pos += (s16)((op[5] << 8) | op[4]);
            return 1;
        }
        break;
    case 0x12:
    case 0x17:
        switch (D_005051AA) {
        case 2:
            g_script_data.pos += 6;
            g_script_data.pos += (s16)((op[7] << 8) | op[6]);
            return 1;
        case 3:
            g_script_data.pos += 8;
            g_script_data.pos += (s16)((op[9] << 8) | op[8]);
            return 1;
        }
        break;
    case 2:
        g_script_data.pos += 10;
        g_script_data.pos += (s16)((op[11] << 8) | op[10]);
        return 1;
    case 0xB:
        g_script_data.pos += 12;
        g_script_data.pos += (s16)((op[13] << 8) | op[12]);
        return 1;
    case 0x10:
    case 0x14:
    case 0x19:
        g_script_data.pos += 14;
        g_script_data.pos += (s16)((op[15] << 8) | op[14]);
        return 1;
    case 0x15:
    case 0x1A:
        g_script_data.pos += 16;
        g_script_data.pos += (s16)((op[17] << 8) | op[16]);
        return 1;
    }
    g_script_data.pos += 18;
    g_script_data.pos += (s16)((op[19] << 8) | op[18]);
    return 1;
}

/* Jumps to one of five offsets by the turn player's kind (byte 0x10 of the player record). */
s32 script_op_jump_on_player_kind(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    switch (g_battle_state.players[g_battle_state.vars.side].character) {
    case 1:
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    case 0x12:
    case 0x17:
        g_script_data.pos += 2;
        g_script_data.pos += (s16)((op[3] << 8) | op[2]);
        return 1;
    case 0x10:
    case 0x14:
    case 0x19:
        g_script_data.pos += 4;
        g_script_data.pos += (s16)((op[5] << 8) | op[4]);
        return 1;
    case 8:
        g_script_data.pos += 6;
        g_script_data.pos += (s16)((op[7] << 8) | op[6]);
        return 1;
    default:
        g_script_data.pos += 8;
        g_script_data.pos += (s16)((op[9] << 8) | op[8]);
        return 1;
    }
}

/* Jumps by op[0..1] when there are no free parts (g_part_counts->freeTotal), else steps over the offset. */
s32 script_op_jump_unless_free_parts(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    s32 count = g_part_counts->freeTotal;

    if (count > 0) {
        g_script_data.pos += 2;
        return 1;
    }
    g_script_data.pos += (s16)((op[1] << 8) | op[0]);
    return 1;
}

/* Jumps by op[0..1] when no usable item has a value within the stage's value limit
 * (battle_items_any_within_value_limit returns 0), except in game mode 2 (flags 0x445.. reading 2),
 * where it never jumps; else steps over the 2 operand bytes. */
s32 script_op_jump_if_no_item_within_value_limit(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    if (flag_get_number(0x445, 2) != 2 && battle_items_any_within_value_limit() == 0) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    } else {
        g_script_data.pos += 2;
        return 1;
    }
}

/* Copies back the card records, the item slots and the part records that script_op_battle_cards_backup set
 * aside in g_card_records_backup, g_item_records_backup and g_part_records_backup. */
s32 script_op_card_records_restore(void) {
    memcpy(g_battle_state.cards, g_card_records_backup, 0x140);
    memcpy(g_battle_state.items, g_item_records_backup, 0xC8);
    memcpy(g_battle_state.parts, g_part_records_backup, 0xAF0);
    return 1;
}

/* An opcode that does nothing. */
s32 script_op_nop_4594B0_78(void) {
    return 1;
}

/* An opcode that skips its one operand byte. */
s32 script_op_nop_4594B0_79(void) {
    g_script_data.pos += 1;
    return 1;
}

/* Runs handler args[0] of the actor-set table jtbl_00459650 (the script_op_459650_* below). */
s32 script_op_actorset(void) {
    return jtbl_00459650[g_script_data.args[0]]();
}

/* Clears the actor set g_actor_set and its two cursor bytes. */
s32 script_op_actor_set_clear(void) {
    g_actor_set.mask = 0;
    g_actor_set.menu.unk00 = 0;
    g_actor_set.menu.unk01 = 0;
    return 1;
}

/* From cursor menu.unk00, finds the next actor in the set and makes it g_board_marker.selectedActor; jumps by
 * op[0..1] when none is left. */
s32 script_op_actor_set_next(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    for (; g_actor_set.menu.unk00 < 32; g_actor_set.menu.unk00++) {
        if (g_actor_set.mask & (1 << g_actor_set.menu.unk00)) {
            g_board_marker.selectedActor = g_actor_set.menu.unk00;
            g_script_data.pos += 2;
            return 1;
        }
    }
    g_script_data.pos += (s16)((op[1] << 8) | op[0]);
    return 1;
}

/* Moves the cursor of script_op_actor_set_next on by one. */
s32 script_op_actor_set_advance(void) {
    g_actor_set.menu.unk00 += 1;
    return 1;
}

/* Counts the actors in the set into menu.unk01 and jumps by op[0..1] when the count is equal to
 * (op[2] 0), at least (1) or at most (2) op[3]. */
#ifdef NON_MATCHING
s32 script_op_actor_set_count_jump(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 on = 0;
    s32 i;

    g_actor_set.menu.unk01 = 0;
    for (i = 0; i < 0x20; i++) {
        if (g_actor_set.mask & (1 << i)) {
            g_actor_set.menu.unk01++;
        }
    }
    switch (op[2]) {
    case 0:
        if (g_actor_set.menu.unk01 == op[3]) {
            on = 1;
        }
        break;
    case 1:
        if (g_actor_set.menu.unk01 >= op[3]) {
            on = 1;
        }
        break;
    case 2:
        if (op[3] >= g_actor_set.menu.unk01) {
            on = 1;
        }
        break;
    }
    if (on) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    } else {
        g_script_data.pos += 4;
        return 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_actor_set_count_jump);
#endif

/* Adds the actors on the cells listed after the opcode to the set (actor_mask_cells). */
s32 script_op_actor_set_add_cells(void) {
    actor_mask_cells(&g_actor_set.mask, g_script_data.code + g_script_data.pos + 2, 1);
    g_script_data.pos += 2;
    return 1;
}

/* Takes the actors on the cells listed after the opcode out of the set. */
s32 script_op_actor_set_remove_cells(void) {
    actor_mask_cells(&g_actor_set.mask, g_script_data.code + g_script_data.pos + 2, 0);
    g_script_data.pos += 2;
    return 1;
}

/* Adds the actors in the board rectangle op[0..3] to the set (actor_mask_rect). */
s32 script_op_actor_set_add_rect(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    actor_mask_rect(&g_actor_set.mask, op[0], op[1], op[2], op[3], 1);
    g_script_data.pos += 4;
    return 1;
}

/* Takes the actors in the board rectangle op[0..3] out of the set. */
s32 script_op_actor_set_remove_rect(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    actor_mask_rect(&g_actor_set.mask, op[0], op[1], op[2], op[3], 0);
    g_script_data.pos += 4;
    return 1;
}

extern "C" Actor D_00500E30[16];

/* Sets bit `first + n` of the script mask g_actor_set for each of the 16 actors from `actor` whose
 * flags have bit 0 (one side's actors: g_board_actors from 0, D_00500E30 from 16). */
static inline void markSide(s32 first, Actor *actor) {
    s32 i;

    for (i = first; i < first + 16; i++, actor++) {
        if (actor->flags & 1) {
            g_actor_set.mask |= 1 << i;
        }
    }
}

#ifdef NON_MATCHING
/* Script opcode: marks the actors in use in the script mask, by operand: 0 side 0, 1 side 1,
 * 0xFF the side whose turn it is (g_battle_state.vars.side), 0xFE the other one. */
s32 script_op_actor_set_add_side(void) {
    s32 who = g_script_data.code[g_script_data.pos];

    if (who == 0) {
        markSide(0, g_board_actors);
    } else if (who == 1) {
        markSide(16, D_00500E30);
    } else if (who == 0xFF) {
        if (g_battle_state.vars.side) {
            markSide(16, D_00500E30);
        } else {
            markSide(0, g_board_actors);
        }
    } else if (who == 0xFE) {
        if (g_battle_state.vars.side) {
            markSide(0, g_board_actors);
        } else {
            markSide(16, D_00500E30);
        }
    }
    g_script_data.pos++;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_actor_set_add_side);
#endif

/* Takes side op[0]'s 16 actors out of the set: 0 and 1 by number, 0xFF the side whose turn it
 * is, 0xFE the other one. */
s32 script_op_actor_set_remove_side(void) {
    s32 kind = g_script_data.code[g_script_data.pos];

    if (kind == 0) {
        g_actor_set.mask &= 0xFFFF0000;
    } else if (kind == 1) {
        g_actor_set.mask &= 0xFFFF;
    } else if (kind == 0xFF) {
        if (g_battle_state.vars.side != 0) {
            g_actor_set.mask &= 0xFFFF;
        } else {
            g_actor_set.mask &= 0xFFFF0000;
        }
    } else if (kind == 0xFE) {
        if (g_battle_state.vars.side != 0) {
            g_actor_set.mask &= 0xFFFF0000;
        } else {
            g_actor_set.mask &= 0xFFFF;
        }
    }
    g_script_data.pos += 1;
    return 1;
}

/* Takes the next actor out of the set (from 0 when op[0] is set, else after g_actor_selection.selected)
 * and selects it in g_actor_selection.selected. When none is left the position becomes op[1..2] (an
 * absolute offset, unlike the other jumps) plus 3. */
s32 script_op_actor_set_pop(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 i;

    for (i = op[0] != 0 ? 0 : g_actor_selection.selected + 1; i < 32; i++) {
        if (g_actor_set.mask & (1 << i)) {
            g_actor_set.mask &= ~(1 << i);
            g_actor_selection.selected = i;
            break;
        }
    }
    if (i == 32) {
        g_script_data.pos = (s16)((op[2] << 8) | op[1]);
    }
    g_script_data.pos += 3;
    return 1;
}

/* Adds the actors in the square of half-size op[1] around the cell of actor op[0]
 * (actor_resolve_code) to the set. */
#ifdef NON_MATCHING
s32 script_op_actor_set_add_around(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    Actor *actor = &g_board_actors[actor_resolve_code(op[0], 0)];
    u8 range = op[1];
    s32 x = actor->cur.pos.x / 10.0f;
    s32 z = actor->cur.pos.z / 10.0f;
    s32 x0 = x - range;
    s32 z0 = z - range;

    actor_mask_rect(&g_actor_set.mask, (u8)x0, (u8)z0, (u8)(range + x - x0 + 1), (u8)(range + z - z0 + 1), 1);
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_actor_set_add_around);
#endif

/* Jumps by op[0..1] when the set has any actor of the 32-bit mask op[2..5]. */
s32 script_op_actor_set_jump_if_any_of(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    if (g_actor_set.mask & (s32)((op[5] << 24) | (op[4] << 16) | (op[3] << 8) | op[2])) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    g_script_data.pos += 6;
    return 1;
}

/* Jumps by op[0..1] when actor op[2] (actor_resolve_code) is in the set. */
s32 script_op_actor_set_jump_if_has(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    if (g_actor_set.mask & (1 << (u8)actor_resolve_code(op[2], 0))) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    } else {
        g_script_data.pos += 3;
        return 1;
    }
}

/* Jumps by op[0..1] when the set is not empty. */
s32 script_op_actor_set_jump_if_any(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 i;

    for (i = 0; i < 32; i++) {
        if (g_actor_set.mask & (1 << i)) {
            g_script_data.pos += (s16)((op[1] << 8) | op[0]);
            return 1;
        }
    }
    g_script_data.pos += 2;
    return 1;
}

