#ifndef GAME_CLOCK_H
#define GAME_CLOCK_H

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* The time one frame takes (0x49339C): subtracted from every timer each frame (script_op_wait,
 * g_msg_page_wait) and added to the battle player's timer. */
extern f32 g_frame_time;

#ifdef __cplusplus
}
#endif

#endif
