#ifndef GAME_HITAREA_H
#define GAME_HITAREA_H

#include "common.h"

/* A board area of the list g_hit_areas (0x18 bytes, hit_area_build in game_39B9F0): a rectangle
 * of cells, a value and its maximum (script_op_hit_area_jump_value in game_3AC190 compares
 * value * 100 / maxValue; hit_area_load_actor gives them to a stand-in actor as hit points) and the script
 * script_op_panel_call runs. Used by game_39B9F0 (build, delete, list) and game_3AC190 (the
 * script opcodes). */
typedef struct HitArea {
    /* 0x00 */ u8 id;
    /* 0x01 */ u8 entrySlot; /* index into g_board's entrySlots: the area's stage entry */
    /* 0x02 */ u8 unk02;
    /* 0x03 */ char pad03;
    /* 0x04 */ u16 value;
    /* 0x06 */ u16 maxValue;
    /* 0x08 */ char pad08[4];
    /* 0x0C */ u8 *script;
    /* 0x10 */ u8 left; /* the cell rectangle, inclusive (byte_rect_contains) */
    /* 0x11 */ u8 top;
    /* 0x12 */ u8 right;
    /* 0x13 */ u8 bottom;
    /* 0x14 */ u16 cellId; /* given to the rectangle's cells when the area is deleted */
    /* 0x16 */ u8 cellHeight; /* their height then, unless negative */
    /* 0x17 */ char pad17;
} HitArea;

/* The 0x108-byte list of board areas at g_hit_areas, created by script_op_hit_areas_init: 64
 * slots, the count and the current area. */
typedef struct HitAreaList {
    /* 0x000 */ HitArea *items[64];
    /* 0x100 */ s32 count;
    /* 0x104 */ s32 current; /* the area the cursor is on (board_cursor_hit_test) or the script picked */
} HitAreaList;

/* The 0x32-byte hit grid at g_hit_grid (script_op_hit_area_set in game_3A63C0 allocates it and
 * builds it with hit_area_init; it is not an item of g_hit_areas): a rectangle, two halfwords, a
 * six-by-six grid of cell flags (hit_grid_cell_highlight toggles them; the cells' ids are the table
 * D_00424390) and the result of the last hit_grid_test_point. script_op_hit_area_set_value stores
 * values[n] for a script byte n, so n from 2 on would land in the cells. */
typedef struct HitGrid {
    /* 0x00 */ s16 left;
    /* 0x02 */ s16 right;
    /* 0x04 */ s16 top;
    /* 0x06 */ s16 bottom;
    /* 0x08 */ u16 values[2]; /* both set to hit_area_init's count */
    /* 0x0C */ u8 cells[0x24];
    /* 0x30 */ u8 hit; /* set when the last tested point was strictly inside the rectangle */
} HitGrid;

#ifdef __cplusplus
extern "C" {
#endif

extern HitAreaList *g_hit_areas;
extern HitGrid *g_hit_grid;
HitGrid *hit_area_init(HitGrid *area, s16 left, s16 top, s16 right, s16 bottom, u16 count);
HitAreaList *hit_area_list_clear(HitAreaList *list);
void hit_area_load_actor(HitArea *area);
void hit_area_store_actor(HitArea *area);
void hit_grid_test_point(HitGrid *area, s32 x, s32 y);

#ifdef __cplusplus
}
#endif

#endif
