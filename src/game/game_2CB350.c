#include "common.h"
#include "game/script.h"
#include "game/actor.h"
#include "game/stage.h"
#include "game/fogset.h"
#include "game/worldpos.h"

/* Event-script opcode handlers for the stage and the board (docs/game-engine.md, "Event
 * scripts"). Compiled as C++, so the func_XXXXXXXX names are declared extern "C" below.
 * The unit holds the last four entries of jtbl_00415500 (cursor jumps, the selected actor
 * g_selected_actor, the board markers g_board_markers) and two opcodes that pick a handler by their
 * sub-opcode g_script_subop: the board opcode script_op_board (jtbl_00415540: loading, showing,
 * colouring and filling the board and the stage entries of its slots) and the actor opcode
 * script_op_actor (jtbl_004155F0: adding, placing, showing and removing actors). Handlers read
 * their operands at code[pos], advance pos and return 1, or 0x80 to be called again; the
 * multi-step ones count their steps in g_script_data.step. */

/* The colour as the word scene_set_clear_color takes. */
typedef union ColorWord {
    UnkColor color;
    u32 word;
} ColorWord;

/* A grid of the board (view; game_35A5E0's BoardGrid). */
typedef struct BoardGrid {
    /* 0x00 */ u8 w;
    /* 0x01 */ u8 h;
    /* 0x02 */ char pad02[6];
    /* 0x08 */ UnkColor unk08;
    /* 0x0C */ f32 unk0C;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ char pad18[4];
    /* 0x1C */ UnkColor unk1C;
} BoardGrid;

/* A 16-byte cell of the board grid (view; game_35A5E0's BoardCell). */
typedef struct BoardCell {
    /* 0x00 */ u16 id;
    /* 0x02 */ u16 flags;
    /* 0x04 */ char pad04[8];
    /* 0x0C */ s8 height;
    /* 0x0D */ char pad0D[3];
} BoardCell;

/* The id list at StageEntry 0x16C (game_341B00's IntList). */
typedef struct UnkIdList {
    /* 0x00 */ void *head;
    /* 0x04 */ s32 count;
} UnkIdList;

struct Board;
extern "C" s8 board_cell_height_at(Board *board, UnkWorldPos pos);

/* The board at g_board (view; game_35A5E0 has the full one). */
typedef struct Board {
    /* World height of the cell under pos: every caller of board_cell_height_at scales its step count
     * by 1.25 (script_op_camera_target_actor_cell, func_00328AE0, board_actors_update_shadows, script_op_actors_restore_layout, actor_cell_marker_update,
     * board_marker_step). */
    f32 worldHeight(const UnkWorldPos &pos) { return 1.25f * board_cell_height_at(this, pos); }

    /* 0x000 */ u32 flags;
    /* 0x004 */ BoardGrid *grids[8];
    /* 0x024 */ s32 gridIndex;
    /* 0x028 */ char pad028[8];
    /* 0x030 */ BoardCell *cells;
    /* 0x034 */ char pad034[0xC];
    /* 0x040 */ s32 unk40;
    /* 0x044 */ char pad044[2];
    /* 0x046 */ u8 nextCameraMode;
    /* 0x047 */ char pad047[0x71];
    /* 0x0B8 */ igRef<igObject> refB8;
    /* 0x0BC */ char pad0BC[0x10];
    /* 0x0CC */ UnkIdList listCC; /* the entries script_op_board_parts_load loads, dropped together */
    /* 0x0D4 */ char pad0D4[4];
    /* 0x0D8 */ s32 entrySlot;
    /* 0x0DC */ s32 idCount;
    /* 0x0E0 */ s32 *entrySlots;
} Board;

/* What a clip holds at 0x1C (views of Clip). */
typedef struct UnkClipObj {
    /* 0x00 */ char pad00[0xC];
    /* 0x0C */ void *unkC;
} UnkClipObj;

typedef struct UnkClipView {
    /* 0x00 */ char pad00[0x1C];
    /* 0x1C */ UnkClipObj *obj;
} UnkClipView;

/* A 10-byte record of D_0048FF80, one per actor. */
typedef struct UnkActorRecord {
    /* 0x00 */ u16 id;
    /* 0x02 */ char pad02[8];
} UnkActorRecord;

extern "C" {

extern s32 (*jtbl_00415540[])(void);
extern s32 (*jtbl_004155F0[])(void);

extern UnkBits8 g_settings;
extern igVec4f D_00493650;
extern StageEntry *g_board_markers[4];
extern u16 g_selected_actor;
extern u8 g_board_marker_flags;
extern Board *g_board;
extern FogSet *g_fog_set;

s32 stage_find_entry(Stage *stage, StageEntry *entry);
s32 stage_entry_stop(Stage *stage, s32 slot);
void flag_clear(u16 flag);
s32 func_00328830(void);
void actor_remove(s32 arg0);
s32 actor_resolve_code(s32 code, s32 start);
StageEntry *actor_stage_entry(UnkActor *actor);
void func_0032E630(s32 arg0, s32 arg1, s32 arg2);
s32 track_check_end(Track *track);
void func_00338610(StageEntry *entry, u32 value, s32 arg);
void func_00338EA0(StageEntry *entry, s32 arg1);
void actor_set_clip(StageEntry *entry, s32 arg1);
void board_clear(Board *board, s32 flags);
void board_set_grid(Board *board, s32 index);
void board_show(Board *board, s32 on);
void board_show_part(Board *board, s32 arg1);
void board_hide_part(Board *board, s32 arg1);
void board_set_color(Board *board, UnkColor *color, s32 arg2, s32 arg3);
void board_set_alpha(Board *board, s32 alpha, s32 arg2, s32 arg3);
void func_0035EA20(Board *board, UnkColor *color, s32 arg2, s32 arg3);
void board_entry_set_color(Board *board, s32 i, UnkColor *color, s32 arg3, s32 arg4);
void board_entry_set_alpha(Board *board, s32 i, s32 alpha, s32 arg3, s32 arg4);
void board_highlight_clear(Board *board);
void board_highlight_show(Board *board, s32 on);
void func_003654B0(s32 arg0);
void func_003654C0(s32 arg0);
void cam_anim_set_clip(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void fogset_set_color(FogSet *view, igVec4f *range, s32 arg2, s32 arg3);
void fogset_set_range(FogSet *view, s32 arg1, s32 arg2, f32 arg3, f32 arg4);

extern u8 g_pads;
extern u8 D_004866A8;
extern void *g_scene;
extern u8 D_0048FDB4;
extern u16 D_0048FDB8;
extern u8 D_0048FDBC;
extern s32 D_0048FDD0;
extern UnkActorRecord D_0048FF80[];
extern f32 D_004FE940;
extern f32 D_004FE944;
extern f32 D_004FE948;
extern void **g_light_set;
void *operator_new(u32 size);
void pad_vibrate(void *obj, u8 a, s64 time, u8 b);
s32 stage_entry_create(Stage *stage, s32 arg1, s32 record, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void func_002DB680(void);
s32 node_visit_tree(void *list, void *meta, void *(*callback)(void *), s32 arg);
void *scene_node_clear_bound(void *node);
s32 flag_test(u16 flag);
s32 flag_get_number(u16 first, u16 count);
void scene_attrset_add_node(void *arg0, s32 kind, igObject *object);
void scene_attrset_remove_node(void *arg0, s32 kind, igObject *object);
u16 func_0032C5C0(u16 id, s32 arg1);
u8 actor_spawn(u8 slot, s32 entryIndex, s32 flags);
u32 scene_is_built(StageEntry *entry);
void func_003651C0(u8 index, s32 mode);
igRef<igObject> func_003687C0(Board *board, s32 arg1, s32 arg2, s32 arg3, u32 arg4, f32 arg5);
void func_00377E30(UnkActor *actor, s32 state, s32 sub, s32 arg3, s32 arg4, f32 x, f32 y, f32 z, f32 w);
void func_002B03F0(StageEntry *entry, igVec4f *pos, s32 arg2, s32 arg3);
s32 func_002B13B0(UnkCamNode *node);
void entry_chain_resume(StageEntry *entry);
void entry_chain_pause(StageEntry *entry);
void func_003255E0(void *obj, UnkColor *color, s32 arg2, s32 arg3);
void func_003257C0(void *obj, f32 arg1, f32 arg2, f32 arg3);
void scene_set_clear_color(void **set, u32 color);
void func_0032D640(u8 cell, f32 *pos, f32 angle);
void actor_show(u8 slot, s32 on);
s32 actor_find_by_owner(s32 owner, s32 start);
void actor_show_part(StageEntry *entry, u8 part);
void actor_hide_part(StageEntry *entry, u8 part);
void func_0033A190(StageEntry *entry, u8 alpha, s32 arg2, s32 arg3);
void __dt__7IntNodeFv(void *node, s32 flags);
UnkIdList *__ct__7IntListFv(UnkIdList *list);
void __dt__7IntListFv(UnkIdList *list, s32 flags);
s32 intlist_append(UnkIdList *list, s32 value);
s32 intlist_get(UnkIdList *list, s32 i);
s32 func_002B17D0(s32 arg0, u16 arg1, u16 arg2);
s32 func_002B1F30(s32 handle);
s32 func_002B1EA0(s32 handle);
s32 stage_entry_create_data(Stage *stage, s32 slot, s32 owner, u32 flags, void *arg4, s32 arg5);
void func_0014F610(void *p);
s32 func_00366360(BoardCell *cell);
s32 func_003663B0(BoardCell *cell);
void board_cell_effect_start(f32 *pos, u8 arg);
void actor_set_flags(UnkActor *actor, s32 value, s8 arg);
void actor_set_alpha(UnkActor *actor, u8 arg1, s32 arg2, s32 arg3);

s32 script_op_jump_if_selected(void); s32 script_op_jump_on_cursor(void); s32 script_op_markers_release(void); s32 script_op_select_actor(void);
s32 script_op_board(void); s32 script_op_415540_0(void); s32 script_op_board_show(void); s32 script_op_board_slot_show(void);
s32 script_op_board_entry_load(void); s32 script_op_board_load(void); s32 script_op_board_parts_load(void); s32 script_op_415540_6(void);
s32 script_op_board_slots_link(void); s32 script_op_415540_8(void); s32 script_op_415540_9(void); s32 script_op_415540_10(void);
s32 script_op_415540_11(void); s32 script_op_board_fill_cells(void); s32 script_op_415540_13(void); s32 script_op_415540_14(void);
s32 script_op_415540_15(void); s32 script_op_board_new_ref(void); s32 script_op_board_highlight_clear(void); s32 script_op_415540_18(void);
s32 script_op_board_slot_wait(void); s32 script_op_board_clear(void); s32 script_op_415540_21(void); s32 script_op_415540_22(void);
s32 script_op_fog_off(void); s32 script_op_415540_24(void); s32 script_op_board_cell_effect(void); s32 script_op_board_set_color(void);
s32 script_op_board_set_alpha(void); s32 script_op_415540_28(void); s32 script_op_board_flagged_alpha(void); s32 script_op_board_show_part(void);
s32 script_op_board_slots_show_part(void); s32 script_op_board_slots_move(void); s32 script_op_board_slots_set_color(void); s32 script_op_board_slots_set_alpha(void);
s32 script_op_415540_35(void); s32 script_op_415540_36(void); s32 script_op_board_apply_size(void); s32 script_op_415540_38(void);
s32 script_op_board_highlight(void); s32 script_op_board_set_grid(void); s32 script_op_415540_41(void); s32 script_op_board_slot_clip(void);
s32 script_op_board_slot_add_cells(void); s32 script_op_actor(void); s32 script_op_actor_add(void); s32 script_op_actor_place(void);
s32 script_op_actor_show(void); s32 script_op_actor_snap_to_cell(void); s32 script_op_actor_state(void); s32 script_op_actor_wait(void);
s32 script_op_actor_set_flags(void); s32 script_op_actor_remove(void); s32 script_op_actor_track_run(void); s32 script_op_4155F0_9(void);
s32 script_op_4155F0_10(void); s32 script_op_4155F0_11(void); s32 script_op_actor_set_alpha(void);

}

/* Whether slot `i` of the board's entry ids holds an entry (game_35A5E0). */
static inline bool Board_isValid(Board *board, s32 i) {
    return i >= 0 && i < board->idCount && board->entrySlots[i] >= 0;
}

/* The stage entry of an id, none for a negative id (game_35A5E0). */
static inline StageEntry *Stage_entry(s32 id) {
    if (id < 0) {
        return NULL;
    }
    return g_stage->entries[id];
}

/* The stage entry of a board slot, none for a negative id; the slot is read twice. */
static inline StageEntry *Board_entry(Board *board, s32 i) {
    if (board->entrySlots[i] < 0) {
        return NULL;
    }
    return g_stage->entries[board->entrySlots[i]];
}

/* Jumps by the signed 16-bit offset op[1..2] when actor code op[0] resolves to the selected
 * actor g_selected_actor (after a cursor hit test, func_00328830); otherwise skips its 3 bytes. */
s32 script_op_jump_if_selected(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 actor = actor_resolve_code(op[0], 0);

    func_00328830();
    if (actor == g_selected_actor) {
        g_script_data.pos += 1;
        g_script_data.pos += (s16)((op[2] << 8) | op[1]);
        return 1;
    }
    g_script_data.pos += 3;
    return 1;
}

/* Three-way jump on the cursor hit test func_00328830: results 1 and 4 take the offset at
 * op[2..3], 2 the one at op[4..5], anything else the one at op[0..1]. */
s32 script_op_jump_on_cursor(void) {
    u8 *op = g_script_data.code + g_script_data.pos;

    switch (func_00328830()) {
    case 1:
    case 4:
        g_script_data.pos = (s16)((op[3] << 8) | op[2]);
        g_script_data.pos += 4;
        return 1;
    case 2:
        g_script_data.pos = (s16)((op[5] << 8) | op[4]);
        g_script_data.pos += 6;
        return 1;
    default:
        g_script_data.pos = (s16)((op[1] << 8) | op[0]);
        g_script_data.pos += 2;
        return 1;
    }
}

/* Releases the four stage entries the script holds. */
s32 script_op_markers_release(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (g_board_markers[i]) {
            stage_entry_stop(g_stage, stage_find_entry(g_stage, g_board_markers[i]));
            g_board_markers[i] = 0;
        }
    }
    g_board_marker_flags = 0;
    return 1;
}

/* Selects an actor: g_selected_actor = actor_resolve_code(op[0], 0). */
s32 script_op_select_actor(void) {
    g_selected_actor = actor_resolve_code(g_script_data.code[g_script_data.pos], 0);
    g_script_data.pos += 1;
    return 1;
}

/* The board opcode: calls the handler of jtbl_00415540 that the sub-opcode g_script_subop (the
 * instruction's first operand byte) picks, and returns what it returns. */
s32 script_op_board(void) {
    return jtbl_00415540[g_script_data.args[0]]();
}

s32 script_op_415540_0(void) {
    return 1;
}

/* Shows (op[0] != 0) or hides the board. */
s32 script_op_board_show(void) {
    u8 on = g_script_data.code[g_script_data.pos] ? 1 : 0;

    board_show(g_board, on);
    g_script_data.pos += 1;
    return 1;
}

#ifdef NON_MATCHING
/* Shows or hides the stage entry of board slot op[0]. */
s32 script_op_board_slot_show(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 on = op[1] ? 1 : 0;
    s32 i = op[0];
    Board *board = g_board;

    if (Board_isValid(board, i)) {
        func_00338EA0(Stage_entry(board->entrySlots[i]), on);
    }
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", script_op_board_slot_show);
#endif

/* Multi-step, read from the m2c draft only: with op[0] bit 7 clear it creates a stage entry for
 * board entry n = op[0] & 0x7F (file op[2..3] of group op[1], kept in the board's word array at
 * 0x8C), waits for it, links it to the board under id 0x64 + n (board_entry_link) and shows the
 * board, hiding again the entries that were hidden; with bit 7 set it unlinks it
 * (board_entry_unlink) and stops it. */
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", script_op_board_entry_load);

/* Multi-step: asks the archive for a file (func_002B17D0), waits for it, builds the board from it
 * (board_load), waits for the board's entry and shows the board; the marker position
 * D_004FE940 is reset at the start. */
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", script_op_board_load);

#ifdef NON_MATCHING
/* Loads a stage entry for each piece of a packed table (or, with op[0] zero, drops the board's
 * list of them). */
s32 script_op_board_parts_load(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 on = op[0] ? 1 : 0;
    s32 group = op[1];
    s32 id = (u16)(op[2] | (op[3] << 8));
    s32 i;

    if (on) {
        switch (g_script_data.step) {
        case 0:
            g_script_data.regs[0].w = func_002B17D0(0, group, id);
            g_script_data.step += 1;
            break;
        case 1:
            if (func_002B1F30(g_script_data.regs[0].w) == 0) {
                break;
            }
            g_script_data.regs[1].w = 0;
            g_script_data.regs[3].w = func_002B1EA0(g_script_data.regs[0].w);
            g_script_data.step += 1;
        case 2: {
            u8 *data = (u8 *)g_script_data.regs[3].w;
            s32 start;
            s32 end;

            start = ((s32 *)data)[g_script_data.regs[1].w] + g_script_data.regs[1].w * 4;
            end = ((s32 *)data)[g_script_data.regs[1].w + 1] + (g_script_data.regs[1].w + 1) * 4;
            if (start == end) {
                g_script_data.step = 4;
            } else {
                s32 size = end - start;

                g_script_data.regs[2].w = stage_entry_create_data(g_stage, -1,
                    (id | ((u8)group << 16 | g_script_data.regs[1].w << 24)) & 0x7FFFFFFF, 0, data + start, size);
                g_script_data.step += 1;
            }
            break;
        }
        case 3:
            if (scene_is_built(g_stage->entries[g_script_data.regs[2].w])) {
                actor_set_clip(g_stage->entries[g_script_data.regs[2].w], 9);
                intlist_append(&g_board->listCC, g_script_data.regs[2].w);
                g_script_data.regs[1].w++;
                g_script_data.step = 2;
            }
            break;
        case 4:
            if (g_script_data.regs[3].w != 0) {
                func_0014F610((void *)g_script_data.regs[3].w);
            }
            g_script_data.pos += 4;
            return 0x81;
        }
    } else {
        UnkIdList *list;

        i = 0;
        if (0 < g_board->listCC.count) {
            do {
                stage_entry_stop(g_stage, intlist_get(&g_board->listCC, i));
                i++;
            } while (i < g_board->listCC.count);
        }
        list = &g_board->listCC;
        __dt__7IntNodeFv(list->head, 1);
        list->head = NULL;
        list->count = 0;
        g_script_data.pos += 1;
        return 0x81;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", script_op_board_parts_load);
#endif

/* Board opcode not read yet: it sets track slots of stage entries (entry_chain_track_setup) along their
 * chains (entry_link_flags, entry_link_next). */
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", script_op_415540_6);

#ifdef NON_MATCHING
/* Reads a list of board slots ended by 0xFF and gives the entry of each slot the list of the
 * others. */
s32 script_op_board_slots_link(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 count;
    u8 slots[256];
    s32 i;

    for (count = 0; op[count] != 0xFF; count++) {
        slots[count] = op[count];
    }
    for (i = 0; i < count; i++) {
        s32 id = g_board->entrySlots[slots[i]];

        if (id >= 0) {
            StageEntry *entry = g_stage->entries[id];

            if (entry != NULL) {
                UnkIdList *list = (UnkIdList *)entry->unk16C;
                s32 j;

                if (list != NULL) {
                    __dt__7IntNodeFv(list->head, 1);
                    list->head = NULL;
                    list->count = 0;
                } else {
                    list = (UnkIdList *)operator_new(8);
                    if (list != NULL) {
                        list = __ct__7IntListFv(list);
                    }
                    entry->unk16C = (s32)list;
                }
                for (j = 0; j < count; j++) {
                    if (i != j) {
                        intlist_append((UnkIdList *)entry->unk16C, g_board->entrySlots[slots[j]]);
                    }
                }
            }
        }
    }
    g_script_data.pos += count + 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", script_op_board_slots_link);
#endif

#ifdef NON_MATCHING
/* Calls func_00338610 on the stage entries of board slots op[0]..op[1]. */
s32 script_op_415540_8(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u32 value = op[3] | (op[4] << 8) | (op[5] << 16) | (op[6] << 24);
    s32 last = op[1];
    s32 i = op[0];
    u8 arg = op[2];
    s32 k;

    for (k = i; k <= last; k++) {
        func_00338610(g_stage->entries[g_board->entrySlots[k]], value, arg);
    }
    g_script_data.pos += 7;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", script_op_415540_8);
#endif

/* Sets the board byte 0x46 to op[0]; what the byte does is not known yet. */
s32 script_op_415540_9(void) {
    g_board->nextCameraMode = g_script_data.code[g_script_data.pos];
    g_script_data.pos += 1;
    return 1;
}

/* Passes op[0] to func_003654B0, which is empty in this build. */
s32 script_op_415540_10(void) {
    func_003654B0(g_script_data.code[g_script_data.pos]);
    g_script_data.pos += 1;
    return 1;
}

/* Passes op[0] to func_003654C0, which is empty in this build. */
s32 script_op_415540_11(void) {
    func_003654C0(g_script_data.code[g_script_data.pos]);
    g_script_data.pos += 1;
    return 1;
}

#ifdef NON_MATCHING
/* Fills a rectangle of board cells with one cell id, and sets flag 0x20 where the two tests
 * say so. */
s32 script_op_board_fill_cells(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s16 x0 = (op[1] << 8) | op[0];
    s16 x1 = (op[5] << 8) | op[4];
    s16 y1 = (op[7] << 8) | op[6];
    u16 id = (op[9] << 8) | op[8];
    s32 y;
    s32 x;

    for (y = (s16)((op[3] << 8) | op[2]); y <= y1; y++) {
        for (x = x0; x <= x1; x++) {
            BoardCell *cell = &g_board->cells[x + y * g_board->grids[g_board->gridIndex]->w];

            cell->id = id;
            cell->flags &= ~0x20;
            if (func_00366360(cell) && !func_003663B0(cell)) {
                cell->flags |= 0x20;
            }
        }
    }
    g_script_data.pos += 10;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", script_op_board_fill_cells);
#endif

s32 script_op_415540_13(void) {
    return 1;
}

s32 script_op_415540_14(void) {
    return 1;
}

s32 script_op_415540_15(void) {
    return 1;
}

/* Makes a new reference for the board from an actor's attack, and registers it (kind 9). */
s32 script_op_board_new_ref(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 slot;
    UnkActor *actor;
    u16 count;

    g_script_data.pos = 3;
    slot = actor_resolve_code(op[0], 0);
    actor = &g_board_actors[slot];
    count = func_0032C5C0(actor->skills[actor->attackIndex].id, 0x11);
    func_003651C0(slot, 0);
    if (count < 2) {
        g_board->flags |= 8;
    } else {
        g_board->flags |= 0x2000;
    }
    if (g_board->refB8 != NULL) {
        igRef<igObject> *ref;
        igObject *object;

        scene_attrset_remove_node(g_scene, 9, g_board->refB8);
        ref = &g_board->refB8;
        object = ref->_ptr;
        if (object != NULL) {
            igRef<igObject>::release(object);
        }
        ref->_ptr = NULL;
    }
    g_board->refB8 = func_003687C0(g_board, 0x10, 0, -1, 0x20000000, 0.1f);
    scene_attrset_add_node(g_scene, 9, g_board->refB8);
    g_board->flags |= 8;
    return 1;
}

/* Clears the board's highlight. */
s32 script_op_board_highlight_clear(void) {
    board_highlight_clear(g_board);
    g_board->flags &= ~0x2008;
    return 1;
}

s32 script_op_415540_18(void) {
    return 1;
}

#ifdef NON_MATCHING
/* Waits for the track of the stage entry of board slot op[0]. */
s32 script_op_board_slot_wait(void) {
    Board *board = g_board;
    s32 i = g_script_data.code[g_script_data.pos];

    if (Board_isValid(board, i) && !track_check_end(Stage_entry(board->entrySlots[i])->track)) {
        return 0x80;
    }
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", script_op_board_slot_wait);
#endif

/* Clears the board (board_clear(g_board, 0)) and flag 0x4A5. */
s32 script_op_board_clear(void) {
    board_clear(g_board, 0);
    flag_clear(0x4A5);
    return 1;
}

/* Skips a 1-byte operand and does nothing else. */
s32 script_op_415540_21(void) {
    g_script_data.pos += 1;
    return 1;
}

s32 script_op_415540_22(void) {
    return 1;
}

#ifdef NON_MATCHING
/* Turns the fog off: range D_00493650, distances 10000, flag 1 of g_fog_set cleared and its
 * state disabled. */
s32 script_op_fog_off(void) {
    igVec4f range = D_00493650;

    fogset_set_color(g_fog_set, &range, 0, 0);
    fogset_set_range(g_fog_set, 0, 0, 10000.0f, 10000.0f);
    g_fog_set->flags &= ~1;
    g_fog_set->state->setEnabled(false);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", script_op_fog_off);
#endif

s32 script_op_415540_24(void) {
    return 1;
}

#ifdef NON_MATCHING
/* Starts an effect at a board cell (op[0] != 0) or at the saved position, then waits for the
 * camera node. */
s32 script_op_board_cell_effect(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    f32 pos[3];
    f32 x;
    f32 z;
    f32 y;
    u8 arg;

    switch (g_script_data.step) {
    case 0:
        if (op[0]) {
            Board *board = g_board;
            u8 cy = op[2];
            u8 cx = op[1];

            x = cx * 10 + 5;
            z = cy * 10 + 5;
            y = 1.25f * board->cells[cx + cy * board->grids[board->gridIndex]->w].height;
            arg = op[3];
            g_script_data.pos += 4;
        } else {
            x = D_004FE940;
            arg = op[1];
            y = D_004FE944;
            z = D_004FE948;
            g_script_data.pos += 2;
        }
        pos[0] = x;
        pos[1] = y;
        pos[2] = z;
        board_cell_effect_start(pos, arg);
        g_script_data.step += 1;
        break;
    case 1:
        if (!func_002B13B0(g_camera)) {
            return 1;
        }
        break;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", script_op_board_cell_effect);
#endif

#ifdef NON_MATCHING
/* Sets the board's colour (op[0..3] as r, g, b, a) with two 16-bit operands, probably a time
 * and a mode. */
s32 script_op_board_set_color(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 g = op[1];
    u8 b = op[2];
    u8 a = op[3];
    s32 arg2 = (u16)(op[4] | (op[5] << 8));
    s32 arg3 = (u16)(op[6] | (op[7] << 8));
    UnkColor color;

    color.r = op[0];
    color.g = g;
    color.b = b;
    color.a = a;
    board_set_color(g_board, &color, arg2, arg3);
    g_script_data.pos += 8;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", script_op_board_set_color);
#endif

#ifdef NON_MATCHING
/* Sets the board's alpha op[0] with two 16-bit operands, probably a time and a mode. */
s32 script_op_board_set_alpha(void) {
    u8 *op = g_script_data.code + g_script_data.pos;

    board_set_alpha(g_board, (u8)op[0], (u16)(op[1] | (op[2] << 8)), (u16)(op[3] | (op[4] << 8)));
    g_script_data.pos += 5;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", script_op_board_set_alpha);
#endif

/* Passes a colour (op[0..2] as r, g, b) and two 16-bit operands to func_0035EA20, which
 * forwards them to func_0033A450 on the board's stage entry and every entry it made. */
s32 script_op_415540_28(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 g = op[1];
    u8 b = op[2];
    s32 arg2 = (u16)(op[3] | (op[4] << 8));
    s32 arg3 = (u16)(op[5] | (op[6] << 8));
    UnkColor color;

    color.r = op[0];
    color.g = g;
    color.b = b;
    color.a = 0x80;
    func_0035EA20(g_board, &color, arg2, arg3);
    g_script_data.pos += 7;
    return 1;
}

#ifdef NON_MATCHING
/* Sets the alpha of every stage entry of the board that has flag 0x80000. */
s32 script_op_board_flagged_alpha(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 count = g_board->idCount;
    u8 alpha = op[0];
    u16 arg2 = op[1] | (op[2] << 8);
    u16 arg3 = op[3] | (op[4] << 8);
    s32 i;

    for (i = 0; i < count; i++) {
        StageEntry *entry = Board_entry(g_board, i);

        if (entry != NULL && (entry->flags & 0x80000)) {
            func_0033A190(entry, alpha, arg2, arg3);
        }
    }
    g_script_data.pos += 5;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", script_op_board_flagged_alpha);
#endif

/* Shows (op[1] != 0) or hides part op[0] of the board. */
s32 script_op_board_show_part(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 code = op[0];
    u8 on = op[1] ? 1 : 0;

    if (on) {
        board_show_part(g_board, code);
    } else {
        board_hide_part(g_board, code);
    }
    g_script_data.pos += 2;
    return 1;
}

#ifdef NON_MATCHING
/* Shows (op[3] != 0) or hides part op[2] of the board entries op[0]..op[1]. */
s32 script_op_board_slots_show_part(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i = op[0];
    u8 last = op[1];
    u8 part = op[2];
    u8 show = op[3] ? 1 : 0;

    for (; i <= last; i++) {
        StageEntry *entry = Board_entry(g_board, i);

        if (show) {
            actor_show_part(entry, part);
        } else {
            actor_hide_part(entry, part);
        }
    }
    g_script_data.pos += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", script_op_board_slots_show_part);
#endif

#ifdef NON_MATCHING
/* Moves the board entries op[0]..op[1] to a position in hundredths. */
s32 script_op_board_slots_move(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    f32 x = (s16)(u16)(op[2] | (op[3] << 8)) / 100.0f;
    f32 y = (s16)(u16)(op[4] | (op[5] << 8)) / 100.0f;
    f32 z = (s16)(u16)(op[6] | (op[7] << 8)) / 100.0f;
    s32 last = op[1];
    u8 first = op[0];
    s32 arg2 = (u16)(op[8] | (op[9] << 8));
    s32 arg3 = (u16)(op[10] | (op[11] << 8));
    s32 i;

    for (i = first; i <= last; i++) {
        if (Board_isValid(g_board, i)) {
            StageEntry *entry = Stage_entry(g_board->entrySlots[i]);
            igVec4f pos;

            pos.x = x;
            pos.y = y;
            pos.z = z;
            pos.w = 1.0f;
            func_002B03F0(entry, &pos, arg2, arg3);
        }
    }
    g_script_data.pos += 12;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", script_op_board_slots_move);
#endif

#ifdef NON_MATCHING
/* Calls board_entry_set_color with a colour on board slots op[0]..op[1]. */
s32 script_op_board_slots_set_color(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i = op[0];
    s32 last = op[1];
    s32 arg2 = (u16)(op[6] | (op[7] << 8));
    s32 arg3 = (u16)(op[8] | (op[9] << 8));
    UnkColor color;

    color.r = op[2];
    color.g = op[3];
    color.b = op[4];
    color.a = op[5];
    for (; i <= last; i++) {
        board_entry_set_color(g_board, i, &color, arg2, arg3);
    }
    g_script_data.pos += 10;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", script_op_board_slots_set_color);
#endif

#ifdef NON_MATCHING
/* Calls board_entry_set_alpha on board slots op[0]..op[1]. */
s32 script_op_board_slots_set_alpha(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i = op[0];
    s32 last = op[1];
    u8 alpha = op[2];
    s32 arg2 = (u16)(op[3] | (op[4] << 8));
    s32 arg3 = (u16)(op[5] | (op[6] << 8));

    for (; i <= last; i++) {
        board_entry_set_alpha(g_board, i, alpha, arg2, arg3);
    }
    g_script_data.pos += 7;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", script_op_board_slots_set_alpha);
#endif

/* Skips a 5-byte operand and does nothing else. */
s32 script_op_415540_35(void) {
    g_script_data.pos += 5;
    return 1;
}

/* Skips a 1-byte operand and does nothing else. */
s32 script_op_415540_36(void) {
    g_script_data.pos += 1;
    return 1;
}

/* Applies the current size's colours and floats to the board's object (op[0] == 0). */
s32 script_op_board_apply_size(void) {
    if (g_script_data.code[g_script_data.pos] == 0) {
        Board *board = g_board;
        void *obj = g_light_set[board->unk40];
        BoardGrid *size = board->grids[board->gridIndex];
        UnkColor color;
        ColorWord color2;

        color.r = size->unk08.r;
        color.g = size->unk08.g;
        color.b = size->unk08.b;
        color.a = size->unk08.a;
        func_003255E0(obj, &color, 0, 0);
        size = g_board->grids[g_board->gridIndex];
        func_003257C0(obj, size->unk0C, size->unk10, size->unk14);
        size = g_board->grids[g_board->gridIndex];
        color2.color.r = size->unk1C.r;
        color2.color.g = size->unk1C.g;
        color2.color.b = size->unk1C.b;
        color2.color.a = size->unk1C.a;
        scene_set_clear_color(g_light_set, color2.word);
    }
    g_script_data.pos += 1;
    return 1;
}

/* Skips an 8-byte operand and does nothing else. */
s32 script_op_415540_38(void) {
    g_script_data.pos += 8;
    return 1;
}

/* Sets or clears bit 5 of g_settings and tells the board bit 4 and bit 5. */
s32 script_op_board_highlight(void) {
    if (g_script_data.code[g_script_data.pos]) {
        g_settings.bit5 = 1;
    } else {
        g_settings.bit5 = 0;
    }
    board_highlight_show(g_board, (u8)(g_settings.bit4 & g_settings.bit5));
    g_script_data.pos += 1;
    return 1;
}

/* Switches the board to grid size op[0] when that size exists. */
s32 script_op_board_set_grid(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i = op[0];
    Board *board = g_board;

    if (board->grids[i] == NULL) {
        g_script_data.pos += 1;
        return 1;
    }
    board_set_grid(board, i);
    g_script_data.pos += 1;
    return 1;
}

/* Passes op[1], the clip of the board's stage entry (unkD8) and op[0] to cam_anim_set_clip. */
s32 script_op_415540_41(void) {
    u8 *op = g_script_data.code + g_script_data.pos;

    cam_anim_set_clip(op[1], g_stage->entries[g_board->entrySlot]->clip, op[0], 0);
    g_script_data.pos += 2;
    return 1;
}

#ifdef NON_MATCHING
/* Sets the clip of board slot op[0]'s stage entry to op[1] (actor_set_clip), when the slot
 * holds an entry. */
s32 script_op_board_slot_clip(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i = op[0];
    s8 arg = op[1];
    Board *board = g_board;

    if (Board_isValid(board, i)) {
        actor_set_clip(Stage_entry(board->entrySlots[i]), arg);
    }
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", script_op_board_slot_clip);
#endif

#ifdef NON_MATCHING
/* Gives the slot's entry a new id list (op[0] bit 7), or adds the id of each cell of a rectangle
 * to the list. */
s32 script_op_board_slot_add_cells(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 head = op[0];
    StageEntry *entry = g_stage->entries[g_board->entrySlots[head & 0x7F]];

    if (head & 0x80) {
        UnkIdList *list = (UnkIdList *)entry->unk170;

        if (list != NULL) {
            __dt__7IntListFv(list, 1);
            entry->unk170 = NULL;
        }
        list = (UnkIdList *)operator_new(8);
        if (list != NULL) {
            list = __ct__7IntListFv(list);
        }
        entry->unk170 = (IntList *)list;
        g_script_data.pos += 1;
        return 1;
    } else {
        s32 x1 = op[3];
        s32 low = op[5];
        s32 y = op[2];
        s32 x0 = op[1];
        s32 y1 = op[4];
        s32 x;

        for (; y <= (u8)y1; y++) {
            for (x = (u8)x0; x <= (u8)x1; x++) {
                intlist_append((UnkIdList *)entry->unk170, (u8)low | ((x << 24) | (y << 16)));
            }
        }
        g_script_data.pos += 6;
        return 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", script_op_board_slot_add_cells);
#endif

/* The actor opcode: calls the handler of jtbl_004155F0 that the sub-opcode g_script_subop picks,
 * and returns what it returns. */
s32 script_op_actor(void) {
    return jtbl_004155F0[g_script_data.args[0]]();
}

#ifdef NON_MATCHING
/* Adds an actor at a new stage entry, then waits for the entry to load. */
s32 script_op_actor_add(void) {
    u8 slot;
    u8 arg;
    u8 kind;
    u16 id;
    u8 *op = g_script_data.code + 2;

    slot = actor_resolve_code(g_script_data.code[2], 0);
    id = (op[4] << 8) | op[3];
    arg = op[1];
    kind = op[2];
    if (kind == 0xFF && id == 0xFFFF) {
        kind = D_0048FDB4;
        id = D_0048FDB8;
        arg = D_0048FDBC;
    } else if (arg == 1) {
        id += 0x200;
    }
    switch (g_script_data.step) {
    case 0:
        D_0048FDD0 = stage_entry_create(g_stage, -1, ((u32)kind << 16 | id) & 0x7FFFFFFF, -2, 0, 0, 0);
        g_script_data.step += 1;
    case 1:
        if (scene_is_built(g_stage->entries[D_0048FDD0])) {
            slot = actor_spawn(slot, D_0048FDD0, arg);
            D_0048FF80[slot].id = id;
            actor_set_clip(g_stage->entries[D_0048FDD0], 6);
            actor_set_clip(g_stage->entries[D_0048FDD0], -1);
            func_00377E30(&g_board_actors[slot], 0, 0, 0, 0, 0.0f, -1.0f, 0.0f, -1.0f);
            if (kind == 10) {
                StageEntry *entry = g_stage->entries[D_0048FDD0];
                UnkClipObj *obj = ((UnkClipView *)&g_stage->clips[entry->clip])->obj;

                if (obj != NULL) {
                    node_visit_tree(obj->unkC, 0, scene_node_clear_bound, 0);
                }
                entry->flags |= 0x2000000;
            }
            g_script_data.pos += 5;
            return 1;
        }
        return 0x80;
    default:
        return 0x80;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", script_op_actor_add);
#endif

#ifdef NON_MATCHING
/* Places the actor op[2] at a position with an angle in degrees, read from the script start. */
s32 script_op_actor_place(void) {
    u8 *op = g_script_data.code;
    s16 angle = (op[10] << 8) | op[9];
    f32 pos[3];
    u8 cell;

    pos[0] = (s16)((op[4] << 8) | op[3]);
    pos[1] = (s16)((op[6] << 8) | op[5]);
    pos[2] = (s16)((op[8] << 8) | op[7]);
    cell = actor_resolve_code(op[2], 0);
    {
        f32 rad = 3.141592f * angle / 180.0f;

        func_0032D640(cell, pos, rad);
    }
    g_script_data.pos += 9;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", script_op_actor_place);
#endif

#ifdef NON_MATCHING
/* Shows (op[1] != 0) or hides the actors of code op[0] (0xFF all 32, 0x40-0x7F all of an owner)
 * that are present and not flagged 0x8000 (actor_show). */
s32 script_op_actor_show(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i;
    u8 on;
    s32 code = op[0];

    on = op[1] ? 1 : 0;
    if (code == 0xFF) {
        i = 0;
    } else {
        i = actor_resolve_code(code, 0);
    }
    while (i >= 0) {
        UnkActor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !(actor->flags & 0x8000)) {
            actor_show(i, on);
        }
        i++;
        if (code == 0xFF) {
            if (i >= 32) {
                break;
            }
        } else if (code >= 0x40) {
            if (code < 0x80) {
                i = actor_find_by_owner(code - 0x40, i);
            } else {
                break;
            }
        } else {
            break;
        }
    }
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", script_op_actor_show);
#endif

extern "C" {
igVec4f cell_snap(UnkActor *actor);
}

/* Script opcode: moves the actors of code op[0] (0xFF: all 32) that are on the board and not
 * flagged 0x8000 to where cell_snap puts them, at 1.25 times the height of the cell there
 * (func_002B03F0, time op[1..2], flags op[3..6]). */
s32 script_op_actor_snap_to_cell(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u16 time = op[2] << 8 | op[1];
    s32 flags = op[6] << 24 | op[5] << 16 | op[4] << 8 | op[3];
    s32 i;
    s32 code = op[0];

    if (code == 0xFF) {
        i = 0;
    } else {
        i = actor_resolve_code(code, 0);
    }
    while (i >= 0) {
        UnkActor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !(actor->flags & 0x8000)) {
            igVec4f target = cell_snap(actor);
            Board *board = g_board;
            target.y = board->worldHeight(target);
            func_002B03F0((StageEntry *)actor, &target, time, flags);
        }
        i++;
        if (code == 0xFF) {
            if (i >= 32) {
                break;
            }
        } else if (code >= 0x40) {
            if (code < 0x80) {
                i = actor_find_by_owner(code - 0x40, i);
            } else {
                break;
            }
        } else {
            break;
        }
    }
    g_script_data.pos += 7;
    return 1;
}

#ifdef NON_MATCHING
/* Changes an actor's state and pose from an operand mask; the fades depend on the state and flag
 * 0x445. */
s32 script_op_actor_state(void) {
    s32 state;
    s32 sub;
    s32 y;
    s32 z;
    s32 w;
    s32 arg3;
    UnkActor *actor;
    s32 x;
    s32 arg4;
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 mask;

    actor = &g_board_actors[actor_resolve_code(op[0], 0)];
    mask = op[4];
    state = op[1];
    sub = op[2];
    arg4 = op[3];
    x = 0;
    g_script_data.pos += 5;
    z = 0;
    y = -1;
    w = y;
    arg3 = 0;
    if (mask & 1) {
        u8 *p = g_script_data.code + g_script_data.pos;

        x = (s16)(p[0] | (p[1] << 8));
        g_script_data.pos += 2;
    }
    if (mask & 2) {
        u8 *p = g_script_data.code + g_script_data.pos;

        y = (s16)(p[0] | (p[1] << 8));
        g_script_data.pos += 2;
    }
    if (mask & 4) {
        u8 *p = g_script_data.code + g_script_data.pos;

        z = (s16)(p[0] | (p[1] << 8));
        g_script_data.pos += 2;
    }
    if (mask & 8) {
        u8 *p = g_script_data.code + g_script_data.pos;

        w = (s16)(p[0] | (p[1] << 8));
        g_script_data.pos += 2;
    }
    if (mask & 0x10) {
        arg3 = g_script_data.code[g_script_data.pos];
        g_script_data.pos += 1;
    }
    if (y != -1 && w == -1) {
        w = y;
    }
    if (g_settings.bit2) {
        if (state == 2 && sub == 0) {
            if ((u16)flag_get_number(0x445, 2) == 2) {
                if (actor->info->owner == 0) {
                    pad_vibrate(&g_pads, 0, 500000000, 0xFF);
                    pad_vibrate(&g_pads, 1, 500000000, 0xF0);
                } else {
                    pad_vibrate(&D_004866A8, 0, 500000000, 0xFF);
                    pad_vibrate(&D_004866A8, 1, 500000000, 0xF0);
                }
            } else {
                pad_vibrate(&g_pads, 0, 500000000, 0xFF);
                pad_vibrate(&g_pads, 1, 500000000, 0xF0);
            }
        } else if ((u16)flag_get_number(0x445, 2) == 2) {
            if (actor->info->owner == 0) {
                pad_vibrate(&g_pads, 0, 0, 0xFF);
                pad_vibrate(&g_pads, 1, 0, 0xF0);
            } else {
                pad_vibrate(&D_004866A8, 0, 0, 0xFF);
                pad_vibrate(&D_004866A8, 1, 0, 0xF0);
            }
        } else {
            pad_vibrate(&g_pads, 0, 0, 0xFF);
            pad_vibrate(&g_pads, 1, 0, 0xF0);
        }
    }
    if (state == 3 && sub == 0 && flag_test(0x4AC)) {
        func_002DB680();
    }
    if (actor->flags & 1) {
        func_00377E30(actor, state, sub, arg3, arg4, x, y, z, w);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", script_op_actor_state);
#endif

/* Waits (0x80) until the track of actor op[0]'s stage entry is done. */
s32 script_op_actor_wait(void) {
    UnkActor *actor = &g_board_actors[actor_resolve_code(g_script_data.code[g_script_data.pos], 0)];

    if (track_check_end(g_stage->entries[actor->entry]->track)) {
        g_script_data.pos += 1;
        return 1;
    }
    return 0x80;
}

/* Applies the 32-bit mask op[1..4] in mode op[5] (actor_set_flags: set, OR or clear) to the flags
 * of the actors of code op[0]. */
s32 script_op_actor_set_flags(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i;
    s32 value = op[1] | (op[2] << 8) | (op[3] << 16) | (op[4] << 24);
    s8 arg;
    s32 code = op[0];

    arg = op[5];
    if (code == 0xFF) {
        i = 0;
    } else {
        i = actor_resolve_code(code, 0);
    }
    while (i >= 0) {
        UnkActor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !(actor->flags & 0x8000)) {
            actor_set_flags(actor, value, arg);
        }
        i++;
        if (code == 0xFF) {
            if (i >= 32) {
                break;
            }
        } else if (code >= 0x40) {
            if (code < 0x80) {
                i = actor_find_by_owner(code - 0x40, i);
            } else {
                break;
            }
        } else {
            break;
        }
    }
    g_script_data.pos += 6;
    return 1;
}

/* Removes the actor that script code op[0] names (actor_resolve_code, searched from 0) and
 * steps past the operand. */
s32 script_op_actor_remove(void) {
    actor_remove((u8)actor_resolve_code(g_script_data.code[g_script_data.pos], 0));
    g_script_data.pos += 1;
    return 1;
}

/* Resumes (op[1] != 0, entry_chain_resume) or pauses (entry_chain_pause) the tracks of the actors of code
 * op[0]. */
s32 script_op_actor_track_run(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i;
    u8 on;
    s32 code = op[0];

    on = op[1] ? 1 : 0;
    if (code == 0xFF) {
        i = 0;
    } else {
        i = actor_resolve_code(code, 0);
    }
    while (i >= 0) {
        UnkActor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !(actor->flags & 0x8000)) {
            if (on) {
                entry_chain_resume(actor_stage_entry(actor));
            } else {
                entry_chain_pause(actor_stage_entry(actor));
            }
        }
        i++;
        if (code == 0xFF) {
            if (i >= 32) {
                break;
            }
        } else if (code >= 0x40) {
            if (code < 0x80) {
                i = actor_find_by_owner(code - 0x40, i);
            } else {
                break;
            }
        } else {
            break;
        }
    }
    g_script_data.pos += 2;
    return 1;
}

/* Returns the actor's entry in the stage's entry table (g_stage->entries[actor->entry]). */
StageEntry *actor_stage_entry(UnkActor *actor) {
    return g_stage->entries[actor->entry];
}

/* Passes op[0..2] to func_0032E630. */
s32 script_op_4155F0_9(void) {
    u8 *op = g_script_data.code + g_script_data.pos;

    func_0032E630(op[0], op[1], op[2]);
    g_script_data.pos += 3;
    return 1;
}

s32 script_op_4155F0_10(void) {
    return 1;
}

s32 script_op_4155F0_11(void) {
    return 1;
}

#ifdef NON_MATCHING
/* Calls actor_set_alpha (alpha op[1], two 16-bit operands) on the actors of code op[0]. */
s32 script_op_actor_set_alpha(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i;
    u8 arg1 = op[1];
    u16 arg2 = op[2] | (op[3] << 8);
    u16 arg3 = op[4] | (op[5] << 8);
    s32 code = op[0];

    if (code == 0xFF) {
        i = 0;
    } else {
        i = actor_resolve_code(code, 0);
    }
    while (i >= 0) {
        UnkActor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !(actor->flags & 0x8000)) {
            actor_set_alpha(actor, arg1, arg2, arg3);
        }
        i++;
        if (code == 0xFF) {
            if (i >= 32) {
                break;
            }
        } else if (code >= 0x40) {
            if (code < 0x80) {
                i = actor_find_by_owner(code - 0x40, i);
            } else {
                break;
            }
        } else {
            break;
        }
    }
    g_script_data.pos += 6;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", script_op_actor_set_alpha);
#endif

