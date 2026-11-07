#ifndef GAME_SCRIPT_H
#define GAME_SCRIPT_H

#include "common.h"

/* The event script interpreter's state (docs/game-engine.md, "Event scripts"). Opcode handlers
 * read their operands at D_0048FD40[D_0048FD9C], advance D_0048FD9C past them and return 1. */

#ifdef __cplusplus
extern "C" {
#endif

/* The script being run (bytecode). */
extern u8 *D_0048FD40;
/* Offset of the next byte to read in D_0048FD40. */
extern s32 D_0048FD9C;
/* The step of a multi-step opcode: several opcodes call one handler per step from a table
 * (func_002C7CA0, func_002E8AE0, func_0038C100). */
extern u8 D_0048FDA1;
/* The step of the battle opcodes' multi-step handlers (game_2F8650, game_2F9AF0); they return
 * 0x80 to be called again, 0x81 when done after waiting. */
extern u16 D_0048FD90;
/* The script timer: set, tested and randomised by func_002FB390-func_002FB520. */
extern f32 D_0048FD98;
/* The wait timer of the timed-wait opcodes (game_2DF9B0: func_002DFBE0, func_002DFDE0,
 * func_002DFF50): set from the operand, counted down by the frame time D_0049339C. */
extern f32 D_0048FD94;
/* The operand bytes after D_0048FDA1 that some opcodes read at fixed addresses (game_2DF9B0);
 * those handlers then move D_0048FD9C back by the bytes they did not use. */
extern u8 D_0048FDA2;
extern u8 D_0048FDA3;
extern u8 D_0048FDA4;
extern u8 D_0048FDA5;
extern u8 D_0048FDA6;
extern u8 D_0048FDA7;
extern u8 D_0048FDA8;
extern u8 D_0048FDA9;
extern u8 D_0048FDAA;
extern u8 D_0048FDAB;
/* The script variables: an s32 array (game_2F5850's opcodes set, combine, test and clamp them;
 * a variable can stand for an operand when the opcode's indirect bit is set). */
extern s32 *D_004935B0;
/* One object in the game (its stores keep source order, which separate globals do not). Words 0
 * and 4 are set together by the voice opcodes (func_002F75E0, func_002F76B0, func_002F77D0,
 * func_002FA000) and read by func_00301DB0; the floats are written there and read by
 * func_00304A20. The two bytes are the battle's own song, which song 0xFF/0xFF plays. */
typedef struct UnkSceneAudio {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ f32 unk08;
    /* 0x0C */ f32 unk0C;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u8 songGroup;
    /* 0x13 */ u8 song;
} UnkSceneAudio;
extern UnkSceneAudio D_0049D6A8;

#ifdef __cplusplus
}
#endif

#endif
