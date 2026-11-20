#include "common.h"
#include "game/script.h"
#include "game/actor.h"
#include "game/battle.h"
#include "game/options.h"
#include "game/board.h"

/* Event-script opcodes for the pads and the battle (docs/game-engine.md, "Event scripts"): the pad
 * opcode (script_op_pads, on g_pads), the vibration opcode (script_op_vibrate), the button jumps and
 * timed waits, the quit opcode, and the first 50 handlers of the battle opcode script_op_battle
 * (the turn, the current and selected actors, actor HP tests and the attack in progress at
 * g_attack); game_2E1850 holds the rest. Compiled as C++, so the func_XXXXXXXX names are
 * declared extern "C" below. */

/* The object at g_pads (view; game_2A7270's UnkFlagsObj). */
typedef struct UnkFlagsObj UnkFlagsObj;

/* The pad state g_pad points to (view): buttons held at 0x100, pressed at 0x102. */
typedef struct UnkPadState {
    /* 0x000 */ char pad000[0x100];
    /* 0x100 */ u16 held;
    /* 0x102 */ u16 pressed;
} UnkPadState;

extern "C" {

extern s32 (*jtbl_00415DF0[])(void);
extern s32 (*jtbl_00415E00[])(void);
extern s32 (*jtbl_004410D0[])(void);

extern UnkFlagsObj g_pads;
extern UnkPadState *g_pad;
extern f32 g_frame_time;
extern u8 D_00492459;
extern u8 D_0049245A;
extern u8 D_0049245B;
extern u8 D_0049245C;
extern u8 D_0049245D;
extern u8 D_0049245E;
extern u8 D_0049245F;
extern s32 g_script_file_copy;
extern u32 D_004FEAA8[][0x90];

u16 func_002AB2D0(UnkFlagsObj *obj, u16 value);
s32 func_002AB2E0(UnkFlagsObj *obj, u8 a, u8 b);
u32 pads_set_flags(UnkFlagsObj *obj, u32 mask, s32 mode);
void func_002AB330(UnkFlagsObj *obj, u8 value);
void pad_vibrate(UnkFlagsObj *obj, u8 slot, s64 time, u8 b);
void app_request_quit(void);
void scene_light_fade(u8 arg0, u16 arg1);
s32 func_002A9B80(void);
s32 script_jump_switch(s32 arg0);
void flag_clear(u16 flag);
s32 flag_test(u16 flag);
s32 actor_set_acted(UnkActor *actor, s32 arg1); /* returns the flag it stores (game_38C400) */
void actor_dim_if_cannot_act(UnkActor *actor, s32 arg1);
void actor_restore_pose(UnkActor *actor);
void actors_end_turn(void);
void actor_remove(u8 slot);
s32 actor_resolve_code(s32 code, s32 start);
bool actor_is_idle(UnkActor *actor);
void actor_fade_alpha(UnkActor *actor, s32 a, s32 b, s32 c, s32 d);
s32 script_op_pads(void); s32 script_op_415DF0_0(void); s32 script_op_415DF0_1(void); s32 script_op_pads_set_flags(void);
s32 script_op_vibrate(void); s32 script_op_vibrate_start(void); s32 script_op_415E00_1(void); s32 script_op_jump_if_held(void);
s32 script_op_jump_if_pressed(void); s32 script_op_wait(void); s32 script_op_wait_button(void); s32 script_op_wait_or_button(void);
s32 script_op_quit(void); s32 script_op_battle(void); s32 battle_script_begin(void); s32 battle_script_end_turn(void);
s32 script_op_next_player(void); s32 script_op_jump_on_turn(void); s32 script_op_jump_if_attack_actor(void); s32 script_op_jump_if_attack_pair(void);
s32 script_op_jump_on_turn_compare(void); s32 script_op_current_from_selected(void); s32 script_op_4410D0_8(void); s32 script_op_4410D0_9(void);
s32 script_op_4410D0_10(void); s32 script_op_4410D0_11(void); s32 script_op_nop_4410D0_12(void); s32 script_op_jump_on_target_hp(void);
s32 script_op_actor_save_pose(void); s32 script_op_4410D0_15(void); s32 script_op_nop_4410D0_16(void); s32 script_op_nop_4410D0_17(void);
s32 script_op_nop_4410D0_18(void); s32 script_op_actors_remove_all(void); s32 script_op_4410D0_20(void); s32 script_op_jump_on_actor_hp(void);
s32 script_op_select_current(void); s32 script_op_actor_fade_remove(void); s32 script_op_4410D0_24(void); s32 script_op_4410D0_25(void);
s32 battle_script_attack(void); s32 script_op_4410D0_27(void); s32 script_op_nop_4410D0_28(void); s32 script_op_nop_4410D0_29(void);
s32 script_op_stall_4410D0_30(void); s32 script_op_4410D0_31(void); s32 script_op_jump_on_attack_hit(void); s32 script_op_jump_on_attack_mode(void);
s32 script_op_4410D0_34(void); s32 script_op_4410D0_35(void); s32 script_op_nop_4410D0_36(void); s32 script_op_nop_4410D0_37(void);
s32 script_op_nop_4410D0_38(void); s32 script_op_jump_if_current_actor(void); s32 script_op_nop_4410D0_40(void); s32 script_op_nop_4410D0_41(void);
s32 script_op_jump_if_actor_hit(void); s32 script_op_nop_4410D0_43(void); s32 script_op_nop_4410D0_44(void); s32 script_op_nop_4410D0_45(void);
s32 func_002E1800(void); s32 script_op_nop_4410D0_47(void); s32 script_op_nop_4410D0_48(void); s32 script_op_nop_4410D0_49(void);

}

/* Runs sub-opcode g_script_subop of the pad opcode through jtbl_00415DF0 (three handlers, all on
 * the object g_pads) and returns what it returns. */
s32 script_op_pads(void) {
    return jtbl_00415DF0[g_script_data.args[0]]();
}

/* Passes one operand byte to func_002AB2D0 on g_pads; returns 1. What func_002AB2D0 sets is not
 * known yet. */
s32 script_op_415DF0_0(void) {
    func_002AB2D0(&g_pads, g_script_data.args[1]);
    g_script_data.pos -= 5;
    return 1;
}

/* Jumps to the absolute 16-bit offset in the operands unless func_002AB2E0(&g_pads, a, b) returns
 * 1; returns 1. */
s32 script_op_415DF0_1(void) {
    if (func_002AB2E0(&g_pads, g_script_data.args[1], g_script_data.args[2]) != 1) {
        g_script_data.pos = (s16)((g_script_data.args[4] << 8) | g_script_data.args[3]);
        g_script_data.pos += 4;
    } else {
        g_script_data.pos -= 2;
    }
    return 1;
}

/* Calls pads_set_flags(&g_pads, mask, mode) with a 16-bit mask and a mode byte; returns 1. */
s32 script_op_pads_set_flags(void) {
    pads_set_flags(&g_pads, (u16)((g_script_data.args[2] << 8) | g_script_data.args[1]), g_script_data.args[3]);
    g_script_data.pos -= 3;
    return 1;
}

/* Runs sub-opcode g_script_subop of the vibration opcode through jtbl_00415E00 and returns what it
 * returns. */
s32 script_op_vibrate(void) {
    return jtbl_00415E00[g_script_data.args[0]]();
}

/* A count of frames (60 a second) in nanoseconds. */
inline s64 Script_frameTime(u8 frames) {
    return (s64)frames * 1000000000 / 60;
}

/* Starts a vibration with pad_vibrate(&g_pads, slot, time, b), the time a frame count turned into
 * nanoseconds; returns 1. */
s32 script_op_vibrate_start(void) {
    u8 slot = g_script_data.args[2];
    UnkFlagsObj *obj = &g_pads;

    pad_vibrate(obj, slot, Script_frameTime(g_script_data.args[1]), g_script_data.args[3]);
    return 1;
}

/* Starts a vibration like script_op_vibrate_start with its time also in g_script_wait (when that is 0), counts
 * the timer down once and returns 0x81 (timer cleared) while time is left, else 0x80: it does not wait the time out. */
#ifdef NON_MATCHING
s32 script_op_415E00_1(void) {
    if (g_script_data.timer2 == 0.0f) {
        g_script_data.timer2 = Script_frameTime(g_script_data.args[1]);
        pad_vibrate(&g_pads, g_script_data.args[2], g_script_data.timer2, g_script_data.args[3]);
        if (g_script_data.timer2 == 0.0f) {
            return 0x80;
        }
    }
    g_script_data.timer2 -= g_frame_time;
    if (g_script_data.timer2 > 0.0f) {
        g_script_data.timer2 = 0.0f;
        return 0x81;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", script_op_415E00_1);
#endif

/* Jumps through the 2-byte table after the opcode (script_jump_table(0, 3)) while any button of a
 * 16-bit mask is held (g_pad->held); returns 1 otherwise. */
s32 script_op_jump_if_held(void) {
    func_002AB330(&g_pads, g_script_data.args[4]);
    if (g_pad->held & (u16)((g_script_data.args[1] << 8) | g_script_data.args[0])) {
        return script_jump_table(0, 3);
    }
    return 1;
}

/* Jumps like script_op_jump_if_held when any button of the mask was pressed this frame (g_pad->pressed). */
s32 script_op_jump_if_pressed(void) {
    func_002AB330(&g_pads, g_script_data.args[4]);
    if (g_pad->pressed & (u16)((g_script_data.args[1] << 8) | g_script_data.args[0])) {
        return script_jump_table(0, 3);
    }
    return 1;
}

/* Waits the 16-bit operand on the timer g_script_wait, counted down by g_frame_time; returns 0x80
 * while waiting and 0x81 when the time is up. */
s32 script_op_wait(void) {
    if (g_script_data.timer2 == 0.0f) {
        g_script_data.timer2 = (u16)((g_script_data.args[1] << 8) | g_script_data.args[0]);
        if (!(g_script_data.timer2 <= 0.0f)) {
            return 0x80;
        }
    }
    if (g_script_data.timer2 < g_frame_time) {
        g_script_data.timer2 = 0.0f;
    } else {
        g_script_data.timer2 -= g_frame_time;
    }
    if (g_script_data.timer2 == 0.0f) {
        return 0x81;
    }
    return 0x80;
}

/* Waits until a button of the mask is pressed (0x80 while waiting, 0x81 then); returns 1 at once
 * when the skipWait option is set. */
s32 script_op_wait_button(void) {
    func_002AB330(&g_pads, g_script_data.args[2]);
    if (g_script_options.skipWait) {
        return 1;
    }
    return (g_pad->pressed & (u16)((g_script_data.args[1] << 8) | g_script_data.args[0])) ? 0x81 : 0x80;
}

/* Waits a 16-bit time that a press of the mask ends early (0x81); returns 1 when the time runs out
 * or the skipWait option is set, 0x80 while waiting. */
#ifdef NON_MATCHING
s32 script_op_wait_or_button(void) {
    func_002AB330(&g_pads, g_script_data.args[4]);
    if (g_script_options.skipWait) {
        return 1;
    }
    if (g_script_data.timer2 == 0.0f) {
        g_script_data.timer2 = (u16)((g_script_data.args[3] << 8) | g_script_data.args[2]);
        if (!(g_script_data.timer2 <= 0.0f)) {
            return 0x80;
        }
    }
    if (g_pad->pressed & (u16)((g_script_data.args[1] << 8) | g_script_data.args[0])) {
        g_script_data.timer2 = 0.0f;
        return 0x81;
    }
    g_script_data.timer2 -= g_frame_time;
    if (g_script_data.timer2 < 0.0f) {
        g_script_data.timer2 = 0.0f;
    }
    if (g_script_data.timer2 == 0.0f) {
        return 1;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", script_op_wait_or_button);
#endif

/* Asks the application to quit (app_request_quit); returns 0x81. */
s32 script_op_quit(void) {
    app_request_quit();
    return 0x81;
}

/* Runs sub-opcode g_script_subop of the battle opcode through jtbl_004410D0 (128 handlers,
 * battle_script_begin first) and returns what it returns. */
s32 script_op_battle(void) {
    return jtbl_004410D0[g_script_data.args[0]]();
}

/* Starts a battle: clears the turn, the current player, game flags 0x452, 0x180-0x1FF and 0x43E,
 * the 400 records at the end of g_battle_state and the bytes g_side_bonus-D_0049245F; returns 1. */
s32 battle_script_begin(void) {
    u16 i;

    g_battle_state.vars.round = 0;
    g_battle_state.vars.side = 0;
    flag_clear(0x452);
    for (i = 0x180; i < 0x200; i++) {
        flag_clear(i);
    }
    flag_clear(0x43E);
    g_script_file_copy = 0;
    g_battle_state.players[0].unk00 = 0;
    g_battle_state.players[1].unk00 = 0;
    for (i = 0; i < 0x190; i++) {
        g_battle_state.records[i][0] = 0;
        g_battle_state.records[i][1] = 0;
        g_battle_state.records[i][2] = 0;
        g_battle_state.records[i][3] = 0;
        g_battle_state.records[i][4] = 0;
        g_battle_state.records[i][5] = 0;
        g_battle_state.records[i][6] = 0;
        g_battle_state.records[i][7] = 0;
    }
    g_side_bonus[0] = 0;
    D_00492459 = 0;
    D_0049245A = 0;
    D_0049245B = 0;
    D_0049245C = 0;
    D_0049245D = 0;
    D_0049245E = 0;
    D_0049245F = 0;
    return 1;
}

/* Ends a turn: counts every actor's 0x1F5 down to 0, calls actors_end_turn and counts the turn up
 * to 99 (and vars.unk14C up to 9999 after the first turn); returns 1. */
s32 battle_script_end_turn(void) {
    u8 i;
    UnkActor *actor = g_board_actors;

    for (i = 0; i < 32; i++, actor++) {
        if (actor->unk1F5 > 0) {
            actor->unk1F5--;
        }
    }
    actors_end_turn();
    if (g_battle_state.vars.round < 99) {
        if (g_battle_state.vars.round != 0 && g_battle_state.vars.unk14C < 9999) {
            g_battle_state.vars.unk14C++;
        }
        g_battle_state.vars.round++;
    }
    return 1;
}

/* Passes play to the next player (g_battle_player); returns 1. */
s32 script_op_next_player(void) {
    g_battle_state.vars.side++;
    return 1;
}

/* A jump table on the turn: walks 3-byte entries (offset, turn) and takes the first whose turn
 * matches or is 0xFF. */
#ifdef NON_MATCHING
s32 script_op_jump_on_turn(void) {
    u8 turn = g_battle_state.vars.round;

    for (;;) {
        u8 *op = g_script_data.code + g_script_data.pos;

        if (turn == op[2] || op[2] == 0xFF) {
            g_script_data.pos = (s16)(g_script_data.pos + ((g_script_data.code[g_script_data.pos + 1] << 8) | g_script_data.code[g_script_data.pos]));
            break;
        }
        g_script_data.pos += 3;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", script_op_jump_on_turn);
#endif

/* Jumps when the attacker's index in g_board_actors (operand bit 7: the target's) equals the
 * operand's low 7 bits. */
s32 script_op_jump_if_attack_actor(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u32 index;
    s32 sel = op[2];

    if (sel & 0x80) {
        index = ((u32)g_attack.target - (u32)g_board_actors) / sizeof(UnkActor);
    } else {
        index = ((u32)g_attack.attacker - (u32)g_board_actors) / sizeof(UnkActor);
    }
    if (index == (sel & 0x7F)) {
        g_script_data.pos = (s16)(g_script_data.pos + ((g_script_data.code[g_script_data.pos + 1] << 8) | g_script_data.code[g_script_data.pos]));
        return 1;
    }
    g_script_data.pos += 3;
    return 1;
}

/* Jumps when the attacker and the target are the two actors the operands name. */
#ifdef NON_MATCHING
s32 script_op_jump_if_attack_pair(void) {
    u8 *op = g_script_data.code + g_script_data.pos;

    if (op[2] == (u8)(((u32)g_attack.attacker - (u32)g_board_actors) / sizeof(UnkActor)) &&
        op[3] == (u8)(((u32)g_attack.target - (u32)g_board_actors) / sizeof(UnkActor))) {
        g_script_data.pos = (s16)(g_script_data.pos + ((op[1] << 8) | op[0]));
        return 1;
    }
    g_script_data.pos += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", script_op_jump_if_attack_pair);
#endif

/* Compares the turn with an operand (mode 0 ==, 1 <=, 2 >=) and jumps on a match. */
#ifdef NON_MATCHING
s32 script_op_jump_on_turn_compare(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 ok = 0;

    switch (op[2]) {
    case 0:
        if (g_battle_state.vars.round == op[3]) {
            ok = 1;
        }
        break;
    case 1:
        if (op[3] >= g_battle_state.vars.round) {
            ok = 1;
        }
        break;
    case 2:
        if (g_battle_state.vars.round >= op[3]) {
            ok = 1;
        }
        break;
    }
    if (ok) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    g_script_data.pos += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", script_op_jump_on_turn_compare);
#endif

/* Makes g_board_marker.selectedActor the current actor (D_00503230.current) and jumps when bit 0 of its card
 * byte 0x11 is set. */
s32 script_op_current_from_selected(void) {
    u16 i = g_board_marker.selectedActor;
    UnkActor *actor;

    D_00503230.current = i;
    actor = &g_board_actors[i];
    if (actor->info->bits11.bit0) {
        g_script_data.pos = (s16)(g_script_data.pos + ((g_script_data.code[g_script_data.pos + 1] << 8) | g_script_data.code[g_script_data.pos]));
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}

/* Ends the current actor's action (0xFE: the selected actor's) through actor_set_acted, clearing bit
 * 1 of its card byte 0x11 when flag 0x404 or 0x84 is set; otherwise also resets the player's 0x18
 * and calls actor_dim_if_cannot_act on the player's live actors when bit 0 of the card byte is set. The
 * exact meaning is open. */
s32 script_op_4410D0_8(void) {
    UnkActor *actor;

    if (g_script_data.code[g_script_data.pos] == 0xFE) {
        actor = &g_board_actors[D_00503230.selected];
    } else {
        actor = &g_board_actors[D_00503230.current];
    }
    if (flag_test(0x404)) {
        actor_set_acted(actor, 0);
        actor->info->bits11.bit1 = 0;
        g_script_data.pos += 1;
        return 1;
    }
    if (flag_test(0x84)) {
        flag_clear(0x84);
        actor_set_acted(actor, 0);
        actor->info->bits11.bit1 = 0;
        g_script_data.pos += 1;
        return 1;
    }
    g_battle_state.players[g_battle_state.vars.side].unk18 = 0;
    g_battle_state.players[g_battle_state.vars.side].bits1C.bit1 = 0;
    actor_set_acted(actor, 1);
    if (actor->info->bits11.bit0) {
        s32 end;
        s32 i;
        UnkActor *other;

        i = 0;
        end = 16;
        if (g_battle_state.vars.side != 0) {
            i += 16;
            end += 16;
        }
        for (other = &g_board_actors[i]; i < end; i++, other++) {
            if (other->flags & 1) {
                actor_dim_if_cannot_act(other, 30);
            }
        }
    }
    g_script_data.pos += 1;
    return 1;
}

/* Jumps when bit 1 of the current actor's card byte 0x11 is set. */
s32 script_op_4410D0_9(void) {
    UnkActor *actor = &g_board_actors[D_00503230.current];

    if (actor->info->bits11.bit1) {
        g_script_data.pos = (s16)(g_script_data.pos + ((g_script_data.code[g_script_data.pos + 1] << 8) | g_script_data.code[g_script_data.pos]));
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}

/* Sets bit 1 of the current actor's card byte 0x11; returns 1. */
#ifdef NON_MATCHING
s32 script_op_4410D0_10(void) {
    UnkActor *actor = &g_board_actors[D_00503230.current];

    actor->info->bits11.bit1 = 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", script_op_4410D0_10);
#endif

/* Makes the current actor the selected one and clears bit 1 of its card byte 0x11; returns 1. */
s32 script_op_4410D0_11(void) {
    UnkActor *actor;

    g_board_marker.selectedActor = D_00503230.current;
    actor = &g_board_actors[D_00503230.current];
    actor->info->bits11.bit1 = 0;
    return 1;
}

s32 script_op_nop_4410D0_12(void) {
    return 1;
}

/* Jumps on the target's HP against a percentage of its full HP (op[0] picks above or at-or-below). */
#ifdef NON_MATCHING
s32 script_op_jump_on_target_hp(void) {
    u8 *op = g_script_data.code + g_script_data.pos;

    if (!(g_attack.target->info->hp * 100 > op[1] * g_attack.target->maxHp)) {
        if (op[0] == 0) {
            g_script_data.pos += (s16)((op[3] << 8) | op[2]) + 2;
            return 1;
        }
    } else if (op[0] != 0) {
        g_script_data.pos += (s16)((op[3] << 8) | op[2]) + 2;
        return 1;
    }
    g_script_data.pos += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", script_op_jump_on_target_hp);
#endif

/* Saves the current actor's position, rotation, scale and flags (cur) into its saved transform,
 * with flags | 3; returns 1. */
s32 script_op_actor_save_pose(void) {
    UnkActor *actor = &g_board_actors[D_00503230.current];

    actor->saved.pos.x = actor->cur.pos.x;
    actor->saved.pos.y = actor->cur.pos.y;
    actor->saved.pos.z = actor->cur.pos.z;
    actor->saved.pos.w = actor->cur.pos.w;
    actor->saved.rot.x = actor->cur.rot.x;
    actor->saved.rot.y = actor->cur.rot.y;
    actor->saved.rot.z = actor->cur.rot.z;
    actor->saved.rot.w = actor->cur.rot.w;
    actor->saved.scale.x = actor->cur.scale.x;
    actor->saved.scale.y = actor->cur.scale.y;
    actor->saved.scale.z = actor->cur.scale.z;
    actor->saved.scale.w = actor->cur.scale.w;
    actor->saved.flags = actor->cur.flags;
    actor->saved.flags |= 3;
    return 1;
}

/* Calls actor_restore_pose on the current actor; returns 1. */
s32 script_op_4410D0_15(void) {
    actor_restore_pose(&g_board_actors[D_00503230.current]);
    return 1;
}

s32 script_op_nop_4410D0_16(void) {
    return 1;
}

s32 script_op_nop_4410D0_17(void) {
    return 1;
}

s32 script_op_nop_4410D0_18(void) {
    return 1;
}

/* Removes all 32 actors (actor_remove); returns 0x81. */
s32 script_op_actors_remove_all(void) {
    u8 i;

    for (i = 0; i < 32; i++) {
        actor_remove(i);
    }
    return 0x81;
}

/* Jumps (script_jump_switch(0)) on bit 0 of the first word of the D_004FEAA8 record the operand names,
 * set or clear by operand bit 7. */
s32 script_op_4410D0_20(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 code;

    g_script_data.pos++;
    code = *op;

    if (code & 0x80) {
        if (D_004FEAA8[code & 0x7F][0] & 1) {
            return script_jump_switch(0);
        }
    } else {
        if (!(D_004FEAA8[code & 0x7F][0] & 1)) {
            return script_jump_switch(0);
        }
    }
    g_script_data.pos += 2;
    return 1;
}

/* Jumps on an actor's HP against a percentage of its full HP, for a live actor named by an actor
 * code (op[0] 0: at or below, else at or above). */
#ifdef NON_MATCHING
s32 script_op_jump_on_actor_hp(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    UnkActor *actor = &g_board_actors[actor_resolve_code(op[1], 0)];
    u8 ok = 0;

    if (actor->flags & 1) {
        switch (op[0]) {
        case 0:
            if (!(actor->info->hp * 100 > op[2] * actor->maxHp)) {
                ok = 1;
            }
            break;
        case 1:
        default:
            if (actor->info->hp * 100 >= op[2] * actor->maxHp) {
                ok = 1;
            }
            break;
        }
    }
    if (ok) {
        g_script_data.pos += (s16)((op[4] << 8) | op[3]) + 3;
        return 1;
    }
    g_script_data.pos += 5;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", script_op_jump_on_actor_hp);
#endif

/* Makes the current actor the selected one; returns 1. */
s32 script_op_select_current(void) {
    g_board_marker.selectedActor = D_00503230.current;
    return 1;
}

/* Fades an actor out (actor_fade_alpha) and removes it once actor_is_idle; returns 0x80 until then,
 * 0x81 when removed. */
s32 script_op_actor_fade_remove(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    UnkActor *actor = &g_board_actors[op[0]];

    switch (g_script_data.step) {
    case 0:
        actor_fade_alpha(actor, 100, 0, 30, 0);
        g_script_data.step++;
        break;
    case 1:
        if (actor_is_idle(actor)) {
            actor_remove(op[0]);
            g_script_data.pos += 1;
            return 0x81;
        }
        break;
    }
    return 0x80;
}

/* Jumps when the attack flags' mode (bits 5-6) is non-zero. */
s32 script_op_4410D0_24(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 mode = g_attack.flags.mode;

    if (mode > 0) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}

/* Clears bit 2 of the attack flags (battle_script_attack sets it); returns 1. */
s32 script_op_4410D0_25(void) {
    g_attack.flags.bit2 = 0;
    return 1;
}

/* Starts an attack: the attacker and target from two actor codes, the attacker's attack record
 * matching the 16-bit attack id, the flags, then battle_attack_calc and battle_attack_roll into
 * attackerState; returns 1. */
#ifdef NON_MATCHING
s32 battle_script_attack(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u16 id = (op[4] << 8) | op[3];
    u8 attackerIndex = actor_resolve_code(op[1], 0);
    u8 targetIndex = actor_resolve_code(op[2], 0);
    u8 i;
    UnkActor *actor;
    s32 count = 1;

    g_attack.attacker = &g_board_actors[attackerIndex];
    g_attack.target = &g_board_actors[targetIndex];
    actor = g_attack.attacker;
    actor->attackIndex = 0;
    for (i = 0; i < count; i++) {
        if (actor->skills[i].bits.bit0 && actor->skills[i].id == id) {
            actor->attackIndex = i;
            break;
        }
    }
    g_attack.flags.bit1 = 0;
    g_attack.flags.mode = 3;
    g_attack.flags.bit2 = 1;
    battle_attack_calc(&g_attack.attackerState, g_attack.attacker, g_attack.target, id, 0);
    battle_attack_roll(&g_attack.attackerState, g_attack.attacker, g_attack.target, id, 0);
    g_attack.attackerState.hit = 1;
    g_script_data.pos += 5;
    g_attack.attackerState.damage = 0;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", battle_script_attack);
#endif

/* Sets bit 1 of the attack flags from an operand byte (which makes the opcodes use the target's
 * state); returns 1. */
s32 script_op_4410D0_27(void) {
    if (g_script_data.code[g_script_data.pos] != 0) {
        g_attack.flags.bit1 = 1;
    } else {
        g_attack.flags.bit1 = 0;
    }
    g_script_data.pos += 1;
    return 1;
}

s32 script_op_nop_4410D0_28(void) {
    return 1;
}

s32 script_op_nop_4410D0_29(void) {
    return 1;
}

s32 script_op_stall_4410D0_30(void) {
    return 0x80;
}

/* Returns 0x80 until func_002A9B80 is true, then calls scene_light_fade(1, 0) and returns 0x81. */
s32 script_op_4410D0_31(void) {
    if (func_002A9B80()) {
        scene_light_fade(1, 0);
        return 0x81;
    }
    return 0x80;
}

/* Jumps three ways on whether the acting side's attack hits (script_jump_switch entry 0 a hit, 1 a hit
 * in attack mode 2, 2 a miss); with attack flag bit 1 set the target's state decides (no entry 1). */
s32 script_op_jump_on_attack_hit(void) {
    if (g_attack.flags.bit1) {
        if (g_attack.targetState.hit) {
            return script_jump_switch(0);
        }
        return script_jump_switch(2);
    }
    if (g_attack.attackerState.hit) {
        if (g_attack.flags.mode == 2) {
            return script_jump_switch(1);
        }
        return script_jump_switch(0);
    }
    return script_jump_switch(2);
}

/* Jumps through a 2-byte table by the attack flags' mode (bits 5-6), to an absolute offset. */
s32 script_op_jump_on_attack_mode(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 skip = g_attack.flags.mode * 2;

    g_script_data.pos = skip + (((s16)op[skip + 1] << 8) | op[skip]) + 2;
    return 1;
}

/* Jumps when bit 2 of the attack flags is set. */
s32 script_op_4410D0_34(void) {
    u8 *op = g_script_data.code + g_script_data.pos;

    if (g_attack.flags.bit2) {
        g_script_data.pos += ((s16)op[1] << 8) | op[0];
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}

/* Jumps when bit 1 of the attack flags is set. */
s32 script_op_4410D0_35(void) {
    u8 *op = g_script_data.code + g_script_data.pos;

    if (g_attack.flags.bit1) {
        g_script_data.pos += ((s16)op[1] << 8) | op[0];
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}

s32 script_op_nop_4410D0_36(void) {
    return 1;
}

s32 script_op_nop_4410D0_37(void) {
    return 1;
}

s32 script_op_nop_4410D0_38(void) {
    return 1;
}

/* Jumps when op[3] (0xFF: the current actor) is the current actor D_00503230.current. */
#ifdef NON_MATCHING
s32 script_op_jump_if_current_actor(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 slot = (u8)(op[3] == 0xFF ? D_00503230.current : op[3]);

    if (op[2] == 0 && (u8)slot != D_00503230.current) {
        g_script_data.pos += 4;
        return 1;
    }
    if ((u8)slot == D_00503230.current) {
        g_script_data.pos += ((s16)op[1] << 8) | op[0];
        return 1;
    }
    g_script_data.pos += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", script_op_jump_if_current_actor);
#endif

s32 script_op_nop_4410D0_40(void) {
    return 1;
}

s32 script_op_nop_4410D0_41(void) {
    return 1;
}

/* Jumps when the actor an actor code names was hit: it is the target and the attacker's attack hits,
 * or it is the attacker and the target's attack hits. */
#ifdef NON_MATCHING
s32 script_op_jump_if_actor_hit(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 code = actor_resolve_code(op[3], 0);
    u32 base = (u32)g_board_actors;
    u8 target = ((u32)g_attack.target - base) / sizeof(UnkActor);
    u8 attacker = ((u32)g_attack.attacker - base) / sizeof(UnkActor);

    if (attacker == code && g_attack.targetState.hit) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    if (target == code && g_attack.attackerState.hit) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    g_script_data.pos += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", script_op_jump_if_actor_hit);
#endif

s32 script_op_nop_4410D0_43(void) {
    return 1;
}

s32 script_op_nop_4410D0_44(void) {
    return 1;
}

s32 script_op_nop_4410D0_45(void) {
    return 1;
}

s32 func_002E1800(void) {
    return 1;
}

s32 script_op_nop_4410D0_47(void) {
    return 1;
}

s32 script_op_nop_4410D0_48(void) {
    return 1;
}

/* Skips six operand bytes; returns 1. */
s32 script_op_nop_4410D0_49(void) {
    g_script_data.pos += 6;
    return 1;
}
