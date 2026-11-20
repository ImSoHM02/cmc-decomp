#ifndef GAME_FLAGS_H
#define GAME_FLAGS_H

#include "common.h"

/* The game flags (docs/game-engine.md 3.3): one bit per flag number in g_game_flags,
 * byte flag >> 3, mask g_bit_masks[flag & 7]. A run of `count` flags from `first` (at most 16,
 * below flag 0xA00) holds a number, low bit first. game_317E20 defines these. */

#ifdef __cplusplus
extern "C" {
#endif

/* Sets, clears or flips game flag `flag`. */
void flag_set(u16 flag);
void flag_clear(u16 flag);
void flag_toggle(u16 flag);
/* Returns whether game flag `flag` is set (1 or 0). */
s32 flag_test(u16 flag);

/* Stores `value` (clamped to `count` bits) in the `count` flags from `first`. */
void flag_set_number(u16 first, u16 count, u16 value);
/* Reads the `count` flags from `first` as a number (0 out of range). */
u16 flag_get_number(u16 first, u16 count);
/* Adds one to the number unless it is at its maximum; takes one from it unless it is 0. */
void flag_inc_number(u16 first, u16 count);
void flag_dec_number(u16 first, u16 count);
s32 flag_test(u16 flag);
void flag_set(u16 flag);
void flag_clear(u16 flag);
void flag_toggle(u16 flag);
void flag_set_number(u16 first, u16 count, u16 value);
u16 flag_get_number(u16 first, u16 count);
void flag_inc_number(u16 first, u16 count);
void flag_dec_number(u16 first, u16 count);

#ifdef __cplusplus
}
#endif

#endif
