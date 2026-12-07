#ifndef GAME_BOARD_H
#define GAME_BOARD_H

#include "common.h"
#include "alchemy/igObject.h"
#include "game/actor.h"
#include "game/color.h"

/* The board (g_board), its grids and its cells. game_35A5E0 builds and frees the board
 * (board_load, board_delete); the script opcodes, the camera, the AI and the renderers read it.
 * C++ only, like the game code that includes it. */

class igGroup;

typedef struct BoardColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} BoardColor;

/* The cell's bit byte at 0x0E. Bits 0 and 1 are two marks that board_move_range_update clears one at a
 * time (the AI's searches: bit 0 reached, bit 1 a cell of the other side's actors); bits 2-3
 * are one 2-bit kind (battle_attack_side returns it); bits 4-5 one 2-bit field that
 * script_op_4243C0_10 sets from a script byte and script_op_board_highlight_fade_in tests as two flags.
 * game_35A5E0 copies the byte whole. */
typedef struct BoardCellBits {
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 kind : 2;
    u8 scriptBits : 2;
    u8 blocked : 1; /* script_op_* in game_38B320 skip such cells */
    u8 bit7 : 1;
} BoardCellBits;

/* A 16-byte cell of the board grid (g_board->cells, and each grid's copy). Every board unit uses
 * this one type; the threat fields are game_3BC880's names (ai_build_threat_map). */
typedef struct BoardCell {
    /* 0x00 */ u16 id;
    /* 0x02 */ u16 flags;
    /* 0x04 */ u8 threatCount; /* actors of the other side that can attack the cell (ai_build_threat_map); the reach walks (board_mark_*_range) reuse it as a step count, 0xFF when unreached */
    /* 0x05 */ u8 threatActor; /* the last of them, so each counts once */
    /* 0x06 */ u16 threatDamage; /* board_add_terrain_bonus's terrain value plus their
                                  * halfwords 0x142 (likely attack), at most 0x7FFF */
    /* 0x08 */ u16 unk08; /* board_mark_move_range stores the index of the pattern step that the
                          * cell's step continues (the step's byte 3), with the step's own index at
                          * 0x06; copied with the cell, no other reader found */
    /* 0x0A */ u16 unk0A;
    /* 0x0C */ s8 height;
    /* 0x0D */ u8 unk0D;
    /* 0x0E */ BoardCellBits bits;
    /* 0x0F: padding, not copied with the cell (board_grid_resize) */
} BoardCell;

/* A grid of the board (0x58 bytes; board_grid_init_text constructs it, board_grid_delete is its deleting
 * destructor; game_35A5E0 and game_2CB350 read the light, clear colour and fog fields). */
typedef struct BoardGrid {
    /* 0x00 */ u8 w;
    /* 0x01 */ u8 h;
    /* 0x02 */ char pad02[2];
    /* 0x04 */ BoardCell *cells; /* copied into g_board->cells when the grid is shown */
    /* 0x08 */ ColorRGBA lightColor; /* the light board_grid_set_light sets */
    /* 0x0C */ f32 lightDir[4];
    /* 0x1C */ ColorRGBA clearColor; /* scene_set_clear_color when grid 0 loads */
    /* 0x20 */ UnkActorVec4 fogColor; /* fogset_set_color, when fogNear > 0 */
    /* 0x30 */ f32 fogNear; /* fogset_set_range */
    /* 0x34 */ f32 fogFar;
    /* 0x38 */ char pad38[0x18];
    /* 0x50 */ ColorRGBA color;
    /* 0x54 */ char pad54[4];
} BoardGrid;

/* An 8-byte timed record of the board (128 at 0xFE), a placed card's marker:
 * script_op_board_timer_add_card fills a free one from an actor (its cell, a count from the card
 * form, the card id, the card record id and the power), script_op_board_timers_step counts them
 * down and hands the record of the first one at zero to the script, game_35A5E0 clears `used`.
 * The cell fields are written through one halfword (lhu/sh), so the bit-fields are u16. */
typedef struct BoardTimer {
    /* 0x00 */ u16 used : 1;
    /* 0x00 */ u16 cellX : 5;
    /* 0x00 */ u16 cellZ : 5;
    /* 0x00 */ u16 count : 5;
    /* 0x02 */ u16 card;
    /* 0x04 */ u16 record;
    /* 0x06 */ u16 power;
} BoardTimer;

/* The board at g_board (0x500 bytes), game_35A5E0's layout (it reads the most fields). */
typedef struct Board {
    /* 0x000 */ u32 flags;
    /* 0x004 */ BoardGrid *grids[8];
    /* 0x024 */ s32 gridIndex;
    /* 0x028 */ u8 unk28[8];
    /* 0x030 */ BoardCell *cells;
    /* 0x034 */ s32 unk34;
    /* 0x038 */ s32 unk38;
    /* 0x03C */ s32 unk3C;
    /* 0x040 */ s32 lightIndex; /* the light of g_light_set the board uses (game_2C3500) */
    /* 0x044 */ u8 boardNumber;
    /* 0x045 */ u8 cameraMode; /* the camera state camera_set_state applies (11, 12, 13: game_2BB7A0) */
    /* 0x046 */ u8 nextCameraMode; /* copied to cameraMode by script_op_camera_mode_apply */
    /* 0x047 */ u8 savedCameraMode; /* cameraMode as script_op_board_cam_mode_save left it, for
                         * script_op_board_cam_mode_restore */
    /* 0x048 */ u8 unk48;
    /* 0x049 */ char pad49[3];
    /* 0x04C */ s32 unk4C;
    /* 0x050 */ u8 unk50[4];
    /* 0x054 */ ColorRGBA *savedColors; /* one per entry in ids (board_save_colors) */
    /* 0x058 */ igRef<igObject> ref58;
    /* 0x05C */ igRef<igObject> ref5C;
    /* 0x060 */ igRef<igObject> ref60;
    /* 0x064 */ igRef<igObject> ref64;
    /* 0x068 */ igRef<igObject> ref68;
    /* 0x06C */ igRef<igObject> ref6C;
    /* 0x070 */ igRef<igObject> ref70;
    /* 0x074 */ igRef<igObject> ref74;
    /* 0x078 */ igRef<igObject> ref78;
    /* 0x07C */ s32 unk7C; /* board_mark_move_range, board_mark_attack_range and
                          * board_mark_effect_range add 1 for each cell they mark (flags bit 0);
                          * board_init clears it; no reader found */
    /* 0x080 */ igRef<igObject> ref80;
    /* 0x084 */ igRef<igObject> group84; /* the board's geometry group, one geometry per cell (board_cell_geometry_update) */
    /* 0x088 */ s32 load; /* script_op_board_load keeps the file_load_start handle here, then
                          * the data file_load_take returns before it calls board_load; -1 after
                          * board_init */
    /* 0x08C */ s32 loadEntries[8]; /* the stage entries script_op_board_entry_load creates, by op[0] & 0x7F; -1 none */
    /* 0x0AC */ IntList listAC;
    /* 0x0B4 */ IntList **cellLists; /* 16 per cell, one per layer (board_load) */
    /* 0x0B8 */ igRef<igObject> attackRangeHighlight;
    /* 0x0BC */ igRef<igObject> attackRangeTemplate;
    /* 0x0C0 */ igRef<igObject> moveRangeHighlight;
    /* 0x0C4 */ igRef<igObject> moveRangeTemplate;
    /* 0x0C8 */ s32 switchEntry; /* the stage entry (g_stage->entries index, -1 none) that
                          * script_op_board_stage_entry_switch fades the board into */
    /* 0x0CC */ IntList stageEntries; /* stage entries the script opcode script_op_board_parts_load adds */
    /* 0x0D4 */ u8 unkD4;
    /* 0x0D5 */ u8 unkD5;
    /* 0x0D6 */ char padD6[2];
    /* 0x0D8 */ s32 entrySlot; /* the board's own stage entry, -1 when none */
    /* 0x0DC */ s32 idCount;
    /* 0x0E0 */ s32 *entrySlots; /* stage entry slot per index, -1 when none (script_op_4243C0_61) */
    /* 0x0E4 */ igRef<igGroup> refE4;
    /* 0x0E8 */ igRef<igObject> refE8;
    /* 0x0EC */ igRef<igObject> refEC;
    /* 0x0F0 */ igRef<igObject> refF0;
    /* 0x0F4 */ f32 highlightAlpha; /* raised 0 to 255 and lowered by script_op_move_range_fade_in and its counterpart (game_2D2310) */
    /* 0x0F8 */ f32 topViewAlpha; /* the alpha of the top view's actor squares (refEC, refF0): board_update
                          * raises it by 6 times g_frame_time to 255 and lowers it to 0 the same way */
    /* 0x0FC */ u8 topViewFadeStep; /* the step of that fade in board_update: 0 fading in (then 2), 2-4
                         * set to 255 and counted up, 0xFF (board_top_view_leave) fading out */
    /* 0x0FD */ u8 topView; /* 1 from board_top_view_enter until board_update ends the fade-out and
                         * removes the squares; while it is 0, board_actors_frame_update pulses
                         * the actors' colour */
    /* 0x0FE */ BoardTimer timers[128];
    /* 0x4FE */ char pad4FE[2];
    Board();

    /* World height of the cell under pos: board_cell_height_at's step count times 1.25. */
    inline f32 worldHeight(const Vec4 &pos);
    /* The cell under pos (board_cell_index_at). */
    inline BoardCell *cellAt(const Vec4 &pos);
    /* The cell under pos, worked out from pos in place (board_cell_under). */
    inline BoardCell *cellUnder(const Vec4 &pos);
} Board;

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

struct StageEntry;

/* A board cell: coordinates and its height (cell_pos_from_world returns one, board_cell_from_pos
 * fills one from a position). */
typedef struct CellPos {
    /* 0x00 */ u16 x;
    /* 0x02 */ u16 z;
    /* 0x04 */ s16 height;
    inline void set(u16 newX, u16 newZ);
} CellPos;

/* The board markers and cursor at g_board_marker (0x80 bytes: board_marker_reset's memset): the
 * marker stage entries, the cursor cell, its world position (board_marker_set_mode,
 * board_marker_move_to_actor) and that position through the camera matrix (board_markers_update), the actor
 * ids board_cursor_hit_test finds and the stage entry slots of script_op_marker_clip_show.
 * The split once named cell.x/z g_cursor_cell_x/y, selectedActor g_selected_actor and flags
 * g_board_marker_flags; their references are written against the object. */
typedef struct BoardMarker {
    /* 0x00 */ StageEntry *entries[4]; /* 0 the marker, 1 the cursor entry, 2 and 3 the entries
                                        * board_markers_update shows with flag 2 */
    /* 0x10 */ CellPos cell; /* the cursor cell */
    /* 0x16 */ CellPos from; /* cell.x/z copied here when a step starts (script_op_board_cursor); height unread */
    /* 0x1C */ CellPos to; /* the step's target, cell.x/z plus the step's -1/0/1 per axis; height unread */
    /* 0x22 */ char pad22[2];
    /* 0x24 */ igVec3f dir; /* x and z copied from D_00493638/D_00493640 under flag 0x10; past +-0.5 a step
                             * goes that way (script_op_board_cursor); y unread */
    /* 0x30 */ igVec3f pos; /* the cursor's world position */
    /* 0x3C */ char pad3C[0xC];
    /* 0x48 */ f32 viewPos[3]; /* pos through the camera's matrix at 0xC8 (board_markers_update) */
    /* 0x54 */ char pad54[2];
    /* 0x56 */ u16 selectedActor; /* the selected actor, 0xFFFF for none (board_cursor_hit_test sets it) */
    /* 0x58 */ u16 id2; /* the actor under the cursor (board_cursor_hit_test), 0xFFFF for none */
    /* 0x5A */ u8 flags; /* board_markers_update: 0x20 the marker entry shown, 1 the cursor entry placed, 2 entries[3] turning */
    /* 0x5B */ s8 stepState; /* 1 once script_op_board_cursor starts a step (while not 0 no new one starts),
                              * 2 when board_markers_update moves pos, 0 again from board_marker_move_to_actor and
                              * board_marker_set_mode */
    /* 0x5C */ u16 markCell; /* the debug cell editors' first marked cell (board_cell_index), 0xFFFF for none
                             * (script_op_edit_cell_ids, script_op_edit_cell_heights) */
    /* 0x5E */ char pad5E[2];
    /* 0x60 */ s32 slots[8]; /* stage entry indices (script_op_marker_clip_show), -1 for none */
} BoardMarker;

extern "C" {
extern BoardMarker g_board_marker;
extern Board *g_board;
extern u16 g_tile_set_first[];
extern TileDef g_tile_defs[];
extern u8 g_tile_side_value[][8];
extern s8 g_cell_bonus[][8];
extern u8 g_tile_side_bonus[][8];
extern s8 g_side_bonus[];
/* The bonus of tile type `tile` (g_tile_side_bonus) for side `side` plus g_side_bonus[side],
 * kept at 0 or above; 0 when the tile gives none. The board is unused (game_3654B0). */
s32 board_tile_side_bonus(Board *board, s32 tile, s32 side);
/* The index of the board cell under pos (game_2BFB00). */
s32 board_cell_index_at(Board *board, Vec4 pos);
/* The height step of the board cell under pos (game_2BFB00). */
s8 board_cell_height_at(Board *board, Vec4 pos);
/* The board cell under pos (game_3239B0). */
BoardCell *board_cell_under(Board *board, Vec4 pos);
void board_cell_pos(igVec3f *out, Board *board, s32 x, s32 y);
void board_clear(Board *board, s32 flags);
void board_destroy(void);
void board_effect_range_show(u8 index, s32 mode);
void board_entry_set_color(Board *board, s32 i, ColorRGBA *color, s32 frames, s32 mode);
BoardGrid *board_grid_init(void *mem, u8 *data);
void board_hide_part(Board *board, s32 part);
void board_set_alpha(Board *board, s32 alpha, s32 frames, s32 mode);
void board_set_color(Board *board, ColorRGBA *color, s32 frames, s32 mode);
void board_set_rgb(Board *board, ColorRGBA *color, s32 frames, s32 mode);
void board_show(Board *board, s32 on);
void board_show_part(Board *board, s32 part);
void func_00364D50(u8 index);
void board_entry_set_alpha(Board *board, s32 i, s32 alpha, s32 frames, s32 mode);
void board_grid_resize(BoardGrid *size, s32 width, s32 height);
void board_highlight_clear(Board *board);
void board_highlight_show(Board *board, s32 on);
void board_move_range_show(u8 slot);
void board_recreate(void);
void board_set_grid(Board *board, s32 index);
s32 board_cell_side_value(Board *board, s32 index, s32 side);
s32 board_cell_solid_at(Board *board, s32 x, s32 y);
void board_marker_reset(void);
s32 board_cursor_hit_test(void);
/* The per-frame board update (game_35A5E0), called by game_frame with g_board. */
void board_update(Board *board);
/* Called each frame by game_frame while the board's flag 1 is set (game_3239B0). */
s32 board_markers_update(void);
/* Build the move-range and attack-range highlights from the board's templates (game_3654B0). */
igRef<igObject> board_move_highlight_build(Board *board, s32 mask, s32 unused, s32 texId, u32 blendFlags, f32 heightOffset);
igRef<igObject> board_attack_highlight_build(Board *board, s32 mask, s32 unused, s32 texId, u32 blendFlags, f32 heightOffset);
}

inline f32 Board::worldHeight(const Vec4 &pos) { return 1.25f * board_cell_height_at(this, pos); }
inline BoardCell *Board::cellAt(const Vec4 &pos) { return &cells[board_cell_index_at(this, pos)]; }
inline BoardCell *Board::cellUnder(const Vec4 &pos) { return board_cell_under(this, pos); }

#endif
