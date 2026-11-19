#include "common.h"
#include "game/script.h"
#include "game/actor.h"
#include "game/battle.h"
#include "game/options.h"

/* Event-script opcode handlers for the battle actors (docs/game-engine.md, "Event scripts").
 * Compiled as C++, so the func_XXXXXXXX names are declared extern "C" below. */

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
extern u8 D_00492458;
extern u8 D_00492459;
extern u8 D_0049245A;
extern u8 D_0049245B;
extern u8 D_0049245C;
extern u8 D_0049245D;
extern u8 D_0049245E;
extern u8 D_0049245F;
extern s32 D_004FE900;
extern u16 g_selected_actor;
extern u32 D_004FEAA8[][0x90];

u16 func_002AB2D0(UnkFlagsObj *obj, u16 value);
s32 func_002AB2E0(UnkFlagsObj *obj, u8 a, u8 b);
u32 pads_set_flags(UnkFlagsObj *obj, u32 mask, s32 mode);
void func_002AB330(UnkFlagsObj *obj, u8 value);
void pad_vibrate(UnkFlagsObj *obj, u8 a, s64 time, u8 b);
void app_request_quit(void);
void func_002A9A00(u8 arg0, u16 arg1);
s32 func_002A9B80(void);
s32 func_002DE550(s32 arg0);
void flag_clear(u16 flag);
s32 flag_test(u16 flag);
s32 func_003916E0(UnkActor *actor, s32 arg1); /* returns the flag it stores (game_38C400) */
void func_00396850(UnkActor *actor, s32 arg1);
void func_0032A620(UnkActor *actor);
void actors_end_turn(void);
void actor_remove(u8 slot);
s32 actor_resolve_code(s32 code, s32 start);
bool actor_is_idle(UnkActor *actor);
void func_00377C20(UnkActor *actor, s32 a, s32 b, s32 c, s32 d);
s32 func_002DF9B0(void); s32 script_op_415DF0_0(void); s32 script_op_415DF0_1(void); s32 script_op_415DF0_2(void);
s32 func_002DFB10(void); s32 script_op_415E00_0(void); s32 script_op_415E00_1(void); s32 func_002DFD00(void);
s32 func_002DFD70(void); s32 func_002DFDE0(void); s32 func_002DFED0(void); s32 func_002DFF50(void);
s32 func_002E00C0(void); s32 func_002E00E0(void); s32 battle_script_begin(void); s32 battle_script_end_turn(void);
s32 script_op_4410D0_2(void); s32 script_op_4410D0_3(void); s32 script_op_4410D0_4(void); s32 script_op_4410D0_5(void);
s32 script_op_4410D0_6(void); s32 script_op_4410D0_7(void); s32 script_op_4410D0_8(void); s32 script_op_4410D0_9(void);
s32 script_op_4410D0_10(void); s32 script_op_4410D0_11(void); s32 script_op_4410D0_12(void); s32 script_op_4410D0_13(void);
s32 script_op_4410D0_14(void); s32 script_op_4410D0_15(void); s32 script_op_4410D0_16(void); s32 script_op_4410D0_17(void);
s32 script_op_4410D0_18(void); s32 script_op_4410D0_19(void); s32 script_op_4410D0_20(void); s32 script_op_4410D0_21(void);
s32 script_op_4410D0_22(void); s32 script_op_4410D0_23(void); s32 script_op_4410D0_24(void); s32 script_op_4410D0_25(void);
s32 battle_script_attack(void); s32 script_op_4410D0_27(void); s32 script_op_4410D0_28(void); s32 script_op_4410D0_29(void);
s32 script_op_4410D0_30(void); s32 script_op_4410D0_31(void); s32 script_op_4410D0_32(void); s32 script_op_4410D0_33(void);
s32 script_op_4410D0_34(void); s32 script_op_4410D0_35(void); s32 script_op_4410D0_36(void); s32 script_op_4410D0_37(void);
s32 script_op_4410D0_38(void); s32 script_op_4410D0_39(void); s32 script_op_4410D0_40(void); s32 script_op_4410D0_41(void);
s32 script_op_4410D0_42(void); s32 script_op_4410D0_43(void); s32 script_op_4410D0_44(void); s32 script_op_4410D0_45(void);
s32 func_002E1800(void); s32 script_op_4410D0_47(void); s32 script_op_4410D0_48(void); s32 script_op_4410D0_49(void);

}

s32 func_002DF9B0(void) {
    return jtbl_00415DF0[g_script_data.args[0]]();
}

s32 script_op_415DF0_0(void) {
    func_002AB2D0(&g_pads, g_script_data.args[1]);
    g_script_data.pos -= 5;
    return 1;
}

s32 script_op_415DF0_1(void) {
    if (func_002AB2E0(&g_pads, g_script_data.args[1], g_script_data.args[2]) != 1) {
        g_script_data.pos = (s16)((g_script_data.args[4] << 8) | g_script_data.args[3]);
        g_script_data.pos += 4;
    } else {
        g_script_data.pos -= 2;
    }
    return 1;
}

s32 script_op_415DF0_2(void) {
    pads_set_flags(&g_pads, (u16)((g_script_data.args[2] << 8) | g_script_data.args[1]), g_script_data.args[3]);
    g_script_data.pos -= 3;
    return 1;
}

s32 func_002DFB10(void) {
    return jtbl_00415E00[g_script_data.args[0]]();
}

/* A count of frames (60 a second) in nanoseconds. */
inline s64 Script_frameTime(u8 frames) {
    return (s64)frames * 1000000000 / 60;
}

s32 script_op_415E00_0(void) {
    u8 a = g_script_data.args[2];
    UnkFlagsObj *obj = &g_pads;

    pad_vibrate(obj, a, Script_frameTime(g_script_data.args[1]), g_script_data.args[3]);
    return 1;
}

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

s32 func_002DFD00(void) {
    func_002AB330(&g_pads, g_script_data.args[4]);
    if (g_pad->held & (u16)((g_script_data.args[1] << 8) | g_script_data.args[0])) {
        return script_jump_table(0, 3);
    }
    return 1;
}

s32 func_002DFD70(void) {
    func_002AB330(&g_pads, g_script_data.args[4]);
    if (g_pad->pressed & (u16)((g_script_data.args[1] << 8) | g_script_data.args[0])) {
        return script_jump_table(0, 3);
    }
    return 1;
}

s32 func_002DFDE0(void) {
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

s32 func_002DFED0(void) {
    func_002AB330(&g_pads, g_script_data.args[2]);
    if (g_script_options.skipWait) {
        return 1;
    }
    return (g_pad->pressed & (u16)((g_script_data.args[1] << 8) | g_script_data.args[0])) ? 0x81 : 0x80;
}

#ifdef NON_MATCHING
s32 func_002DFF50(void) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", func_002DFF50);
#endif

s32 func_002E00C0(void) {
    app_request_quit();
    return 0x81;
}

s32 func_002E00E0(void) {
    return jtbl_004410D0[g_script_data.args[0]]();
}

s32 battle_script_begin(void) {
    u16 i;

    g_battle_state.vars.round = 0;
    g_battle_state.vars.side = 0;
    flag_clear(0x452);
    for (i = 0x180; i < 0x200; i++) {
        flag_clear(i);
    }
    flag_clear(0x43E);
    D_004FE900 = 0;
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
    D_00492458 = 0;
    D_00492459 = 0;
    D_0049245A = 0;
    D_0049245B = 0;
    D_0049245C = 0;
    D_0049245D = 0;
    D_0049245E = 0;
    D_0049245F = 0;
    return 1;
}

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

s32 script_op_4410D0_2(void) {
    g_battle_state.vars.side++;
    return 1;
}

#ifdef NON_MATCHING
s32 script_op_4410D0_3(void) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", script_op_4410D0_3);
#endif

s32 script_op_4410D0_4(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u32 index;
    s32 sel = op[2];

    if (sel & 0x80) {
        index = ((u32)D_004FE0E0.target - (u32)g_board_actors) / sizeof(UnkActor);
    } else {
        index = ((u32)D_004FE0E0.attacker - (u32)g_board_actors) / sizeof(UnkActor);
    }
    if (index == (sel & 0x7F)) {
        g_script_data.pos = (s16)(g_script_data.pos + ((g_script_data.code[g_script_data.pos + 1] << 8) | g_script_data.code[g_script_data.pos]));
        return 1;
    }
    g_script_data.pos += 3;
    return 1;
}

#ifdef NON_MATCHING
s32 script_op_4410D0_5(void) {
    u8 *op = g_script_data.code + g_script_data.pos;

    if (op[2] == (u8)(((u32)D_004FE0E0.attacker - (u32)g_board_actors) / sizeof(UnkActor)) &&
        op[3] == (u8)(((u32)D_004FE0E0.target - (u32)g_board_actors) / sizeof(UnkActor))) {
        g_script_data.pos = (s16)(g_script_data.pos + ((op[1] << 8) | op[0]));
        return 1;
    }
    g_script_data.pos += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", script_op_4410D0_5);
#endif

#ifdef NON_MATCHING
s32 script_op_4410D0_6(void) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", script_op_4410D0_6);
#endif

s32 script_op_4410D0_7(void) {
    u16 i = g_selected_actor;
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

s32 script_op_4410D0_8(void) {
    UnkActor *actor;

    if (g_script_data.code[g_script_data.pos] == 0xFE) {
        actor = &g_board_actors[D_00503230.selected];
    } else {
        actor = &g_board_actors[D_00503230.current];
    }
    if (flag_test(0x404)) {
        func_003916E0(actor, 0);
        actor->info->bits11.bit1 = 0;
        g_script_data.pos += 1;
        return 1;
    }
    if (flag_test(0x84)) {
        flag_clear(0x84);
        func_003916E0(actor, 0);
        actor->info->bits11.bit1 = 0;
        g_script_data.pos += 1;
        return 1;
    }
    g_battle_state.players[g_battle_state.vars.side].unk18 = 0;
    g_battle_state.players[g_battle_state.vars.side].bits1C.bit1 = 0;
    func_003916E0(actor, 1);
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
                func_00396850(other, 30);
            }
        }
    }
    g_script_data.pos += 1;
    return 1;
}

s32 script_op_4410D0_9(void) {
    UnkActor *actor = &g_board_actors[D_00503230.current];

    if (actor->info->bits11.bit1) {
        g_script_data.pos = (s16)(g_script_data.pos + ((g_script_data.code[g_script_data.pos + 1] << 8) | g_script_data.code[g_script_data.pos]));
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}

#ifdef NON_MATCHING
s32 script_op_4410D0_10(void) {
    UnkActor *actor = &g_board_actors[D_00503230.current];

    actor->info->bits11.bit1 = 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", script_op_4410D0_10);
#endif

s32 script_op_4410D0_11(void) {
    UnkActor *actor;

    g_selected_actor = D_00503230.current;
    actor = &g_board_actors[D_00503230.current];
    actor->info->bits11.bit1 = 0;
    return 1;
}

s32 script_op_4410D0_12(void) {
    return 1;
}

#ifdef NON_MATCHING
s32 script_op_4410D0_13(void) {
    u8 *op = g_script_data.code + g_script_data.pos;

    if (!(D_004FE0E0.target->info->unk08 * 100 > op[1] * D_004FE0E0.target->unk138)) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", script_op_4410D0_13);
#endif

s32 script_op_4410D0_14(void) {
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

s32 script_op_4410D0_15(void) {
    func_0032A620(&g_board_actors[D_00503230.current]);
    return 1;
}

s32 script_op_4410D0_16(void) {
    return 1;
}

s32 script_op_4410D0_17(void) {
    return 1;
}

s32 script_op_4410D0_18(void) {
    return 1;
}

s32 script_op_4410D0_19(void) {
    u8 i;

    for (i = 0; i < 32; i++) {
        actor_remove(i);
    }
    return 0x81;
}

s32 script_op_4410D0_20(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 code;

    g_script_data.pos++;
    code = *op;

    if (code & 0x80) {
        if (D_004FEAA8[code & 0x7F][0] & 1) {
            return func_002DE550(0);
        }
    } else {
        if (!(D_004FEAA8[code & 0x7F][0] & 1)) {
            return func_002DE550(0);
        }
    }
    g_script_data.pos += 2;
    return 1;
}

#ifdef NON_MATCHING
s32 script_op_4410D0_21(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    UnkActor *actor = &g_board_actors[actor_resolve_code(op[1], 0)];
    u8 ok = 0;

    if (actor->flags & 1) {
        switch (op[0]) {
        case 0:
            if (!(actor->info->unk08 * 100 > op[2] * actor->unk138)) {
                ok = 1;
            }
            break;
        case 1:
        default:
            if (actor->info->unk08 * 100 >= op[2] * actor->unk138) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", script_op_4410D0_21);
#endif

s32 script_op_4410D0_22(void) {
    g_selected_actor = D_00503230.current;
    return 1;
}

s32 script_op_4410D0_23(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    UnkActor *actor = &g_board_actors[op[0]];

    switch (g_script_data.step) {
    case 0:
        func_00377C20(actor, 100, 0, 30, 0);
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

s32 script_op_4410D0_24(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 mode = D_004FE0E0.flags.mode;

    if (mode > 0) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}

s32 script_op_4410D0_25(void) {
    D_004FE0E0.flags.bit2 = 0;
    return 1;
}

#ifdef NON_MATCHING
s32 battle_script_attack(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u16 id = (op[4] << 8) | op[3];
    u8 a = actor_resolve_code(op[1], 0);
    u8 b = actor_resolve_code(op[2], 0);
    u8 i;
    UnkActor *actor;
    s32 count = 1;

    D_004FE0E0.attacker = &g_board_actors[a];
    D_004FE0E0.target = &g_board_actors[b];
    actor = D_004FE0E0.attacker;
    actor->unk1C4 = 0;
    for (i = 0; i < count; i++) {
        if (actor->skills[i].bits.bit0 && actor->skills[i].id == id) {
            actor->unk1C4 = i;
            break;
        }
    }
    D_004FE0E0.flags.bit1 = 0;
    D_004FE0E0.flags.mode = 3;
    D_004FE0E0.flags.bit2 = 1;
    battle_attack_calc(&D_004FE0E0.attackerState, D_004FE0E0.attacker, D_004FE0E0.target, id, 0);
    battle_attack_roll(&D_004FE0E0.attackerState, D_004FE0E0.attacker, D_004FE0E0.target, id, 0);
    D_004FE0E0.attackerState.bit14_0 = 1;
    g_script_data.pos += 5;
    D_004FE0E0.attackerState.damage = 0;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", battle_script_attack);
#endif

s32 script_op_4410D0_27(void) {
    if (g_script_data.code[g_script_data.pos] != 0) {
        D_004FE0E0.flags.bit1 = 1;
    } else {
        D_004FE0E0.flags.bit1 = 0;
    }
    g_script_data.pos += 1;
    return 1;
}

s32 script_op_4410D0_28(void) {
    return 1;
}

s32 script_op_4410D0_29(void) {
    return 1;
}

s32 script_op_4410D0_30(void) {
    return 0x80;
}

s32 script_op_4410D0_31(void) {
    if (func_002A9B80()) {
        func_002A9A00(1, 0);
        return 0x81;
    }
    return 0x80;
}

s32 script_op_4410D0_32(void) {
    if (D_004FE0E0.flags.bit1) {
        if (D_004FE0E0.targetState.bit14_0) {
            return func_002DE550(0);
        }
        return func_002DE550(2);
    }
    if (D_004FE0E0.attackerState.bit14_0) {
        if (D_004FE0E0.flags.mode == 2) {
            return func_002DE550(1);
        }
        return func_002DE550(0);
    }
    return func_002DE550(2);
}

s32 script_op_4410D0_33(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 skip = D_004FE0E0.flags.mode * 2;

    g_script_data.pos = skip + (((s16)op[skip + 1] << 8) | op[skip]) + 2;
    return 1;
}

s32 script_op_4410D0_34(void) {
    u8 *op = g_script_data.code + g_script_data.pos;

    if (D_004FE0E0.flags.bit2) {
        g_script_data.pos += ((s16)op[1] << 8) | op[0];
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}

s32 script_op_4410D0_35(void) {
    u8 *op = g_script_data.code + g_script_data.pos;

    if (D_004FE0E0.flags.bit1) {
        g_script_data.pos += ((s16)op[1] << 8) | op[0];
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}

s32 script_op_4410D0_36(void) {
    return 1;
}

s32 script_op_4410D0_37(void) {
    return 1;
}

s32 script_op_4410D0_38(void) {
    return 1;
}

#ifdef NON_MATCHING
s32 script_op_4410D0_39(void) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", script_op_4410D0_39);
#endif

s32 script_op_4410D0_40(void) {
    return 1;
}

s32 script_op_4410D0_41(void) {
    return 1;
}

#ifdef NON_MATCHING
s32 script_op_4410D0_42(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 code = actor_resolve_code(op[3], 0);
    u32 base = (u32)g_board_actors;
    u8 target = ((u32)D_004FE0E0.target - base) / sizeof(UnkActor);
    u8 attacker = ((u32)D_004FE0E0.attacker - base) / sizeof(UnkActor);

    if (attacker == code && D_004FE0E0.targetState.bit14_0) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    if (target == code && D_004FE0E0.attackerState.bit14_0) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    g_script_data.pos += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", script_op_4410D0_42);
#endif

s32 script_op_4410D0_43(void) {
    return 1;
}

s32 script_op_4410D0_44(void) {
    return 1;
}

s32 script_op_4410D0_45(void) {
    return 1;
}

s32 func_002E1800(void) {
    return 1;
}

s32 script_op_4410D0_47(void) {
    return 1;
}

s32 script_op_4410D0_48(void) {
    return 1;
}

s32 script_op_4410D0_49(void) {
    g_script_data.pos += 6;
    return 1;
}
