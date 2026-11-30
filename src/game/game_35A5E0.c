#include "common.h"
#include "alchemy/igObject.h"
#include <string.h>
#include "game/actor.h"
#include "game/battle.h"
#include "game/options.h"
#include "game/stage.h"
#include "game/card.h"
#include "game/board.h"
#include "game/hitarea.h"
#include "game/flags.h"
#include "alchemy/igMemoryPool.h"

/* The battle board at g_board (0x500 bytes, board_init constructs it, board_delete is its
 * deleting destructor; board_recreate recreates it): loading a board file into grids of 16-byte
 * cells, the stage entries the board made and their show, colour and alpha, the highlight
 * objects handed to g_scene, the board's geometry, and the reach passes that mark cells for
 * one actor: flag 1 where it can move (board_mark_move_range, move pattern 0x152), 0x10 where it can
 * attack (board_mark_attack_range, attack pattern 0x153), 0x40 and 0x80 in reach of its card effect
 * (board_mark_effect_range, board_mark_effect_range_all, board_mark_effect_direction); the mark bytes at 0x04/0x05 hold the walk's
 * state. 0x40 is the effect's reach and 0x80 the line of a direction-form effect inside it
 * (board_mark_effect_direction).
 *
 * Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */


typedef UnkActorVec4 UnkVec4; /* hand: vecops1 (the actors' vector type, not igVec4f) */

/* The records of the terrain table around D_004198EC (0x1C bytes; a bonus at 0x06). */
typedef struct UnkTerrain {
    /* 0x00 */ char pad00[6];
    /* 0x06 */ u16 unk06;
    /* 0x08 */ char pad08[0x14];
} UnkTerrain;

/* The camera object of g_fog_set (virtual 0x78 updates it). */
class UnkCamera {
public:
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void update(s32 arg);
};

typedef struct DebugFont {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ UnkCamera *camera;
} DebugFont;

/* The int list of game_341B00 (IntList, game/actor.h). */
typedef struct IntNode IntNode;

/* The object entry_link_next returns for a stage entry's member at 0x120. */
typedef struct UnkEntryLink {
    /* 0x000 */ char pad000[0x120];
    /* 0x120 */ char unk120[4];
} UnkEntryLink;

/* A board file: offsets of its blocks. */
typedef struct UnkBoardData {
    /* 0x00 */ s32 offsets[4];
} UnkBoardData;

typedef void (*UnkActorStep1)(Actor *actor);
typedef void (*UnkActorStep)(Actor *actor, s32 arg1);


extern "C" {
/* View: game_30A050 defines it with an s32 value (protos1 ruling). */
void msg_buf_put_u16(MsgBuf *buf, u16 value);

extern void *g_light_set;
extern void *g_scene;

igObjectRef func_002143F0(AttrSetView *owner, s32 index);
s32 stage_find_id(Stage *stage, const char *name, s32 start);
s32 stage_entry_create_data(Stage *stage, s32 slot, s32 owner, u32 flags, void *data, s32 size);
s32 stage_entry_stop(Stage *stage, s32 id);
void entry_chain_track_setup(UnkEntryLink *link, s32 arg, s32 mode, f32 r, f32 g, f32 b, f32 a);
s32 entry_link_flags(void *link);
UnkEntryLink *entry_link_next(void *link);
void scene_attrset_remove_node(void *scene, s32 kind, igObject *object);
s32 stage_lights_remove(void *set, s32 index);
s32 intlist_append(IntList *list, s32 value);
s32 intlist_get(IntList *list, s32 index);
void hit_area_delete(HitArea *item, s32 flags);

void *operator_new(u32 size);
void func_0014F780(void *p);
IntNode *func_00341B00(IntNode *node, s32 flags);
IntList *__ct__7IntListFv(IntList *list);
IntList *__dt__7IntListFv(IntList *list, s32 flags);
void packet_put_box(MsgBuf *pkt, s32 x, s32 y, s32 w, s32 h);
void *func_003A5010(void *p, s32 flags);

void board_recreate(void);
void board_destroy(void);
Board *board_init(Board *board);
Board *board_delete(Board *board, s32 flags);
void board_load(Board *board, u8 kind, s32 slot, s32 owner, UnkBoardData *data);
void board_clear(Board *board, s32 flags);
s32 board_name_number(const char *name);
void board_entry_link(Board *board, u16 id, s32 index);
void board_entry_unlink(Board *board, const char *name);
void board_cell_pos(igVec3f *out, Board *board, s32 x, s32 y);
void board_build_grids(Board *board, u8 *data);
void board_set_grid(Board *board, s32 index);
void board_grid_create(Board *board, void *data, s32 index);
void board_set_flags(Board *board, u32 mask, s32 mode);
void board_show(Board *board, s32 on);
void board_show_part(Board *board, s32 part);
void board_hide_part(Board *board, s32 part);
void board_set_color(Board *board, ColorRGBA *color, s32 frames, s32 mode);
void board_set_alpha(Board *board, s32 alpha, s32 frames, s32 mode);
void board_set_rgb(Board *board, ColorRGBA *color, s32 frames, s32 mode);
void board_entry_set_color(Board *board, s32 i, ColorRGBA *color, s32 frames, s32 mode);
void board_entry_set_alpha(Board *board, s32 i, s32 alpha, s32 frames, s32 mode);
void board_cells_set_flags(Board *board, u16 mask);
void board_cells_keep_flags(Board *board, u16 mask);
igObjectRef board_highlight_rebuild(Board *board, u32 flags, s32 arg3, s32 arg4);
igObjectRef board_highlight_build(Board *board, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 arg5);
igObjectRef board_move_highlight_build(Board *board, s32 mask, s32 arg2, s32 arg3, u32 blendFlags, f32 heightOffset);
void scene_attrset_add_node(void *scene, s32 kind, igObject *object);
void board_highlight_clear(Board *board);
void board_highlight_show(Board *board, s32 show);
igObjectRef board_cell_geometry_update(Board *board, s32 arg1, s32 arg2, f32 arg3);
void board_save_colors(Board *board);
void board_restore_colors(Board *board);
void board_grid_set_light(BoardGrid *size, s32 slot);
void board_set_grid_color(Board *board, ColorRGBA color, s32 time, s32 mode);
s32 stage_lights_set(void *set, s32 index, void *dir, void *color);
s32 actor_fade_color(StageEntry *entry, ColorRGBA *color, s32 time, s32 mode);
void board_mark_effect_range_all(Actor *actor, s32 arg1);
void board_mark_effect_range(Actor *actor, s32 arg1);
void board_effect_range_update(Actor *actor);
void board_effect_range_show(u8 index, s32 arg1);
void func_00364D50(u8 index);
void board_move_range_show(u8 index);
void board_move_range_update(u8 index);
void board_effect_direction_update(u8 index);
void board_attack_range_update(u8 index, u8 mode);
void board_mark_attack_range(Actor *actor);
s32 hit_area_list_find_flagged(HitAreaList *list);
void board_mark_move_range(Actor *actor);
void board_mark_effect_direction(Actor *actor, s32 arg1);
s32 board_tile_solid(Board *board, u16 id);
BoardGrid *board_grid_init_text(void *mem, void *data, s32 arg2, s32 arg3);
BoardGrid *board_grid_init(void *mem, u8 *data);
void board_grid_resize(BoardGrid *size, s32 w, s32 h);
void board_add_terrain_bonus(Board *board);
void scene_set_clear_color(void *set, ColorRGBA color);
void fogset_set_color(DebugFont *view, UnkVec4 *range, s32 frames, s32 mode);
void fogset_set_range(DebugFont *view, s32 frames, s32 mode, f32 fogNear, f32 fogFar);
s32 board_cell_index_at(Board *board, UnkWorldPos pos);
extern DebugFont *g_fog_set;
extern UnkTerrain D_004198EC;
extern UnkTerrain D_00419908;
extern UnkTerrain D_0041995C;
extern UnkTerrain D_00419978;
extern UnkTerrain D_004199B0;
BoardGrid *board_grid_delete(BoardGrid *size, s32 flags);

extern void *g_pool_set;
void *mem_alloc_zeroed(void *owner, s32, u32 size, s32 align);
void entry_show(StageEntry *entry, s32 on);
void actor_show_part(StageEntry *entry, s32 part);
void actor_hide_part(StageEntry *entry, s32 part);
void entry_chain_set_color(StageEntry *entry, ColorRGBA *color, s32 frames, s32 mode);
void entry_chain_set_alpha(StageEntry *entry, u8 alpha, s32 frames, s32 mode);
void entry_chain_set_rgb(StageEntry *entry, ColorRGBA *color, s32 frames, s32 mode);

}

/* Stage entry `id` (every function from board_entry_unlink on indexes the stage this way). */
static inline StageEntry *Stage_entry(s32 id) {
    return g_stage->entries[id];
}

/* Whether slot `i` of the board's entry ids holds an entry (board_clear, board_show and
 * eight more test it as a materialised bool). */
static inline bool Board_isValid(Board *board, s32 i) {
    return i >= 0 && i < board->idCount && board->entrySlots[i] >= 0;
}

/* The board's buffer free: the null test is part of it (board_clear, board_grid_delete). */
static inline void Board_free(void *p) {
    if (p != NULL) {
        func_0014F610(p);
    }
}

/* Deletes the board at g_board (board_delete) and constructs a new 0x500-byte one there
 * (board_init; NULL if the allocation fails). */
void board_recreate(void) {
    void *mem;
    Board *board;

    if (g_board != NULL) {
        board_delete(g_board, 1);
        g_board = NULL;
    }
    mem = operator_new(0x500);
    board = (Board *)mem;
    if (mem != NULL) {
        board = board_init((Board *)mem);
    }
    g_board = board;
}

/* Deletes the board and the hit grid at g_hit_grid. */
void board_destroy(void) {
    if (g_hit_grid != NULL) {
        func_003A5010(g_hit_grid, 1);
        g_hit_grid = NULL;
    }
    board_delete(g_board, 1);
    g_board = NULL;
}

/* The board's inline constructor: clears every member and the entry table. */
#ifdef NON_MATCHING
Board *board_init(Board *board) {
    s32 i;

    board->ref58._ptr = NULL;
    board->ref5C._ptr = NULL;
    board->ref60._ptr = NULL;
    board->ref64._ptr = NULL;
    board->ref68._ptr = NULL;
    board->ref6C._ptr = NULL;
    board->ref70._ptr = NULL;
    board->ref74._ptr = NULL;
    board->ref78._ptr = NULL;
    board->ref80._ptr = NULL;
    board->group84._ptr = NULL;
    __ct__7IntListFv(&board->listAC);
    board->attackRangeHighlight._ptr = NULL;
    board->attackRangeTemplate._ptr = NULL;
    board->moveRangeHighlight._ptr = NULL;
    board->moveRangeTemplate._ptr = NULL;
    __ct__7IntListFv(&board->stageEntries);
    board->refE4._ptr = NULL;
    board->refE8._ptr = NULL;
    board->refEC._ptr = NULL;
    board->refF0._ptr = NULL;
    board->entrySlot = -1;
    board->flags = 0;
    board->savedColors = NULL;
    board->unk7C = 0;
    board->unk88 = -1;
    board->idCount = 0;
    board->entrySlots = NULL;
    board->gridIndex = 0;
    board->cells = NULL;
    board->unk34 = 0;
    board->unk38 = 0;
    board->unk3C = 0;
    board->lightIndex = 0;
    board->boardNumber = 0;
    board->cameraMode = 0;
    board->nextCameraMode = 0xB;
    board->unk47 = 0;
    board->unk48 = 0;
    board->unk4C = 0;
    board->unkD4 = 0;
    board->unkD5 = 0;
    board->grids[0] = NULL;
    board->grids[1] = NULL;
    board->grids[2] = NULL;
    board->grids[3] = NULL;
    board->grids[4] = NULL;
    board->grids[5] = NULL;
    board->grids[6] = NULL;
    board->grids[7] = NULL;
    board->unk28[0] = 0;
    board->unk28[1] = 0;
    board->unk28[2] = 0;
    board->unk28[3] = 0;
    board->unk28[4] = 0;
    board->unk28[5] = 0;
    board->unk28[6] = 0;
    board->unk28[7] = 0;
    board->unk50[0] = 0;
    board->unk50[1] = 0;
    board->unk50[2] = 0;
    board->unk50[3] = 0;
    func_00341B00(board->listAC.head, 1);
    board->listAC.head = NULL;
    board->listAC.count = 0;
    func_00341B00(board->stageEntries.head, 1);
    board->stageEntries.head = NULL;
    board->stageEntries.count = 0;
    board->cellLists = NULL;
    board->unkC8 = -1;
    board->highlightAlpha = 0;
    board->unkFD = 0;
    board->unkF8 = 0;
    board->unkFC = 0;
    board->refEC = NULL;
    board->refF0 = NULL;
    board->attackRangeHighlight = NULL;
    board->moveRangeTemplate = NULL;
    board->attackRangeTemplate = NULL;
    for (i = 0; i < 128; i++) {
        board->timers[i].used = 0;
    }
    return board;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_init);
#endif

/* The board's deleting destructor: the body clears it, then the members' destructors run. */
Board *board_delete(Board *board, s32 flags) {
    if (board != NULL) {
        board_clear(board, 1);
        board->refF0.~igRef();
        board->refEC.~igRef();
        board->refE8.~igRef();
        board->refE4.~igRef();
        __dt__7IntListFv(&board->stageEntries, -1);
        board->moveRangeTemplate.~igRef();
        board->moveRangeHighlight.~igRef();
        board->attackRangeTemplate.~igRef();
        board->attackRangeHighlight.~igRef();
        __dt__7IntListFv(&board->listAC, -1);
        board->group84.~igRef();
        board->ref80.~igRef();
        board->ref78.~igRef();
        board->ref74.~igRef();
        board->ref70.~igRef();
        board->ref6C.~igRef();
        board->ref68.~igRef();
        board->ref64.~igRef();
        board->ref60.~igRef();
        board->ref5C.~igRef();
        board->ref58.~igRef();
        if ((s16)flags > 0) {
            func_0014F780(board);
        }
    }
    return board;
}

/* The board's step for one frame (game_frame calls it): reruns the reach passes of the selected
 * actor (board_move_range_update, board_attack_range_update, board_effect_direction_update), rebuilds the highlights handed to
 * g_scene, updates the actors' shadows (board_actors_update_shadows) and the cursor
 * (board_fade_cursor_blockers), and moves the marker parts; the order and the conditions are not read yet. */
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_update);

/* Fades out the board entries that stand between the camera and the cursor cell and fades the
 * others back in; board_update calls it each frame.
 * - Clears entry flag 0x100000 (entry_set_flags) on every board entry, then, when the board has the
 *   "_O" group at 0xE4 (board_make_entries_from_nodes), marks the entries in the way with it:
 *   by the entry's list at 0x170 (packed cell x, cell y and a bit per camera quarter turn, the
 *   quarter from g_camera's yaw), by the board's per-cell lists (layer quarter + 4, + 8 more in
 *   camera state 0xC) when board flag 0x20000 is set, or else by an igRay in g_ray_probe 0x50 from
 *   beyond the camera to the cursor cell's point (2.0 above the cell) tested against the entry's
 *   box at 0x14C (func_001D9780). A marked entry also marks the entries of its list at 0x16C.
 *   Game flag 0x442 turns the marking off.
 * - Every "_O" entry (flag 0x80000, byte 0xFE set) then fades by entry_chain_set_alpha: marked (or all
 *   with game flag 0x4A5) to alpha 0, the rest back to 0x80, over its distance * 15 / 128 (0 when
 *   board flag 0x40000 asks for at once). Board flag 0x40000 is cleared at the end. */
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_fade_cursor_blockers);

/* Loads a board: creates its stage entry from the data's first block, builds the grid from the
 * second (board_build_grids) and, when the third block is larger than 0x400 bytes, one int list
 * per grid cell and layer (16 per cell) from 0xFF-terminated byte runs. */
#ifdef NON_MATCHING
void board_load(Board *board, u8 kind, s32 slot, s32 owner, UnkBoardData *data) {
    s32 offset = data->offsets[1] + 4;
    u8 *p;
    s32 i;
    s32 j;
    IntList *list;
    void *mem;

    board->entrySlot = stage_entry_create_data(g_stage, slot, owner, 0x60000020, (u8 *)data + data->offsets[0],
                                 offset - data->offsets[0]);
    board_build_grids(board, (u8 *)data + offset);
    offset = data->offsets[2] + 8;
    if ((u32)((data->offsets[3] + 0xC) - offset) > 0x400) {
        p = (u8 *)data + offset;
        g_board->cellLists = (IntList **)operator_new(
            g_board->grids[0]->w * g_board->grids[0]->h * 16 * sizeof(IntList *));
        for (i = 0; i < g_board->grids[0]->w * g_board->grids[0]->h; i++) {
            for (j = 0; j < 16; j++) {
                mem = operator_new(sizeof(IntList));
                list = (IntList *)mem;
                if (mem != NULL) {
                    list = __ct__7IntListFv((IntList *)mem);
                }
                g_board->cellLists[i * 16 + j] = list;
                while (*p != 0xFF) {
                    intlist_append(list, *p);
                    p++;
                }
                p++;
            }
        }
        board->flags |= 0x20000;
    }
    board->boardNumber = kind;
    board->flags |= 1;
    board->cameraMode = board->nextCameraMode = 0xB;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_load);
#endif

/* Clears the board: deletes the objects of g_hit_areas, the cell lists, the stage entries it
 * made, the grids and the references, and releases the references through g_scene. */
#ifdef NON_MATCHING
void board_clear(Board *board, s32 flags) {
    s32 i;
    s32 j;
    HitArea **slot;
    StageEntry *entry;

    if (g_hit_areas != NULL) {
        for (i = 0; i < 64; i++) {
            slot = &g_hit_areas->items[i];
            if (*slot != NULL) {
                if (*slot != NULL) {
                    hit_area_delete(*slot, 1);
                    *slot = NULL;
                }
            }
        }
    }
    if (g_board->cellLists != NULL) {
        for (i = 0; i < g_board->grids[0]->w * g_board->grids[0]->h; i++) {
            for (j = 0; j < 16; j++) {
                __dt__7IntListFv(g_board->cellLists[i * 16 + j], 1);
            }
        }
        Board_free(g_board->cellLists);
        g_board->cellLists = NULL;
    }
    if (flags & 1) {
        for (i = 0; i < board->stageEntries.count; i++) {
            stage_entry_stop(g_stage, intlist_get(&board->stageEntries, i));
        }
        func_00341B00(board->stageEntries.head, 1);
        board->stageEntries.head = NULL;
        board->stageEntries.count = 0;
    }
    stage_lights_remove(g_light_set, board->lightIndex);
    if (board->refE4 != NULL) {
        scene_attrset_remove_node(g_scene, 6, board->refE4);
        for (i = 0; i < (board->refE4->list != NULL ? board->refE4->list->count : 0); i++) {
            func_002143F0(board->refE4, i);
        }
        board->refE4 = NULL;
    }
    if (board->entrySlot >= 0) {
        stage_entry_stop(g_stage, board->entrySlot);
        board->entrySlot = -1;
    }
    for (i = 0; i < g_board->idCount; i++) {
        if (Board_isValid(board, i)) {
            entry = Stage_entry(board->entrySlots[i]);
            if (entry->unk170 != NULL) {
                __dt__7IntListFv(entry->unk170, 1);
                entry->unk170 = NULL;
            }
            stage_entry_stop(g_stage, board->entrySlots[i]);
        }
    }
    if (board->idCount > 0) {
        Board_free(board->entrySlots);
        Board_free(board->savedColors);
        board->entrySlots = NULL;
        board->savedColors = NULL;
    }
    board->idCount = 0;
    board->ref6C = NULL;
    board->ref70 = NULL;
    board->ref74 = NULL;
    board->ref78 = NULL;
    for (i = 0; i < 8; i++) {
        if (board->grids[i] != NULL) {
            board_grid_delete(board->grids[i], 1);
            board->grids[i] = NULL;
        }
    }
    if (board->cells != NULL) {
        Board_free(board->cells);
        board->cells = NULL;
    }
    if (board->ref5C != NULL) {
        scene_attrset_remove_node(g_scene, 0xA, board->ref5C);
        board->ref5C = NULL;
    }
    if (g_board->ref58 != NULL) {
        scene_attrset_remove_node(g_scene, 9, board->ref58);
        board->ref58 = NULL;
    }
    if (board->attackRangeHighlight != NULL) {
        scene_attrset_remove_node(g_scene, 9, board->attackRangeHighlight);
        board->attackRangeHighlight = NULL;
    }
    if (board->ref60 != NULL) {
        scene_attrset_remove_node(g_scene, 8, board->ref60);
        board->ref60 = NULL;
    }
    if (board->ref64 != NULL) {
        scene_attrset_remove_node(g_scene, 1, board->ref64);
        board->ref64 = NULL;
    }
    if (board->ref68 != NULL) {
        scene_attrset_remove_node(g_scene, 9, board->ref68);
        board->ref68 = NULL;
    }
    if (board->ref80 != NULL) {
        scene_attrset_remove_node(g_scene, 9, board->ref80);
        board->ref80 = NULL;
    }
    if (board->moveRangeTemplate != NULL) {
        scene_attrset_remove_node(g_scene, 9, board->moveRangeTemplate);
        board->moveRangeTemplate = NULL;
    }
    if (board->attackRangeTemplate != NULL) {
        scene_attrset_remove_node(g_scene, 9, board->attackRangeTemplate);
        board->attackRangeTemplate = NULL;
    }
    if (board->group84 != NULL) {
        scene_attrset_remove_node(g_scene, 1, board->group84);
        board->group84 = NULL;
    }
    board->flags = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_clear);
#endif

/* The number after the first '_' of a name, or -1 when nothing follows it. */
s32 board_name_number(const char *name) {
    s32 i;
    s32 n;

    for (i = 0; name[i] != 0; i++) {
        if (name[i] == '_') {
            break;
        }
    }
    i++;
    if (name[i] == 0) {
        return -1;
    }
    n = 0;
    while (name[i] >= '0' && name[i] <= '9') {
        n = n * 10 + (name[i] - '0');
        i++;
    }
    return n;
}

/* Makes the board's stage entries from the named children of stage entry `id`'s scene graph
 * (board, id, append): returns how many it made, or -1 when the entry is missing or not built, or
 * when the board already has entries and append is 0. script_op_board_load calls it on the
 * board's own entry (0xD8) with 0, script_op_board_entry_load on a loaded part entry with 1.
 * - Each child name starting with '_' is read letter by letter: "E" plus a digit and a number
 *   (board_name_number) is entry number n with clip k (actor_set_clip_by_index, 0 read as 1); "O"
 *   plus a number is entry n holding the group at 0xE4; "A1" moves the node under the group at
 *   0x6C and another "A" under the group at 0x70 (not on g_board's boardNumber 6); "S" keeps an
 *   object of the meta D_00473128 at 0x74.
 * - Entry n not yet in the board's table (a 0x140-slot copy of the list at 0xE0) becomes a new
 *   stage entry made from the node (stage_entry_create_clip_list, flags 0x20000020) with the
 *   source entry's id at 0x148, shown, with the source entry's words 0x00-0x30 and matrix 0x34.
 *   An "O" entry also gets the 0xE4 group (made once and added to g_scene's attribute set 6 by
 *   scene_attrset_add_node), flag 0x80000, alpha 0x70 and a bounding box at 0x14C grown over the
 *   node (node_visit_tree_with_matrix with scene_node_grow_box).
 * - The "A" nodes are detached (func_00214590) and the 0x70 group's children join the 0x6C group
 *   (or 0x70 takes 0x6C's place when there is none).
 * - The list at 0xE0 (count 0xDC) is rebuilt to the highest number + 1 and the saved colours at
 *   0x54 are reallocated to match; with append 0 the board entry's chain (entry_chain_track_setup)
 *   and its track 0xCC (slot 0x24) are called with 0xC0000000. */
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_make_entries_from_nodes);

/* Links stage entry `index` after the board's entry and stores `id` in it; first resets the
 * colours of its attached object and track. */
#ifdef NON_MATCHING
void board_entry_link(Board *board, u16 id, s32 index) {
    StageEntry *parent = Stage_entry(g_board->entrySlot);
    StageEntry *entry = g_stage->entries[index];

    if (entry_link_next(&entry->unk120) != NULL &&
        (entry_link_flags(&entry_link_next(&entry->unk120)->unk120) & 2)) {
        entry_chain_track_setup(entry_link_next(&entry->unk120), 0, 0, 0.0f, 0.0f, -2.0f, 0.0f);
    }
    if (entry->track != NULL) {
        entry->track->setup(0, 0, 0.0f, 0.0f, -2.0f, 0.0f);
    }
    if (parent->next != NULL) {
        parent->next->prev = entry;
        entry->next = parent->next;
    }
    entry->prev = parent;
    parent->next = entry;
    entry->id = id;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_entry_link);
#endif

/* Unlinks the stage entry named `name`. */
void board_entry_unlink(Board *board, const char *name) {
    StageEntry *entry = Stage_entry(stage_find_id(g_stage, name, 0));

    if (entry->prev != NULL && entry->next != NULL) {
        entry->prev->next = entry->next;
        entry->next->prev = entry->prev;
    } else if (entry->prev != NULL) {
        entry->prev->next = NULL;
    } else if (entry->next != NULL) {
        entry->next->prev = NULL;
    }
    entry->prev = NULL;
    entry->next = NULL;
}

/* The position of cell (x, y) of the current grid: x * 10 + 5, its height * 1.25, y * 10 + 5. */
#ifdef NON_MATCHING
void board_cell_pos(igVec3f *out, Board *board, s32 x, s32 y) {
    f32 px = 5.0f + 10.0f * x;
    f32 pz = 5.0f + 10.0f * y;
    f32 py = 1.25f * board->cells[x + y * board->grids[board->gridIndex]->w].height;

    out->x = px;
    out->y = py;
    out->z = pz;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_cell_pos);
#endif

/* Builds the grids from a table of self-relative offsets (a grid per entry, up to two equal
 * offsets), makes grid 0 current and sets the stage's colour and the camera from it. */
#ifdef NON_MATCHING
void board_build_grids(Board *board, u8 *data) {
    s32 i;
    s32 start;
    void *mem;
    BoardGrid *size;
    UnkVec4 range;
    ColorRGBA color;

    board->flags |= 1;
    memset(board->grids, 0, sizeof(board->grids));
    for (i = 0; i >= 0; i++) {
        start = ((s32 *)data)[i] + i * 4;
        if (start == ((s32 *)data)[i + 1] + (i + 1) * 4) {
            i = -2;
        } else {
            mem = operator_new(0x58);
            size = (BoardGrid *)mem;
            if (mem != NULL) {
                size = board_grid_init(mem, data + start);
            }
            board->grids[i] = size;
        }
    }
    board->gridIndex = 0;
    board->cells = (BoardCell *)operator_new(
        board->grids[board->gridIndex]->w * board->grids[board->gridIndex]->h * 16);
    memcpy(board->cells, board->grids[0]->cells,
           board->grids[board->gridIndex]->w * board->grids[board->gridIndex]->h * 16);
    color.r = board->grids[0]->clearColor.r;
    color.g = board->grids[0]->clearColor.g;
    color.b = board->grids[0]->clearColor.b;
    color.a = board->grids[0]->clearColor.a;
    scene_set_clear_color(g_light_set, color);
    board->lightIndex = 0;
    board_grid_set_light(board->grids[0], board->lightIndex);
    size = board->grids[board->gridIndex];
    if (size->fogNear > 0.0f) {
        range = size->fogColor;
        fogset_set_color(g_fog_set, &range, 0, 0);
        fogset_set_range(g_fog_set, 0, 0, board->grids[board->gridIndex]->fogNear,
                      board->grids[board->gridIndex]->fogFar);
        g_fog_set->camera->update(1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_build_grids);
#endif

/* Makes grid `index` current: the cells are a copy of its cell data. */
#ifdef NON_MATCHING
void board_set_grid(Board *board, s32 index) {
    BoardGrid *size;

    if (board->cells != NULL) {
        Board_free(board->cells);
    }
    size = board->grids[index];
    board->cells = (BoardCell *)mem_alloc_zeroed(g_pool_set, -2, size->w * size->h * 16, 0x10);
    size = board->grids[index];
    memcpy(board->cells, size->cells, size->w * size->h * 16);
    board->gridIndex = index;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_set_grid);
#endif

/* Creates grid `index` from its data. */
void board_grid_create(Board *board, void *data, s32 index) {
    void *mem = operator_new(0x58);
    BoardGrid *size = (BoardGrid *)mem;

    if (mem != NULL) {
        size = board_grid_init_text(mem, data, 0, 0);
    }
    board->grids[index] = size;
}

/* Sets (mode < 0), adds (mode > 0) or clears (mode 0) flag bits. */
void board_set_flags(Board *board, u32 mask, s32 mode) {
    if (mode < 0) {
        board->flags = mask;
    } else if (mode != 0) {
        board->flags |= mask;
    } else {
        board->flags &= ~mask;
    }
}

/* Shows or hides the board's stage entry and every entry it made. */
void board_show(Board *board, s32 on) {
    s32 i;

    if (on) {
        board->flags |= 2;
    } else {
        board->flags &= ~2;
    }
    if (board->entrySlot >= 0) {
        entry_show(Stage_entry(board->entrySlot), on);
    }
    for (i = 0; i < board->idCount; i++) {
        if (Board_isValid(board, i)) {
            entry_show(Stage_entry(board->entrySlots[i]), on);
        }
    }
}

/* Shows part `part` of the board's stage entry and of every entry it made (actor_show_part, as
 * script opcode script_op_entry_show_part does for one id). */
void board_show_part(Board *board, s32 part) {
    s32 i;

    if (board->entrySlot >= 0) {
        actor_show_part(Stage_entry(board->entrySlot), part);
    }
    for (i = 0; i < board->idCount; i++) {
        if (Board_isValid(board, i)) {
            actor_show_part(Stage_entry(board->entrySlots[i]), part);
        }
    }
}

/* Hides part `part` of the board's stage entry and of every entry it made (actor_hide_part). */
void board_hide_part(Board *board, s32 part) {
    s32 i;

    if (board->entrySlot >= 0) {
        actor_hide_part(Stage_entry(board->entrySlot), part);
    }
    for (i = 0; i < board->idCount; i++) {
        if (Board_isValid(board, i)) {
            actor_hide_part(Stage_entry(board->entrySlots[i]), part);
        }
    }
}

/* Sets the colour of the board's stage entry and of every entry it made. */
void board_set_color(Board *board, ColorRGBA *color, s32 frames, s32 mode) {
    s32 i;

    if (board->entrySlot >= 0) {
        entry_chain_set_color(Stage_entry(board->entrySlot), color, frames, mode);
    }
    for (i = 0; i < board->idCount; i++) {
        if (Board_isValid(board, i)) {
            entry_chain_set_color(Stage_entry(board->entrySlots[i]), color, frames, mode);
        }
    }
}

/* Sets the alpha of the board's stage entry and of every entry it made. */
void board_set_alpha(Board *board, s32 alpha, s32 frames, s32 mode) {
    s32 i;

    if (board->entrySlot >= 0) {
        entry_chain_set_alpha(Stage_entry(board->entrySlot), alpha, frames, mode);
    }
    for (i = 0; i < board->idCount; i++) {
        if (Board_isValid(board, i)) {
            entry_chain_set_alpha(Stage_entry(board->entrySlots[i]), alpha, frames, mode);
        }
    }
}

/* Sets the red, green and blue of the board's stage entry and of every entry it made
 * (entry_chain_set_rgb), keeping their alpha; board_set_color's three-channel twin. */
void board_set_rgb(Board *board, ColorRGBA *color, s32 frames, s32 mode) {
    s32 i;

    if (board->entrySlot >= 0) {
        entry_chain_set_rgb(Stage_entry(board->entrySlot), color, frames, mode);
    }
    for (i = 0; i < board->idCount; i++) {
        if (Board_isValid(board, i)) {
            entry_chain_set_rgb(Stage_entry(board->entrySlots[i]), color, frames, mode);
        }
    }
}

/* Sets the colour of the entry the board made at `i`. */
void board_entry_set_color(Board *board, s32 i, ColorRGBA *color, s32 frames, s32 mode) {
    if (Board_isValid(board, i)) {
        entry_chain_set_color(Stage_entry(board->entrySlots[i]), color, frames, mode);
    }
}

/* Sets the alpha of the entry the board made at `i`. */
void board_entry_set_alpha(Board *board, s32 i, s32 alpha, s32 frames, s32 mode) {
    if (Board_isValid(board, i)) {
        entry_chain_set_alpha(Stage_entry(board->entrySlots[i]), alpha, frames, mode);
    }
}

/* Sets flag bits in every cell of the current grid. */
#ifdef NON_MATCHING
void board_cells_set_flags(Board *board, u16 mask) {
    BoardCell *cell = board->cells;
    s32 i;

    for (i = 0; i < board->grids[board->gridIndex]->w * board->grids[board->gridIndex]->h; i++) {
        cell->flags |= mask;
        cell++;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_cells_set_flags);
#endif

/* Keeps only the flag bits `mask` in every cell of the current grid. */
#ifdef NON_MATCHING
void board_cells_keep_flags(Board *board, u16 mask) {
    BoardCell *cell = board->cells;
    s32 i;

    for (i = 0; i < board->grids[board->gridIndex]->w * board->grids[board->gridIndex]->h; i++) {
        cell->flags &= mask;
        cell++;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_cells_keep_flags);
#endif

/* Recreates the board's highlight objects (g_board's board_highlight_build): the one at 0x60 when
 * `flags` has bit 14 or 15, then the one at 0x58, each released and re-added through
 * g_scene. */
#ifdef NON_MATCHING
igObjectRef board_highlight_rebuild(Board *board, u32 flags, s32 arg3, s32 arg4) {
    if (flags & 0xC000) {
        if (board->ref60 != NULL) {
            scene_attrset_remove_node(g_scene, 8, board->ref60);
            board->ref60 = NULL;
        }
        board->ref60 = board_highlight_build(g_board, 0x1000, 0, -1, arg4, 0.1f);
        scene_attrset_add_node(g_scene, 8, board->ref60);
    }
    if (board->ref58 != NULL) {
        scene_attrset_remove_node(g_scene, 9, board->ref58);
        board->ref58 = NULL;
    }
    board->ref58 = board_highlight_build(g_board, flags, 0, arg3, arg4, 0.1f);
    scene_attrset_add_node(g_scene, 9, board->ref58);
    return igObjectRef();
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_highlight_rebuild);
#endif

/* Clears cell flag bits 0, 4 and 6, releases the highlights at 0xB8 and 0x60, and remakes the
 * one at 0x58 when both option bits of g_settings are set. */
#ifdef NON_MATCHING
void board_highlight_clear(Board *board) {
    BoardCell *cell = board->cells;
    s32 i;

    for (i = 0; i < board->grids[board->gridIndex]->w * board->grids[board->gridIndex]->h; i++) {
        cell->flags &= 0xFFAE;
        cell++;
    }
    if (board->ref58 != NULL) {
        scene_attrset_remove_node(g_scene, 9, board->ref58);
        board->ref58 = NULL;
        if (g_settings.bit4 & g_settings.bit5) {
            board->ref58 = board_highlight_build(g_board, 0x20, 0, -1, 0x20000000, 0.1f);
            scene_attrset_add_node(g_scene, 9, board->ref58);
        }
    }
    if (board->attackRangeHighlight != NULL) {
        scene_attrset_remove_node(g_scene, 9, board->attackRangeHighlight);
        board->attackRangeHighlight = NULL;
    }
    if (board->ref60 != NULL) {
        scene_attrset_remove_node(g_scene, 8, board->ref60);
        board->ref60 = NULL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_highlight_clear);
#endif

/* Remakes the highlights at 0x58 and 0x64 (show) or releases them; the kind passed to
 * g_scene is 10 while flag 0x200000 is set (state byte 0x45 = 0xD), else 9. */
#ifdef NON_MATCHING
void board_highlight_show(Board *board, s32 show) {
    u32 flags;
    s32 mode;
    s32 oldKind = (board->flags & 0x200000) ? 0xA : 9;
    s32 kind = 9;

    if (board->cameraMode == 0xD) {
        board->flags |= 0x200000;
        kind = 0xA;
    } else {
        board->flags &= ~0x200000;
    }
    if (show) {
        if (board->ref58 != NULL) {
            scene_attrset_remove_node(g_scene, oldKind, board->ref58);
            board->ref58 = NULL;
        }
        if (board->ref64 != NULL) {
            scene_attrset_remove_node(g_scene, 1, board->ref64);
            board->ref64 = NULL;
        }
        flags = g_board->flags;
        mode = 0x20;
        if (flags & 0x40) {
            mode |= 0x600;
        }
        if (flags & 0x80) {
            mode |= 0x40;
        }
        if (flags & 0x100) {
            mode |= 0x80;
        }
        board->ref58 = board_highlight_build(g_board, mode, 0, -1, 0x20000000, 0.1f);
        board->ref64 = board_cell_geometry_update(g_board, 0, 0x40000000, 0.2f);
        scene_attrset_add_node(g_scene, 1, board->ref64);
        scene_attrset_add_node(g_scene, kind, board->ref58);
        return;
    }
    if (board->ref58 != NULL) {
        scene_attrset_remove_node(g_scene, oldKind, board->ref58);
        board->ref58 = NULL;
        flags = g_board->flags;
        if (flags & 0x40) {
            board->ref58 = board_highlight_build(g_board, 0x600, 0, -1, 0x20000000, 0.1f);
            scene_attrset_add_node(g_scene, kind, board->ref58);
        } else if (flags & 0x80) {
            board->ref58 = board_highlight_build(g_board, 0xC0, 0, -1, 0x20000000, 0.1f);
            scene_attrset_add_node(g_scene, kind, board->ref58);
        }
    }
    if (board->ref64 != NULL) {
        scene_attrset_remove_node(g_scene, 1, board->ref64);
        board->ref64 = NULL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_highlight_show);
#endif

/* In stages 2, 0x13, 0x17 and 0x31, adds a terrain bonus to the value at 0x06 of every cell
 * whose id is a special terrain (0x600-0x602 depend on game flag 0x43E). */
#ifdef NON_MATCHING
void board_add_terrain_bonus(Board *board) {
    s32 w;
    s32 h;
    s32 x;
    s32 y;
    BoardCell *cell;

    if (g_battle_state.vars.unk146 == 2 || g_battle_state.vars.unk146 == 0x17 || g_battle_state.vars.unk146 == 0x13 || g_battle_state.vars.unk146 == 0x31) {
        h = board->grids[board->gridIndex]->h;
        w = board->grids[board->gridIndex]->w;
        for (y = 0; y < h; y++) {
            for (x = 0; x < w; x++) {
                cell = &board->cells[x + y * board->grids[board->gridIndex]->w];
                switch (cell->id) {
                case 0xA12:
                    cell->threatDamage += D_0041995C.unk06;
                    break;
                case 0xB02:
                    cell->threatDamage += D_00419978.unk06;
                    break;
                case 0x325:
                    cell->threatDamage += D_004199B0.unk06;
                    break;
                case 0x600:
                case 0x601:
                case 0x602:
                    if (flag_test(0x43E)) {
                        cell->threatDamage += D_00419908.unk06;
                    } else {
                        cell->threatDamage += D_004198EC.unk06;
                    }
                    break;
                }
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_add_terrain_bonus);
#endif

/* Builds into *out an igAttrSet (blend 0x20000000, no texture, lighting off) holding one 10x10
 * quad per cell of the board's current grid (grids[gridIndex], w * h), at the cell's height times
 * 1.25, coloured 0 (alpha 0); the board keeps it at 0x80 (ref80, use not read).
 * script_op_board_load and script_op_board_load_number call it. */
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_cell_quads_create);

/* As board_cell_quads_create for the attack range: the quads 0.2 above each cell and inset by 1 on each
 * side; the board keeps it as attackRangeTemplate (0xBC).
 * script_op_board_load and script_op_board_load_number call it. */
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_attack_range_template_create);

/* As board_cell_quads_create for the move range: full 10x10 quads 0.1 above each cell; the board keeps it as
 * moveRangeTemplate (0xC4).
 * script_op_board_load and script_op_board_load_number call it. */
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_move_range_template_create);

/* Builds the board's grid lines into *out, kept at 0x84 (group84): an igAttrSet (blend 0x40000000,
 * no texture, lighting off, a depth write state) with, for each cell of the current grid, a
 * five-vertex line strip (geomattr_create primitive 2) round its 10x10 square at the cell's height
 * times 1.25, in colour 0x60FFFFFF. The other three builders use four-vertex strips (primitive 4).
 * script_op_board_load and script_op_board_load_number call it. */
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_grid_lines_create);

/* Saves the colour of every entry the board made (their tracks' colour at 0x40). */
#ifdef NON_MATCHING
void board_save_colors(Board *board) {
    s32 i;

    for (i = 0; i < board->idCount; i++) {
        if (board->entrySlots[i] >= 0) {
            Track *track = g_stage->entries[board->entrySlots[i]]->track;

            board->savedColors[i] = track->color;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_save_colors);
#endif

/* Restores the colours board_save_colors saved. */
void board_restore_colors(Board *board) {
    s32 i;

    for (i = 0; i < board->idCount; i++) {
        if (board->entrySlots[i] >= 0) {
            entry_chain_set_color(g_stage->entries[board->entrySlots[i]], &board->savedColors[i], 0, 0);
        }
    }
}

/* Builds a 0x58-byte grid (BoardGrid) in `mem` from a grid block of a board file: its cells
 * (mem_alloc_zeroed), colours and fog colour and range (fogset_set_color/fogset_set_range);
 * returns the grid. board_build_grids and script_op_board_grid1_build call it after
 * operator_new(0x58). */
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_grid_init);

/* Builds a grid in `mem` like board_grid_init, but from text: fields and lines read with
 * text_read_field and text_next_line. Its only caller is board_grid_create, used by the debug
 * board opcode script_op_board_load_number; returns the grid. */
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_grid_init_text);

/* The grid's deleting destructor. */
BoardGrid *board_grid_delete(BoardGrid *size, s32 flags) {
    if (size != NULL) {
        Board_free(size->cells);
        if ((s16)flags > 0) {
            func_0014F780(size);
        }
    }
    return size;
}

/* Sets light `slot` of the stage light set g_light_set to the grid's light direction and colour. */
void board_grid_set_light(BoardGrid *size, s32 slot) {
    stage_lights_set(g_light_set, slot, size->lightDir, &size->lightColor);
}

/* Resizes a grid to w x h, keeping the cells that still fit. */
#ifdef NON_MATCHING
void board_grid_resize(BoardGrid *size, s32 w, s32 h) {
    BoardCell *cells = (BoardCell *)mem_alloc_zeroed(g_pool_set, -2, h * (w * 16), 0x10);
    s32 x;
    s32 y;

    for (y = 0; y < size->h; y++) {
        for (x = 0; x < size->w; x++) {
            if (x < w && y < h) {
                BoardCell *dst = &cells[x + y * w];
                BoardCell *src = &size->cells[x + y * size->w];

                dst->id = src->id;
                dst->flags = src->flags;
                dst->threatCount = src->threatCount;
                dst->threatActor = src->threatActor;
                dst->threatDamage = src->threatDamage;
                dst->unk08 = src->unk08;
                dst->unk0A = src->unk0A;
                dst->height = src->height;
                dst->unk0D = src->unk0D;
                dst->bits = src->bits;
            }
        }
    }
    Board_free(size->cells);
    size->cells = cells;
    size->w = w;
    size->h = h;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_grid_resize);
#endif

/* Sets the current grid's colour and the colour of the board's stage entry and of every entry
 * it made. */
void board_set_grid_color(Board *board, ColorRGBA color, s32 time, s32 mode) {
    BoardGrid *size = board->grids[board->gridIndex];
    s32 i;

    size->color.r = color.r;
    size->color.g = color.g;
    size->color.b = color.b;
    size->color.a = color.a;
    if (board->entrySlot >= 0) {
        actor_fade_color(Stage_entry(board->entrySlot), &color, time, mode);
    }
    for (i = 0; i < board->idCount; i++) {
        if (Board_isValid(board, i)) {
            actor_fade_color(Stage_entry(board->entrySlots[i]), &color, time, mode);
        }
    }
}

/* Makes a flat-shaded model of a board grid and returns its attribute set (script_op_board_stage_rebuild
 * gives it g_board->grids[0]). board_grid_build_mesh gives the triangles; a new igAttrSet gets the
 * blend function, texture state and lighting state turned off and an igGeometry with a triangle
 * geomattr (geomattr_create, three vertices each). Each triangle's vertex colour (alpha 0x80) comes
 * from its normal and the cell under its centre: a shade of 4 for a top face, 3 for a wall facing
 * x and 2 for one facing z (the sample point moved 5 units along that axis), times the per-channel
 * factors of the cell's tile set (high byte of the cell id, cases 3-11 of jtbl_004592A0; grey for
 * the others). The mesh buffer is freed afterwards. */
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_grid_make_model);

/* Marks the cells the actor can move to with cell flag 1: walks the steps of its move pattern
 * (g_range_patterns[actor 0x152], g_range_pattern_counts) from its own cell, which gets 0 at
 * byte 0x04, and marks each step whose tile board_tile_solid (or func_0036BEC0/func_0036BF10)
 * lets through and whose earlier step was reached. Called through the one-entry step tables of
 * board_move_range_update and board_move_range_show. */
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_mark_move_range);

/* Follows the actor's move path back from cell (x, z) and reports its steep ends: *flags gets bit 0
 * when the first step climbs 4 or more height steps above the actor's cell (the climb in *climb)
 * and bit 1 when the last step drops 4 or more onto (x, z) (the drop in *drop); 0 for the actor's
 * own cell or a path longer than 8 cells. The path runs through the steps of the actor's move
 * pattern (g_range_patterns[actor 0x152], dz turned for an owner other than 0) that board_mark_move_range left in
 * the cells: the step at cell byte 0x06 and the step it continues at 0x08 (0xFF for the first),
 * with the heights from cell byte 0x0C. script_op_actor_move_to_cell calls it. */
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_move_path_steep_ends);

/* Marks the cells the actor can attack with cell flag 0x10: the same walk as board_mark_move_range
 * over its attack pattern (g_range_patterns[actor 0x153]). Called through board_attack_range_update. */
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_mark_attack_range);

/* Marks the cells in reach of the actor's card effect with cell flag 0x40, from the card's
 * record in D_0041AB90 and the range patterns (tables D_004170D0 and D_00417130 pick the
 * pattern); the second argument is the pass (board_effect_range_update runs passes 0 and 1). */
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_mark_effect_range);

/* Sets cell flag 0x40 on every cell of the current grid whose id board_tile_solid counts: the
 * effect reach of a card that covers the whole board (card type 0x15 in board_effect_range_update). */
#ifdef NON_MATCHING
void board_mark_effect_range_all(Actor *actor, s32 arg1) {
    BoardCell *cell = g_board->cells;
    s32 i;

    for (i = 0; i < g_board->grids[g_board->gridIndex]->w * g_board->grids[g_board->gridIndex]->h;
         i++) {
        if (board_tile_solid(g_board, cell->id) > 0) {
            cell->flags |= 0x40;
        }
        cell++;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_mark_effect_range_all);
#endif

/* Marks with cell flag 0x80 the line of a direction-form card effect (record kind 3, through
 * board_effect_direction_update) that starts at the chosen direction cell D_004934EF/D_004934F0, which
 * ai_choose_effect_targets and ai_pick_effect_move set; the second argument is the pass, as in
 * board_mark_effect_range (tables D_004170D0 and D_00417130 give the pattern and its length).
 * First it clears bits.bit1 (byte 0x0E) of every cell and sets it on the cells of the other side's live actors
 * (16-31 for owner 0, else 0-15); a pattern's z steps are negated for owner 1.
 * Then it walks the pattern's 4-byte entries (dx, dz, -, next): the entry whose cell is in the
 * grid, board_tile_solid and the chosen cell gets 0x80, and the cells along its `next` chain get
 * 0x80 where they already have 0x40, the chain stopping after a cell with bits.bit1 (an enemy) unless
 * bit 7 of the record's byte 1 is set (the effect passes through). Card 0x115 picks its record by
 * level. The loop after the chain (entries after the chosen one) is not fully read. */
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_mark_effect_direction);

/* Clears cell flag 1 and every cell's mark, runs board_mark_move_range on actor `index`, sets board
 * flag 4 and rebuilds the board's highlight object at 0xC0 (handed to g_scene as kind 9). */
#ifdef NON_MATCHING
void board_move_range_show(u8 index) {
    Actor *actor = &g_board_actors[index];
    UnkActorStep1 steps[1] = { board_mark_move_range };
    Board *board = g_board;
    BoardCell *cell = board->cells;
    s32 i = 0;

    if (0 < board->grids[board->gridIndex]->w * board->grids[board->gridIndex]->h) {
        do {
            cell->flags &= ~1;
            i++;
            cell++;
        } while (i < board->grids[board->gridIndex]->w * board->grids[board->gridIndex]->h);
    }
    cell = g_board->cells;
    for (i = 0; i < g_board->grids[g_board->gridIndex]->w * g_board->grids[g_board->gridIndex]->h;
         i++) {
        cell->threatCount = 0xFF;
        cell->bits.bit0 = 0;
        cell->bits.bit1 = 0;
        cell++;
    }
    steps[0](actor);
    g_board->flags |= 4;
    if (g_board->moveRangeHighlight != NULL) {
        igRef<igObject> *ref;
        igObject *object;

        scene_attrset_remove_node(g_scene, 9, g_board->moveRangeHighlight);
        ref = &g_board->moveRangeHighlight;
        object = ref->_ptr;
        if (object != NULL) {
            igRef<igObject>::release(object);
        }
        ref->_ptr = NULL;
    }
    g_board->moveRangeHighlight = board_move_highlight_build(g_board, 1, 0, -1, 0x20000000, 0.1f);
    scene_attrset_add_node(g_scene, 9, g_board->moveRangeHighlight);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_move_range_show);
#endif

/* Clears cell flag 1 and every cell's mark (byte 0x04 = 0xFF, bits 0-1), then runs
 * board_mark_move_range on actor `index`; the step list is a local copy of the template D_00417150. */
#ifdef NON_MATCHING
void board_move_range_update(u8 index) {
    Actor *actor = &g_board_actors[index];
    UnkActorStep1 steps[1] = { board_mark_move_range };
    BoardCell *cell = g_board->cells;
    s32 i;

    for (i = 0; i < g_board->grids[g_board->gridIndex]->w * g_board->grids[g_board->gridIndex]->h;
         i++) {
        cell->flags &= ~1;
        cell++;
    }
    cell = g_board->cells;
    for (i = 0; i < g_board->grids[g_board->gridIndex]->w * g_board->grids[g_board->gridIndex]->h;
         i++) {
        cell->threatCount = 0xFF;
        cell->bits.bit0 = 0;
        cell->bits.bit1 = 0;
        cell++;
    }
    steps[0](actor);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_move_range_update);
#endif

/* The effect-reach counterpart of board_move_range_show: clears cell flags 0x40 and 0x80, runs the
 * effect steps of D_00417158 (board_mark_effect_range, or board_mark_effect_range_all for a whole-board card) on actor
 * `index` and rebuilds the board's highlight through board_highlight_build for g_scene. The
 * command menu (actor_can_use_card_effect) and the AI's effect choices call it. */
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_effect_range_show);

/* Runs board_effect_range_show on actor `index` with mode 0. */
void func_00364D50(u8 index) {
    board_effect_range_show(index, 0);
}

/* Clears cell flag 0x80 and, for a card whose kind (bits 12-14 of its record in D_0041AB90) is
 * 3, runs board_mark_effect_direction on actor `index` twice (0, then 1). Card 0x115 picks its record by
 * level, as battle_screen_actor_effect_text does. */
#ifdef NON_MATCHING
void board_effect_direction_update(u8 index) {
    Actor *actor = &g_board_actors[index];
    UnkActorStep steps[1] = { board_mark_effect_direction };
    BoardCell *cell = g_board->cells;
    s32 i;
    u16 kind;

    for (i = 0; i < g_board->grids[g_board->gridIndex]->w * g_board->grids[g_board->gridIndex]->h;
         i++) {
        cell->flags &= ~0x80;
        cell++;
    }
    kind = D_0041AB90[Actor_cardId(actor)].kind;
    if (kind == 3) {
        steps[0](actor, 0);
        steps[0](actor, 1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_effect_direction_update);
#endif

/* Clears cell flags 0x40 and 0x80 and every cell's mark, then runs the actor's step: the
 * second of the template D_00417168 once for a card of type 0x15, else the first with 0 and 1;
 * a card with flag 0x10 also clears flags 0x40/0x80 on the actor's own cell. */
#ifdef NON_MATCHING
void board_effect_range_update(Actor *actor) {
    UnkActorStep steps[2] = { board_mark_effect_range, board_mark_effect_range_all };
    BoardCell *cell = g_board->cells;
    s32 i;
    s32 x;
    s32 z;

    for (i = 0; i < g_board->grids[g_board->gridIndex]->w * g_board->grids[g_board->gridIndex]->h;
         i++) {
        cell->flags &= ~0xC0;
        cell++;
    }
    cell = g_board->cells;
    for (i = 0; i < g_board->grids[g_board->gridIndex]->w * g_board->grids[g_board->gridIndex]->h;
         i++) {
        cell->threatCount = 0xFF;
        cell->bits.bit0 = 0;
        cell->bits.bit1 = 0;
        cell++;
    }
    if (D_0041AB90[Actor_cardId(actor)].unk06_0 == 0x15) {
        steps[1](actor, 0);
    } else {
        steps[0](actor, 0);
        steps[0](actor, 1);
    }
    if (D_0041AB90[Actor_cardId(actor)].flags02 & 0x10) {
        x = actor->cur.pos.x / 10.0f;
        z = actor->cur.pos.z / 10.0f;
        g_board->cells[x + z * g_board->grids[g_board->gridIndex]->w].flags &= ~0xC0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_effect_range_update);
#endif

/* Clears cell flag 0x10 and, unless the actor's card has bit 3 of 0x10 set (mode 2 ignores
 * it) or byte 0x135 is 0, resets every cell's byte 0x05 to 0xFF and bits 0-1, runs
 * board_mark_attack_range on the actor and sets bit 0 of 0x155 when an active actor of another side (or
 * any side with game flag 0x43D) stands on a cell with flag 0x10, or hit_area_list_find_flagged reports
 * one. */
#ifdef NON_MATCHING
void board_attack_range_update(u8 index, u8 mode) {
    Actor *actor = &g_board_actors[index];
    UnkActorStep1 steps[1] = { board_mark_attack_range };
    Board *board = g_board;
    BoardCell *cell = board->cells;
    Actor *other;
    s32 i = 0;

    if (0 < board->grids[board->gridIndex]->w * board->grids[board->gridIndex]->h) {
        do {
            cell->flags &= ~0x10;
            i++;
            cell++;
        } while (i < board->grids[board->gridIndex]->w * board->grids[board->gridIndex]->h);
    }
    if (mode != 2 && actor->info->bits10.bit3) {
        return;
    }
    if (actor->unk135 == 0) {
        return;
    }
    cell = g_board->cells;
    i = 0;
    if (0 < g_board->grids[g_board->gridIndex]->w * g_board->grids[g_board->gridIndex]->h) {
        do {
            cell->threatActor = 0xFF;
            cell->bits.bit0 = 0;
            cell->bits.bit1 = 0;
            i++;
            cell++;
        } while (i < g_board->grids[g_board->gridIndex]->w * g_board->grids[g_board->gridIndex]->h);
    }
    steps[0](actor);
    actor->bits155.bit0 = 0;
    for (i = 0; i < 32; i++) {
        other = &g_board_actors[i];
        if (!(other->flags & 1)) {
            continue;
        }
        if (actor->info->owner != other->info->owner || flag_test(0x43D)) {
            UnkWorldPos pos(other->cur.pos);

            board = g_board;
            if (board->cells[board_cell_index_at(board, pos)].flags & 0x10) {
                actor->bits155.bit0 = 1;
                break;
            }
        }
    }
    if (!actor->bits155.bit0 && g_hit_areas != NULL && hit_area_list_find_flagged(g_hit_areas) > 0) {
        actor->bits155.bit0 = 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_attack_range_update);
#endif
