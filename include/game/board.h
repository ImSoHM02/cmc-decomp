#ifndef GAME_BOARD_H
#define GAME_BOARD_H

#include "common.h"
#include "alchemy/igObject.h"

/* The board (g_board) as game_3654B0 sees it. game_35A5E0 has the full object as a local type;
 * a types lane can move it here. C++ only, like the game code that includes it. */

class igGroup;

typedef struct UnkBoardColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} UnkBoardColor;

/* A 16-byte cell of the board grid. */
typedef struct UnkBoardCell {
    /* 0x00 */ u16 id;
    /* 0x02 */ u16 flags;
    /* 0x04 */ u8 unk04;
    /* 0x05 */ u8 unk05;
    /* 0x06 */ u16 unk06;
    /* 0x08 */ u16 unk08;
    /* 0x0A */ u16 unk0A;
    /* 0x0C */ s8 height;
    /* 0x0D */ u8 unk0D;
    /* 0x0E */ u8 unk0E;
    /* 0x0F: padding, not copied with the cell (func_00361920) */
} UnkBoardCell;

/* One grid size: the shown cells are a copy kept at `cells`. */
typedef struct UnkBoardSize {
    /* 0x00 */ u8 w;
    /* 0x01 */ u8 h;
    /* 0x02 */ char pad02[2];
    /* 0x04 */ UnkBoardCell *cells;
} UnkBoardSize;

typedef struct UnkBoardView {
    /* 0x000 */ u32 flags;
    /* 0x004 */ UnkBoardSize *sizes[8];
    /* 0x024 */ s32 size;
    /* 0x028 */ u8 unk28[8];
    /* 0x030 */ UnkBoardCell *cells;
    /* 0x034 */ char pad34[0x11];
    /* 0x045 */ u8 cameraMode; /* the camera state camera_set_state applies (11, 12, 13: game_2BB7A0) */
    /* 0x046 */ char pad46[0x12];
    /* 0x058 */ igRef<igObject> ref58;
    /* 0x05C */ igRef<igObject> ref5C;
    /* 0x060 */ igRef<igObject> ref60;
    /* 0x064 */ igRef<igObject> ref64;
    /* 0x068 */ igRef<igObject> ref68;
    /* 0x06C */ char pad6C[0x18];
    /* 0x084 */ igRef<igGroup> group84; /* the board's geometry group, one geometry per cell (func_00369D30) */
    /* 0x088 */ char pad88[0x30];
    /* 0x0B8 */ igRef<igObject> refB8;
    /* 0x0BC */ igRef<igObject> refBC;
    /* 0x0C0 */ igRef<igObject> refC0;
    /* 0x0C4 */ char padC4[4];
    /* 0x0C8 */ s32 unkC8;
    /* 0x0CC */ char padCC[0x14];
    /* 0x0E0 */ s32 *ids; /* stage entry slot per index, -1 when none (func_003AB870) */
    /* 0x0E4 */ char padE4[0x10];
    /* 0x0F4 */ f32 unkF4;
} UnkBoardView;

/* Tile definitions: g_tile_defs[(id & 0xFF) + g_tile_set_first[id >> 8]]; a cell's id names its tile set
 * in the high byte and the tile in the low byte. */
typedef struct UnkTileDef {
    /* 0x00 */ u16 solid : 1;
    /* 0x00 */ u16 bit1 : 1;
    /* 0x00 */ u16 bit2 : 1;
    /* 0x00 */ u16 bit3 : 1;
    /* 0x00 */ u16 bit4 : 1;
    /* 0x00 */ u16 kind : 4;
    /* 0x01 */ u16 sub : 4;
    /* 0x02 */ u16 unk02;
} UnkTileDef;

extern "C" {
extern UnkBoardView *g_board;
extern u16 g_tile_set_first[];
extern UnkTileDef g_tile_defs[];
extern u8 D_0041BE60[][8];
extern s8 g_cell_bonus[][8];
extern u8 D_004206D0[][8];
extern s8 D_00492458[];
/* The bonus of tile type `tile` (D_004206D0) for side `side` plus D_00492458[side],
 * kept at 0 or above; 0 when the tile gives none. The board is unused (game_3654B0). */
s32 func_0036AA20(UnkBoardView *board, s32 tile, s32 side);
}

#endif
