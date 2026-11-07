#ifndef GAME_AI_H
#define GAME_AI_H

#include "common.h"

/* The battle AI (docs/game-engine.md, "Battle AI"; unit game_3C1000). */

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

#ifdef __cplusplus
extern "C" {
#endif

/* Scores criterion `criterion` for every live actor with the handler tables, times `weight`. */
void func_003C1000(UnkAI *ai, s32 criterion, s32 weight);
void func_003C39D0(UnkAI *ai);
void func_003C3BD0(UnkAI *ai);
s32 func_003C3C10(UnkAI *ai);

#ifdef __cplusplus
}
#endif

#endif
