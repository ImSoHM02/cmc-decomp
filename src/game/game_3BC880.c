#include "common.h"
#include "game/actor.h"
#include "game/battle.h"
#include "game/ai.h"
#include <stdlib.h>
#include <string.h>
#include "game/board.h"
#include "game/shop.h"
#include "game/ranks.h"
#include "game/hitarea.h"
#include "alchemy/igMemoryPool.h"

/* The battle AI (docs/game-engine.md, "Battle AI"), 0x3BC880-0x3D3290 (docs/units.md): the
 * entry points that the AI script handlers call (ai_create to ai_choose_effect_targets) and their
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
 * The second half holds the decision stages script_op_ai_turn runs one after another
 * (ai_decide_actor_action, ai_decide_retreat_move, ai_decide_exchange_move, ai_decide_queued_order, ai_decide_target_attack, ai_decide_tied_actors),
 * each passing on its result while it is 0xFFFF or below 0x8000: below 0x8000 it is an actor
 * plus an action kind (0x1000 attack, 0x2000 walk, 0x3000 card effect, which ai_choose_attack_move,
 * ai_choose_walk_move and ai_choose_effect_targets then complete), from 0x8000 a final decision (0x8000 + a move
 * index, 0x9000-0xE000 + an actor or move). The card-effect helpers rate an effect's targets
 * (ai_rate_damage_effect, ai_rate_heal_effect) in the shared target list g_menu_list.
 *
 * Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

/* One cell of a reach map from ai_reach_map: the fewest moves that reach the cell (0xFFFE where
 * another actor stands) and the fewest moves after which the cell can be attacked; 0xFFFF where
 * neither happens. */
typedef struct ReachCell {
    /* 0x00 */ u16 moves;
    /* 0x02 */ u16 attackMoves;
} ReachCell;

extern "C" {

void *ig_malloc_aligned(size_t size, unsigned short alignment);
void ai_reach_map(BattleAI *ai, u8 index, s32 rounds, s32 blockActors, ReachCell *map);
extern BattleAI *g_battle_ai;
void __dl__FPv(void *p);
BattleAI *battle_ai_init(BattleAI *ai);
BattleAI *battle_ai_delete(BattleAI *ai, s32 flags);
extern const u8 D_00423AF0[];
/* g_board_actors[16], the first actor of the second side. */
extern Actor D_00500E30;

s16 ai_dist_enemy_master(BattleAI *ai, Actor *actor);

s32 ai_crit01_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit02_value(BattleAI *ai, Actor *actor);
s32 ai_crit02_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit03_value(BattleAI *ai, Actor *actor);
s32 ai_crit03_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit04_value(BattleAI *ai, Actor *actor);
s32 ai_crit04_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit05_value(BattleAI *ai, Actor *actor);
s32 ai_crit05_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit06_value(BattleAI *ai, Actor *actor);
s32 ai_crit06_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit07_value(BattleAI *ai, Actor *actor);
s32 ai_crit07_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit08_value(BattleAI *ai, Actor *actor);
s32 ai_crit08_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit09_value(BattleAI *ai, Actor *actor);
s32 ai_crit09_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit10_value(BattleAI *ai, Actor *actor);
s32 ai_crit10_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit11_value(BattleAI *ai, Actor *actor);
s32 ai_crit11_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit12_value(BattleAI *ai, Actor *actor);
s32 ai_crit12_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit13_value(BattleAI *ai, Actor *actor);
s32 ai_crit13_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit14_value(BattleAI *ai, Actor *actor);
s32 ai_crit14_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit15_value(BattleAI *ai, Actor *actor);
s32 ai_crit15_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit16_value(BattleAI *ai, Actor *actor);
s32 ai_crit16_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit17_value(BattleAI *ai, Actor *actor);
s32 ai_crit17_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit18_value(BattleAI *ai, Actor *actor);
s32 ai_crit18_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit19_value(BattleAI *ai, Actor *actor);
s32 ai_crit19_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit20_value(BattleAI *ai, Actor *actor);
s32 ai_crit20_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit21_value(BattleAI *ai, Actor *actor);
s32 ai_crit21_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit22_value(BattleAI *ai, Actor *actor);
s32 ai_crit22_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit23_value(BattleAI *ai, Actor *actor);
s32 ai_crit23_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit24_value(BattleAI *ai, Actor *actor);
s32 ai_crit24_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit25_value(BattleAI *ai, Actor *actor);
s32 ai_crit25_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit26_value(BattleAI *ai, Actor *actor);
s32 ai_crit26_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit27_value(BattleAI *ai, Actor *actor);
s32 ai_crit27_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit28_value(BattleAI *ai, Actor *actor);
s32 ai_crit28_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit29_value(BattleAI *ai, Actor *actor);
s32 ai_crit29_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit30_value(BattleAI *ai, Actor *actor);
s32 ai_crit30_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit31_value(BattleAI *ai, Actor *actor);
s32 ai_crit31_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit32_value(BattleAI *ai, Actor *actor);
s32 ai_crit32_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit33_value(BattleAI *ai, Actor *actor);
/* g_board_actors[16].unk136. */
extern u8 D_00500F66;
s16 ai_dist_own_master(BattleAI *ai, Actor *actor);
u16 ai_terrain_element(BattleAI *ai);
void ai_select_actors(BattleAI *ai, u16 mask);
void ai_build_moves(BattleAI *ai, s32 second);
s32 ai_crit33_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit34_value(BattleAI *ai, Actor *actor);
s32 ai_crit34_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit35_value(BattleAI *ai, Actor *actor);
s32 ai_crit35_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit36_value(BattleAI *ai, Actor *actor);
s32 ai_crit36_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit37_value(BattleAI *ai, Actor *actor);
s32 ai_crit37_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit38_value(BattleAI *ai, Actor *actor);
s32 ai_crit38_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit39_value(BattleAI *ai, Actor *actor);
s32 ai_crit39_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit40_value(BattleAI *ai, Actor *actor);
s32 ai_crit40_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit41_value(BattleAI *ai, Actor *actor);
s32 ai_crit41_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit42_value(BattleAI *ai, Actor *actor);
s32 ai_crit42_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit43_value(BattleAI *ai, Actor *actor);
s32 ai_crit43_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit44_value(BattleAI *ai, Actor *actor);
s32 ai_crit44_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit45_value(BattleAI *ai, Actor *actor);
s32 ai_crit45_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit46_value(BattleAI *ai, Actor *actor);
s32 ai_crit46_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit47_value(BattleAI *ai, Actor *actor);
s32 ai_crit47_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit48_value(BattleAI *ai, Actor *actor);
s32 ai_crit48_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit49_value(BattleAI *ai, Actor *actor);
s32 ai_crit49_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit50_value(BattleAI *ai, Actor *actor);
s32 ai_crit50_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit51_value(BattleAI *ai, Actor *actor);
s32 ai_crit51_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit52_value(BattleAI *ai, Actor *actor);
s32 ai_crit52_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit53_value(BattleAI *ai, Actor *actor);
s32 ai_crit53_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit54_value(BattleAI *ai, Actor *actor);
s32 ai_crit54_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit55_value(BattleAI *ai, Actor *actor);
s32 ai_crit55_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit56_value(BattleAI *ai, Actor *actor);
s32 ai_crit56_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit57_value(BattleAI *ai, Actor *actor);
s32 ai_crit57_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit58_value(BattleAI *ai, Actor *actor);
s32 ai_crit58_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit59_value(BattleAI *ai, Actor *actor);
s32 ai_crit59_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit60_value(BattleAI *ai, Actor *actor);
s32 ai_crit60_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit61_value(BattleAI *ai, Actor *actor);
s32 ai_crit61_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit62_value(BattleAI *ai, Actor *actor);
s32 ai_crit62_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
s32 ai_crit63_value(BattleAI *ai, Actor *actor);
s32 ai_crit63_score(BattleAI *ai, Actor *actor, s32 rank, s32 value);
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
static inline s32 Actor_level(Actor *actor) {
    u8 slot = ((u32)actor - (u32)g_board_actors) / sizeof(Actor);
    return g_battle_state.ai.params[slot].level & 0xF;
}

/* Creates the AI (`new BattleAI` written out: operator new, then the constructor battle_ai_init)
 * if there is none, and sets the four weights g_ai_weight_none-g_ai_weight_effect to 100 when all are 0. */
extern "C" void ai_create(void) {
    extern u16 g_ai_weight_none;
    extern u16 g_ai_weight_attack;
    extern u16 g_ai_weight_walk;
    extern u16 g_ai_weight_effect;

    if (g_battle_ai == NULL) {
        BattleAI *ai = (BattleAI *)operator new(sizeof(BattleAI));
        if (ai != NULL) {
            ai = battle_ai_init(ai);
        }
        g_battle_ai = ai;
    }
    if (g_ai_weight_none + g_ai_weight_attack + g_ai_weight_walk + g_ai_weight_effect == 0) {
        g_ai_weight_none = 100;
        g_ai_weight_attack = 100;
        g_ai_weight_walk = 100;
        g_ai_weight_effect = 100;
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
extern "C" u8 g_battle_player;

#ifdef NON_MATCHING
void ai_select_actors(BattleAI *ai, u16 mask) {
    s32 i;
    s32 count = 0;
    ActorInfo *info;
    u16 id;
    u16 cost;
    u8 player = g_battle_player;

    for (i = 0; i < 32; i++) {
        if ((i >= 16 && (mask & 0x10)) || (i < 16 && (mask & 8))) {
            if (!(g_board_actors[i].flags & 1)) {
                continue;
            }
            info = g_board_actors[i].info;
            if (info->bits10.bit4) {
                continue;
            }
            if (info->bits11.bit0) {
                continue;
            }
            cost = g_board_actors[i].cost;
            if (cost > g_battle_state.players[player].points) {
                continue;
            }
            id = info->id;
            if ((id == 0x115 && (mask & 1)) || (info->bits10.bit3 && (mask & 2)) ||
                (id != 0x115 && !info->bits10.bit3 && (mask & 4))) {
                ai->actorIds[count] = i;
                ai->values[count] = 0;
                count++;
            }
        }
    }
    for (; count < 32; count++) {
        ai->actorIds[count] = 0xFFFF;
        ai->values[count] = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_select_actors);
#endif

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

/* Adds to `out` one move per target of actor `index`'s card effect (its D_0041AB90 record: the
 * type in the low nibble, the target form in bits 1-3 of byte 1; card 0x115 picks its record by
 * level as battle_screen_actor_effect_text does): flags 9 on a live actor actor_card_effect_can_target accepts, 0x49 for forms
 * 1-2, and 0xC9/0x1C9/0x2C9/0x3C9 for form 3, one per direction (bits 8-9), with the
 * direction's cell in D_004934EF/D_004934F0. Returns the number added, 0 for card info bit 3.
 * Flag 8 (an effect move) is known only from here and ai_decide_queued_order's order kind 4. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_add_effect_moves);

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

/* Tests board condition `cond` (low 6 bits pick the test through jtbl_00459BE0; bit 7 negates
 * the answer) over the cell rectangle (x0, z0) to (x1, z1), the end excluded, with an actor
 * `arg` and a threshold `value`: test 0 asks whether actor `arg` is live, not card info bit 4,
 * and stands in the rectangle; tests 1 and 2 take side 0's (1) or side 1's (2) live actor in it
 * that ai_rank_attackers ranks first and ask whether its HP (info 0x0E) is at least `value`
 * percent of its halfword 0x13E; test 3 asks the same of actor `arg`. Returns 1 or 0. The four
 * script_op_ai_find_* handlers pass the whole board, one cell, a rectangle or the cells around
 * an actor; tests 4-11 are not read yet. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_test_area_condition);

/* Counts how many conditions of list `list` (0 or 1) of actor `index`'s AISettings hold, for
 * func_003C45C0 to compare with needA or needB. The enemy the tests look at comes from
 * ai_pick_enemy with modeA or modeB; each condition's test (bits 0-4, jtbl_00459C10; 0 compares
 * g_battle_turn with its argument, 1 counts side 0's live actors; others use ai_build_threat_map,
 * ai_add_effect_moves, actor_cell_rule_met and battle_effect_damage_list) is negated by bit 7; a
 * failed condition with bit 5 returns 0, and when there are bit-6 conditions and all of them
 * hold it returns condCounts instead. Returns 0 for an actor that is not live, is card info
 * bit 4 or has bit 1 of info byte 0x11. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_count_conds_met);

/* Picks a live actor of the other side for actor `index` by `mode` (low nibble): 0 the side's
 * first slot (its master), 1 the nearest by board distance (cell steps), 2 the one with the lowest
 * rank byte (g_ai_orders.ranks, indexed by actor). Actors with info bit 4 are skipped. Writes it to
 * `*out` and returns 1, or returns 0 when there is none or the mode is unknown. */
#ifdef NON_MATCHING
extern "C" s32 ai_pick_enemy(BattleAI *ai, u8 index, u8 mode, s8 *out) {
    s32 found;
    s8 oz;

    found = 0;

    if (index < 32) {
        Actor *actor;
        s32 i;
        s32 end;
        Actor *other;
        u16 best;
        u16 pick;

        actor = &g_board_actors[index];

        if (actor->info->owner == 0) {
            i = 16;
            end = 32;
        } else {
            i = 0;
            end = 16;
        }
        s8 x = actor->cur.pos.x / 10.0f;
        s8 z = actor->cur.pos.z / 10.0f;
        other = &g_board_actors[i];
        switch (mode & 0xF) {
        case 0:
            *out = i;
            found++;
            break;
        case 1:
            best = 0xFFFF;
            for (; i < end; i++, other++) {
                if ((other->flags & 1) && !other->info->bits10.bit4) {
                    s8 ox;
                    u16 distance;

                    ox = other->cur.pos.x / 10.0f;
                    oz = other->cur.pos.z / 10.0f;
                    distance = abs(ox - x) + abs(oz - z);

                    if (distance < best) {
                        best = distance;
                        pick = i;
                    }
                }
            }
            if (best != 0xFFFF) {
                *out = pick;
                found++;
            }
            break;
        case 2:
            best = 0xFFFF;
            for (; i < end; i++, other++) {
                if ((other->flags & 1) && !other->info->bits10.bit4) {
                    if (g_ai_orders.ranks[i] < best) {
                        best = g_ai_orders.ranks[i];
                        pick = i;
                    }
                }
            }
            if (best != 0xFFFF) {
                *out = pick;
                found++;
            }
            break;
        }
    }
    return found;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_pick_enemy);
#endif

extern "C" {
extern s32 (*g_ai_value_funcs[])(BattleAI *ai, Actor *actor);
extern s32 (*g_ai_score_funcs[])(BattleAI *ai, Actor *actor, s32 rank, s32 value);
}

#ifdef NON_MATCHING
/* Scores criterion `criterion` for every selected actor: its value handler
 * (g_ai_value_funcs) fills ai->values, flags 1 sorts the list by value from the highest and 2 from
 * the lowest, then the score handler (g_ai_score_funcs) gets each actor's rank (1 first) and value
 * and its result goes to ai->scores[actor][criterion]. Flags 4 gives card 0x115 a value and score of 0. */
void ai_eval_criterion(BattleAI *ai, u16 criterion, u16 flags) {
    Actor *actor;
    s32 i;
    s32 j;
    s32 rank;
    u16 id;
    s16 value;

    for (i = 0; i < 32; i++) {
        if (ai->actorIds[i] == 0xFFFF) {
            continue;
        }
        actor = &g_board_actors[ai->actorIds[i]];
        if ((flags & 4) && actor->info->id == 0x115) {
            ai->values[i] = 0;
        } else {
            ai->values[i] = g_ai_value_funcs[criterion](g_battle_ai, actor);
        }
    }
    if (flags & 1) {
        for (i = 0; i < 31; i++) {
            if (ai->actorIds[i] == 0xFFFF) {
                break;
            }
            for (j = i + 1; j < 32; j++) {
                if (ai->actorIds[j] == 0xFFFF) {
                    break;
                }
                if (ai->values[i] < ai->values[j]) {
                    value = ai->values[i];
                    ai->values[i] = ai->values[j];
                    ai->values[j] = value;
                    id = ai->actorIds[i];
                    ai->actorIds[i] = ai->actorIds[j];
                    ai->actorIds[j] = id;
                }
            }
        }
    } else if (flags & 2) {
        for (i = 0; i < 31; i++) {
            if (ai->actorIds[i] == 0xFFFF) {
                break;
            }
            for (j = i + 1; j < 32; j++) {
                if (ai->actorIds[j] == 0xFFFF) {
                    break;
                }
                if (ai->values[j] < ai->values[i]) {
                    value = ai->values[i];
                    ai->values[i] = ai->values[j];
                    ai->values[j] = value;
                    id = ai->actorIds[i];
                    ai->actorIds[i] = ai->actorIds[j];
                    ai->actorIds[j] = id;
                }
            }
        }
    }
    for (rank = 0; rank < 32; rank++) {
        id = ai->actorIds[rank];
        if (id == 0xFFFF) {
            break;
        }
        actor = &g_board_actors[id];
        if ((flags & 4) && actor->info->id == 0x115) {
            ai->scores[id][criterion] = 0;
        } else {
            ai->scores[id][criterion] = g_ai_score_funcs[criterion](g_battle_ai, actor, rank + 1, ai->values[rank]);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_eval_criterion);
#endif

/* Criterion 0's value handler (g_ai_value_funcs[0]): the actor's halfword at 0x15A. */
extern "C" s32 ai_crit00_value(BattleAI *ai, Actor *actor) {
    return actor->gain;
}

/* Criterion 0's score handler (g_ai_score_funcs[0]): 2 * (11 - rank), with no AI level test. */
extern "C" s32 ai_crit00_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    return (11 - rank) * 2;
}

/* Criterion 1's value handler (g_ai_value_funcs[1]): D_00423AF0 at the actor's byte 0x153. */
extern "C" s32 ai_crit01_value(BattleAI *ai, Actor *actor) {
    return D_00423AF0[actor->attackPattern];
}

/* Criterion 1's score handler (g_ai_score_funcs[1]): 7 below AI level 2, otherwise 11 - rank
 * (the actor's rank 1-32 by value, from ai_eval_criterion). */
s32 ai_crit01_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

/* Criterion 2's value handler (g_ai_value_funcs[2]): D_00423AF0 at the actor's byte 0x152. */
s32 ai_crit02_value(BattleAI *ai, Actor *actor) {
    return D_00423AF0[actor->movePattern];
}

/* Criterion 2's score handler (g_ai_score_funcs[2]): 7 below AI level 2, otherwise 11 - rank
 * (the actor's rank 1-32 by value, from ai_eval_criterion). */
s32 ai_crit02_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

/* Criterion 3's value handler (g_ai_value_funcs[3]): the actor's halfword at 0x142, 0 for card
 * 0x115. */
s32 ai_crit03_value(BattleAI *ai, Actor *actor) {
    if (actor->info->id == 0x115) {
        return 0;
    }
    return actor->attack;
}

/* Criterion 3's score handler (g_ai_score_funcs[3]): 7 below AI level 2, otherwise 11 - rank
 * (the actor's rank 1-32 by value, from ai_eval_criterion). */
s32 ai_crit03_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

/* Criterion 4's value handler (g_ai_value_funcs[4]): the actor's halfword at 0x144. */
s32 ai_crit04_value(BattleAI *ai, Actor *actor) {
    return (s16)actor->defense;
}

/* Criterion 4's score handler (g_ai_score_funcs[4]): 7 below AI level 2, otherwise 11 - rank
 * (the actor's rank 1-32 by value, from ai_eval_criterion). */
s32 ai_crit04_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

/* Criterion 5's value handler (g_ai_value_funcs[5]): the actor's halfword at 0x13E. */
s32 ai_crit05_value(BattleAI *ai, Actor *actor) {
    return (s16)actor->cardMaxHp;
}

/* Criterion 5's score handler (g_ai_score_funcs[5]): 7 below AI level 2, otherwise 11 - rank
 * (the actor's rank 1-32 by value, from ai_eval_criterion). */
s32 ai_crit05_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

/* Criterion 6's value handler (g_ai_value_funcs[6]): the actor's halfword at 0x140 (its cost). */
s32 ai_crit06_value(BattleAI *ai, Actor *actor) {
    return actor->cost;
}

/* Criterion 6's score handler (g_ai_score_funcs[6]): 7 below AI level 2, otherwise 10 - rank
 * (the actor's rank 1-32 by value, from ai_eval_criterion). */
s32 ai_crit06_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(10 - rank);
}

/* Criterion 7's value handler (g_ai_value_funcs[7]): the actor's element (0x136). */
s32 ai_crit07_value(BattleAI *ai, Actor *actor) {
    return actor->element;
}

/* Criterion 7's score handler (g_ai_score_funcs[7]): 2 when the value equals masterElement
 * (the element of side 1's master). */
s32 ai_crit07_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    return ai->masterElement == (s16)value ? 2 : 0;
}

/* Criterion 8's value handler (g_ai_value_funcs[8]): the actor's element (0x136). */
s32 ai_crit08_value(BattleAI *ai, Actor *actor) {
    return actor->element;
}

/* Criterion 8's score handler (g_ai_score_funcs[8]): 2 when the value equals terrainElement
 * (the board's strongest terrain element). */
s32 ai_crit08_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    return ai->terrainElement == (s16)value ? 2 : 0;
}

/* Criterion 9's value handler (g_ai_value_funcs[9]): the actor's element (0x136). */
s32 ai_crit09_value(BattleAI *ai, Actor *actor) {
    return actor->element;
}

/* Criterion 9's score handler (g_ai_score_funcs[9]): 2 when the value equals fieldElement. */
s32 ai_crit09_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    return ai->fieldElement == (s16)value ? 2 : 0;
}

/* Criterion 10's value handler (g_ai_value_funcs[10]): returns 0; the score handler works from
 * the actor alone. */
s32 ai_crit10_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 10's score handler (g_ai_score_funcs[10]): 15 unless the actor's cell halfword 6
 * is below the card info's 0x0E plus the cell byte 4 times the actor's 0x144, then 0. */
#ifdef NON_MATCHING
s32 ai_crit10_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    Board *board = g_board;
    BoardCell *cell = &board->cells[(s32)(actor->cur.pos.x / 10.0f) +
                                  board->grids[board->gridIndex]->w * (s32)(actor->cur.pos.z / 10.0f)];
    if (cell->threatDamage >= actor->info->cardHp + cell->threatCount * actor->defense) {
        return 15;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_crit10_score);
#endif

/* Criterion 11's value handler (g_ai_value_funcs[11]): returns 0; the score handler works from
 * the actor alone. */
s32 ai_crit11_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 11's score handler (g_ai_score_funcs[11]): from AI level 5, 10 when the actor's
 * cell byte 4 is not 0. */
#ifdef NON_MATCHING
s32 ai_crit11_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    Board *board = g_board;
    BoardCell *cell = &board->cells[(s32)(actor->cur.pos.x / 10.0f) +
                                  board->grids[board->gridIndex]->w * (s32)(actor->cur.pos.z / 10.0f)];
    if (Actor_level(actor) < 5) {
        return 0;
    }
    return cell->threatCount ? 10 : 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_crit11_score);
#endif

/* Criterion 12's value handler (g_ai_value_funcs[12]): byte 0x14 of the actor's card info. */
s32 ai_crit12_value(BattleAI *ai, Actor *actor) {
    return actor->info->unk14;
}

/* Criterion 12's score handler (g_ai_score_funcs[12]): 5 times the value, at most 15. */
s32 ai_crit12_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    s32 v = (s16)value;
    if (v > 3) {
        return 15;
    }
    return (s16)(v * 5);
}

/* Criterion 13's value handler (g_ai_value_funcs[13]): returns 0; the score handler works from
 * the actor alone. */
s32 ai_crit13_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 13's score handler (g_ai_score_funcs[13]): always 5 (the game keeps a compare of
 * liveCount1 with liveCount0). */
s32 ai_crit13_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    /* Both paths return 5, but the game keeps the compare. */
    if (ai->liveCount1 > ai->liveCount0) {
        return 5;
    }
    return 5;
}

/* Criterion 14's value handler (g_ai_value_funcs[14]): bit 5 of the actor's card info flags at
 * 0x10. */
s32 ai_crit14_value(BattleAI *ai, Actor *actor) {
    return actor->info->bits10.bit5;
}

/* Criterion 14's score handler (g_ai_score_funcs[14]): 20 when the value is set. */
s32 ai_crit14_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    return value ? 20 : 0;
}

/* Criterion 15 (unused): both handlers return 0. */
s32 ai_crit15_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 15's score handler (g_ai_score_funcs[15]): returns 0. */
s32 ai_crit15_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 16's value handler (g_ai_value_funcs[16]): scores each of the actor's live attack
 * moves with battle_attack_calc_at (the damage, or for a kill a score set by the AI level)
 * into the move, and returns the best move score. */
#ifdef NON_MATCHING
s32 ai_crit16_value(BattleAI *ai, Actor *actor) {
    AttackSideState hit;
    s16 best = -1;
    u8 slot = ((u32)actor - (u32)g_board_actors) / sizeof(Actor);
    AIMove *move = ai->moves;
    s32 i;

    for (i = 0; i < ai->moveCount; i++, move++) {
        if (!(move->flags & 1)) {
            continue;
        }
        if ((move->flags & 4) && &g_board_actors[move->actor] == actor && !(move->flags & 0x10)) {
            Actor *target = &g_board_actors[move->target];
            s16 damage;
            s32 level;
            u16 score;

            battle_attack_calc_at(&hit, actor, target, 0, 0, move->x, move->z);
            damage = hit.damage;
            if (damage < 0) {
                damage = 0;
            }
            if (damage >= target->info->cardHp) {
                level = g_battle_state.ai.params[slot].level & 0xF;
                if (level < 3) {
                    move->score = target->info->cardHp;
                } else if (level < 6) {
                    move->score = damage;
                } else {
                    move->score = 10000 - damage + target->info->cardHp;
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
s32 ai_crit16_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    return (15 - rank) * 3;
}

/* Criterion 17 (unused): both handlers return 0. */
s32 ai_crit17_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 17's score handler (g_ai_score_funcs[17]): returns 0. */
s32 ai_crit17_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 18's value handler (g_ai_value_funcs[18]): the actor's halfword at 0x140 (its
 * cost). */
s32 ai_crit18_value(BattleAI *ai, Actor *actor) {
    return actor->cost;
}

/* Criterion 18's score handler (g_ai_score_funcs[18]): 7 below AI level 3, otherwise 11 - rank
 * (the actor's rank 1-32 by value, from ai_eval_criterion). */
s32 ai_crit18_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 3) {
        return 7;
    }
    return (s16)(11 - rank);
}

/* Criterion 19's value handler (g_ai_value_funcs[19]): the actor's element (0x136). */
s32 ai_crit19_value(BattleAI *ai, Actor *actor) {
    return actor->element;
}

/* Criterion 19's score handler (g_ai_score_funcs[19]): from AI level 2, 5 when the value
 * equals masterElement. */
s32 ai_crit19_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 0;
    }
    return ai->masterElement == (s16)value ? 5 : 0;
}

/* Criterion 20's value handler (g_ai_value_funcs[20]): returns 0; the score handler works from
 * the actor alone. */
s32 ai_crit20_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 20's score handler (g_ai_score_funcs[20]): from AI level 4, 5 when one of the
 * actor's attack moves targets an actor whose element it beats (Element_affinity). */
#ifdef NON_MATCHING
s32 ai_crit20_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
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
s32 ai_crit21_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 21's score handler (g_ai_score_funcs[21]): from AI level 4, 20 when an attack move
 * targets card 0x115 or the other side has exactly two live actors. */
#ifdef NON_MATCHING
s32 ai_crit21_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    s32 count;
    s32 i;
    s32 end;
    Actor *other;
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
s32 ai_crit22_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 22's score handler (g_ai_score_funcs[22]): from AI level 6, 10 when an attack
 * target stands between the actor and the opposing master (see the comment in the body on card
 * 0x115). */
#ifdef NON_MATCHING
s32 ai_crit22_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    Actor *master;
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
            Actor *target = &g_board_actors[move->target];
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
s32 ai_crit23_value(BattleAI *ai, Actor *actor) {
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
s32 ai_crit23_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 0;
    }
    return (s16)((s16)value * 2);
}

/* Criterion 24's value handler (g_ai_value_funcs[24]): returns 0; the score handler works from
 * the actor alone. */
s32 ai_crit24_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 24's score handler (g_ai_score_funcs[24]): from AI level 3, 10 when an attack
 * move's cell has the actor's element as its best terrain element. */
#ifdef NON_MATCHING
s32 ai_crit24_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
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
s32 ai_crit25_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 25's score handler (g_ai_score_funcs[25]): from AI level 3, -2 times the actor's
 * cell byte 4. */
#ifdef NON_MATCHING
s32 ai_crit25_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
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
s32 ai_crit26_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 26's score handler (g_ai_score_funcs[26]): from AI level 3, -10 under the cell
 * test of criterion 10, else 0. */
#ifdef NON_MATCHING
s32 ai_crit26_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    Board *board = g_board;
    BoardCell *cell = &board->cells[(s32)(actor->cur.pos.x / 10.0f) +
                                  board->grids[board->gridIndex]->w * (s32)(actor->cur.pos.z / 10.0f)];
    if (Actor_level(actor) < 3) {
        return 0;
    }
    if (cell->threatDamage >= actor->info->cardHp + cell->threatCount * actor->defense) {
        return -10;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_crit26_score);
#endif

/* Criterion 27's value handler (g_ai_value_funcs[27]): returns 0; the score handler works from
 * the actor alone. */
s32 ai_crit27_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 27's score handler (g_ai_score_funcs[27]): from AI level 3, 10 when the actor has
 * an attack move on an opposing actor that is no farther from it than that actor's distance to
 * its opposing master (ai_dist_enemy_master). */
#ifdef NON_MATCHING
s32 ai_crit27_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    Actor *other;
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
s32 ai_crit28_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 28's score handler (g_ai_score_funcs[28]): returns 0. */
s32 ai_crit28_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 29 (unused): both handlers return 0. */
s32 ai_crit29_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 29's score handler (g_ai_score_funcs[29]): returns 0. */
s32 ai_crit29_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 30 (unused): both handlers return 0. */
s32 ai_crit30_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 30's score handler (g_ai_score_funcs[30]): returns 0. */
s32 ai_crit30_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 31 (unused): both handlers return 0. */
s32 ai_crit31_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 31's score handler (g_ai_score_funcs[31]): returns 0. */
s32 ai_crit31_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 32's value handler (g_ai_value_funcs[32]): the card info's halfword at 0x0E as a
 * percentage of the actor's halfword at 0x13E. */
s32 ai_crit32_value(BattleAI *ai, Actor *actor) {
    return (s16)(actor->info->cardHp * 100 / actor->cardMaxHp);
}

/* Criterion 32's score handler (g_ai_score_funcs[32]): 7 below AI level 2, otherwise 11 - rank
 * (the actor's rank 1-32 by value, from ai_eval_criterion). */
s32 ai_crit32_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

/* Criterion 33's value handler (g_ai_value_funcs[33]): the actor's halfword at 0x140 (its
 * cost). */
s32 ai_crit33_value(BattleAI *ai, Actor *actor) {
    return actor->cost;
}

/* Criterion 33's score handler (g_ai_score_funcs[33]): 7 below AI level 2, otherwise 11 - rank
 * (the actor's rank 1-32 by value, from ai_eval_criterion). */
s32 ai_crit33_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

/* Criterion 34's value handler (g_ai_value_funcs[34]): D_00423AF0 at the actor's byte 0x153. */
s32 ai_crit34_value(BattleAI *ai, Actor *actor) {
    return D_00423AF0[actor->attackPattern];
}

/* Criterion 34's score handler (g_ai_score_funcs[34]): 7 below AI level 2, otherwise 11 - rank
 * (the actor's rank 1-32 by value, from ai_eval_criterion). */
s32 ai_crit34_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

/* Criterion 35's value handler (g_ai_value_funcs[35]): D_00423AF0 at the actor's byte 0x152. */
s32 ai_crit35_value(BattleAI *ai, Actor *actor) {
    return D_00423AF0[actor->movePattern];
}

/* Criterion 35's score handler (g_ai_score_funcs[35]): 7 below AI level 2, otherwise 11 - rank
 * (the actor's rank 1-32 by value, from ai_eval_criterion). */
s32 ai_crit35_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

/* Criterion 36's value handler (g_ai_value_funcs[36]): the actor's halfword at 0x142, 0 for
 * card 0x115. */
s32 ai_crit36_value(BattleAI *ai, Actor *actor) {
    if (actor->info->id == 0x115) {
        return 0;
    }
    return actor->attack;
}

/* Criterion 36's score handler (g_ai_score_funcs[36]): 7 below AI level 2, otherwise 11 - rank
 * (the actor's rank 1-32 by value, from ai_eval_criterion). */
s32 ai_crit36_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

/* Criterion 37's value handler (g_ai_value_funcs[37]): the actor's halfword at 0x144. */
s32 ai_crit37_value(BattleAI *ai, Actor *actor) {
    return (s16)actor->defense;
}

/* Criterion 37's score handler (g_ai_score_funcs[37]): 7 below AI level 2, otherwise 11 - rank
 * (the actor's rank 1-32 by value, from ai_eval_criterion). */
s32 ai_crit37_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

/* Criterion 38's value handler (g_ai_value_funcs[38]): returns 0; the score handler works from
 * the actor alone. */
s32 ai_crit38_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 38's score handler (g_ai_score_funcs[38]): from AI level 4, 5 under the cell test
 * of criterion 10, else 0. */
#ifdef NON_MATCHING
s32 ai_crit38_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    Board *board = g_board;
    BoardCell *cell = &board->cells[(s32)(actor->cur.pos.x / 10.0f) +
                                  board->grids[board->gridIndex]->w * (s32)(actor->cur.pos.z / 10.0f)];
    if (Actor_level(actor) < 4) {
        return 0;
    }
    if (cell->threatDamage >= actor->info->cardHp + cell->threatCount * actor->defense) {
        return 5;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_crit38_score);
#endif

/* Criterion 39's value handler (g_ai_value_funcs[39]): returns 0; the score handler works from
 * the actor alone. */
s32 ai_crit39_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 39's score handler (g_ai_score_funcs[39]): from AI level 4, twice the actor's cell
 * byte 4 for any card but 0x115. */
#ifdef NON_MATCHING
s32 ai_crit39_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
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
s32 ai_crit40_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 40's score handler (g_ai_score_funcs[40]): 5 times the actor's cell byte 4 for
 * card 0x115 only. */
#ifdef NON_MATCHING
s32 ai_crit40_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    Board *board = g_board;
    BoardCell *cell = &board->cells[(s32)(actor->cur.pos.x / 10.0f) +
                                  board->grids[board->gridIndex]->w * (s32)(actor->cur.pos.z / 10.0f)];
    u8 danger = cell->threatCount;

    if (danger != 0 && actor->info->id == 0x115) {
        return danger * 5;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_crit40_score);
#endif

/* Criterion 41's value handler (g_ai_value_funcs[41]): returns 0; the score handler works from
 * the actor alone. */
s32 ai_crit41_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 41's score handler (g_ai_score_funcs[41]): from AI level 4, 4 when the actor's
 * element loses to its cell's best terrain element (Element_affinity -1). */
#ifdef NON_MATCHING
s32 ai_crit41_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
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
s32 ai_crit42_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 42's score handler (g_ai_score_funcs[42]): returns 0. */
s32 ai_crit42_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 43 (unused): both handlers return 0. */
s32 ai_crit43_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 43's score handler (g_ai_score_funcs[43]): returns 0. */
s32 ai_crit43_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 44's value handler (g_ai_value_funcs[44]): the actor's distance to its own master
 * (ai_dist_own_master); it also calls ai_dist_enemy_master for every opposing actor and drops the results. */
s32 ai_crit44_value(BattleAI *ai, Actor *actor) {
    Actor *other;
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
s32 ai_crit44_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    if (Actor_level(actor) < 2) {
        return 7;
    }
    return (s16)(11 - rank);
}

/* Criterion 45 (unused): both handlers return 0. */
s32 ai_crit45_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 45's score handler (g_ai_score_funcs[45]): returns 0. */
s32 ai_crit45_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 46 (unused): both handlers return 0. */
s32 ai_crit46_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 46's score handler (g_ai_score_funcs[46]): returns 0. */
s32 ai_crit46_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 47 (unused): both handlers return 0. */
s32 ai_crit47_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 47's score handler (g_ai_score_funcs[47]): returns 0. */
s32 ai_crit47_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 48's value handler (g_ai_value_funcs[48]): returns 0; the score handler works from
 * the actor alone. */
s32 ai_crit48_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 48's score handler (g_ai_score_funcs[48]): 30 when an attack move targets card
 * 0x115 or the other side has exactly two live actors (criterion 21 without the level test). */
#ifdef NON_MATCHING
s32 ai_crit48_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    s32 count;
    s32 i;
    s32 end;
    Actor *other;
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
s32 ai_crit49_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 49's score handler (g_ai_score_funcs[49]): 30 unless the actor's cell halfword 6
 * is below the card info's 0x0E plus the actor's 0x144, then 0. */
#ifdef NON_MATCHING
s32 ai_crit49_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    Board *board = g_board;
    BoardCell *cell = &board->cells[(s32)(actor->cur.pos.x / 10.0f) +
                                  board->grids[board->gridIndex]->w * (s32)(actor->cur.pos.z / 10.0f)];
    if (cell->threatDamage >= actor->info->cardHp + actor->defense) {
        return 30;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_crit49_score);
#endif

/* Criterion 50's value handler (g_ai_value_funcs[50]): returns 0; the score handler works from
 * the actor alone. */
s32 ai_crit50_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 50's score handler (g_ai_score_funcs[50]): 10 when the card info's halfword 0x0E
 * equals the actor's 0x13E. */
s32 ai_crit50_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    return actor->info->cardHp == actor->cardMaxHp ? 10 : 0;
}

/* Criterion 51's value handler (g_ai_value_funcs[51]): returns 0; the score handler works from
 * the actor alone. */
s32 ai_crit51_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 51's score handler (g_ai_score_funcs[51]): 10 when the same holds for the actor's
 * own master (actor 0 or 16). */
s32 ai_crit51_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    Actor *master = &g_board_actors[actor->info->owner == 0 ? 0 : 16];
    return master->info->cardHp == master->cardMaxHp ? 10 : 0;
}

/* Criterion 52 (unused): both handlers return 0. */
s32 ai_crit52_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 52's score handler (g_ai_score_funcs[52]): returns 0. */
s32 ai_crit52_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 53 (unused): both handlers return 0. */
s32 ai_crit53_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 53's score handler (g_ai_score_funcs[53]): returns 0. */
s32 ai_crit53_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 54 (unused): both handlers return 0. */
s32 ai_crit54_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 54's score handler (g_ai_score_funcs[54]): returns 0. */
s32 ai_crit54_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 55 (unused): both handlers return 0. */
s32 ai_crit55_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 55's score handler (g_ai_score_funcs[55]): returns 0. */
s32 ai_crit55_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 56 (unused): both handlers return 0. */
s32 ai_crit56_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 56's score handler (g_ai_score_funcs[56]): returns 0. */
s32 ai_crit56_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 57 (unused): both handlers return 0. */
s32 ai_crit57_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 57's score handler (g_ai_score_funcs[57]): returns 0. */
s32 ai_crit57_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 58 (unused): both handlers return 0. */
s32 ai_crit58_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 58's score handler (g_ai_score_funcs[58]): returns 0. */
s32 ai_crit58_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 59 (unused): both handlers return 0. */
s32 ai_crit59_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 59's score handler (g_ai_score_funcs[59]): returns 0. */
s32 ai_crit59_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 60 (unused): both handlers return 0. */
s32 ai_crit60_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 60's score handler (g_ai_score_funcs[60]): returns 0. */
s32 ai_crit60_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 61 (unused): both handlers return 0. */
s32 ai_crit61_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 61's score handler (g_ai_score_funcs[61]): returns 0. */
s32 ai_crit61_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 62 (unused): both handlers return 0. */
s32 ai_crit62_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 62's score handler (g_ai_score_funcs[62]): returns 0. */
s32 ai_crit62_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
    return 0;
}

/* Criterion 63 (unused): both handlers return 0. */
s32 ai_crit63_value(BattleAI *ai, Actor *actor) {
    return 0;
}

/* Criterion 63's score handler (g_ai_score_funcs[63]): returns 0. */
s32 ai_crit63_score(BattleAI *ai, Actor *actor, s32 rank, s32 value) {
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
    ai->fieldElement = Bonus_best(g_tile_side_bonus[g_battle_state.vars.bonusTile]);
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
        Actor *actor = &g_board_actors[i];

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
            u16 hp = actor->info->cardHp;
            s16 spare = cell->threatDamage - hp - cell->threatCount * actor->defense;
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

/* Stage 5 of script_op_ai_turn: scores criteria 48-51 (ai_eval_criterion), then for each actor
 * in ai->actorIds counts the conditions of its two AISettings condition lists that hold
 * (ai_count_conds_met) against needA and needB. A met list 0 returns 0x4000 + actor (the caller then
 * sets up its card effect with ai_choose_effect_targets); a met list 1 is cleared and returns 0x8000 or
 * 0xC000 + actor as modeB's bits 6-7 say (0x80, 0xC0; script_op_ai_turn records action 5 or 6 for them). Otherwise it
 * rates each actor's card effect into its criterion 52 (scores[actor][52], the effect pair of the
 * 0xDC0 record) and returns 0: an actor that can use it (actor_can_use_card_effect) with bit 7 of its
 * AISettings level gets its range shown (board_effect_range_show), its targets listed into
 * g_menu_list (actor_card_effect_list_targets; a card that reads game flag 0x456 is tried with the
 * flag set and clear when battle_strength_share gives 70 or more) and the rating of ai_rate_damage_effect
 * (record type 1) or ai_rate_heal_effect (type 2); other types score 0, and an actor that cannot
 * use its effect has criteria 48-52 cleared. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C45C0);

/* Rates the damage effect of actor `actor`'s card on the targets in g_menu_list (D_004934D6 of
 * them; battle_effect_damage_list gives the damage): each target's damage in percent of its info
 * 0x0E counts for the other side and two thirds of it against for its own, and the targets'
 * halfwords 0x158 add up the same way. `mode` 0 returns the best percentage plus the mean,
 * clamped to 0-100; 1 the best percentage (at most 100); 2 the best target's slot (or -1); 3 and
 * above a share of the 0x158 sum against twice the actor's own, which mode 3 drops to 0 when
 * battle_strength_share's side balance, taken again with the targets that would fall removed (bit 0 of
 * 0x78 cleared for the count), does not move in the actor's favour. */
#ifdef NON_MATCHING
extern "C" {
extern u16 D_004934D6;
void battle_effect_damage_list(Actor *actor, u8 *targets, s32 count, s16 *damage);
s32 battle_strength_share(void);
}
extern "C" s16 ai_rate_damage_effect(Actor *actor, s32 mode) {
    u16 savedFlags[32];
    s16 damage[32];
    s16 result;
    s16 best;
    s16 value;
    s32 bestSlot;
    s32 i;
    s16 sum;

    battle_effect_damage_list(actor, g_menu_list.entries, D_004934D6, damage);
    best = 0;
    value = 0;
    bestSlot = -1;
    /* The game never zeroes the percentage sum (`sum`) before this loop. */
    for (i = 0; i < D_004934D6; i++) {
        Actor *target = &g_board_actors[g_menu_list.entries[i]];
        s16 percent = damage[i] * 100 / target->info->cardHp;

        if (actor->info->owner == target->info->owner) {
            value -= target->value;
            sum -= percent * 2 / 3;
        } else {
            sum += percent;
            value += target->value;
            if (best < percent) {
                best = percent;
                bestSlot = g_menu_list.entries[i];
            }
        }
    }
    if (mode == 0) {
        result = best + sum / D_004934D6;
        if (result < 0) {
            result = 0;
        }
        if (result > 100) {
            result = 100;
        }
    } else if (mode == 1) {
        result = best;
    } else if (mode == 2) {
        if (bestSlot < 0) {
            return -1;
        }
        result = g_menu_list.entries[bestSlot];
    } else if (value < 0) {
        result = 0;
    } else {
        result = value * 100 / (actor->value * 2);
        if (result >= 100) {
            result = 100;
        }
        if (mode == 3) {
            s32 before = battle_strength_share();
            s32 after;

            for (i = 0; i < 32; i++) {
                savedFlags[i] = g_board_actors[i].flags;
            }
            for (i = 0; i < D_004934D6; i++) {
                Actor *target = &g_board_actors[g_menu_list.entries[i]];

                if (target->info->cardHp < damage[i]) {
                    target->flags &= ~1;
                }
            }
            actor->flags &= ~1;
            after = battle_strength_share();
            if (actor->info->owner != 0) {
                if (after >= before) {
                    result = 0;
                }
            } else if (before >= after) {
                result = 0;
            }
            for (i = 0; i < 32; i++) {
                g_board_actors[i].flags = savedFlags[i];
            }
        }
    }
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_rate_damage_effect);
#endif

/* Rates the healing effect of actor `actor`'s card on the targets in g_menu_list (D_004934D6 of
 * them; battle_effect_heal_list gives the healing): each target's healing in percent of its
 * halfword 0x13E counts for its own side and two thirds of it against for the other. `mode` 0
 * returns the best percentage plus twice the mean, 1 twice the best (both at most 100), anything
 * else the best target's slot or -1. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_rate_heal_effect);

/* The board distance in tiles (|dx| + |dz| of the positions over 10) from an actor to its own
 * side's master, or 999 when either is not live or is card info bit 4. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_dist_own_master);

/* The same distance from an actor to the other side's master. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_dist_enemy_master);

/* Updates the AI setting kinds of actor `index`'s side for this turn (after the threat map of
 * ai_build_threat_map): for each of its live actors (not card info bit 4) a kind becomes 1 when byte 2 of
 * the setting is 1 and there is threat on the cell read, 3 becomes 0xB, and kinds 2 and 4-7 fall
 * back to 0 when their condition ends (2: no own actor with info bit 3 and battle_strength_share's share
 * below 30; 4: info 0x08 below the cell's threat less threatCount times 0x144; 5: the other
 * side's live non-master actors under 34 percent of those plus its info-bit-4 ones; 6: at least
 * `arg` own non-master actors with info bit 4; 7: that threat margin at least `arg` percent of
 * info 0x08); kind 9 falls back to 0 when no own actor has kind 8. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_update_setting_kinds);

/* The second decision stage of script_op_ai_turn (it runs while `prev` is 0xFFFF or below
 * 0x8000): rates how badly each actor of side `side` with AI level 3 or more and HP under 71
 * percent of its 0x138 needs healing (the threat on its cell, plus 1000 when that threat would
 * defeat it). Then, for each healer of the side (card effect type 2, AISettings level bit 7,
 * actor_can_use_card_effect) and each such actor its effect can take (board_effect_range_show, actor_card_effect_can_target), it
 * collects that actor's walk moves without an attack onto cells the effect reaches, and picks
 * the move whose cell threat is lowest against that need. Returns 0x8000 + its move index, or
 * `prev`. The cell test is not read from the asm yet; it is taken here as "in reach". */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_decide_retreat_move);

/* ai_decide_queued_order's planner for battle vars.unk149 == 0, run when the order queue is empty: for
 * each target of the other side it tries every attack move on it (up to 64) in the scratch actor
 * D_00502FF0 (a copy of the attacker: actor_set_card, actor_recalc_stats_mode, actor_add_tile_bonus_mode
 * for D_0048FF2E and actor_add_cell_bonus_at at the move's cell); the value is 400 times its halfword
 * 0x142 there over its 0x142 before the two bonuses. It then queues the two attacks by two actors
 * of the same card on that target from different cells whose values differ most (two orders at
 * g_ai_orders, D_00509840 reset). Returns g_ai_order_count. Which battle this is has not been
 * checked in game. */
extern "C" {
extern Actor D_00502FF0;
extern u16 g_ai_order_count;
extern u16 D_00509840;
void actor_set_card(Actor *actor, u16 id, s32 mode);
void actor_add_cell_bonus_at(Actor *actor, s32 mode, u8 x, u8 z, s32);
u16 ai_plan_same_card_attacks(BattleAI *ai, u8 index);
}

#ifdef NON_MATCHING
u16 ai_plan_same_card_attacks(BattleAI *ai, u8 index) {
    u16 moveIndex[64];
    u16 values[64];
    Actor *self = &g_board_actors[index];
    s32 target;
    s32 end;
    Actor *victim;
    AIMove *move;
    AIMove *other;
    Actor *attacker;
    Actor *copy;
    s32 i;
    s32 j;
    s32 count;
    u16 before;
    s32 diff;
    u16 best;
    u8 first;
    u8 second;

    if (g_ai_order_count == 0) {
        if (self->info->owner == 0) {
            end = 32;
            target = 16;
        } else {
            end = 16;
            target = 0;
        }
        victim = &g_board_actors[target];
        for (; target < end; target++, victim++) {
            if (!(victim->flags & 1) || victim->info->bits10.bit4) {
                continue;
            }
            move = ai->moves;
            count = 0;
            for (i = 0; i < ai->moveCount; i++, move++) {
                if ((move->flags & 1) && (move->flags & 4) && move->target == target) {
                    attacker = &g_board_actors[move->actor];
                    copy = &D_00502FF0;
                    memcpy(&copy->pad134, &attacker->pad134, 0x3C);
                    memcpy(copy->info, attacker->info, 0x24);
                    actor_set_card(copy, attacker->info->id, 0);
                    actor_recalc_stats_mode(copy, 0);
                    before = copy->attack;
                    actor_add_tile_bonus_mode(copy, g_battle_state.vars.bonusTile, 0, 0);
                    actor_add_cell_bonus_at(copy, 1, move->x, move->z, 0);
                    copy->flags = 0;
                    moveIndex[count] = i;
                    values[count] = (u16)copy->attack * 400 / before;
                    count++;
                    if (count >= 64) {
                        break;
                    }
                }
            }
            if (count < 2) {
                continue;
            }
            best = 0;
            for (i = 0; i < count - 1; i++) {
                for (j = i + 1; j < count; j++) {
                    move = &ai->moves[moveIndex[i]];
                    other = &ai->moves[moveIndex[j]];
                    first = move->actor;
                    second = other->actor;
                    if (g_board_actors[first].info->id == g_board_actors[second].info->id &&
                        first != second && move->target == other->target &&
                        values[i] != values[j]) {
                        diff = values[i] - values[j];
                        if ((move->x != other->x || move->z != other->z) && best < abs(diff)) {
                            memcpy(&g_ai_orders.orders[0], move, 8);
                            memcpy(&g_ai_orders.orders[1], other, 8);
                            D_00509840 = 0;
                            g_ai_order_count = 2;
                            best = abs(diff);
                        }
                    }
                }
            }
        }
    }
    return g_ai_order_count;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_plan_same_card_attacks);
#endif

extern "C" {
s16 ai_hit_area_cell_score(BattleAI *ai, u8 index, u8 x, u8 z);
}

/* Scores the cell (x, z) for ai_plan_hit_area_walk from the walk moves (flags 1 and 2) of the
 * actors other than `index` onto it. A cell of the 6 x 6 area x 2-7, z 3-8 gets a side from its
 * flag in g_hit_grid (the hit area of script_op_hit_area_set) and its row: rows z 3-5 are side 1
 * when flagged and side 0 when not, rows z 6-8 the other way round. Each such move adds 1 for a
 * mover of element 3 on side 0 or element 7 on side 1 and takes 1 for element 7 on side 0 or
 * element 6 on side 1. A cell outside the area scores 0. */
#ifdef NON_MATCHING
s16 ai_hit_area_cell_score(BattleAI *ai, u8 index, u8 x, u8 z) {
    HitGrid *grid = g_hit_grid;
    s32 row = z - 3;
    s8 side;
    s16 score;
    AIMove *move;
    s32 i;
    s32 element;

    if (row < 0 || row >= 6 || x - 2 < 0 || x - 2 >= 6) {
        side = -1;
    } else {
        side = grid->cells[(z - 3) * 6 + x - 2] == 0 ? (row < 3 ? 0 : 1) : (row < 3 ? 1 : 0);
    }
    score = 0;
    if (side >= 0) {
        move = ai->moves;
        for (i = 0; i < ai->moveCount; i++, move++) {
            if ((move->flags & 1) && (move->flags & 2) && move->actor != index && move->x == x &&
                move->z == z) {
                element = g_board_actors[move->actor].element;
                if (element == 3 && side == 0) {
                    score++;
                }
                if (element == 7 && side == 1) {
                    score++;
                }
                if (element == 7 && side == 0) {
                    score--;
                }
                if (element == 6 && side == 1) {
                    score--;
                }
            }
        }
    }
    return score;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_hit_area_cell_score);
#endif

/* ai_decide_queued_order's planner for battle vars.unk149 == 4: when the order queue is empty, picks the
 * walk move (flags 1 and 2) whose four neighbouring cells score highest by ai_hit_area_cell_score (plus 2
 * for an attack), skipping cells where the threat map says the actor would not survive, and
 * queues it as the one order. Returns g_ai_order_count. */
extern "C" {
extern u16 g_ai_order_count;
extern u16 D_00509840;
s16 ai_hit_area_cell_score(BattleAI *ai, u8 index, u8 x, u8 z);
u16 ai_plan_hit_area_walk(BattleAI *ai, u8 index);
}

/* ai_decide_queued_order's planner for battle vars.unk149 == 4: when the order queue is empty, picks the
 * walk move (flags 1 and 2) whose four neighbouring cells score highest by ai_hit_area_cell_score (plus 2
 * for an attack), skipping cells where the threat map says the actor would not survive, and
 * queues it as the one order. Returns g_ai_order_count. */
u16 ai_plan_hit_area_walk(BattleAI *ai, u8 index) {
    s32 i;
    AIMove *move;
    Actor *actor;
    s16 best;
    s16 score;
    u16 bestMove;

    if (g_ai_order_count == 0) {
        best = 0;
        bestMove = 0xFFFF;
        move = ai->moves;
        for (i = 0; i < ai->moveCount; i++, move++) {
            if ((move->flags & 1) && (move->flags & 2)) {
                Board *board;
                BoardCell *cell;

                actor = &g_board_actors[move->actor];
                score = ai_hit_area_cell_score(ai, index, move->x + 1, move->z);
                score += ai_hit_area_cell_score(ai, index, move->x - 1, move->z);
                score += ai_hit_area_cell_score(ai, index, move->x, move->z + 1);
                score += ai_hit_area_cell_score(ai, index, move->x, move->z - 1);
                if ((move->flags & 4) && score > 0) {
                    score += 2;
                }
                board = g_board;
                cell = &board->cells[move->x + move->z * board->grids[board->gridIndex]->w];
                if (actor->info->hp <= (s16)(cell->threatDamage - cell->threatCount * actor->defense)) {
                    score = 0;
                }
                if (best < score) {
                    best = score;
                    bestMove = i;
                }
            }
        }
        if (bestMove != 0xFFFF) {
            memcpy(&g_ai_orders, &ai->moves[bestMove], 8);
            D_00509840 = 0;
            g_ai_order_count = 1;
        }
    }
    return g_ai_order_count;
}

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

/* ai_decide_queued_order's planner for battle vars.unk149 == 20: scores moves with board_square_colour's
 * checkerboard and the element tables D_00424DD0-D_00424DF0, D_00424BB8 and D_00424BC0, and
 * queues orders at g_ai_orders. Returns g_ai_order_count.
 * It acts only while the queue is empty and the actor is card 0x115 without bit 0 of its info byte
 * 0x11. It keeps one counter per element (actor 0x136), raised and lowered over the attack moves
 * (flags 1 and 4) at the move's cell (the other actors' moves) and at its target's cell, by the
 * square's colour (board_square_colour), whether the cell's first byte equals the element's entry
 * of D_00424DD0, and the element pairs D_00424BB8/D_00424BC0. It then queues one of the actor's
 * walk moves (flags 1 and 2): the one onto the cell of D_00424DE0 (one cell per element) whose
 * counter is highest and above 0, else one onto either of two fixed cells. How the counters read
 * as a plan is not worked out. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", func_003C6F30);

/* The decision stage for the orders a battle script queued (8 bytes each at g_ai_orders, the next
 * at D_00509840, g_ai_order_count left; script_op_ai_add_order): first a battle-specific planner
 * may queue one (vars.unk149 0: ai_plan_same_card_attacks, 4: ai_plan_hit_area_walk, 20: func_003C6F30), then the
 * next order of a live actor that may act becomes a decision: 0x8000 + the index of the move
 * that equals it for an order without flag 0x20, else by its kind (byte 6) 0x9000 + actor
 * (kind 1, card info bit 3), 0xA000 + the actor's attack move from the order's cell, 0xB000 +
 * its walk move to that cell, 0xC000 + actor when its card effect can be used there
 * (ai_add_effect_moves, ai_pick_effect_move), 0xD000 + actor (kinds 0 and 5, which also make it the current
 * actor) or 0xE000 + actor (kind 6). Returns `prev` when no order applies; empties the queue
 * when it has run out. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_decide_queued_order);

/* The decision stage for actors with a target mode (AISettings targetMode 21 and up, set by
 * script_op_ai_set_kind): each live actor of side `side` that may act first picks its target
 * into AISettings target when it has none or targetMode bit 7 is set (jtbl_00459C90: 21 the
 * other side's actor ai_rank_attackers numbers first, 22 the one with the most HP (info 0x08),
 * 27 actor 0, 28 the one the side's attacks would damage most in sum; 23-26 not read), then the
 * best of all their attack moves on their targets wins: the damage in percent of the target's
 * HP (150 for a kill; battle_attack_calc_at) less the threat on the move's cell (up to 75), at
 * least 1. Returns 0x8000 + that move's index, or `prev` when there is none. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_decide_target_attack);

/* The last decision stage of script_op_ai_turn, for the actors of `side` whose AISettings tie
 * them to other actors: kind 20 (with a partner actor in `arg`), kind 8 (a group leader, its
 * target in `arg`) and kind 9 (group members). Returns `prev` when the side has none of them.
 * The record at 0xDC0 + 16 * actor is filled by ai_decide_actor_action: four pairs of halfwords
 *   (weighted score, raw sum) for no kind, attack, walk and card effect (criteria 32-45 feed the
 *   walk pair, 48-52 the effect pair), the weights g_ai_weight_none-g_ai_weight_effect.
 * Lists the side's live actors (info bit 4 clear) by kind: kind 20 with its live partner, kind
 *   9, the kind-8 leader. While a listed actor has info bit 3 set and bit 0 of byte 0x11 clear,
 *   returns the actor of that list with the highest weighted score of the first pair.
 * A partner whose cost (0x140) the side's points (g_battle_state 0x8C8 + side * 0x54) cover
 *   gets the kind of its best weighted score: actor, actor + 0x1000, 0x2000 or 0x3000.
 * Else rebuilds the moves (ai_select_actors with mask 0xD, ai_build_moves) and rates each attack
 *   of a kind-20 actor: damage in percent of the target's HP (150 for a kill,
 *   battle_attack_calc_at) taken with the target's own attacks from the second list (+200 on the
 *   partner, +100 on the actor, +50 on others; the list at 0x1FC0 is saved and restored), the
 *   distance to the nearest foe and the threat on the cell (how these combine is not read);
 *   returns 0x8000 + the best move.
 * For the group, the target is the leader's `arg`, else the foe most members can attack; reach
 *   maps (ai_path_map mode 0xC, 4 bytes per cell) from the leader and each member give how
 *   far each is from it. A member near the front attacks the target (its best damage less a
 *   quarter of the cell's threat margin) when it has an attack score, else walks to the
 *   reachable cell with the least threat or stays; one further back walks to the reachable cell
 *   nearest the target. Returns 0x8000 + the move, or `prev`. The exact band test (0x2000 steps
 *   of the reach values) is not read. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_decide_tied_actors);

/* Plans the attacks of actor `index`'s whole side and returns the target (AIMove.target) of the
 * move it plans for `index`, 0xFF when none (for ai_choose_attack_move).
 * - For each of the side's 16 actors and each of the other side's 16, keeps the highest damage
 *   (battle_attack_calc_at, AttackSideState 0x06) of the live attack moves (flags 1 and 4) in
 *   ai->moves and that move's index, then lists per attacker the targets it can damage.
 * - Tries every combination of one listed target per attacker (an odometer over the lists),
 *   taking the damage from the live targets' info hp: a target at 0 counts as a kill.
 * - Keeps the combination with fewer kills than the best so far, or as many and less total hp
 *   left. The best starts at 0 kills, so as the code reads only combinations without a kill are
 *   ever kept (the one leaving the least hp); a game bug or a misreading, to check in game. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_plan_attack_target);

/* Picks which of the `count` effect moves at `moves` (ai_add_effect_moves) actor `index` uses, by
 * `mode` (the order's byte 2): each move's targets go into g_menu_list (count D_004934D6,
 * battle_effect_damage_list), and the move holding the best target wins, 1 and 2 the highest
 * halfword 0x15A (1 only once some total reaches 100), 3 the lowest HP (info 0x0E), 4 the one
 * ai_rank_attackers numbers first. Stores that move's cell in D_004934EF/D_004934F0 and
 * returns its index, or -1 when none fits. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_pick_effect_move);

/* Rates every live actor that can attack (not card info bit 4, not card 0x115): the damage it would
 * deal from its cell to each live actor of the other side (battle_attack_calc_at), each capped at
 * that target's halfword 0x138, as a percentage of the targets' summed 0x138, stored at
 * g_ai_orders + 0xEE + index; then numbers the actors 1, 2, ... by that percentage, highest first,
 * at g_ai_orders + 0x10E + index (ai_pick_enemy mode 2 picks the lowest number). */
#ifdef NON_MATCHING
/* Rates every live actor that can attack (not card info bit 4, not card 0x115): the damage it would
 * deal from its cell to each live actor of the other side (battle_attack_calc_at), each capped at
 * that target's halfword 0x138, as a percentage of the targets' summed 0x138, stored at
 * g_ai_orders + 0xEE + index; then numbers the actors 1, 2, ... by that percentage, highest first,
 * at g_ai_orders + 0x10E + index (ai_pick_enemy mode 2 picks the lowest number). */
extern "C" void ai_rank_attackers(void) {
    AttackSideState hit;
    Actor *actor;
    Actor *target;
    ActorInfo *info;
    s32 i;
    s32 j;
    s32 end;
    u16 dealt;
    u16 total;
    u16 best;
    s32 bestIndex;

    for (i = 0; i < 32; i++) {
        g_ai_orders.attackShare[i] = 0;
        g_ai_orders.ranks[i] = 0;
    }
    actor = g_board_actors;
    for (i = 0; i < 32; i++, actor++) {
        if (!(actor->flags & 1)) {
            continue;
        }
        info = actor->info;
        if (info->bits10.bit4 || info->id == 0x115) {
            continue;
        }
        dealt = 0;
        total = 0;
        if (info->owner == 0) {
            j = 16;
            end = 32;
        } else {
            j = 0;
            end = 16;
        }
        for (target = &g_board_actors[j]; j < end; j++, target++) {
            if ((target->flags & 1) && !target->info->bits10.bit4) {
                u16 damage;

                battle_attack_calc_at(&hit, actor, target, 0, 0, (s8)(actor->cur.pos.x / 10.0f),
                                      (s8)(actor->cur.pos.z / 10.0f));
                damage = hit.damage;
                if (damage >= target->maxHp) {
                    damage = target->maxHp;
                }
                dealt += damage;
                total += target->maxHp;
            }
        }
        g_ai_orders.attackShare[i] = dealt * 100 / total;
    }
    for (i = 0; i < 32; i++) {
        best = 0;
        for (j = 0; j < 32; j++) {
            if (g_ai_orders.ranks[j] == 0 && best < g_ai_orders.attackShare[j]) {
                best = g_ai_orders.attackShare[j];
                bestIndex = j;
            }
        }
        g_ai_orders.ranks[bestIndex] = i + 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_rank_attackers);
#endif

/* The third decision stage of script_op_ai_turn, only for an actor `index` of AI level 7 or more
 * (the level nibble at ai.params[].level): keeps an actor of its side in g_ai_exchange_actor (0xFF none) across
 * calls while it is live and may act within the player's cost limit (players[].points), else picks
 * the side's actor with the highest ai_rank_attackers number (not card 0x115, up to three
 * tries), and lets ai_choose_exchange_move choose its move. Returns 0x8000 + that move, or `prev`.
 * - The kept actor is passed over (returns `prev`) once it has acted (info + 0x11 bit 0) or while
 *   its cost (0x140) is not below players[].points; it is dropped when it dies or its chooser finds nothing.
 * - The first pick takes, among live actors without info bits 3 and 4, those with no live move in
 *   ai->moves (flag bit 2 clear) to a cell whose threat is below their hp, so only actors
 *   with no safe cell left; the highest rank number is the lowest attackShare.
 * - Then up to three picks over all such actors by rank number alone, each through the chooser. */
#ifdef NON_MATCHING
extern "C" u8 g_ai_exchange_actor;

extern "C" s32 ai_decide_exchange_move(BattleAI *ai, u8 index, s32 prev) {
    Actor *actor;
    ActorInfo *info;
    AIMove *move;
    BoardCell *cell;
    s32 i;
    s32 j;
    s32 end;
    s32 tries;
    u16 best;
    u16 choice;
    Actor *self;

    if ((g_battle_state.ai.params[index].level & 0xF) < 7) {
        g_ai_exchange_actor = 0xFF;
        return prev;
    }
    {
        if (g_ai_exchange_actor != 0xFF) {
            actor = &g_board_actors[g_ai_exchange_actor];
            if (actor->flags & 1) {
                info = actor->info;
                if (!info->bits10.bit4 && !info->bits10.bit3) {
                    if (info->bits11.bit0 == 1 || (u16)actor->cost >= g_battle_state.players[g_battle_player].points) {
                        return prev;
                    }
                }
            }
        }
        if (g_ai_exchange_actor != 0xFF) {
            actor = &g_board_actors[g_ai_exchange_actor];
            if ((actor->flags & 1) && !actor->info->bits10.bit4) {
                choice = ai_choose_exchange_move(ai, g_ai_exchange_actor);
                if (choice != 0xFFFF) {
                    return (u16)(choice + 0x8000);
                }
            }
            g_ai_exchange_actor = 0xFF;
        }
        self = &g_board_actors[index];
        i = 0;
        if (self->info->owner != 0) {
            i = 16;
            end = 32;
        } else {
            end = 16;
        }
        actor = &g_board_actors[i];
        best = 0;
        for (; i < end; i++, actor++) {
            if (!(actor->flags & 1)) {
                continue;
            }
            info = actor->info;
            if (info->bits10.bit4 || info->bits10.bit3 || info->id == 0x115) {
                continue;
            }
            move = ai->moves;
            for (j = 0; j < ai->moveCount; j++, move++) {
                if ((move->flags & 1) && !(move->flags & 4) && move->actor == i) {
                    cell = &g_board->cells[move->x + move->z * g_board->grids[g_board->gridIndex]->w];
                    if ((u16)(cell->threatDamage - cell->threatCount * actor->defense) < info->hp) {
                        break;
                    }
                }
            }
            if (j == ai->moveCount && best < g_ai_orders.ranks[i]) {
                g_ai_exchange_actor = i;
                best = g_ai_orders.ranks[i];
            }
        }
        if (g_ai_exchange_actor != 0xFF) {
            choice = ai_choose_exchange_move(ai, g_ai_exchange_actor);
            if (choice != 0xFFFF) {
                return (u16)(choice + 0x8000);
            }
            g_ai_exchange_actor = 0xFF;
        }
        tries = 0;
        j = 0;
        if (self->info->owner != 0) {
            j = 16;
            end = 32;
        } else {
            end = 16;
        }
        do {
            best = 0;
            for (i = j, actor = &g_board_actors[j]; i < end; i++, actor++) {
                if (!(actor->flags & 1)) {
                    continue;
                }
                info = actor->info;
                if (info->bits10.bit4 || info->bits10.bit3 || info->id == 0x115) {
                    continue;
                }
                if ((g_ai_exchange_actor == 0xFF || best < g_ai_orders.ranks[g_ai_exchange_actor]) && best < g_ai_orders.ranks[i]) {
                    g_ai_exchange_actor = i;
                    best = g_ai_orders.ranks[i];
                }
            }
            if (g_ai_exchange_actor != 0xFF) {
                choice = ai_choose_exchange_move(ai, g_ai_exchange_actor);
                if (choice != 0xFFFF) {
                    return (u16)(choice + 0x8000);
                }
                g_ai_exchange_actor = 0xFF;
            }
            tries++;
        } while (tries < 3);
    }
    g_ai_exchange_actor = 0xFF;
    return prev;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_decide_exchange_move);
#endif

/* Chooses a move for actor `index` for ai_decide_exchange_move by what it gains against what the other side
 * can answer: returns the index in ai->moves of the best-scored live move of the actor, or 0xFFFF
 * when the best score is below 11500.
 * - Per move: its attack's damage (battle_attack_calc_at) as a percent of the target's hp, and the
 *   threat at the move's cell (threat map halfword 6 less byte 4 times actor 0x144) as a percent
 *   of the actor's hp; percents are capped at 1000.
 * - It then rebuilds the other side's moves from there (ai_select_actors mode 12, ai_build_moves,
 *   ai_build_threat_map), and for every present foe without info bits 3 and 4, other than card
 *   0x115, takes, among its attacks on the actor (the second list from moves[512]), the one whose cell is least threatened: that
 *   threat as a percent of the foe's hp counts for the move, the foe's damage to the actor as a
 *   percent of the actor's hp against it.
 * - Score: 10000 + damage percent (11000 when it kills) + the foes' threat percents - the cell's
 *   threat percent - the foes' damage percents. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_choose_exchange_move);

/* Rates how endangered actor `index` is, for ai_decide_actor_action (which compares the master's
 * score with 5). The score adds:
 * - 1 when its HP (info 0x08) is below half of 0x138; 1 when its side's live actors (info bit 4
 *   clear, card 0x115 left out) sum less of 0x142 than the other side's; 1 when its side has fewer
 *   of them;
 * - 4 for each such foe nearer (the larger of |dx| and |dz| in cells) than the nearest such ally;
 * - 2 when a foe needs fewer than 3 moves plus hits to defeat it: for every live actor of the other
 *   side an ai_reach_map map of 8 rounds (a ig_malloc_aligned block, freed with ig_free_block) gives
 *   the moves it needs to attack the actor's cell, and battle_attack_calc_at the hits. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_rate_actor_danger);

/* The fewest moves after which some live actor of the other side can attack actor `index`'s
 * cell (a ai_reach_map map of 8 rounds from each, other actors not blocking), or 0xFFFF when
 * none can. */
#ifdef NON_MATCHING
extern "C" u16 ai_enemy_attack_moves(BattleAI *ai, u8 index) {
    Actor *actor = &g_board_actors[index];
    s8 x = (s32)(actor->cur.pos.x / 10.0f);
    s8 z = (s32)(actor->cur.pos.z / 10.0f);
    BoardGrid *size = g_board->grids[g_board->gridIndex];
    s8 h = size->h;
    s8 w = size->w;
    ReachCell *map = (ReachCell *)ig_malloc_aligned(h * (w * sizeof(ReachCell)), 8);
    s32 first;
    s32 last;
    u16 best;
    s32 i;
    Actor *other;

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
        ig_free_block(map);
    }
    return best;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_enemy_attack_moves);
#endif

/* The first decision stage of script_op_ai_turn: fills each actor's four action scores at 0xDC0
 * (16 bytes per actor; from ai_rank_attackers, ai_enemy_attack_moves, ai_rate_actor_danger,
 * battle_strength_share and the table D_00424E00, scaled by the weights g_ai_weight_none-g_ai_weight_effect) and
 * returns the chosen actor plus 0x1000 (attack), 0x2000 (walk) or 0x3000 (card effect) by the
 * highest of its scores, the actor alone when the first one wins, or 0xFFFF for none. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_decide_actor_action);

/* For a decision of kind 0x1000 (attack): returns the index of the move actor `index` attacks
 * with, from its moves rebuilt by ai_select_actors and ai_build_moves and scored with
 * battle_attack_calc_at, ai_plan_attack_target, the threat map and the element tables D_00424BB8 and
 * D_00424BC0. The caller takes the target and cell from the move (D_005098F0-D_005098F2). */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_choose_attack_move);

/* For a decision of kind 0x2000 (walk): returns the index of the walk move actor `index` takes,
 * scored with reach maps (ai_reach_map, ai_path_map, ai_best_walk_move), battle_attack_calc_at and
 * the AI settings; it keeps state across calls in D_005098AC-D_00509920. The caller takes the
 * cell from the move. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_choose_walk_move);

/* Scores the walk moves of actor `index` for ai_choose_walk_move and returns the index of the
 * best one, or `prev` when none qualifies.
 * Moves: the AI's move list at 0xFC0 (8-byte entries: actor, -, x, z, flags at 0x04; count at
 *   0x2FC0); a move counts when its flag 0x01 is set, 0x04 clear, it belongs to the actor and its
 *   cell's byte 0x06 is below info 0x0E / 3 + cell byte 0x04 * actor 0x144.
 * Score: a board-sized map (ig_malloc_aligned block, 4 bytes a cell) is filled from that cell with
 *   the move patterns of both sides (g_range_patterns, board_tile_solid, func_0036BEC0,
 *   func_0036BF10); the score is 10000 plus the bits 0x0C of each cell's second halfword minus
 *   those of its first (which side each half holds is not read), +0x10
 *   for `prev` and +3 when move flag 0x02 is clear and g_ai_exchange_actor holds an actor. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_best_walk_move);

/* Sets up actor `index`'s card effect for a decision of kind 0x3000 or 0x4000: fills the target
 * list g_menu_list (count D_004934D6, cursor D_004934D2) for its effect form and, for the
 * forms with a direction, the cell D_004934EF/D_004934F0, choosing the best target or direction
 * with ai_rate_damage_effect or ai_rate_heal_effect. Returns 1 when the effect is used, else 0. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_choose_effect_targets);

/* Fills `map` (`w * h` ReachCell) for actor `index` by rounds: round n takes every cell first
 * reached in n moves, walks the actor's move pattern (g_range_patterns[byte 0x152]) from it to mark its
 * endpoints n + 1, and from each endpoint the attack pattern (byte 0x153) to mark attackMoves n + 1;
 * `rounds` rounds (8 from ai_enemy_attack_moves). With `blockActors` set the cells of the other
 * live actors are 0xFFFE and are not moved through. `ai` is not used. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_reach_map);

/* A variant of ai_reach_map for ai_decide_tied_actors and ai_choose_walk_move: fills `map` round by round for
 * actor `index` from its move pattern, the round count kept in the top nibble of each cell's
 * halfword 2; with `mark` set the cells of other live actors become 0xFFFD (own side) or 0xFFFE
 * (other side) first. Each cell is two halfwords: the index of the cell it is best reached from
 * (0xFFFF unreached; the caller sets the start cell to 0/0), and its cost, the round << 12 plus
 * the summed |dx| + |dy| of the steps taken.
 * - Each round n (up to `rounds`; 12 from both callers) takes the reached cells whose cost has
 *   round n and walks the move pattern g_range_patterns[byte 0x152] from each, dz turned for
 *   side 1, as board_mark_move_range does: a step on the board counts as passed when
 *   board_tile_solid, func_0036BEC0 or (step flag 0x80) func_0036BF10 accepts the tile, its cell is
 *   not 0xFFFE and the step it continues (byte 3, 0xFF none) was passed.
 * - A step with flag 0x40 that board_tile_solid accepts also stops there: an unreached cell, or one
 *   whose cost is higher than this cell's plus 0x1000 plus the step's |dx| + |dy|, takes this cell
 *   and that cost; own-side actor cells (0xFFFD) are passed through but never taken. */
INCLUDE_ASM("asm/nonmatchings/game/game_3BC880", ai_path_map);
