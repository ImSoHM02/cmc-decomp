#ifndef GAME_ANIM_H
#define GAME_ANIM_H

#include "common.h"

/* Typed values and their animation (docs/game-engine.md, "Animated values"). A value type
 * indexes the size table g_value_type_sizes (15 types): 0 s8, 1 u8, 2 s32, 3 s16, 4 u16, 5-8 four
 * bytes (5 an int, 7 a float), 9 16 bytes, 10 12 bytes, 11-12 16 bytes, 13 12 bytes,
 * 14 16 bytes. */

#ifdef __cplusplus
extern "C" {
#endif

/* Byte size of each value type. */
extern u8 g_value_type_sizes[];

/* Reads a value of type `type` at `src` into `dst`. */
void value_read(s32 *dst, void *src, s32 type);
/* Starts animating the value at `value` towards `*target`; `type` is a value type. */
s32 anim_value_start(void *value, const void *target, s32 frames, s32 type, s32 mode);
/* Finds an active animation whose target address lies in [start, end). */
s32 anim_find_in_range(u32 start, u32 end);

#ifdef __cplusplus
}
#endif

#endif
