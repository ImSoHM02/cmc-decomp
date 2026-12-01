#include "common.h"
#include <string.h>
#include "game/battle.h"
#include "game/board.h"
#include "game/stage.h"
#include "game/camera.h"

/* The board's cells and tiles: tile bits and kinds, the per-side cell values and their timers, the
 * highlight and debug-editor geometry built over flagged cells, the board actors' ground objects; then the
 * camera's animation entries (g_cam_anims) and their state handler (docs/game-engine.md, "The board").
 * Compiled as C++, so the func_XXXXXXXX names are declared extern "C" below. */

/* The tile number of a cell id: the high byte picks a tile set, the low byte a tile in it. */
static inline s32 tileIndex(s32 id) {
    return (id & 0xFF) + g_tile_set_first[(id >> 8) & 0xFF];
}

/* A clip's animation view: clips[n]'s word 0, its list at 0x1C and that list's array at 0x10. */
typedef struct UnkClipAnimList {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ s32 count;
    /* 0x0C */ char pad0C[4];
    /* 0x10 */ s32 *anims;
} UnkClipAnimList;
typedef struct UnkClipAnim {
    /* 0x00 */ char pad00[0x1C];
    /* 0x1C */ UnkClipAnimList *list;
} UnkClipAnim;

extern "C" {
extern void *g_scene;

void ig_object_release(igObject *object);
void scene_attrset_add_node(void *scene, s32 kind, igObject *object);
void scene_attrset_remove_node(void *scene, s32 kind, igObject *object);

void func_003654B0(void);
void func_003654C0(void);
igRef<igObject> board_make_border(void);
s32 func_00366360(BoardCell cell);
s32 board_cell_is_solid(BoardCell cell);
s32 board_cell_world_height(BoardCell *cells, s32 x, s32 y);
s32 board_edit_overlays_rebuild(Board *board, s32 texId);
igRef<igObject> board_tile_bit3_outlines_build(Board *board, s32 a, s32 b, f32 c);
s32 board_cells_rect_set_flags(Board *board, s32 from, s32 to, s32 bits, s32 set);
s32 board_marked_cells_raise(Board *board, s32 amount);
s32 board_flagged_cells_show(Board *board, s32 texId);
void board_border_show(Board *board);
void board_border_hide(Board *board);
s32 board_marked_cells_set_id(void *self, s16 id);
void board_sort_cells_by_height(Board *board, u16 *list, s32 count);
void board_quad_color_none(BoardColor *c);
void board_quad_color_green(BoardColor *c);
void board_quad_color_green2(BoardColor *c);
void board_quad_color_blue(BoardColor *c);
void board_quad_color_dark_green(BoardColor *c);
void board_quad_color_grey(BoardColor *c);
igRef<igObject> board_flagged_cells_build(Board *board, s32 mask, s32 unused, s32 texId, s32 blendFlags, f32 heightOffset);
s32 board_cell_tile_at(Board *board, s32 x, s32 y);
s32 board_cell_solid_at(Board *board, s32 x, s32 y);
s32 func_0036A640(Board *board, s32 x, s32 y);
s32 func_0036A670(Board *board, s32 x, s32 y);
s32 board_cell_side_value(Board *board, s32 index, s32 side);
void board_cell_side_value_add(Board *board, s32 index, s32 side, s8 amount);
s32 board_cell_side_value_at(Board *board, s32 x, s32 y, s32 side);
void board_cell_side_value_add_at(Board *board, s32 x, s32 y, s32 side, s8 amount);
s32 func_0036AA70(void *self, s32 side);
s32 board_tile_solid(void *self, s32 id);
s32 func_0036BEC0(void *self, s32 id);
s32 func_0036BF10(void *self, s32 id);
s32 func_0036BF60(void *self, s32 id);
s32 func_0036BFB0(void *self, s32 id);
s32 board_tile_kind(void *self, s32 id);
s32 board_cell_kind(void *self, s32 index);
s32 board_cell_kind_at(void *self, s32 x, s32 y);
s32 func_0036C130(void *self, s32 id);
s32 func_0036C180(void *self, s32 id);
void cam_anims_reset(void);
s32 cam_anim_is_done(void);
void cam_anim_set_flags(u32 value, s32 mode);
void func_0036D0E0(void);


s32 board_actors_update_shadows(void);
s32 board_highlight_build(void); s32 board_move_highlight_build(void); s32 board_attack_highlight_build(void); s32 board_cell_geometry_update(void);
s32 board_timer_step(void); s32 board_cell_effect_start(void);
s32 cam_anim_load_clips(s32 index, s32 owner, u8 *list, s32 entry); s32 cam_anim_base_matrix(CamNode *node, igMatrix44f *m);
s32 camera_state_anim(CamNode *node);

extern s64 D_004933A8;
extern u8 D_00416570[];
extern u8 D_00416579[];
extern u8 D_0041658A[];
extern igObject *_Meta__11igTransform;
void board_digit_uv(f32 *uv, s32 value, s32 tens);
void board_hex_digit_uv(f32 *uv, s32 value, s32 which);
s32 cam_anim_set_clip(s32 index, s32 clipIndex, s32 set, s32 unused);
s32 cam_anim_clear_clips(s32 index);
void cam_anim_set_end(f32 seconds);
void cam_anim_step(CamNode *node);
s32 cam_anim_play(s32 index, s64 speed, u32 flags);
s32 cam_anim_start(s32 index);
s32 clip_tick(Clip *clip, s32);
s32 stage_start_clip_data(Stage *stage, s32 owner, u32 flags, void *data, s32 size);
void camera_set_state(s32 a, s32 b);
s32 camera_nodes_find(CamNodes *slots, CamNode *node);
s32 func_00213E80(s32 anim);
igNode *node_descend_first_of_type(s32 object, igObject *meta);
long node_tree_anim_duration(igNode *node, long depth);

}

/* Empty (script_op_415540_10's handler body). */
void func_003654B0(void) {
}

/* Empty (script_op_415540_11's handler body). */
void func_003654C0(void) {
}

/* Makes the flat border around the current grid that the board keeps at ref5C and returns its
 * attribute set: a new igAttrSet with a blend function (flag 0x20000000), the texture, lighting and
 * depth states set to 0 and an igGeometry of four quads (vtxwriter_put_quad, 16 vertices), all in the
 * board's colour at 0x50. The quads lie at height 5 and reach 300 units out from each edge of the
 * w x h grid (cells 10 units wide), their ends slanted so they meet at the corners. */
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", board_make_border);

/* For each of the 32 used board actors (g_board_actors) with a second stage entry (actor +0x204), puts that entry
 * at the actor, 0.2 above the cell under it (1.25 per height step); hides it on the board marker's cell and over
 * cells whose tile kind is set, and passes entry_chain_set_alpha a value that falls as the actor rises above the cell.
 * Most likely the actors' drop shadows; the entry's role is not confirmed in game. */
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", board_actors_update_shadows);

/* Returns 1 when the tile of `cell` has TileDef bit 3 (func_0036BF60). */
s32 func_00366360(BoardCell cell) {
    return func_0036BF60(g_board, cell.id) != 0;
}

/* Returns 1 when the tile of `cell` is solid (board_tile_solid above 0); script_op_board_fill_cells
 * uses it with func_00366360. */
s32 board_cell_is_solid(BoardCell cell) {
    return board_tile_solid(g_board, cell.id) > 0;
}

/* Returns the world height of cell (x, y) of `cells`: 1.25 per height step, as an integer. */
s32 board_cell_world_height(BoardCell *cells, s32 x, s32 y) {
    return (s32)(1.25f * (f32)cells[x + y * g_board->grids[g_board->gridIndex]->w].height);
}

/* Removes the board's kind 8 scene references (0x58, 0xB8, 0x60, 0x68, 0x64); unless `texId` is negative, rebuilds
 * 0x60, 0x68 and 0x58 from the cells flagged 0x1000, 0x2000 and 0x8000 (board_flagged_cells_build) and 0x64 from
 * board_tile_bit3_outlines_build, and adds them to g_scene. Used by the debug board editor (script_op_edit_cell_heights). Returns 0. */
s32 board_edit_overlays_rebuild(Board *board, s32 texId) {
    if (board->ref58 != NULL) {
        scene_attrset_remove_node(g_scene, 8, board->ref58);
        board->ref58 = NULL;
    }
    if (board->attackRangeHighlight != NULL) {
        scene_attrset_remove_node(g_scene, 8, board->attackRangeHighlight);
        board->attackRangeHighlight = NULL;
    }
    if (board->ref60 != NULL) {
        scene_attrset_remove_node(g_scene, 8, board->ref60);
        board->ref60 = NULL;
    }
    if (board->ref68 != NULL) {
        scene_attrset_remove_node(g_scene, 8, board->ref68);
        board->ref68 = NULL;
    }
    if (board->ref64 != NULL) {
        scene_attrset_remove_node(g_scene, 8, g_board->ref64);
        board->ref64 = NULL;
    }
    if (texId < 0) {
        return 0;
    }
    board->ref60 = board_flagged_cells_build(g_board, 0x1000, 0, -1, 0x20000000, 0.1f);
    board->ref68 = board_flagged_cells_build(g_board, 0x2000, 0, -1, 0x20000000, 0.1f);
    board->ref64 = board_tile_bit3_outlines_build(g_board, 0, 0x40000000, 0.1f);
    board->ref58 = board_flagged_cells_build(g_board, 0x8000, 0, texId, 0x40000000, 0.1f);
    scene_attrset_add_node(g_scene, 8, board->ref60);
    scene_attrset_add_node(g_scene, 8, board->ref68);
    scene_attrset_add_node(g_scene, 8, board->ref64);
    scene_attrset_add_node(g_scene, 8, board->ref58);
    return 0;
}

#ifdef NON_MATCHING
/* Sets `bits` in the flags of every cell of the rectangle between cell indices `from` and `to`, or with `set` 0
 * ANDs the flags with `bits` (the caller passes the mask to keep). Returns 0. */
s32 board_cells_rect_set_flags(Board *board, s32 from, s32 to, s32 bits, s32 set) {
    s32 w = board->grids[board->gridIndex]->w;
    s32 col0 = from % w;
    s32 col1 = to % w;
    s32 row0 = from / w;
    s32 row1 = to / w;
    s32 x0, x1, y0, y1;
    s32 x, y;

    if (col0 >= col1) {
        x0 = col1;
        x1 = col0;
    } else {
        x0 = col0;
        x1 = col1;
    }
    if (row0 < row1) {
        y0 = row0;
        y1 = row1;
    } else {
        y0 = row1;
        y1 = row0;
    }
    for (y = y0; y <= y1; y++) {
        for (x = x0; x <= x1; x++) {
            BoardCell *cell = &board->cells[x + y * board->grids[board->gridIndex]->w];

            if (set != 0) {
                cell->flags |= bits;
            } else {
                cell->flags &= bits;
            }
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", board_cells_rect_set_flags);
#endif

#ifdef NON_MATCHING
/* Raises every cell flagged 0x2000 by `amount`, kept within -99..99, and copies it to the shown grid. Returns 0. */
s32 board_marked_cells_raise(Board *board, s32 amount) {
    BoardCell *cell = board->cells;
    BoardGrid *grid = board->grids[board->gridIndex];
    s32 count = grid->w * grid->h;
    BoardCell *shown = grid->cells;
    s32 i;

    for (i = 0; i < count; i++) {
        if (cell->flags & 0x2000) {
            cell->height += amount;
            if (cell->height >= 100) {
                cell->height = 99;
            } else if (cell->height < -99) {
                cell->height = -99;
            }
            shown->id = cell->id;
            shown->flags = cell->flags;
            shown->threatCount = cell->threatCount;
            shown->threatActor = cell->threatActor;
            shown->threatDamage = cell->threatDamage;
            shown->unk08 = cell->unk08;
            shown->unk0A = cell->unk0A;
            shown->height = cell->height;
            shown->unk0D = cell->unk0D;
            shown->bits = cell->bits;
        }
        cell++;
        shown++;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", board_marked_cells_raise);
#endif

/* Swaps the board's kind 9 reference at 0x58 for a new one from the cells flagged 0x4000 (board_flagged_cells_build), or only
 * removes it (and 0xB8) when `texId` is -1. Returns 0. The cell id editor (script_op_edit_cell_ids)
 * shows and hides its marked-cell overlay with it. */
s32 board_flagged_cells_show(Board *board, s32 texId) {
    if (board->ref58 != NULL) {
        scene_attrset_remove_node(g_scene, 9, board->ref58);
        board->ref58 = NULL;
    }
    if (board->attackRangeHighlight != NULL) {
        scene_attrset_remove_node(g_scene, 9, board->attackRangeHighlight);
        board->attackRangeHighlight = NULL;
    }
    if (texId == -1) {
        return 0;
    }
    board->ref58 = board_flagged_cells_build(g_board, 0x4000, 0, texId, 0x40000000, 0.2f);
    scene_attrset_add_node(g_scene, 9, board->ref58);
    return 0;
}

/* Replaces the board's kind 10 scene reference at 0x5C with a new one from board_make_border. */
void board_border_show(Board *board) {
    if (board->ref5C != NULL) {
        scene_attrset_remove_node(g_scene, 10, board->ref5C);
        board->ref5C = NULL;
    }
    board->ref5C = board_make_border();
    scene_attrset_add_node(g_scene, 10, board->ref5C);
}

/* Removes the board's kind 10 scene reference at 0x5C. */
void board_border_hide(Board *board) {
    if (board->ref5C != NULL) {
        scene_attrset_remove_node(g_scene, 10, board->ref5C);
        board->ref5C = NULL;
    }
}

#ifdef NON_MATCHING
/* Gives every cell flagged 0x2000 the id `id`, in the board and in the shown grid. Returns 0. */
s32 board_marked_cells_set_id(void *self, s16 id) {
    BoardCell *cell = g_board->cells;
    BoardGrid *grid = g_board->grids[g_board->gridIndex];
    s32 count = grid->w * grid->h;
    BoardCell *shown = grid->cells;
    s32 i;

    for (i = 0; i < count; i++) {
        if (cell->flags & 0x2000) {
            cell->id = id;
            shown->id = id;
        }
        cell++;
        shown++;
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", board_marked_cells_set_id);
#endif

#ifdef NON_MATCHING
/* Bubble sort of a list of cell indices by the cells' heights, lowest first. */
void board_sort_cells_by_height(Board *board, u16 *list, s32 count) {
    s32 pass, i, last;

    last = count - 1;
    for (pass = count - 1; pass > 0; pass--) {
        s32 swapped = 0;

        for (i = 0; i < last; i++) {
            u16 *pair = &list[i];
            u16 a = pair[0];
            u16 b = pair[1];

            if (board->cells[b].height < board->cells[a].height) {
                pair[0] = b;
                pair[1] = a;
                swapped = i + 1;
            }
        }
        last = swapped;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", board_sort_cells_by_height);
#endif

/* Fills four vertex colours with 0 (no colour). */
void board_quad_color_none(BoardColor *c) {
    c[0].r = 0;
    c[0].g = 0;
    c[0].b = 0;
    c[0].a = 0;
    c[1].r = 0;
    c[1].g = 0;
    c[1].b = 0;
    c[1].a = 0;
    c[2].r = 0;
    c[2].g = 0;
    c[2].b = 0;
    c[2].a = 0;
    c[3].r = 0;
    c[3].g = 0;
    c[3].b = 0;
    c[3].a = 0;
}

/* Fills four vertex colours with green (0, 0xF0, 0x40, alpha 0x80). */
void board_quad_color_green(BoardColor *c) {
    c[0].r = 0;
    c[0].g = 0xF0;
    c[0].b = 0x40;
    c[0].a = 0x80;
    c[1].r = 0;
    c[1].g = 0xF0;
    c[1].b = 0x40;
    c[1].a = 0x80;
    c[2].r = 0;
    c[2].g = 0xF0;
    c[2].b = 0x40;
    c[2].a = 0x80;
    c[3].r = 0;
    c[3].g = 0xF0;
    c[3].b = 0x40;
    c[3].a = 0x80;
}

/* Fills four vertex colours with green (0, 0xF0, 0x40, alpha 0x80), the same as board_quad_color_green. */
void board_quad_color_green2(BoardColor *c) {
    c[0].r = 0;
    c[0].g = 0xF0;
    c[0].b = 0x40;
    c[0].a = 0x80;
    c[1].r = 0;
    c[1].g = 0xF0;
    c[1].b = 0x40;
    c[1].a = 0x80;
    c[2].r = 0;
    c[2].g = 0xF0;
    c[2].b = 0x40;
    c[2].a = 0x80;
    c[3].r = 0;
    c[3].g = 0xF0;
    c[3].b = 0x40;
    c[3].a = 0x80;
}

/* Fills four vertex colours with blue (0, 0x40, 0xF0, alpha 0x40). */
void board_quad_color_blue(BoardColor *c) {
    c[0].r = 0;
    c[0].g = 0x40;
    c[0].b = 0xF0;
    c[0].a = 0x40;
    c[1].r = 0;
    c[1].g = 0x40;
    c[1].b = 0xF0;
    c[1].a = 0x40;
    c[2].r = 0;
    c[2].g = 0x40;
    c[2].b = 0xF0;
    c[2].a = 0x40;
    c[3].r = 0;
    c[3].g = 0x40;
    c[3].b = 0xF0;
    c[3].a = 0x40;
}

/* Fills four vertex colours with dark green (0, 0x60, 0, alpha 0x40). */
void board_quad_color_dark_green(BoardColor *c) {
    c[0].r = 0;
    c[0].g = 0x60;
    c[0].b = 0;
    c[0].a = 0x40;
    c[1].r = 0;
    c[1].g = 0x60;
    c[1].b = 0;
    c[1].a = 0x40;
    c[2].r = 0;
    c[2].g = 0x60;
    c[2].b = 0;
    c[2].a = 0x40;
    c[3].r = 0;
    c[3].g = 0x60;
    c[3].b = 0;
    c[3].a = 0x40;
}

/* Fills four vertex colours with grey (0x60, 0x60, 0x60, alpha 0x20). */
void board_quad_color_grey(BoardColor *c) {
    c[0].r = 0x60;
    c[0].g = 0x60;
    c[0].b = 0x60;
    c[0].a = 0x20;
    c[1].r = 0x60;
    c[1].g = 0x60;
    c[1].b = 0x60;
    c[1].a = 0x20;
    c[2].r = 0x60;
    c[2].g = 0x60;
    c[2].b = 0x60;
    c[2].a = 0x20;
    c[3].r = 0x60;
    c[3].g = 0x60;
    c[3].b = 0x60;
    c[3].a = 0x20;
}

#ifdef NON_MATCHING
/* Writes the four texture coordinates of one decimal digit of `value` (the tens with `tens` set, else the units)
 * in a 128-pixel-wide digit texture: 13-pixel cells, 0-8 on the first row and 9 on the second, widths from D_00416570. */
void board_digit_uv(f32 *uv, s32 value, s32 tens) {
    f32 digit;

    if (value < 0) {
        value = -value;
    }
    if (tens != 0) {
        digit = value / 10;
    } else {
        digit = value % 10;
    }
    if (digit < 9.0f) {
        u32 width = D_00416570[(s32)digit];
        f32 left = 13.0f * digit;
        f32 right = (left + width) / 128.0f;

        left = left / 128.0f;
        uv[0] = left;
        uv[1] = 0.0f;
        uv[2] = right;
        uv[3] = 0.0f;
        uv[4] = left;
        uv[5] = 0.21875f;
        uv[6] = right;
        uv[7] = 0.21875f;
    } else {
        f32 index = digit - 9.0f;
        u32 width = D_00416579[(s32)index];
        f32 left = 13.0f * index;
        f32 right = (left + width) / 128.0f;

        left = left / 128.0f;
        uv[0] = left;
        uv[1] = 0.21875f;
        uv[2] = right;
        uv[3] = 0.21875f;
        uv[4] = left;
        uv[5] = 0.4375f;
        uv[6] = right;
        uv[7] = 0.4375f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", board_digit_uv);
#endif

#ifdef NON_MATCHING
/* Writes the four texture coordinates of hex digit `which` (0 the highest of four) of `value` in the same digit
 * texture as board_digit_uv: 0-8 on the first row, 9-F on the second. */
void board_hex_digit_uv(f32 *uv, s32 value, s32 which) {
    which &= 0xFF;
    if (which == 0) {
        value = (value >> 12) & 0xF;
    } else if (which == 1) {
        value = (value >> 8) & 0xF;
    } else if (which == 2) {
        value = (value >> 4) & 0xF;
    } else if (which == 3) {
        value &= 0xF;
    }
    if (value >= 9) {
        s32 index = value - 9;
        s32 x = index * 13;
        f32 left = (f32)x / 128.0f;
        f32 right;

        if (index > 0) {
            right = (f32)(D_0041658A[index] + x) / 128.0f;
        } else {
            right = (f32)(D_00416579[index] + x) / 128.0f;
        }
        uv[0] = left;
        uv[1] = 0.21875f;
        uv[2] = right;
        uv[3] = 0.21875f;
        uv[4] = left;
        uv[5] = 0.4375f;
        uv[6] = right;
        uv[7] = 0.4375f;
    } else {
        s32 x = value * 13;
        f32 left = (f32)x / 128.0f;
        f32 right = (f32)(D_00416570[value] + x) / 128.0f;

        uv[0] = left;
        uv[1] = 0.0f;
        uv[2] = right;
        uv[3] = 0.0f;
        uv[4] = left;
        uv[5] = 0.21875f;
        uv[6] = right;
        uv[7] = 0.21875f;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", board_hex_digit_uv);
#endif

/* Builds a board highlight from the cells whose flags match (vertex colours from board_quad_color_none-board_quad_color_dark_green)
 * and returns it; board_highlight_rebuild and board_highlight_show hand it to g_scene. */
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", board_highlight_build);

/* Builds the move-range highlight (refC0) from the board's template model at refC4 and returns a new
 * igAttrSet holding it; every caller passes (board, 1, 0, -1, 0x20000000, 0.1): the flag mask, two
 * values, the blend mode flags and the height offset. The set gets a blend function from the mode
 * flags (attrlist_add_blend_function), texture state 0, a texture bind and lighting state 0; of the
 * template's attributes one kind gets the -1 at 0x24 and the other is switched on with the
 * D_004419E0 pair the flags' bits 29-30 pick (off when they are clear); which of igTextureAttr and
 * igBlendStateAttr is which, and what the 0 is for, is not read.
 * Then each igGeometry child of the template is put on the cell under its bounding box centre
 * (func_001D9970): its vertices' y becomes the cell's height * 1.25 + offset and its four vertex
 * colours follow the cell's flags & mask: 0x10 orange, 1 light blue, 0x80 and 0x40 yellow (alpha
 * 0x50 and 0x30), 0x20, 0x2000, 0x4000/0xC000 and the rest through board_quad_color_* (alpha 0x40).
 * board_attack_highlight_build is the same code over the template at refBC. Callers: board_update,
 * board_move_range_show, script_op_list_actor_load_card. */
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", board_move_highlight_build);

/* Builds the attack-range highlight the way board_move_highlight_build builds the move-range one;
 * the only difference is the template model, the board's refBC instead of refC4. Every caller
 * (board_update, script_op_board_new_ref, script_op_list_actor_load_card) passes mask 0x10, the
 * attack-range cell flag, and 0.1 or 0.15, and stores the result at board refB8. */
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", board_attack_highlight_build);

/* Builds a geometry of quads over the cells whose flags have `a`, sorted by height (board_sort_cells_by_height), with digit
 * texture coordinates from board_digit_uv/board_hex_digit_uv, and returns it (the debug editor's overlays). */
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", board_flagged_cells_build);

/* Updates the board's per-cell geometry (group84): each vertex at 1.25 times the cell height, coloured white with
 * alpha 0x80 where func_00366360 holds for the cell or game flag 0x42D is set. */
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", board_cell_geometry_update);

/* Builds a geometry over the cells whose tile has TileDef bit 3 (func_0036BF60) and returns it.
 * - Counts those cells of the current grid, or every cell while game flag 0x42D is set.
 * - Makes an igGeometry with an attribute list (blend, texture and lighting states) and, per cell,
 *   a grey (0x80808080) strip of five points round its 10 x 10 square at 1.25 times its height
 *   plus the offset argument; board_edit_overlays_rebuild adds it as the editor overlay 0x64. */
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", board_tile_bit3_outlines_build);

/* Returns the tile number of cell (x, y). */
s32 board_cell_tile_at(Board *board, s32 x, s32 y) {
    return tileIndex(board->cells[x + y * board->grids[board->gridIndex]->w].id);
}

/* Returns board_tile_solid (the tile's solid bit) for cell (x, y). */
s32 board_cell_solid_at(Board *board, s32 x, s32 y) {
    return board_tile_solid(board, board->cells[x + y * board->grids[board->gridIndex]->w].id);
}

/* Returns func_0036BFB0 (TileDef bit 4) for cell (x, y). */
s32 func_0036A640(Board *board, s32 x, s32 y) {
    return func_0036BFB0(board, board->cells[x + y * board->grids[board->gridIndex]->w].id);
}

/* Returns func_0036BF60 (TileDef bit 3) for cell (x, y). */
s32 func_0036A670(Board *board, s32 x, s32 y) {
    return func_0036BF60(board, board->cells[x + y * board->grids[board->gridIndex]->w].id);
}

#ifdef NON_MATCHING
/* Returns the value of cell `index` for side `side`: the tile's g_tile_side_value entry plus the cell's g_cell_bonus. */
s32 board_cell_side_value(Board *board, s32 index, s32 side) {
    s32 id = board->cells[index].id;
    s32 bonus = g_cell_bonus[index][side];

    return bonus + g_tile_side_value[tileIndex(id)][side];
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", board_cell_side_value);
#endif

#ifdef NON_MATCHING
/* Adds `amount` to cell `index`'s g_cell_bonus for `side`, keeping the cell's value (board_cell_side_value) within 0..100. */
void board_cell_side_value_add(Board *board, s32 index, s32 side, s8 amount) {
    s8 *bonus = &g_cell_bonus[index][side];
    s32 id = board->cells[index].id;
    s32 sum = *bonus + g_tile_side_value[tileIndex(id)][side] + amount;

    if (sum > 100) {
        *bonus = 100 - g_tile_side_value[tileIndex(id)][side];
    } else if (sum >= 0) {
        *bonus += amount;
    } else {
        *bonus = -g_tile_side_value[tileIndex(id)][side];
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", board_cell_side_value_add);
#endif

#ifdef NON_MATCHING
/* Returns the value of cell (x, y) for `side`, as board_cell_side_value. */
s32 board_cell_side_value_at(Board *board, s32 x, s32 y, s32 side) {
    s32 index = x + y * board->grids[board->gridIndex]->w;

    return g_cell_bonus[index][side] + g_tile_side_value[tileIndex(board->cells[index].id)][side];
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", board_cell_side_value_at);
#endif

#ifdef NON_MATCHING
/* Adds `amount` to the g_cell_bonus of cell (x, y) for `side`, as board_cell_side_value_add. */
void board_cell_side_value_add_at(Board *board, s32 x, s32 y, s32 side, s8 amount) {
    s32 index = x + y * board->grids[board->gridIndex]->w;
    s8 *bonus = &g_cell_bonus[index][side];
    s32 sum = *bonus + g_tile_side_value[tileIndex(board->cells[index].id)][side] + amount;

    if (sum > 100) {
        *bonus = 100 - g_tile_side_value[tileIndex(board->cells[index].id)][side];
    } else if (sum >= 0) {
        *bonus += amount;
    } else {
        *bonus = -g_tile_side_value[tileIndex(board->cells[index].id)][side];
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", board_cell_side_value_add_at);
#endif

s32 board_tile_side_bonus(Board *board, s32 tile, s32 side) {
    s32 base = g_tile_side_bonus[tile][side];
    s32 value;

    if (base == 0) {
        return 0;
    }
    value = g_side_bonus[side] + base;
    if (value < 0) {
        return 0;
    }
    return value;
}

/* Returns the bonus of the tile number kept at g_battle_state +0x14E for `side`, as board_tile_side_bonus (0 for none,
 * kept at 0 or above). */
s32 func_0036AA70(void *self, s32 side) {
    s32 base = g_tile_side_bonus[g_battle_state.vars.unk14E][side];
    s32 value;

    if (base == 0) {
        return 0;
    }
    value = g_side_bonus[side] + base;
    if (value < 0) {
        value = 0;
    }
    return value;
}

/* Applies one step of a board timer (script_op_board_timers_step calls it while the timer's count is above 1): it changes
 * cell values through board_cell_side_value_add/board_cell_side_value_add_at and can set an actor's card (actor_set_card). Details not read yet. */
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", board_timer_step);

/* Returns the solid bit of the tile of cell id `id`. */
s32 board_tile_solid(void *self, s32 id) {
    return g_tile_defs[tileIndex(id)].solid;
}

/* Returns TileDef bit 1 of the tile of `id` (lets an AI step pass, ai_add_walk_moves). */
s32 func_0036BEC0(void *self, s32 id) {
    return g_tile_defs[tileIndex(id)].bit1;
}

/* Returns TileDef bit 2 of the tile of `id` (lets an AI step with flag 0x80 pass). */
s32 func_0036BF10(void *self, s32 id) {
    return g_tile_defs[tileIndex(id)].bit2;
}

/* Returns TileDef bit 3 of the tile of `id`. */
s32 func_0036BF60(void *self, s32 id) {
    return g_tile_defs[tileIndex(id)].bit3;
}

/* Returns TileDef bit 4 of the tile of `id`. */
s32 func_0036BFB0(void *self, s32 id) {
    return g_tile_defs[tileIndex(id)].bit4;
}

/* Returns the 4-bit kind of the tile of `id`. */
s32 board_tile_kind(void *self, s32 id) {
    return g_tile_defs[tileIndex(id)].kind;
}

/* Returns the tile kind of g_board's cell `index`. */
s32 board_cell_kind(void *self, s32 index) {
    return g_tile_defs[tileIndex(g_board->cells[index].id)].kind;
}

/* Returns the tile kind of g_board's cell (x, y). */
s32 board_cell_kind_at(void *self, s32 x, s32 y) {
    return g_tile_defs[tileIndex(g_board->cells[x + y * g_board->grids[g_board->gridIndex]->w].id)].kind;
}

/* Returns the 4-bit `sub` field of the tile of `id` (the cell kind 1-4 actor_cell_marker_update acts on). */
s32 func_0036C130(void *self, s32 id) {
    return g_tile_defs[tileIndex(id)].sub;
}

/* Returns the halfword at 2 of the tile of `id`. */
s32 func_0036C180(void *self, s32 id) {
    return g_tile_defs[tileIndex(id)].unk02;
}

/* Starts the effect script_op_board_cell_effect shows at a board cell (`arg1`), with g_camera; returns its state.
 * Not read in detail yet. */
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", board_cell_effect_start);

#ifdef NON_MATCHING
/* Resets all six camera animations: zeroed, every clip slot free (-1), nothing playing. */
void cam_anims_reset(void) {
    s32 i;

    for (i = 0; i < 6; i++) {
        CamAnim *anim = &g_cam_anims[i];

        memset(anim, 0, sizeof(CamAnim));
        memset(anim->clips, 0xFF, sizeof(anim->clips));
        anim->index = -1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", cam_anims_reset);
#endif

#ifdef NON_MATCHING
/* Puts stage clip `clipIndex` with its animation `set` in clip slot `index` of the current node's animation,
 * releasing the clip that held the slot. Returns 0 when the clip is not loaded or the numbers are out of range, else 1. */
s32 cam_anim_set_clip(s32 index, s32 clipIndex, s32 set, s32 unused) {
    Clip *clip = &g_stage->clips[clipIndex];
    u32 flags;
    s32 ready;

    if (index < 0 || index >= 16) {
        return 0;
    }
    flags = clip->flags;
    if (!(flags & 1)) {
        return 0;
    }
    ready = (flags & 2) != 0;
    if (ready) {
        ready = (flags & 0x20) == 0;
    }
    if (!(u8)ready) {
        return 0;
    }
    if (set < 0 || set >= ((UnkClipAnim *)clip->ref00._ptr)->list->count) {
        return 0;
    }
    {
        s64 *slot = &g_cam_anims[g_camera_nodes->current].clips[index];
        s64 old = *slot;

        if (old != -1LL) {
            clip_tick(&g_stage->clips[(s32)(old & 0xFFFFFFFFLL)], 0);
            *slot = -1LL;
        }
        *slot = (u32)clipIndex | (((s64)set & 0xFFFFFFFFLL) << 32);
    }
    clip->wait++;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", cam_anim_set_clip);
#endif

#ifdef NON_MATCHING
/* A little-endian word of a clip list (the list is not word-aligned). */
static inline s32 cam_list_word(u8 *p) {
    return (p[3] << 24) | ((p[2] << 16) | (p[0] | (p[1] << 8)));
}

/* Multi-step (loadState): starts the stage clips of a list (stage_start_clip_data) and returns -1 while one is
 * loading (entry `entry` of the list, or entries 0-15 when it is negative); then puts each clip's animations in the
 * free clip slots of the current node's animation from slot `index` on and returns how many slots it filled (0 for a
 * slot out of 0..15). The list is a table of words, each an offset from its own entry: clip n's data runs from where
 * entry n points to where entry n + 1 points (counted from the end of entry n), and a zero ends the list. The clips'
 * owner words are `owner` with its top byte counting up per clip. */
s32 cam_anim_load_clips(s32 index, s32 owner, u8 *list, s32 entry) {
    CamAnim *anim;
    u8 *start;
    u8 *end;
    s32 slot;
    s32 steps;
    s32 first;
    s32 last;
    s32 group;
    s32 file;
    s32 part;

    anim = &g_cam_anims[g_camera_nodes->current];
    group = (owner >> 16) & 0xFF;
    file = owner & 0xFFFF;
    slot = index;
    part = (owner >> 24) & 0xFF;
    if (entry >= 0) {
        first = entry;
    } else {
        first = 0;
    }
    last = (entry < 0) ? 15 : entry;
    if (index < 0 || index >= 16) {
        return 0;
    }
    while ((s32)(anim->clips[slot] & 0xFFFFFFFFLL) != -1 && slot < 16) {
        slot++;
    }
    steps = 1;
    do {
        switch (anim->loadState) {
        case 0:
            anim->loadCount = 0;
            memset(anim->loadClips, 0xFF, sizeof(anim->loadClips));
            anim->loadState++;
            /* falls through */
        case 1: {
            s32 count = anim->loadCount;
            s32 n = first + count;
            s32 next = 0;

            if (n <= last) {
                u8 *p = list + n * 4;

                start = p + cam_list_word(p);
                next = cam_list_word(p + 4);
                end = p + next + 4;
            }
            if (next == 0) {
                anim->loadState = 3;
            } else if (start == end) {
                anim->loadCount++;
            } else {
                anim->loadClips[anim->loadCount] = stage_start_clip_data(
                    g_stage, (((part + count) << 24) | (group << 16) | file) & 0x7FFFFFFF, 0x4000, start, end - start);
                anim->loadState++;
            }
            steps++;
            break;
        }
        case 2: {
            u32 flags = g_stage->clips[anim->loadClips[anim->loadCount]].flags;
            s32 ready = (flags & 2) != 0;

            if (ready) {
                ready = !(flags & 0x20);
            }
            if (!(u8)ready) {
                return -1;
            }
            steps++;
            anim->loadCount++;
            anim->loadState--;
            break;
        }
        case 3: {
            s32 i;

            for (i = 0; i < 16; i++) {
                s32 *clipNo = &anim->loadClips[i];

                if (*clipNo >= 0) {
                    Clip *clip = &g_stage->clips[*clipNo];
                    s32 set;

                    for (set = 0; set < ((UnkClipAnim *)clip->ref00._ptr)->list->count && slot < 16; set++) {
                        anim->clips[slot] = (u32)*clipNo | (((s64)set & 0xFFFFFFFFLL) << 32);
                        slot++;
                        clip->wait++;
                        while ((s32)(anim->clips[slot] & 0xFFFFFFFFLL) != -1 && slot < 16) {
                            slot++;
                        }
                    }
                    if (set == 0) {
                        clip_tick(clip, 0);
                    }
                }
            }
            anim->loadState = 0;
            return slot - index;
        }
        }
    } while (--steps > 0);
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", cam_anim_load_clips);
#endif

#ifdef NON_MATCHING
/* Frees clip slot `index` of the current node's animation, or all 16 when it is negative, and stops the camera
 * state when the slot was playing. Returns 0 for an index above 15, else 1. */
s32 cam_anim_clear_clips(s32 index) {
    CamAnim *anim = &g_cam_anims[g_camera_nodes->current];
    s32 i;
    s32 last;

    if (index >= 0) {
        i = index;
    } else {
        i = 0;
    }
    last = 15;
    if (index >= 0) {
        last = index;
    }
    if (index >= 16) {
        return 0;
    }
    for (; i <= last; i++) {
        s32 clip = (s32)(anim->clips[i] & 0xFFFFFFFFLL);

        if (clip != -1) {
            clip_tick(&g_stage->clips[clip], 0);
            anim->clips[i] = -1LL;
            if (i == anim->index) {
                camera_set_state(0, 0);
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", cam_anim_clear_clips);
#endif

#ifdef NON_MATCHING
/* Returns 1 when the current node's animation has reached its end (its start when playing backwards) and is not
 * set to chain on (flag 8), else 0. */
s32 cam_anim_is_done(void) {
    CamAnim *anim = &g_cam_anims[g_camera_nodes->current];

    if (anim->flags & 8) {
        return 0;
    }
    if (anim->speed >= 0) {
        if (anim->pos >= anim->end) {
            return 1;
        }
    } else {
        if (anim->pos <= anim->start) {
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", cam_anim_is_done);
#endif

/* Sets (`mode` < 0), adds (> 0) or clears (0) flags of the current node's camera animation. */
void cam_anim_set_flags(u32 value, s32 mode) {
    CamAnim *anim = &g_cam_anims[g_camera_nodes->current];

    if (mode < 0) {
        anim->flags = value;
    } else if (mode > 0) {
        anim->flags |= value;
    } else {
        anim->flags &= ~value;
    }
}

#ifdef NON_MATCHING
/* Sets the end of the current node's playing animation to `seconds` frames (at 60 per second), within its length. */
void cam_anim_set_end(f32 seconds) {
    s64 frames = seconds;
    CamAnim *anim = &g_cam_anims[g_camera_nodes->current];
    s64 end = frames * 1000000000LL / 60;

    if (anim->index < 0 || anim->index >= 16) {
        return;
    }
    if ((s32)(anim->clips[anim->index] & 0xFFFFFFFFLL) == -1) {
        return;
    }
    if (end < 0 || anim->length < end) {
        anim->end = anim->length;
    } else {
        anim->end = end;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", cam_anim_set_end);
#endif

/* Empty. */
void func_0036D0E0(void) {
}

/* Writes to *out the matrix camera_state_anim plays the node's animation against (its g_cam_anims
 * entry by camera_nodes_find).
 * - Rotation (func_001DA4B0): the entry's angles at 0xC0-0xC8, each wrapped into -pi..pi; when the
 *   node names a stage entry (byte 0x2C0, 0xFF none), the yaw at 0xC4 first gains that entry's
 *   heading (its rotation through math_angles_to_direction).
 * - Translation: the entry's offset at 0xB0; with a stage entry, turned by the rotation and added
 *   to the entry's position, or to the midpoint of two entries' positions when byte 0x2C1 names a
 *   second one. */
#ifdef NON_MATCHING
extern "C" {
void func_001DA4B0(igMatrix44f *m, f32 x, f32 y, f32 z);
void func_001DD370(igVec4f *dst, igVec4f *src, igMatrix44f *m);
void math_angles_to_direction(igVec4f *out, igVec4f *angles);
}

/* A data float holding 0.5: the midpoint of two entries multiplies by it. */
extern f32 D_004171A0;

s32 cam_anim_base_matrix(CamNode *node, igMatrix44f *out) {
    CamAnim *anim;
    s32 first;
    u8 second;
    f32 centerX, centerY, centerZ, centerW;
    f32 rotX, rotY, rotZ, rotW;
    f32 pitch;
    f32 yaw;
    f32 roll;
    igVec4f offset;

    anim = NULL;
    if (camera_nodes_find(g_camera_nodes, node) >= 0) {
        anim = camera_nodes_find(g_camera_nodes, node) >= 6 ? NULL : &g_cam_anims[camera_nodes_find(g_camera_nodes, node)];
    }
    igMatrix44f m;
    first = node->unk2C0.indices[0];
    second = node->unk2C0.indices[1];
    if (first != 0xFF) {
        StageEntry **entries = g_stage->entries;
        StageEntry *entry = entries[first];
        centerX = entry->pose.t.pos.x;
        centerY = entry->pose.t.pos.y;
        centerZ = entry->pose.t.pos.z;
        centerW = entry->pose.t.pos.w;
        rotX = entry->pose.t.rot.x;
        rotY = entry->pose.t.rot.y;
        rotZ = entry->pose.t.rot.z;
        rotW = entry->pose.t.rot.w;
        if (second != 0xFF) {
            centerX = (centerX + entries[second]->pose.t.pos.x) * D_004171A0;
            centerY = (centerY + entries[second]->pose.t.pos.y) * D_004171A0;
            centerZ = (centerZ + entries[second]->pose.t.pos.z) * D_004171A0;
            centerW = (centerW + entries[second]->pose.t.pos.w) * D_004171A0;
        }
    }
    pitch = anim->unkC0[0];
    yaw = anim->unkC0[1];
    roll = anim->unkC0[2];
    if (first != 0xFF) {
        igVec4f dir;
        igVec4f angles;
        angles.x = rotX;
        angles.y = rotY;
        angles.z = rotZ;
        angles.w = rotW;
        math_angles_to_direction(&dir, &angles);
        if (dir.x < 0.0f) {
            yaw += (f32)-acos(dir.z);
        } else {
            yaw += (f32)acos(dir.z);
        }
    }
    while (pitch < -3.141592f) {
        pitch += 6.283184f;
    }
    while (pitch > 3.141592f) {
        pitch -= 6.283184f;
    }
    while (yaw < -3.141592f) {
        yaw += 6.283184f;
    }
    while (yaw > 3.141592f) {
        yaw -= 6.283184f;
    }
    while (roll < -3.141592f) {
        roll += 6.283184f;
    }
    while (roll > 3.141592f) {
        roll -= 6.283184f;
    }
    func_001DA4B0(&m, pitch, yaw, roll);
    offset.x = anim->unkB0[0];
    offset.y = anim->unkB0[1];
    offset.z = anim->unkB0[2];
    offset.w = anim->unkBC;
    if (first != 0xFF) {
        func_001DD370(&offset, &offset, &m);
        offset.x += centerX;
        offset.y += centerY;
        offset.z += centerZ;
        offset.w += centerW;
    }
    m.m[3][0] = offset.x;
    m.m[3][1] = offset.y;
    m.m[3][2] = offset.z;
    *out = m;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", cam_anim_base_matrix);
#endif

#ifdef NON_MATCHING
/* Advances `node`'s camera animation by the frame time and speed, looping (flag 1) or stopping at the end or the
 * start; with flag 8 it goes on to the next filled slot. */
void cam_anim_step(CamNode *node) {
    CamAnim *anim;
    s64 limit;
    u32 flags;

    if (camera_nodes_find(g_camera_nodes, node) < 0 || camera_nodes_find(g_camera_nodes, node) >= 6) {
        anim = NULL;
    } else {
        anim = &g_cam_anims[camera_nodes_find(g_camera_nodes, node)];
    }
    if (!(anim->flags & 4)) {
        anim->pos += D_004933A8 * anim->speed / 1000;
    }
    if (anim->speed > 0) {
        limit = anim->end >= anim->length ? anim->length : anim->end;
        if (anim->pos >= limit) {
            if (anim->flags & 1) {
                anim->pos = anim->start + (anim->pos - limit);
            } else {
                anim->pos = limit;
            }
        }
    } else if (anim->speed < 0) {
        limit = anim->start;
        if (limit >= anim->pos) {
            if (anim->flags & 1) {
                anim->pos = anim->end + (anim->pos - limit);
            } else {
                anim->pos = limit;
            }
        }
    }
    flags = anim->flags;
    if ((flags & 8) && !(flags & 1) && anim->pos == limit) {
        if (anim->index < 15 && (s32)(anim->clips[anim->index + 1] & 0xFFFFFFFFLL) != -1) {
            cam_anim_start(anim->index + 1);
            anim->flags |= 8;
        } else {
            anim->flags &= 8;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", cam_anim_step);
#endif

#ifdef NON_MATCHING
/* Plays clip slot `index` of the current node's animation with `speed` and `flags` and makes it the camera's
 * handler (camera_state_anim). Returns 0 when the slot is free, else 1. */
s32 cam_anim_play(s32 index, s64 speed, u32 flags) {
    CamAnim *anim = &g_cam_anims[g_camera_nodes->current];
    u64 packed = anim->clips[index];
    s32 clip = (s32)(packed & 0xFFFFFFFFLL);
    igObject *meta;
    igNode *object;

    if (clip == -1) {
        return 0;
    }
    meta = _Meta__11igTransform;
    object = node_descend_first_of_type(func_00213E80(((UnkClipAnim *)g_stage->clips[clip].ref00._ptr)->list->anims[(s32)((packed >> 32) & 0xFFFFFFFFLL)]), meta);
    anim->flags = flags;
    anim->index = index;
    anim->length = node_tree_anim_duration(object, 0);
    if (speed < 0) {
        anim->pos = anim->length;
    } else {
        anim->pos = 0;
    }
    anim->start = 0;
    anim->end = anim->length;
    anim->speed = speed;
    memset(anim->unkB0, 0, sizeof(anim->unkB0));
    memset(anim->unkC0, 0, sizeof(anim->unkC0));
    g_camera->handler = camera_state_anim;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", cam_anim_play);
#endif

#ifdef NON_MATCHING
/* Plays clip slot `index` of the current node's animation at normal speed (1000) with no flags, as cam_anim_play. */
s32 cam_anim_start(s32 index) {
    CamAnim *anim = &g_cam_anims[g_camera_nodes->current];
    u64 packed = anim->clips[index];
    s32 clip = (s32)(packed & 0xFFFFFFFFLL);
    igObject *meta;
    igNode *object;

    if (clip == -1) {
        return 0;
    }
    meta = _Meta__11igTransform;
    object = node_descend_first_of_type(func_00213E80(((UnkClipAnim *)g_stage->clips[clip].ref00._ptr)->list->anims[(s32)((packed >> 32) & 0xFFFFFFFFLL)]), meta);
    anim->flags = 0;
    anim->index = index;
    anim->length = node_tree_anim_duration(object, 0);
    anim->pos = 0;
    anim->start = 0;
    anim->end = anim->length;
    anim->speed = 1000;
    memset(anim->unkB0, 0, sizeof(anim->unkB0));
    memset(anim->unkC0, 0, sizeof(anim->unkC0));
    g_camera->handler = camera_state_anim;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", cam_anim_start);
#endif

/* The camera state handler that plays a node's animation: steps it (cam_anim_step) and applies it (cam_anim_base_matrix). */
extern "C" {
extern igVec3f D_004372F8;
void func_00214070(s32 anim, igMatrix44f *m, s64 time);
void func_001D9B90(igMatrix44f *out, const igMatrix44f *a, const igMatrix44f *b);
igResult func_001DB2E0(igMatrix44f *dst, const igMatrix44f *src);
void func_001DA0D0(const igMatrix44f *matrix, igVec3f *translation);
void func_001DA810(igMatrix44f *matrix, const igVec3f *axis, float angle);
void func_001DBAC0(igQuaternionf *q, const igMatrix44f *m);
void *xform_move_to(CamNode *node, igVec4f *pos, s32 time, s32 mode);
void cam_move_target_vec4(CamNode *node, igVec4f *pos, s32 time, s32 mode);
igQuaternionf *xform_get_quat(CamNode *node);
f32 cam_set_distance(CamNode *node, f32 value, s32 time, s32 mode);
}

#ifdef NON_MATCHING
/* The camera state handler that plays a node's animation: the clip's matrix at the play position
 * (func_00214070) times the node's own (cam_anim_base_matrix), inverted, becomes the node's matrix; with
 * anim flag 0x10000 the node also moves to the clip's translation, turned half a circle about
 * D_004372F8, at distance 0. Then it steps the animation (cam_anim_step). Returns 0. */
s32 camera_state_anim(CamNode *node) {
    CamAnim *anim;

    anim = NULL;
    if (camera_nodes_find(g_camera_nodes, node) >= 0) {
        anim = camera_nodes_find(g_camera_nodes, node) >= 6 ? NULL : &g_cam_anims[camera_nodes_find(g_camera_nodes, node)];
    }
    if (anim->index < 0 || anim->index >= 16) {
        return 0;
    }
    if ((s32)(anim->clips[anim->index] & 0xFFFFFFFFLL) == -1) {
        return 0;
    }
    igMatrix44f clip;
    igMatrix44f own;
    igMatrix44f inverse;
    igVec4f pos;
    igVec3f translation;
    func_00214070(((UnkClipAnim *)g_stage->clips[(s32)(anim->clips[anim->index] & 0xFFFFFFFFLL)].ref00._ptr)
                      ->list->anims[(s32)(((u64)anim->clips[anim->index] >> 32) & 0xFFFFFFFFLL)],
                  &clip, anim->pos);
    cam_anim_base_matrix(node, &own);
    func_001D9B90(&clip, &clip, &own);
    func_001DB2E0(&inverse, &clip);
    node->matrix = inverse;
    if (anim->flags & 0x10000) {
        func_001DA0D0(&clip, &translation);
        pos.x = translation.x;
        pos.y = translation.y;
        pos.z = translation.z;
        pos.w = 1.0f;
        xform_move_to(node, &pos, 0, 0);
        cam_move_target_vec4(node, &pos, 0, 0);
        func_001DA810(&clip, &D_004372F8, 3.141592f);
        func_001DBAC0(xform_get_quat(node), &clip);
        cam_set_distance(node, 0.0f, 0, 0);
    }
    cam_anim_step(node);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3654B0", camera_state_anim);
#endif

