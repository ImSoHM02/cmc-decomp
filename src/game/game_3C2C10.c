#include "common.h"
#include "game/actor.h"

/* More scoring handlers of the battle AI (see game_3C1330: the tables D_00424BD0 and D_00424CD0
 * interleave the two units), then the AI's setup: func_003C39D0 clears the state,
 * func_003C3C10 weighs the criteria and clears the scores the actors' settings rule out.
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
extern u8 D_0048FF2E;
extern u8 D_0048FF2F;
extern const u8 D_004206D0[][8];
/* D_004FEA30[16].unk136. */
extern u8 D_00500F66;
extern u8 D_0049072B[][0x2E];
extern UnkBoard *D_005033A0;
extern const u8 D_00423AF0[];
extern const u8 D_0041BE60[][8];
extern const u16 D_00421610[];
/* D_004FEA30[16], the first actor of the second side. */
extern UnkActor D_00500E30;

s16 func_003C5980(UnkAI *ai, UnkActor *actor);
s16 func_003C5880(UnkAI *ai, UnkActor *actor);
s16 func_003BE560(UnkAI *ai);
void func_003BC9F0(UnkAI *ai, s32 arg1);
void func_003BE380(UnkAI *ai, s32 arg1);
void func_003C1000(UnkAI *ai, s32 criterion, s32 weight);
void func_0032B620(UnkSlotState *state, UnkActor *actor, UnkActor *target, s32 arg3, s32 arg4, s16 x, s16 z);

s32 func_003C2C10(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C2C90(UnkAI *ai, UnkActor *actor);
s32 func_003C2CB0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C2D30(UnkAI *ai, UnkActor *actor);
s32 func_003C2D50(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C2DD0(UnkAI *ai, UnkActor *actor);
s32 func_003C2E00(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C2E80(UnkAI *ai, UnkActor *actor);
s32 func_003C2E90(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C2F10(UnkAI *ai, UnkActor *actor);
s32 func_003C2F20(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C3020(UnkAI *ai, UnkActor *actor);
s32 func_003C3030(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C3120(UnkAI *ai, UnkActor *actor);
s32 func_003C3130(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C31D0(UnkAI *ai, UnkActor *actor);
s32 func_003C31E0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C33D0(UnkAI *ai, UnkActor *actor);
s32 func_003C33E0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C33F0(UnkAI *ai, UnkActor *actor);
s32 func_003C3400(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C3410(UnkAI *ai, UnkActor *actor);
s32 func_003C34E0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C3560(UnkAI *ai, UnkActor *actor);
s32 func_003C3570(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C3580(UnkAI *ai, UnkActor *actor);
s32 func_003C3590(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C35A0(UnkAI *ai, UnkActor *actor);
s32 func_003C35B0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C35C0(UnkAI *ai, UnkActor *actor);
s32 func_003C35D0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C3720(UnkAI *ai, UnkActor *actor);
s32 func_003C3730(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C37C0(UnkAI *ai, UnkActor *actor);
s32 func_003C37D0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C37F0(UnkAI *ai, UnkActor *actor);
s32 func_003C3800(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C3850(UnkAI *ai, UnkActor *actor);
s32 func_003C3860(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C3870(UnkAI *ai, UnkActor *actor);
s32 func_003C3880(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C3890(UnkAI *ai, UnkActor *actor);
s32 func_003C38A0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C38B0(UnkAI *ai, UnkActor *actor);
s32 func_003C38C0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C38D0(UnkAI *ai, UnkActor *actor);
s32 func_003C38E0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C38F0(UnkAI *ai, UnkActor *actor);
s32 func_003C3900(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C3910(UnkAI *ai, UnkActor *actor);
s32 func_003C3920(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C3930(UnkAI *ai, UnkActor *actor);
s32 func_003C3940(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C3950(UnkAI *ai, UnkActor *actor);
s32 func_003C3960(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C3970(UnkAI *ai, UnkActor *actor);
s32 func_003C3980(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C3990(UnkAI *ai, UnkActor *actor);
s32 func_003C39A0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 func_003C39B0(UnkAI *ai, UnkActor *actor);
s32 func_003C39C0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value);
void func_003C39D0(UnkAI *ai);
void func_003C3BD0(UnkAI *ai);
s32 func_003C3C10(UnkAI *ai);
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
s32 func_003C2C10(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C2C10", func_003C2C10);
#endif

s32 func_003C2C90(UnkAI *ai, UnkActor *actor) {
    return D_00423AF0[actor->unk153];
}

#ifdef NON_MATCHING
s32 func_003C2CB0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C2C10", func_003C2CB0);
#endif

s32 func_003C2D30(UnkAI *ai, UnkActor *actor) {
    return D_00423AF0[actor->unk152];
}

#ifdef NON_MATCHING
s32 func_003C2D50(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C2C10", func_003C2D50);
#endif

s32 func_003C2DD0(UnkAI *ai, UnkActor *actor) {
    if (actor->info->id == 0x115) {
        return 0;
    }
    return actor->unk142;
}

#ifdef NON_MATCHING
s32 func_003C2E00(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C2C10", func_003C2E00);
#endif

s32 func_003C2E80(UnkAI *ai, UnkActor *actor) {
    return (s16)actor->unk144;
}

#ifdef NON_MATCHING
s32 func_003C2E90(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C2C10", func_003C2E90);
#endif

s32 func_003C2F10(UnkAI *ai, UnkActor *actor) {
    return 0;
}

#ifdef NON_MATCHING
s32 func_003C2F20(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    UnkBoard *board = D_005033A0;
    UnkCell *cell = &board->cells[(s32)(actor->cur.pos.x / 10.0f) +
                                  (s32)(actor->cur.pos.z / 10.0f) * board->sizes[board->size]->w];
    if (Actor_level(actor) < 4) {
        return 0;
    }
    if (cell->unk06 < actor->info->unk0E + cell->unk04 * actor->unk144) {
        return 0;
    }
    return 5;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C2C10", func_003C2F20);
#endif

s32 func_003C3020(UnkAI *ai, UnkActor *actor) {
    return 0;
}

#ifdef NON_MATCHING
s32 func_003C3030(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    UnkBoard *board = D_005033A0;
    UnkCell *cell = &board->cells[(s32)(actor->cur.pos.x / 10.0f) +
                                  (s32)(actor->cur.pos.z / 10.0f) * board->sizes[board->size]->w];
    if (Actor_level(actor) < 4) {
        return 0;
    }
    if (cell->unk04 == 0) {
        return 0;
    }
    if (actor->info->id == 0x115) {
        return 0;
    }
    return cell->unk04 * 2;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C2C10", func_003C3030);
#endif

s32 func_003C3120(UnkAI *ai, UnkActor *actor) {
    return 0;
}

#ifdef NON_MATCHING
s32 func_003C3130(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    UnkBoard *board = D_005033A0;
    UnkCell *cell = &board->cells[(s32)(actor->cur.pos.x / 10.0f) +
                                  (s32)(actor->cur.pos.z / 10.0f) * board->sizes[board->size]->w];
    if (cell->unk04 == 0) {
        return 0;
    }
    if (actor->info->id != 0x115) {
        return 0;
    }
    return cell->unk04 * 5;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C2C10", func_003C3130);
#endif

s32 func_003C31D0(UnkAI *ai, UnkActor *actor) {
    return 0;
}

#ifdef NON_MATCHING
s32 func_003C31E0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    u16 best;

    if (Actor_level(actor) < 4) {
        return 0;
    }
    best = Bonus_best(Terrain_bonuses(D_005033A0, actor->cur.pos.x / 10.0f, actor->cur.pos.z / 10.0f));
    if (Element_affinity(actor->unk136, best) == -1) {
        return 4;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C2C10", func_003C31E0);
#endif

s32 func_003C33D0(UnkAI *ai, UnkActor *actor) {
    return 0;
}

s32 func_003C33E0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

s32 func_003C33F0(UnkAI *ai, UnkActor *actor) {
    return 0;
}

s32 func_003C3400(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

#ifdef NON_MATCHING
s32 func_003C3410(UnkAI *ai, UnkActor *actor) {
    UnkActor *other;
    s32 i;
    s32 end;
    s16 total = 0;

    if (actor->info->owner == 0) {
        i = 16;
        end = 32;
    } else {
        i = 0;
        end = 16;
    }
    for (other = &D_004FEA30[i]; i < end; i++, other++) {
        func_003C5980(ai, other);
    }
    total += func_003C5880(ai, actor);
    return total;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C2C10", func_003C3410);
#endif

#ifdef NON_MATCHING
s32 func_003C34E0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C2C10", func_003C34E0);
#endif

s32 func_003C3560(UnkAI *ai, UnkActor *actor) {
    return 0;
}

s32 func_003C3570(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

s32 func_003C3580(UnkAI *ai, UnkActor *actor) {
    return 0;
}

s32 func_003C3590(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

s32 func_003C35A0(UnkAI *ai, UnkActor *actor) {
    return 0;
}

s32 func_003C35B0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

s32 func_003C35C0(UnkAI *ai, UnkActor *actor) {
    return 0;
}

#ifdef NON_MATCHING
s32 func_003C35D0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    UnkActor *other;
    UnkAIMove *move;
    s32 count;
    s32 i;
    s32 end;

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
                return 30;
            }
            if (count == 2) {
                return 30;
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C2C10", func_003C35D0);
#endif

s32 func_003C3720(UnkAI *ai, UnkActor *actor) {
    return 0;
}

#ifdef NON_MATCHING
s32 func_003C3730(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    UnkBoard *board = D_005033A0;
    UnkCell *cell = &board->cells[(s32)(actor->cur.pos.x / 10.0f) +
                                  (s32)(actor->cur.pos.z / 10.0f) * board->sizes[board->size]->w];
    if (cell->unk06 < actor->info->unk0E + actor->unk144) {
        return 0;
    }
    return 30;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C2C10", func_003C3730);
#endif

s32 func_003C37C0(UnkAI *ai, UnkActor *actor) {
    return 0;
}

s32 func_003C37D0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return actor->info->unk0E == actor->unk13E ? 10 : 0;
}

s32 func_003C37F0(UnkAI *ai, UnkActor *actor) {
    return 0;
}

s32 func_003C3800(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    UnkActor *master = &D_004FEA30[actor->info->owner == 0 ? 0 : 16];
    return master->info->unk0E == master->unk13E ? 10 : 0;
}

s32 func_003C3850(UnkAI *ai, UnkActor *actor) {
    return 0;
}

s32 func_003C3860(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

s32 func_003C3870(UnkAI *ai, UnkActor *actor) {
    return 0;
}

s32 func_003C3880(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

s32 func_003C3890(UnkAI *ai, UnkActor *actor) {
    return 0;
}

s32 func_003C38A0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

s32 func_003C38B0(UnkAI *ai, UnkActor *actor) {
    return 0;
}

s32 func_003C38C0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

s32 func_003C38D0(UnkAI *ai, UnkActor *actor) {
    return 0;
}

s32 func_003C38E0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

s32 func_003C38F0(UnkAI *ai, UnkActor *actor) {
    return 0;
}

s32 func_003C3900(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

s32 func_003C3910(UnkAI *ai, UnkActor *actor) {
    return 0;
}

s32 func_003C3920(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

s32 func_003C3930(UnkAI *ai, UnkActor *actor) {
    return 0;
}

s32 func_003C3940(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

s32 func_003C3950(UnkAI *ai, UnkActor *actor) {
    return 0;
}

s32 func_003C3960(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

s32 func_003C3970(UnkAI *ai, UnkActor *actor) {
    return 0;
}

s32 func_003C3980(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

s32 func_003C3990(UnkAI *ai, UnkActor *actor) {
    return 0;
}

s32 func_003C39A0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

s32 func_003C39B0(UnkAI *ai, UnkActor *actor) {
    return 0;
}

s32 func_003C39C0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

#ifdef NON_MATCHING
void func_003C39D0(UnkAI *ai) {
    s32 count;
    s32 i;
    s32 j;

    for (i = 0; i < 32; i++) {
        ai->values[i] = 0;
        ai->unk00[i] = 0;
        for (j = 0; j < 53; j++) {
            ai->scores[i][j] = 0;
        }
    }
    ai->unk2FC4 = D_00500F66;
    ai->unk2FC6 = func_003BE560(ai);
    ai->unk2FC8 = Bonus_best(D_004206D0[D_0048FF2E]);
    count = 0;
    for (i = 16; i < 32; i++) {
        if ((D_004FEA30[i].flags & 1) && !D_004FEA30[i].info->bits10.bit4 &&
            D_004FEA30[i].info->bits10.bit3) {
            count++;
        }
    }
    ai->unk2FCA = count;
    count = 0;
    for (i = 0; i < 16; i++) {
        if ((D_004FEA30[i].flags & 1) && !D_004FEA30[i].info->bits10.bit4 &&
            D_004FEA30[i].info->bits10.bit3) {
            count++;
        }
    }
    ai->unk2FCC = count;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C2C10", func_003C39D0);
#endif

void func_003C3BD0(UnkAI *ai) {
    func_003BC9F0(ai, 0x15);
    func_003BE380(ai, 0);
}

#ifdef NON_MATCHING
s32 func_003C3C10(UnkAI *ai) {
    s32 i;
    s32 j;

    func_003BC9F0(ai, 0x12);
    func_003C1000(ai, 0, 1);
    func_003C1000(ai, 1, 1);
    func_003C1000(ai, 2, 1);
    func_003C1000(ai, 3, 1);
    func_003C1000(ai, 4, 1);
    func_003C1000(ai, 5, 1);
    func_003C1000(ai, 6, 2);
    func_003C1000(ai, 7, 0);
    func_003C1000(ai, 8, 0);
    func_003C1000(ai, 9, 0);
    func_003C1000(ai, 10, 0);
    func_003C1000(ai, 11, 0);
    func_003C1000(ai, 12, 0);
    func_003C1000(ai, 13, 0);
    func_003C1000(ai, 14, 0);
    func_003C1000(ai, 15, 0);
    for (i = 0; i < 32; i++) {
        UnkAIParam *param = &D_0048FDE0.params[i];
        UnkActor *actor = &D_004FEA30[i];

        switch (param->kind) {
        case 0x10:
            if (param->arg < 32 && (D_004FEA30[param->arg].flags & 1) &&
                !D_004FEA30[param->arg].info->bits10.bit4 && D_004FEA30[param->arg].info->bits10.bit3) {
                for (j = 0; j < 16; j++) {
                    ai->scores[i][j] = 0;
                }
            }
            break;
        case 0x11:
            if (D_0048FF2F < param->arg) {
                for (j = 0; j < 16; j++) {
                    ai->scores[i][j] = 0;
                }
            }
            break;
        case 0x12: {
            s16 n = 0;
            for (j = 0; j < 32; j++) {
                if (D_004FEA30[j].info->bits10.bit4 && D_004FEA30[j].info->owner == actor->info->owner) {
                    n++;
                }
            }
            if (n < param->arg) {
                for (j = 0; j < 16; j++) {
                    ai->scores[i][j] = 0;
                }
            }
            break;
        }
        case 0x13: {
            UnkBoard *board = D_005033A0;
            UnkCell *cell = &board->cells[(s32)(actor->cur.pos.x / 10.0f) +
                                          (s32)(actor->cur.pos.z / 10.0f) * board->sizes[board->size]->w];
            u16 hp = actor->info->unk0E;
            s16 spare = cell->unk06 - hp - cell->unk04 * actor->unk144;
            if (spare <= 0 || spare * 100 / hp >= param->arg) {
                for (j = 0; j < 16; j++) {
                    ai->scores[i][j] = 0;
                }
            }
            break;
        }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3C2C10", func_003C3C10);
#endif
