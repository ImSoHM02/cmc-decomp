#ifndef GAME_TEXTURE_H
#define GAME_TEXTURE_H

#include "common.h"
#include "alchemy/igObject.h"
#include "alchemy/igImage.h"
#include "alchemy/igObjectList.h"
#include "game/track.h"

/* A rectangle of an image in floats: bottom and top rows, right and left columns (texture_cut_image
 * takes bottom - top as the height, right - left as the width; image2d_rect_setup puts its corners
 * at (left, top), (right, top), (left, bottom), (right, bottom)). */
typedef struct RectF {
    /* 0x0 */ f32 bottom;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 left;
} RectF;

/* The same rectangle in whole pixels: image_rect_is_empty scans rows top to bottom. */
typedef struct RectI {
    /* 0x0 */ s32 bottom;
    /* 0x4 */ s32 top;
    /* 0x8 */ s32 right;
    /* 0xC */ s32 left;
} RectI;

/* A texture cut from an image with its CLUTs (0x28 bytes; game_337FF0, game_33D360).
 * image2d_rect_setup makes one with new; texture_cut_image cuts the texture
 * into it; texture_set_cluts makes context handles for a CLUT list (flags bit 1), texture_set_cluts_with_handles
 * takes a list and its handles as given (bit 2); texture_free_clut_handles and texture_drop_cluts drop them.
 * texture_release counts it down and frees the texture, the destructor (0x33CB50,
 * deleting) counts it down too. C++ only. */
struct Texture {
    /* 0x00 */ u32 flags; /* bit 0 texture set up, bit 1 CLUT handles made, bit 2 CLUTs given */
    /* 0x04 */ s32 refs;
    /* 0x08 */ u16 clutCount;
    /* 0x0A */ u16 width;
    /* 0x0C */ u16 height;
    /* 0x0E */ u16 depth; /* bits per pixel; 4 takes 16-entry CLUTs */
    /* 0x10 */ igRef<igImage> image;
    /* 0x14 */ s32 texture; /* the visual context's texture handle, -1 when none */
    /* 0x18 */ igRef<igObject> clut; /* the current CLUT */
    /* 0x1C */ igRef<igObjectList> cluts;
    /* 0x20 */ s32 clutHandle; /* the current CLUT's handle, -1 when none */
    /* 0x24 */ s32 *clutHandles;
    Texture();  /* 0x33CB00 */
    ~Texture(); /* 0x33CB50, deleting (short flag) */
    static void *operator new(size_t size) { return operator_new(size); }
    static void operator delete(void *object) { func_0014F780(object); }
};

extern "C" {
s32 texture_release(Texture *tex);
void texture_set_cluts(Texture *tex, igRef<igObjectList> cluts, u16 count);
void texture_set_cluts_with_handles(Texture *tex, igObjectList **cluts, s32 *handles, s16 count);
void texture_drop_cluts(Texture *tex);
}

#endif
