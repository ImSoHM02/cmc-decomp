#ifndef GAME_RANKS_H
#define GAME_RANKS_H

#include "common.h"

/* D_005097C0: the AI order list (8-byte orders from 0, appended by script_op_ai_add_order; the order's
 * other bytes are the symbols D_005097C1-D_005097C3), three bytes per actor at 0x8C, 0xAC and
 * 0xCC (reset by game_2E2C60) and a byte per actor at 0x10E, the lowest wins.
 * actor_resolve_special (code 0xDF) and script_op_jump_if_top_ranked_down search the actors for it. */
typedef struct UnkRanks {
    /* 0x000 */ u8 orders[16][8];
    /* 0x080 */ char pad080[0xC];
    /* 0x08C */ u8 unk8C[32];
    /* 0x0AC */ u8 unkAC[32];
    /* 0x0CC */ u8 unkCC[32];
    /* 0x0EC */ char pad0EC[0x22];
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
