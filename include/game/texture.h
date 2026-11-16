#ifndef GAME_TEXTURE_H
#define GAME_TEXTURE_H

#include "common.h"
#include "alchemy/igObject.h"
#include "alchemy/igImage.h"
#include "alchemy/igObjectList.h"
#include "game/track.h"

/* A texture cut from an image with its CLUTs (0x28 bytes; game_337FF0, game_33D360; types9).
 * func_0033D8E0 makes one with new; func_0033CD70 cuts the texture
 * into it; func_0033D0B0 makes context handles for a CLUT list (flags bit 1), func_0033D510
 * takes a list and its handles as given (bit 2); func_0033D360 and func_0033D660 drop them.
 * func_0033CFC0 counts it down and frees the texture, the destructor (0x33CB50,
 * deleting) counts it down too. C++ only. */
struct UnkTexture {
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
    UnkTexture();  /* 0x33CB00 */
    ~UnkTexture(); /* 0x33CB50, deleting (short flag) */
    static void *operator new(size_t size) { return func_0014F420(size); }
    static void operator delete(void *object) { func_0014F780(object); }
};

extern "C" {
s32 func_0033CFC0(UnkTexture *tex);
void func_0033D0B0(UnkTexture *tex, igRef<igObjectList> cluts, u16 count);
void func_0033D510(UnkTexture *tex, igObjectList **cluts, s32 *handles, s16 count);
void func_0033D660(UnkTexture *tex);
}

#endif
