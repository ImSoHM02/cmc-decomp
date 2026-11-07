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

#ifdef __cplusplus
}
#endif

#endif
