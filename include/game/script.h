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

#ifdef __cplusplus
}
#endif

#endif
