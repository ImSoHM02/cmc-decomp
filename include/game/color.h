#ifndef GAME_COLOR_H
#define GAME_COLOR_H

#include "common.h"

/* An RGBA colour, 4 bytes (a track's colour at 0x40, the board's saved colours; copied as one
 * struct by board_save_colors, passed by address to board_set_color and stage_light_set_color_rgb). */
typedef struct ColorRGBA {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} ColorRGBA;

/* The colour as the word scene_set_clear_color takes. */
typedef union ColorWord {
    ColorRGBA color;
    u32 word;
} ColorWord;

/* A vertex colour, 4 bytes (game_2B2C00's and game_312140's vertex records). */
typedef struct VtxColor {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ u8 a;
} VtxColor;

#endif
