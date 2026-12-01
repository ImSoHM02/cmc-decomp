#ifndef GAME_IMAGE2D_H
#define GAME_IMAGE2D_H

#include "common.h"
#include "game/layer2d.h"

/* The image2d objects and their bank g_image2d_bank (game_33D360 owns the object and bank
 * functions, game_337FF0 creates and deletes the bank; game_2B7750, game_2BB7A0, game_36EB00
 * and game_373860 use its entries). C++ only: the classes have destructors. */

extern "C" void ig_free(void *p);

struct Texture;

/* The bank's base (0xC bytes; func_0033FF40 builds it, image2d_bank_base_init fills it): `count` item
 * pointers at items (image2d_bank_release_slot releases one) and a bit per item at usedBits, set while the
 * item is in use (image2d_bank_find_free). */
struct Image2DBankBase {
    /* 0x0 */ void **items;
    /* 0x4 */ u8 *usedBits;
    /* 0x8 */ u16 count;
    /* 0xA */ s16 unkA;

    ~Image2DBankBase();
    void operator delete(void *p) { ig_free(p); }
};

/* A rectangle of an Image2D (0x6C bytes, Image2D.entries): a textured rectangle, its bounds and
 * four corners (image2d_rect_setup); image2d_rect_reset resets it while flags bit 0 is clear. */
typedef struct Image2DRect {
    /* 0x00 */ u32 flags;
    /* 0x04 */ f32 bottom; /* the bounds, copied from the RectF image2d_rect_setup cuts */
    /* 0x08 */ f32 top;
    /* 0x0C */ f32 right;
    /* 0x10 */ f32 left;
    /* 0x14 */ u16 unk14; /* only cleared (image2d_rect_reset) */
    /* 0x16 */ char pad16[2];
    /* 0x18 */ igVec4f corners[4];
    /* 0x58 */ u8 colors[4][4]; /* one RGBA per corner, reset to grey 0xCD with alpha 0x80 */
    /* 0x68 */ struct Texture *texture;
} Image2DRect;

/* A 2D image object (0xA8 bytes; image2d_init constructs it, `__dt__7Image2DFv` destroys it):
 * a pose 2D units can hang from, four colour channels, textured rectangles loaded from an id,
 * a draw level, flags, a key and a small script. */
struct Image2D {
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
    /* 0x40 */ u16 width;  /* the image's size: the largest right bound of its rectangles (image2d_load) */
    /* 0x42 */ u16 height; /* and the largest bottom bound */
    /* 0x44 */ ColorChannel channels[4];
    /* 0x74 */ Image2DRect *entries; /* rectCount of them, 0x6C bytes each */
    /* 0x78 */ s32 key; /* sort key (script_op_image2d_set_key) */
    /* 0x7C */ char pad7C[4];
    /* 0x80 */ s32 unk80;
    /* 0x84 */ struct Image2D *self;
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

    ~Image2D();
    void operator delete(void *p) { ig_free(p); }
};

/* A bank entry: an Image2D with nothing added (compiler-made constructor image2d_slot_init and
 * destructor `__dt__11Image2DSlotFv`). */
struct Image2DSlot : Image2D {
};

/* The bank singleton g_image2d_bank (0x102C bytes; image2d_bank_init constructs it): 24 entries and a
 * pointer to each, which the base's items point at. */
struct Image2DBank : Image2DBankBase {
    /* 0x00C */ Image2DSlot entries[0x18];
    /* 0xFCC */ Image2DSlot *slots[0x18];
};

extern "C" Image2DBank *g_image2d_bank;

extern "C" {
/* Create and delete the singleton at g_image2d_bank (game_337FF0). */
void image2d_bank_create(void);
void image2d_bank_delete(void);
}

#endif /* GAME_IMAGE2D_H */
