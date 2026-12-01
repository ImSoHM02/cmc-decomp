#ifndef GAME_AI_H
#define GAME_AI_H

#include "common.h"

/* The battle AI (docs/game-engine.md, "Battle AI"; unit game_3BC880). */

/* A move the AI considers (8 bytes, from 0xFC0 in BattleAI). A battle script's queued order
 * (g_ai_orders) has the same layout, with its kind at 0x06 (ai_decide_queued_order). */
typedef struct AIMove {
    /* 0x00 */ u8 actor;
    /* 0x01 */ u8 target; /* an actor index, or with flag 0x10 a cell number (ai_add_attack_moves) */
    /* 0x02 */ s8 x; /* the cell the actor moves to (or stays on) */
    /* 0x03 */ s8 z;
    /* 0x04 */ u16 flags; /* 1 live, 2 moves to (x, z) first, 4 an attack on target, 0x10 the
                           * target is a board cell (tile id bit 0x100), not an actor; the
                           * criteria skip such attacks */
    /* 0x06 */ union {
        u16 score; /* set by criterion 16 (ai_crit16_value) */
        u16 kind;  /* a queued order's kind, 0-6 */
    };
} AIMove;

/* An actor's action scores (16 bytes, from 0xDC0 in BattleAI), one pair per action kind:
 * ai_decide_actor_action sums two groups of the actor's criterion scores into each pair and
 * scales each by 40 or 60 over a weight (g_ai_weight_none-g_ai_weight_effect), then picks the kind with the
 * best total; ai_decide_tied_actors reads them again in the last stage. */
typedef struct AIActionScores {
    /* 0x0 */ s16 none[2];   /* the actor alone, no action kind */
    /* 0x4 */ s16 attack[2]; /* decision 0x1000 */
    /* 0x8 */ s16 walk[2];   /* decision 0x2000 */
    /* 0xC */ s16 effect[2]; /* decision 0x3000, a card effect */
} AIActionScores;

/* The AI state at g_battle_ai (ai_reset clears it): a list of up to 32 actor indices at 0x00
 * (ai_select_actors) with a value each at 0x40 (ai_eval_criterion), 53 criterion scores per actor
 * from 0x80, the candidate moves from 0xFC0 and the summary fields ai_reset fills. */
typedef struct BattleAI {
    /* 0x0000 */ u16 actorIds[32]; /* the actors ai_select_actors selects, then 0xFFFF */
    /* 0x0040 */ s16 values[32];
    /* 0x0080 */ s16 scores[32][53];
    /* 0x0DC0 */ AIActionScores actionScores[32]; /* one per actor (16 bytes each) */
    /* 0x0FC0 */ AIMove moves[1024];
    /* 0x2FC0 */ u16 moveCount;
    /* 0x2FC2 */ u16 moveCount2; /* the second list, from moves[512] (ai_build_moves) */
    /* 0x2FC4 */ s16 masterElement; /* element of actor 16, side 1's master (D_00500F66) */
    /* 0x2FC6 */ s16 terrainElement; /* the board's strongest terrain element (ai_terrain_element) */
    /* 0x2FC8 */ s16 fieldElement; /* the best of g_tile_side_bonus[vars.unk14E], the field's element row */
    /* 0x2FCA */ s16 liveCount1; /* side 1's live actors with info bit 3 and not bit 4 */
    /* 0x2FCC */ s16 liveCount0; /* the same count for side 0 */
    /* 0x2FCE */ char pad2FCE[6]; /* ai_create allocates 0x2FD4 bytes */
} BattleAI;

/* An actor's AI settings in g_battle_state (0x2E bytes from 0x948): a kind (0x10-0x13,
 * ai_weigh_criteria), the level nibble that gates most handlers, and an argument. */
typedef struct AISettings {
    /* 0x00 */ u8 kind;
    /* 0x01 */ u8 targetMode; /* script_op_ai_set_kind's kinds 0x15 and up: how ai_decide_target_attack
                               * picks the actor's target (21-28 in bits 0-5; bit 7 picks again
                               * each time it runs) */
    /* 0x02 */ u8 byte2;
    /* 0x03 */ u8 level;
    /* 0x04 */ u8 arg;
    /* 0x05 */ u8 target; /* the actor ai_decide_target_attack chose by targetMode, 0xFF before the first
                           * choice */
    /* 0x06 */ s8 x; /* the anchor cell (script_op_ai_set_kind_anchor) */
    /* 0x07 */ s8 z;
    /* 0x08 */ u8 actionBits; /* script_op_415E80_7 moves the low nibble to the high one */
    /* 0x09 */ u8 condCounts; /* the two condition lists' lengths, one nibble each
                               * (script_op_ai_list_add) */
    /* 0x0A */ u8 conds[2][8]; /* the two condition lists (script_op_ai_list_add): a test in
                                * bits 0-4 (ai_count_conds_met), bit 5 required, bit 6 chained,
                                * bit 7 negated */
    /* 0x1A */ u8 condArgs[2][8]; /* each condition's argument */
    /* 0x2A */ u8 needA; /* how many of list 0's conditions must hold (func_003C45C0); 0xFF never */
    /* 0x2B */ u8 needB; /* the same for list 1 */
    /* 0x2C */ u8 modeA; /* list 0's ai_pick_enemy mode */
    /* 0x2D */ u8 modeB; /* list 1's ai_pick_enemy mode; bits 6-7 pick func_003C45C0's result */
} AISettings;

#ifdef __cplusplus
extern "C" {
#endif

/* Scores criterion `criterion` for every live actor with the handler tables, times `weight`. */
void ai_eval_criterion(BattleAI *ai, u16 criterion, u16 flags);
void ai_reset(BattleAI *ai);
void ai_build_side1_moves(BattleAI *ai);
s32 ai_weigh_criteria(BattleAI *ai);
/* The stages script_op_ai_pick_actor runs one per frame: ai_create allocates g_battle_ai and
 * ai_destroy frees it; the deciders return a choice (an actor, 0x8000 + a move index, or 0xFFFF)
 * or `prev` when they have none of their own. ai_build_threat_map never reads its third argument. */
void ai_create(void);
void ai_destroy(void);
void ai_build_threat_map(BattleAI *ai, s32 index, s32 unused);
s32 ai_weigh_attack_criteria(BattleAI *ai);
s32 ai_weigh_walk_criteria(BattleAI *ai);
s32 func_003C45C0(BattleAI *ai);
void ai_update_setting_kinds(BattleAI *ai, s32 index);
u16 ai_decide_actor_action(BattleAI *ai);
s32 ai_decide_exchange_move(BattleAI *ai, u8 index, s32 prev);
s32 ai_choose_exchange_move(BattleAI *ai, u8 index);
s32 ai_decide_queued_order(BattleAI *ai, u8 side, s32 prev);
s32 ai_decide_target_attack(BattleAI *ai, s32 side, u16 prev);
s32 ai_decide_tied_actors(BattleAI *ai, s32 index, u16 prev);
void ai_rank_attackers(void);

#ifdef __cplusplus
}
#endif

#endif
