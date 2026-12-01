#ifndef GAME_FILELOAD_H
#define GAME_FILELOAD_H

#include "common.h"
#include "sdk/sdk.h"

/* The disc file loader of game_2AFC10: 64 load slots in g_file_loader, started by
 * file_load_start, stepped each frame by file_loads_update and polled by their callers.
 * file_load_start and file_load_take are still declared by each caller: the units disagree on
 * their argument and return types. */

#ifdef __cplusplus
extern "C" {
#endif

/* Whether the load file_load_start returned `handle` for is over: its slot's state is 7 (loaded)
 * or 0 (free). */
s32 file_load_done(s32 handle);
s32 file_load_size(s32 handle);
s32 file_unpacked_size(u16 table, u16 index);

/* Called each frame by game_frame (game_2AFC10). */
s32 file_loads_update(void);
#ifdef __cplusplus
}
#endif

#endif
