#ifndef GAME_CARDMAN_H
#define GAME_CARDMAN_H

#include "common.h"

#ifdef __cplusplus
extern "C" {
#endif

/* The memory card manager's state (docs/game-engine.md, memory card manager), one object in the
 * game: its stores keep source order and a read of `tail` after a store into `cmds` is repeated,
 * which separate globals do not give. */
typedef struct UnkCardManager {
    /* 0x000 */ s32 port;
    /* 0x004 */ s32 slot;
    /* 0x008 */ s32 state;
    /* 0x00C */ s32 saveSlot;
    /* 0x010 */ s32 unk010;
    /* 0x014 */ s32 lastCmd;
    /* 0x018 */ s32 lastResult;
    /* 0x01C */ s32 fd;
    /* 0x020 */ s32 unk020;
    /* 0x024 */ s32 error;
    /* 0x028 */ s32 retry0;
    /* 0x02C */ s32 retry1;
    /* 0x030 */ s32 type[2];
    /* 0x038 */ s32 free[2];
    /* 0x040 */ s32 format[2];
    /* The queue. */
    /* 0x048 */ s32 count;
    /* 0x04C */ s32 step;
    /* 0x050 */ s32 tail;
    /* 0x054 */ s32 head;
    /* 0x058 */ s32 cmds[32];
    /* 0x0D8 */ s32 args[32];
    /* 0x158 */ char pad158[0x1B];
    /* 0x173 */ char fileName[0x41];
    /* 0x1B4 */ void *data;
    /* 0x1B8 */ s32 size;
} UnkCardManager;
extern UnkCardManager D_0050A250;
/* The 0x7940-byte card file buffer, allocated by func_003D3340, freed by func_003D3380. */
extern struct UnkCardFile *D_0050A240;

#ifdef __cplusplus
}
#endif

#endif
