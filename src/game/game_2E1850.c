#include "common.h"
#include "game/script.h"
#include "game/actor.h"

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

/* The board at D_005033A0 (view). */
typedef struct UnkBoard {
    /* 0x00 */ char pad00[4];
    /* 0x04 */ UnkSize *sizes[8];
    /* 0x24 */ s32 size;
    /* 0x28 */ char pad28[8];
    /* 0x30 */ UnkCell *cells;
} UnkBoard;

/* A side's attack state (D_004FE10C, D_004FE128; view of game_32B1C0's UnkSlotState). */
typedef struct UnkSlotState {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ char pad02[4];
    /* 0x06 */ s16 unk06;
    /* 0x08 */ s16 unk08;
    /* 0x0A */ s16 unk0A;
    /* 0x0C */ char pad0C[8];
    /* 0x14 */ u8 bit14_0 : 1;
    /* 0x14 */ u8 bit14_1 : 1;
    /* 0x14 */ u8 bit14_2 : 1;
    /* 0x14 */ u8 bit14_3 : 1;
} UnkSlotState;

/* The attack state flags at D_004FE148 (docs/game-engine.md, "Event scripts"). */
typedef struct UnkAttackFlags {
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 side : 2;
    u8 mode : 2;
    u8 bit7 : 1;
} UnkAttackFlags;

/* A 0x1C-byte card record of D_00417800 (view). */
typedef struct UnkCardStats {
    /* 0x00 */ char pad00[0xC];
    /* 0x0C */ u16 unk0C;
    /* 0x0E */ char pad0E[0xE];
} UnkCardStats;

/* A player record of the battle state (0x54 bytes from 0x8C8; view). */
typedef struct UnkPlayer {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 unk02;
    /* 0x04 */ char pad04[0x50];
} UnkPlayer;

/* The battle state at D_0048FDE0 (view). */
typedef struct UnkBattleState {
    /* 0x000 */ char pad000[0x8C8];
    /* 0x8C8 */ UnkPlayer players[2];
} UnkBattleState;

extern "C" {

extern UnkCardStats D_00417800[];
extern UnkBattleState D_0048FDE0;
extern u8 D_0048FF2A;
extern u8 D_0048FF30;
extern u16 D_004906A8[][0x2A];
extern u16 D_004906AA[][0x2A];
extern u8 D_0049B898;
extern UnkActor *D_004FE0E0;
extern UnkActor *D_004FE0E4;
extern UnkActor *D_004FE0E8;
extern UnkActor *D_004FE0EC;
extern UnkSlotState D_004FE10C;
extern u16 D_004FE11E;
extern UnkBits8 D_004FE120;
extern UnkSlotState D_004FE128;
extern u16 D_004FE13A;
extern UnkBits8 D_004FE13C;
extern UnkAttackFlags D_004FE148;
extern UnkBits8 D_004FE149;
extern u8 D_004FE14A;
extern u16 D_004FE966;
extern UnkBoard *D_005033A0;
extern u8 D_0050323B;
extern u8 D_0050323D;

s32 func_002DE5B0(s32 arg0, s32 arg1);
void func_0032BFF0(UnkSlotState *state, UnkActor *actor);
void func_0032C250(UnkSlotState *state, UnkActor *actor, UnkActor *target, s32 arg3, s32 arg4);
/* game_32B1C0 defines it with three parameters; the callers here pass five. */
void func_0032C290(UnkSlotState *state, UnkActor *actor, UnkActor *other, s32 arg3, s32 arg4);
void func_0032C5D0(void);
s32 func_0032E310(s32 code, s32 start);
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
    u8 moving = 0;
    s32 i;

    if (D_0048FD90 == 0) {
        D_0048FD90++;
    }
    for (i = 0; i < 32; i++) {
        UnkActor *actor = &D_004FEA30[i];

        if (actor->flags & 1) {
            igVec3f pos;
            f32 height;

            pos.x = actor->cur.pos.x;
            pos.y = actor->cur.pos.y;
            pos.z = actor->cur.pos.z;
            height = 1.25f * D_005033A0->cells[(s16)(pos.x / 10.0f) +
                                               (s16)(pos.z / 10.0f) * D_005033A0->sizes[D_005033A0->size]->width]
                                 .height;
            if (pos.y - 1.0 > height) {
                pos.y -= 1.0f;
                func_003777F0(actor);
                moving = 1;
            }
        }
    }
    return moving == 0 ? 0x81 : 0x80;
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

#ifdef NON_MATCHING
s32 func_002E1A70(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    UnkActor *actor = &D_004FEA30[op[0]];

    if (op[1] == 0x1E) {
        actor->info->unk12 = (op[3] << 8) | op[2];
        D_0048FD9C += 4;
        return 1;
    }
    D_0048FD9C += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E1850", func_002E1A70);
#endif

#ifdef NON_MATCHING
s32 func_002E1B00(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    u8 owner = op[3];

    if (op[2] & 1) {
        D_0049B898++;
    } else {
        D_0049B898 = 0;
    }
    for (; D_0049B898 < 32; D_0049B898++) {
        UnkActor *actor = &D_004FEA30[D_0049B898];

        if ((actor->flags & 1) && (actor->flags & 2) && owner == actor->info->owner) {
            D_0050323D = D_0049B898;
            D_0048FD9C += 4;
            return 1;
        }
    }
    D_0048FD9C += (s16)((op[1] << 8) | op[0]);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E1850", func_002E1B00);
#endif

s32 func_002E1C20(void) {
    D_0048FF2A++;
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

#ifdef NON_MATCHING
s32 func_002E1C80(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    UnkActor *actor = &D_004FEA30[(u8)func_0032E310(op[1], 0)];
    UnkSlotState *state = &D_004FE10C;
    s32 left;

    if (op[0] != 0) {
        left = actor->info->unk08 - state->unk0A;
    } else {
        left = actor->info->unk08 - state->unk06;
    }
    if (left < 0) {
        left = 0;
    }
    if (left * 100 / actor->unk138 < op[2]) {
        D_0048FD9C = (s16)((op[4] << 8) | op[3]);
        D_0048FD9C += 5;
    } else {
        D_0048FD9C += 5;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E1850", func_002E1C80);
#endif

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
    D_004FE14A = D_0048FD40[D_0048FD9C];
    D_0048FD9C += 1;
    return 1;
}

s32 func_002E1E70(void) {
    return 1;
}

#ifdef NON_MATCHING
s32 func_002E1E80(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    u8 ok = 0;
    u8 a = ((u32)D_004FE0E0 - (u32)D_004FEA30) / sizeof(UnkActor);
    u8 b = ((u32)D_004FE0E4 - (u32)D_004FEA30) / sizeof(UnkActor);

    switch (op[2]) {
    case 0:
        if (D_004FE0E0->info->unk08 > 0 && D_004FE0E4->info->unk08 > 0) {
            ok = 1;
        }
        break;
    case 1:
        if (D_004FE0E0->info->unk08 == 0 || D_004FE0E4->info->unk08 == 0) {
            ok = 1;
        }
        break;
    case 2:
        if (D_004FE0E0->info->unk08 > 0 && D_004FE0E4->info->unk08 == 0 && a == op[3]) {
            ok = 1;
        }
        if (D_004FE0E0->info->unk08 == 0 && D_004FE0E4->info->unk08 > 0 && b == op[3]) {
            ok = 1;
        }
        break;
    case 3:
        if (D_004FE0E0->info->unk08 > 0 && D_004FE0E4->info->unk08 == 0 && b == op[3]) {
            ok = 1;
        }
        if (D_004FE0E0->info->unk08 == 0 && D_004FE0E4->info->unk08 > 0 && a == op[3]) {
            ok = 1;
        }
        break;
    }
    if (ok) {
        D_0048FD9C += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    D_0048FD9C += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E1850", func_002E1E80);
#endif

s32 func_002E20A0(void) {
    return 1;
}

s32 func_002E20B0(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    u8 player = op[2] & 3;

    if (op[2] & 0x80) {
        if ((D_0048FF30 & 3) != player) {
            D_0048FD9C += (s16)((op[1] << 8) | op[0]);
            return 1;
        }
    } else if ((D_0048FF30 & 3) == player) {
        D_0048FD9C += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    D_0048FD9C += 3;
    return 1;
}

s32 func_002E2180(void) {
    return 1;
}

s32 func_002E2190(void) {
    return 1;
}

s32 func_002E21A0(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;

    if (D_004FE966 == op[0]) {
        D_0048FD9C = (s16)((op[2] << 8) | op[1]) + 3;
    } else {
        D_0048FD9C += 3;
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
    if (D_0048FF30 < 2) {
        UnkActor *actor = D_004FEA30;
        UnkPlayer *player = &D_0048FDE0.players[D_0048FF30];
        s32 i;

        for (i = 0; i < 32; i++, actor++) {
            UnkActorInfo *info;

            if (!(actor->flags & 1)) {
                continue;
            }
            info = actor->info;
            if (D_0048FF30 != info->owner || info->bits10.bit3) {
                continue;
            }
            player->unk00 += D_00417800[info->id].unk0C;
            if (!(player->unk00 < player->unk02)) {
                D_004906A8[D_0048FF30][0] = D_004906AA[D_0048FF30][0];
                break;
            }
        }
    }
    D_0048FD9C += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E1850", func_002E2230);
#endif

s32 func_002E2340(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    UnkActor *actor = &D_004FEA30[D_0050323B];

    if (actor->unk152 == op[2]) {
        D_0048FD9C += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    D_0048FD9C += 3;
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
    u8 *op = D_0048FD40 + D_0048FD9C;
    UnkSlotState *state;

    switch (op[0]) {
    case 0:
        state = &D_004FE10C;
        break;
    case 1:
        state = &D_004FE128;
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
    D_0048FD9C += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2E1850", func_002E2440);
#endif

s32 func_002E2540(void) {
    UnkSlotState *state;
    UnkActor *actor;

    switch (D_0048FD40[D_0048FD9C]) {
    case 0:
        actor = D_004FE0E0;
        state = &D_004FE10C;
        break;
    case 1:
        actor = D_004FE0E4;
        state = &D_004FE128;
        break;
    }
    func_0032BFF0(state, actor);
    D_0048FD9C += 1;
    return 1;
}

s32 func_002E25D0(void) {
    return 1;
}

s32 func_002E25E0(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    UnkActor *dst = &D_004FEA30[op[1]];
    UnkActor *src = &D_004FEA30[op[2]];

    dst->unk1C4 = src->unk1C4;
    if (op[0] == 0) {
        D_004FE0E0 = &D_004FEA30[op[1]];
    } else {
        D_004FE0E4 = &D_004FEA30[op[1]];
    }
    D_0048FD9C += 3;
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
    return func_002DE5B0(D_004FE148.side, 2);
}

s32 func_002E2710(void) {
    s32 want = -1;
    u8 code = D_0048FD40[D_0048FD9C];
    s32 kind = code & 0x7F;
    u8 neg = (code & 0x80) ? 1 : 0;

    switch (kind) {
    case 1:
        if (!D_004FE148.bit1) {
            want = D_004FE120.bit1 ? 1 : 0;
        } else {
            want = D_004FE13C.bit1 ? 1 : 0;
        }
        break;
    }
    if (want >= 0 && want == neg) {
        return func_002DE5B0(0, 3);
    }
    D_0048FD9C += 3;
    return 1;
}

s32 func_002E27F0(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    u16 value = (op[1] << 8) | op[0];

    if (!D_004FE148.bit1) {
        D_004FE11E = value;
    } else {
        D_004FE13A = value;
    }
    D_0048FD9C += 2;
    return 1;
}

s32 func_002E2860(void) {
    s32 want = -1;
    u8 code = D_0048FD40[D_0048FD9C];
    s32 kind = code & 0x7F;
    u8 neg = (code & 0x80) ? 1 : 0;

    switch (kind) {
    case 1:
        want = D_004FE148.bit1 ? 1 : 0;
        break;
    case 2:
        want = D_004FE148.bit2 ? 1 : 0;
        break;
    case 3:
        want = D_004FE148.bit7 ? 1 : 0;
        break;
    case 4:
        want = D_004FE149.bit0 ? 1 : 0;
        break;
    }
    if (want >= 0 && want == neg) {
        return func_002DE5B0(0, 3);
    }
    D_0048FD9C += 3;
    return 1;
}

/* Copies an actor's transform and matrix to another actor. */
inline void UnkActor_copyPose(UnkActor *dst, UnkActor *src) {
    dst->cur.pos.x = src->cur.pos.x;
    dst->cur.pos.y = src->cur.pos.y;
    dst->cur.pos.z = src->cur.pos.z;
    dst->cur.pos.w = src->cur.pos.w;
    dst->cur.rot.x = src->cur.rot.x;
    dst->cur.rot.y = src->cur.rot.y;
    dst->cur.rot.z = src->cur.rot.z;
    dst->cur.rot.w = src->cur.rot.w;
    dst->cur.scale.x = src->cur.scale.x;
    dst->cur.scale.y = src->cur.scale.y;
    dst->cur.scale.z = src->cur.scale.z;
    dst->cur.scale.w = src->cur.scale.w;
    dst->cur.flags = src->cur.flags;
    dst->matrix = src->matrix;
}

s32 func_002E2970(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    u8 kind = op[0];
    s32 index = func_0032E310(op[1], 0);

    switch (kind) {
    case 0:
        D_004FE0E8 = &D_004FEA30[index];
        D_004FE0E8->unk1C4 = D_004FE0E0->unk1C4;
        UnkActor_copyPose(D_004FE0E8, D_004FE0E0);
        break;
    case 1:
        D_004FE0EC = &D_004FEA30[index];
        D_004FE0EC->unk1C4 = D_004FE0E4->unk1C4;
        UnkActor_copyPose(D_004FE0EC, D_004FE0E4);
        break;
    }
    D_0048FD9C += 2;
    return 1;
}

s32 func_002E2B60(void) {
    D_0048FD9C += 1;
    return 1;
}

s32 func_002E2B80(void) {
    D_0048FD9C += 2;
    return 1;
}

s32 func_002E2BA0(void) {
    D_0048FD9C += 3;
    return 1;
}

s32 func_002E2BC0(void) {
    func_0032C250(&D_004FE10C, D_004FE0E0, D_004FE0E4, 0, 0);
    func_0032C290(&D_004FE10C, D_004FE0E0, D_004FE0E4, 0, 0);
    return 0x81;
}

s32 func_002E2C20(void) {
    return 1;
}

s32 func_002E2C30(void) {
    return 1;
}

s32 func_002E2C40(void) {
    D_0048FD9C += 4;
    return 1;
}
