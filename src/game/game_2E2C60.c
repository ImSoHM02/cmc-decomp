#include "common.h"
#include "game/script.h"
#include "game/actor.h"
#include "game/ai.h"
#include "game/battle.h"
#include "game/ranks.h"

/* Event-script opcode handlers: attack setup, jumps on the attack result and the actors' AI
 * settings (docs/game-engine.md, "Event scripts"). Compiled as C++, so the func_XXXXXXXX names
 * are declared extern "C" below. */

/* A board size: its width and height in cells (view, as game_2E1850). */
typedef struct BoardGrid {
    /* 0x0 */ s8 x;
    /* 0x1 */ s8 z;
} BoardGrid;

/* The board at g_board (view, as game_2E1850). */
typedef struct Board {
    /* 0x00 */ char pad00[4];
    /* 0x04 */ BoardGrid *sizes[8];
    /* 0x24 */ s32 size;
} Board;

extern u8 D_00490731[][0x2E];
extern u8 D_00490732[][0x2E];
extern u8 D_0049073A[][0x2E];
extern u8 D_00490742[][0x2E];
extern u8 D_0049074A[][0x2E];
extern u8 D_00490752[][0x2E];
extern u8 D_00490753[][0x2E];
extern u8 D_00490754[][0x2E];
extern u8 D_00490755[][0x2E];
extern "C" {

extern s32 (*jtbl_00415E10[])(void);
extern s32 (*jtbl_00415E80[])(void);

extern u16 g_pad_held;
extern u16 g_selected_actor;
extern u16 D_004FE968;
extern u32 D_004FEAA8[];
extern UnkActor D_00502DB0;
extern s16 D_00504090;
extern Board *g_board;
extern UnkAI *g_battle_ai;
extern u8 D_005097C1[];
extern u8 D_005097C2[];
extern u8 D_005097C3[];
extern u16 D_005097C4[];
extern u16 D_005097C6[];
extern u16 D_00509840;
extern u16 D_00509842;
extern u16 D_00509844;
extern u16 D_00509846;
extern u16 D_00509848;
extern u16 D_0050984A;
extern u8 D_005098AC;
extern u8 D_005098AD;
extern u8 D_005098EE;
extern u8 D_005098EF;
extern u8 D_005098F0;

s32 func_00318890(u16 flag);
void func_00326970(void);
void func_00326A50(void);
s32 func_0032C5C0(u16 id, s32 arg1);
s32 func_0032D150(UnkActor *actor, UnkActor *target);
s32 func_0032DE20(s32 arg0);
void actor_remove(s32 arg0);
s32 actor_resolve_code(s32 code, s32 start);
s32 func_003BEF40(UnkAI *ai, s32 a, s32 b, s32 c, s8 x, s8 z, s8 x2, s8 z2);
void func_002FED90(s32 arg0, s32 arg1);

s32 script_op_4410D0_114(void); s32 script_op_4410D0_115(void); s32 script_op_4410D0_116(void); s32 script_op_4410D0_117(void);
s32 script_op_4410D0_118(void); s32 script_op_4410D0_119(void); s32 script_op_4410D0_120(void); s32 script_op_4410D0_121(void);
s32 script_op_4410D0_122(void); s32 script_op_4410D0_123(void); s32 script_op_4410D0_124(void); s32 script_op_4410D0_125(void);
s32 script_op_4410D0_126(void); s32 script_op_4410D0_127(void); s32 func_002E2FB0(void); s32 script_op_attack_setup(void);
s32 script_op_415E10_1(void); s32 script_op_415E10_2(void); s32 script_op_415E10_3(void); s32 script_op_415E10_4(void);
s32 script_op_415E10_5(void); s32 script_op_attack_select(void); s32 script_op_415E10_7(void); s32 script_op_415E10_8(void);
s32 script_op_415E10_9(void); s32 script_op_415E10_10(void); s32 script_op_415E10_11(void); s32 script_op_415E10_12(void);
s32 script_op_415E10_13(void); s32 script_op_415E10_14(void); s32 script_op_415E10_15(void); s32 script_op_415E10_16(void);
s32 script_op_415E10_17(void); s32 script_op_415E10_18(void); s32 script_op_415E10_19(void); s32 script_op_415E10_20(void);
s32 script_op_415E10_21(void); s32 script_op_415E10_22(void); s32 script_op_415E10_23(void); s32 script_op_415E10_24(void);
s32 func_002E4CA0(void); s32 func_002E4CE0(void); s32 script_op_415E80_0(void); s32 script_op_415E80_1(void);
s32 script_op_415E80_2(void); s32 script_op_415E80_3(void); s32 script_op_415E80_4(void); s32 script_op_415E80_5(void);
s32 script_op_ai_reset(void); s32 script_op_415E80_7(void); s32 script_op_415E80_8(void); s32 script_op_415E80_9(void);
s32 script_op_415E80_10(void); s32 script_op_ai_add_order(void); s32 script_op_415E80_12(void); s32 script_op_415E80_13(void);
s32 script_op_415E80_14(void); s32 script_op_415E80_15(void); s32 script_op_415E80_16(void); s32 script_op_ai_list_add(void);
s32 script_op_415E80_18(void); s32 script_op_415E80_19(void); s32 func_002E7C10(void); s32 func_002E7CA0(void);
}

s32 script_op_4410D0_114(void) {
    return 1;
}

s32 script_op_4410D0_115(void) {
    g_script_data.pos += 1;
    return 1;
}

s32 script_op_4410D0_116(void) {
    g_script_data.pos += 2;
    return 1;
}

s32 script_op_4410D0_117(void) {
    D_0049BF58.bank = 0x83;
    D_0049BF58.alt = 0;
    if (func_00318890(0x43A)) {
        D_0049BF58.sound = (D_00504090 & 0x3FF) + 0x100;
    } else {
        D_0049BF58.sound = (s16)D_004FE0E0.attacker->info->id + 0x100;
    }
    if (func_00318890(0x481)) {
        D_0049BF58.sound = (s16)D_004FE0E0.attacker->info->id + 0x22C;
    }
    return 1;
}

s32 script_op_4410D0_118(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 index = actor_resolve_code(op[0], 0);
    s32 id = (u16)((op[2] << 8) | op[1]);
    UnkActor *actor = &g_board_actors[index];

    if (id == actor->info->id) {
        g_script_data.pos = (s16)((op[4] << 8) | op[3]);
    }
    g_script_data.pos += 5;
    return 1;
}

s32 script_op_4410D0_119(void) {
    D_0049BF58.bank = 0x83;
    D_0049BF58.alt = 1;
    if (func_00318890(0x43A)) {
        D_0049BF58.sound = (D_00504090 & 0x3FF) + 0x100;
    } else {
        D_0049BF58.sound = (s16)D_004FE0E0.attacker->info->id + 0x100;
    }
    if (func_00318890(0x481)) {
        D_0049BF58.sound = (s16)D_004FE0E0.attacker->info->id + 0x22C;
    }
    return 1;
}

s32 script_op_4410D0_120(void) {
    return 1;
}

s32 script_op_4410D0_121(void) {
    return 1;
}

s32 script_op_4410D0_122(void) {
    return 1;
}

s32 script_op_4410D0_123(void) {
    return 1;
}

s32 script_op_4410D0_124(void) {
    return 1;
}

s32 script_op_4410D0_125(void) {
    return 1;
}

s32 script_op_4410D0_126(void) {
    return 1;
}

#ifdef NON_MATCHING
/* Counts the live actors of each side into the player records. */
s32 script_op_4410D0_127(void) {
    u8 count = 0;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (g_board_actors[i].flags & 1) {
            count++;
        }
    }
    g_battle_state.players[0].unk0F = count;
    count = 0;
    for (i = 16; i < 32; i++) {
        if (g_board_actors[i].flags & 1) {
            count++;
        }
    }
    g_battle_state.players[1].unk0F = count;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_4410D0_127);
#endif

s32 func_002E2FB0(void) {
    return jtbl_00415E10[g_script_data.args[0]]();
}

s32 script_op_attack_setup(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 a = actor_resolve_code(op[0], 0);
    s32 b = actor_resolve_code(op[1], 0);
    u8 attack = op[2];
    s32 counter = op[3];
    UnkActor *attacker = &g_board_actors[a];
    UnkActor *target;

    D_004FE0E0.attacker = attacker;
    target = &g_board_actors[b];
    D_004FE0E0.target = target;
    D_004FE0E0.attacker2 = attacker;
    D_004FE0E0.target2 = target;
    attacker->unk1C4 = attack;
    target->unk1C4 = counter;
    func_00326970();
    D_004FE0E0.flags.side = func_0032D150(attacker, target);
    attacker->unk1C5 = 0;
    target->unk1C5 = D_004FE0E0.flags.side;
    if (counter < 0xFF) {
        D_004FE0E0.flags.mode = 0;
    } else {
        D_004FE0E0.flags.mode = 2;
    }
    g_script_data.pos += 4;
    return 1;
}

s32 script_op_415E10_1(void) {
    return 1;
}

s32 script_op_415E10_2(void) {
    return 1;
}

s32 script_op_415E10_3(void) {
    return 0x80;
}

s32 script_op_415E10_4(void) {
    return 1;
}

s32 script_op_415E10_5(void) {
    g_script_data.pos += 2;
    return 1;
}

s32 script_op_attack_select(void) {
    UnkActor *a;
    UnkActor *b;

    switch (g_script_data.code[g_script_data.pos]) {
    case 0:
        if (D_004FE968 != 0xFFFF) {
            D_004FE0E0.target = &g_board_actors[g_selected_actor];
        } else {
            D_004FE0E0.target = &D_00502DB0;
        }
        break;
    case 1:
        D_004FE0E0.attacker = &g_board_actors[D_00503230.current];
        break;
    case 2:
        a = D_004FE0E0.attacker;
        b = D_004FE0E0.target;
        D_004FE0E0.attacker = b;
        D_004FE0E0.target = a;
        a = D_004FE0E0.attacker2;
        b = D_004FE0E0.target2;
        D_004FE0E0.attacker2 = b;
        D_004FE0E0.target2 = a;
        break;
    case 3:
        break;
    case 4:
        D_004FE0E0.target = &g_board_actors[g_selected_actor];
        break;
    }
    g_script_data.pos += 1;
    return 1;
}

#ifdef NON_MATCHING
/* Jumps by the entry of a count-terminated table for op[0]'s actor. */
s32 script_op_415E10_7(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u32 index;
    s32 count;
    s32 i;

    if (op[0]) {
        index = ((u32)D_004FE0E0.attacker - (u32)g_board_actors) / sizeof(UnkActor);
    } else {
        index = ((u32)D_004FE0E0.target - (u32)g_board_actors) / sizeof(UnkActor);
    }
    count = 0;
    i = 0;
    for (;;) {
        if (op[i + 1] == 0xFF && op[i + 2] == 0xFF) {
            break;
        }
        i += 2;
        count++;
    }
    if (D_004FE0E0.attackerState.damage < D_004FE0E0.attacker->info->unk08) {
        s32 next = index * 2;

        g_script_data.stack[g_script_data.depth++] = op + (count + 1) * 2 + 1;
        g_script_data.pos += next + (((s16)(op[next + 2] << 8)) | op[next + 1]) + 1;
    } else {
        g_script_data.pos += (count + 1) * 2 + 1;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_415E10_7);
#endif

s32 script_op_415E10_8(void) {
    func_00326A50();
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_415E10_9);

extern "C" {
bool func_0032E3D0(UnkActor *actor);
void *memcpy(void *dst, const void *src, u32 size);
void *memset(void *p, s32 value, u32 size);
}
INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_415E10_10);

s32 script_op_415E10_11(void) {
    u8 *op = g_script_data.code + g_script_data.pos;

    if (op[0]) {
        if (D_004FE0E0.timer < (u16)((op[2] << 8) | op[1])) {
            return 0x80;
        }
        g_script_data.pos += 3;
        return 1;
    }
    g_script_data.pos += 1;
    D_004FE0E0.timer = 0;
    return 1;
}

s32 script_op_415E10_12(void) {
    u8 *op = g_script_data.code + g_script_data.pos;

    if (D_004FE0E0.flags.bit0) {
        g_script_data.pos += ((s16)op[1] << 8) | op[0];
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}

s32 script_op_415E10_13(void) {
    return 0x80;
}

s32 script_op_415E10_14(void) {
    return func_0032DE20((u8)(D_004FE0E0.target->entry - 0x10)) != 0 ? 0x81 : 0x80;
}

s32 script_op_415E10_15(void) {
    return 0x80;
}

s32 script_op_415E10_16(void) {
    return 0x80;
}

s32 script_op_415E10_17(void) {
    return 0x80;
}

s32 script_op_415E10_18(void) {
    return 0x80;
}

s32 script_op_415E10_19(void) {
    s32 i = g_script_data.code[g_script_data.pos];
    UnkActor *actor;

    if (i == 0xFF) {
        actor = D_004FE0E0.target;
        i = ((u32)actor - (u32)g_board_actors) / sizeof(UnkActor);
    } else {
        actor = &g_board_actors[i];
    }
    if (actor->info->owner == 3) {
        actor_remove((u8)i);
        g_script_data.pos += 1;
        return 1;
    }
    if (g_script_data.step != 0) {
        return 0x80;
    }
    if (!(D_004FEAA8[i * 0x90] & 1)) {
        g_script_data.pos += 1;
        return 1;
    }
    func_002FED90(0x201, 0x78);
    actor_remove((u8)i);
    g_script_data.pos += 1;
    return 1;
}

s32 script_op_415E10_20(void) {
    return 0x80;
}

#ifdef NON_MATCHING
/* Script opcode: runs the attack on each actor of D_004FE0E0.order in turn, by sub-op op[0]:
 * 0 starts at the first; 1 takes the next one as the target (op[2..1] jumps when none is left,
 * skips 2 more bytes when func_0032E3D0 accepts it, returns 0 to stop otherwise); 2 computes
 * the attack of the attacker on it (mode 1 or 2 by which of the two works better); 3 saves the
 * two states for the entry, 4 restores them. */
s32 script_op_415E10_21(void) {
    u8 *op = g_script_data.code + g_script_data.pos;

    switch (op[0]) {
    case 0:
        g_script_data.pos += 1;
        D_004FE0E0.index = 0;
        break;
    case 1:
        if (D_004FE0E0.index == D_004FE0E0.count) {
            g_script_data.pos += ((s16)op[2] << 8) | op[1];
            g_script_data.pos += 1;
            break;
        }
        D_004FE0E0.target = &g_board_actors[D_004FE0E0.order[D_004FE0E0.index]];
        D_004FE0E0.index++;
        if (func_0032E3D0(D_004FE0E0.target)) {
            g_script_data.pos += 3;
            break;
        }
        return 0;
    case 2: {
        UnkActor *attacker = D_004FE0E0.attacker;
        UnkActor *target = D_004FE0E0.target;
        UnkSlotState first;
        UnkSlotState second;
        s32 attack;

        memset(&D_004FE0E0.attackerState, 0, 0x1C);
        memset(&D_004FE0E0.targetState, 0, 0x1C);
        D_004FE0E0.flags.bit1 = 0;
        D_004FE0E0.flags.side = func_0032D150(attacker, target);
        attack = attacker->skills[attacker->unk1C4].id;
        if (D_004FE0E0.flags.side == 2) {
            D_004FE0E0.flags.mode = 1;
        } else {
            D_004FE0E0.flags.mode = 1;
            func_0032C250(&first, attacker, target, attack, 0);
            D_004FE0E0.flags.mode = 2;
            func_0032C250(&second, attacker, target, attack, 0);
            if (first.unk0E >= 100) {
                D_004FE0E0.flags.mode = 2;
            } else if (second.damage >= target->info->unk08) {
                D_004FE0E0.flags.mode = 1;
            } else if (second.damage * second.unk0E > first.damage * first.unk0E) {
                D_004FE0E0.flags.mode = 1;
            } else {
                D_004FE0E0.flags.mode = 2;
            }
        }
        func_0032C250(&D_004FE0E0.attackerState, D_004FE0E0.attacker, D_004FE0E0.target, attack, 0);
        func_0032C290(&D_004FE0E0.attackerState, D_004FE0E0.attacker, D_004FE0E0.target, attack, 0);
        g_script_data.pos += 1;
        break;
    }
    case 3:
        memcpy(&D_004FE0E0.saved[D_004FE0E0.index - 1], &D_004FE0E0.attackerState, 0x1C);
        memcpy(&D_004FE0E0.saved2[D_004FE0E0.index - 1], &D_004FE0E0.targetState, 0x1C);
        g_script_data.pos += 1;
        break;
    case 4:
        memcpy(&D_004FE0E0.attackerState, &D_004FE0E0.saved[D_004FE0E0.index - 1], 0x1C);
        memcpy(&D_004FE0E0.targetState, &D_004FE0E0.saved2[D_004FE0E0.index - 1], 0x1C);
        g_script_data.pos += 1;
        break;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_415E10_21);
#endif

s32 script_op_415E10_22(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    UnkActor *actor = &g_board_actors[D_00503230.current];
    s32 n = (u16)func_0032C5C0(actor->skills[actor->unk1C4].id, 0x11) * 2;

    g_script_data.pos += ((s16)op[n + 1] << 8) | op[n];
    g_script_data.pos += n;
    return 1;
}

#ifdef NON_MATCHING
s32 script_op_415E10_23(void) {
    UnkSlotState *state = &D_004FE0E0.attackerState;
    u8 *op = g_script_data.code + g_script_data.pos;

    if (state->unk0A == 0 || !state->bit14_0) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_415E10_23);
#endif

s32 script_op_415E10_24(void) {
    g_script_data.pos += 2;
    return 1;
}

s32 func_002E4CA0(void) {
    if (g_script_data.args[0] != 0xFF) {
        g_battle_state.vars.unk186 = g_script_data.args[0];
    }
    if (g_script_data.args[1] != 0xFF) {
        g_battle_state.vars.unk187 = g_script_data.args[1];
    }
    return 1;
}

s32 func_002E4CE0(void) {
    return jtbl_00415E80[g_script_data.args[0]]();
}

INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_415E80_0);

#ifdef NON_MATCHING
/* Sets an actor's AI kind op[1]. Kinds above 0x14 use byte 1 and clear byte 5; kind 3 takes the
 * actor's cell as the anchor unless the old kind was 10-15. */
s32 script_op_415E80_1(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i = op[0];
    u8 kind = op[1];

    if (i < 0x20) {
        UnkActor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !actor->info->bits10.bit4) {
            s32 k = kind;

            if (k >= 0x15) {
                g_battle_state.ai.params[i].byte1 = kind;
                g_battle_state.ai.params[i].byte5 = 0xFF;
            } else {
                if (k == 3) {
                    s32 old = g_battle_state.ai.params[i].kind;

                    if (old < 10 || old > 0xF) {
                        f32 ten = 10.0f;

                        g_battle_state.ai.params[i].x = actor->cur.pos.x / ten;
                        g_battle_state.ai.params[i].z = actor->cur.pos.z / ten;
                    }
                }
                g_battle_state.ai.params[i].kind = kind;
                g_battle_state.ai.params[i].arg = 0xFF;
            }
        }
    }
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_415E80_1);
#endif

s32 script_op_415E80_2(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i = op[0];
    u8 kind = op[1];
    s32 x = (s8)op[2];
    s32 z = (s8)op[3];

    if (i < 0x20) {
        UnkActor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !actor->info->bits10.bit4) {
            g_battle_state.ai.params[i].kind = kind;
            g_battle_state.ai.params[i].x = x;
            g_battle_state.ai.params[i].z = z;
        }
    }
    g_script_data.pos += 4;
    return 1;
}

s32 script_op_415E80_3(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i = op[0];
    u8 kind = op[1];
    u8 arg = op[2];

    if (i < 0x20) {
        UnkActor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !actor->info->bits10.bit4) {
            g_battle_state.ai.params[i].kind = kind;
            g_battle_state.ai.params[i].arg = arg;
        }
    }
    g_script_data.pos += 3;
    return 1;
}

/* Sets an actor's AI byte 2 to op[1]. */
s32 script_op_415E80_4(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i = op[0];
    u8 value = op[1];

    if (i < 0x20) {
        UnkActor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !actor->info->bits10.bit4) {
            g_battle_state.ai.params[i].byte2 = value;
        }
    }
    g_script_data.pos += 2;
    return 1;
}

s32 script_op_415E80_5(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i = op[2];
    s32 kind = op[3];

    if (g_battle_state.ai.params[i].kind == kind) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    g_script_data.pos += 4;
    return 1;
}

#ifdef NON_MATCHING
/* Resets every actor's AI settings and the order list. */
s32 script_op_ai_reset(void) {
    s32 i;

    for (i = 0; i < 32; i++) {
        UnkAIParam *param = &g_battle_state.ai.params[i];

        param->kind = 0;
        param->byte1 = 0;
        param->byte2 = 0;
        param->level = 6;
        param->arg = 0;
        param->byte5 = 0;
        param->x = 0;
        param->z = 0;
        param->counts = 0;
        param->byte9 = 0;
        param->orderA = 0xFF;
        param->orderB = 0xFF;
        param->valueA = 0;
        param->valueB = 0;
        D_005097C0.unk8C[i] = 0;
        D_005097C0.unkAC[i] = 0;
        D_005097C0.unkCC[i] = 0xFF;
    }
    D_00509844 = 100;
    D_00509846 = 100;
    D_00509848 = 100;
    D_0050984A = 100;
    D_005098AD = 99;
    D_005098AC = 0;
    D_005098F0 = 0xFF;
    D_005098EF = 0xFF;
    D_005098EE = 0xFF;
    D_00509840 = 0;
    D_00509842 = 0;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_ai_reset);
#endif

#ifdef NON_MATCHING
/* Moves each actor's pending order count (low nibble) to the running one (high nibble). */
s32 script_op_415E80_7(void) {
    s32 i;

    for (i = 0; i < 32; i++) {
        g_battle_state.ai.params[i].counts <<= 4;
    }
    D_005098AD = D_005098AC;
    D_005098AC = 0;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_415E80_7);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_415E80_8);

INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_415E80_9);

/* Sets an actor's AI byte 3 to op[1]. */
s32 script_op_415E80_10(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i = op[0];
    u8 value = op[1];

    if (i < 0x20) {
        UnkActor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !actor->info->bits10.bit4) {
            g_battle_state.ai.params[i].level = value;
        }
    }
    g_script_data.pos += 2;
    return 1;
}

#ifdef NON_MATCHING
/* Appends an order to the AI's list: actor op[0], kind op[1], arguments op[2..4]. */
s32 script_op_ai_add_order(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 actor = op[0];
    u8 a = op[2];
    u8 b = op[3];
    u8 c = op[4];
    s32 kind = op[1];

    if (actor < 0x20) {
        u16 n = D_00509842;

        D_005097C0.orders[n][0] = actor;
        D_005097C1[n * 8] = a;
        D_005097C2[n * 8] = b;
        D_005097C3[n * 8] = c;
        switch (kind) {
        case 0:
            D_005097C4[n * 4] = 0x21;
            D_005097C6[n * 4] = 1;
            break;
        case 1:
            D_005097C4[n * 4] = 0x25;
            D_005097C6[n * 4] = 2;
            break;
        case 2:
            D_005097C4[n * 4] = 0x23;
            D_005097C6[n * 4] = 3;
            break;
        case 3:
            D_005097C4[n * 4] = 0x29;
            D_005097C6[n * 4] = 4;
            break;
        case 4:
            D_005097C4[n * 4] = 0x21;
            D_005097C6[n * 4] = 5;
            break;
        case 5:
            D_005097C4[n * 4] = 0x21;
            D_005097C6[n * 4] = 6;
            break;
        }
        D_00509842++;
    }
    g_script_data.pos += 5;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_ai_add_order);
#endif

/* Jumps by op[2..3] when func_003BEF40 finds something for op[0..2] on the whole board. */
s32 script_op_415E80_12(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    Board *board = g_board;
    BoardGrid *size = board->sizes[board->size];

    if (func_003BEF40(g_battle_ai, op[0], op[1], op[2], 0, 0, size->x, size->z)) {
        g_script_data.pos = (s16)((op[3] << 8) | op[2]);
        g_script_data.pos += 4;
        return 1;
    }
    g_script_data.pos += 5;
    return 1;
}

#ifdef NON_MATCHING
s32 script_op_415E80_13(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    Board *board = g_board;
    s8 left = op[5];
    s8 top = op[6];
    s32 a = op[0];
    s32 b = op[1];
    s32 c = op[2];
    BoardGrid *size = board->sizes[board->size];
    s8 x = left;
    s8 z = top;
    s8 w = size->x;
    s8 h = size->z;
    s8 x2 = x + 1;
    s8 z2 = z + 1;

    if (x < 0) {
        x = 0;
    }
    if (z < 0) {
        z = 0;
    }
    if (x > w - 1) {
        x = w - 1;
    }
    if (z > h - 1) {
        z = h - 1;
    }
    if (x2 > w) {
        x2 = w;
    }
    if (z2 > h) {
        z2 = h;
    }
    if (func_003BEF40(g_battle_ai, a, b, c, x, z, x2, z2)) {
        g_script_data.pos = (s16)((op[4] << 8) | op[3]);
        g_script_data.pos += 5;
        return 1;
    }
    g_script_data.pos += 7;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_415E80_13);
#endif

#ifdef NON_MATCHING
/* The same on the rectangle op[5..8] clamped to the board. */
s32 script_op_415E80_14(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    Board *board = g_board;
    s8 x = op[5];
    s8 z = op[6];
    s8 x2 = (s8)op[7] + 1;
    s8 z2 = (s8)op[8] + 1;
    BoardGrid *size = board->sizes[board->size];
    s8 w = size->x;
    s8 h = size->z;

    if (x < 0) {
        x = 0;
    }
    if (z < 0) {
        z = 0;
    }
    if (x > w - 1) {
        x = w - 1;
    }
    if (z > h - 1) {
        z = h - 1;
    }
    if (x2 > w) {
        x2 = w;
    }
    if (z2 > h) {
        z2 = h;
    }
    if (func_003BEF40(g_battle_ai, op[0], op[1], op[2], x, z, x2, z2)) {
        g_script_data.pos = (s16)((op[4] << 8) | op[3]);
        g_script_data.pos += 5;
        return 1;
    }
    g_script_data.pos += 9;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_415E80_14);
#endif

#ifdef NON_MATCHING
/* The same around actor op[5] within op[6] cells; the actor must be live and not bit 4. */
s32 script_op_415E80_15(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    Board *board = g_board;
    s32 i = op[5];
    s32 range = op[6];
    BoardGrid *size = board->sizes[board->size];
    s8 w = size->x;
    s8 h = size->z;

    if (i < 0x20) {
        UnkActor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !actor->info->bits10.bit4) {
            f32 ten = 10.0f;
            s8 cx = actor->cur.pos.x / ten;
            s8 cz = actor->cur.pos.z / ten;
            s8 x = cx - (u8)range;
            s8 x2 = (u8)range + cx + 1;
            s8 z = cz - (u8)range;
            s8 z2 = (u8)range + cz + 1;

            if (x < 0) {
                x = 0;
            }
            if (z < 0) {
                z = 0;
            }
            if (x > w - 1) {
                x = w - 1;
            }
            if (z > h - 1) {
                z = h - 1;
            }
            if (x2 > w) {
                x2 = w;
            }
            if (z2 > h) {
                z2 = h;
            }
            if (func_003BEF40(g_battle_ai, op[0], op[1], op[2], x, z, x2, z2)) {
                g_script_data.pos = (s16)((op[4] << 8) | op[3]);
                g_script_data.pos += 5;
                return 1;
            }
        }
    }
    g_script_data.pos += 7;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_415E80_15);
#endif

#ifdef NON_MATCHING
/* Clears an actor's two order lists. */
s32 script_op_415E80_16(void) {
    s32 i = g_script_data.code[g_script_data.pos];

    if (i < 0x20) {
        UnkActor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !actor->info->bits10.bit4) {
            s32 j;

            D_00490731[i][0] = 0;
            D_00490752[i][0] = 0xFF;
            D_00490753[i][0] = 0xFF;
            D_00490754[i][0] = 0;
            D_00490755[i][0] = 0;
            for (j = 0; j < 8; j++) {
                D_00490732[i][j] = 0xFF;
                D_0049073A[i][j] = 0xFF;
                D_00490742[i][j] = 0;
                D_0049074A[i][j] = 0;
            }
        }
    }
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", script_op_415E80_16);
#endif

/* Adds (op[1], op[2]) to an actor's first order list, or to its second with bit 7 of op[0]. */
s32 script_op_ai_list_add(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 order = op[1];
    u8 value = op[2];
    s32 code = op[0];
    s32 i = code & 0x7F;

    if (i < 0x20) {
        UnkActor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !actor->info->bits10.bit4) {
            s32 n;

            if (code < 0x80) {
                n = g_battle_state.ai.params[i].byte9 & 0xF;

                if (n < 8) {
                    g_battle_state.ai.params[i].orders[0][n] = order;
                    g_battle_state.ai.params[i].values[0][n] = value;
                    g_battle_state.ai.params[i].byte9++;
                }
            } else {
                n = g_battle_state.ai.params[i].byte9 >> 4;

                if (n < 8) {
                    g_battle_state.ai.params[i].orders[1][n] = order;
                    g_battle_state.ai.params[i].values[1][n] = value;
                    g_battle_state.ai.params[i].byte9 += 0x10;
                }
            }
        }
    }
    g_script_data.pos += 3;
    return 1;
}

/* Sets the end values of an actor's first order list, or of its second when op[1] has bit 7. */
s32 script_op_415E80_18(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 order = op[1];
    u8 value = op[2];
    s32 i = op[0] & 0x7F;

    if (i < 0x20) {
        UnkActor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !actor->info->bits10.bit4) {
            s32 o = order;

            if (o < 0x80) {
                if ((g_battle_state.ai.params[i].byte9 & 0xF) > 0) {
                    g_battle_state.ai.params[i].orderA = value;
                    g_battle_state.ai.params[i].valueA = order;
                }
            } else {
                if ((g_battle_state.ai.params[i].byte9 & 0xF0) > 0) {
                    g_battle_state.ai.params[i].orderB = value;
                    g_battle_state.ai.params[i].valueB = order;
                }
            }
        }
    }
    g_script_data.pos += 3;
    return 1;
}

s32 script_op_415E80_19(void) {
    return 1;
}

s32 func_002E7C10(void) {
    if (g_pad_held & 1) {
        if (func_00318890((u16)((g_script_data.args[3] << 8) | g_script_data.args[2]))) {
            g_script_data.pos = (s16)((g_script_data.args[1] << 8) | g_script_data.args[0]);
            g_script_data.pos += 1;
        }
    }
    return 1;
}

#ifdef NON_MATCHING
s32 func_002E7CA0(void) {
    if (func_00318890((u16)((g_script_data.args[3] << 8) | g_script_data.args[2]))) {
        s32 mask = (u16)((g_script_data.args[5] << 8) | g_script_data.args[4]);

        if ((mask & g_pad_held) == mask) {
            g_script_data.pos = (s16)((g_script_data.args[1] << 8) | g_script_data.args[0]);
            g_script_data.pos += 1;
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E2C60", func_002E7CA0);
#endif

