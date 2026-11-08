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
    /* 0x12 */ u16 unk12;
    /* 0x14 */ char pad14;
    /* 0x15 */ u8 values[6];
    /* 0x1B */ char pad1B[4];
    /* 0x1F */ u8 unk1F;
    /* 0x20 */ u8 unk20;
} UnkMenuState;

/* The shop's counts (0x22 bytes, made by game_385700 at D_004934B4): eight byte counts and eight
 * u16 counts, one per kind, then the totals. */
typedef struct UnkShopStats {
    /* 0x00 */ u8 unk00[8];
    /* 0x08 */ u16 unk08[8];
    /* 0x18 */ u8 unk18;
    /* 0x19 */ char pad19;
    /* 0x1A */ u16 unk1A;
    /* 0x1C */ u16 unk1C;
    /* 0x1E */ u16 unk1E;
    /* 0x20 */ u16 unk20;
} UnkShopStats;

/* An entry of the 0x578 at D_004934BC, one per card part. */
typedef struct UnkShopEntry {
    /* 0x0 */ char pad0[2];
    /* 0x2 */ u8 bit0 : 1;
    /* 0x2 */ u8 bit1 : 1;
    /* 0x3 */ char pad3[3];
} UnkShopEntry;

extern UnkShopStats *D_004934B4;
extern u16 *D_004934B8;
extern UnkShopEntry *D_004934BC;
extern UnkMenuState D_004934D0;

/* A flag byte with a four-bit field from bit 1 (D_004934ED; func_0034F850 sends it). */
typedef struct UnkBoardMode {
    /* 0x0 */ u8 bit0 : 1;
    /* 0x0 */ u8 value : 4;
} UnkBoardMode;

extern UnkBoardMode D_004934ED;

#endif
