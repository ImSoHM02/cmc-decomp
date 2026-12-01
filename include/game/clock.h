#ifndef GAME_CLOCK_H
#define GAME_CLOCK_H

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* The time one frame takes (0x49339C): subtracted from every timer each frame (script_op_wait,
 * g_msg_page_wait) and added to the battle player's timer. It sits inside g_script_options' block
 * (+0x2C, options.h), as does the 64-bit word D_00493380 (+0x10); both stay separate
 * symbols because the assembly of unwritten functions names them. */
extern f32 g_frame_time;

/* The game clock (0x493380), a 64-bit tick count: timed tracks keep their time less it, pad_vibrate
 * stores it plus a delay. */
extern s64 D_00493380;

#ifdef __cplusplus
}
#endif

#endif
