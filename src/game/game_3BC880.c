#include "common.h"
#include "game/actor.h"
#include "game/battle.h"
#include "game/ai.h"
#include <stdlib.h>
#include <string.h>

/* The battle AI (docs/game-engine.md, "Battle AI"), 0x3BC880-0x3D3290 (docs/units.md): the
 * entry points that the AI script handlers call (ai_create to func_003D1660) and their
 * helpers. ai_eval_criterion scores one criterion for every
 * actor through the handler tables g_ai_value_funcs (value handlers, `(ai, actor)`) and g_ai_score_funcs
 * (score handlers, `(ai, actor, rank, value)`); the tables interleave the handler pairs
 * ai_crit00_value-ai_crit63_score, which nothing else references. Then the AI's setup:
 * ai_reset clears the state, ai_weigh_criteria weighs the criteria and clears the scores the
 * actors' settings rule out.
 *
 * Criterion k has the value handler g_ai_value_funcs[k] and the score handler
 * g_ai_score_funcs[k]; only 0-14, 16, 18-27, 32-41, 44 and 48-51 do anything, the rest return 0. Most score
 * handlers first read the actor's AI level (Actor_level) and give a fixed score or none below
 * it. Criteria 0-15 weigh the actor itself (ai_weigh_criteria), 16-29 its attack moves in the
 * move list (ai_weigh_attack_criteria).
 *
 * Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

/* A 16-byte cell of the board grid. */
typedef struct BoardCell {
    /* 0x00 */ u16 id;
    /* 0x02 */ u16 flags;
    /* 0x04 */ u8 threatCount; /* actors of the other side that can attack the cell (ai_build_threat_map) */
    /* 0x05 */ u8 threatActor; /* the last of them, so each counts once */
    /* 0x06 */ u16 threatDamage; /* board_add_terrain_bonus's terrain value plus their
                                  * halfwords 0x142 (likely attack), at most 0x7FFF */
    /* 0x08 */ char pad08[8];
} BoardCell;

/* A grid of the board: width and height first. */
typedef struct BoardGrid {
    /* 0x00 */ u8 w;
    /* 0x01 */ u8 h;
} BoardGrid;

/* The board at g_board (game_35A5E0). */
typedef struct Board {
    /* 0x00 */ u32 flags;
    /* 0x04 */ BoardGrid *grids[8];
    /* 0x24 */ s32 gridIndex;
    /* 0x28 */ char pad28[8];
    /* 0x30 */ BoardCell *cells;
} Board;

/* One cell of a reach map from ai_reach_map: the fewest moves that reach the cell (0xFFFE where
 * another actor stands) and the fewest moves after which the cell can be attacked; 0xFFFF where
 * neither happens. */
typedef struct ReachCell {
    /* 0x00 */ u16 moves;
    /* 0x02 */ u16 attackMoves;
} ReachCell;

extern "C" {

extern Board *g_board;
void *func_0014F460(size_t size, unsigned short alignment);
void func_0014F610(void *block);
void ai_reach_map(BattleAI *ai, u8 index, s32 rounds, s32 blockActors, ReachCell *map);
extern BattleAI *g_battle_ai;
void __dl__FPv(void *p);
BattleAI *battle_ai_init(BattleAI *ai);
BattleAI *battle_ai_delete(BattleAI *ai, s32 flags);
extern const u8 D_00423AF0[];
extern const u8 g_tile_side_value[][8];
extern const u16 g_tile_set_first[];
/* g_board_actors[16], the first actor of the second side. */
extern UnkActor D_00500E30;

s16 ai_dist_enemy_master(BattleAI *ai, UnkActor *actor);

s32 ai_crit01_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit02_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit02_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit03_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit03_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit04_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit04_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit05_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit05_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit06_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit06_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit07_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit07_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit08_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit08_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit09_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit09_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit10_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit10_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit11_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit11_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit12_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit12_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit13_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit13_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit14_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit14_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit15_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit15_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit16_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit16_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit17_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit17_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit18_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit18_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit19_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit19_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit20_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit20_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit21_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit21_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit22_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit22_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit23_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit23_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit24_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit24_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit25_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit25_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit26_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit26_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit27_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit27_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit28_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit28_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit29_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit29_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit30_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit30_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit31_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit31_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit32_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit32_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit33_value(BattleAI *ai, UnkActor *actor);
extern const u8 g_tile_side_bonus[][8];
/* g_board_actors[16].unk136. */
extern u8 D_00500F66;
s16 ai_dist_own_master(BattleAI *ai, UnkActor *actor);
u16 ai_terrain_element(BattleAI *ai);
void ai_select_actors(BattleAI *ai, s32 arg1);
void ai_build_moves(BattleAI *ai, s32 second);
void ai_eval_criterion(BattleAI *ai, s32 criterion, s32 weight);
s32 ai_crit33_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit34_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit34_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit35_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit35_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit36_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit36_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit37_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit37_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit38_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit38_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit39_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit39_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit40_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit40_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit41_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit41_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit42_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit42_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit43_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit43_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit44_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit44_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit45_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit45_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit46_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit46_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit47_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit47_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit48_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit48_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit49_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit49_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit50_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit50_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit51_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit51_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit52_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit52_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit53_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit53_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit54_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit54_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit55_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit55_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit56_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit56_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit57_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit57_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit58_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit58_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit59_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit59_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit60_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit60_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit61_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit61_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit62_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit62_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
s32 ai_crit63_value(BattleAI *ai, UnkActor *actor);
s32 ai_crit63_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value);
void ai_reset(BattleAI *ai);
void ai_build_side1_moves(BattleAI *ai);
s32 ai_weigh_criteria(BattleAI *ai);
s32 ai_weigh_attack_criteria(BattleAI *ai);
s32 board_square_colour(BattleAI *ai, s32 x, s32 y);
/* unit prototypes end */
}

/* 1 when element `a` beats element `b`, -1 when it loses to it (the two 8-byte tables are local
 * arrays copied from D_00424BB8 and D_00424BC0 at each use; also in ai_crit41_score). */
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

/* The eight element bonuses of a board cell's terrain (g_tile_side_value, the terrain index from the
 * cell id through g_tile_set_first). */
static inline const u8 *Terrain_bonuses(Board *board, s8 x, s8 z) {
    BoardCell *cell = &board->cells[x + z * board->grids[board->gridIndex]->w];
    return g_tile_side_value[(u8)((cell->id & 0xFF) + g_tile_set_first[(cell->id >> 8) & 0xFF])];
}

/* The level nibble of an actor's record in g_battle_state (the same block opens many handlers). */
static inline s32 Actor_level(UnkActor *actor) {
    u8 slot = ((u32)actor - (u32)g_board_actors) / sizeof(UnkActor);
    return g_battle_state.ai.params[slot].level & 0xF;
}

/* Creates the AI (`new BattleAI` written out: operator new, then the constructor battle_ai_init)
 * if there is none, and sets the four weights D_00509844-D_0050984A to 100 when all are 0. */
extern "C" void ai_create(void) {
    extern u16 D_00509844;
    extern u16 D_00509846;
    extern u16 D_00509848;
    extern u16 D_0050984A;

    if (g_battle_ai == NULL) {
        BattleAI *ai = (BattleAI *)operator new(sizeof(BattleAI));
        if (ai != NULL) {
            ai = battle_ai_init(ai);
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

/* Deletes the AI state at g_battle_ai (battle_ai_delete with flags 1) and clears the pointer. */
extern "C" void ai_destroy(void) {
    if (g_battle_ai != NULL) {
        battle_ai_delete(g_battle_ai, 1);
    }
    g_battle_ai = NULL;
}

/* The AI state's constructor: clears the move list, the move count and the halfword at 0x2FC2;
 * returns the state. */
extern "C" BattleAI *battle_ai_init(BattleAI *ai) {
    memset(ai->moves, 0, sizeof(ai->moves));
    ai->moveCount = 0;
    ai->moveCount2 = 0;
    return ai;
}

/* The AI state's deleting destructor: frees the state when flags > 0; returns it. */
extern "C" BattleAI *battle_ai_delete(BattleAI *ai, s32 flags) {
    if (ai) {
        if ((s16)flags > 0) {
            __dl__FPv(ai);
        }
    }
    return ai;
}

/* Fills ai->actorIds with the live actors that pass `mask` (8 side 0, 0x10 side 1; 1 card 0x115,
 * 2 card info bit 3, 4 the others), skipping card info bit 4, bit 0 of info byte 0x11 and
 * actors whose cost (0x140) is
 * above the value at 0x8C8 of g_battle_player's 0x54-byte record in g_battle_state; pads the
 * list with 0xFFFF and zeroes the values. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_select_actors);

/* Adds a move (flags 3: live, moves) to `out` for each cell the actor can walk to this turn: the
 * steps of its move pattern g_range_patterns[byte 0x152] (dx, dz, flags, the step it continues or 0xFF;
 * g_range_pattern_counts the counts; dz turned for side 1) through cells board_tile_solid accepts and without an
 * actor of the other side (func_0036BEC0, and func_0036BF10 for steps with flag 0x80, also let a
 * step pass); a step with flag 0x40 is a stop when its cell is empty. Returns the number added. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_add_walk_moves);

/* Adds an attack move to `out` for each target the actor can attack from (x, z): its attack
 * pattern g_range_patterns[byte 0x153] marks the cells in range (flag 0x40 steps); a live actor of the
 * other side in range gives flags 5 (target = its index), a range cell whose tile id has bit 0x100
 * gives flags 0x15 (target = that cell's number among such cells); flag 2 is added when `from`
 * (the index of the walk move it starts from) is not 0. None for card 0x115 or card info bit 3.
 * Returns the number added. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_add_attack_moves);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003BD880);

/* Builds the candidate moves of every actor in ai->actorIds: a stay move (flags 1), its walk moves
 * (ai_add_walk_moves) and, from the stay cell and each walk move, its attack moves (ai_add_attack_moves).
 * `second` 0 fills ai->moves from 0 and moveCount, otherwise from moves[512] and moveCount2. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_build_moves);

#ifdef NON_MATCHING
/* The element whose terrain bonuses add up highest over the whole board (the first on a tie). */
u16 ai_terrain_element(BattleAI *ai) {
    u16 sums[8];
    Board *board;
    BoardCell *cell;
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
    for (i = 0; i < board->grids[board->gridIndex]->w * board->grids[board->gridIndex]->h; i++, cell++) {
        bonus = g_tile_side_value[(cell->id & 0xFF) + g_tile_set_first[(cell->id >> 8) & 0xFF]];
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
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_terrain_element);
#endif

/* Builds the threat map for actor `index`: clears every cell's threatCount, threatActor and
 * threatDamage, adds board_add_terrain_bonus's terrain value, then for each live actor of the
 * other side that can attack (not card info bit 3 or 4, not card 0x115) walks its move pattern
 * from its cell and, from every stop, its attack pattern, counting it once per cell reached
 * (threatCount + 1, its 0x142 added to threatDamage). Cells of actors with info byte 0x11 bit 0,
 * other than `index`, block the walks. The handlers then test threatDamage against the actor's
 * card info 0x0E (likely HP) plus threatCount times its 0x144. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_build_threat_map);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003BEF40);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003BFC60);

/* Picks a live actor of the other side for actor `index` by `mode` (low nibble): 0 the side's
 * first slot (its master), 1 the nearest by board distance, 2 the one with the lowest byte at
 * D_005097C0 + 0x10E + its index. Writes it to `*out` and returns 1, or returns 0 when there is
 * none or the mode is unknown. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_pick_enemy);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_eval_criterion);

/* Criterion 0's value handler (g_ai_value_funcs[0]): the actor's halfword at 0x15A. */
extern "C" s32 ai_crit00_value(BattleAI *ai, UnkActor *actor) {
    return actor->unk15A;
}

/* Criterion 0's score handler (g_ai_score_funcs[0]): 2 * (11 - rank), with no AI level test. */
extern "C" s32 ai_crit00_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return (11 - rank) * 2;
}

/* Criterion 1's value handler (g_ai_value_funcs[1]): D_00423AF0 at the actor's byte 0x153. */
extern "C" s32 ai_crit01_value(BattleAI *ai, UnkActor *actor) {
    return D_00423AF0[actor->unk153];
}

/* Criterion 1's score handler (g_ai_score_funcs[1]): 7 below AI level 2, otherwise 11 - rank
 * (the actor's rank 1-32 by value, from ai_eval_criterion). */
s32 ai_crit01_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

/* Criterion 2's value handler (g_ai_value_funcs[2]): D_00423AF0 at the actor's byte 0x152. */
s32 ai_crit02_value(BattleAI *ai, UnkActor *actor) {
    return D_00423AF0[actor->unk152];
}

/* Criterion 2's score handler (g_ai_score_funcs[2]): 7 below AI level 2, otherwise 11 - rank
 * (the actor's rank 1-32 by value, from ai_eval_criterion). */
s32 ai_crit02_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

/* Criterion 3's value handler (g_ai_value_funcs[3]): the actor's halfword at 0x142, 0 for card
 * 0x115. */
s32 ai_crit03_value(BattleAI *ai, UnkActor *actor) {
    if (actor->info->id == 0x115) {
        return 0;
    }
    return actor->unk142;
}

/* Criterion 3's score handler (g_ai_score_funcs[3]): 7 below AI level 2, otherwise 11 - rank
 * (the actor's rank 1-32 by value, from ai_eval_criterion). */
s32 ai_crit03_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

/* Criterion 4's value handler (g_ai_value_funcs[4]): the actor's halfword at 0x144. */
s32 ai_crit04_value(BattleAI *ai, UnkActor *actor) {
    return (s16)actor->unk144;
}

/* Criterion 4's score handler (g_ai_score_funcs[4]): 7 below AI level 2, otherwise 11 - rank
 * (the actor's rank 1-32 by value, from ai_eval_criterion). */
s32 ai_crit04_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

/* Criterion 5's value handler (g_ai_value_funcs[5]): the actor's halfword at 0x13E. */
s32 ai_crit05_value(BattleAI *ai, UnkActor *actor) {
    return (s16)actor->unk13E;
}

/* Criterion 5's score handler (g_ai_score_funcs[5]): 7 below AI level 2, otherwise 11 - rank
 * (the actor's rank 1-32 by value, from ai_eval_criterion). */
s32 ai_crit05_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

/* Criterion 6's value handler (g_ai_value_funcs[6]): the actor's halfword at 0x140 (its cost). */
s32 ai_crit06_value(BattleAI *ai, UnkActor *actor) {
    return actor->cost;
}

/* Criterion 6's score handler (g_ai_score_funcs[6]): 7 below AI level 2, otherwise 10 - rank
 * (the actor's rank 1-32 by value, from ai_eval_criterion). */
s32 ai_crit06_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(10 - rank);
}

/* Criterion 7's value handler (g_ai_value_funcs[7]): the actor's element (0x136). */
s32 ai_crit07_value(BattleAI *ai, UnkActor *actor) {
    return actor->element;
}

/* Criterion 7's score handler (g_ai_score_funcs[7]): 2 when the value equals masterElement
 * (the element of side 1's master). */
s32 ai_crit07_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return ai->masterElement == (s16)value ? 2 : 0;
}

/* Criterion 8's value handler (g_ai_value_funcs[8]): the actor's element (0x136). */
s32 ai_crit08_value(BattleAI *ai, UnkActor *actor) {
    return actor->element;
}

/* Criterion 8's score handler (g_ai_score_funcs[8]): 2 when the value equals terrainElement
 * (the board's strongest terrain element). */
s32 ai_crit08_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return ai->terrainElement == (s16)value ? 2 : 0;
}

/* Criterion 9's value handler (g_ai_value_funcs[9]): the actor's element (0x136). */
s32 ai_crit09_value(BattleAI *ai, UnkActor *actor) {
    return actor->element;
}

/* Criterion 9's score handler (g_ai_score_funcs[9]): 2 when the value equals fieldElement. */
s32 ai_crit09_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return ai->fieldElement == (s16)value ? 2 : 0;
}

/* Criterion 10's value handler (g_ai_value_funcs[10]): returns 0; the score handler works from
 * the actor alone. */
s32 ai_crit10_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 10's score handler (g_ai_score_funcs[10]): 15 unless the actor's cell halfword 6
 * is below the card info's 0x0E plus the cell byte 4 times the actor's 0x144, then 0. */
#ifdef NON_MATCHING
s32 ai_crit10_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    Board *board = g_board;
    BoardCell *cell = &board->cells[(s32)(actor->cur.pos.x / 10.0f) +
                                  (s32)(actor->cur.pos.z / 10.0f) * board->grids[board->gridIndex]->w];
    if (cell->threatDamage < actor->info->unk0E + cell->threatCount * actor->unk144) {
        return 0;
    }
    return 15;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_crit10_score);
#endif

/* Criterion 11's value handler (g_ai_value_funcs[11]): returns 0; the score handler works from
 * the actor alone. */
s32 ai_crit11_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 11's score handler (g_ai_score_funcs[11]): from AI level 5, 10 when the actor's
 * cell byte 4 is not 0. */
#ifdef NON_MATCHING
s32 ai_crit11_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    Board *board = g_board;
    BoardCell *cell = &board->cells[(s32)(actor->cur.pos.x / 10.0f) +
                                  (s32)(actor->cur.pos.z / 10.0f) * board->grids[board->gridIndex]->w];
    if (Actor_level(actor) < 5) {
        return 0;
    }
    return cell->threatCount ? 10 : 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_crit11_score);
#endif

/* Criterion 12's value handler (g_ai_value_funcs[12]): byte 0x14 of the actor's card info. */
s32 ai_crit12_value(BattleAI *ai, UnkActor *actor) {
    return actor->info->unk14;
}

/* Criterion 12's score handler (g_ai_score_funcs[12]): 5 times the value, at most 15. */
s32 ai_crit12_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    s32 v = (s16)value;
    if (v > 3) {
        return 15;
    }
    return (s16)(v * 5);
}

/* Criterion 13's value handler (g_ai_value_funcs[13]): returns 0; the score handler works from
 * the actor alone. */
s32 ai_crit13_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 13's score handler (g_ai_score_funcs[13]): always 5 (the game keeps a compare of
 * liveCount1 with liveCount0). */
s32 ai_crit13_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    /* Both paths return 5, but the game keeps the compare. */
    if (ai->liveCount1 > ai->liveCount0) {
        return 5;
    }
    return 5;
}

/* Criterion 14's value handler (g_ai_value_funcs[14]): bit 5 of the actor's card info flags at
 * 0x10. */
s32 ai_crit14_value(BattleAI *ai, UnkActor *actor) {
    return actor->info->bits10.bit5;
}

/* Criterion 14's score handler (g_ai_score_funcs[14]): 20 when the value is set. */
s32 ai_crit14_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return value ? 20 : 0;
}

/* Criterion 15 (unused): both handlers return 0. */
s32 ai_crit15_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 15's score handler (g_ai_score_funcs[15]): returns 0. */
s32 ai_crit15_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 16's value handler (g_ai_value_funcs[16]): scores each of the actor's live attack
 * moves with battle_attack_calc_at (the damage, or for a kill a score set by the AI level)
 * into the move, and returns the best move score. */
#ifdef NON_MATCHING
s32 ai_crit16_value(BattleAI *ai, UnkActor *actor) {
    AttackSideState hit;
    s16 best = -1;
    u8 slot = ((u32)actor - (u32)g_board_actors) / sizeof(UnkActor);
    AIMove *move = ai->moves;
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

            battle_attack_calc_at(&hit, actor, target, 0, 0, move->x, move->z);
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
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_crit16_value);
#endif

/* Criterion 16's score handler (g_ai_score_funcs[16]): 3 * (15 - rank). */
s32 ai_crit16_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return (15 - rank) * 3;
}

/* Criterion 17 (unused): both handlers return 0. */
s32 ai_crit17_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 17's score handler (g_ai_score_funcs[17]): returns 0. */
s32 ai_crit17_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 18's value handler (g_ai_value_funcs[18]): the actor's halfword at 0x140 (its
 * cost). */
s32 ai_crit18_value(BattleAI *ai, UnkActor *actor) {
    return actor->cost;
}

/* Criterion 18's score handler (g_ai_score_funcs[18]): 7 below AI level 3, otherwise 11 - rank
 * (the actor's rank 1-32 by value, from ai_eval_criterion). */
s32 ai_crit18_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 3) {
        return 7;
    }
    return (s16)(11 - rank);
}

/* Criterion 19's value handler (g_ai_value_funcs[19]): the actor's element (0x136). */
s32 ai_crit19_value(BattleAI *ai, UnkActor *actor) {
    return actor->element;
}

/* Criterion 19's score handler (g_ai_score_funcs[19]): from AI level 2, 5 when the value
 * equals masterElement. */
s32 ai_crit19_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 0;
    }
    return ai->masterElement == (s16)value ? 5 : 0;
}

/* Criterion 20's value handler (g_ai_value_funcs[20]): returns 0; the score handler works from
 * the actor alone. */
s32 ai_crit20_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 20's score handler (g_ai_score_funcs[20]): from AI level 4, 5 when one of the
 * actor's attack moves targets an actor whose element it beats (Element_affinity). */
#ifdef NON_MATCHING
s32 ai_crit20_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    u8 element;
    AIMove *move;
    s32 i;

    if (Actor_level(actor) < 4) {
        return 0;
    }
    element = actor->element;
    move = ai->moves;
    for (i = 0; i < ai->moveCount; i++, move++) {
        if (!(move->flags & 1)) {
            continue;
        }
        if ((move->flags & 4) && &g_board_actors[move->actor] == actor && !(move->flags & 0x10)) {
            if (Element_affinity(element, g_board_actors[move->target].element) == 1) {
                return 5;
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_crit20_score);
#endif

/* Criterion 21's value handler (g_ai_value_funcs[21]): returns 0; the score handler works from
 * the actor alone. */
s32 ai_crit21_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 21's score handler (g_ai_score_funcs[21]): from AI level 4, 20 when an attack move
 * targets card 0x115 or the other side has exactly two live actors. */
#ifdef NON_MATCHING
s32 ai_crit21_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    s32 count;
    s32 i;
    s32 end;
    UnkActor *other;
    AIMove *move;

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
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_crit21_score);
#endif

/* Criterion 22's value handler (g_ai_value_funcs[22]): returns 0; the score handler works from
 * the actor alone. */
s32 ai_crit22_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 22's score handler (g_ai_score_funcs[22]): from AI level 6, 10 when an attack
 * target stands between the actor and the opposing master (see the comment in the body on card
 * 0x115). */
#ifdef NON_MATCHING
s32 ai_crit22_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    UnkActor *master;
    AIMove *move;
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
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_crit22_score);
#endif

/* Criterion 23's value handler (g_ai_value_funcs[23]): for each of the actor's attack moves,
 * counts the other actors with a move on the same target; returns 1 plus the smallest count, a
 * minimum that starts at 0 as written. */
#ifdef NON_MATCHING
s32 ai_crit23_value(BattleAI *ai, UnkActor *actor) {
    u8 counts[32];
    u16 fewest;
    AIMove *move;
    AIMove *other;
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
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_crit23_value);
#endif

/* Criterion 23's score handler (g_ai_score_funcs[23]): from AI level 2, twice the value. */
s32 ai_crit23_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 0;
    }
    return (s16)((s16)value * 2);
}

/* Criterion 24's value handler (g_ai_value_funcs[24]): returns 0; the score handler works from
 * the actor alone. */
s32 ai_crit24_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 24's score handler (g_ai_score_funcs[24]): from AI level 3, 10 when an attack
 * move's cell has the actor's element as its best terrain element. */
#ifdef NON_MATCHING
s32 ai_crit24_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    u8 element;
    Board *board;
    AIMove *move;
    s32 i;

    if (Actor_level(actor) < 3) {
        return 0;
    }
    element = actor->element;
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
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_crit24_score);
#endif

/* Criterion 25's value handler (g_ai_value_funcs[25]): returns 0; the score handler works from
 * the actor alone. */
s32 ai_crit25_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 25's score handler (g_ai_score_funcs[25]): from AI level 3, -2 times the actor's
 * cell byte 4. */
#ifdef NON_MATCHING
s32 ai_crit25_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    Board *board = g_board;
    BoardCell *cell = &board->cells[(s32)(actor->cur.pos.x / 10.0f) +
                                  board->grids[board->gridIndex]->w * (s32)(actor->cur.pos.z / 10.0f)];
    u8 danger;

    if (Actor_level(actor) < 3) {
        return 0;
    }
    danger = cell->threatCount;
    if (danger != 0) {
        return (s16)(-danger * 2);
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_crit25_score);
#endif

/* Criterion 26's value handler (g_ai_value_funcs[26]): returns 0; the score handler works from
 * the actor alone. */
s32 ai_crit26_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 26's score handler (g_ai_score_funcs[26]): from AI level 3, -10 under the cell
 * test of criterion 10, else 0. */
#ifdef NON_MATCHING
s32 ai_crit26_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    Board *board = g_board;
    BoardCell *cell = &board->cells[(s32)(actor->cur.pos.x / 10.0f) +
                                  (s32)(actor->cur.pos.z / 10.0f) * board->grids[board->gridIndex]->w];
    if (Actor_level(actor) < 3) {
        return 0;
    }
    if (cell->threatDamage < actor->info->unk0E + cell->threatCount * actor->unk144) {
        return 0;
    }
    return -10;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_crit26_score);
#endif

/* Criterion 27's value handler (g_ai_value_funcs[27]): returns 0; the score handler works from
 * the actor alone. */
s32 ai_crit27_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 27's score handler (g_ai_score_funcs[27]): from AI level 3, 10 when the actor has
 * an attack move on an opposing actor that is no farther from it than that actor's distance to
 * its opposing master (ai_dist_enemy_master). */
#ifdef NON_MATCHING
s32 ai_crit27_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    UnkActor *other;
    AIMove *move;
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
        s16 reach = ai_dist_enemy_master(ai, other);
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
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_crit27_score);
#endif

/* Criterion 28 (unused): both handlers return 0. */
s32 ai_crit28_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 28's score handler (g_ai_score_funcs[28]): returns 0. */
s32 ai_crit28_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 29 (unused): both handlers return 0. */
s32 ai_crit29_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 29's score handler (g_ai_score_funcs[29]): returns 0. */
s32 ai_crit29_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 30 (unused): both handlers return 0. */
s32 ai_crit30_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 30's score handler (g_ai_score_funcs[30]): returns 0. */
s32 ai_crit30_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 31 (unused): both handlers return 0. */
s32 ai_crit31_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 31's score handler (g_ai_score_funcs[31]): returns 0. */
s32 ai_crit31_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 32's value handler (g_ai_value_funcs[32]): the card info's halfword at 0x0E as a
 * percentage of the actor's halfword at 0x13E. */
s32 ai_crit32_value(BattleAI *ai, UnkActor *actor) {
    return (s16)(actor->info->unk0E * 100 / actor->unk13E);
}

/* Criterion 32's score handler (g_ai_score_funcs[32]): 7 below AI level 2, otherwise 11 - rank
 * (the actor's rank 1-32 by value, from ai_eval_criterion). */
s32 ai_crit32_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

/* Criterion 33's value handler (g_ai_value_funcs[33]): the actor's halfword at 0x140 (its
 * cost). */
s32 ai_crit33_value(BattleAI *ai, UnkActor *actor) {
    return actor->cost;
}

/* Criterion 33's score handler (g_ai_score_funcs[33]): 7 below AI level 2, otherwise 11 - rank
 * (the actor's rank 1-32 by value, from ai_eval_criterion). */
s32 ai_crit33_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

/* Criterion 34's value handler (g_ai_value_funcs[34]): D_00423AF0 at the actor's byte 0x153. */
s32 ai_crit34_value(BattleAI *ai, UnkActor *actor) {
    return D_00423AF0[actor->unk153];
}

/* Criterion 34's score handler (g_ai_score_funcs[34]): 7 below AI level 2, otherwise 11 - rank
 * (the actor's rank 1-32 by value, from ai_eval_criterion). */
s32 ai_crit34_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

/* Criterion 35's value handler (g_ai_value_funcs[35]): D_00423AF0 at the actor's byte 0x152. */
s32 ai_crit35_value(BattleAI *ai, UnkActor *actor) {
    return D_00423AF0[actor->unk152];
}

/* Criterion 35's score handler (g_ai_score_funcs[35]): 7 below AI level 2, otherwise 11 - rank
 * (the actor's rank 1-32 by value, from ai_eval_criterion). */
s32 ai_crit35_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

/* Criterion 36's value handler (g_ai_value_funcs[36]): the actor's halfword at 0x142, 0 for
 * card 0x115. */
s32 ai_crit36_value(BattleAI *ai, UnkActor *actor) {
    if (actor->info->id == 0x115) {
        return 0;
    }
    return actor->unk142;
}

/* Criterion 36's score handler (g_ai_score_funcs[36]): 7 below AI level 2, otherwise 11 - rank
 * (the actor's rank 1-32 by value, from ai_eval_criterion). */
s32 ai_crit36_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

/* Criterion 37's value handler (g_ai_value_funcs[37]): the actor's halfword at 0x144. */
s32 ai_crit37_value(BattleAI *ai, UnkActor *actor) {
    return (s16)actor->unk144;
}

/* Criterion 37's score handler (g_ai_score_funcs[37]): 7 below AI level 2, otherwise 11 - rank
 * (the actor's rank 1-32 by value, from ai_eval_criterion). */
s32 ai_crit37_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

/* Criterion 38's value handler (g_ai_value_funcs[38]): returns 0; the score handler works from
 * the actor alone. */
s32 ai_crit38_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 38's score handler (g_ai_score_funcs[38]): from AI level 4, 5 under the cell test
 * of criterion 10, else 0. */
#ifdef NON_MATCHING
s32 ai_crit38_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    Board *board = g_board;
    BoardCell *cell = &board->cells[(s32)(actor->cur.pos.x / 10.0f) +
                                  (s32)(actor->cur.pos.z / 10.0f) * board->grids[board->gridIndex]->w];
    if (Actor_level(actor) < 4) {
        return 0;
    }
    if (cell->threatDamage < actor->info->unk0E + cell->threatCount * actor->unk144) {
        return 0;
    }
    return 5;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_crit38_score);
#endif

/* Criterion 39's value handler (g_ai_value_funcs[39]): returns 0; the score handler works from
 * the actor alone. */
s32 ai_crit39_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 39's score handler (g_ai_score_funcs[39]): from AI level 4, twice the actor's cell
 * byte 4 for any card but 0x115. */
#ifdef NON_MATCHING
s32 ai_crit39_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    Board *board = g_board;
    BoardCell *cell = &board->cells[(s32)(actor->cur.pos.x / 10.0f) +
                                  board->grids[board->gridIndex]->w * (s32)(actor->cur.pos.z / 10.0f)];
    u8 danger;

    if (Actor_level(actor) < 4) {
        return 0;
    }
    danger = cell->threatCount;
    if (danger != 0 && actor->info->id != 0x115) {
        return danger * 2;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_crit39_score);
#endif

/* Criterion 40's value handler (g_ai_value_funcs[40]): returns 0; the score handler works from
 * the actor alone. */
s32 ai_crit40_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 40's score handler (g_ai_score_funcs[40]): 5 times the actor's cell byte 4 for
 * card 0x115 only. */
#ifdef NON_MATCHING
s32 ai_crit40_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    Board *board = g_board;
    BoardCell *cell = &board->cells[(s32)(actor->cur.pos.x / 10.0f) +
                                  (s32)(actor->cur.pos.z / 10.0f) * board->grids[board->gridIndex]->w];
    if (cell->threatCount == 0) {
        return 0;
    }
    if (actor->info->id != 0x115) {
        return 0;
    }
    return cell->threatCount * 5;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_crit40_score);
#endif

/* Criterion 41's value handler (g_ai_value_funcs[41]): returns 0; the score handler works from
 * the actor alone. */
s32 ai_crit41_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 41's score handler (g_ai_score_funcs[41]): from AI level 4, 4 when the actor's
 * element loses to its cell's best terrain element (Element_affinity -1). */
#ifdef NON_MATCHING
s32 ai_crit41_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    u16 best;

    if (Actor_level(actor) < 4) {
        return 0;
    }
    best = Bonus_best(Terrain_bonuses(g_board, actor->cur.pos.x / 10.0f, actor->cur.pos.z / 10.0f));
    if (Element_affinity(actor->element, best) == -1) {
        return 4;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_crit41_score);
#endif

/* Criterion 42 (unused): both handlers return 0. */
s32 ai_crit42_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 42's score handler (g_ai_score_funcs[42]): returns 0. */
s32 ai_crit42_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 43 (unused): both handlers return 0. */
s32 ai_crit43_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 43's score handler (g_ai_score_funcs[43]): returns 0. */
s32 ai_crit43_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 44's value handler (g_ai_value_funcs[44]): the actor's distance to its own master
 * (ai_dist_own_master); it also calls ai_dist_enemy_master for every opposing actor and drops the results. */
s32 ai_crit44_value(BattleAI *ai, UnkActor *actor) {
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
        ai_dist_enemy_master(ai, other);
    }
    total += ai_dist_own_master(ai, actor);
    return total;
}

/* Criterion 44's score handler (g_ai_score_funcs[44]): 7 below AI level 2, otherwise 11 - rank
 * (the actor's rank 1-32 by value, from ai_eval_criterion). */
s32 ai_crit44_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

/* Criterion 45 (unused): both handlers return 0. */
s32 ai_crit45_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 45's score handler (g_ai_score_funcs[45]): returns 0. */
s32 ai_crit45_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 46 (unused): both handlers return 0. */
s32 ai_crit46_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 46's score handler (g_ai_score_funcs[46]): returns 0. */
s32 ai_crit46_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 47 (unused): both handlers return 0. */
s32 ai_crit47_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 47's score handler (g_ai_score_funcs[47]): returns 0. */
s32 ai_crit47_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 48's value handler (g_ai_value_funcs[48]): returns 0; the score handler works from
 * the actor alone. */
s32 ai_crit48_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 48's score handler (g_ai_score_funcs[48]): 30 when an attack move targets card
 * 0x115 or the other side has exactly two live actors (criterion 21 without the level test). */
#ifdef NON_MATCHING
s32 ai_crit48_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    s32 count;
    s32 i;
    s32 end;
    UnkActor *other;
    AIMove *move;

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
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_crit48_score);
#endif

/* Criterion 49's value handler (g_ai_value_funcs[49]): returns 0; the score handler works from
 * the actor alone. */
s32 ai_crit49_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 49's score handler (g_ai_score_funcs[49]): 30 unless the actor's cell halfword 6
 * is below the card info's 0x0E plus the actor's 0x144, then 0. */
#ifdef NON_MATCHING
s32 ai_crit49_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    Board *board = g_board;
    BoardCell *cell = &board->cells[(s32)(actor->cur.pos.x / 10.0f) +
                                  (s32)(actor->cur.pos.z / 10.0f) * board->grids[board->gridIndex]->w];
    if (cell->threatDamage < actor->info->unk0E + actor->unk144) {
        return 0;
    }
    return 30;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_crit49_score);
#endif

/* Criterion 50's value handler (g_ai_value_funcs[50]): returns 0; the score handler works from
 * the actor alone. */
s32 ai_crit50_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 50's score handler (g_ai_score_funcs[50]): 10 when the card info's halfword 0x0E
 * equals the actor's 0x13E. */
s32 ai_crit50_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return actor->info->unk0E == actor->unk13E ? 10 : 0;
}

/* Criterion 51's value handler (g_ai_value_funcs[51]): returns 0; the score handler works from
 * the actor alone. */
s32 ai_crit51_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 51's score handler (g_ai_score_funcs[51]): 10 when the same holds for the actor's
 * own master (actor 0 or 16). */
s32 ai_crit51_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    UnkActor *master = &g_board_actors[actor->info->owner == 0 ? 0 : 16];
    return master->info->unk0E == master->unk13E ? 10 : 0;
}

/* Criterion 52 (unused): both handlers return 0. */
s32 ai_crit52_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 52's score handler (g_ai_score_funcs[52]): returns 0. */
s32 ai_crit52_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 53 (unused): both handlers return 0. */
s32 ai_crit53_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 53's score handler (g_ai_score_funcs[53]): returns 0. */
s32 ai_crit53_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 54 (unused): both handlers return 0. */
s32 ai_crit54_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 54's score handler (g_ai_score_funcs[54]): returns 0. */
s32 ai_crit54_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 55 (unused): both handlers return 0. */
s32 ai_crit55_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 55's score handler (g_ai_score_funcs[55]): returns 0. */
s32 ai_crit55_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 56 (unused): both handlers return 0. */
s32 ai_crit56_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 56's score handler (g_ai_score_funcs[56]): returns 0. */
s32 ai_crit56_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 57 (unused): both handlers return 0. */
s32 ai_crit57_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 57's score handler (g_ai_score_funcs[57]): returns 0. */
s32 ai_crit57_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 58 (unused): both handlers return 0. */
s32 ai_crit58_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 58's score handler (g_ai_score_funcs[58]): returns 0. */
s32 ai_crit58_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 59 (unused): both handlers return 0. */
s32 ai_crit59_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 59's score handler (g_ai_score_funcs[59]): returns 0. */
s32 ai_crit59_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 60 (unused): both handlers return 0. */
s32 ai_crit60_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 60's score handler (g_ai_score_funcs[60]): returns 0. */
s32 ai_crit60_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 61 (unused): both handlers return 0. */
s32 ai_crit61_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 61's score handler (g_ai_score_funcs[61]): returns 0. */
s32 ai_crit61_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 62 (unused): both handlers return 0. */
s32 ai_crit62_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 62's score handler (g_ai_score_funcs[62]): returns 0. */
s32 ai_crit62_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 63 (unused): both handlers return 0. */
s32 ai_crit63_value(BattleAI *ai, UnkActor *actor) {
    return 0;
}

/* Criterion 63's score handler (g_ai_score_funcs[63]): returns 0. */
s32 ai_crit63_score(BattleAI *ai, UnkActor *actor, s32 rank, s32 value) {
    return 0;
}

/* Clears every actor's values and criterion scores, then fills the summary fields: the element
 * of side 1's master, the board's and the field's elements, and each side's count of live actors
 * with card info bit 3 and not bit 4. */
#ifdef NON_MATCHING
void ai_reset(BattleAI *ai) {
    s32 count;
    s32 i;
    s32 j;

    for (i = 0; i < 32; i++) {
        ai->values[i] = 0;
        ai->actorIds[i] = 0;
        for (j = 0; j < 53; j++) {
            ai->scores[i][j] = 0;
        }
    }
    ai->masterElement = D_00500F66;
    ai->terrainElement = ai_terrain_element(ai);
    ai->fieldElement = Bonus_best(g_tile_side_bonus[g_battle_state.vars.unk14E]);
    count = 0;
    for (i = 16; i < 32; i++) {
        if ((g_board_actors[i].flags & 1) && !g_board_actors[i].info->bits10.bit4 &&
            g_board_actors[i].info->bits10.bit3) {
            count++;
        }
    }
    ai->liveCount1 = count;
    count = 0;
    for (i = 0; i < 16; i++) {
        if ((g_board_actors[i].flags & 1) && !g_board_actors[i].info->bits10.bit4 &&
            g_board_actors[i].info->bits10.bit3) {
            count++;
        }
    }
    ai->liveCount0 = count;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_reset);
#endif

/* Lists side 1's actors except those with card info bit 3 (ai_select_actors mask 0x15) and builds
 * their candidate moves into the first list (ai_build_moves(ai, 0)). */
void ai_build_side1_moves(BattleAI *ai) {
    ai_select_actors(ai, 0x15);
    ai_build_moves(ai, 0);
}

/* Scores criteria 0-15 (weights 1 for 0-5, 2 for 6, 0 for 7-15) after ai_select_actors(ai, 0x12),
 * then clears those scores for each actor whose AI setting kind (0x10-0x13) rules it out this
 * turn; returns 0. */
#ifdef NON_MATCHING
s32 ai_weigh_criteria(BattleAI *ai) {
    s32 i;
    s32 j;

    ai_select_actors(ai, 0x12);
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
        AISettings *param = &g_battle_state.ai.params[i];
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
            Board *board = g_board;
            BoardCell *cell = &board->cells[(s32)(actor->cur.pos.x / 10.0f) +
                                          (s32)(actor->cur.pos.z / 10.0f) * board->grids[board->gridIndex]->w];
            u16 hp = actor->info->unk0E;
            s16 spare = cell->threatDamage - hp - cell->threatCount * actor->unk144;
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

/* Scores the attack criteria 0x10, 0x12, 0x15-0x17 and 0x19-0x1D (weights 5, 6, then 4), then
 * clears scores 0x10-0x1D of every actor that has no live attack move (flags 1 and 4, not 0x10)
 * left; returns 0. */
#ifdef NON_MATCHING
s32 ai_weigh_attack_criteria(BattleAI *ai) {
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
            AIMove *move = &ai->moves[i];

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
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_weigh_attack_criteria);
#endif

/* Scores criteria 32-45 (weights 2 for 32 and 44, 1 for 34-37, 0 for 38-43 and 45; 33 is not
 * scored) and clears them for every actor with no walk move (flags 1 and 2) in the first list.
 * An actor whose setting kind is 10-15 and who stands on its anchor cell (AISettings x, z) gets
 * kind - 8, and its scores 32-45 are cleared too when the setting's byte 1 is below 0x15.
 * Returns 0. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_weigh_walk_criteria);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C45C0);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C52D0);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C5680);

/* The board distance in tiles (|dx| + |dz| of the positions over 10) from an actor to its own
 * side's master, or 999 when either is not live or is card info bit 4. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_dist_own_master);

/* The same distance from an actor to the other side's master. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_dist_enemy_master);

/* Updates the AI setting kinds of actor `index`'s side for this turn (after the threat map of
 * ai_build_threat_map): for each of its live actors (not card info bit 4) a kind becomes 1 when byte 2 of
 * the setting is 1 and there is threat on the cell read, 3 becomes 0xB, and kinds 2 and 4-7 fall
 * back to 0 when their condition ends (2: no own actor with info bit 3 and func_00395040's share
 * below 30; 4: info 0x08 below the cell's threat less threatCount times 0x144; 5: the other
 * side's live non-master actors under 34 percent of those plus its info-bit-4 ones; 6: at least
 * `arg` own non-master actors with info bit 4; 7: that threat margin at least `arg` percent of
 * info 0x08); kind 9 falls back to 0 when no own actor has kind 8. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_update_setting_kinds);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C6040);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C6690);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C6A80);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C6C40);

/* The colour of board square (x, y), x 1-9 and y 4-13, as 1 or -1 in a checkerboard; 0 off the
 * board. */
s32 board_square_colour(BattleAI *ai, s32 x, s32 y) {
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

/* Rates every live actor that can attack (not card info bit 4, not card 0x115): the damage it would
 * deal from its cell to each live actor of the other side (battle_attack_calc_at), each capped at
 * that target's halfword 0x138, as a percentage of the targets' summed 0x138, stored at
 * D_005097C0 + 0xEE + index; then numbers the actors 1, 2, ... by that percentage, highest first,
 * at D_005097C0 + 0x10E + index (ai_pick_enemy mode 2 picks the lowest number). */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_rank_attackers);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003CB3E0);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003CB8F0);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003CBEB0);

/* The fewest moves after which some live actor of the other side can attack actor `index`'s
 * cell (a ai_reach_map map of 8 rounds from each, other actors not blocking), or 0xFFFF when
 * none can. */
#ifdef NON_MATCHING
extern "C" u16 ai_enemy_attack_moves(BattleAI *ai, u8 index) {
    UnkActor *actor = &g_board_actors[index];
    s8 x = (s32)(actor->cur.pos.x / 10.0f);
    s8 z = (s32)(actor->cur.pos.z / 10.0f);
    BoardGrid *size = g_board->grids[g_board->gridIndex];
    s8 h = size->h;
    s8 w = size->w;
    ReachCell *map = (ReachCell *)func_0014F460(h * (w * sizeof(ReachCell)), 8);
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
            ai_reach_map(ai, i, 8, 0, map);
            steps = map[x + z * w].attackMoves;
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
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_enemy_attack_moves);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003CC6A0);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003CD7E0);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003CDF50);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003CFEA0);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003D1660);

/* Fills `map` (`w * h` ReachCell) for actor `index` by rounds: round n takes every cell first
 * reached in n moves, walks the actor's move pattern (g_range_patterns[byte 0x152]) from it to mark its
 * endpoints n + 1, and from each endpoint the attack pattern (byte 0x153) to mark attackMoves n + 1;
 * `rounds` rounds (8 from ai_enemy_attack_moves). With `blockActors` set the cells of the other
 * live actors are 0xFFFE and are not moved through. `ai` is not used. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_reach_map);

INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003D2CD0);
