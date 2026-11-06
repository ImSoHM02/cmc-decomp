#include "common.h"
#include "game/actor.h"
#include <stdlib.h>

/* Scoring handlers of the battle AI: for each criterion k, D_00424BD0[k] reads a value from an
 * actor and D_00424CD0[k] scores it (func_003C1000 calls them for every actor;
 * the scores are halfwords). The tables interleave this unit with game_3C2C10.
 *
 * Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

/* A move the AI considers (8 bytes, from 0xFC0 in UnkAI). */
typedef struct UnkAIMove {
    /* 0x00 */ u8 actor;
    /* 0x01 */ u8 target;
    /* 0x02 */ s8 x;
    /* 0x03 */ s8 z;
    /* 0x04 */ u16 flags;
    /* 0x06 */ u16 score;
} UnkAIMove;

/* The AI state at D_005097B0 (func_003C39D0 clears it): for each of the 32 actors a halfword at
 * 0x00 and its value at 0x40 (func_003C1000), and 53 criterion scores from 0x80
 * (func_003C1000). */
typedef struct UnkAI {
    /* 0x0000 */ s16 unk00[32];
    /* 0x0040 */ s16 values[32];
    /* 0x0080 */ s16 scores[32][53];
    /* 0x0DC0 */ char pad0DC0[0x200];
    /* 0x0FC0 */ UnkAIMove moves[1024];
    /* 0x2FC0 */ u16 moveCount;
    /* 0x2FC2 */ char pad2FC2[2];
    /* 0x2FC4 */ s16 unk2FC4;
    /* 0x2FC6 */ s16 unk2FC6;
    /* 0x2FC8 */ s16 unk2FC8;
    /* 0x2FCA */ s16 unk2FCA;
    /* 0x2FCC */ s16 unk2FCC;
} UnkAI;

/* What func_0032B620 computes for an attack, the damage at 0x06 (game_32B1C0 has a fuller view
 * of the same block). */
typedef struct UnkSlotState {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ char pad02[4];
    /* 0x06 */ s16 damage;
    /* 0x08 */ char pad08[0x10];
} UnkSlotState;

/* A 16-byte cell of the board grid. */
typedef struct UnkCell {
    /* 0x00 */ u16 id;
    /* 0x02 */ u16 flags;
    /* 0x04 */ u8 unk04;
    /* 0x05 */ u8 unk05;
    /* 0x06 */ u16 unk06;
    /* 0x08 */ char pad08[8];
} UnkCell;

/* A grid of the board: width and height first. */
typedef struct UnkSize {
    /* 0x00 */ u8 w;
    /* 0x01 */ u8 h;
} UnkSize;

/* The board at D_005033A0 (game_35A270). */
typedef struct UnkBoard {
    /* 0x00 */ u32 flags;
    /* 0x04 */ UnkSize *sizes[8];
    /* 0x24 */ s32 size;
    /* 0x28 */ char pad28[8];
    /* 0x30 */ UnkCell *cells;
} UnkBoard;

/* An actor's AI settings in D_0048FDE0 (0x2E bytes from 0x948): a kind (0x10-0x13,
 * func_003C3C10), the level nibble that gates most handlers, and an argument. */
typedef struct UnkAIParam {
    /* 0x00 */ u8 kind;
    /* 0x01 */ char pad01[2];
    /* 0x03 */ u8 level;
    /* 0x04 */ u8 arg;
    /* 0x05 */ char pad05[0x29];
} UnkAIParam;

/* The battle state at D_0048FDE0; D_0049072B is the level byte of the first actor's record. */
typedef struct UnkBattle {
    /* 0x000 */ char pad000[0x948];
    /* 0x948 */ UnkAIParam params[32];
} UnkBattle;

extern "C" {

extern UnkBattle D_0048FDE0;
extern u8 D_0049072B[][0x2E];
extern UnkBoard *D_005033A0;
extern const u8 D_00423AF0[];
extern const u8 D_0041BE60[][8];
extern const u16 D_00421610[];
/* D_004FEA30[16], the first actor of the second side. */
extern UnkActor D_00500E30;

s16 func_003C5980(UnkAI *ai, UnkActor *actor);
void func_0032B620(UnkSlotState *state, UnkActor *actor, UnkActor *target, s32 arg3, s32 arg4, s16 x, s16 z);

s32 func_003C1330(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C13B0(UnkAI *ai, UnkActor *actor);
s32 func_003C13D0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C1450(UnkAI *ai, UnkActor *actor);
s32 func_003C1480(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C1500(UnkAI *ai, UnkActor *actor);
s32 func_003C1510(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C1590(UnkAI *ai, UnkActor *actor);
s32 func_003C15A0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C1620(UnkAI *ai, UnkActor *actor);
s32 func_003C1630(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C16B0(UnkAI *ai, UnkActor *actor);
s32 func_003C16C0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C16E0(UnkAI *ai, UnkActor *actor);
s32 func_003C16F0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C1710(UnkAI *ai, UnkActor *actor);
s32 func_003C1720(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C1740(UnkAI *ai, UnkActor *actor);
s32 func_003C1750(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C17E0(UnkAI *ai, UnkActor *actor);
s32 func_003C17F0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C18C0(UnkAI *ai, UnkActor *actor);
s32 func_003C18D0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C1900(UnkAI *ai, UnkActor *actor);
s32 func_003C1910(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C1930(UnkAI *ai, UnkActor *actor);
s32 func_003C1950(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C1960(UnkAI *ai, UnkActor *actor);
s32 func_003C1970(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C1980(UnkAI *ai, UnkActor *actor);
s32 func_003C1B60(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C1B80(UnkAI *ai, UnkActor *actor);
s32 func_003C1B90(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C1BA0(UnkAI *ai, UnkActor *actor);
s32 func_003C1BB0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C1C30(UnkAI *ai, UnkActor *actor);
s32 func_003C1C40(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C1CD0(UnkAI *ai, UnkActor *actor);
s32 func_003C1CE0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C1E80(UnkAI *ai, UnkActor *actor);
s32 func_003C1E90(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C2040(UnkAI *ai, UnkActor *actor);
s32 func_003C2050(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C22A0(UnkAI *ai, UnkActor *actor);
s32 func_003C2430(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C24B0(UnkAI *ai, UnkActor *actor);
s32 func_003C24C0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C2680(UnkAI *ai, UnkActor *actor);
s32 func_003C2690(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C2780(UnkAI *ai, UnkActor *actor);
s32 func_003C2790(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C2890(UnkAI *ai, UnkActor *actor);
s32 func_003C28A0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C2AC0(UnkAI *ai, UnkActor *actor);
s32 func_003C2AD0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C2AE0(UnkAI *ai, UnkActor *actor);
s32 func_003C2AF0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C2B00(UnkAI *ai, UnkActor *actor);
s32 func_003C2B10(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C2B20(UnkAI *ai, UnkActor *actor);
s32 func_003C2B30(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C2B40(UnkAI *ai, UnkActor *actor);
s32 func_003C2B80(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C2C00(UnkAI *ai, UnkActor *actor);
/* unit prototypes end */
}

/* 1 when element `a` beats element `b`, -1 when it loses to it (the two 8-byte tables are local
 * arrays copied from D_00424BB8 and D_00424BC0 at each use; also in func_003C31E0). */
static inline s16 Element_affinity(u8 a, u8 b) {
    u8 strong[8] = {1, 4, 6, 2, 7, 3, 5, 0};
    u8 weak[8] = {7, 0, 3, 5, 1, 6, 2, 4};
    if (a < 8 && b < 8) {
        if (strong[a] == b) {
            return 1;
        }
        if (weak[a] == b) {
            return -1;
        }
    }
    return 0;
}

/* The index of the largest of eight bonuses (the first one on ties). */
static inline u16 Bonus_best(const u8 *bonus) {
    u16 best = 0;
    u16 index = 0;
    s32 i;
    for (i = 0; i < 8; i++) {
        if (best < bonus[i]) {
            best = bonus[i];
            index = i;
        }
    }
    return index;
}

/* The eight element bonuses of a board cell's terrain (D_0041BE60, the terrain index from the
 * cell id through D_00421610). */
static inline const u8 *Terrain_bonuses(UnkBoard *board, s8 x, s8 z) {
    UnkCell *cell = &board->cells[x + z * board->sizes[board->size]->w];
    return D_0041BE60[(u8)((cell->id & 0xFF) + D_00421610[(cell->id >> 8) & 0xFF])];
}

/* The level nibble of an actor's record in D_0048FDE0 (the same block opens many handlers). */
static inline s32 Actor_level(UnkActor *actor) {
    u8 slot = ((u32)actor - (u32)D_004FEA30) / sizeof(UnkActor);
    return D_0049072B[slot][0] & 0xF;
}

#ifdef NON_MATCHING
s32 func_003C1330(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C1330", func_003C1330);
#endif

s32 func_003C13B0(UnkAI *ai, UnkActor *actor) {
    return D_00423AF0[actor->unk152];
}

#ifdef NON_MATCHING
s32 func_003C13D0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C1330", func_003C13D0);
#endif

s32 func_003C1450(UnkAI *ai, UnkActor *actor) {
    if (actor->info->id == 0x115) {
        return 0;
    }
    return actor->unk142;
}

#ifdef NON_MATCHING
s32 func_003C1480(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C1330", func_003C1480);
#endif

s32 func_003C1500(UnkAI *ai, UnkActor *actor) {
    return (s16)actor->unk144;
}

#ifdef NON_MATCHING
s32 func_003C1510(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C1330", func_003C1510);
#endif

s32 func_003C1590(UnkAI *ai, UnkActor *actor) {
    return (s16)actor->unk13E;
}

#ifdef NON_MATCHING
s32 func_003C15A0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C1330", func_003C15A0);
#endif

s32 func_003C1620(UnkAI *ai, UnkActor *actor) {
    return actor->unk140;
}

#ifdef NON_MATCHING
s32 func_003C1630(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(10 - rank);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C1330", func_003C1630);
#endif

s32 func_003C16B0(UnkAI *ai, UnkActor *actor) {
    return actor->unk136;
}

s32 func_003C16C0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return ai->unk2FC4 == (s16)value ? 2 : 0;
}

s32 func_003C16E0(UnkAI *ai, UnkActor *actor) {
    return actor->unk136;
}

s32 func_003C16F0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return ai->unk2FC6 == (s16)value ? 2 : 0;
}

s32 func_003C1710(UnkAI *ai, UnkActor *actor) {
    return actor->unk136;
}

s32 func_003C1720(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return ai->unk2FC8 == (s16)value ? 2 : 0;
}

s32 func_003C1740(UnkAI *ai, UnkActor *actor) {
    return 0;
}

#ifdef NON_MATCHING
s32 func_003C1750(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    UnkBoard *board = D_005033A0;
    UnkCell *cell = &board->cells[(s32)(actor->cur.pos.x / 10.0f) +
                                  (s32)(actor->cur.pos.z / 10.0f) * board->sizes[board->size]->w];
    if (cell->unk06 < actor->info->unk0E + cell->unk04 * actor->unk144) {
        return 0;
    }
    return 15;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C1330", func_003C1750);
#endif

s32 func_003C17E0(UnkAI *ai, UnkActor *actor) {
    return 0;
}

#ifdef NON_MATCHING
s32 func_003C17F0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    UnkBoard *board = D_005033A0;
    UnkCell *cell = &board->cells[(s32)(actor->cur.pos.x / 10.0f) +
                                  (s32)(actor->cur.pos.z / 10.0f) * board->sizes[board->size]->w];
    if (Actor_level(actor) < 5) {
        return 0;
    }
    return cell->unk04 ? 10 : 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C1330", func_003C17F0);
#endif

s32 func_003C18C0(UnkAI *ai, UnkActor *actor) {
    return actor->info->unk14;
}

s32 func_003C18D0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    s32 v = (s16)value;
    if (v >= 4) {
        return 15;
    }
    return (s16)(v * 5);
}

s32 func_003C1900(UnkAI *ai, UnkActor *actor) {
    return 0;
}

s32 func_003C1910(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    /* Both paths return 5, but the game keeps the compare. */
    if (ai->unk2FCA > ai->unk2FCC) {
        return 5;
    }
    return 5;
}

s32 func_003C1930(UnkAI *ai, UnkActor *actor) {
    return actor->info->bits10.bit5;
}

s32 func_003C1950(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return value ? 20 : 0;
}

s32 func_003C1960(UnkAI *ai, UnkActor *actor) {
    return 0;
}

s32 func_003C1970(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

#ifdef NON_MATCHING
s32 func_003C1980(UnkAI *ai, UnkActor *actor) {
    UnkSlotState hit;
    s16 best = -1;
    u8 slot = ((u32)actor - (u32)D_004FEA30) / sizeof(UnkActor);
    UnkAIMove *move = ai->moves;
    s32 i;

    for (i = 0; i < ai->moveCount; i++, move++) {
        if (!(move->flags & 1)) {
            continue;
        }
        if ((move->flags & 4) && &D_004FEA30[move->actor] == actor && !(move->flags & 0x10)) {
            UnkActor *target = &D_004FEA30[move->target];
            s16 damage;
            s32 level;
            u16 score;

            func_0032B620(&hit, actor, target, 0, 0, move->x, move->z);
            damage = hit.damage;
            if (damage < 0) {
                damage = 0;
            }
            if (damage >= target->info->unk0E) {
                level = D_0048FDE0.params[slot].level & 0xF;
                if (level < 3) {
                    move->score = target->info->unk0E;
                } else if (level < 6) {
                    move->score = damage;
                } else {
                    move->score = 10000 - damage + target->info->unk0E;
                }
            } else {
                move->score = damage;
            }
            score = move->score;
            if (best < score) {
                best = score;
            }
        }
    }
    return best;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C1330", func_003C1980);
#endif

s32 func_003C1B60(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return (15 - rank) * 3;
}

s32 func_003C1B80(UnkAI *ai, UnkActor *actor) {
    return 0;
}

s32 func_003C1B90(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

s32 func_003C1BA0(UnkAI *ai, UnkActor *actor) {
    return actor->unk140;
}

#ifdef NON_MATCHING
s32 func_003C1BB0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 3) {
        return 7;
    }
    return (s16)(11 - rank);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C1330", func_003C1BB0);
#endif

s32 func_003C1C30(UnkAI *ai, UnkActor *actor) {
    return actor->unk136;
}

#ifdef NON_MATCHING
s32 func_003C1C40(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 0;
    }
    return ai->unk2FC4 == (s16)value ? 5 : 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C1330", func_003C1C40);
#endif

s32 func_003C1CD0(UnkAI *ai, UnkActor *actor) {
    return 0;
}

#ifdef NON_MATCHING
s32 func_003C1CE0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    u8 element;
    UnkAIMove *move;
    s32 i;

    if (Actor_level(actor) < 4) {
        return 0;
    }
    element = actor->unk136;
    move = ai->moves;
    for (i = 0; i < ai->moveCount; i++, move++) {
        if (!(move->flags & 1)) {
            continue;
        }
        if ((move->flags & 4) && &D_004FEA30[move->actor] == actor && !(move->flags & 0x10)) {
            if (Element_affinity(element, D_004FEA30[move->target].unk136) == 1) {
                return 5;
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C1330", func_003C1CE0);
#endif

s32 func_003C1E80(UnkAI *ai, UnkActor *actor) {
    return 0;
}

#ifdef NON_MATCHING
s32 func_003C1E90(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    UnkActor *other;
    UnkAIMove *move;
    s32 count;
    s32 i;
    s32 end;

    if (Actor_level(actor) < 4) {
        return 0;
    }
    if (actor->info->owner == 0) {
        i = 16;
        end = 32;
    } else {
        i = 0;
        end = 16;
    }
    count = 0;
    for (other = &D_004FEA30[i]; i < end; i++, other++) {
        if ((other->flags & 1) && !other->info->bits10.bit4) {
            count++;
        }
    }
    move = ai->moves;
    for (i = 0; i < ai->moveCount; i++, move++) {
        if (!(move->flags & 1)) {
            continue;
        }
        if ((move->flags & 4) && &D_004FEA30[move->actor] == actor && !(move->flags & 0x10)) {
            if (D_004FEA30[move->target].info->id == 0x115) {
                return 20;
            }
            if (count == 2) {
                return 20;
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C1330", func_003C1E90);
#endif

s32 func_003C2040(UnkAI *ai, UnkActor *actor) {
    return 0;
}

#ifdef NON_MATCHING
s32 func_003C2050(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    UnkActor *master;
    UnkAIMove *move;
    s32 i;
    s8 mx, mz, x, z;
    s32 dx, dz;

    if (Actor_level(actor) < 6) {
        return 0;
    }
    master = actor->info->owner == 0 ? &D_00500E30 : D_004FEA30;
    mx = master->cur.pos.x / 10.0f;
    mz = master->cur.pos.z / 10.0f;
    x = actor->cur.pos.x / 10.0f;
    z = actor->cur.pos.z / 10.0f;
    dx = mx - x;
    dz = mz - z;
    move = ai->moves;
    for (i = 0; i < ai->moveCount; i++, move++) {
        if (!(move->flags & 1)) {
            continue;
        }
        if ((move->flags & 4) && &D_004FEA30[move->actor] == actor && !(move->flags & 0x10)) {
            UnkActor *target = &D_004FEA30[move->target];
            s8 tx, tz;

            /* The game compares the card id with 0: its compiler kept 0x115 in v0, which the
             * loop branch's delay slot clears (paddub v0, the return value) before every test,
             * so the source very likely said 0x115. */
            if (target->info->id == 0) {
                return 0;
            }
            tx = target->cur.pos.x / 10.0f;
            tz = target->cur.pos.z / 10.0f;
            if (abs(tx - x) < abs(dx) && abs(tz - z) < abs(dz)) {
                return 10;
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C1330", func_003C2050);
#endif

#ifdef NON_MATCHING
s32 func_003C22A0(UnkAI *ai, UnkActor *actor) {
    u8 counts[32];
    u16 fewest;
    UnkAIMove *move;
    UnkAIMove *other;
    s32 i;
    s32 j;
    s32 n;

    for (i = 0; i < 32; i++) {
        counts[i] = 0;
    }
    fewest = 0;
    move = ai->moves;
    for (i = 0; i < ai->moveCount; i++, move++) {
        if (!(move->flags & 1)) {
            continue;
        }
        if ((move->flags & 4) && &D_004FEA30[move->actor] == actor && !(move->flags & 0x10)) {
            other = ai->moves;
            for (j = 0; j < ai->moveCount; j++, other++) {
                if (!(other->flags & 1)) {
                    continue;
                }
                if ((other->flags & 4) && &D_004FEA30[other->actor] != actor &&
                    move->target == other->target) {
                    counts[other->actor]++;
                }
            }
            n = 0;
            for (j = 0; j < 32; j++) {
                if (counts[j]) {
                    n++;
                }
            }
            if (n < fewest) {
                fewest = n;
            }
        }
    }
    return (s16)fewest + 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C1330", func_003C22A0);
#endif

#ifdef NON_MATCHING
s32 func_003C2430(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 0;
    }
    return (s16)((s16)value * 2);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C1330", func_003C2430);
#endif

s32 func_003C24B0(UnkAI *ai, UnkActor *actor) {
    return 0;
}

#ifdef NON_MATCHING
s32 func_003C24C0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    u8 element;
    UnkBoard *board;
    UnkAIMove *move;
    s32 i;

    if (Actor_level(actor) < 3) {
        return 0;
    }
    element = actor->unk136;
    board = D_005033A0;
    move = ai->moves;
    for (i = 0; i < ai->moveCount; i++, move++) {
        if (!(move->flags & 1)) {
            continue;
        }
        if ((move->flags & 4) && &D_004FEA30[move->actor] == actor && !(move->flags & 0x10)) {
            if (Bonus_best(Terrain_bonuses(board, move->x, move->z)) == element) {
                return 10;
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C1330", func_003C24C0);
#endif

s32 func_003C2680(UnkAI *ai, UnkActor *actor) {
    return 0;
}

#ifdef NON_MATCHING
s32 func_003C2690(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    UnkBoard *board = D_005033A0;
    UnkCell *cell = &board->cells[(s32)(actor->cur.pos.x / 10.0f) +
                                  (s32)(actor->cur.pos.z / 10.0f) * board->sizes[board->size]->w];
    if (Actor_level(actor) < 3) {
        return 0;
    }
    if (cell->unk04 == 0) {
        return 0;
    }
    return (s16)(-cell->unk04 * 2);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C1330", func_003C2690);
#endif

s32 func_003C2780(UnkAI *ai, UnkActor *actor) {
    return 0;
}

#ifdef NON_MATCHING
s32 func_003C2790(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    UnkBoard *board = D_005033A0;
    UnkCell *cell = &board->cells[(s32)(actor->cur.pos.x / 10.0f) +
                                  (s32)(actor->cur.pos.z / 10.0f) * board->sizes[board->size]->w];
    if (Actor_level(actor) < 3) {
        return 0;
    }
    if (cell->unk06 < actor->info->unk0E + cell->unk04 * actor->unk144) {
        return 0;
    }
    return -10;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C1330", func_003C2790);
#endif

s32 func_003C2890(UnkAI *ai, UnkActor *actor) {
    return 0;
}

#ifdef NON_MATCHING
s32 func_003C28A0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    UnkActor *other;
    UnkAIMove *move;
    s32 count;
    s32 i;
    s32 j;
    s32 end;

    if (Actor_level(actor) < 3) {
        return 0;
    }
    if (actor->info->owner == 0) {
        i = 16;
        end = 32;
    } else {
        i = 0;
        end = 16;
    }
    count = 0;
    for (other = &D_004FEA30[i]; i < end; i++, other++) {
        s16 reach = func_003C5980(ai, other);
        if (reach < abs((s32)(actor->cur.pos.x / 10.0f) - (s32)(other->cur.pos.x / 10.0f)) +
                        abs((s32)(actor->cur.pos.z / 10.0f) - (s32)(other->cur.pos.z / 10.0f))) {
            continue;
        }
        move = ai->moves;
        for (j = 0; j < ai->moveCount; j++, move++) {
            if (!(move->flags & 1)) {
                continue;
            }
            if (!(move->flags & 0x10) && (move->flags & 4) && &D_004FEA30[move->actor] == actor &&
                move->target == i) {
                count++;
            }
        }
    }
    return count ? 10 : 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C1330", func_003C28A0);
#endif

s32 func_003C2AC0(UnkAI *ai, UnkActor *actor) {
    return 0;
}

s32 func_003C2AD0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

s32 func_003C2AE0(UnkAI *ai, UnkActor *actor) {
    return 0;
}

s32 func_003C2AF0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

s32 func_003C2B00(UnkAI *ai, UnkActor *actor) {
    return 0;
}

s32 func_003C2B10(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

s32 func_003C2B20(UnkAI *ai, UnkActor *actor) {
    return 0;
}

s32 func_003C2B30(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

#ifdef NON_MATCHING
s32 func_003C2B40(UnkAI *ai, UnkActor *actor) {
    return (s16)(actor->info->unk0E * 100 / actor->unk13E);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C1330", func_003C2B40);
#endif

#ifdef NON_MATCHING
s32 func_003C2B80(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C1330", func_003C2B80);
#endif

s32 func_003C2C00(UnkAI *ai, UnkActor *actor) {
    return actor->unk140;
}
