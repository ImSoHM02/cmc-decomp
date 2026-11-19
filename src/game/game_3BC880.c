#include "common.h"
#include "game/actor.h"
#include "game/battle.h"
#include "game/ai.h"
#include <stdlib.h>
#include <string.h>

/* The battle AI (docs/game-engine.md, "Battle AI"), 0x3BC880-0x3D3290 (docs/units.md): the
 * entry points that the AI script handlers call (func_003BC880 to func_003D1660) and their
 * helpers. ai_eval_criterion scores one criterion for every
 * actor through the handler tables g_ai_value_funcs (value handlers, `(ai, actor)`) and g_ai_score_funcs
 * (score handlers, `(ai, actor, rank, value)`); the tables interleave the handler pairs
 * func_003C12F0-func_003C39C0, which nothing else references. Then the AI's setup:
 * ai_reset clears the state, ai_weigh_criteria weighs the criteria and clears the scores the
 * actors' settings rule out.
 *
 * Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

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

/* The board at g_board (game_35A5E0). */
typedef struct UnkBoard {
    /* 0x00 */ u32 flags;
    /* 0x04 */ UnkSize *sizes[8];
    /* 0x24 */ s32 size;
    /* 0x28 */ char pad28[8];
    /* 0x30 */ UnkCell *cells;
} UnkBoard;

/* One cell of a reach map from func_003D2490: the step count at 0x02, 0xFFFF where unreachable. */
typedef struct UnkReachCell {
    /* 0x00 */ u16 unk00;
    /* 0x02 */ u16 steps;
} UnkReachCell;

extern "C" {

extern UnkBoard *g_board;
void *func_0014F460(size_t size, unsigned short alignment);
void func_0014F610(void *block);
void func_003D2490(UnkAI *ai, u8 index, s32 arg2, s32 arg3, UnkReachCell *map);
extern UnkAI *g_battle_ai;
void __dl__FPv(void *p);
UnkAI *func_003BC960(UnkAI *ai);
UnkAI *func_003BC9A0(UnkAI *ai, s32 flags);
extern const u8 D_00423AF0[];
extern const u8 D_0041BE60[][8];
extern const u16 g_tile_set_first[];
/* g_board_actors[16], the first actor of the second side. */
extern UnkActor D_00500E30;

s16 func_003C5980(UnkAI *ai, UnkActor *actor);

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
extern const u8 D_004206D0[][8];
/* g_board_actors[16].unk136. */
extern u8 D_00500F66;
s16 func_003C5880(UnkAI *ai, UnkActor *actor);
u16 func_003BE560(UnkAI *ai);
void func_003BC9F0(UnkAI *ai, s32 arg1);
void func_003BE380(UnkAI *ai, s32 arg1);
void ai_eval_criterion(UnkAI *ai, s32 criterion, s32 weight);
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
void ai_reset(UnkAI *ai);
void func_003C3BD0(UnkAI *ai);
s32 ai_weigh_criteria(UnkAI *ai);
s32 func_003C4080(UnkAI *ai);
s32 board_square_colour(UnkAI *ai, s32 x, s32 y);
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
 * cell id through g_tile_set_first). */
static inline const u8 *Terrain_bonuses(UnkBoard *board, s8 x, s8 z) {
    UnkCell *cell = &board->cells[x + z * board->sizes[board->size]->w];
    return D_0041BE60[(u8)((cell->id & 0xFF) + g_tile_set_first[(cell->id >> 8) & 0xFF])];
}

/* The level nibble of an actor's record in g_battle_state (the same block opens many handlers). */
static inline s32 Actor_level(UnkActor *actor) {
    u8 slot = ((u32)actor - (u32)g_board_actors) / sizeof(UnkActor);
    return g_battle_state.ai.params[slot].level & 0xF;
}

/* Creates the AI (`new UnkAI` written out: operator new, then the constructor func_003BC960)
 * if there is none, and sets the four weights D_00509844-D_0050984A to 100 when all are 0. */
extern "C" void func_003BC880(void) {
    extern u16 D_00509844;
    extern u16 D_00509846;
    extern u16 D_00509848;
    extern u16 D_0050984A;

    if (g_battle_ai == NULL) {
        UnkAI *ai = (UnkAI *)operator new(sizeof(UnkAI));
        if (ai != NULL) {
            ai = func_003BC960(ai);
        }
        g_battle_ai = ai;
    }
    if (D_00509844 + D_00509846 + D_00509848 + D_0050984A == 0) {
        D_00509844 = 100;
        D_00509846 = 100;
        D_00509848 = 100;
        D_0050984A = 100;
    }
}

extern "C" void func_003BC920(void) {
    if (g_battle_ai != NULL) {
        func_003BC9A0(g_battle_ai, 1);
    }
    g_battle_ai = NULL;
}

extern "C" UnkAI *func_003BC960(UnkAI *ai) {
    memset(ai->moves, 0, sizeof(ai->moves));
    ai->moveCount = 0;
    ai->unk2FC2 = 0;
    return ai;
}

extern "C" UnkAI *func_003BC9A0(UnkAI *ai, s32 flags) {
    if (ai) {
        if ((s16)flags > 0) {
            __dl__FPv(ai);
        }
    }
    return ai;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003BC9F0);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003BCB90);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003BD170);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003BD880);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003BE380);

#ifdef NON_MATCHING
/* The element whose terrain bonuses add up highest over the whole board (the first on a tie). */
u16 func_003BE560(UnkAI *ai) {
    u16 sums[8];
    UnkBoard *board;
    UnkCell *cell;
    const u8 *bonus;
    s32 i;
    u16 best;
    u16 element;

    sums[0] = 0;
    sums[1] = 0;
    sums[2] = 0;
    sums[3] = 0;
    sums[4] = 0;
    sums[5] = 0;
    sums[6] = 0;
    sums[7] = 0;
    board = g_board;
    cell = board->cells;
    for (i = 0; i < board->sizes[board->size]->w * board->sizes[board->size]->h; i++, cell++) {
        bonus = D_0041BE60[(cell->id & 0xFF) + g_tile_set_first[(cell->id >> 8) & 0xFF]];
        sums[0] += bonus[0];
        sums[1] += bonus[1];
        sums[2] += bonus[2];
        sums[3] += bonus[3];
        sums[4] += bonus[4];
        sums[5] += bonus[5];
        sums[6] += bonus[6];
        sums[7] += bonus[7];
    }
    element = 0;
    best = 0;
    for (i = 0; i < 8; i++) {
        if (best < sums[i]) {
            best = sums[i];
            element = i;
        }
    }
    return element;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003BE560);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003BE720);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003BEF40);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003BFC60);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C0DB0);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_eval_criterion);

extern "C" s32 func_003C12F0(UnkAI *ai, UnkActor *actor) {
    return actor->unk15A;
}

extern "C" s32 func_003C1300(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return (11 - rank) * 2;
}

extern "C" s32 func_003C1310(UnkAI *ai, UnkActor *actor) {
    return D_00423AF0[actor->unk153];
}
s32 func_003C1330(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

s32 func_003C13B0(UnkAI *ai, UnkActor *actor) {
    return D_00423AF0[actor->unk152];
}

s32 func_003C13D0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

s32 func_003C1450(UnkAI *ai, UnkActor *actor) {
    if (actor->info->id == 0x115) {
        return 0;
    }
    return actor->unk142;
}

s32 func_003C1480(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

s32 func_003C1500(UnkAI *ai, UnkActor *actor) {
    return (s16)actor->unk144;
}

s32 func_003C1510(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

s32 func_003C1590(UnkAI *ai, UnkActor *actor) {
    return (s16)actor->unk13E;
}

s32 func_003C15A0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

s32 func_003C1620(UnkAI *ai, UnkActor *actor) {
    return actor->unk140;
}

s32 func_003C1630(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(10 - rank);
}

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
    UnkBoard *board = g_board;
    UnkCell *cell = &board->cells[(s32)(actor->cur.pos.x / 10.0f) +
                                  (s32)(actor->cur.pos.z / 10.0f) * board->sizes[board->size]->w];
    if (cell->unk06 < actor->info->unk0E + cell->unk04 * actor->unk144) {
        return 0;
    }
    return 15;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C1750);
#endif

s32 func_003C17E0(UnkAI *ai, UnkActor *actor) {
    return 0;
}

#ifdef NON_MATCHING
s32 func_003C17F0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    UnkBoard *board = g_board;
    UnkCell *cell = &board->cells[(s32)(actor->cur.pos.x / 10.0f) +
                                  (s32)(actor->cur.pos.z / 10.0f) * board->sizes[board->size]->w];
    if (Actor_level(actor) < 5) {
        return 0;
    }
    return cell->unk04 ? 10 : 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C17F0);
#endif

s32 func_003C18C0(UnkAI *ai, UnkActor *actor) {
    return actor->info->unk14;
}

s32 func_003C18D0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    s32 v = (s16)value;
    if (v > 3) {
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
    u8 slot = ((u32)actor - (u32)g_board_actors) / sizeof(UnkActor);
    UnkAIMove *move = ai->moves;
    s32 i;

    for (i = 0; i < ai->moveCount; i++, move++) {
        if (!(move->flags & 1)) {
            continue;
        }
        if ((move->flags & 4) && &g_board_actors[move->actor] == actor && !(move->flags & 0x10)) {
            UnkActor *target = &g_board_actors[move->target];
            s16 damage;
            s32 level;
            u16 score;

            func_0032B620(&hit, actor, target, 0, 0, move->x, move->z);
            damage = hit.damage;
            if (damage < 0) {
                damage = 0;
            }
            if (damage >= target->info->unk0E) {
                level = g_battle_state.ai.params[slot].level & 0xF;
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
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C1980);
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

s32 func_003C1BB0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 3) {
        return 7;
    }
    return (s16)(11 - rank);
}

s32 func_003C1C30(UnkAI *ai, UnkActor *actor) {
    return actor->unk136;
}

s32 func_003C1C40(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 0;
    }
    return ai->unk2FC4 == (s16)value ? 5 : 0;
}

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
        if ((move->flags & 4) && &g_board_actors[move->actor] == actor && !(move->flags & 0x10)) {
            if (Element_affinity(element, g_board_actors[move->target].unk136) == 1) {
                return 5;
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C1CE0);
#endif

s32 func_003C1E80(UnkAI *ai, UnkActor *actor) {
    return 0;
}

#ifdef NON_MATCHING
s32 func_003C1E90(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    s32 count;
    s32 i;
    s32 end;
    UnkActor *other;
    UnkAIMove *move;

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
    other = &g_board_actors[i];
    count = 0;
    for (; i < end; i++, other++) {
        if ((other->flags & 1) && !other->info->bits10.bit4) {
            count++;
        }
    }
    move = ai->moves;
    for (i = 0; i < ai->moveCount; i++, move++) {
        if (!(move->flags & 1)) {
            continue;
        }
        if ((move->flags & 4) && &g_board_actors[move->actor] == actor && !(move->flags & 0x10)) {
            if (g_board_actors[move->target].info->id == 0x115) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C1E90);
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
    master = actor->info->owner == 0 ? &D_00500E30 : g_board_actors;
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
        if ((move->flags & 4) && &g_board_actors[move->actor] == actor && !(move->flags & 0x10)) {
            UnkActor *target = &g_board_actors[move->target];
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
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C2050);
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
        if ((move->flags & 4) && &g_board_actors[move->actor] == actor && !(move->flags & 0x10)) {
            other = ai->moves;
            for (j = 0; j < ai->moveCount; j++, other++) {
                if (!(other->flags & 1)) {
                    continue;
                }
                if ((other->flags & 4) && &g_board_actors[other->actor] != actor &&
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
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C22A0);
#endif

s32 func_003C2430(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 0;
    }
    return (s16)((s16)value * 2);
}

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
    board = g_board;
    move = ai->moves;
    for (i = 0; i < ai->moveCount; i++, move++) {
        if (!(move->flags & 1)) {
            continue;
        }
        if ((move->flags & 4) && &g_board_actors[move->actor] == actor && !(move->flags & 0x10)) {
            if (Bonus_best(Terrain_bonuses(board, move->x, move->z)) == element) {
                return 10;
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C24C0);
#endif

s32 func_003C2680(UnkAI *ai, UnkActor *actor) {
    return 0;
}

#ifdef NON_MATCHING
s32 func_003C2690(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    UnkBoard *board = g_board;
    UnkCell *cell = &board->cells[(s32)(actor->cur.pos.x / 10.0f) +
                                  board->sizes[board->size]->w * (s32)(actor->cur.pos.z / 10.0f)];
    u8 danger;

    if (Actor_level(actor) < 3) {
        return 0;
    }
    danger = cell->unk04;
    if (danger != 0) {
        return (s16)(-danger * 2);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C2690);
#endif

s32 func_003C2780(UnkAI *ai, UnkActor *actor) {
    return 0;
}

#ifdef NON_MATCHING
s32 func_003C2790(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    UnkBoard *board = g_board;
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
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C2790);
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
    for (other = &g_board_actors[i]; i < end; i++, other++) {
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
            if (!(move->flags & 0x10) && (move->flags & 4) && &g_board_actors[move->actor] == actor &&
                move->target == i) {
                count++;
            }
        }
    }
    return count ? 10 : 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C28A0);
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

s32 func_003C2B40(UnkAI *ai, UnkActor *actor) {
    return (s16)(actor->info->unk0E * 100 / actor->unk13E);
}

s32 func_003C2B80(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

s32 func_003C2C00(UnkAI *ai, UnkActor *actor) {
    return actor->unk140;
}

s32 func_003C2C10(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

s32 func_003C2C90(UnkAI *ai, UnkActor *actor) {
    return D_00423AF0[actor->unk153];
}

s32 func_003C2CB0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

s32 func_003C2D30(UnkAI *ai, UnkActor *actor) {
    return D_00423AF0[actor->unk152];
}

s32 func_003C2D50(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

s32 func_003C2DD0(UnkAI *ai, UnkActor *actor) {
    if (actor->info->id == 0x115) {
        return 0;
    }
    return actor->unk142;
}

s32 func_003C2E00(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

s32 func_003C2E80(UnkAI *ai, UnkActor *actor) {
    return (s16)actor->unk144;
}

s32 func_003C2E90(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

s32 func_003C2F10(UnkAI *ai, UnkActor *actor) {
    return 0;
}

#ifdef NON_MATCHING
s32 func_003C2F20(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    UnkBoard *board = g_board;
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
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C2F20);
#endif

s32 func_003C3020(UnkAI *ai, UnkActor *actor) {
    return 0;
}

#ifdef NON_MATCHING
s32 func_003C3030(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    UnkBoard *board = g_board;
    UnkCell *cell = &board->cells[(s32)(actor->cur.pos.x / 10.0f) +
                                  board->sizes[board->size]->w * (s32)(actor->cur.pos.z / 10.0f)];
    u8 danger;

    if (Actor_level(actor) < 4) {
        return 0;
    }
    danger = cell->unk04;
    if (danger != 0 && actor->info->id != 0x115) {
        return danger * 2;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C3030);
#endif

s32 func_003C3120(UnkAI *ai, UnkActor *actor) {
    return 0;
}

#ifdef NON_MATCHING
s32 func_003C3130(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    UnkBoard *board = g_board;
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
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C3130);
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
    best = Bonus_best(Terrain_bonuses(g_board, actor->cur.pos.x / 10.0f, actor->cur.pos.z / 10.0f));
    if (Element_affinity(actor->unk136, best) == -1) {
        return 4;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C31E0);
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
    for (other = &g_board_actors[i]; i < end; i++, other++) {
        func_003C5980(ai, other);
    }
    total += func_003C5880(ai, actor);
    return total;
}

s32 func_003C34E0(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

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
    s32 count;
    s32 i;
    s32 end;
    UnkActor *other;
    UnkAIMove *move;

    if (actor->info->owner == 0) {
        i = 16;
        end = 32;
    } else {
        i = 0;
        end = 16;
    }
    other = &g_board_actors[i];
    count = 0;
    for (; i < end; i++, other++) {
        if ((other->flags & 1) && !other->info->bits10.bit4) {
            count++;
        }
    }
    move = ai->moves;
    for (i = 0; i < ai->moveCount; i++, move++) {
        if (!(move->flags & 1)) {
            continue;
        }
        if ((move->flags & 4) && &g_board_actors[move->actor] == actor && !(move->flags & 0x10)) {
            if (g_board_actors[move->target].info->id == 0x115) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C35D0);
#endif

s32 func_003C3720(UnkAI *ai, UnkActor *actor) {
    return 0;
}

#ifdef NON_MATCHING
s32 func_003C3730(UnkAI *ai, UnkActor *actor, s32 rank, s32 value) {
    UnkBoard *board = g_board;
    UnkCell *cell = &board->cells[(s32)(actor->cur.pos.x / 10.0f) +
                                  (s32)(actor->cur.pos.z / 10.0f) * board->sizes[board->size]->w];
    if (cell->unk06 < actor->info->unk0E + actor->unk144) {
        return 0;
    }
    return 30;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C3730);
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
    UnkActor *master = &g_board_actors[actor->info->owner == 0 ? 0 : 16];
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
void ai_reset(UnkAI *ai) {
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
    ai->unk2FC8 = Bonus_best(D_004206D0[g_battle_state.vars.unk14E]);
    count = 0;
    for (i = 16; i < 32; i++) {
        if ((g_board_actors[i].flags & 1) && !g_board_actors[i].info->bits10.bit4 &&
            g_board_actors[i].info->bits10.bit3) {
            count++;
        }
    }
    ai->unk2FCA = count;
    count = 0;
    for (i = 0; i < 16; i++) {
        if ((g_board_actors[i].flags & 1) && !g_board_actors[i].info->bits10.bit4 &&
            g_board_actors[i].info->bits10.bit3) {
            count++;
        }
    }
    ai->unk2FCC = count;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_reset);
#endif

void func_003C3BD0(UnkAI *ai) {
    func_003BC9F0(ai, 0x15);
    func_003BE380(ai, 0);
}

#ifdef NON_MATCHING
s32 ai_weigh_criteria(UnkAI *ai) {
    s32 i;
    s32 j;

    func_003BC9F0(ai, 0x12);
    ai_eval_criterion(ai, 0, 1);
    ai_eval_criterion(ai, 1, 1);
    ai_eval_criterion(ai, 2, 1);
    ai_eval_criterion(ai, 3, 1);
    ai_eval_criterion(ai, 4, 1);
    ai_eval_criterion(ai, 5, 1);
    ai_eval_criterion(ai, 6, 2);
    ai_eval_criterion(ai, 7, 0);
    ai_eval_criterion(ai, 8, 0);
    ai_eval_criterion(ai, 9, 0);
    ai_eval_criterion(ai, 10, 0);
    ai_eval_criterion(ai, 11, 0);
    ai_eval_criterion(ai, 12, 0);
    ai_eval_criterion(ai, 13, 0);
    ai_eval_criterion(ai, 14, 0);
    ai_eval_criterion(ai, 15, 0);
    for (i = 0; i < 32; i++) {
        UnkAIParam *param = &g_battle_state.ai.params[i];
        UnkActor *actor = &g_board_actors[i];

        switch (param->kind) {
        case 0x10:
            if (param->arg < 32 && (g_board_actors[param->arg].flags & 1) &&
                !g_board_actors[param->arg].info->bits10.bit4 && g_board_actors[param->arg].info->bits10.bit3) {
                for (j = 0; j < 16; j++) {
                    ai->scores[i][j] = 0;
                }
            }
            break;
        case 0x11:
            if (g_battle_state.vars.round < param->arg) {
                for (j = 0; j < 16; j++) {
                    ai->scores[i][j] = 0;
                }
            }
            break;
        case 0x12: {
            s16 n = 0;
            for (j = 0; j < 32; j++) {
                if (g_board_actors[j].info->bits10.bit4 && g_board_actors[j].info->owner == actor->info->owner) {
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
            UnkBoard *board = g_board;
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
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_weigh_criteria);
#endif

#ifdef NON_MATCHING
/* Clears counters 0x10-0x1D of every actor that has no live move with flags 1 and 4 (and
 * not 0x10) left. */
s32 func_003C4080(UnkAI *ai) {
    s32 actor;
    s32 i;
    s32 k;

    ai_eval_criterion(ai, 0x10, 5);
    ai_eval_criterion(ai, 0x12, 6);
    ai_eval_criterion(ai, 0x15, 4);
    ai_eval_criterion(ai, 0x16, 4);
    ai_eval_criterion(ai, 0x17, 4);
    ai_eval_criterion(ai, 0x19, 4);
    ai_eval_criterion(ai, 0x1A, 4);
    ai_eval_criterion(ai, 0x1B, 4);
    ai_eval_criterion(ai, 0x1C, 4);
    ai_eval_criterion(ai, 0x1D, 4);
    for (actor = 0; actor < 32; actor++) {
        for (i = 0; i < ai->moveCount; i++) {
            UnkAIMove *move = &ai->moves[i];

            if ((move->flags & 1) && (move->flags & 4) && !(move->flags & 0x10) &&
                move->actor == actor) {
                break;
            }
        }
        if (i == ai->moveCount) {
            for (k = 0x10; k < 0x1E; k++) {
                ai->scores[actor][k] = 0;
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C4080);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C4230);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C45C0);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C52D0);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C5680);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C5880);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C5980);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C5A80);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C6040);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C6690);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C6A80);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C6C40);

/* The colour of board square (x, y), x 1-9 and y 4-13, as 1 or -1 in a checkerboard; 0 off the
 * board. */
s32 board_square_colour(UnkAI *ai, s32 x, s32 y) {
    if ((u8)x <= 0 || (u8)x >= 10 || (u8)y < 4 || (u8)y > 13) {
        return 0;
    }
    if ((u8)(x - 1) & 1) {
        return ((u8)(y - 4) & 1) ? 1 : -1;
    }
    return ((u8)(y - 4) & 1) ? -1 : 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C6F30);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C7610);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C7A90);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C8560);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003CA640);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003CABC0);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003CB120);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003CB3E0);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003CB8F0);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003CBEB0);

#ifdef NON_MATCHING
extern "C" u16 func_003CC4C0(UnkAI *ai, u8 index) {
    UnkActor *actor = &g_board_actors[index];
    s8 x = (s32)(actor->cur.pos.x / 10.0f);
    s8 z = (s32)(actor->cur.pos.z / 10.0f);
    UnkSize *size = g_board->sizes[g_board->size];
    s8 h = size->h;
    s8 w = size->w;
    UnkReachCell *map = (UnkReachCell *)func_0014F460(h * (w * sizeof(UnkReachCell)), 8);
    s32 first;
    s32 last;
    u16 best;
    s32 i;
    UnkActor *other;

    if (actor->info->owner == 0) {
        first = 16;
        last = 32;
    } else {
        first = 0;
        last = 16;
    }
    best = 0xFFFF;
    for (i = first, other = &g_board_actors[i]; i < last; i++, other++) {
        if ((other->flags & 1) && !other->info->bits10.bit4) {
            u16 steps;
            func_003D2490(ai, i, 8, 0, map);
            steps = map[x + z * w].steps;
            if (steps != 0xFFFF && steps < best) {
                best = steps;
            }
        }
    }
    if (map != NULL) {
        func_0014F610(map);
    }
    return best;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003CC4C0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003CC6A0);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003CD7E0);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003CDF50);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003CFEA0);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003D1660);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003D2490);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003D2CD0);
