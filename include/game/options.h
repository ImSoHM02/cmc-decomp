#ifndef GAME_OPTIONS_H
#define GAME_OPTIONS_H

#include "common.h"

/* The option bits at g_script_options (docs/game-engine.md, "Event scripts"): byte 0 bit 2 skips the
 * timed waits (game_2DF9B0, game_2F9AF0); byte 1 bit 5 skips the message text and silences the
 * song and sound opcodes (game_2F5850, game_2F9AF0); script_op_4162C0_0 and script_op_4162C0_1
 * (game_2F9AF0) set and clear bits 3-7 of byte 1. */
typedef struct ScriptOptions {
    /* 0x0 */ u8 unk0_0 : 2;
    /* 0x0 */ u8 skipWait : 1;
    /* 0x0 */ u8 unk0_3 : 2;
    /* 0x0 */ u8 unk0_5 : 1; /* bits 5-7 cleared by game_init */
    /* 0x0 */ u8 unk0_6 : 1;
    /* 0x0 */ u8 unk0_7 : 1;
    /* 0x1 */ u8 unk1_0 : 1;
    /* 0x1 */ u8 unk1_1 : 2; /* set by script_op_choice_timed from its choice */
    /* 0x1 */ u8 unk1_3 : 1;
    /* 0x1 */ u8 unk1_4 : 1; /* with skipText, text windows skip their wait (game_30A050) */
    /* 0x1 */ u8 skipText : 1;
    /* 0x1 */ u8 unk1_6 : 1;
    /* 0x1 */ u8 unk1_7 : 1;
    /* 0x2 */ u8 unk2_0 : 5; /* set by script_op_4171B0_14 */
    /* 0x2 */ u8 unk2_5 : 3;
    /* 0x03 */ char pad03[0x15]; /* 0x10: D_00493380 (s64), a symbol of its own */
    /* 0x18 */ s32 unk18; /* D_00493388; 0x100 from game_init */
    /* 0x1C */ char pad1C[0xC];
    /* 0x28 */ f32 unk28; /* D_00493398 (game_2FC0B0's step) */
    /* 0x2C: g_frame_time (clock.h), a symbol of its own */
} ScriptOptions;

/* The settings byte at g_settings: bit 0 is the stereo bit of sound command 0x15 and bit 1
 * the voice opcodes' switch (game_2F5850); bits 4 and 5 together re-enable a board highlight
 * (board_highlight_clear, game_35A5E0). */
typedef struct Settings {
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
} Settings;

#ifdef __cplusplus
extern "C" {
#endif

extern ScriptOptions g_script_options;
extern Settings g_settings;

#ifdef __cplusplus
}
#endif

#endif
