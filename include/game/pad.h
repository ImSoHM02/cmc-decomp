#ifndef GAME_PAD_H
#define GAME_PAD_H

#include "common.h"
#include "alchemy/igObject.h"

/* A vibration motor slot of a pad record: pad_vibrate stores the clock D_00493380 plus a delay in
 * `time` and the strength in `value`; pads_update drives the actuator until the time passes. */
typedef struct PadMotor {
    /* 0x00 */ s64 time;
    /* 0x08 */ s32 value;
    /* 0x0C */ char pad0C[4];
} PadMotor;

/* One player's pad record (0x158 bytes): g_pads holds two, the second at D_004866A8, and g_pad
 * points at the one whose turn it is. The interface's button callbacks keep their bits at 0x110,
 * the keyboard's stand-in keys set the two masks at 0x116 and 0x118. */
typedef struct Pad {
    /* 0x000 */ char pad000[0x100];
    /* 0x100 */ u16 held;
    /* 0x102 */ u16 pressed;
    /* 0x104 */ char pad104[0xC];
    /* 0x110 */ u16 unk110;
    /* 0x112 */ char pad112[4];
    /* 0x116 */ u16 unk116;
    /* 0x118 */ u16 unk118;
    /* 0x11A */ char pad11A[0x1A];
    /* 0x134 */ u8 sticks[2][2]; /* x, y of sticks 0 and 1: 0-255, centre 0x80 (pads_store_stick) */
    /* 0x138 */ PadMotor slots[2];
} Pad;

/* The object at g_pads: the two pad records, then a value at 0x2B0, the flags pads_set_flags
 * changes and a reference func_002AB710 (its deleting destructor) releases. */
typedef struct Pads {
    /* 0x000 */ Pad pads[2];
    /* 0x2B0 */ u16 unk2B0;
    /* 0x2B2 */ char pad2B2[2];
    /* 0x2B4 */ u32 flags;
    /* 0x2B8 */ igRef<igObject> ref;
} Pads;

/* game_init passes &g_pads and g_controller_mgr (a0, a1); the body ignores both and reads the
 * globals, keeping the manager in g_pads.ref (D_00486808). */
extern "C" void pads_hold_controllers(Pads *pads, igObject *controllers);

/* The per-frame pad update (game_2A7270), called by game_frame with &g_pads. */
extern "C" void pads_update(Pads *pads);
/* Called by game_frame with &g_pads when the game clock wraps, and by script_op_scene_rebuild. */
extern "C" void func_002AA810(void *slot);
/* Stores the halfword at 0x2B0 and returns the old value (game_2A7270). */
extern "C" u16 func_002AB2D0(Pads *obj, u16 value);
/* Sets, adds or clears the flags by mode's sign and returns the old flags (game_2A7270). */
extern "C" u32 pads_set_flags(Pads *obj, u32 mask, s32 mode);

#endif
