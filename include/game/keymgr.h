#ifndef GAME_KEYMGR_H
#define GAME_KEYMGR_H

#include "common.h"

/* The 0xC4-byte object at D_00503A40 (docs/game-engine.md): 32 sound objects, the items the
 * script's sound opcodes name by index (game_2BB7A0). game_36EB00 and game_2B7750 have their own
 * views of the same object under these names. */

typedef union UnkKeySoundHandle {
    s32 all;
    u16 index;
} UnkKeySoundHandle;

/* A sound handle (0x10 bytes): docs/game-engine.md. */
typedef struct UnkKeySound {
    /* 0x00 */ u32 mode;
    /* 0x04 */ u16 id;
    /* 0x06 */ u8 kind;
    /* 0x07 */ u8 flags;
    /* 0x08 */ UnkKeySoundHandle handle;
    /* 0x0C */ s32 count;
} UnkKeySound;

typedef struct UnkKeyItem {
    /* 0x000 */ char pad00[0x34];
    /* 0x034 */ void *link; /* a unit, a bank entry or another item: script_op_sound_link */
    /* 0x038 */ u32 flags;
    /* 0x03C */ char pad3C[0x10];
    /* 0x04C */ f32 volume;
    /* 0x050 */ char pad50[0x10];
    /* 0x060 */ char anim60[0x24];
    /* 0x084 */ char pad84[0x1C];
    /* 0x0A0 */ f32 unkA0;
    /* 0x0A4 */ char channelA4[0x34];
    /* 0x0D8 */ u32 unkD8; /* two halves: func_003B9F20 sets 0x4000 low and 0x800 high */
    /* 0x0DC */ char padDC[0x18];
    /* 0x0F4 */ s32 unkF4;
    /* 0x0F8 */ char padF8[8];
    /* 0x100 */ UnkKeySound *sounds;
} UnkKeyItem;

typedef struct UnkKeyMgr {
    /* 0x00 */ UnkKeyItem *items[32];
    /* 0x80 */ s32 unk80;
    /* 0x84 */ u32 data[8]; /* set and compared by the opcodes script_op_sound_setdata, script_op_sound_testdata_jump */
    /* 0xA4 */ f32 values[8];
} UnkKeyMgr;

#ifdef __cplusplus
extern "C" {
#endif

extern UnkKeyMgr *D_00503A40;

#ifdef __cplusplus
}
#endif

#endif
