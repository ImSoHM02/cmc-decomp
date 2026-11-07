#ifndef GAME_SHOP_H
#define GAME_SHOP_H

#include "common.h"

/* The shop and menu state at D_004934D0, one object (views1): the list position, its count, a
 * 64-bit amount and a row of small values. */
typedef struct UnkMenuState {
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ u16 index;
    /* 0x04 */ u16 unk04;
    /* 0x06 */ union {
        u16 count;
        u8 countByte; /* func_00344530's read */
    };
    /* 0x08 */ s64 amount;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ char pad12[3];
    /* 0x15 */ u8 values[6];
    /* 0x1B */ char pad1B[4];
    /* 0x1F */ u8 unk1F;
    /* 0x20 */ u8 unk20;
} UnkMenuState;

extern UnkMenuState D_004934D0;

#endif
