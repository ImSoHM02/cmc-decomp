#ifndef GAME_OPTIONS_H
#define GAME_OPTIONS_H

#include "common.h"

/* The option bits at D_00493370 (docs/game-engine.md, "Event scripts"): byte 0 bit 2 skips the
 * timed waits (game_2DF9B0, game_2F9AF0); byte 1 bit 5 skips the message text and silences the
 * song and sound opcodes (game_2F5850, game_2F9AF0); func_002FBB50 and func_002FBC00
 * (game_2F9AF0) set and clear bits 3-7 of byte 1. */
typedef struct UnkOptions {
    /* 0x0 */ u8 unk0_0 : 2;
    /* 0x0 */ u8 skipWait : 1;
    /* 0x0 */ u8 unk0_3 : 5;
    /* 0x1 */ u8 unk1_0 : 1;
    /* 0x1 */ u8 unk1_1 : 2; /* set by func_0037B2B0 from its choice */
    /* 0x1 */ u8 unk1_3 : 1;
    /* 0x1 */ u8 unk1_4 : 1; /* with skipText, text windows skip their wait (game_309F50) */
    /* 0x1 */ u8 skipText : 1;
    /* 0x1 */ u8 unk1_6 : 1;
    /* 0x1 */ u8 unk1_7 : 1;
    /* 0x2 */ u8 unk2_0 : 5; /* set by func_0037AE80 */
    /* 0x2 */ u8 unk2_5 : 3;
} UnkOptions;

/* The settings byte at D_00492640: bit 0 is the stereo bit of sound command 0x15 and bit 1
 * the voice opcodes' switch (game_2F5850); bits 4 and 5 together re-enable a board highlight
 * (func_0035EFE0, game_35A5E0). */
typedef struct UnkSettings {
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
} UnkSettings;

#ifdef __cplusplus
extern "C" {
#endif

extern UnkOptions D_00493370;
extern UnkSettings D_00492640;

#ifdef __cplusplus
}
#endif

#endif
