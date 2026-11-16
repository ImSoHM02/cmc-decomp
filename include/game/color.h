#ifndef GAME_COLOR_H
#define GAME_COLOR_H

#include "common.h"

/* An RGBA colour, 4 bytes (a track's colour at 0x40, the board's saved colours; copied as one
 * struct by func_00360D70, passed by address to func_0035E810 and func_003255E0). */
typedef struct UnkColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} UnkColor;

#endif
