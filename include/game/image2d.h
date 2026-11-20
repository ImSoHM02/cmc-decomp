#ifndef GAME_IMAGE2D_H
#define GAME_IMAGE2D_H

#include "common.h"
#include "game/layer2d.h"

/* The image2d objects and their bank g_image2d_bank (game_33D360 owns the object and bank
 * functions, game_337FF0 creates and deletes the bank; game_2B7750, game_2BB7A0, game_36EB00
 * and game_373860 use its entries). C++ only: the classes have destructors.
 * The class names UnkLight, UnkLightSlot and UnkRec33D stay until their mangled symbols
 * (`__dt__8UnkLightFv`, `__dt__12UnkLightSlotFv`, `__dt__9UnkRec33DFv`) are renamed. */

extern "C" void func_0014F780(void *p);

/* The bank's base (0xC bytes; func_0033FF40 builds it, bitset_init fills it): `count` item
 * pointers at items (func_00340150 releases one) and a bit per item at usedBits, set while the
 * item is in use (image2d_bank_find_free). */
struct UnkRec33D {
    /* 0x0 */ void **items;
    /* 0x4 */ u8 *usedBits;
    /* 0x8 */ u16 count;
    /* 0xA */ s16 unkA;

    ~UnkRec33D();
    void operator delete(void *p) { func_0014F780(p); }
};

/* A 2D image object (0xA8 bytes; image2d_init constructs it, `__dt__8UnkLightFv` destroys it):
 * a pose 2D units can hang from, four colour channels, textured rectangles loaded from an id,
 * a draw level, flags, a key and a small script. */
struct UnkLight {
    /* 0x00 */ f32 x; /* a pose from 0x00 to 0x34 (xform_reset) */
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ char pad0C[0x24];
    /* 0x30 */ u32 poseFlags; /* the pose's flags; bits 0-1 mark it changed */
    /* 0x34 */ s32 unk34;
    /* 0x38 */ u32 flags; /* bit 0: in use */
    /* 0x3C */ u8 level;
    /* 0x3D */ u8 unk3D;
    /* 0x3E */ u16 rectCount;
    /* 0x40 */ u16 unk40;
    /* 0x42 */ u16 unk42;
    /* 0x44 */ ColorChannel channels[4];
    /* 0x74 */ struct Image2DRect *entries; /* rectCount of them, 0x6C bytes each */
    /* 0x78 */ s32 key; /* sort key (script_op_image2d_set_key) */
    /* 0x7C */ char pad7C[4];
    /* 0x80 */ s32 unk80;
    /* 0x84 */ struct UnkLight *self;
    /* 0x88 */ s32 unk88;
    /* 0x8C */ u16 unk8C;
    /* 0x8E */ u16 unk8E;
    /* 0x90 */ u16 unk90;
    /* 0x92 */ u16 unk92;
    /* 0x94 */ f32 unk94;
    /* 0x98 */ f32 unk98;
    /* 0x9C */ s32 unk9C;
    /* 0xA0 */ f32 wait; /* script wait in frames (image2d_run_script) */
    /* 0xA4 */ u8 *script; /* the script image2d_run_script runs */

    ~UnkLight();
    void operator delete(void *p) { func_0014F780(p); }
};

/* A bank entry: an UnkLight with nothing added (compiler-made constructor image2d_slot_init and
 * destructor `__dt__12UnkLightSlotFv`). */
struct UnkLightSlot : UnkLight {
};

/* The bank singleton g_image2d_bank (0x102C bytes; func_0033C4A0 constructs it): 24 entries and a
 * pointer to each, which the base's items point at. */
struct Image2DBank : UnkRec33D {
    /* 0x00C */ UnkLightSlot entries[0x18];
    /* 0xFCC */ UnkLightSlot *slots[0x18];
};

extern "C" Image2DBank *g_image2d_bank;

#endif /* GAME_IMAGE2D_H */
