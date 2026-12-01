#include "common.h"
#include "game/pad.h"
#include "game/random.h"
#include "game/scene.h"
#include "game/sound.h"
#include <string.h>
#include "game/scenegraph.h"
#include "game/options.h"
#include "game/shop.h"
#include "game/script.h"
#include "game/actor.h"
#include "game/stage.h"
#include "game/battle.h"
#include "game/message.h"
#include "game/anim.h"
#include "game/fogset.h"
#include "game/flags.h"
#include "game/clock.h"
extern "C" {
extern u16 D_00505384;
extern u8 D_00505387;
extern u8 D_0050538E;
s32 script_op_side_script_voice_wait(void);
}

/* Event-script opcode handlers: lists on the battle manager's sides, the shop menus and the
 * script registers (docs/game-engine.md, "Event scripts"). Compiled as C++, so the
 * func_XXXXXXXX names are declared extern "C" below.
 *
 * The unit holds, in order: the side-record helpers that script_op_side calls (list setup,
 * colour, sounds, the three pad cursor movers), the scene fog object FogSet and its colour and
 * range setters, and three sub-opcode tables with their dispatchers: jtbl_004171B0
 * (func_003795D0: side cursor and actor-menu glue, option bits, attack result flags),
 * jtbl_00417480 (script_op_menu: choice and settings menus) and jtbl_004174A0 (func_0037C950:
 * the stage page and entry select, two chance rolls and a shuffled menu). */

/* Two records of 0x54 bytes (one object with the battle state; g_battle_state + 0x8E0, players[0].unk18 on). */
typedef struct UnkScriptTimer {
    /* 0x00 */ s32 value;
    /* 0x04 */ Flags8 bits;
    /* 0x05 */ char pad05[0x4F];
} UnkScriptTimer;

/* A seven-bit chance and the outcome of its roll (g_chance, D_005051D1). */
typedef struct Chance {
    u8 percent : 7;
    u8 failed : 1;
} Chance;

typedef struct FogColor {
    f32 r;
    f32 g;
    f32 b;
    f32 a;
} FogColor;

extern "C" {
extern s32 D_00493378;
}

/* A random number below `range`. */
inline s32 randomBelow(s32 range) {
    return (rand_n(range) + D_00493378) % range;
}

extern "C" {
extern UnkMenuFlags D_00505222;
extern Flags8 D_00505221;
extern u8 D_00505386;
extern char g_side_sub_script[];
extern u8 g_turn_order_page;
extern Chance g_chance[2];
extern Actor g_board_actors[];
extern u8 g_turn_order_tiles[];
extern u8 D_005051C0;
extern u8 D_005051C1;
extern u8 D_005051C2;
extern u8 D_005051C3;
extern u8 D_005051C5;
extern f32 g_turn_order_cpu_timer;
extern u8 D_005051CE;
extern u8 D_005051CF;
extern s32 (*g_battle_screen_ops[])(MsgBuf *, MsgBuf *, u8 *);
extern s32 (*jtbl_004171B0[])(void);
extern s32 (*jtbl_00417480[])(void);
extern s32 (*jtbl_004174A0[])(void);

void anim_set_callback(void *value, void (*callback)(void *, FogSet *), FogSet *arg);
s32 snd_channel_play_scaled(u16 sound, s32 pan, s32 delay, f32 volume);
s32 battle_side_start_script(void *self, u8 a, u8 b);
void battle_obj_set_msg(BattleObj *obj, s32 arg);
s32 script_op_ring_text(MsgBuf *a, MsgBuf *b, s32 arg);
s32 track_check_end(void *track);

void window_menu_setup(u8 side, u8 count, u8 rows, u8 cols, s16 x, s16 y, u8 byte08, u8 byte09, u8 clear);
s32 script_op_side_sync_menu(void);
s32 script_op_turn_timer_reset(void);
s32 script_op_actor_menu_skip_flagged(void);
s32 script_op_attack_set_result_flags(void);
s32 script_op_battle_screen(void);
s32 script_op_roll_chances(void);
s32 script_op_turn_order_init(void);
void battle_side_set_color(u8 side, s16 a, s16 b, const UnkBytes4 *color);
void battle_side_set_sound(u8 side, s32 i, s16 v);
void battle_side_play_sound(u8 side, s32 i);
void fogset_set_color(FogSet *fade, const FogColor *color, s32 frames, s32 mode);
void fogset_set_range(FogSet *fade, s32 frames, s32 mode, f32 x, f32 y);
void fogset_range_done(void *value, FogSet *fade);
void fogset_apply(FogSet *fade);
s32 fogset_attach_node(s32 *ref, s32 arg);
s32 fogset_detach_node(s32 *ref);
s32 func_003795D0(void);
s32 script_op_nop_4171B0_0(void);
s32 script_op_side_start_script(void);
s32 script_op_side_wait_script(void);
s32 script_op_4171B0_3(void);
s32 script_op_4171B0_5(void);
s32 script_op_4171B0_6(void);
s32 script_op_side_cursor_to_value(void);
s32 script_op_side_cursor_from_value(void);
s32 script_op_4171B0_14(void);
s32 script_op_4171B0_15(void);
s32 script_op_nop_4171B0_17(void);
s32 script_op_nop_4171B0_18(void);
s32 script_op_menu(void);
s32 script_op_ring_set_cursor(void);
s32 func_0037C950(void);
s32 script_op_stage_page_to_side(void);
s32 script_op_stage_page_from_side(void);
s32 script_op_stage_page_set(void);
s32 script_op_stage_entry_from_side(void);
s32 script_op_stage_entry_jump(void);
s32 script_op_stage_entry_jump_if_flag(void);
s32 script_op_stage_entry_menu(void);
s32 script_op_stage_entry_set(void);
s32 script_op_stage_page_jump(void);
s32 script_op_turn_order_page_next(void);
s32 script_op_turn_order_page_set(void);
s32 script_op_turn_order_choose(void);
}

/* Per-frame actor step (from actors_update): when the actor has a next clip object (slot and index
 * both 0 or more) other than the one playing (which actor_play_clip_object sets) and its stage
 * entry's track has ended, plays it with actor_play_clip_object (mode 0, range end 3). */
#ifdef NON_MATCHING
void actor_play_next_clip_object(Actor *actor) {
    s32 slot = actor->nextClip.slot;
    if (slot >= 0) {
        s32 index = actor->nextClip.index;
        if (index >= 0 && (actor->clip.slot != slot || actor->clip.index != index)) {
            if (track_check_end(g_stage->entries[actor->entry]->track) != 0) {
                actor_play_clip_object(actor, actor->nextClip.slot, actor->nextClip.index, 3, 0, 0.0f, -1.0f, 0.0f, -1.0f);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", actor_play_next_clip_object);
#endif

/* Sets up the list on side record `side` (optionally cleared first): the entry count, the
 * entries per page (`rows`, 0x04) and the columns, with the page count (0x00) and the rows of a
 * page (0x07) rounded up, the item grid's origin at 0x08/0x09 and its column and row steps at
 * 0x18/0x1A; marks the side's object shown (0x1464-0x1466). */
void window_menu_setup(u8 side, u8 count, u8 rows, u8 cols, s16 x, s16 y, u8 byte08, u8 byte09, u8 clear) {
    BattleObj *obj = g_battle_mgr->objs[side];
    WindowMenu *rec = g_battle_mgr->menus[side];
    if (clear != 0) {
        memset(rec, 0, 0x78);
    }
    rec->unk24 = 0;
    rec->count = count;
    rec->pageSize = rows;
    rec->pageCount = count / rows;
    if (count % rows != 0) {
        rec->pageCount += 1;
    }
    rec->originX = byte08;
    rec->originY = byte09;
    rec->columns = cols;
    rec->pageRows = rows / cols;
    obj->unk1465 = 1;
    obj->unk1466 = 1;
    obj->unk1464 = 1;
    if (rows % cols != 0) {
        rec->pageRows += 1;
    }
    rec->stepX = x;
    rec->stepY = y;
}

/* Clears side record `side` (0x78 bytes) and the byte 0x1464 of its object that
 * window_menu_setup sets. */
void battle_side_clear(u8 side) {
    BattleObj *obj = g_battle_mgr->objs[side];
    memset(g_battle_mgr->menus[side], 0, 0x78);
    obj->unk1464 = 0;
}

/* Stores two 16-bit values at 0x14/0x16 and the four colour bytes at 0x1C of side record
 * `side` (script_op_side_set_color passes them from its operands). What 0x14/0x16 mean is open. */
#ifdef NON_MATCHING
void battle_side_set_color(u8 side, s16 a, s16 b, const UnkBytes4 *color) {
    WindowMenu *rec = g_battle_mgr->menus[side];
    rec->unk14 = a;
    rec->unk16 = b;
    memcpy(&rec->unk1C, color, 4);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", battle_side_set_color);
#endif

/* Sets sound `sound` (0xFFFF for none) in slot `slot` of side record `side`'s five sound ids
 * at 0x6C. */
void battle_side_set_sound(u8 side, s32 slot, s16 sound) {
    g_battle_mgr->menus[side]->unk6C[slot] = sound;
}

/* Plays sound slot `slot` of side record `side` unless it is 0xFFFF; script_op_side_list_input plays
 * slot 0 when the list choice is confirmed. */
void battle_side_play_sound(u8 side, s32 slot) {
    u16 sound = g_battle_mgr->menus[side]->unk6C[slot];
    if (sound != 0xFFFF) {
        snd_channel_play_scaled(sound, 0x40, 0, 120.0f);
    }
}

/* battle_side_move_cursor, battle_side_move_cursor_wrap and battle_side_move_cursor_paged move side record `side`'s list cursor
 * (WindowMenu at 0x150: count 0x02, unk04 items in view, `columns` per row, cursor 0x0A, its place in
 * the view 0x0C) by the pad's d-pad bits (0x10 up, 0x20 right, 0x40 down, 0x80 left).
 * script_op_side_list_input picks battle_side_move_cursor_wrap when its button mask has 0x20, battle_side_move_cursor_paged when it has
 * 0x800, else battle_side_move_cursor.
 * This one moves by a row or an item and scrolls the view by a row when the cursor leaves it; it
 * wraps round at the ends only when the side's object (objs[side]) has byte 0x1466 (up and down) or
 * 0x1465 (left and right) set. It stores cursor / unk04 in byte 0x01; on a change it sets the
 * object's flag 4, plays sound slot 2 (0x70) and returns 1, else 0. */
INCLUDE_ASM("asm/nonmatchings/game/game_378090", battle_side_move_cursor);

/* The wrapping layout: up and down move by a row and always wrap round the list (down past the
 * end goes to cursor % columns), left and right wrap inside the row; a one-column list pages by
 * unk04 with left and right instead. The view's first row (`scroll`, 0x0E) follows the cursor, and
 * on a change 0x0C is set again from cursor - scroll and a sound plays (snd_channel_play_scaled). */
INCLUDE_ASM("asm/nonmatchings/game/game_378090", battle_side_move_cursor_wrap);

/* The paged layout: the list is shown in pages of unk04 items, and every move wraps (up from the
 * top row to the column's last item, down past the end to the top, left from the first column to
 * the row's end, right from the row's end to its start). After the move it stores the page,
 * cursor / unk04, in byte 0x01 and its first item in `scroll`; on a change it sets the object's flag
 * 4, plays sound slot 2 and returns 1, else 0. */
INCLUDE_ASM("asm/nonmatchings/game/game_378090", battle_side_move_cursor_paged);

FogSet::FogSet() {
    fog.instantiate(NULL);
    fog->_mode = IG_GFX_FOG_MODE_LINEAR;
    state.instantiate(NULL);
    set.instantiate(NULL);
    set->_attributes->append(fog._ptr);
    set->_attributes->append(state._ptr);
    state->setEnabled(false);
}

extern "C" {
}

FogSet::~FogSet() {
    state->setEnabled(false);
    fog = NULL;
    state = NULL;
    set = NULL;
}

extern "C" {
void fogset_set_color(FogSet *fade, const FogColor *color, s32 frames, s32 mode);
}

/* Sets the fog colour: at once (kept at 0x0C and copied into the igFogAttr with alpha 1) when
 * `frames` is 0, else animated there over `frames` with anim_value_start (mode `arg3`). */
void fogset_set_color(FogSet *fade, const FogColor *color, s32 frames, s32 mode) {
    FogColor c = *color;
    if (frames == 0) {
        fade->r = c.r;
        fade->g = c.g;
        fade->b = c.b;
        fade->a = c.a;
        fade->fog->_color.set(c.r, c.g, c.b, 1.0f);
    } else {
        anim_value_start(&fade->r, &c, frames, 10, mode);
    }
}

/* Sets the fog's near and far distances: at once (also into the igFogAttr) when `frames` is 0,
 * else animated over `frames`, with fogset_range_done called when the animation ends so that
 * fogset_apply copies the values. */
void fogset_set_range(FogSet *fade, s32 frames, s32 mode, f32 x, f32 y) {
    f32 *anim;
    if (frames == 0) {
        fade->fogNear = x;
        fade->fogFar = y;
        fade->fog->setRange(x, y);
    } else {
        anim = 0;
        if (anim_value_start(&fade->fogNear, &x, frames, 7, mode) != 0) {
            anim = &fade->fogNear;
        }
        if (anim_value_start(&fade->fogFar, &y, frames, 7, mode) != 0) {
            anim = &fade->fogFar;
        }
        if (anim != 0) {
            anim_set_callback(anim, fogset_range_done, fade);
        }
    }
}

/* Animation callback of fogset_set_range: marks the new range pending (flags bit 0). */
void fogset_range_done(void *value, FogSet *fade) {
    fade->flags |= 1;
}

/* Called each frame by game_systems_update: once the fog state is enabled, copies the kept
 * near/far and colour into the igFogAttr and clears the pending bit. */
void fogset_apply(FogSet *fade) {
    if (fade->state->_enabled) {
        fade->fog->setRange(fade->fogNear, fade->fogFar);
        fade->fog->_color.set(fade->r, fade->g, fade->b, 1.0f);
        fade->flags &= ~1;
    }
}

/* Hangs `node` under the fog's attribute set (the FogSet's first word, igGroup::appendChild) and
 * returns the set as the new root, or returns `node` when there is no set (attr_set_cull_to_display_list). */
s32 fogset_attach_node(s32 *ref, s32 node) {
    if (*ref != 0) {
        ((igGroup *)*ref)->appendChild((igNode *)node);
        node = *ref;
    }
    return node;
}

/* Takes the first child back out of the fog's attribute set (igGroup::removeChild) after the
 * traversal of attr_set_cull_to_display_list and returns it (0 when there is no set). */
s32 fogset_detach_node(s32 *ref) {
    s32 v = 0;
    if (*ref != 0) {
        v = **(s32 **)(*(s32 *)(*ref + 0x1C) + 0x10);
        ((igGroup *)*ref)->removeChild((igNode *)v);
    }
    return v;
}

/* Script opcode (its pointer is at 0x004159D0 in the opcode table): runs sub-opcode args[0] of
 * jtbl_004171B0 and returns its result. */
s32 func_003795D0(void) {
    return jtbl_004171B0[g_script_data.args[0]]();
}

/* Does nothing and returns 0x81. */
s32 script_op_nop_4171B0_0(void) {
    return 0x81;
}

/* Unless flag 0x42D is set or game flags 0x445.. read 2, calls battle_side_start_script on g_side_sub_script
 * with the two operand bytes. Returns 0x81. */
s32 script_op_side_start_script(void) {
    if (flag_test(0x42D) != 0 || flag_get_number(0x445, 2) == 2) {
        g_script_data.pos += 2;
        return 0x81;
    } else {
        u8 *op = g_script_data.code + g_script_data.pos;
        battle_side_start_script(g_side_sub_script, op[0], op[1]);
        g_script_data.pos += 2;
        return 0x81;
    }
}

/* Waits (0x80) while the sub-script slot g_side_sub_script that script_op_side_start_script starts is active
 * (D_00505386 is its byte 0x06, UnkSubScript.active in game_39B9F0), then returns 0x81. */
s32 script_op_side_wait_script(void) {
    return D_00505386 != 0 ? 0x80 : 0x81;
}

/* Clears bit 0 of D_00505222 (op[0] 0) or bit 3 of D_00505221 (op[0] 1); what the bits mean is not
 * known yet. */
s32 script_op_4171B0_3(void) {
    switch (g_script_data.code[g_script_data.pos]) {
    case 0:
        D_00505222.bit0 = 0;
        break;
    case 1:
        D_00505221.bit3 = 0;
        break;
    }
    g_script_data.pos += 1;
    return 1;
}

/* Copies side record op[0]'s list state to or from the actor menu g_actor_set.menu by mode
 * op[1]: 0 and 2 load the cursor, count and scroll from the menu (2 also steps the menu index
 * back a row when it is past the end), 1 stores cursor and scroll back, 4 and 5 store and load
 * the cursor through menu.values[2], 6 makes the menu's actor current, 7 recomputes base. */
s32 script_op_side_sync_menu(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    BattleObj *obj = g_battle_mgr->objs[op[0]];
    WindowMenu *s = g_battle_mgr->menus[op[0]];
    s32 mode = op[1];
    if (mode == 0) {
        s->cursor = g_actor_set.menu.index;
        s->count = g_actor_set.menu.count;
        s->scroll = g_actor_set.menu.unk04;
        if (s->cursor < s->scroll) {
            s->chosen = s->cursor + ((s->count + s->columns - 1) / s->columns) * s->columns - s->scroll;
        } else {
            s->chosen = s->cursor - s->scroll;
        }
    } else if (mode == 1) {
        g_actor_set.menu.index = s->cursor;
        g_actor_set.menu.unk04 = s->scroll;
    } else if (mode == 2) {
        s->cursor = g_actor_set.menu.index;
        s->count = g_actor_set.menu.count;
        if (g_actor_set.menu.index >= s->count) {
            g_actor_set.menu.index -= s->columns;
        }
        s->scroll = g_actor_set.menu.unk04;
        obj->unk1466 = 0;
        if (s->cursor < s->scroll) {
            s->chosen = s->cursor + ((s->count + s->columns - 1) / s->columns) * s->columns - s->scroll;
        } else {
            s->chosen = s->cursor - s->scroll;
        }
    } else if (mode == 3) {
        /* nothing here: the game keeps the compare with 3 and branches to the end */
    } else if (mode == 4) {
        g_actor_set.menu.values[2] = s->cursor;
    } else if (mode == 5) {
        s->cursor = g_actor_set.menu.values[2];
        s->chosen = g_actor_set.menu.values[2];
    } else if (mode == 6) {
        g_actor_selection.current = g_menu_list.entries[g_actor_set.menu.index];
    } else if (mode == 7) {
        s16 top = s->cursor;
        s16 first = s->scroll;
        s->chosen = top - first;
    }
    g_script_data.pos += 2;
    return 1;
}

/* Clears (op[0] 0) or sets (1) bit 4 of D_00505222, which makes battle_mgr_update_turn slide battle
 * object 1 out or in; any other operand clears the bit and resets the slide state (count) at once. */
#ifdef NON_MATCHING
s32 script_op_4171B0_5(void) {
    s32 op = g_script_data.code[g_script_data.pos];
    if (op == 0) {
        D_00505222.bit4 = 0;
    } else if (op == 1) {
        D_00505222.bit4 = 1;
    } else {
        D_00505222.bit4 = 0;
        D_00505222.count = 0;
    }
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_4171B0_5);
#endif

/* Clears bit 5 of D_00505222 when op[0] is 0; other operands only skip the byte. */
s32 script_op_4171B0_6(void) {
    if (g_script_data.code[g_script_data.pos] == 0) {
        D_00505222.bit5 = 0;
    }
    g_script_data.pos += 1;
    return 1;
}

/* Script opcode with a sub-op byte (0-13) around the attack preview's target D_00505220 and the
 * bits of D_00505221 (bit 3 and a 3-bit value); the conditional ones jump by the s16 after the
 * sub-op or step 3 bytes on. Mixed, so it keeps its placeholder.
 * - 0/1 set and clear bit 3; 2 waits (0x80) while bit 3 or the value is set, clearing bit 3;
 *   3 jumps when both are set and clears them; 4 jumps when bit 3 is set, 6 when it is clear; 5 sets the
 *   value to 1 and clears bit 3.
 * - 7 waits while bit 3 is set and the target is still the selected actor (g_board_marker 0x56)
 *   with D_00505386 clear, then clears game flag 0x474 (flag_clear); 8 makes the selected actor
 *   the target.
 * - 9 jumps unless board_cursor_hit_test (with jtbl_00459470) returns 1, 2 or 4.
 * - 10 makes the actor of card list row D_004934D2 (g_menu_list.entries) the target and copies the
 *   player's card entry (g_battle_state, 10 bytes per actor at 0x19E: 9-bit card id and low
 *   nibble) into its record at 0x130, with record bit 3 set unless the card is 0x115.
 * - 11 steps on when the target is on another side than g_current_actor and either switch 0x445
 *   is not 2 with g_battle_player 1, or the target's cell has board flag 0x10 (attack range);
 *   else it jumps. 12 jumps when D_004FE121 is 0; 13 jumps by the first s16 for an owner-0
 *   target, else by the second. */
INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_4171B0_7);

/* Script step 8 of jtbl_004171B0: the command menu of g_current_actor, by the low 2 bits of its
 * operand byte.
 * - 0, step 0: board_attack_range_update and battle_find_card_combos; step 1: builds the option mask
 *   g_actor_menu_options and its count g_actor_menu_option_count from what the actor may do (whether its owner is
 *   g_battle_player, its card record's bits at 0x130, the owner's points at D_004906A8 against 0x140, actor_can_use_card_effect for 0x20,
 *   actor_cell_rule_met for 0x40, actor bit 0x134 for 0x80, flag 0x404 for 0x400) and sets the
 *   menu text values D_00486672-D_004867D0.
 * - 2: gives the menu record at g_battle_mgr 0x15C the option count and the first row D_0050323C.
 * - 1: moves the cursor of side 3 (battle_side_move_cursor); a confirm (pad 0x4000) removes
 *   battle objects 3 and 0xA and jumps by script_jump_switch with the bit number of the
 *   cursor row's option in the mask, a cancel (0x2000) does the same with 0. */
INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_actor_command_menu);

/* Resets the turn timers (player record 0x18, which battle_player_timer_update counts up) and
 * their done bit (bit 1 of 0x1C): op[0] 0 for player 0 only, also setting its bit 0; any other
 * operand for both players, clearing bit 0. What bit 0 does is not known yet. */
#ifdef NON_MATCHING
s32 script_op_turn_timer_reset(void) {
    switch (g_script_data.code[g_script_data.pos]) {
    case 0:
        g_battle_state.players[0].bits1C.bit0 = 1;
        g_battle_state.players[0].bits1C.bit1 = 0;
        g_battle_state.players[0].turnTimer = 0;
        break;
    default:
    case 1:
        g_battle_state.players[0].bits1C.bit0 = 0;
        g_battle_state.players[0].bits1C.bit1 = 0;
        g_battle_state.players[0].turnTimer = 0;
        g_battle_state.players[1].bits1C.bit0 = 0;
        g_battle_state.players[1].bits1C.bit1 = 0;
        g_battle_state.players[1].turnTimer = 0;
        break;
    }
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_turn_timer_reset);
#endif

/* Script step 10 of jtbl_004171B0: waits for the side sub-script g_side_sub_script (returns 1 once it is
 * no longer active, D_00505386). A 250-frame wait (190 when its byte 7 is 5) runs at the first step,
 * at every step from 7 and at step 6; then, once no voice plays, step 6 ends the page of window
 * D_0050538E (byte 0x1E at the second line's start, or both func_0030EB60 and func_0030EB80) and
 * sets flag 4 of its object, and moves the step count (D_00505384) on. Returns 0x80 (wait) otherwise. */
s32 script_op_side_script_voice_wait(void) {
    static char initialized;
    static f32 wait;
    BattleObj *obj;
    MsgWindow *win;

    if (!initialized) {
        wait = 0.0f;
        initialized = 1;
    }
    obj = g_battle_mgr->objs[D_0050538E];
    win = g_battle_mgr->msgs->windows[D_0050538E];
    if (g_script_data.step == 0) {
        if (D_00505387 == 5) {
            wait = 190.0f;
        } else {
            wait = 250.0f;
        }
        g_script_data.step++;
    }
    if (D_00505386 == 0) {
        return 1;
    }
    if (D_00505384 > 6) {
        if (D_00505387 == 5) {
            wait = 190.0f;
        } else {
            wait = 250.0f;
        }
    }
    if (wait > 0.0f) {
        wait -= g_frame_time;
        return 0x80;
    }
    if (snd_voice_is_playing()) {
        return 0x80;
    }
    if (D_00505384 < 6) {
        return 0x80;
    }
    if (D_00505384 == 6) {
        if (D_00505387 == 5) {
            wait = 190.0f;
        } else {
            wait = 250.0f;
        }
        if (win->line2.data[win->line2.start] == 0x1E) {
            win->b54_0 = 1;
            win->bit7 = 0;
            obj->flags |= 4;
        } else {
            if (func_0030EB60(win) && func_0030EB80(win)) {
                win->bit7 = 0;
                obj->flags |= 4;
            }
            D_00505384++;
        }
    }
    return 0x80;
}

/* menu.values[op[1]] = side record op[0]'s cursor. */
s32 script_op_side_cursor_to_value(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    g_actor_set.menu.values[op[1]] = g_battle_mgr->menus[op[0]]->cursor;
    g_script_data.pos += 2;
    return 1;
}

/* Side record op[0]'s cursor and base = menu.values[op[1]]. */
s32 script_op_side_cursor_from_value(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    WindowMenu *s = g_battle_mgr->menus[op[0]];
    s->cursor = g_actor_set.menu.values[op[1]];
    s->chosen = g_actor_set.menu.values[op[1]];
    g_script_data.pos += 2;
    return 1;
}

/* Moves the actor menu's index forward (wrapping) to the first actor of the order g_menu_list
 * without flags bit 0, keeping it when every one has the bit, then keeps it inside the five
 * visible rows (scroll at menu.unk04; 0 when there are fewer than six). */
s32 script_op_actor_menu_skip_flagged(void) {
    u16 start = g_actor_set.menu.index;
    s32 i;
    for (i = 0; i < g_actor_set.menu.count; i++) {
        g_actor_set.menu.index %= g_actor_set.menu.count;
        if (!(g_board_actors[g_menu_list.entries[g_actor_set.menu.index]].flags & 1)) {
            break;
        }
        g_actor_set.menu.index += 1;
    }
    if (i == g_actor_set.menu.count) {
        g_actor_set.menu.index = start;
    }
    if (g_actor_set.menu.count < 6) {
        g_actor_set.menu.unk04 = 0;
    } else {
        if (g_actor_set.menu.unk04 > g_actor_set.menu.index) {
            g_actor_set.menu.unk04 = g_actor_set.menu.index;
        }
        if (g_actor_set.menu.unk04 + 4 < g_actor_set.menu.index) {
            g_actor_set.menu.unk04 = g_actor_set.menu.index - 4;
        }
    }
    return 1;
}

/* Stores op[0] in option byte 2's low field (g_script_options.unk2_0) and sets flag 0x4B5. */
s32 script_op_4171B0_14(void) {
    g_script_options.unk2_0 = g_script_data.code[g_script_data.pos];
    flag_set(0x4B5);
    g_script_data.pos += 1;
    return 1;
}

/* Stores op[0] in option byte 2's field at bit 5 (g_script_options.unk2_5). */
s32 script_op_4171B0_15(void) {
    g_script_options.unk2_5 = g_script_data.code[g_script_data.pos];
    g_script_data.pos += 1;
    return 1;
}

/* After an attack: when the target's owner is not g_battle_state.vars.side, sets flag 0x4CF
 * (0x4D0 for card 0x115) if the damage reached half its maximum HP without a knock-out, and
 * 0x4CD (0x4CE for card 0x115) on a knock-out. */
#ifdef NON_MATCHING
s32 script_op_attack_set_result_flags(void) {
    AttackSideState *state = &g_attack.attackerState;
    if (state->damage * 100 >= g_attack.target->maxHp * 50 && state->knockedOut == 0) {
        ActorInfo *info = g_attack.target->info;
        if (g_battle_state.vars.side != info->owner) {
            if (info->id == 0x115) {
                flag_set(0x4D0);
            } else {
                flag_set(0x4CF);
            }
        }
    }
    if (state->knockedOut != 0) {
        ActorInfo *info = g_attack.target->info;
        if (g_battle_state.vars.side != info->owner) {
            if (info->id == 0x115) {
                flag_set(0x4CE);
            } else {
                flag_set(0x4CD);
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_attack_set_result_flags);
#endif

s32 script_op_nop_4171B0_17(void) {
    g_script_data.pos += 1;
    return 1;
}

s32 script_op_nop_4171B0_18(void) {
    g_script_data.pos += 1;
    return 1;
}

/* Script opcode (pointer at 0x004159D4 in the opcode table): clears text buffer pair args[1] of
 * g_battle_mgr (or creates it, 0x1210 bytes each) and runs screen handler args[0] of
 * g_battle_screen_ops on it with the operands; returns the handler's result. */
#ifdef NON_MATCHING
s32 script_op_battle_screen(void) {
    s32 i = g_script_data.args[1];
    MsgBuf *text = g_battle_mgr->texts[i];
    if (text != 0) {
        msg_buf_clear(text);
    } else {
        text = (MsgBuf *)operator_new(0x1210);
        if (text != 0) {
            text = msg_buf_init(text);
        }
        g_battle_mgr->texts[i] = text;
    }
    text = g_battle_mgr->texts2[i];
    if (text != 0) {
        msg_buf_clear(text);
    } else {
        text = (MsgBuf *)operator_new(0x1210);
        if (text != 0) {
            text = msg_buf_init(text);
        }
        g_battle_mgr->texts2[i] = text;
    }
    return g_battle_screen_ops[g_script_data.args[0]](g_battle_mgr->texts[i], g_battle_mgr->texts2[i], g_script_data.code + g_script_data.pos);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_battle_screen);
#endif

/* Script opcode (pointer at 0x004159DC in the opcode table): runs sub-opcode args[0] of
 * jtbl_00417480, the choice and settings menus. */
s32 script_op_menu(void) {
    return jtbl_00417480[g_script_data.args[0]]();
}

/* Puts side 0's cursor on the operand (also kept in register 7) and redraws side 0's ring
 * text with message 0x31F. */
s32 script_op_ring_set_cursor(void) {
    s32 id;
    g_script_data.regs[7].w = g_script_data.code[g_script_data.pos];
    id = g_script_data.regs[7].w;
    g_battle_mgr->menus[0]->cursor = id;
    g_battle_mgr->menus[0]->chosen = id;
    battle_obj_set_msg(g_battle_mgr->objs[0], 0x31F);
    battle_obj_clear_texts(g_battle_mgr->objs[0]);
    script_op_ring_text(g_battle_mgr->texts[0], g_battle_mgr->texts2[0], 0);
    battle_obj_load_msg(g_battle_mgr->objs[0]);
    g_battle_mgr->objs[0]->flags |= 2;
    g_script_data.pos += 1;
    return 1;
}

extern "C" s32 D_00504110;
extern "C" s32 D_00504118;
extern "C" u16 D_00486652;
extern "C" bool scene_lights_anim_done(void);
extern "C" {
extern s32 D_00504120;
s32 script_op_ring_text_ids(MsgBuf *a, MsgBuf *b, s32 arg);
void script_op_ring_text_ids_two_before(MsgBuf *a, MsgBuf *b, s32 arg);
s32 script_op_ring_choice(void);
}
extern "C" s32 script_op_choice_timed(void);
/* Script opcode (steps in g_script_data.step): a two-way choice with a 900-frame timeout
 * (D_00504118; the choice D_00504110 starts at 3 when it runs out). Up (0x10) and down (0x40)
 * move it, 0x4000 confirms and stores it in option bits 1-2 of byte 1; then a jump through the
 * table of 16-bit offsets after the opcode, indexed by the choice. */
s32 script_op_choice_timed(void) {
    u8 *op = g_script_data.code + g_script_data.pos;

    switch (g_script_data.step) {
    case 0:
        g_script_data.step++;
        D_00504110 = 0;
        D_00504118 = 900;
        break;
    case 1:
        rand_n(3);
        if (--D_00504118 == 0) {
            D_00504110 = 3;
            g_script_data.step++;
        } else if (D_00486652 & 8) {
            snd_channel_play_scaled(1, 0x40, 0, 120.0f);
            g_script_data.step++;
        }
        break;
    case 2:
        g_script_data.pos += (s16)(op[D_00504110 * 2 + 1] << 8 | op[D_00504110 * 2]);
        g_script_data.pos += D_00504110 * 2;
        return 0x81;
    case 3:
        if (D_00486652 & 0x4000) {
            snd_channel_play_scaled(1, 0x40, 0, 120.0f);
            scene_light_fade(0, 0x1E);
            if (D_00504110 > 3) {
                if (D_00504110 == 1) {
                    s32 none = 0;
                    g_script_options.unk1_1 = none;
                } else {
                    g_script_options.unk1_1 = 3;
                }
            } else {
                g_script_options.unk1_1 = D_00504110;
            }
            g_script_data.step++;
        } else {
            if (D_00486652 & 0x10) {
                snd_channel_play_scaled(0, 0x40, 0, 120.0f);
                if (D_00504110 > 0) {
                    D_00504110--;
                } else {
                    D_00504110 = 1;
                }
            }
            if (D_00486652 & 0x40) {
                snd_channel_play_scaled(0, 0x40, 0, 120.0f);
                if (D_00504110 <= 0) {
                    D_00504110++;
                } else {
                    D_00504110 = 0;
                }
            }
        }
        break;
    case 4:
        if (scene_lights_anim_done()) {
            g_script_data.pos += (s16)(op[D_00504110 * 2 + 1] << 8 | op[D_00504110 * 2]);
            g_script_data.pos += D_00504110 * 2;
            return 0x81;
        }
        break;
    }
    return 0x80;
}

/* Ring choice on side 0 (steps in g_script_data.step): the cursor starts at register 7 and
 * moves over five entries (six with flag 0x4DC) with a sound and a ring text redraw; 0x4008
 * confirms, a 900-frame timeout (D_00504120) picks entry 6; then a jump through the table of
 * 16-bit offsets after the opcode, indexed by the cursor. */
#ifdef NON_MATCHING
s32 script_op_ring_choice(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 index = g_battle_mgr->menus[0]->cursor;
    s32 count = flag_test(0x4DC) != 0 ? 6 : 5;

    switch (g_script_data.step) {
    case 0:
        g_battle_mgr->menus[0]->cursor = g_script_data.regs[7].hu;
        g_script_data.step++;
        break;
    case 1:
        g_script_data.step++;
        D_00504120 = 900;
        break;
    case 2:
        rand_n(3);
        if (--D_00504120 == 0) {
            g_battle_mgr->menus[0]->cursor = 6;
            g_battle_mgr->menus[0]->chosen = 6;
            g_script_data.step++;
        } else if (D_00486652 & 0x4008) {
            g_battle_mgr->menus[0]->cursor = index;
            g_battle_mgr->menus[0]->chosen = index;
            battle_obj_set_msg(g_battle_mgr->objs[0], 0x31F);
            battle_obj_clear_texts(g_battle_mgr->objs[0]);
            script_op_ring_text(g_battle_mgr->texts[0], g_battle_mgr->texts2[0], 0);
            battle_obj_load_msg(g_battle_mgr->objs[0]);
            g_battle_mgr->objs[0]->flags |= 2;
            g_script_data.step++;
        } else if (D_00486652 & 0x10) {
            snd_channel_play_scaled(0, 0x40, 0, 120.0f);
            if (index > 0) {
                index--;
            } else {
                index = count - 1;
            }
            g_battle_mgr->menus[0]->cursor = index;
            g_battle_mgr->menus[0]->chosen = index;
            battle_obj_set_msg(g_battle_mgr->objs[0], 0x31E);
            battle_obj_clear_texts(g_battle_mgr->objs[0]);
            script_op_ring_text_ids(g_battle_mgr->texts[0], g_battle_mgr->texts2[0], 0);
            battle_obj_load_msg(g_battle_mgr->objs[0]);
            g_battle_mgr->objs[0]->flags |= 2;
            g_script_data.step = 10;
        } else if (D_00486652 & 0x41) {
            snd_channel_play_scaled(0, 0x40, 0, 120.0f);
            if (index < count - 1) {
                index++;
            } else {
                index = 0;
            }
            g_battle_mgr->menus[0]->cursor = index;
            g_battle_mgr->menus[0]->chosen = index;
            battle_obj_set_msg(g_battle_mgr->objs[0], 0x31F);
            battle_obj_clear_texts(g_battle_mgr->objs[0]);
            script_op_ring_text_ids_two_before(g_battle_mgr->texts[0], g_battle_mgr->texts2[0], 0);
            battle_obj_load_msg(g_battle_mgr->objs[0]);
            g_battle_mgr->objs[0]->flags |= 2;
            g_script_data.step = 10;
        }
        break;
    case 3:
        g_script_data.pos += (s16)(op[index * 2 + 1] << 8 | op[index * 2]);
        g_script_data.pos += index * 2;
        return 0x81;
    case 0x12:
        g_script_data.step = 1;
        break;
    default:
        g_script_data.step++;
        break;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_ring_choice);
#endif

extern "C" s32 script_op_side1_choice(void);
#ifdef NON_MATCHING
/* Script opcode (steps in g_script_data.step): a five-way choice on the second side's cursor
 * (cursor, mirrored in base). Right (0x10) and left (0x41) move it with wrap-around and a sound,
 * 0x2000 picks entry 5, 0x4008 confirms; then a jump through the table of 16-bit offsets after
 * the opcode, indexed by the cursor. */
s32 script_op_side1_choice(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 index = g_battle_mgr->menus[1]->cursor;

    switch (g_script_data.step) {
    case 0:
        g_script_data.step++;
        break;
    case 1:
        g_script_data.step++;
        break;
    case 2:
        rand_n(3);
        if (D_00486652 & 0x2000) {
            g_battle_mgr->menus[1]->cursor = 5;
            g_battle_mgr->menus[1]->chosen = 5;
            g_script_data.step++;
        } else if (D_00486652 & 0x4008) {
            g_script_data.step++;
        } else if (D_00486652 & 0x10) {
            snd_channel_play_scaled(0, 0x40, 0, 120.0f);
            if (index > 0) {
                index--;
            } else {
                index = 4;
            }
            g_battle_mgr->menus[1]->cursor = index;
            g_battle_mgr->menus[1]->chosen = index;
            battle_obj_set_msg(g_battle_mgr->objs[1], 0x290);
            g_script_data.step = 1;
        } else if (D_00486652 & 0x41) {
            snd_channel_play_scaled(0, 0x40, 0, 120.0f);
            if (index < 4) {
                index++;
            } else {
                index = 0;
            }
            g_battle_mgr->menus[1]->cursor = index;
            g_battle_mgr->menus[1]->chosen = index;
            battle_obj_set_msg(g_battle_mgr->objs[1], 0x290);
            g_script_data.step = 1;
        }
        break;
    default:
    case 3:
        g_script_data.pos += (s16)(op[index * 2 + 1] << 8 | op[index * 2]);
        g_script_data.pos += index * 2;
        return 0x81;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_side1_choice);
#endif

extern "C" {
s32 snd_queue_command(u32 command);
s32 script_op_settings_marks(MsgBuf *a, MsgBuf *b, s32 arg);
s32 script_op_settings_menu(void);
}
extern "C" Pad *g_pad;
extern "C" u8 g_pads;
extern "C" void pad_select(u8 *obj, u8 value);

/* Settings menu on window menu 13 (three rows): 0x40A0 toggles g_settings bit 0, 1 or 2
 * of the row (bit 0 also sends sound command 0x15000000 with the bit), 0x10 and 0x40 move the
 * row, each change redraws object 13's marks; 0x2000 leaves (returns 0x81). */
#ifdef NON_MATCHING
s32 script_op_settings_menu(void) {
    s32 index = g_battle_mgr->menus[13]->cursor;

    switch (g_script_data.step) {
    case 0:
        g_script_data.step++;
        break;
    case 1:
        g_script_data.step++;
        break;
    case 2:
        rand_n(3);
        pad_select(&g_pads, 0x10);
        if (g_pad->pressed & 0x2000) {
            g_script_data.step++;
        } else if (g_pad->pressed & 0x40A0) {
            snd_channel_play_scaled(1, 0x40, 0, 120.0f);
            switch (index) {
            case 0:
                g_settings.bit0 = (g_settings.bit0 + 1) & 1;
                snd_queue_command((g_settings.bit0 << 8) + 0x15000000);
                break;
            case 1:
                g_settings.bit1 = (g_settings.bit1 + 1) & 1;
                break;
            case 2:
                g_settings.bit2 = (g_settings.bit2 + 1) & 1;
                break;
            }
            battle_obj_clear_texts(g_battle_mgr->objs[13]);
            script_op_settings_marks(g_battle_mgr->texts[13], g_battle_mgr->texts2[13], 0);
            battle_obj_load_msg(g_battle_mgr->objs[13]);
            g_battle_mgr->objs[13]->flags |= 2;
            g_script_data.step = 1;
        } else if (g_pad->pressed & 0x10) {
            snd_channel_play_scaled(0, 0x40, 0, 120.0f);
            if (index > 0) {
                index--;
            } else {
                index = 2;
            }
            g_battle_mgr->menus[13]->cursor = index;
            g_battle_mgr->menus[13]->chosen = index;
            battle_obj_clear_texts(g_battle_mgr->objs[13]);
            script_op_settings_marks(g_battle_mgr->texts[13], g_battle_mgr->texts2[13], 0);
            battle_obj_load_msg(g_battle_mgr->objs[13]);
            g_battle_mgr->objs[13]->flags |= 2;
            g_script_data.step = 1;
        } else if (g_pad->pressed & 0x40) {
            snd_channel_play_scaled(0, 0x40, 0, 120.0f);
            if (index < 2) {
                index++;
            } else {
                index = 0;
            }
            g_battle_mgr->menus[13]->cursor = index;
            g_battle_mgr->menus[13]->chosen = index;
            battle_obj_clear_texts(g_battle_mgr->objs[13]);
            script_op_settings_marks(g_battle_mgr->texts[13], g_battle_mgr->texts2[13], 0);
            battle_obj_load_msg(g_battle_mgr->objs[13]);
            g_battle_mgr->objs[13]->flags |= 2;
            g_script_data.step = 1;
        }
        break;
    default:
    case 3:
        return 0x81;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_settings_menu);
#endif

/* Script step 5 of jtbl_00417480: a song choice from a list of 51, four to a row, the cursor at
 * 0xA/0xC of the menu record at g_battle_mgr 0x158. The pad moves it one step inside its row of
 * four (pad 0x10 back, 0x40 forward, wrapping in the row) or a row at a time (0x400 back, 0x800
 * forward), redrawing the list (script_op_song_list_text) and playing the cursor sound. A confirm (0x4000)
 * plays the confirm sound, turns every queued song command (kinds 0x00-0x03 in g_snd_queue) into
 * 0x0F, sets the song group D_0049D6BA from the first byte of the row's 3-byte entry in the
 * table msg_get gives for item 0xB of the manager's messages at 0x3884, and the song D_0049D6BB to 0, and jumps by the s16 operand; a cancel
 * (0x2000) steps over it. */
INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_song_select_menu);

/* Returns 1 when at least one of the player's 50 item slots (state + 0x2D8: present, bit 14 clear)
 * holds a card whose value (actor 0x158) fits the battle's value limit, else 0: whether the
 * player can take any card into the battle. The limit is the one script_op_item_list_toggle
 * holds the summed values of the selected cards (battle_side_items_value) to, players[].unk0C,
 * which script_op_stage_values_load sets from the same table row. For each such slot it
 * sets up a scratch actor with the slot's owner, level (actor_set_level, low nibble of byte 2)
 * and card (actor_set_card with the slot's id) and keeps the smallest 0x158 seen.
 * - Two-player mode (game flag 0x445 reads 2): the slots of g_battle_state_copies.cur[g_battle_player]
 *   and the limit players[].unk0C (value at most the limit).
 * - Otherwise: the slots of g_battle_state and the halfword of the 6-byte table at
 *   D_00424160 + 6 for vars.unk149 (value below it).
 * script_op_two_player_setup_menu asks it before a pad may get ready (0 plays sound 3), and
 * script_op_jump_if_no_item_within_value_limit jumps when it returns 0 outside two-player mode. The table row's halfword
 * is D_00424166[vars.unk149], the limit script_op_stage_values_load copies into players[0]. */
extern "C" {
void actor_set_card(Actor *actor, s32 id, s32 mode);
extern u8 g_battle_player;
}
/* A 6-byte row of the table at D_00424160, one per vars.unk149; battle_items_any_within_value_limit reads the u16 at
 * +6 of the row (the first field of the next). The rows really start at D_00424166: the value
 * limit, the points bound and the card count limit script_op_stage_values_load loads. */
typedef struct UnkStageLimit {
    /* 0x0 */ u16 unk0;
    /* 0x2 */ u16 unk2;
    /* 0x4 */ u16 unk4;
} UnkStageLimit;
extern "C" UnkStageLimit D_00424160[];

#ifdef NON_MATCHING
s32 battle_items_any_within_value_limit(void) {
    TempActor tmp;
    s32 i;
    s32 side;
    s32 min;
    s32 found;
    Actor *actor;
    u8 player;

    player = g_battle_player;
    tmp.info = &tmp.infoData;
    actor = &tmp;
    min = 999;
    found = 0;
    if ((flag_get_number(0x445, 2) & 0xFFFF) == 2) {
        for (side = g_battle_player; side < g_battle_player + 1; side++) {
            found = 0;
            for (i = 0; i < 50; i++) {
                if (g_battle_state_copies.cur[side]->items[i].present && !g_battle_state_copies.cur[side]->items[i].outOfUse) {
                    actor->info->owner = side;
                    actor_set_level(actor, g_battle_state_copies.cur[side]->items[i].level);
                    actor->info->exp = g_battle_state_copies.cur[side]->items[i].exp;
                    actor->info->bits10.bit3 = 0;
                    actor_set_card(actor, g_battle_state_copies.cur[side]->items[i].id, 1);
                    if (actor->value < min) {
                        min = actor->value;
                    }
                    if (g_battle_state.players[0].valueLimit >= min) {
                        found = 1;
                        break;
                    }
                }
            }
            if (!found) {
                return found != 0;
            }
        }
    } else {
        for (i = 0; i < 50; i++) {
            if (g_battle_state.items[i].present && !g_battle_state.items[i].outOfUse) {
                actor->info->owner = player;
                actor_set_level(actor, g_battle_state.items[i].level);
                actor->info->bits10.bit3 = 0;
                actor_set_card(actor, g_battle_state.items[i].id, 1);
                if (actor->value < min) {
                    min = actor->value;
                }
                if (min < D_00424160[g_battle_state.vars.stageEntry + 1].unk0) {
                    found = 1;
                    break;
                }
            }
        }
    }
    return found != 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", battle_items_any_within_value_limit);
#endif

/* Script opcode (pointer at 0x00415B90 in an opcode table): runs sub-opcode args[0] of
 * jtbl_004174A0: stage page and entry select, chance rolls and the shuffled menu. */
s32 func_0037C950(void) {
    return jtbl_004174A0[g_script_data.args[0]]();
}

/* Puts side record op[0]'s cursor on the page g_battle_state.vars.stage, with five entries. */
s32 script_op_stage_page_to_side(void) {
    WindowMenu *s = g_battle_mgr->menus[g_script_data.code[g_script_data.pos]];
    s->cursor = g_battle_state.vars.stage;
    s->chosen = g_battle_state.vars.stage;
    s->count = 5;
    s->pageSize = 5;
    g_script_data.pos += 1;
    return 1;
}

/* Takes the page from side record op[0]'s cursor and makes the page's first entry
 * (stage * 5 - 5) the current entry vars.unk149. */
s32 script_op_stage_page_from_side(void) {
    s8 page;
    g_battle_state.vars.stage = g_battle_mgr->menus[g_script_data.code[g_script_data.pos]]->cursor;
    g_script_data.pos += 1;
    page = g_battle_state.vars.stage;
    g_battle_state.vars.stageEntry = page * 5 - 5;
    return 1;
}

/* Sets the page vars.stage to the operand. */
s32 script_op_stage_page_set(void) {
    g_battle_state.vars.stage = g_script_data.code[g_script_data.pos];
    g_script_data.pos += 1;
    return 1;
}

/* The 0x118-byte camera entries of g_cam_anims seen from their time field at 0xA8. */
typedef struct UnkCamTime {
    /* 0x00 */ s64 time;
    /* 0x08 */ char pad08[0x110];
} UnkCamTime;

extern "C" UnkCamTime D_00503458[];
extern "C" u8 D_00504128;
extern "C" u8 D_00504130;
extern "C" s32 script_op_stage_page_select(void);
#ifdef NON_MATCHING
/* Script opcode: steps the operand side's cursor through six entries (0x40 back, 0x10 forward)
 * to the next one whose flag 0x35A + entry is set; a move keeps the old and new entry in
 * D_00504128/D_00504130, triples the camera time and takes jump 1 or 2 of the opcode's table;
 * 0x4000 and 0x2000 take jumps 0 and 1 without a move. */
s32 script_op_stage_page_select(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    WindowMenu *side = g_battle_mgr->menus[op[0]];
    u8 old = side->cursor;
    u8 dir = 2;
    s64 *time;

    pad_select(&g_pads, 0x12);
    if (g_pad->pressed & 0x40) {
        side->cursor += 5;
        side->cursor %= 6;
        while (old != side->cursor) {
            if (flag_test(side->cursor + 0x35A)) {
                break;
            }
            side->cursor += 5;
            side->cursor %= 6;
        }
        dir = 3;
        side->chosen = side->cursor;
    }
    if (g_pad->pressed & 0x10) {
        side->cursor += 1;
        side->cursor %= 6;
        while (old != side->cursor) {
            if (flag_test(side->cursor + 0x35A)) {
                break;
            }
            side->cursor += 1;
            side->cursor %= 6;
        }
        dir = 2;
        side->chosen = side->cursor;
    }
    if (side->cursor != old) {
        D_00504128 = old;
        D_00504130 = side->cursor;
        time = &D_00503458[g_camera_nodes->current].time;
        *time *= 3.0f;
        g_script_data.pos += dir * 2 + 1;
        g_script_data.pos += (s16)(op[dir * 2 + 2] << 8 | op[dir * 2 + 1]);
        return 1;
    }
    if (g_pad->pressed & 0x4000) {
        g_script_data.pos += 1;
        g_script_data.pos += (s16)(op[2] << 8 | op[1]);
        return 1;
    }
    if (g_pad->pressed & 0x2000) {
        g_script_data.pos += 3;
        g_script_data.pos += (s16)(op[4] << 8 | op[3]);
        return 1;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_stage_page_select);
#endif

extern "C" s32 script_op_stage_entry_to_side(void);
/* Script opcode: puts the operand side's cursor on the stage's entry (unk149) when its flag is
 * set (0x341 + entry, or 0x321 + entry and flag 0x500 while game flags 0x445.. are set), else on
 * the stage's first entry; cursor = entry % 5. */
s32 script_op_stage_entry_to_side(void) {
    s32 flag;
    s32 i;
    s32 cur;
    WindowMenu *side = g_battle_mgr->menus[g_script_data.code[g_script_data.pos]];
    s8 page;

    i = 0;
    cur = g_battle_state.vars.stageEntry;
    flag = g_battle_state.vars.stage * 5 - 4;

    for (; i < 5; i++, flag++) {
        if (flag_get_number(0x445, 2) == 0) {
            if (flag_test(flag + 0x340) != 0 && cur == flag - 1) {
                g_battle_state.vars.stageEntry = flag - 1;
                side->cursor = g_battle_state.vars.stageEntry % 5;
                side->chosen = g_battle_state.vars.stageEntry % 5;
                side->count = 5;
                side->pageSize = 5;
                g_script_data.pos += 1;
                return 1;
            }
        } else {
            if (((u16)flag_test(flag + 0x320) | (u16)flag_test(0x500)) != 0 && cur == flag - 1) {
                g_battle_state.vars.stageEntry = flag - 1;
                side->cursor = g_battle_state.vars.stageEntry % 5;
                side->chosen = g_battle_state.vars.stageEntry % 5;
                side->count = 5;
                side->pageSize = 5;
                g_script_data.pos += 1;
                return 1;
            }
        }
    }
    page = g_battle_state.vars.stage;
    g_battle_state.vars.stageEntry = page * 5 - 5;
    side->cursor = g_battle_state.vars.stageEntry % 5;
    side->chosen = g_battle_state.vars.stageEntry % 5;
    side->count = 5;
    side->pageSize = 5;
    g_script_data.pos += 1;
    return 1;
}

/* Current entry vars.unk149 = side record op[0]'s cursor + page * 5 - 5. */
s32 script_op_stage_entry_from_side(void) {
    s8 row = g_battle_mgr->menus[g_script_data.code[g_script_data.pos]]->cursor;
    s8 page = g_battle_state.vars.stage;
    g_battle_state.vars.stageEntry = row + page * 5 - 5;
    g_script_data.pos += 1;
    return 1;
}

/* Jumps through the table of 16-bit offsets after the opcode, indexed by the entry. */
s32 script_op_stage_entry_jump(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i = g_battle_state.vars.stageEntry * 2;
    g_script_data.pos += (op[i + 1] << 8) | op[i];
    g_script_data.pos += i;
    return 1;
}

/* Jumps by the 16-bit operand when game flags 0x445.. are 0 and flag 0x321 + entry is set,
 * else steps past it. */
s32 script_op_stage_entry_jump_if_flag(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    if (flag_get_number(0x445, 2) == 0 && flag_test(g_battle_state.vars.stageEntry + 0x321) != 0) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    } else {
        g_script_data.pos += 2;
        return 1;
    }
}

/* Script opcode: the pad menu over the five entries of the current stage page (entry = cursor +
 * stage * 5 - 5, as script_op_stage_entry_from_side), on g_battle_mgr panel op[0] (cursor at the
 * panel's 0x0A, kept at 0x0C), redrawn through pad_select every call; returns 0x80 until something
 * happens.
 * - Down (0x40) and up (0x10) step the cursor round the five entries, skipping the entries whose
 *   flag is clear, the same flags as script_op_stage_entry_to_side: 0x341 + entry in game mode 0,
 *   else 0x321 + entry or flag 0x500 (game flags 0x445..); a move jumps by op[5..6] (up) or
 *   op[7..8] (down).
 * - Else button 0x1000 jumps by op[9..10] and 0x4000 by op[1..2], both clearing bit 1 of
 *   D_0048FF6A; 0x2000 jumps by op[3..4]. */
#ifdef NON_MATCHING
s32 script_op_stage_entry_menu(void) {
    u8 *op;
    u8 dir;
    u8 old;
    u8 first;
    WindowMenu *side;
    s8 page;

    op = g_script_data.code + g_script_data.pos;
    dir = 0;
    side = g_battle_mgr->menus[op[0]];
    page = g_battle_state.vars.stage;
    first = page * 5 - 4;
    old = side->cursor;

    pad_select(&g_pads, 0x12);
    if (g_pad->pressed & 0x40) {
        side->cursor += 4;
        side->cursor %= 5;
        while (old != side->cursor) {
            if (flag_get_number(0x445, 2) == 0) {
                if (flag_test(side->cursor + 0x340 + first)) {
                    break;
                }
            } else if (flag_test(side->cursor + 0x320 + first) || flag_test(0x500)) {
                break;
            }
            side->cursor += 4;
            side->cursor %= 5;
        }
        dir = 3;
        side->chosen = side->cursor;
    }
    if (g_pad->pressed & 0x10) {
        side->cursor += 1;
        side->cursor %= 5;
        while (old != side->cursor) {
            if (flag_get_number(0x445, 2) == 0) {
                if (flag_test(side->cursor + 0x340 + first)) {
                    break;
                }
            } else if (flag_test(side->cursor + 0x320 + first) || flag_test(0x500)) {
                break;
            }
            side->cursor += 1;
            side->cursor %= 5;
        }
        dir = 2;
        side->chosen = side->cursor;
    }
    if (side->cursor != old) {
        g_script_data.pos += dir * 2 + 1;
        g_script_data.pos += (s16)(op[dir * 2 + 2] << 8 | op[dir * 2 + 1]);
        return 1;
    }
    if (g_pad->pressed & 0x1000) {
        g_battle_state.vars.bits18A.bit1 = 0;
        g_script_data.pos += 9;
        g_script_data.pos += (s16)(op[10] << 8 | op[9]);
        return 1;
    }
    if (g_pad->pressed & 0x4000) {
        g_battle_state.vars.bits18A.bit1 = 0;
        g_script_data.pos += 1;
        g_script_data.pos += (s16)(op[2] << 8 | op[1]);
        return 1;
    }
    if (g_pad->pressed & 0x2000) {
        g_script_data.pos += 3;
        g_script_data.pos += (s16)(op[4] << 8 | op[3]);
        return 1;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_stage_entry_menu);
#endif

/* Sets the current entry vars.unk149 to the operand. */
s32 script_op_stage_entry_set(void) {
    g_battle_state.vars.stageEntry = g_script_data.code[g_script_data.pos];
    g_script_data.pos += 1;
    return 1;
}

/* Jumps through the table of 16-bit offsets after the opcode, indexed by the page vars.stage. */
#ifdef NON_MATCHING
s32 script_op_stage_page_jump(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i = g_battle_state.vars.stage * 2;

    g_script_data.pos += i;
    g_script_data.pos += (s16)((op[i + 1] << 8) | op[i]);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_stage_page_jump);
#endif

/* Stores the two operand percentages in g_chance and rolls each (rand_n over 100), setting its
 * failed bit when the roll is not below it. */
#ifdef NON_MATCHING
s32 script_op_roll_chances(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    g_chance[0].percent = op[0];
    g_chance[1].percent = op[1];
    if (randomBelow(100) < g_chance[0].percent) {
        g_chance[0].failed = 0;
    } else {
        g_chance[0].failed = 1;
    }
    if (randomBelow(100) < g_chance[1].percent) {
        g_chance[1].failed = 0;
    } else {
        g_chance[1].failed = 1;
    }
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_roll_chances);
#endif

/* Starts the turn-order game: the eight tiles at g_turn_order_tiles, numbered 0-7, shuffled by 30 swaps
 * with the first one, the state bytes D_005051C0-D_005051CF reset (cursors 0 and 7, g_turn_order_cpu_timer =
 * 20.0), and flag 0x4AA set on a 70 percent roll (the computer then picks only numbers below 4).
 * game_34A070 draws the tiles; script_op_turn_order_pick and _16 run the game. */
#ifdef NON_MATCHING
s32 script_op_turn_order_init(void) {
    s32 i;
    g_turn_order_tiles[0] = 0;
    g_turn_order_tiles[1] = 0;
    g_turn_order_tiles[2] = 1;
    g_turn_order_tiles[3] = 0;
    g_turn_order_tiles[4] = 2;
    g_turn_order_tiles[5] = 0;
    g_turn_order_tiles[6] = 3;
    g_turn_order_tiles[7] = 0;
    g_turn_order_tiles[8] = 4;
    g_turn_order_tiles[9] = 0;
    g_turn_order_tiles[10] = 5;
    g_turn_order_tiles[11] = 0;
    g_turn_order_tiles[12] = 6;
    g_turn_order_tiles[13] = 0;
    g_turn_order_tiles[14] = 7;
    g_turn_order_tiles[15] = 0;
    for (i = 0; i < 30; i++) {
        u8 *p = &g_turn_order_tiles[randomBelow(8) * 2];
        u8 v = *p;
        *p = g_turn_order_tiles[0];
        g_turn_order_tiles[0] = v;
    }
    D_005051C0 = 0;
    D_005051C1 = 7;
    D_005051C2 = 0;
    D_005051C3 = 0;
    g_turn_order_page = 0;
    D_005051C5 = 5;
    g_turn_order_cpu_timer = 20.0f;
    D_005051CE = 0;
    D_005051CF = 0;
    g_battle_state.vars.bits18A.bit1 = 0;
    if (randomBelow(100) < 70) {
        flag_set(0x4AA);
    } else {
        flag_clear(0x4AA);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_turn_order_init);
#endif

/* Runs the pick of the turn-order game: each side picks one of the eight hidden tiles, and the side
 * whose tile holds the higher number (g_turn_order_tiles[2 * tile], 0-7) wins. Returns 0x80 while nothing happens (and on other pages);
 * a move, a pick or page 0 steps over the operand and returns 1.
 * Page 0 sets the timer g_turn_order_cpu_timer to 30 and moves to page 1.
 * Page 1: pad D_00486652 moves side 0's cursor D_005051C0 round the 4 x 2 grid, cross picks
 * (D_005051C2; not the tile side 1 holds), circle takes the pick back; side 1 does the same with
 * D_005051C1/D_005051C3 on pad D_004867AA when switch 0x445 is 2, else the computer moves its cursor
 * each time the timer g_turn_order_cpu_timer runs out (rand_n, D_005051CE/D_005051CF set at side 0's pick) and,
 * after D_005051C5 moves, picks; with flag 0x4AA it only stops on a number below 4.
 * When both have picked, g_turn_order_winner and g_turn_order_column get the winner (side 0 also wins with flag 0x480),
 * the page moves on and the script jumps by the operand. Moves and picks play snd_channel_play_scaled. */
INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_turn_order_pick);

/* Adds one to g_turn_order_page (the page script_op_menu_cursor_frames draws). */
s32 script_op_turn_order_page_next(void) {
    g_turn_order_page += 1;
    return 1;
}

/* Sets g_turn_order_page to the operand. */
s32 script_op_turn_order_page_set(void) {
    g_turn_order_page = g_script_data.code[g_script_data.pos];
    g_script_data.pos += 1;
    return 1;
}

extern "C" {
extern u8 g_turn_order_winner;
extern u8 g_turn_order_column;
extern u16 D_004867AA;
}

/* The winner of the turn-order game (side g_turn_order_winner) chooses to play first (column g_turn_order_column 0) or
 * second (1); the choice sets bit 0 of g_battle_state.vars.bits18A (the first player)
 * and the script jumps by the operand. Page 0 sets the computer's timer (20) and move count
 * (2 or 3); side 1 is the computer unless switch 0x445 is 2, and it toggles the column until its
 * moves run out and the column matches bit 7 of g_chance. Each press of the pad (D_00486652 for
 * side 0, D_004867AA for side 1; 0x80 and 0x20 move the column, 0x4000 confirms) and each
 * computer move plays sound 0 and returns 1 past the operand; the choice plays sound 1. */
#ifdef NON_MATCHING
s32 script_op_turn_order_choose(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    switch (g_turn_order_page) {
    case 0:
        g_turn_order_page = 1;
        D_005051C5 = randomBelow(2) + 2;
        g_turn_order_cpu_timer = 20.0f;
        g_script_data.pos += 2;
        return 1;
    case 1:
        if (g_turn_order_winner != 0) {
            if (flag_get_number(0x445, 2) == 2) {
                if ((D_004867AA & 0x80) && g_turn_order_column != 0) {
                    g_turn_order_column = 0;
                    snd_channel_play_scaled(0, 0x40, 0, 120.0f);
                    g_script_data.pos += 2;
                    return 1;
                }
                if ((D_004867AA & 0x20) && g_turn_order_column == 0) {
                    g_turn_order_column = 1;
                    snd_channel_play_scaled(0, 0x40, 0, 120.0f);
                    g_script_data.pos += 2;
                    return 1;
                }
                if (D_004867AA & 0x4000) {
                    if (g_turn_order_column != 0) {
                        g_battle_state.vars.bits18A.bit0 = 0;
                    } else {
                        g_battle_state.vars.bits18A.bit0 = 1;
                    }
                    snd_channel_play_scaled(1, 0x40, 0, 120.0f);
                    g_script_data.pos += (s16)((op[1] << 8) | op[0]);
                    return 1;
                }
                break;
            }
            if (!(g_turn_order_cpu_timer <= 0.0f)) {
                g_turn_order_cpu_timer -= g_frame_time;
                break;
            }
            if (D_005051C5 > 0 ||
                (g_turn_order_winner == 1 &&
                 ((g_chance[0].failed == 1 && g_turn_order_column == 0) || (g_chance[0].failed == 0 && g_turn_order_column == 1)))) {
                if (D_005051C5 > 0) {
                    D_005051C5--;
                }
                g_turn_order_cpu_timer = 20.0f;
                g_turn_order_column++;
                g_turn_order_column &= 1;
                snd_channel_play_scaled(0, 0x40, 0, 120.0f);
                g_script_data.pos += 2;
                return 1;
            }
            if (g_turn_order_column != 0) {
                g_battle_state.vars.bits18A.bit0 = 0;
            } else {
                g_battle_state.vars.bits18A.bit0 = 1;
            }
            snd_channel_play_scaled(1, 0x40, 0, 120.0f);
            g_script_data.pos += (s16)((op[1] << 8) | op[0]);
            return 1;
        }
        if ((D_00486652 & 0x80) && g_turn_order_column != 0) {
            g_turn_order_column = 0;
            snd_channel_play_scaled(0, 0x40, 0, 120.0f);
            g_script_data.pos += 2;
            return 1;
        }
        if ((D_00486652 & 0x20) && g_turn_order_column == 0) {
            g_turn_order_column = 1;
            snd_channel_play_scaled(0, 0x40, 0, 120.0f);
            g_script_data.pos += 2;
            return 1;
        }
        if (D_00486652 & 0x4000) {
            if (g_turn_order_column != 0) {
                g_battle_state.vars.bits18A.bit0 = 1;
            } else {
                g_battle_state.vars.bits18A.bit0 = 0;
            }
            snd_channel_play_scaled(1, 0x40, 0, 120.0f);
            g_script_data.pos += (s16)((op[1] << 8) | op[0]);
            return 1;
        }
        break;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_turn_order_choose);
#endif

