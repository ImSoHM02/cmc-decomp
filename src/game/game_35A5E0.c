#include "common.h"
#include "alchemy/igObject.h"
#include <string.h>
#include "game/actor.h"
#include "game/battle.h"
#include "game/options.h"
#include "game/stage.h"
#include "game/card.h"

/* The battle board at g_board (0x500 bytes, board_init constructs it, board_delete is its
 * deleting destructor; board_recreate recreates it): loading a board file into grids of 16-byte
 * cells, the stage entries the board made and their show, colour and alpha, the highlight
 * objects handed to g_scene, the board's geometry, and the per-actor steps that mark cells
 * (flags 1, 0x10, 0x40, 0x80 and the mark bytes at 0x04/0x05) for one actor, through
 * func_00362380 and its neighbours. What the marks mean in play is not settled yet.
 *
 * Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

typedef igRef<igObject> UnkObjRef;

typedef struct UnkVec3 {
    f32 x;
    f32 y;
    f32 z;
} UnkVec3;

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

/* A grid (0x58 bytes; func_003613E0 constructs it, board_grid_delete is its deleting destructor):
 * width, height, the cell data at 0x04 and a colour at 0x50. */
typedef struct BoardGrid {
    /* 0x00 */ u8 w;
    /* 0x01 */ u8 h;
    /* 0x02 */ char pad02[2];
    /* 0x04 */ void *data;
    /* 0x08 */ char lightColor[4]; /* the light board_grid_set_light sets */
    /* 0x0C */ char lightDir[0x10];
    /* 0x1C */ UnkColor unk1C;
    /* 0x20 */ UnkVec4 unk20;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ char pad38[0x18];
    /* 0x50 */ UnkColor color;
    /* 0x54 */ char pad54[4];
} BoardGrid;

/* The cell's bit byte at 0x0E (func_003646D0 sets bit 0 and bit 1; game_32B1C0 reads a 2-bit
 * kind at bits 2-3). Copied as one byte. */
typedef struct BoardCellBits {
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 kind : 2;
} BoardCellBits;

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
    /* 0x0E */ BoardCellBits bits;
    /* 0x0F: padding, not copied with the cell (board_grid_resize) */
} BoardCell;

/* The board's 8-byte timers at 0xFE (script opcode script_op_board_timers_step counts them down). */
typedef struct BoardTimer {
    /* 0x00 */ u8 used : 1;
    /* 0x01 */ char pad01[7];
} BoardTimer;

/* A counted list of an Alchemy object (count at 0x08). */
typedef struct UnkCountList {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ s32 count;
} UnkCountList;

/* An Alchemy object with a list at 0x1C (the board's reference at 0xE4). */
class AttrSetView : public igObject {
public:
    /* 0x08 */ char pad08[0x14];
    /* 0x1C */ UnkCountList *list;
};


/* The object entry_link_next returns for a stage entry's member at 0x120. */
typedef struct UnkEntryLink {
    /* 0x000 */ char pad000[0x120];
    /* 0x120 */ char unk120[4];
} UnkEntryLink;

/* A board file: offsets of its blocks. */
typedef struct UnkBoardData {
    /* 0x00 */ s32 offsets[4];
} UnkBoardData;

typedef void (*UnkActorStep1)(UnkActor *actor);
typedef void (*UnkActorStep)(UnkActor *actor, s32 arg1);

/* The objects of the table g_hit_areas (hit_area_delete is their deleting destructor). */
typedef struct UnkObj3A4780 UnkObj3A4780;

/* The board at g_board (0x500 bytes). */
typedef struct Board {
    /* 0x000 */ u32 flags;
    /* 0x004 */ BoardGrid *grids[8];
    /* 0x024 */ s32 gridIndex;
    /* 0x028 */ u8 unk28[8];
    /* 0x030 */ BoardCell *cells;
    /* 0x034 */ s32 unk34;
    /* 0x038 */ s32 unk38;
    /* 0x03C */ s32 unk3C;
    /* 0x040 */ s32 unk40;
    /* 0x044 */ u8 unk44;
    /* 0x045 */ u8 cameraMode; /* the camera state camera_set_state applies (game_2BFB00) */
    /* 0x046 */ u8 nextCameraMode; /* copied to cameraMode by script_op_camera_mode_apply */
    /* 0x047 */ u8 unk47;
    /* 0x048 */ u8 unk48;
    /* 0x049 */ char pad49[3];
    /* 0x04C */ s32 unk4C;
    /* 0x050 */ u8 unk50[4];
    /* 0x054 */ UnkColor *savedColors; /* one per entry in ids (board_save_colors) */
    /* 0x058 */ UnkObjRef ref58;
    /* 0x05C */ UnkObjRef ref5C;
    /* 0x060 */ UnkObjRef ref60;
    /* 0x064 */ UnkObjRef ref64;
    /* 0x068 */ UnkObjRef ref68;
    /* 0x06C */ UnkObjRef ref6C;
    /* 0x070 */ UnkObjRef ref70;
    /* 0x074 */ UnkObjRef ref74;
    /* 0x078 */ UnkObjRef ref78;
    /* 0x07C */ s32 unk7C;
    /* 0x080 */ UnkObjRef ref80;
    /* 0x084 */ UnkObjRef ref84;
    /* 0x088 */ s32 unk88;
    /* 0x08C */ char pad8C[0x20];
    /* 0x0AC */ IntList listAC;
    /* 0x0B4 */ IntList **cellLists; /* 16 per cell, one per layer (board_load) */
    /* 0x0B8 */ UnkObjRef refB8;
    /* 0x0BC */ UnkObjRef refBC;
    /* 0x0C0 */ UnkObjRef refC0;
    /* 0x0C4 */ UnkObjRef refC4;
    /* 0x0C8 */ s32 unkC8;
    /* 0x0CC */ IntList stageEntries; /* stage entries the script opcode script_op_board_parts_load adds */
    /* 0x0D4 */ u8 unkD4;
    /* 0x0D5 */ u8 unkD5;
    /* 0x0D6 */ char padD6[2];
    /* 0x0D8 */ s32 entrySlot; /* the board's own stage entry, -1 when none */
    /* 0x0DC */ s32 idCount;
    /* 0x0E0 */ s32 *entrySlots;
    /* 0x0E4 */ igRef<AttrSetView> refE4;
    /* 0x0E8 */ UnkObjRef refE8;
    /* 0x0EC */ UnkObjRef refEC;
    /* 0x0F0 */ UnkObjRef refF0;
    /* 0x0F4 */ s32 unkF4;
    /* 0x0F8 */ s32 unkF8;
    /* 0x0FC */ u8 unkFC;
    /* 0x0FD */ u8 unkFD;
    /* 0x0FE */ BoardTimer timers[128];
    /* 0x4FE */ char pad4FE[2];
    Board();
} Board;

extern "C" {
/* View: game_30A050 defines it with an s32 value (protos1 ruling). */
void msg_buf_put_u16(MsgBuf *buf, u16 value);

extern Board *g_board;
extern void *D_005055C0;
extern void *g_light_set;
extern void *g_scene;
extern UnkObj3A4780 **g_hit_areas;

void func_0014F610(void *p);
UnkObjRef func_002143F0(AttrSetView *owner, s32 index);
s32 stage_find_id(Stage *stage, const char *name, s32 arg2);
s32 stage_entry_create_data(Stage *stage, s32 arg1, s32 arg2, u32 flags, void *data, s32 size);
void stage_entry_stop(Stage *stage, s32 id);
void entry_chain_track_setup(UnkEntryLink *link, s32 arg1, s32 arg2, f32 r, f32 g, f32 b, f32 a);
s32 entry_link_flags(void *arg0);
UnkEntryLink *entry_link_next(void *arg0);
void scene_attrset_remove_node(void *arg0, s32 kind, igObject *object);
void func_00326140(void *arg0, s32 arg1);
void intlist_append(IntList *list, s32 value);
s32 intlist_get(IntList *list, s32 index);
void hit_area_delete(UnkObj3A4780 *obj, s32 flags);

void *operator_new(u32 size);
void func_0014F780(void *p);
IntNode *func_00341B00(IntNode *node, s32 flags);
IntList *__ct__7IntListFv(IntList *list);
IntList *__dt__7IntListFv(IntList *list, s32 flags);
void packet_put_box(MsgBuf *pkt, s32 x, s32 y, s32 w, s32 h);
void func_003A5010(void *p, s32 flags);

void board_recreate(void);
void board_destroy(void);
Board *board_init(Board *board);
Board *board_delete(Board *board, s32 flags);
void board_load(Board *board, u8 kind, s32 arg2, s32 arg3, UnkBoardData *data);
void board_clear(Board *board, s32 flags);
s32 board_name_number(const char *name);
void board_entry_link(Board *board, u16 id, s32 index);
void board_entry_unlink(Board *board, const char *name);
void board_cell_pos(UnkVec3 *out, Board *board, s32 x, s32 y);
void board_build_grids(Board *board, u8 *data);
void board_set_grid(Board *board, s32 index);
void board_grid_create(Board *board, void *data, s32 index);
void board_set_flags(Board *board, u32 mask, s32 mode);
void board_show(Board *board, s32 on);
void board_show_part(Board *board, s32 part);
void board_hide_part(Board *board, s32 part);
void board_set_color(Board *board, UnkColor *color, s32 arg2, s32 arg3);
void board_set_alpha(Board *board, s32 alpha, s32 arg2, s32 arg3);
void func_0035EA20(Board *board, s32 arg1, s32 arg2, s32 arg3);
void board_entry_set_color(Board *board, s32 i, UnkColor *color, s32 arg3, s32 arg4);
void board_entry_set_alpha(Board *board, s32 i, s32 alpha, s32 arg3, s32 arg4);
void board_cells_set_flags(Board *board, u16 mask);
void board_cells_keep_flags(Board *board, u16 mask);
UnkObjRef board_highlight_rebuild(Board *board, u32 flags, s32 arg3, s32 arg4);
UnkObjRef board_highlight_build(Board *board, s32 arg1, s32 arg2, s32 arg3, s32 arg4, f32 arg5);
UnkObjRef func_00367E90(Board *board, s32 arg1, s32 arg2, s32 arg3, u32 arg4, f32 arg5);
void scene_attrset_add_node(void *arg0, s32 kind, igObject *object);
void board_highlight_clear(Board *board);
void board_highlight_show(Board *board, s32 show);
UnkObjRef board_cell_geometry_update(Board *board, s32 arg1, s32 arg2, f32 arg3);
void board_save_colors(Board *board);
void board_restore_colors(Board *board);
void board_grid_set_light(BoardGrid *size, s32 slot);
void board_set_grid_color(Board *board, UnkColor color, s32 arg2, s32 arg3);
void func_00325D30(void *arg0, s32 arg1, void *arg2, void *arg3);
void actor_fade_color(StageEntry *entry, UnkColor *color, s32 arg2, s32 arg3);
void func_00363B20(UnkActor *actor, s32 arg1);
void func_003631A0(UnkActor *actor, s32 arg1);
void func_00364ED0(UnkActor *actor);
void func_00364820(u8 index, s32 arg1);
void func_00364D50(u8 index);
void func_00364420(u8 index);
void func_003646D0(u8 index);
void func_00364D60(u8 index);
void func_003651C0(u8 index, u8 mode);
void func_00362BF0(UnkActor *actor);
s32 func_003A4EF0(UnkObj3A4780 **table);
void func_00362380(UnkActor *actor);
void func_00363BD0(UnkActor *actor, s32 arg1);
s32 board_tile_solid(Board *board, u16 id);
BoardGrid *func_003613E0(void *mem, void *data, s32 arg2, s32 arg3);
BoardGrid *func_00360E80(void *mem, u8 *data);
void board_grid_resize(BoardGrid *size, s32 w, s32 h);
void board_add_terrain_bonus(Board *board);
void scene_set_clear_color(void *arg0, UnkColor color);
void fogset_set_color(DebugFont *view, UnkVec4 *range, s32 arg2, s32 arg3);
void fogset_set_range(DebugFont *view, s32 arg1, s32 arg2, f32 arg3, f32 arg4);
s32 flag_test(u16 flag);
s32 board_cell_index_at(Board *board, UnkWorldPos pos);
extern DebugFont *g_fog_set;
extern UnkTerrain D_004198EC;
extern UnkTerrain D_00419908;
extern UnkTerrain D_0041995C;
extern UnkTerrain D_00419978;
extern UnkTerrain D_004199B0;
BoardGrid *board_grid_delete(BoardGrid *size, s32 flags);

extern void *g_pool_set;
void *mem_alloc_zeroed(void *owner, s32 arg1, u32 size, s32 align);
void func_00338EA0(StageEntry *entry, s32 on);
void actor_show_part(StageEntry *entry, s32 arg1);
void actor_hide_part(StageEntry *entry, s32 arg1);
void func_00339E10(StageEntry *entry, UnkColor *color, s32 arg2, s32 arg3);
void func_0033A190(StageEntry *entry, u8 alpha, s32 arg2, s32 arg3);
void func_0033A450(StageEntry *entry, s32 arg1, s32 arg2, s32 arg3);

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

/* Deletes the board and the object at D_005055C0. */
void board_destroy(void) {
    if (D_005055C0 != NULL) {
        func_003A5010(D_005055C0, 1);
        D_005055C0 = NULL;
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
    board->ref84._ptr = NULL;
    __ct__7IntListFv(&board->listAC);
    board->refB8._ptr = NULL;
    board->refBC._ptr = NULL;
    board->refC0._ptr = NULL;
    board->refC4._ptr = NULL;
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
    board->unk40 = 0;
    board->unk44 = 0;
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
    board->unkF4 = 0;
    board->unkFD = 0;
    board->unkF8 = 0;
    board->unkFC = 0;
    board->refEC = NULL;
    board->refF0 = NULL;
    board->refB8 = NULL;
    board->refC4 = NULL;
    board->refBC = NULL;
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
        board->refC4.~igRef();
        board->refC0.~igRef();
        board->refBC.~igRef();
        board->refB8.~igRef();
        __dt__7IntListFv(&board->listAC, -1);
        board->ref84.~igRef();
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

INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", func_0035B070);

INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", func_0035C240);

/* Loads a board: creates its stage entry from the data's first block, builds the grid from the
 * second (board_build_grids) and, when the third block is larger than 0x400 bytes, one int list
 * per grid cell and layer (16 per cell) from 0xFF-terminated byte runs. */
#ifdef NON_MATCHING
void board_load(Board *board, u8 kind, s32 arg2, s32 arg3, UnkBoardData *data) {
    s32 offset = data->offsets[1] + 4;
    u8 *p;
    s32 i;
    s32 j;
    IntList *list;
    void *mem;

    board->entrySlot = stage_entry_create_data(g_stage, arg2, arg3, 0x60000020, (u8 *)data + data->offsets[0],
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
    board->unk44 = kind;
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
    UnkObj3A4780 **slot;
    StageEntry *entry;

    if (g_hit_areas != NULL) {
        for (i = 0; i < 64; i++) {
            slot = &g_hit_areas[i];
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
    func_00326140(g_light_set, board->unk40);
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
    if (board->refB8 != NULL) {
        scene_attrset_remove_node(g_scene, 9, board->refB8);
        board->refB8 = NULL;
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
    if (board->refC4 != NULL) {
        scene_attrset_remove_node(g_scene, 9, board->refC4);
        board->refC4 = NULL;
    }
    if (board->refBC != NULL) {
        scene_attrset_remove_node(g_scene, 9, board->refBC);
        board->refBC = NULL;
    }
    if (board->ref84 != NULL) {
        scene_attrset_remove_node(g_scene, 1, board->ref84);
        board->ref84 = NULL;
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

INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", func_0035D610);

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
        entry->track->unk24(0, 0, 0.0f, 0.0f, -2.0f, 0.0f);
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
void board_cell_pos(UnkVec3 *out, Board *board, s32 x, s32 y) {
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
    UnkColor color;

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
                size = func_00360E80(mem, data + start);
            }
            board->grids[i] = size;
        }
    }
    board->gridIndex = 0;
    board->cells = (BoardCell *)operator_new(
        board->grids[board->gridIndex]->w * board->grids[board->gridIndex]->h * 16);
    memcpy(board->cells, board->grids[0]->data,
           board->grids[board->gridIndex]->w * board->grids[board->gridIndex]->h * 16);
    color.r = board->grids[0]->unk1C.r;
    color.g = board->grids[0]->unk1C.g;
    color.b = board->grids[0]->unk1C.b;
    color.a = board->grids[0]->unk1C.a;
    scene_set_clear_color(g_light_set, color);
    board->unk40 = 0;
    board_grid_set_light(board->grids[0], board->unk40);
    size = board->grids[board->gridIndex];
    if (size->unk30 > 0.0f) {
        range = size->unk20;
        fogset_set_color(g_fog_set, &range, 0, 0);
        fogset_set_range(g_fog_set, 0, 0, board->grids[board->gridIndex]->unk30,
                      board->grids[board->gridIndex]->unk34);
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
    memcpy(board->cells, size->data, size->w * size->h * 16);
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
        size = func_003613E0(mem, data, 0, 0);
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
        func_00338EA0(Stage_entry(board->entrySlot), on);
    }
    for (i = 0; i < board->idCount; i++) {
        if (Board_isValid(board, i)) {
            func_00338EA0(Stage_entry(board->entrySlots[i]), on);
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
void board_set_color(Board *board, UnkColor *color, s32 arg2, s32 arg3) {
    s32 i;

    if (board->entrySlot >= 0) {
        func_00339E10(Stage_entry(board->entrySlot), color, arg2, arg3);
    }
    for (i = 0; i < board->idCount; i++) {
        if (Board_isValid(board, i)) {
            func_00339E10(Stage_entry(board->entrySlots[i]), color, arg2, arg3);
        }
    }
}

/* Sets the alpha of the board's stage entry and of every entry it made. */
void board_set_alpha(Board *board, s32 alpha, s32 arg2, s32 arg3) {
    s32 i;

    if (board->entrySlot >= 0) {
        func_0033A190(Stage_entry(board->entrySlot), alpha, arg2, arg3);
    }
    for (i = 0; i < board->idCount; i++) {
        if (Board_isValid(board, i)) {
            func_0033A190(Stage_entry(board->entrySlots[i]), alpha, arg2, arg3);
        }
    }
}

/* Calls func_0033A450 with the same arguments on the board's stage entry and on every entry it made. */
void func_0035EA20(Board *board, s32 arg1, s32 arg2, s32 arg3) {
    s32 i;

    if (board->entrySlot >= 0) {
        func_0033A450(Stage_entry(board->entrySlot), arg1, arg2, arg3);
    }
    for (i = 0; i < board->idCount; i++) {
        if (Board_isValid(board, i)) {
            func_0033A450(Stage_entry(board->entrySlots[i]), arg1, arg2, arg3);
        }
    }
}

/* Sets the colour of the entry the board made at `i`. */
void board_entry_set_color(Board *board, s32 i, UnkColor *color, s32 arg3, s32 arg4) {
    if (Board_isValid(board, i)) {
        func_00339E10(Stage_entry(board->entrySlots[i]), color, arg3, arg4);
    }
}

/* Sets the alpha of the entry the board made at `i`. */
void board_entry_set_alpha(Board *board, s32 i, s32 alpha, s32 arg3, s32 arg4) {
    if (Board_isValid(board, i)) {
        func_0033A190(Stage_entry(board->entrySlots[i]), alpha, arg3, arg4);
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
UnkObjRef board_highlight_rebuild(Board *board, u32 flags, s32 arg3, s32 arg4) {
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
    return UnkObjRef();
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
    if (board->refB8 != NULL) {
        scene_attrset_remove_node(g_scene, 9, board->refB8);
        board->refB8 = NULL;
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
                    cell->unk06 += D_0041995C.unk06;
                    break;
                case 0xB02:
                    cell->unk06 += D_00419978.unk06;
                    break;
                case 0x325:
                    cell->unk06 += D_004199B0.unk06;
                    break;
                case 0x600:
                case 0x601:
                case 0x602:
                    if (flag_test(0x43E)) {
                        cell->unk06 += D_00419908.unk06;
                    } else {
                        cell->unk06 += D_004198EC.unk06;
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

INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", func_0035F950);

INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", func_0035FE40);

INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", func_00360360);

INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", func_00360860);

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
            func_00339E10(g_stage->entries[board->entrySlots[i]], &board->savedColors[i], 0, 0);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", func_00360E80);

INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", func_003613E0);

/* The grid's deleting destructor. */
BoardGrid *board_grid_delete(BoardGrid *size, s32 flags) {
    if (size != NULL) {
        Board_free(size->data);
        if ((s16)flags > 0) {
            func_0014F780(size);
        }
    }
    return size;
}

/* Sets light `slot` of the stage light set g_light_set to the grid's light direction and colour. */
void board_grid_set_light(BoardGrid *size, s32 slot) {
    func_00325D30(g_light_set, slot, &size->lightDir, &size->lightColor);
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
                BoardCell *src = &((BoardCell *)size->data)[x + y * size->w];

                dst->id = src->id;
                dst->flags = src->flags;
                dst->unk04 = src->unk04;
                dst->unk05 = src->unk05;
                dst->unk06 = src->unk06;
                dst->unk08 = src->unk08;
                dst->unk0A = src->unk0A;
                dst->height = src->height;
                dst->unk0D = src->unk0D;
                dst->bits = src->bits;
            }
        }
    }
    Board_free(size->data);
    size->data = cells;
    size->w = w;
    size->h = h;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", board_grid_resize);
#endif

/* Sets the current grid's colour and the colour of the board's stage entry and of every entry
 * it made. */
void board_set_grid_color(Board *board, UnkColor color, s32 arg2, s32 arg3) {
    BoardGrid *size = board->grids[board->gridIndex];
    s32 i;

    size->color.r = color.r;
    size->color.g = color.g;
    size->color.b = color.b;
    size->color.a = color.a;
    if (board->entrySlot >= 0) {
        actor_fade_color(Stage_entry(board->entrySlot), &color, arg2, arg3);
    }
    for (i = 0; i < board->idCount; i++) {
        if (Board_isValid(board, i)) {
            actor_fade_color(Stage_entry(board->entrySlots[i]), &color, arg2, arg3);
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", func_00361BA0);

INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", func_00362380);

INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", func_00362940);

INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", func_00362BF0);

INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", func_003631A0);

/* Sets cell flag 0x40 on every cell of the current grid whose id board_tile_solid counts. */
#ifdef NON_MATCHING
void func_00363B20(UnkActor *actor, s32 arg1) {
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
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", func_00363B20);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", func_00363BD0);

/* Clears cell flag 1 and every cell's mark, runs func_00362380 on actor `index`, sets board
 * flag 4 and rebuilds the board's highlight object at 0xC0 (handed to g_scene as kind 9). */
#ifdef NON_MATCHING
void func_00364420(u8 index) {
    UnkActor *actor = &g_board_actors[index];
    UnkActorStep1 steps[1] = { func_00362380 };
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
        cell->unk04 = 0xFF;
        cell->bits.bit0 = 0;
        cell->bits.bit1 = 0;
        cell++;
    }
    steps[0](actor);
    g_board->flags |= 4;
    if (g_board->refC0 != NULL) {
        igRef<igObject> *ref;
        igObject *object;

        scene_attrset_remove_node(g_scene, 9, g_board->refC0);
        ref = &g_board->refC0;
        object = ref->_ptr;
        if (object != NULL) {
            igRef<igObject>::release(object);
        }
        ref->_ptr = NULL;
    }
    g_board->refC0 = func_00367E90(g_board, 1, 0, -1, 0x20000000, 0.1f);
    scene_attrset_add_node(g_scene, 9, g_board->refC0);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", func_00364420);
#endif

/* Clears cell flag 1 and every cell's mark (byte 0x04 = 0xFF, bits 0-1), then runs
 * func_00362380 on actor `index`; the step list is a local copy of the template D_00417150. */
#ifdef NON_MATCHING
void func_003646D0(u8 index) {
    UnkActor *actor = &g_board_actors[index];
    UnkActorStep1 steps[1] = { func_00362380 };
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
        cell->unk04 = 0xFF;
        cell->bits.bit0 = 0;
        cell->bits.bit1 = 0;
        cell++;
    }
    steps[0](actor);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", func_003646D0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", func_00364820);

/* Runs func_00364820 on actor `index` with 0. */
void func_00364D50(u8 index) {
    func_00364820(index, 0);
}

/* Clears cell flag 0x80 and, for a card whose kind (bits 12-14 of its record in D_0041AB90) is
 * 3, runs func_00363BD0 on actor `index` twice (0, then 1). Card 0x115 picks its record by
 * level, as func_00349300 does. */
#ifdef NON_MATCHING
void func_00364D60(u8 index) {
    UnkActor *actor = &g_board_actors[index];
    UnkActorStep steps[1] = { func_00363BD0 };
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
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", func_00364D60);
#endif

/* Clears cell flags 0x40 and 0x80 and every cell's mark, then runs the actor's step: the
 * second of the template D_00417168 once for a card of type 0x15, else the first with 0 and 1;
 * a card with flag 0x10 also clears flags 0x40/0x80 on the actor's own cell. */
#ifdef NON_MATCHING
void func_00364ED0(UnkActor *actor) {
    UnkActorStep steps[2] = { func_003631A0, func_00363B20 };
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
        cell->unk04 = 0xFF;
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
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", func_00364ED0);
#endif

/* Clears cell flag 0x10 and, unless the actor's card has bit 3 of 0x10 set (mode 2 ignores
 * it) or byte 0x135 is 0, resets every cell's byte 0x05 to 0xFF and bits 0-1, runs
 * func_00362BF0 on the actor and sets bit 0 of 0x155 when an active actor of another side (or
 * any side with game flag 0x43D) stands on a cell with flag 0x10, or func_003A4EF0 reports
 * one. */
#ifdef NON_MATCHING
void func_003651C0(u8 index, u8 mode) {
    UnkActor *actor = &g_board_actors[index];
    UnkActorStep1 steps[1] = { func_00362BF0 };
    Board *board = g_board;
    BoardCell *cell = board->cells;
    UnkActor *other;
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
            cell->unk05 = 0xFF;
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
    if (!actor->bits155.bit0 && g_hit_areas != NULL && func_003A4EF0(g_hit_areas) > 0) {
        actor->bits155.bit0 = 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_35A5E0", func_003651C0);
#endif
