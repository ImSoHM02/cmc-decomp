#ifndef GAME_RANKS_H
#define GAME_RANKS_H

#include "common.h"

/* D_005097C0: a byte per actor at 0x10E, the lowest wins. func_0032E100 (code 0xDF) and
 * func_003B8290 search the actors for it. game_2E2C60 still declares the block as u8[]. */
typedef struct UnkRanks {
    /* 0x000 */ char pad000[0x10E];
    /* 0x10E */ u8 ranks[16];
} UnkRanks;

#ifdef __cplusplus
extern "C" {
#endif

extern UnkRanks D_005097C0;

#ifdef __cplusplus
}
#endif

#endif
