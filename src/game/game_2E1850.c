#include "common.h"
#include "game/script.h"
#include "game/actor.h"
#include "game/battle.h"

/* Event-script opcode handlers for the battle actors and the attack in progress
 * (docs/game-engine.md, "Event scripts"). Compiled as C++, so the func_XXXXXXXX names are
 * declared extern "C" below. */

/* A grid of the board (view; game_35A270 has the full one): its width in the first byte. */
typedef struct UnkSize {
    /* 0x0 */ u8 width;
} UnkSize;

/* A cell of the board's current grid (16 bytes; view). */
typedef struct UnkCell {
    /* 0x0 */ char pad0[0xC];
    /* 0xC */ s8 height;
    /* 0xD */ char padD[3];
} UnkCell;

/* The board at g_board (view). */
typedef struct UnkBoard {
    /* 0x00 */ char pad00[4];
    /* 0x04 */ UnkSize *sizes[8];
    /* 0x24 */ s32 size;
    /* 0x28 */ char pad28[8];
    /* 0x30 */ UnkCell *cells;
} UnkBoard;

/* A 0x1C-byte card record of D_00417800 (view). */
typedef struct UnkCardStats {
    /* 0x00 */ char pad00[0xC];
    /* 0x0C */ u16 unk0C;
    /* 0x0E */ char pad0E[0xE];
} UnkCardStats;

extern "C" {

extern UnkCardStats D_00417800[];
extern u8 D_0049B898;
extern u16 D_004FE966;
extern UnkBoard *g_board;

void func_0032C5D0(void);
s32 actor_resolve_code(s32 code, s32 start);
void func_003777F0(UnkActor *actor);
s32 func_002E1850(void); s32 func_002E1860(void); s32 func_002E1A10(void); s32 func_002E1A20(void);
s32 func_002E1A30(void); s32 func_002E1A40(void); s32 func_002E1A60(void); s32 func_002E1A70(void);
s32 func_002E1B00(void); s32 func_002E1C20(void); s32 func_002E1C40(void); s32 func_002E1C50(void);
s32 func_002E1C60(void); s32 func_002E1C70(void); s32 func_002E1C80(void); s32 func_002E1DA0(void);
s32 func_002E1DB0(void); s32 func_002E1DC0(void); s32 func_002E1DD0(void); s32 func_002E1DE0(void);
s32 func_002E1DF0(void); s32 func_002E1E00(void); s32 func_002E1E10(void); s32 func_002E1E20(void);
s32 func_002E1E30(void); s32 func_002E1E70(void); s32 func_002E1E80(void); s32 func_002E20A0(void);
s32 func_002E20B0(void); s32 func_002E2180(void); s32 func_002E2190(void); s32 func_002E21A0(void);
s32 func_002E2200(void); s32 func_002E2210(void); s32 func_002E2220(void); s32 func_002E2230(void);
s32 func_002E2340(void); s32 func_002E23D0(void); s32 func_002E23E0(void); s32 func_002E23F0(void);
s32 func_002E2400(void); s32 func_002E2410(void); s32 func_002E2420(void); s32 func_002E2430(void);
s32 func_002E2440(void); s32 func_002E2540(void); s32 func_002E25D0(void); s32 func_002E25E0(void);
s32 func_002E26B0(void); s32 func_002E26C0(void); s32 func_002E26D0(void); s32 func_002E26E0(void);
s32 func_002E26F0(void); s32 func_002E2710(void); s32 func_002E27F0(void); s32 func_002E2860(void);
s32 func_002E2970(void); s32 func_002E2B60(void); s32 func_002E2B80(void); s32 func_002E2BA0(void);
s32 func_002E2BC0(void); s32 func_002E2C20(void); s32 func_002E2C30(void); s32 func_002E2C40(void);

}

s32 func_002E1850(void) {
    return 1;
}

#ifdef NON_MATCHING
s32 func_002E1860(void) {
    UnkActor *actor;
    u8 moving = 0;
    s32 i;

    switch (g_script_data.step) {
    case 0:
        g_script_data.step++;
    }
    for (i = 0; i < 32; i++) {
        if ((actor = &g_board_actors[i])->flags & 1) {
            igVec3f pos;
            igVec3f *p = &pos;
            f32 height;

            p->x = actor->cur.pos.x;
            p->y = actor->cur.pos.y;
            p->z = actor->cur.pos.z;
            height = 1.25f * g_board->cells[(s16)(pos.x / 10.0f) +
                                               (s16)(pos.z / 10.0f) * g_board->sizes[g_board->size]->width]
                                 .height;
            if (pos.y - 1.0 > height) {
                p->y -= 1.0f;
                func_003777F0(actor);
                moving = 1;
            }
        }
    }
    return moving ? 0x80 : 0x81;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E1850", func_002E1860);
#endif

s32 func_002E1A10(void) {
    return 1;
}

s32 func_002E1A20(void) {
    return 0x80;
}

s32 func_002E1A30(void) {
    return 1;
}

s32 func_002E1A40(void) {
    func_0032C5D0();
    return 1;
}

s32 func_002E1A60(void) {
    return 1;
}

s32 func_002E1A70(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    UnkActor *actor = &g_board_actors[op[0]];

    switch (op[1]) {
    case 0x1E:
        actor->info->unk12 = (op[3] << 8) | op[2];
        g_script_data.pos += 4;
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}

#ifdef NON_MATCHING
s32 func_002E1B00(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 owner = op[3];

    if (op[2] & 1) {
        D_0049B898++;
    } else {
        D_0049B898 = 0;
    }
    for (; D_0049B898 < 32; D_0049B898++) {
        if ((g_board_actors[D_0049B898].flags & 1) && (g_board_actors[D_0049B898].flags & 2) &&
            (u8)owner == g_board_actors[D_0049B898].info->owner) {
            D_00503230.selected = D_0049B898;
            g_script_data.pos += 4;
            return 1;
        }
    }
    g_script_data.pos += (s16)((op[1] << 8) | op[0]);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E1850", func_002E1B00);
#endif

s32 func_002E1C20(void) {
    g_battle_state.vars.unk14A++;
    return 1;
}

s32 func_002E1C40(void) {
    return 1;
}

s32 func_002E1C50(void) {
    return 1;
}

s32 func_002E1C60(void) {
    return 1;
}

s32 func_002E1C70(void) {
    return 1;
}

s32 func_002E1C80(void) {
    s32 left;
    u8 *op = g_script_data.code + g_script_data.pos;
    UnkActor *actor = &g_board_actors[(u8)actor_resolve_code(op[1], 0)];
    UnkSlotState *state = &D_004FE0E0.attackerState;

    if (op[0] != 0) {
        left = actor->info->unk08 - state->unk0A;
    } else {
        left = actor->info->unk08 - state->damage;
    }
    if (left < 0) {
        left = 0;
    }
    if (left * 100 / actor->unk138 < op[2]) {
        g_script_data.pos = (s16)((op[4] << 8) | op[3]);
        g_script_data.pos += 5;
    } else {
        g_script_data.pos += 5;
    }
    return 1;
}

s32 func_002E1DA0(void) {
    return 1;
}

s32 func_002E1DB0(void) {
    return 1;
}

s32 func_002E1DC0(void) {
    return 1;
}

s32 func_002E1DD0(void) {
    return 1;
}

s32 func_002E1DE0(void) {
    return 1;
}

s32 func_002E1DF0(void) {
    return 1;
}

s32 func_002E1E00(void) {
    return 1;
}

s32 func_002E1E10(void) {
    return 1;
}

s32 func_002E1E20(void) {
    return 1;
}

s32 func_002E1E30(void) {
    D_004FE0E0.unk6A = g_script_data.code[g_script_data.pos];
    g_script_data.pos += 1;
    return 1;
}

s32 func_002E1E70(void) {
    return 1;
}

#ifdef NON_MATCHING
s32 func_002E1E80(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 ok = 0;
    u8 a = ((u32)D_004FE0E0.attacker - (u32)g_board_actors) / sizeof(UnkActor);
    u8 b = ((u32)D_004FE0E0.target - (u32)g_board_actors) / sizeof(UnkActor);

    switch (op[2]) {
    case 0:
        if (D_004FE0E0.attacker->info->unk08 > 0 && D_004FE0E0.target->info->unk08 > 0) {
            ok = 1;
        }
        break;
    case 1:
        if (D_004FE0E0.attacker->info->unk08 == 0 || D_004FE0E0.target->info->unk08 == 0) {
            ok = 1;
        }
        break;
    case 2:
        if (D_004FE0E0.attacker->info->unk08 > 0 && D_004FE0E0.target->info->unk08 == 0 && a == op[3]) {
            ok = 1;
        }
        if (D_004FE0E0.attacker->info->unk08 == 0 && D_004FE0E0.target->info->unk08 > 0 && b == op[3]) {
            ok = 1;
        }
        break;
    case 3:
        if (D_004FE0E0.attacker->info->unk08 > 0 && D_004FE0E0.target->info->unk08 == 0 && b == op[3]) {
            ok = 1;
        }
        if (D_004FE0E0.attacker->info->unk08 == 0 && D_004FE0E0.target->info->unk08 > 0 && a == op[3]) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_2E1850", func_002E1E80);
#endif

s32 func_002E20A0(void) {
    return 1;
}

s32 func_002E20B0(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 player = op[2] & 3;

    if (op[2] & 0x80) {
        if ((g_battle_state.vars.side & 3) != player) {
            g_script_data.pos += (s16)((op[1] << 8) | op[0]);
            return 1;
        }
    } else if ((g_battle_state.vars.side & 3) == player) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    g_script_data.pos += 3;
    return 1;
}

s32 func_002E2180(void) {
    return 1;
}

s32 func_002E2190(void) {
    return 1;
}

s32 func_002E21A0(void) {
    u8 *op = g_script_data.code + g_script_data.pos;

    if (D_004FE966 == op[0]) {
        g_script_data.pos = (s16)((op[2] << 8) | op[1]) + 3;
    } else {
        g_script_data.pos += 3;
    }
    return 1;
}

s32 func_002E2200(void) {
    return 1;
}

s32 func_002E2210(void) {
    return 1;
}

s32 func_002E2220(void) {
    return 1;
}

#ifdef NON_MATCHING
s32 func_002E2230(void) {
    if (g_battle_state.vars.side < 2) {
        UnkActor *actor = g_board_actors;
        UnkPlayer *player = &g_battle_state.players[g_battle_state.vars.side];
        s32 i;

        for (i = 0; i < 32; i++, actor++) {
            UnkActorInfo *info;

            if (!(actor->flags & 1)) {
                continue;
            }
            info = actor->info;
            if (g_battle_state.vars.side != info->owner || info->bits10.bit3) {
                continue;
            }
            player->unk00 += D_00417800[info->id].unk0C;
            if (!(player->unk00 < player->unk02)) {
                g_battle_state.players[g_battle_state.vars.side].unk00 = g_battle_state.players[g_battle_state.vars.side].unk02;
                break;
            }
        }
    }
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E1850", func_002E2230);
#endif

s32 func_002E2340(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    UnkActor *actor = &g_board_actors[D_00503230.current];

    if (actor->unk152 == op[2]) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    g_script_data.pos += 3;
    return 1;
}

s32 func_002E23D0(void) {
    return 1;
}

s32 func_002E23E0(void) {
    return 1;
}

s32 func_002E23F0(void) {
    return 1;
}

s32 func_002E2400(void) {
    return 1;
}

s32 func_002E2410(void) {
    return 1;
}

s32 func_002E2420(void) {
    return 1;
}

s32 func_002E2430(void) {
    return 1;
}

#ifdef NON_MATCHING
s32 func_002E2440(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    UnkSlotState *state;

    switch (op[0]) {
    case 0:
        state = &D_004FE0E0.attackerState;
        break;
    case 1:
        state = &D_004FE0E0.targetState;
        break;
    }
    switch (op[1]) {
    case 0:
        state->bit14_0 = 0;
        break;
    case 1:
        state->bit14_0 = 1;
        break;
    case 2:
        state->bit14_1 = 0;
        break;
    case 3:
        state->bit14_1 = 1;
        break;
    }
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E1850", func_002E2440);
#endif

s32 func_002E2540(void) {
    UnkSlotState *state;
    UnkActor *actor;

    switch (g_script_data.code[g_script_data.pos]) {
    case 0:
        actor = D_004FE0E0.attacker;
        state = &D_004FE0E0.attackerState;
        break;
    case 1:
        actor = D_004FE0E0.target;
        state = &D_004FE0E0.targetState;
        break;
    }
    func_0032BFF0(state, actor);
    g_script_data.pos += 1;
    return 1;
}

s32 func_002E25D0(void) {
    return 1;
}

s32 func_002E25E0(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    UnkActor *dst = &g_board_actors[op[1]];
    UnkActor *src = &g_board_actors[op[2]];

    dst->unk1C4 = src->unk1C4;
    if (op[0] == 0) {
        D_004FE0E0.attacker = &g_board_actors[op[1]];
    } else {
        D_004FE0E0.target = &g_board_actors[op[1]];
    }
    g_script_data.pos += 3;
    return 1;
}

s32 func_002E26B0(void) {
    return 1;
}

s32 func_002E26C0(void) {
    return 1;
}

s32 func_002E26D0(void) {
    return 1;
}

s32 func_002E26E0(void) {
    return 1;
}

s32 func_002E26F0(void) {
    return script_jump_table(D_004FE0E0.flags.side, 2);
}

s32 func_002E2710(void) {
    s32 want = -1;
    u8 code = g_script_data.code[g_script_data.pos];
    s32 kind = code & 0x7F;
    u8 neg = (code & 0x80) ? 1 : 0;

    switch (kind) {
    case 1:
        if (!D_004FE0E0.flags.bit1) {
            want = D_004FE0E0.attackerState.bit14_1 ? 1 : 0;
        } else {
            want = D_004FE0E0.targetState.bit14_1 ? 1 : 0;
        }
        break;
    }
    if (want >= 0 && want == neg) {
        return script_jump_table(0, 3);
    }
    g_script_data.pos += 3;
    return 1;
}

s32 func_002E27F0(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u16 value = (op[1] << 8) | op[0];

    if (!D_004FE0E0.flags.bit1) {
        D_004FE0E0.attackerState.unk12 = value;
    } else {
        D_004FE0E0.targetState.unk12 = value;
    }
    g_script_data.pos += 2;
    return 1;
}

s32 func_002E2860(void) {
    s32 want = -1;
    u8 code = g_script_data.code[g_script_data.pos];
    s32 kind = code & 0x7F;
    u8 neg = (code & 0x80) ? 1 : 0;

    switch (kind) {
    case 1:
        want = D_004FE0E0.flags.bit1 ? 1 : 0;
        break;
    case 2:
        want = D_004FE0E0.flags.bit2 ? 1 : 0;
        break;
    case 3:
        want = D_004FE0E0.flags.bit7 ? 1 : 0;
        break;
    case 4:
        want = D_004FE0E0.flags2.bit0 ? 1 : 0;
        break;
    }
    if (want >= 0 && want == neg) {
        return script_jump_table(0, 3);
    }
    g_script_data.pos += 3;
    return 1;
}

s32 func_002E2970(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 kind = op[0];
    s32 index = actor_resolve_code(op[1], 0);

    switch (kind) {
    case 0:
        D_004FE0E0.attacker2 = &g_board_actors[index];
        D_004FE0E0.attacker2->unk1C4 = D_004FE0E0.attacker->unk1C4;
        UnkActor_copyPose(D_004FE0E0.attacker2, D_004FE0E0.attacker);
        break;
    case 1:
        D_004FE0E0.target2 = &g_board_actors[index];
        D_004FE0E0.target2->unk1C4 = D_004FE0E0.target->unk1C4;
        UnkActor_copyPose(D_004FE0E0.target2, D_004FE0E0.target);
        break;
    }
    g_script_data.pos += 2;
    return 1;
}

s32 func_002E2B60(void) {
    g_script_data.pos += 1;
    return 1;
}

s32 func_002E2B80(void) {
    g_script_data.pos += 2;
    return 1;
}

s32 func_002E2BA0(void) {
    g_script_data.pos += 3;
    return 1;
}

s32 func_002E2BC0(void) {
    func_0032C250(&D_004FE0E0.attackerState, D_004FE0E0.attacker, D_004FE0E0.target, 0, 0);
    func_0032C290(&D_004FE0E0.attackerState, D_004FE0E0.attacker, D_004FE0E0.target, 0, 0);
    return 0x81;
}

s32 func_002E2C20(void) {
    return 1;
}

s32 func_002E2C30(void) {
    return 1;
}

s32 func_002E2C40(void) {
    g_script_data.pos += 4;
    return 1;
}
