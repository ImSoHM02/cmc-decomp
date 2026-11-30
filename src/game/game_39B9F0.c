/* Script opcodes on the battle's cards and actors (docs/game-engine.md, "Event scripts"): the
 * step tables jtbl_00424320 and jtbl_004243C0 and their steps, with the pad-driven editors of
 * points, items and player values. The unit also holds the battle manager's per-frame step
 * (battle_mgr_update_turn, the turn timer battle_player_timer_update) and the sub-script starter
 * battle_side_start_script, and ends with the hit areas: the list g_hit_areas of board rectangles with
 * hit points (hit_area_list_add adds one), and the six-by-six cell grid hit_area_init sets up.
 * Compiled as C++, so the func_XXXXXXXX names are declared extern "C" below. */
#include "common.h"
#include "game/actor.h"
#include "game/anim.h"
#include "game/battle.h"
#include "game/board.h"
#include "game/script.h"
#include "game/stage.h"
#include "game/hitarea.h"
#include "game/flags.h"
#include "game/clock.h"
#include "game/card.h"
#include "game/scene.h"
#include "game/track.h"
extern "C" {
s32 board_tile_solid(void *self, s32 id);
}


/* A rectangle of four bytes at 0x10 (byte_rect_contains tests a point against it). */
typedef struct UnkByteRect {
    /* 0x00 */ char pad00[0x10];
    /* 0x10 */ u8 left;
    /* 0x11 */ u8 top;
    /* 0x12 */ u8 right;
    /* 0x13 */ u8 bottom;
} UnkByteRect;

typedef struct UnkBits05221 {
    u8 low : 3;
    u8 bit3 : 1;
    u8 bits : 4;
} UnkBits05221;

/* A flag byte with a three-bit step (view of D_00505222, as game_378090's). */
typedef struct UnkMenuFlags {
    u8 bit0 : 1;
    u8 count : 3;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
} UnkMenuFlags;

/* A byte whose top three bits pick a sound (D_00493372). */
typedef struct UnkBits5Top {
    u8 low : 5;
    u8 top : 3;
} UnkBits5Top;

extern "C" {
extern Flags8 g_settings;
extern UnkBits5Top D_00493372;
s32 snd_channel_play_scaled(u32 sound, u8 a, u8 b, f32 volume);
void battle_obj_move_to(BattleObj *obj, s32 x, s32 y, s32 w, s32 h);
}

/* A sub-script slot: battle_side_start_script starts one (battle_pick_side_script finds the script). */
typedef struct UnkSubScript {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ u16 unk04;
    /* 0x06 */ u8 active;
    /* 0x07 */ u8 unk07;
    /* 0x08 */ u8 unk08;
    /* 0x09 */ u8 unk09;
    /* 0x0A */ u16 unk0A;
    /* 0x0C */ u16 unk0C;
    /* 0x0E */ u8 unk0E;
    /* 0x0F */ u8 unk0F;
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 unk11;
    /* 0x12 */ char pad12;
    /* 0x13 */ u8 unk13;
    /* 0x14 */ Flags8 bits14;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ char pad16[2];
    /* 0x18 */ s32 unk18;
} UnkSubScript;

extern "C" {
extern s32 (*jtbl_00424320[])(void);
extern s32 (*jtbl_004243C0[])(void);
extern BattleCard g_battle_cards[];
extern s32 g_item_pick_id;
extern u16 D_0050409A;
extern u16 D_0050409E;
extern Actor D_005002F0;
extern Actor D_00500530;

extern ActorInfo *D_00502EE0;
extern Actor D_00502DB0;
/* D_00505221 and D_00505222 are one object (a load after a store into it is repeated: battle_mgr_update_turn);
 * D_00505220 before them may belong to it too. */
typedef struct UnkFlags21 {
    UnkBits05221 b21;
    UnkMenuFlags b22;
} UnkFlags21;
extern UnkFlags21 D_00505221;

s32 file_entry_size(u16 table, u16 index);
void *xform_move_to(void *a, void *b, s32 c, s32 d);
void script_start(s32 arg);
void __dl__FPv(void *p);
void actor_reset(Actor *actor);
void actor_set_card(Actor *actor, u16 id, s32 mode);
s32 actor_element_variant_id(Actor *actor, u16 id);
s32 script_op_set_attacker_card(void);
s32 script_op_set_target_card(void);
s32 battle_pick_side_script(u8 arg0, void *a1, u8 *a2, u16 *a3, u16 *a4);
void battle_obj_remove(BattleMgr *mgr, u8 side);
void *memset(void *p, s32 value, u32 size);

s32 battle_card_set_level(s32 index, s32 arg1, s32 level, u8 arg3);
s32 file_entry_check_small(s32 index);
s32 func_0039BAB0(void);
s32 script_op_nop_424320_0(void);
s32 script_op_nop_424320_3(void);
s32 script_op_nop_424320_4(void);
s32 script_op_item_pick_reset(void);
s32 script_op_nop_424320_7(void);
s32 script_op_nop_424320_10(void);
s32 script_op_nop_424320_11(void);
s32 script_op_nop_424320_12(void);
s32 script_op_nop_424320_13(void);
s32 script_op_nop_424320_16(void);
s32 script_op_nop_424320_18(void);
s32 script_op_424320_21(void);
s32 script_op_nop_424320_24(void);
s32 script_op_return(void);
void func_0039FDD0(void);
s32 byte_rect_contains(UnkByteRect *rect, s32 x, s32 y);
void hit_area_load_actor(HitArea *area);
void hit_area_store_actor(HitArea *area);
HitAreaList *hit_area_list_clear(HitAreaList *list);
HitGrid *hit_area_init(HitGrid *area, s16 left, s16 top, s16 right, s16 bottom, u16 count);
void hit_grid_flood(HitGrid *area, s32 x, s32 y, s32 arg3, BoardCell *cells);
void hit_grid_test_point(HitGrid *area, s32 x, s32 y);
s32 func_003A55B0(void);
s32 script_op_markers_to_actor(void);
s32 script_op_board_entry_to_actor(void);
s32 script_op_cells_mark_solid(void); s32 script_op_pad_edit_points(void); s32 script_op_item_pick(void); s32 script_op_items_clear_bit1(void);
s32 script_op_pad_edit_element(void); s32 script_op_cells_mark_all(void); s32 script_op_option_marks_text(void); s32 script_op_attack_test_menu(void);
s32 script_op_424320_19(void); s32 script_op_pad_edit_player(void);  
s32 script_op_pad_pick_card(void); void battle_player_timer_update(void); void battle_mgr_update_turn(void);
s32 battle_side_start_script(UnkSubScript *sub, s32 side, u8 arg2); s32 battle_side_script_update(void); s32 hit_waits_update(void); void actor_markers_update_alpha(void);
void entry_chain_set_alpha(StageEntry *entry, s32 alpha, s32 arg2, s32 arg3); s32 stage_entry_stop(Stage *stage, s32 slot);
igRef<igObject> board_actor_squares_create(s32 mode); void board_top_view_enter(void); void board_top_view_leave(void);
HitArea *hit_area_build(HitArea *item, u8 arg1, u8 arg2, s16 arg3, u8 arg4, u8 arg5, u8 arg6,
                              u8 arg7, u16 arg8, u8 arg9);
void *__nw__FUi(u32 size);
void hit_area_delete(HitArea *item, s32 flags); HitAreaList *hit_area_list_delete(HitAreaList *list, s16 flags);
void hit_area_list_assign(HitAreaList *list, s32 id, u8 arg2, u8 *script); s32 rand_n(s32 range); extern u8 D_00493378;
s32 hit_area_list_find_next(HitAreaList *list, s32 id, s32 *out); s32 hit_area_list_find_key(HitAreaList *list, u8 id, s32 *out); s32 hit_area_list_find_flagged(HitAreaList *list); void *func_003A5010(void *obj, s32 flags);
s32 script_op_board_stage_entry_set(void); s32 script_op_board_stage_entry_switch(void); s32 script_op_marker_clip_show(void);

}

/* Sets the level and byte 3 of battle card slot `index` when the slot is in use; returns `index`. */
s32 battle_card_set_level(s32 index, s32 arg1, s32 level, u8 arg3) {
    if (g_battle_cards[(u8)index].flags & 1) {
        g_battle_state.cards[(u8)index].word.level = level;
        g_battle_state.cards[(u8)index].exp = arg3;
    }
    return index;
}

/* Sets flag 0x478 and returns 1 when entry `index` of file table 0x16 is at most 0x2800 bytes
 * (file_entry_size rounds to 2 KB); returns `index` otherwise. */
s32 file_entry_check_small(s32 index) {
    s32 result;
    if (file_entry_size(0x16, index) < 0x2801) {
        result = 1;
        flag_set(0x478);
    } else {
        result = index;
    }
    return result;
}

/* Calls the step of jtbl_00424320 picked by g_script_subop and returns its result. */
s32 func_0039BAB0(void) {
    return jtbl_00424320[g_script_data.args[0]]();
}

s32 script_op_nop_424320_0(void) {
    return 1;
}

#ifdef NON_MATCHING
/* Script opcode: sets every cell's byte 0x04 to 3 where board_tile_solid finds its id, else 0. */
extern "C" s32 script_op_cells_mark_solid(void) {
    s32 i = 0;
    BoardCell *cell = g_board->cells;

    if (0 < g_board->grids[g_board->gridIndex]->w * g_board->grids[g_board->gridIndex]->h) {
        do {
            if (board_tile_solid(g_board, cell->id) > 0) {
                cell->threatCount = 3;
            } else {
                cell->threatCount = 0;
            }
            i++;
            cell++;
        } while (i < g_board->grids[g_board->gridIndex]->w * g_board->grids[g_board->gridIndex]->h);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", script_op_cells_mark_solid);
#endif

extern "C" {
extern u16 g_pad_held;
extern u16 D_00486652;
extern u8 D_00505200;
void battle_obj_load_msg(BattleObj *obj);
}

/* Script opcode: edits a player's points (word 0x0, or the word 0x2 above it with 0x800 held)
 * with the pad, keeping the points at most the word at 0x2; 0x6000 restores the saved player
 * (D_00505200) and jumps by op[0..1] (docs/game-engine.md, pad-driven value setters). */
s32 script_op_pad_edit_points(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 side = op[2];
    u8 changed = 0;

    if (op[3] != 0) {
        g_script_data.pos += 4;
        D_00505200 = g_battle_state.vars.side;
        return 1;
    }
    g_battle_state.vars.side = side;
    if (D_00486652 & 0x6000) {
        g_battle_state.vars.side = D_00505200;
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 0x81;
    }
    if (D_00486652 & 0x10) {
        if (g_pad_held & 0x800) {
            g_battle_state.players[side].pointsBound++;
        } else {
            g_battle_state.players[side].points++;
        }
        changed = 1;
    }
    if (D_00486652 & 0x20) {
        if (g_pad_held & 0x800) {
            g_battle_state.players[side].pointsBound += 10;
        } else {
            g_battle_state.players[side].points += 10;
        }
        changed = 1;
    }
    if (D_00486652 & 0x40) {
        if (g_pad_held & 0x800) {
            if (g_battle_state.players[side].pointsBound > 0) {
                g_battle_state.players[side].pointsBound--;
            }
        } else {
            if (g_battle_state.players[side].points > 0) {
                g_battle_state.players[side].points--;
            }
        }
        changed = 1;
    }
    if (D_00486652 & 0x80) {
        if (g_pad_held & 0x800) {
            if (g_battle_state.players[side].pointsBound > 10) {
                g_battle_state.players[side].pointsBound -= 10;
            } else {
                g_battle_state.players[side].pointsBound = 0;
            }
        } else {
            if (g_battle_state.players[side].points > 10) {
                g_battle_state.players[side].points -= 10;
            } else {
                g_battle_state.players[side].points = 0;
            }
        }
        changed = 1;
    }
    if (g_battle_state.players[side].points > g_battle_state.players[side].pointsBound) {
        g_battle_state.players[side].points = g_battle_state.players[side].pointsBound;
    }
    if (g_battle_state.players[side].pointsBound < g_battle_state.players[side].points) {
        g_battle_state.players[side].pointsBound = g_battle_state.players[side].points;
    }
    if (changed) {
        BattleObj *obj = g_battle_mgr->objs[15];
        battle_obj_load_msg(obj);
        obj->flags |= 2;
        g_script_data.pos += 4;
        return 0x81;
    }
    return 0x80;
}

s32 script_op_nop_424320_3(void) {
    return 1;
}

s32 script_op_nop_424320_4(void) {
    return 1;
}

/* Script opcode: resets the item id g_item_pick_id that script_op_item_pick steps; returns 0x81. */
s32 script_op_item_pick_reset(void) {
    g_item_pick_id = 0;
    return 0x81;
}

#ifdef NON_MATCHING
/* Script opcode (debug item picker): with the 0x4000 button, puts the picked item id g_item_pick_id in
 * the first free item record and jumps by the signed halfword op[0..1]; with 0x2000 just jumps;
 * otherwise the pad steps the id through 0..0x114 (wrapping) and waits. */
s32 script_op_item_pick(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 id = g_item_pick_id;
    s32 i;

    if (D_00486652 & 0x4000) {
        for (i = 0; i < 50; i++) {
            if (!g_battle_state.items[i].present) {
                g_battle_state.items[i].present = 1;
                g_battle_state.items[i].id = id;
                g_battle_state.items[i].flag1 = 0;
                break;
            }
        }
        g_script_data.pos += (s16)(op[1] << 8 | op[0]);
        return 0x81;
    }
    if (D_00486652 & 0x2000) {
        g_script_data.pos += (s16)(op[1] << 8 | op[0]);
        return 0x81;
    }
    if (D_00486652 & 0x40) {
        id++;
        if (id >= 0x115) {
            id = 0;
        }
    }
    if (D_00486652 & 0x20) {
        id++;
        if (id >= 0x115) {
            id = 0;
        }
    }
    if (D_00486652 & 0x10) {
        id--;
        if (id < 0) {
            id = 0x114;
        }
    }
    if (D_00486652 & 0x80) {
        id--;
        if (id < 0) {
            id = 0x114;
        }
    }
    if (id != g_item_pick_id) {
        g_item_pick_id = id;
        g_script_data.pos += 2;
        return 0x81;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", script_op_item_pick);
#endif

s32 script_op_nop_424320_7(void) {
    return 0x81;
}

/* Script opcode: clears bit 1 of the first byte of all 50 battle item records (g_battle_state
 * 0x2D8, four bytes each). Returns 0x81. */
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", script_op_items_clear_bit1);

/* Script opcode, pad-driven (D_00486652): 0x10 and 0x40 raise and lower the current actor's
 * player's unk14 (0..100) and refresh battle object 0 (returns 0x80); 0x20 and 0x80 step the
 * current actor's element up or down (0..7, wrapping), copy it to the player's element and reload
 * the card of every live board actor (actor_set_card mode 2), then set pos to op[0..1] + 2;
 * 0x2000 sets pos to op[2..3] + 4. Returns 1 after a jump, else 0x80. */
#ifdef NON_MATCHING
extern u8 g_current_actor;
s32 script_op_pad_edit_element(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 side = g_current_actor ? 1 : 0;
    Actor *actor = &g_board_actors[g_current_actor];
    Actor *other;
    s32 i;

    if (D_00486652 & 0x10) {
        if (g_battle_state.players[side].unk14 < 100) {
            g_battle_state.players[side].unk14++;
        }
        battle_obj_load_msg(g_battle_mgr->objs[0]);
        g_battle_mgr->objs[0]->flags |= 2;
    } else if (D_00486652 & 0x40) {
        if (g_battle_state.players[side].unk14 > 0) {
            g_battle_state.players[side].unk14--;
        }
        battle_obj_load_msg(g_battle_mgr->objs[0]);
        g_battle_mgr->objs[0]->flags |= 2;
    } else if (D_00486652 & 0x20) {
        actor->element++;
        actor->element &= 7;
        g_battle_state.players[side].element = actor->element;
        other = g_board_actors;
        for (i = 0; i < 0x20; i++, other++) {
            if (other->flags & 1) {
                actor_set_card(other, g_battle_state.cards[i].word.id, 2);
            }
        }
        g_script_data.pos = (s16)(op[1] << 8 | op[0]);
        g_script_data.pos += 2;
        return 1;
    } else if (D_00486652 & 0x80) {
        if (actor->element != 0) {
            actor->element--;
        } else {
            actor->element = 7;
        }
        g_battle_state.players[side].element = actor->element;
        other = g_board_actors;
        for (i = 0; i < 0x20; i++, other++) {
            if (other->flags & 1) {
                actor_set_card(other, g_battle_state.cards[i].word.id, 2);
            }
        }
        g_script_data.pos = (s16)(op[1] << 8 | op[0]);
        g_script_data.pos += 2;
        return 1;
    } else if (D_00486652 & 0x2000) {
        g_script_data.pos = (s16)(op[3] << 8 | op[2]);
        g_script_data.pos += 4;
        return 1;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", script_op_pad_edit_element);
#endif

s32 script_op_nop_424320_10(void) {
    return 1;
}

s32 script_op_nop_424320_11(void) {
    return 1;
}

s32 script_op_nop_424320_12(void) {
    return 1;
}

s32 script_op_nop_424320_13(void) {
    return 1;
}

#ifdef NON_MATCHING
/* Sets every board cell's byte 4 to 3 and its flag bit 0. */
s32 script_op_cells_mark_all(void) {
    BoardCell *cell = g_board->cells;
    s32 i;

    for (i = 0; i < g_board->grids[g_board->gridIndex]->w * g_board->grids[g_board->gridIndex]->h; i++) {
        cell->threatCount = 3;
        cell->flags |= 1;
        cell++;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", script_op_cells_mark_all);
#endif

extern "C" {
void msg_buf_put_u16(MsgBuf *buf, u16 value);
}

/* Script opcode: rebuilds g_battle_mgr->texts[0] as a row of codes, 0x40 for the chosen value
 * and 8 for the others, for two on/off flags (0x404, 0x402) and two three-way numbers
 * (flag_get_number at 0x427 and 0x429). Returns 1. */
s32 script_op_option_marks_text(void) {
    MsgBuf *text;

    if (g_battle_mgr->texts[0] != NULL) {
        msg_buf_delete(g_battle_mgr->texts[0], 1);
        text = UnkTextBuf_create();
        g_battle_mgr->texts[0] = text;
    } else {
        text = UnkTextBuf_create();
        g_battle_mgr->texts[0] = text;
    }
    if (flag_test(0x404) != 0) {
        msg_buf_put_u16(text, 0x40);
        msg_buf_put_u16(text, 8);
    } else {
        msg_buf_put_u16(text, 8);
        msg_buf_put_u16(text, 0x40);
    }
    if (flag_test(0x402) != 0) {
        msg_buf_put_u16(text, 0x40);
        msg_buf_put_u16(text, 8);
    } else {
        msg_buf_put_u16(text, 8);
        msg_buf_put_u16(text, 0x40);
    }
    switch (flag_get_number(0x427, 2)) {
    case 1:
        msg_buf_put_u16(text, 8);
        msg_buf_put_u16(text, 0x40);
        msg_buf_put_u16(text, 8);
        break;
    case 2:
        msg_buf_put_u16(text, 8);
        msg_buf_put_u16(text, 8);
        msg_buf_put_u16(text, 0x40);
        break;
    default:
        msg_buf_put_u16(text, 0x40);
        msg_buf_put_u16(text, 8);
        msg_buf_put_u16(text, 8);
        break;
    }
    switch (flag_get_number(0x429, 2)) {
    case 1:
        msg_buf_put_u16(text, 8);
        msg_buf_put_u16(text, 0x40);
        msg_buf_put_u16(text, 8);
        break;
    case 2:
        msg_buf_put_u16(text, 8);
        msg_buf_put_u16(text, 8);
        msg_buf_put_u16(text, 0x40);
        break;
    default:
        msg_buf_put_u16(text, 0x40);
        msg_buf_put_u16(text, 8);
        msg_buf_put_u16(text, 8);
        break;
    }
    return 1;
}

s32 script_op_nop_424320_16(void) {
    return 1;
}

/* A test screen for one attack: the pad sets four three-digit numbers (D_00504092-D_00504098, 0-999,
 * wrapping) and four switches (bits 0-3 of D_005040DC) on eight rows; returns 0x80 while it runs.
 * Step 0 (g_script_subop) loads the message window of battle object 0 and writes the numbers
 * (msg_buf_put_digits) and the switches (glyph 0x147 on, 0x146 off).
 * Step 1: up/down (0x10/0x40) move the row (0x0A of g_battle_mgr's 0x150 record, wrapping 0-7); the other pad bits
 * change the row's number or flip its switch; start (8) with nothing changed since the last run
 * jumps by the first offset; otherwise the seven models at D_00504050 + 0x54 are freed, the values
 * are kept in D_0050409A-D_005040A0 and bits 4-7 (the cards script_op_set_attacker_card and
 * script_op_set_target_card use), actors 11 and 12 (D_005002F0, D_00500530) become the attacker
 * and target with the first number (300-599 taken back by 300) and the third as their card ids, and
 * the script jumps by the second offset (0x81). What the second and fourth numbers and the switches
 * mean is not read. */
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", script_op_attack_test_menu);

/* Script opcode: steps over its one operand byte. Returns 1. */
s32 script_op_nop_424320_18(void) {
    g_script_data.pos++;
    return 1;
}

/* Script opcode: waits 60 frames, then picks the live board actor (not 0 or 16) with the lowest
 * level (info byte 5) and gives it experience through actor_add_exp, using the script stack
 * D_0048FD4C; with none found it sets every live actor's level to 1. Read from m2c only. */
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", script_op_424320_19);

/* Script opcode: edits three values of player 0 with the pad (docs/game-engine.md, "Pad-driven
 * value setters"), copying each to player 1; returns 1 once 0x4000 is pressed. */
s32 script_op_pad_edit_player(void) {
    s32 step = 1;
    BattleObj *obj = g_battle_mgr->objs[0];
    WindowMenu *side = g_battle_mgr->menus[0];

    if (g_pad_held & 0x800) {
        step = 10;
    } else if (g_pad_held & 0x400) {
        step = 100;
    }
    if (D_00486652 & 0x4000) {
        return 1;
    }
    if (D_00486652 & 0x40) {
        if (side->cursor < 2) {
            side->cursor = side->cursor + 1;
        } else {
            side->cursor = 0;
        }
        side->chosen = side->cursor;
        obj->flags |= 4;
    } else if (D_00486652 & 0x10) {
        if (side->cursor > 0) {
            side->cursor = side->cursor - 1;
        } else {
            side->cursor = 2;
        }
        side->chosen = side->cursor;
        obj->flags |= 4;
    } else if (D_00486652 & 0x20) {
        switch (side->cursor) {
        case 0:
            g_battle_state.players[0].cardLimit += (step & 0xFF);
            if (g_battle_state.players[0].cardLimit > 15) {
                g_battle_state.players[0].cardLimit = 15;
            }
            g_battle_state.players[1].cardLimit = g_battle_state.players[0].cardLimit;
            break;
        case 1:
            g_battle_state.players[0].pointsBound += (step & 0xFFFF);
            if (g_battle_state.players[0].pointsBound > 999) {
                g_battle_state.players[0].pointsBound = 999;
            }
            g_battle_state.players[1].pointsBound = g_battle_state.players[0].pointsBound;
            break;
        case 2:
            g_battle_state.players[0].valueLimit += (step & 0xFFFF);
            if (g_battle_state.players[0].valueLimit > 999) {
                g_battle_state.players[0].valueLimit = 15;
            }
            g_battle_state.players[1].valueLimit = g_battle_state.players[0].valueLimit;
            break;
        }
        battle_obj_load_msg(obj);
        obj->flags |= 2;
    } else if (D_00486652 & 0x80) {
        switch (side->cursor) {
        case 0:
            if (g_battle_state.players[0].cardLimit >= step) {
                g_battle_state.players[0].cardLimit -= (step & 0xFF);
            } else {
                g_battle_state.players[0].cardLimit = 0;
            }
            g_battle_state.players[1].cardLimit = g_battle_state.players[0].cardLimit;
            break;
        case 1:
            if (g_battle_state.players[0].pointsBound >= step) {
                g_battle_state.players[0].pointsBound -= (step & 0xFFFF);
            } else {
                g_battle_state.players[0].pointsBound = 0;
            }
            g_battle_state.players[1].pointsBound = g_battle_state.players[0].pointsBound;
            break;
        case 2:
            if (g_battle_state.players[0].valueLimit >= step) {
                g_battle_state.players[0].valueLimit -= (step & 0xFFFF);
            } else {
                g_battle_state.players[0].valueLimit = 0;
            }
            g_battle_state.players[1].valueLimit = g_battle_state.players[0].valueLimit;
            break;
        }
        battle_obj_load_msg(obj);
        obj->flags |= 2;
    }
    return 0x80;
}

/* Script opcode: stores the operand byte in g_battle_state.vars.unk146. Returns 1. */
s32 script_op_424320_21(void) {
    g_battle_state.vars.unk146 = g_script_data.code[g_script_data.pos];
    g_script_data.pos++;
    return 1;
}

/* Script opcode: makes D_005002F0 (g_board_actors[11]) the attacker with card D_0050409A at level 1
 * (the card script_op_attack_test_menu picks), its value from actor_element_variant_id in register 1. Returns 1. */
#ifdef NON_MATCHING
s32 script_op_set_attacker_card(void) {
    Actor *actor = &D_005002F0;
    BattleCardWord *word = &g_battle_state.cards[11].word;

    g_script_data.regs[0].w = 1;
    word->level = 1;
    g_battle_state.cards[11].exp = 0;
    word->id = D_0050409A;
    actor->info->level = 1;
    actor->info->exp = 0;
    actor->info->owner = 0;
    actor_set_card(actor, D_0050409A, 1);
    g_script_data.regs[1].w = actor_element_variant_id(actor, actor->info->id);
    g_attack.attacker = actor;
    g_script_data.regs[2].w = 0;
    g_actor_selection.current = 0xB;
    g_board_marker.pos.y += 10.0f;
    g_board_marker.cell.z++;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", script_op_set_attacker_card);
#endif

/* Script opcode: the same for the target, D_00500530 (g_board_actors[12]) with card D_0050409E.
 * Returns 1. */
#ifdef NON_MATCHING
s32 script_op_set_target_card(void) {
    Actor *actor = &D_00500530;
    BattleCardWord *word = &g_battle_state.cards[12].word;

    g_script_data.regs[0].w = 1;
    word->level = 1;
    g_battle_state.cards[12].exp = 0;
    word->id = D_0050409E;
    actor->info->level = 1;
    actor->info->exp = 0;
    actor->info->owner = 0;
    actor_set_card(actor, D_0050409E, 1);
    g_script_data.regs[1].w = actor_element_variant_id(actor, actor->info->id);
    g_attack.target = actor;
    g_script_data.regs[2].w = 0;
    g_actor_selection.current = 0xC;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", script_op_set_target_card);
#endif

s32 script_op_nop_424320_24(void) {
    return 1;
}

/* Script opcode: while game flag 0x4DD is set, returns from a called script (pops g_script_data's
 * code stack and restarts at position 0), or starts script 2 when the stack is empty. Returns 1. */
s32 script_op_return(void) {
    if (flag_test(0x4DD)) {
        if (g_script_data.depth == 0) {
            script_start(2);
        } else {
            g_script_data.pos = 0;
            g_script_data.code = g_script_data.stack[--g_script_data.depth];
        }
        return 1;
    }
    return 1;
}

extern "C" {
extern u8 g_current_actor;
extern u16 D_00505218;
extern Actor D_004FEC70[];
}

/* Script opcode: the pad steps the card id D_00505218 down (0x10) or up (0x40) through 0..0x118
 * on the actor D_004FEC70 (actor_set_card, mode 1), repeating while the card's D_0041AB90 record
 * has a zero type (the leader card 0x115 takes a record by level, Actor_cardRecordId); then sets
 * g_current_actor to 1, sets the card once more and returns 0x81. */
#ifdef NON_MATCHING
s32 script_op_pad_pick_card(void) {
    Actor *actor = D_004FEC70;

    if (D_00486652 & 0x10) {
        if (D_00505218 > 0) {
            D_00505218--;
        } else {
            D_00505218 = 0x118;
        }
        actor_set_card(D_004FEC70, D_00505218, 1);
        while (D_0041AB90[Actor_cardRecordId(actor)].type == 0) {
            if (D_00505218 > 0) {
                D_00505218--;
            } else {
                D_00505218 = 0x118;
            }
            actor_set_card(D_004FEC70, D_00505218, 1);
        }
    }
    if (D_00486652 & 0x40) {
        if (D_00505218 < 0x118) {
            D_00505218++;
        } else {
            D_00505218 = 0;
        }
        actor_set_card(D_004FEC70, D_00505218, 1);
        while (D_0041AB90[Actor_cardRecordId(actor)].type == 0) {
            if (D_00505218 < 0x118) {
                D_00505218++;
            } else {
                D_00505218 = 0;
            }
            actor_set_card(D_004FEC70, D_00505218, 1);
        }
    }
    g_current_actor = 1;
    actor_set_card(D_004FEC70, D_00505218, 1);
    return 0x81;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", script_op_pad_pick_card);
#endif

/* Picks the sub-script battle_side_start_script starts for a side, from the attack state, the turn, game
 * flags, battle_strength_share's strength share and rand_n; returns through its pointer arguments. The
 * rules are not read yet. */
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", battle_pick_side_script);

/* The player record's byte at 0x1C as battle_player_timer_update reads it: two flags and a 6-bit level. */
typedef struct UnkPlayerLevel {
    u8 on : 1;
    u8 full : 1;
    u8 level : 6;
} UnkPlayerLevel;

/* A 14-byte record of g_player_char_data (game_38C400's PlayerCharData): a time at 0x9 and three
 * limits from 0xA. */
typedef struct PlayerCharData {
    /* 0x0 */ char pad0[9];
    /* 0x9 */ u8 time;
    /* 0xA */ u8 limits[3];
    /* 0xD */ char padD;
} PlayerCharData;

extern "C" {
extern PlayerCharData g_player_char_data[];
}
/* Runs the turn timer of the player whose turn it is (docs/game-engine.md, the player record):
 * counts the float at 0x18 up by the frame time and, at each period from g_player_char_data, raises the
 * count at 0x15 up to its limit, then sets bit 1 of 0x1C. */
#ifdef NON_MATCHING
void battle_player_timer_update(void) {
    u8 side = g_battle_state.vars.side;
    s32 i;
    UnkPlayerLevel *bits;
    PlayerCharData *rec;

    if (flag_test(0x42D) == 0) {
        if (flag_get_number(0x445, 2) == 2) {
            return;
        }
        i = side;
        if (i < 2) {
            bits = (UnkPlayerLevel *)&g_battle_state.players[i].bits1C;
            if (bits->on) {
                rec = &g_player_char_data[g_battle_state.players[1 - i].character];
                g_battle_state.players[i].turnTimer += g_frame_time;
                if (g_battle_state.players[i].turnTimer > (f32)(rec->time * 60)) {
                    g_battle_state.players[i].turnTimer = 0.0f;
                    if (g_battle_state.players[i].unk15 < 0xFF) {
                        if ((u8)bits->level < 3) {
                            if (g_battle_state.players[i].unk15 < rec->limits[(u8)bits->level]) {
                                g_battle_state.players[i].unk15++;
                            }
                            if (g_battle_state.players[i].unk15 >= rec->limits[bits->level]) {
                                bits->full = 1;
                            }
                        }
                    }
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", battle_player_timer_update);
#endif

/* A per-frame step of the battle manager: with flag 0x4B4 it toggles flag 0x4B6 and plays one of
 * sounds 0x26-0x29 (by the top bits of D_00493372) every other frame, slides battle object 1 in
 * or out by bit 4 of D_00505222, then runs func_0039FDD0 and the turn timer. */
void battle_mgr_update_turn(void) {
    BattleObj *obj = g_battle_mgr->objs[1];

    if (g_settings.bit1 == 0 && flag_test(0x4B4) != 0) {
        if (flag_test(0x4B6) != 0) {
            flag_clear(0x4B6);
        } else {
            flag_set(0x4B6);
            switch (D_00493372.top) {
            case 1:
                snd_channel_play_scaled(0x27, 0x40, 0, 120.0f);
                break;
            case 2:
                snd_channel_play_scaled(0x28, 0x40, 0, 120.0f);
                break;
            case 3:
                snd_channel_play_scaled(0x29, 0x40, 0, 120.0f);
                break;
            case 0:
            default:
                snd_channel_play_scaled(0x26, 0x40, 0, 120.0f);
                break;
            }
        }
    }
    if (g_board->cameraMode == 13) {
        D_00505221.b22.bit4 = 0;
        D_00505221.b21.bit3 = 0;
        flag_set(0x483);
    }
    switch (D_00505221.b22.count) {
    case 0:
        if (D_00505221.b22.bit4) {
            if (obj != NULL) {
                if (g_battle_state.vars.side != 0) {
                    battle_obj_move_to(obj, 0x100, 0x10, 0x10, 0);
                } else {
                    battle_obj_move_to(obj, 0, 0x10, 0x10, 0);
                }
            }
            D_00505221.b22.count = D_00505221.b22.count + 1;
        }
        break;
    case 1:
        if (!D_00505221.b22.bit4) {
            if (obj != NULL) {
                if (g_battle_state.vars.side != 0) {
                    battle_obj_move_to(obj, 0x100, -0x80, 0x10, 0);
                } else {
                    battle_obj_move_to(obj, 0, -0x80, 0x10, 0);
                }
            }
            D_00505221.b22.count = 0;
        }
        break;
    default:
        D_00505221.b22.count = 0;
        break;
    }
    func_0039FDD0();
    battle_player_timer_update();
}

/* Clears the low three bits of D_00505221 (the flag 0x457 test is unused). */
void func_0039FDD0(void) {
    flag_test(0x457);
    D_00505221.b21.low = 0;
}

/* Starts sub-script slot `sub` for `side` when it is idle: battle_pick_side_script picks the script; when it
 * finds none, or flag 0x474 is set, the side's battle object is removed instead. Returns 0. */
s32 battle_side_start_script(UnkSubScript *sub, s32 side, u8 arg2) {
    if (sub->active != 0) {
        return 0;
    }
    sub->unk00 = -1;
    sub->unk07 = arg2;
    sub->unk15 = 0;
    sub->unk13 = 0;
    sub->bits14.bit7 = 0;
    sub->unk09 = 0xFF;
    sub->unk11 = 0xFF;
    sub->unk0C = 0xFFFF;
    if (battle_pick_side_script(sub->unk07, sub, &sub->unk08, &sub->unk0A, &sub->unk0C)) {
        if (flag_test(0x474)) {
            D_00505221.b21.bit3 = 0;
            D_00505221.b22.bit4 = 0;
            battle_obj_remove(g_battle_mgr, side);
            sub->active = 0;
            return 0;
        }
        sub->active = 1;
        sub->unk04 = 0;
        sub->unk18 = 0;
        sub->unk0E = side;
        sub->unk07 = arg2;
        sub->unk0F = 0;
        sub->unk10 = 0xFF;
        sub->unk11 = 0xFF;
        sub->unk13 = 0xFF;
    } else {
        battle_obj_remove(g_battle_mgr, side);
        sub->active = 0;
    }
    return 0;
}

/* Runs one frame of the side's sub-script slot g_side_sub_script (battle_mgr_update calls it while
 * its active byte 0x06 is set): 2D units from a loaded file, a message line and a voice for the
 * side, step by step (step at 0x04, timer f32 at 0x18); returns 1.
 * 0: slides the side's battle object (slot 0x0E) in (battle_obj_move_to, x 0x140).
 * 1-2: loads file 0x08 (file_load_start(0, 5, id); its range 0-3/4-8/9-12 sets bits 5-7
 *   of D_00493372) and makes three 2D units from it (layer2d_unit_create), ids in set 0x0F.
 * 3: places and colours the units (layer2d_unit_setup, xform_move_to, layer2d_unit_set_color).
 * 4: sets the object's message 0x101, or 0x102 for files from 9 (battle_obj_set_msg).
 * 5: after the timer, queues voice 0x0C (snd_queue_command) and shows message 0x0A of group 0xC
 *   in the window (msg_get, msg_window_set_text), freeing the previous unit set.
 * 6-7: waits for the window page (msg_window_wait_page) and for the voice to end.
 * 8: battle_pick_side_script picks the next line; found, the unit set flips and step 1 runs
 *   again, else 0xA.
 * 0xA-0xC: slides the units and the object out, frees the units, removes the object
 *   (battle_obj_remove), then clears the active byte and the step. */
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", battle_side_script_update);

/* Runs the command list of each used, unfinished entry of g_hit_waits once a frame (called from
 * actor_markers_update_alpha): while the entry's delay (float 0x0C, less g_frame_time a frame) is
 * over it executes commands from the pointer at 0x08 until one sets a delay, and 0xFF marks the
 * entry done (bit 1).
 * 0 n: byte 2 = n (the stack actor id - 0x12D of script_op_hit_waits_run); 2 n: wait n;
 *   3 n: byte 5 = n (a stage id).
 * 1: a random cell of a rectangle (operand bytes 1-4) that board_cell_solid_at accepts and no
 *   live actor holds, at most 51 tries, into bytes 3 and 4.
 * 4: makes a stage entry for id byte 5 (stage_find_id, stage_entry_create) on that cell and
 *   moves it there (xform_move_to); 5 n t: a camera box of +-n and time t in g_camera
 *   (0x190-0x198, 0x1A8, flag 0x100 at 0x14C); 6: a sound (snd_sound_play or
 *   snd_channel_play_scaled).
 * 7-9: the camera: cam_move_target, turning by xform_get_angles/xform_turn_to_angles, and
 *   cam_set_distance.
 * Jumps (s16 offsets): 0xA picks one of a 0xFFFF-ended list with rand_n, 0x80 when no live actor
 *   stands on the cell (else sets bit 2 and goes on), 0x81 always, 0x82 k when board_cell_kind_at
 *   of the cell is k. */
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", hit_waits_update);

#ifdef NON_MATCHING
/* For board_update (game_35A5E0), after hit_waits_update: fades each actor marker entry (flag 0x200000,
 * its actor at 0x17C) out over 30 frames once no animation runs on its track colour, or stops it when
 * already transparent; a marker whose actor has flag 1 (and none of 0x5800) keeps its actor's entry
 * alpha while board flags 1 and 2 are set and 0x10000 is clear. Actors with flag 0x8000 are skipped. */
void actor_markers_update_alpha(void) {
    u8 mode = 0;
    s32 slot;

    if (g_stage != NULL) {
        hit_waits_update();
        if (!(g_board->flags & 1)) {
            mode = 1;
        }
        if (!(g_board->flags & 2)) {
            mode = 1;
        }
        for (slot = 0; slot < 0x100; slot++) {
            StageEntry *entry = g_stage->entryAt(slot);
            if (entry != NULL && (entry->flags & 0x200000)) {
                Actor *actor = &g_board_actors[entry->actor17C];
                u32 flags;
                mode &= ~2;
                flags = actor->flags;
                if (!(flags & 0x8000)) {
                    if (flags & 0x5800) {
                        mode |= 2;
                    }
                    if (mode || !(flags & 1)) {
                        if (!anim_find_in_range((u32)&entry->track->color, (u32)(&entry->track->color + 1))) {
                            ColorRGBA color = entry->track->color;
                            if (color.a > 0) {
                                entry_chain_set_alpha(entry, 0, 30, 0);
                            } else {
                                stage_entry_stop(g_stage, slot);
                            }
                        }
                    } else if (flags & 1) {
                        if (g_board->flags & 0x10000) {
                            if (!anim_find_in_range((u32)&entry->track->color, (u32)(&entry->track->color + 1))) {
                                ColorRGBA color = entry->track->color;
                                if (color.a > 0) {
                                    entry_chain_set_alpha(entry, 0, 30, 0);
                                }
                            }
                        } else {
                            ColorRGBA color = g_stage->entries[actor->entry]->track->color;
                            entry_chain_set_alpha(entry, color.a, 0, 0);
                        }
                    }
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", actor_markers_update_alpha);
#endif

/* Builds the top view's actor squares into *out (counted) and returns 0: an igAttrSet with a blend
 * function (0x40000000 for mode 0, 0x20000000 for mode 1), the texture of g_layer2d unit 0xC4,
 * lighting and depth off; then for each of the 32 board actors with bit 0 of 0x78 set, a 10x10
 * quad (geomattr_create, vtxwriter_put_quad) on its cell (x and z rounded down to tens) at its
 * height, in grey 0x80, an igGeometry with bounding boxes. The quad takes one quarter of the
 * texture: u and v 0.5-1 for actor 0, u 0.5-1 and v 0-0.5 for actor 16 (the first slot of each
 * side), u 0-0.5 and v 0.5-1 for the others. */
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", board_actor_squares_create);

extern "C" {
s32 stage_find_id(Stage *stage, s32 id, s32 start);
void entry_chain_set_color(StageEntry *entry, ColorRGBA *color, s32 frames, s32 arg3);
void board_entry_set_alpha(Board *board, s32 i, s32 alpha, s32 frames, s32 arg4);
void board_highlight_show(Board *board, s32 on);
void actor_set_alpha(Actor *actor, s32 alpha, s32 frames, s32 arg3);
void scene_attrset_add_node(Scene *scene, s32 kind, igObject *object);
s32 actor_can_pay_cost(Actor *actor);
}

/* Enters the view from above (script_op_board_cam_next_view's state 13), read from the m2c draft:
 * - sets flags 0x483 and 0x442 and fades the board entries with entry flag 0x80000
 *   (entry_chain_set_alpha, by their colour's alpha byte);
 * - with flag 0x43E set, recolours the stage entries of id 3 (and of id 4 when battle var
 *   0x146 is 6) through entry_chain_set_color, white then white with alpha 0 over 30;
 * - with battle var 0x146 at 0x31, board_entry_set_alpha on board groups 3, 4 and 8 over 30;
 * - for each live actor, sets 0x155 bits 1-3 to 3 when actor_can_pay_cost and they read 1, and
 *   calls actor_set_alpha(actor, 0, 10, 0);
 * - builds the actor squares of board_actor_squares_create (mode 0 into g_board 0xEC, scene list 0xA; mode 1
 *   into 0xF0, list 9) when missing, sets g_board 0xFD, clears bit 3 of D_00505221 and calls
 *   board_highlight_show with g_settings bits 4 and 5.
 * The actors fade out and the squares on their cells stand in for them. */
#ifdef NON_MATCHING
void board_top_view_enter(void) {
    ColorRGBA color;
    ColorRGBA opaque3;
    ColorRGBA clear3;
    ColorRGBA opaque4;
    ColorRGBA clear4;
    s32 i;
    s32 slot;
    StageEntry *entry;
    Actor *actor;

    flag_set(0x483);
    flag_set(0x442);
    for (i = 0; i < g_board->idCount; i++) {
        slot = g_board->entrySlots[i];
        entry = slot < 0 ? NULL : g_stage->entries[slot];
        if (entry != NULL && (entry->flags & 0x80000)) {
            color = entry->track->color;
            entry_chain_set_alpha(entry, 0x80, (0x80 - color.a) * 15 / 128, 0);
        }
    }
    if (flag_test(0x43E) != 0) {
        opaque3.r = 0xFF;
        opaque3.g = 0xFF;
        opaque3.b = 0xFF;
        opaque3.a = 0xFF;
        for (slot = stage_find_id(g_stage, 3, 0); slot >= 0; slot = stage_find_id(g_stage, 3, slot + 1)) {
            entry_chain_set_color(g_stage->entries[slot], &opaque3, 0, 0);
        }
        clear3.r = 0xFF;
        clear3.g = 0xFF;
        clear3.b = 0xFF;
        clear3.a = 0;
        for (slot = stage_find_id(g_stage, 3, 0); slot >= 0; slot = stage_find_id(g_stage, 3, slot + 1)) {
            entry_chain_set_color(g_stage->entries[slot], &clear3, 30, 0);
        }
        if (g_battle_state.vars.unk146 == 6) {
            opaque4.r = 0xFF;
            opaque4.g = 0xFF;
            opaque4.b = 0xFF;
            opaque4.a = 0xFF;
            for (slot = stage_find_id(g_stage, 4, 0); slot >= 0; slot = stage_find_id(g_stage, 4, slot + 1)) {
                entry_chain_set_color(g_stage->entries[slot], &opaque4, 0, 0);
            }
            clear4.r = 0xFF;
            clear4.g = 0xFF;
            clear4.b = 0xFF;
            clear4.a = 0;
            for (slot = stage_find_id(g_stage, 4, 0); slot >= 0; slot = stage_find_id(g_stage, 4, slot + 1)) {
                entry_chain_set_color(g_stage->entries[slot], &clear4, 30, 0);
            }
        }
    }
    if (g_battle_state.vars.unk146 == 0x31) {
        board_entry_set_alpha(g_board, 3, 0, 30, 0);
        board_entry_set_alpha(g_board, 4, 0, 30, 0);
        board_entry_set_alpha(g_board, 8, 0, 30, 0);
    }
    for (i = 0; i < 32; i++) {
        actor = &g_board_actors[i];
        if (actor->flags & 1) {
            if (actor_can_pay_cost(actor) != 0) {
                switch (actor->fields155.mode) {
                case 1:
                case 2:
                    actor->fields155.mode = 3;
                    break;
                }
            }
            actor_set_alpha(actor, 0, 10, 0);
        }
    }
    g_board->unkF8 = 0;
    g_board->unkFC = 0;
    if (g_board->refEC._ptr == NULL) {
        g_board->refEC = board_actor_squares_create(0);
        scene_attrset_add_node(g_scene, 0xA, g_board->refEC._ptr);
    }
    if (g_board->refF0._ptr == NULL) {
        g_board->refF0 = board_actor_squares_create(1);
        scene_attrset_add_node(g_scene, 9, g_board->refF0._ptr);
    }
    g_board->unkFD = 1;
    D_00505221.b21.bit3 = 0;
    board_highlight_show(g_board, (u8)(g_settings.bit4 & g_settings.bit5));
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", board_top_view_enter);
#endif

/* Leaves the view from above (script_op_board_cam_next_view's state 13 -> 14), undoing
 * board_top_view_enter: clears flags 0x483 and 0x442; with flag 0x43E set, the stage entries of id 3
 * (and of id 4 when battle var 0x146 is 6) go to white with alpha 0 at once, then to opaque white
 * over 30 (entry_chain_set_color); with battle var 0x146 at 0x31, board groups 3, 4 and 8 back to
 * alpha 0x80 over 30; each live actor of the side whose turn it is that can pay its cost
 * (actor_can_pay_cost) gets 0x155 bits 1-3 set to 1; every live actor back to alpha 0x80 over 10;
 * g_board 0xFC set to 0xFF when either actor-square list (0xEC, 0xF0) exists; then
 * board_highlight_show with g_settings bits 4 and 5. */
void board_top_view_leave(void) {
    ColorRGBA clear3;
    ColorRGBA opaque3;
    ColorRGBA clear4;
    ColorRGBA opaque4;
    s32 end;
    s32 i;
    Actor *actor;
    s32 slot;
    Actor *live;

    i = 0;
    end = 16;

    flag_clear(0x483);
    flag_clear(0x442);
    if (flag_test(0x43E) != 0) {
        clear3.r = 0xFF;
        clear3.g = 0xFF;
        clear3.b = 0xFF;
        clear3.a = 0;
        for (slot = stage_find_id(g_stage, 3, 0); slot >= 0; slot = stage_find_id(g_stage, 3, slot + 1)) {
            entry_chain_set_color(g_stage->entries[slot], &clear3, 0, 0);
        }
        opaque3.r = 0xFF;
        opaque3.g = 0xFF;
        opaque3.b = 0xFF;
        opaque3.a = 0xFF;
        for (slot = stage_find_id(g_stage, 3, 0); slot >= 0; slot = stage_find_id(g_stage, 3, slot + 1)) {
            entry_chain_set_color(g_stage->entries[slot], &opaque3, 30, 0);
        }
        if (g_battle_state.vars.unk146 == 6) {
            clear4.r = 0xFF;
            clear4.g = 0xFF;
            clear4.b = 0xFF;
            clear4.a = 0;
            for (slot = stage_find_id(g_stage, 4, 0); slot >= 0; slot = stage_find_id(g_stage, 4, slot + 1)) {
                entry_chain_set_color(g_stage->entries[slot], &clear4, 0, 0);
            }
            opaque4.r = 0xFF;
            opaque4.g = 0xFF;
            opaque4.b = 0xFF;
            opaque4.a = 0xFF;
            for (slot = stage_find_id(g_stage, 4, 0); slot >= 0; slot = stage_find_id(g_stage, 4, slot + 1)) {
                entry_chain_set_color(g_stage->entries[slot], &opaque4, 30, 0);
            }
        }
    }
    if (g_battle_state.vars.unk146 == 0x31) {
        board_entry_set_alpha(g_board, 3, 0x80, 30, 0);
        board_entry_set_alpha(g_board, 4, 0x80, 30, 0);
        board_entry_set_alpha(g_board, 8, 0x80, 30, 0);
    }
    if (g_battle_state.vars.side == 1) {
        i += 16;
        end += 16;
    }
    for (actor = &g_board_actors[i]; i < end; i++, actor++) {
        if ((actor->flags & 1) && actor_can_pay_cost(actor) != 0) {
            actor->fields155.mode = 1;
        }
    }
    for (live = g_board_actors, i = 0; i < 32; i++, live++) {
        if (live->flags & 1) {
            actor_set_alpha(live, 0x80, 10, 0);
        }
    }
    if (g_board->refEC._ptr != NULL) {
        g_board->unkFC = 0xFF;
    }
    if (g_board->refF0._ptr != NULL) {
        g_board->unkFC = 0xFF;
    }
    board_highlight_show(g_board, (u8)(g_settings.bit4 & g_settings.bit5));
}

#ifdef NON_MATCHING
/* Builds a hit area: clears it, stores the arguments (value and maxValue both arg3) and sets flag 0x100
 * on every board cell of its rectangle. Returns the area. */
HitArea *hit_area_build(HitArea *item, u8 arg1, u8 arg2, s16 arg3, u8 arg4, u8 arg5, u8 arg6,
                              u8 arg7, u16 arg8, u8 arg9) {
    s32 x;
    s32 y;

    memset(item, 0, 0x18);
    item->id = arg1;
    item->entrySlot = arg2;
    item->value = arg3;
    item->maxValue = arg3;
    item->left = arg4;
    item->top = arg5;
    item->right = arg6;
    item->bottom = arg7;
    item->unk02 = 0xFF;
    item->cellId = arg8;
    item->cellHeight = arg9;
    for (y = item->top; y <= item->bottom; y++) {
        for (x = item->left; x <= item->right; x++) {
            g_board->cells[x + y * g_board->grids[g_board->gridIndex]->w].flags |= 0x100;
        }
    }
    return item;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", hit_area_build);
#endif

/* The hit area's deleting destructor: clears flags 0x120 of the board cells of its rectangle and
 * gives them cellId (and cellHeight when not negative), rebuilds the board highlight when bit 4
 * of g_settings is set, then frees the area when flags > 0. */
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", hit_area_delete);

/* True when (x, y) lies inside the rectangle, edges included. */
#ifdef NON_MATCHING
s32 byte_rect_contains(UnkByteRect *rect, s32 x, s32 y) {
    if (x < rect->left) {
        return 0;
    }
    if (rect->right < x || y < rect->top || rect->bottom < y) {
        return 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", byte_rect_contains);
#endif

/* Loads hit area `area` into the stand-in actor D_00502DB0 (g_board_actors[30]): resets it, gives
 * it the area's value as hit points and keeps maxValue (at least 0) in its 0x13E. */
#ifdef NON_MATCHING
void hit_area_load_actor(HitArea *area) {
    Actor *actor = &D_00502DB0;
    s32 value;

    actor_reset(actor);
    actor->info->hp = area->value;
    value = area->maxValue;
    if (value > 0) {
        actor->unk13E = value;
    } else {
        actor->unk13E = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", hit_area_load_actor);
#endif

/* Stores the stand-in actor's hit points (D_00502EE0, the info of g_board_actors[30]) back in the
 * hit area. */
void hit_area_store_actor(HitArea *area) {
    area->value = D_00502EE0->hp;
}

/* Clears a new 0x108-byte hit area list (script_op_hit_areas_init) and returns it. */
HitAreaList *hit_area_list_clear(HitAreaList *list) {
    memset(list, 0, 0x108);
    return list;
}

/* The hit area list's deleting destructor written out: deletes the 64 areas (hit_area_delete), then
 * the list when flags > 0. Returns the list. */
HitAreaList *hit_area_list_delete(HitAreaList *list, s16 flags) {
    s32 i;

    if (list != NULL) {
        for (i = 0; i < 64; i++) {
            if (list->items[i] != NULL) {
                hit_area_delete(list->items[i], 1);
            }
        }
        if (flags > 0) {
            operator delete(list);
        }
    }
    return list;
}

/* Adds a new hit area to the list: allocates it, builds it with hit_area_build and puts it in the
 * first empty slot. */
extern "C" void hit_area_list_add(HitAreaList *list, u8 arg1, u8 arg2, s16 arg3, u8 arg4, u8 arg5, u8 arg6,
                              u8 arg7, u16 arg8, u8 arg9) {
    HitArea *item;
    s32 i;

    item = (HitArea *)__nw__FUi(0x18);
    if (item != NULL) {
        item = hit_area_build(item, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    for (i = 0; i < 64; i++) {
        if (list->items[i] == NULL) {
            list->items[i] = item;
            list->count++;
            break;
        }
    }
}

/* Gives a free hit area with this id (no script yet) the value arg2 and the script: the only one,
 * or a random one when there are several (the generator first stepped D_00493378 times). */
void hit_area_list_assign(HitAreaList *list, s32 id, u8 arg2, u8 *script) {
    HitArea *item;
    HitArea *p;
    s32 sel;
    s32 count;
    s32 i;
    s32 n;

    sel = 0;
    count = 0;
    for (i = 0; i < 64; i++) {
        p = list->items[i];
        if (p != NULL && (u8)id == p->id && p->script == NULL) {
            item = p;
            count++;
        }
    }
    if (count == 1) {
        item->unk02 = arg2;
        item->script = script;
    } else if (count > 1) {
        n = D_00493378;
        while (n-- != 0) {
            rand_n(100);
        }
        count = rand_n(count);
        for (i = 0; i < count; i++) {
            hit_area_list_find_next(list, id, &sel);
            if (list->items[sel]->script != NULL) {
                i--;
            }
        }
        item = list->items[sel];
        item->unk02 = arg2;
        item->script = script;
    }
}

#ifdef NON_MATCHING
/* Finds the next hit area after *out with this id: stores its index in *out and
 * returns 1, else 0. */
s32 hit_area_list_find_next(HitAreaList *list, s32 id, s32 *out) {
    s32 i;

    for (i = *out + 1; i < 64; i++) {
        if (list->items[i] != NULL && list->items[i]->id == (u8)id) {
            *out = i;
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", hit_area_list_find_next);
#endif

/* Finds the first hit area of `list` (64 pointers) whose byte 0x01 (not the id at 0x00 that
 * hit_area_list_find_next compares) is `id`: stores its index in *out and returns 1, or returns 0.
 * Unlike hit_area_list_find_next it reads every slot without a NULL test. */
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", hit_area_list_find_key);

/* Returns the index of the first hit area of `list` (64 pointers) whose rectangle (bytes
 * 0x10-0x13) holds a board cell with flag 0x10, else -1. */
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", hit_area_list_find_flagged);

/* Sets up a hit grid: the rectangle, the count in both values, the cells and hit cleared.
 * Returns the area. */
HitGrid *hit_area_init(HitGrid *area, s16 left, s16 top, s16 right, s16 bottom, u16 count) {
    area->left = left;
    area->top = top;
    area->right = right;
    area->bottom = bottom;
    area->values[0] = count;
    area->values[1] = count;
    memset(area->cells, 0, 0x24);
    area->hit = 0;
    return area;
}

/* A deleting destructor with nothing to tear down: frees obj when flags > 0 and returns it. */
extern "C" void *func_003A5010(void *obj, s32 flags) {
    if (obj) {
        if ((s16)flags > 0) {
            __dl__FPv(obj);
        }
    }
    return obj;
}

/* Clears the grid's hit flag and, when (x, y) lies strictly inside its rectangle, passes the point on
 * to hit_grid_flood with the board's cells. */
void hit_grid_test_point(HitGrid *area, s32 x, s32 y) {
    area->hit = 0;
    if (area->left < x && x < area->right && area->top < y && y < area->bottom) {
        hit_grid_flood(area, x, y, 1, g_board->cells);
    }
}

/* Walks the hit grid from (x, y) to its four neighbours while depth >= 0, inside the grid's rectangle
 * only. At every depth but 1 a cell with a board actor on it (pos / 10) ends that branch; otherwise
 * the cell is toggled through hit_grid_cell_highlight, its board cell in cells is copied from the
 * grid its cell id names, and the grid's hit flag is set (from hit_grid_test_point, depth 1). */
#ifdef NON_MATCHING
extern "C" void hit_grid_cell_highlight(HitGrid *area, s32 x, s32 y);
void hit_grid_flood(HitGrid *area, s32 x, s32 y, s32 depth, BoardCell *cells) {
    if (depth >= 0 && x >= area->left + 1 && x <= area->right - 1 && y >= area->top + 1 && y <= area->bottom - 1) {
        if (depth != 1) {
            s32 i;
            s32 w = g_board->grids[0]->w;

            for (i = 0; i < 32; i++) {
                if ((g_board_actors[i].flags & 1) && x == (s32)(g_board_actors[i].cur.pos.x / 10.0f) &&
                    y == (s32)(g_board_actors[i].cur.pos.z / 10.0f)) {
                    return;
                }
            }
            hit_grid_cell_highlight(area, x, y);
            {
                BoardCell *dst = &cells[x + y * w];
                BoardGrid *grid = g_board->grids[area->cells[x + (y - 3) * 6 - 2]];
                BoardCell *src = &grid->cells[x + y * grid->w];

                dst->id = src->id;
                dst->flags = src->flags;
                dst->threatCount = src->threatCount;
                dst->threatActor = src->threatActor;
                dst->threatDamage = src->threatDamage;
                dst->unk08 = src->unk08;
                dst->unk0A = src->unk0A;
                dst->height = src->height;
                dst->unk0D = src->unk0D;
                dst->bits = src->bits;
            }
            area->hit = 1;
        }
        hit_grid_flood(area, x + 1, y, depth - 1, cells);
        hit_grid_flood(area, x - 1, y, depth - 1, cells);
        hit_grid_flood(area, x, y + 1, depth - 1, cells);
        hit_grid_flood(area, x, y - 1, depth - 1, cells);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", hit_grid_flood);
#endif


#ifdef NON_MATCHING
/* The ids of the hit grid's six-by-six cells (hit_grid_cell_highlight copies it to the stack). */
typedef struct UnkHitCellIds {
    u8 ids[0x24];
} UnkHitCellIds;
extern "C" {
extern const UnkHitCellIds D_00424390;
s32 entry_link_flags(void *link);
StageEntry *entry_link_next(void *link);
void entry_chain_track_setup(StageEntry *entry, s32 arg1, s32 arg2, f32 r, f32 g, f32 b, f32 a);
void entry_chain_set_speed(StageEntry *entry, f32 speed);
}
/* Tints a stage entry's link (when it has the 2 flag) and its track. */
static inline void func_003A5350_tint(StageEntry *entry, f32 r, f32 g) {
    if (entry_link_next(entry->unk120) != NULL && (entry_link_flags(entry_link_next(entry->unk120)->unk120) & 2)) {
        entry_chain_track_setup(entry_link_next(entry->unk120), 0, 1, r, g, g, 0.0f);
    }
    if (entry->track != NULL) {
        entry->track->setup(0, 1, r, g, g, 0.0f);
    }
}
/* Toggles the hit area's cell at column x, row y (from 3, six to a row, from 2): the stage entry
 * of the cell's id is highlighted (on) or dimmed (off), with its link and track, and both
 * play at speed 1. */
extern "C" void hit_grid_cell_highlight(HitGrid *area, s32 x, s32 y) {
    s32 i = x + (y - 3) * 6 - 2;
    UnkHitCellIds cells = D_00424390;


    StageEntry *entry = g_board->entrySlots[cells.ids[i]] < 0 ? NULL : g_stage->entries[g_board->entrySlots[cells.ids[i]]];

    if (area->cells[i]) {
        func_003A5350_tint(entry, 42.0f, 80.0f);
    } else {
        func_003A5350_tint(entry, 0.0f, 40.0f);
    }
    if (entry_link_next(entry->unk120) != NULL && (entry_link_flags(entry_link_next(entry->unk120)->unk120) & 2)) {
        entry_chain_set_speed(entry_link_next(entry->unk120), 1.0f);
    }
    entry->track->setSpeed(1.0f);
    area->cells[i] ^= 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", hit_grid_cell_highlight);
#endif

/* Calls the step of jtbl_004243C0 picked by g_script_subop and returns its result. */
s32 func_003A55B0(void) {
    return jtbl_004243C0[g_script_data.args[0]]();
}

/* Step 0 of func_003A55B0's table: sets the stage entry kept at g_board 0xC8 (unkC8) from
 * op[1], or with op[2] 0 stops it (stage_entry_stop) and sets 0xC8 to -1; 3 bytes, returns 1 when
 * done and 0x80 while waiting.
 * - step 0: creates entry 0x1A0000 | op[1] with bits 0x60000000 (stage_entry_create) into 0xC8;
 * - step 1: once its scene is built (scene_is_built), turns depth writes off in its igAttrSet
 *   (attrlist_add_depth_write_state) and sets its clip (actor_set_clip); on stage 0x31 (battle var
 *   0x146) also clips six of the board's entrySlots (items 0, 1, 6, 7, 10 and 11)
 *   and fades them to alpha 0 over 20 frames (entry_chain_set_alpha). */
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", script_op_board_stage_entry_set);

/* Step 1 of func_003A55B0's table: switches between the board and the stage entry
 * (g_board 0xC8, made by script_op_board_stage_entry_set) by op[0], fading over op[2] frames;
 * 3 bytes, returns 1.
 * - 1: saves the board's colours (board_save_colors), puts the entry at g_current_actor
 *   (xform_move_to), shows it and starts its tracks (entry_chain_track_setup), fades it in and
 *   the board out (entry_chain_set_alpha, board_set_alpha), sets the camera's near plane to 1.0
 *   (camera_node_set_near), scene_traversal_set_mode2, clips the entry and sets g_board bit 0x10000;
 * - 2: scene traversal modes 1 and 0, hides the board's own entry (entrySlot) and the idCount
 *   entries of entrySlots, keeping in D_005055C8 which were shown (entry byte 0xFE);
 * - 0: shows those entries again, fades the stage entry out and the board in, near plane 6.0,
 *   board_restore_colors and clears bit 0x10000. */
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", script_op_board_stage_entry_switch);

/* Script opcode: puts the board marker entries[0] and [1] on actor op[0] (an actor code)
 * at once. Returns 1. */
s32 script_op_markers_to_actor(void) {
    s32 index = actor_resolve_code(g_script_data.code[g_script_data.pos], 0);
    Actor *actor = &g_board_actors[index];

    if (g_board_marker.entries[0] != NULL) {
        xform_move_to(g_board_marker.entries[0], actor, 0, 0);
    }
    if (g_board_marker.entries[1] != NULL) {
        xform_move_to(g_board_marker.entries[1], actor, 0, 0);
    }
    g_script_data.pos++;
    return 1;
}

/* Script opcode: puts the stage entry g_board->unkC8 names on actor op[1] (an actor code) at once.
 * Returns 1. */
s32 script_op_board_entry_to_actor(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 index = actor_resolve_code(op[1], 0);
    xform_move_to(g_stage->entries[g_board->unkC8], &g_board_actors[index], 0, 0);
    g_script_data.pos += 2;
    return 1;
}

extern "C" {
s32 stage_entry_create(Stage *stage, s32 slot, s32 owner, s32 arg3, s32 arg4, s32 arg5, u32 flags);
u32 scene_is_built(StageEntry *entry);
s32 actor_set_clip(StageEntry *entry, s32 arg1);
void func_00338EA0(StageEntry *entry, s32 arg1);
s32 entry_link_flags(void *link);
StageEntry *entry_link_next(void *link);
void entry_chain_track_setup(StageEntry *entry, s32 arg1, s32 arg2, f32 r, f32 g, f32 b, f32 a);
s32 func_002AE8B0(StageEntry *entry, s32 arg1);
s32 stage_entry_stop(Stage *stage, s32 slot);
}
#ifdef NON_MATCHING
/* Script opcode: with op[0] set, creates a stage entry for the clip of the entry g_board_marker into
 * slot g_board_marker.slots[op[1]] (step 0) and once it is ready (step 1) shows it with its link and track
 * reset; with op[0] clear, hides and frees that entry and clears the slot. */
s32 script_op_marker_clip_show(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    Clip *clip = &g_stage->clips[g_board_marker.entries[0]->clip];
    StageEntry *entry;

    if (op[0]) {
        switch (g_script_data.step) {
        case 0:
            g_board_marker.slots[op[1]] = stage_entry_create(g_stage, -1, clip->owner, -2, 0, 0, 0);
            g_script_data.step++;
        case 1:
            entry = g_stage->entries[g_board_marker.slots[op[1]]];
            if (scene_is_built(entry)) {
                actor_set_clip(entry, 2);
                func_00338EA0(entry, 1);
                if (entry_link_next(entry->unk120) != NULL && (entry_link_flags(entry_link_next(entry->unk120)->unk120) & 2)) {
                    entry_chain_track_setup(entry_link_next(entry->unk120), 0, 0, 0.0f, 0.0f, -1.0f, 0.0f);
                }
                if (entry->track != NULL) {
                    entry->track->setup(0, 0, 0.0f, 0.0f, -1.0f, 0.0f);
                }
                func_002AE8B0(entry, 1);
                g_script_data.pos += 2;
                return 1;
            }
        }
        return 0x80;
    }
    func_002AE8B0(g_stage->entries[g_board_marker.slots[op[1]]], 0);
    stage_entry_stop(g_stage, g_board_marker.slots[op[1]]);
    g_board_marker.slots[op[1]] = -1;
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_39B9F0", script_op_marker_clip_show);
#endif

