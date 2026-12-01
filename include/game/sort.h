#ifndef GAME_SORT_H
#define GAME_SORT_H

#include "common.h"

/* The sort table of game_3D6B00: entries with three keys each and an order table that
 * sort_run sorts and sort_read_u8/sort_read_u16 read out as ids. */

#ifdef __cplusplus
extern "C" {
#endif

void sort_alloc(u16 count);
void sort_free(void);
void sort_run(s32 desc0, s32 desc1, s32 desc2);
void sort_read_u16(u16 *out);
void sort_read_u8(u8 *list);

#ifdef __cplusplus
}
#endif

#endif
