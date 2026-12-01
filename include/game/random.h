#ifndef GAME_RANDOM_H
#define GAME_RANDOM_H

#include "common.h"

/* The game's random numbers (game_2B2C00): drawn from the shuffled table g_rand_table. */

#ifdef __cplusplus
extern "C" {
#endif

s32 rand_n(s32 range);

#ifdef __cplusplus
}
#endif

#endif
