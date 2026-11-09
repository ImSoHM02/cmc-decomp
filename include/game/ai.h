#ifndef GAME_AI_H
#define GAME_AI_H

#include "common.h"

/* The battle AI (docs/game-engine.md, "Battle AI"; unit game_3BC880). */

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
    /* 0x2FC2 */ u16 unk2FC2;
    /* 0x2FC4 */ s16 unk2FC4;
    /* 0x2FC6 */ s16 unk2FC6;
    /* 0x2FC8 */ s16 unk2FC8;
    /* 0x2FCA */ s16 unk2FCA;
    /* 0x2FCC */ s16 unk2FCC;
    /* 0x2FCE */ char pad2FCE[6]; /* func_003BC880 allocates 0x2FD4 bytes */
} UnkAI;

/* An actor's AI settings in D_0048FDE0 (0x2E bytes from 0x948): a kind (0x10-0x13,
 * func_003C3C10), the level nibble that gates most handlers, and an argument. */
typedef struct UnkAIParam {
    /* 0x00 */ u8 kind;
    /* 0x01 */ u8 byte1;
    /* 0x02 */ u8 byte2;
    /* 0x03 */ u8 level;
    /* 0x04 */ u8 arg;
    /* 0x05 */ u8 byte5;
    /* 0x06 */ s8 x; /* the anchor cell (func_002E61A0) */
    /* 0x07 */ s8 z;
    /* 0x08 */ u8 counts; /* func_002E6560 moves the low nibble to the high one */
    /* 0x09 */ u8 byte9; /* the two order lists' counts, one nibble each (func_002E7950) */
    /* 0x0A */ u8 orders[2][8]; /* the two order lists (func_002E7950) */
    /* 0x1A */ u8 values[2][8];
    /* 0x2A */ u8 orderA;
    /* 0x2B */ u8 orderB;
    /* 0x2C */ u8 valueA;
    /* 0x2D */ u8 valueB;
} UnkAIParam;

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
