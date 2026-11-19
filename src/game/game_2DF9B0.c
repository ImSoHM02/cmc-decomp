#include "common.h"
#include "game/script.h"
#include "game/actor.h"
#include "game/battle.h"
#include "game/options.h"

/* Event-script opcode handlers for the battle actors (docs/game-engine.md, "Event scripts").
 * Compiled as C++, so the func_XXXXXXXX names are declared extern "C" below. */

/* The object at D_00486550 (view; game_2A7270's UnkFlagsObj). */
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

extern UnkFlagsObj D_00486550;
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
extern u16 D_004FE966;
extern u32 D_004FEAA8[][0x90];

u16 func_002AB2D0(UnkFlagsObj *obj, u16 value);
s32 func_002AB2E0(UnkFlagsObj *obj, u8 a, u8 b);
u32 func_002AB2F0(UnkFlagsObj *obj, u32 mask, s32 mode);
void func_002AB330(UnkFlagsObj *obj, u8 value);
void func_002AA7D0(UnkFlagsObj *obj, u8 a, s64 time, u8 b);
void func_002A8E30(void);
void func_002A9A00(u8 arg0, u16 arg1);
s32 func_002A9B80(void);
s32 func_002DE550(s32 arg0);
void flag_clear(u16 flag);
s32 func_00318890(u16 flag);
s32 func_003916E0(UnkActor *actor, s32 arg1); /* returns the flag it stores (game_38C400) */
void func_00396850(UnkActor *actor, s32 arg1);
void func_0032A620(UnkActor *actor);
void func_0032C5D0(void);
void actor_remove(u8 slot);
s32 actor_resolve_code(s32 code, s32 start);
bool func_0032E3D0(UnkActor *actor);
void func_00377C20(UnkActor *actor, s32 a, s32 b, s32 c, s32 d);
s32 func_002DF9B0(void); s32 func_002DF9E0(void); s32 func_002DFA20(void); s32 func_002DFAB0(void);
s32 func_002DFB10(void); s32 func_002DFB40(void); s32 func_002DFBE0(void); s32 func_002DFD00(void);
s32 func_002DFD70(void); s32 func_002DFDE0(void); s32 func_002DFED0(void); s32 func_002DFF50(void);
s32 func_002E00C0(void); s32 func_002E00E0(void); s32 battle_script_begin(void); s32 battle_script_end_turn(void);
s32 func_002E02F0(void); s32 func_002E0310(void); s32 func_002E0390(void); s32 func_002E0470(void);
s32 func_002E0540(void); s32 func_002E0630(void); s32 func_002E06D0(void); s32 func_002E0930(void);
s32 func_002E09D0(void); s32 func_002E0A20(void); s32 func_002E0A70(void); s32 func_002E0A80(void);
s32 func_002E0B70(void); s32 func_002E0C10(void); s32 func_002E0C50(void); s32 func_002E0C60(void);
s32 func_002E0C70(void); s32 func_002E0C80(void); s32 func_002E0CD0(void); s32 func_002E0DA0(void);
s32 func_002E0EF0(void); s32 func_002E0F10(void); s32 func_002E0FE0(void); s32 func_002E1050(void);
s32 battle_script_attack(void); s32 func_002E1280(void); s32 func_002E1300(void); s32 func_002E1310(void);
s32 func_002E1320(void); s32 func_002E1330(void); s32 func_002E1370(void); s32 func_002E1420(void);
s32 func_002E1480(void); s32 func_002E14F0(void); s32 func_002E1560(void); s32 func_002E1570(void);
s32 func_002E1580(void); s32 func_002E1590(void); s32 func_002E1660(void); s32 func_002E1670(void);
s32 func_002E1680(void); s32 func_002E17D0(void); s32 func_002E17E0(void); s32 func_002E17F0(void);
s32 func_002E1800(void); s32 func_002E1810(void); s32 func_002E1820(void); s32 func_002E1830(void);

}

s32 func_002DF9B0(void) {
    return jtbl_00415DF0[g_script_data.args[0]]();
}

s32 func_002DF9E0(void) {
    func_002AB2D0(&D_00486550, g_script_data.args[1]);
    g_script_data.pos -= 5;
    return 1;
}

s32 func_002DFA20(void) {
    if (func_002AB2E0(&D_00486550, g_script_data.args[1], g_script_data.args[2]) != 1) {
        g_script_data.pos = (s16)((g_script_data.args[4] << 8) | g_script_data.args[3]);
        g_script_data.pos += 4;
    } else {
        g_script_data.pos -= 2;
    }
    return 1;
}

s32 func_002DFAB0(void) {
    func_002AB2F0(&D_00486550, (u16)((g_script_data.args[2] << 8) | g_script_data.args[1]), g_script_data.args[3]);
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

s32 func_002DFB40(void) {
    u8 a = g_script_data.args[2];
    UnkFlagsObj *obj = &D_00486550;

    func_002AA7D0(obj, a, Script_frameTime(g_script_data.args[1]), g_script_data.args[3]);
    return 1;
}

#ifdef NON_MATCHING
s32 func_002DFBE0(void) {
    if (g_script_data.timer2 == 0.0f) {
        g_script_data.timer2 = Script_frameTime(g_script_data.args[1]);
        func_002AA7D0(&D_00486550, g_script_data.args[2], g_script_data.timer2, g_script_data.args[3]);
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
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", func_002DFBE0);
#endif

s32 func_002DFD00(void) {
    func_002AB330(&D_00486550, g_script_data.args[4]);
    if (g_pad->held & (u16)((g_script_data.args[1] << 8) | g_script_data.args[0])) {
        return script_jump_table(0, 3);
    }
    return 1;
}

s32 func_002DFD70(void) {
    func_002AB330(&D_00486550, g_script_data.args[4]);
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
    func_002AB330(&D_00486550, g_script_data.args[2]);
    if (g_script_options.skipWait) {
        return 1;
    }
    return (g_pad->pressed & (u16)((g_script_data.args[1] << 8) | g_script_data.args[0])) ? 0x81 : 0x80;
}

#ifdef NON_MATCHING
s32 func_002DFF50(void) {
    func_002AB330(&D_00486550, g_script_data.args[4]);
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
    func_002A8E30();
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
    func_0032C5D0();
    if (g_battle_state.vars.round < 99) {
        if (g_battle_state.vars.round != 0 && g_battle_state.vars.unk14C < 9999) {
            g_battle_state.vars.unk14C++;
        }
        g_battle_state.vars.round++;
    }
    return 1;
}

s32 func_002E02F0(void) {
    g_battle_state.vars.side++;
    return 1;
}

#ifdef NON_MATCHING
s32 func_002E0310(void) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", func_002E0310);
#endif

s32 func_002E0390(void) {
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
s32 func_002E0470(void) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", func_002E0470);
#endif

#ifdef NON_MATCHING
s32 func_002E0540(void) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", func_002E0540);
#endif

s32 func_002E0630(void) {
    u16 i = D_004FE966;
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

s32 func_002E06D0(void) {
    UnkActor *actor;

    if (g_script_data.code[g_script_data.pos] == 0xFE) {
        actor = &g_board_actors[D_00503230.selected];
    } else {
        actor = &g_board_actors[D_00503230.current];
    }
    if (func_00318890(0x404)) {
        func_003916E0(actor, 0);
        actor->info->bits11.bit1 = 0;
        g_script_data.pos += 1;
        return 1;
    }
    if (func_00318890(0x84)) {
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

s32 func_002E0930(void) {
    UnkActor *actor = &g_board_actors[D_00503230.current];

    if (actor->info->bits11.bit1) {
        g_script_data.pos = (s16)(g_script_data.pos + ((g_script_data.code[g_script_data.pos + 1] << 8) | g_script_data.code[g_script_data.pos]));
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}

#ifdef NON_MATCHING
s32 func_002E09D0(void) {
    UnkActor *actor = &g_board_actors[D_00503230.current];

    actor->info->bits11.bit1 = 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", func_002E09D0);
#endif

s32 func_002E0A20(void) {
    UnkActor *actor;

    D_004FE966 = D_00503230.current;
    actor = &g_board_actors[D_00503230.current];
    actor->info->bits11.bit1 = 0;
    return 1;
}

s32 func_002E0A70(void) {
    return 1;
}

#ifdef NON_MATCHING
s32 func_002E0A80(void) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", func_002E0A80);
#endif

s32 func_002E0B70(void) {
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

s32 func_002E0C10(void) {
    func_0032A620(&g_board_actors[D_00503230.current]);
    return 1;
}

s32 func_002E0C50(void) {
    return 1;
}

s32 func_002E0C60(void) {
    return 1;
}

s32 func_002E0C70(void) {
    return 1;
}

s32 func_002E0C80(void) {
    u8 i;

    for (i = 0; i < 32; i++) {
        actor_remove(i);
    }
    return 0x81;
}

s32 func_002E0CD0(void) {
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
s32 func_002E0DA0(void) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", func_002E0DA0);
#endif

s32 func_002E0EF0(void) {
    D_004FE966 = D_00503230.current;
    return 1;
}

s32 func_002E0F10(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    UnkActor *actor = &g_board_actors[op[0]];

    switch (g_script_data.step) {
    case 0:
        func_00377C20(actor, 100, 0, 30, 0);
        g_script_data.step++;
        break;
    case 1:
        if (func_0032E3D0(actor)) {
            actor_remove(op[0]);
            g_script_data.pos += 1;
            return 0x81;
        }
        break;
    }
    return 0x80;
}

s32 func_002E0FE0(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 mode = D_004FE0E0.flags.mode;

    if (mode > 0) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}

s32 func_002E1050(void) {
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
    func_0032C250(&D_004FE0E0.attackerState, D_004FE0E0.attacker, D_004FE0E0.target, id, 0);
    func_0032C290(&D_004FE0E0.attackerState, D_004FE0E0.attacker, D_004FE0E0.target, id, 0);
    D_004FE0E0.attackerState.bit14_0 = 1;
    g_script_data.pos += 5;
    D_004FE0E0.attackerState.damage = 0;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", battle_script_attack);
#endif

s32 func_002E1280(void) {
    if (g_script_data.code[g_script_data.pos] != 0) {
        D_004FE0E0.flags.bit1 = 1;
    } else {
        D_004FE0E0.flags.bit1 = 0;
    }
    g_script_data.pos += 1;
    return 1;
}

s32 func_002E1300(void) {
    return 1;
}

s32 func_002E1310(void) {
    return 1;
}

s32 func_002E1320(void) {
    return 0x80;
}

s32 func_002E1330(void) {
    if (func_002A9B80()) {
        func_002A9A00(1, 0);
        return 0x81;
    }
    return 0x80;
}

s32 func_002E1370(void) {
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

s32 func_002E1420(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 skip = D_004FE0E0.flags.mode * 2;

    g_script_data.pos = skip + (((s16)op[skip + 1] << 8) | op[skip]) + 2;
    return 1;
}

s32 func_002E1480(void) {
    u8 *op = g_script_data.code + g_script_data.pos;

    if (D_004FE0E0.flags.bit2) {
        g_script_data.pos += ((s16)op[1] << 8) | op[0];
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}

s32 func_002E14F0(void) {
    u8 *op = g_script_data.code + g_script_data.pos;

    if (D_004FE0E0.flags.bit1) {
        g_script_data.pos += ((s16)op[1] << 8) | op[0];
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}

s32 func_002E1560(void) {
    return 1;
}

s32 func_002E1570(void) {
    return 1;
}

s32 func_002E1580(void) {
    return 1;
}

#ifdef NON_MATCHING
s32 func_002E1590(void) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", func_002E1590);
#endif

s32 func_002E1660(void) {
    return 1;
}

s32 func_002E1670(void) {
    return 1;
}

#ifdef NON_MATCHING
s32 func_002E1680(void) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_2DF9B0", func_002E1680);
#endif

s32 func_002E17D0(void) {
    return 1;
}

s32 func_002E17E0(void) {
    return 1;
}

s32 func_002E17F0(void) {
    return 1;
}

s32 func_002E1800(void) {
    return 1;
}

s32 func_002E1810(void) {
    return 1;
}

s32 func_002E1820(void) {
    return 1;
}

s32 func_002E1830(void) {
    g_script_data.pos += 6;
    return 1;
}
