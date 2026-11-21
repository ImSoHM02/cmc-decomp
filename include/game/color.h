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

#endif
