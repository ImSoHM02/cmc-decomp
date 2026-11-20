#ifndef GAME_BOARD_H
#define GAME_BOARD_H

#include "common.h"
#include "alchemy/igObject.h"
#include "game/actor.h"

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
typedef struct BoardCell {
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
    /* 0x0F: padding, not copied with the cell (board_grid_resize) */
} BoardCell;

/* One grid size: the shown cells are a copy kept at `cells`. */
typedef struct BoardGrid {
    /* 0x00 */ u8 w;
    /* 0x01 */ u8 h;
    /* 0x02 */ char pad02[2];
    /* 0x04 */ BoardCell *cells;
} BoardGrid;

typedef struct BoardView {
    /* 0x000 */ u32 flags;
    /* 0x004 */ BoardGrid *grids[8];
    /* 0x024 */ s32 gridIndex;
    /* 0x028 */ u8 unk28[8];
    /* 0x030 */ BoardCell *cells;
    /* 0x034 */ char pad34[0x11];
    /* 0x045 */ u8 cameraMode; /* the camera state camera_set_state applies (11, 12, 13: game_2BB7A0) */
    /* 0x046 */ char pad46[0x12];
    /* 0x058 */ igRef<igObject> ref58;
    /* 0x05C */ igRef<igObject> ref5C;
    /* 0x060 */ igRef<igObject> ref60;
    /* 0x064 */ igRef<igObject> ref64;
    /* 0x068 */ igRef<igObject> ref68;
    /* 0x06C */ char pad6C[0x18];
    /* 0x084 */ igRef<igGroup> group84; /* the board's geometry group, one geometry per cell (board_cell_geometry_update) */
    /* 0x088 */ char pad88[0x30];
    /* 0x0B8 */ igRef<igObject> refB8;
    /* 0x0BC */ igRef<igObject> refBC;
    /* 0x0C0 */ igRef<igObject> refC0;
    /* 0x0C4 */ char padC4[4];
    /* 0x0C8 */ s32 unkC8;
    /* 0x0CC */ IntList listCC; /* stage entry ids by kind (intlist_get) */
    /* 0x0D4 */ char padD4[0xC];
    /* 0x0E0 */ s32 *entrySlots; /* stage entry slot per index, -1 when none (script_op_4243C0_61) */
    /* 0x0E4 */ char padE4[0x10];
    /* 0x0F4 */ f32 unkF4;

    /* World height of the cell under pos: board_cell_height_at's step count times 1.25. */
    inline f32 worldHeight(const UnkWorldPos &pos);
    /* The cell under pos (board_cell_index_at). */
    inline BoardCell *cellAt(const UnkWorldPos &pos);
} BoardView;

/* Tile definitions: g_tile_defs[(id & 0xFF) + g_tile_set_first[id >> 8]]; a cell's id names its tile set
 * in the high byte and the tile in the low byte. */
typedef struct TileDef {
    /* 0x00 */ u16 solid : 1;
    /* 0x00 */ u16 bit1 : 1;
    /* 0x00 */ u16 bit2 : 1;
    /* 0x00 */ u16 bit3 : 1;
    /* 0x00 */ u16 bit4 : 1;
    /* 0x00 */ u16 kind : 4;
    /* 0x01 */ u16 sub : 4;
    /* 0x02 */ u16 unk02;
} TileDef;

extern "C" {
extern BoardView *g_board;
extern u16 g_tile_set_first[];
extern TileDef g_tile_defs[];
extern u8 g_tile_side_value[][8];
extern s8 g_cell_bonus[][8];
extern u8 g_tile_side_bonus[][8];
extern s8 g_side_bonus[];
/* The bonus of tile type `tile` (g_tile_side_bonus) for side `side` plus g_side_bonus[side],
 * kept at 0 or above; 0 when the tile gives none. The board is unused (game_3654B0). */
s32 board_tile_side_bonus(BoardView *board, s32 tile, s32 side);
/* The index of the board cell under pos (game_2BFB00). */
s32 board_cell_index_at(BoardView *board, UnkWorldPos pos);
/* The height step of the board cell under pos (game_2BFB00). */
s8 board_cell_height_at(BoardView *board, UnkWorldPos pos);
}

inline f32 BoardView::worldHeight(const UnkWorldPos &pos) { return 1.25f * board_cell_height_at(this, pos); }
inline BoardCell *BoardView::cellAt(const UnkWorldPos &pos) { return &cells[board_cell_index_at(this, pos)]; }

#endif
