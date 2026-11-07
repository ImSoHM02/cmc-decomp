#ifndef GAME_SCRIPTSTATE_H
#define GAME_SCRIPTSTATE_H

#include "common.h"

/* The script interpreter's state at D_0048FD40 as one object: a load after a store into it is
 * repeated, which separate labels don't give, and func_002DEC90 lays a saved thread out the same
 * way. A one-object view of the labels game/script.h declares one by one, so a unit includes one
 * header or the other; units move over as they need it. */
typedef struct UnkScriptState {
    /* 0x00 */ u8 *code;
    /* 0x04 */ void *buf0;
    /* 0x08 */ void *buf1;
    /* 0x0C */ u8 *stack[16];
    /* 0x4C */ u16 depth;
    /* 0x4E */ u16 unk4E;
    /* 0x50 */ u16 step;
    /* 0x52 */ char pad52[2];
    /* 0x54 */ f32 timer2;
    /* 0x58 */ f32 timer;
    /* 0x5C */ s32 pos;
    /* 0x60 */ u8 op;
    /* 0x61 */ u8 args[0xF];
    /* 0x70 */ u8 unk70;
    /* 0x71 */ u8 unk71;
    /* 0x72 */ char pad72[2];
    /* 0x74 */ s32 regs[4];
    /* 0x84 */ char pad84[0x10];
    /* 0x94 */ s32 unk94;
    /* 0x98 */ u8 owner;
} UnkScriptState;

#ifdef __cplusplus
extern "C" {
#endif

extern UnkScriptState D_0048FD40;
/* The current block of script variables. */
extern s32 *D_004935B0;
/* The stack's address under its own label: the game's code adds the base before indexing. */
extern u8 *D_0048FD4C[16];

#ifdef __cplusplus
}
#endif

#endif
