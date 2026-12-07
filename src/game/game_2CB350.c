#include "common.h"
#include "game/camera.h"
#include "game/fileload.h"
#include "game/color.h"
#include "game/script.h"
#include "game/actor.h"
#include "game/battle.h"
#include "game/stage.h"
#include "game/light.h"
#include "game/fogset.h"
#include "game/worldpos.h"
#include "game/board.h"
#include "game/scene.h"
#include "game/flags.h"
#include "alchemy/igMemoryPool.h"
#include "game/pad.h"

/* Event-script opcode handlers for the stage and the board (docs/game-engine.md, "Event
 * scripts"). Compiled as C++, so the func_XXXXXXXX names are declared extern "C" below.
 * The unit holds the last four entries of jtbl_00415500 (cursor jumps, the selected actor
 * g_board_marker.selectedActor, the board markers g_board_marker) and two opcodes that pick a handler by their
 * sub-opcode g_script_subop: the board opcode script_op_board (jtbl_00415540: loading, showing,
 * colouring and filling the board and the stage entries of its slots) and the actor opcode
 * script_op_actor (jtbl_004155F0: adding, placing, showing and removing actors). Handlers read
 * their operands at code[pos], advance pos and return 1, or 0x80 to be called again; the
 * multi-step ones count their steps in g_script_data.step. */

extern "C" s8 board_cell_height_at(Board *board, Vec4 pos);


extern "C" {

extern s32 (*jtbl_00415540[])(void);
extern s32 (*jtbl_004155F0[])(void);

extern Flags8 g_settings;
extern igVec4f D_00493650;
extern FogSet *g_fog_set;

void actor_remove(s32 slot);
StageEntry *actor_stage_entry(Actor *actor);
void func_0032E630(s32, s32, s32);
s32 track_check_end(Track *track);
void entry_set_flags(StageEntry *entry, u32 value, s32 arg);
void entry_show(StageEntry *entry, s32 on);
void func_003654B0(s32);
void func_003654C0(s32);
void fogset_set_color(FogSet *view, igVec4f *range, s32 frames, s32 mode);
void fogset_set_range(FogSet *view, s32 frames, s32 mode, f32 fogNear, f32 fogFar);

extern Pads g_pads;
extern Pad D_004866A8; /* g_pads.pads[1] */
void pad_vibrate(Pad *obj, s32 index, s64 delay, s32 value);
s32 stage_entry_create(Stage *stage, s32 slot, s32 record, s32, s32, s32, s32 flags);
s32 battle_fit_target_model(void);
s32 node_visit_tree(void *list, void *meta, void *callback, void *arg);
s32 scene_node_set_found(void *node, u8 *found);
igNode *stage_node_clear_bound(igNode *node);
/* Its body ends without a return statement: the caller stores the slot stage_find_id found, which
 * is still in the return register. */
s32 board_entry_unlink(Board *board, u16 id);
void board_entry_link(Board *board, u16 id, s32 index);
void board_make_entries_from_nodes(Board *board, s32 index, s32 append);
void *scene_node_clear_bound(void *node);
void scene_attrset_add_node(Scene *scene, s32 kind, igObject *object);
void scene_attrset_remove_node(Scene *scene, s32 kind, igObject *object);
u16 func_0032C5C0(u16 id, s32);
u8 actor_spawn(u8 slot, s32 entryIndex, s32 flags);
void board_attack_range_update(u8 index, s32 mode);
void *xform_move_to(StageEntry *entry, igVec4f *pos, s32 time, s32 mode);
s32 xform_is_animating(CamNode *node);
void stage_light_set_color_rgb(void *obj, ColorRGBA *color, s32 time, s32 packed);
void stage_light_set_direction(void *obj, f32 x, f32 y, f32 z);
void scene_set_clear_color(LightSet *set, u32 color);
void func_0032D640(u8 cell, f32 *pos, f32 angle);
void actor_show_part(StageEntry *entry, u8 part);
void actor_hide_part(StageEntry *entry, u8 part);
void entry_chain_set_alpha(StageEntry *entry, u8 alpha, s32 frames, s32 mode);
void __dt__7IntNodeFv(void *node, s32 flags);
IntList *__ct__7IntListFv(IntList *list);
IntList *__dt__7IntListFv(IntList *list, s32 flags);
s32 intlist_append(IntList *list, s32 value);
s32 intlist_get(IntList *list, s32 i);
s32 file_load_start(s32 dest, u16 table, u16 index);
void *file_load_take(s32 handle);
s32 func_00366360(BoardCell *cell);
s32 board_cell_is_solid(BoardCell *cell);
void board_cell_effect_start(f32 *pos, u8 arg);
void actor_set_flags(Actor *actor, s32 value, s8 arg);
void actor_set_alpha(Actor *actor, u8 alpha, s32 frames, s32 mode);

s32 script_op_jump_if_selected(void); s32 script_op_jump_on_cursor(void); s32 script_op_markers_release(void); s32 script_op_select_actor(void);
s32 script_op_board(void); s32 script_op_nop_415540_0(void); s32 script_op_board_show(void); s32 script_op_board_slot_show(void);
s32 script_op_board_entry_load(void); s32 script_op_board_load(void); s32 script_op_board_parts_load(void); s32 script_op_board_slot_track_setup(void);
s32 script_op_board_slots_link(void); s32 script_op_board_slots_set_flags(void); s32 script_op_board_camera_mode_store(void); s32 script_op_415540_10(void);
s32 script_op_415540_11(void); s32 script_op_board_fill_cells(void); s32 script_op_nop_415540_13(void); s32 script_op_nop_415540_14(void);
s32 script_op_nop_415540_15(void); s32 script_op_board_new_ref(void); s32 script_op_board_highlight_clear(void); s32 script_op_nop_415540_18(void);
s32 script_op_board_slot_wait(void); s32 script_op_board_clear(void); s32 script_op_nop_415540_21(void); s32 script_op_nop_415540_22(void);
s32 script_op_fog_off(void); s32 script_op_nop_415540_24(void); s32 script_op_board_cell_effect(void); s32 script_op_board_set_color(void);
s32 script_op_board_set_alpha(void); s32 script_op_board_set_rgb(void); s32 script_op_board_flagged_alpha(void); s32 script_op_board_show_part(void);
s32 script_op_board_slots_show_part(void); s32 script_op_board_slots_move(void); s32 script_op_board_slots_set_color(void); s32 script_op_board_slots_set_alpha(void);
s32 script_op_nop_415540_35(void); s32 script_op_nop_415540_36(void); s32 script_op_board_apply_size(void); s32 script_op_nop_415540_38(void);
s32 script_op_board_highlight(void); s32 script_op_board_set_grid(void); s32 script_op_cam_anim_from_board(void); s32 script_op_board_slot_clip(void);
s32 script_op_board_slot_add_cells(void); s32 script_op_actor(void); s32 script_op_actor_add(void); s32 script_op_actor_place(void);
s32 script_op_actor_show(void); s32 script_op_actor_snap_to_cell(void); s32 script_op_actor_state(void); s32 script_op_actor_wait(void);
s32 script_op_actor_set_flags(void); s32 script_op_actor_remove(void); s32 script_op_actor_track_run(void); s32 script_op_4155F0_9(void);
s32 script_op_nop_4155F0_10(void); s32 script_op_nop_4155F0_11(void); s32 script_op_actor_set_alpha(void);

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
 * actor g_board_marker.selectedActor (after a cursor hit test, board_cursor_hit_test); otherwise skips its 3 bytes. */
s32 script_op_jump_if_selected(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 actor = actor_resolve_code(op[0], 0);

    board_cursor_hit_test();
    if (actor == g_board_marker.selectedActor) {
        g_script_data.pos += 1;
        g_script_data.pos += (s16)((op[2] << 8) | op[1]);
        return 1;
    }
    g_script_data.pos += 3;
    return 1;
}

/* Three-way jump on the cursor hit test board_cursor_hit_test: results 1 and 4 take the offset at
 * op[2..3], 2 the one at op[4..5], anything else the one at op[0..1]. */
s32 script_op_jump_on_cursor(void) {
    u8 *op = g_script_data.code + g_script_data.pos;

    switch (board_cursor_hit_test()) {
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
        if (g_board_marker.entries[i]) {
            stage_entry_stop(g_stage, stage_find_entry(g_stage, g_board_marker.entries[i]));
            g_board_marker.entries[i] = 0;
        }
    }
    g_board_marker.flags = 0;
    return 1;
}

/* Selects an actor: g_board_marker.selectedActor = actor_resolve_code(op[0], 0). */
s32 script_op_select_actor(void) {
    g_board_marker.selectedActor = actor_resolve_code(g_script_data.code[g_script_data.pos], 0);
    g_script_data.pos += 1;
    return 1;
}

/* The board opcode: calls the handler of jtbl_00415540 that the sub-opcode g_script_subop (the
 * instruction's first operand byte) picks, and returns what it returns. */
s32 script_op_board(void) {
    return jtbl_00415540[g_script_data.args[0]]();
}

s32 script_op_nop_415540_0(void) {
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
        entry_show(Stage_entry(board->entrySlots[i]), on);
    }
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", script_op_board_slot_show);
#endif

/* Multi-step, on g_script_data.step: with op[0] bit 7 clear it creates a stage entry for board
 * entry n = op[0] & 0x7F (file op[2..3] of group op[1], kept in g_board->loadEntries[n]; nothing
 * when one is there), waits for it to be built, splits it into board entries
 * (board_make_entries_from_nodes), links it under id 0x64 + n (board_entry_link) and shows the
 * board, hiding again the entries whose part mask (0xFE) was clear; then clears the bounds of every
 * board entry with an igActor under it. With bit 7 set it unlinks entry 0x64 + n
 * (board_entry_unlink) and, the next step, stops it and every stage entry whose 0x148 names it,
 * freeing their board slots. Returns 0x80 while it runs, 1 when done. */
#ifdef NON_MATCHING
s32 script_op_board_entry_load(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 code = op[0];
    u8 group = op[1];
    u16 file = (op[3] << 8) | op[2];
    s32 index = code & 0x7F;

    switch (g_script_data.step) {
    case 0:
        if (code < 0x80) {
            if (g_board->loadEntries[index] != -1) {
                g_script_data.pos += 4;
                return 1;
            }
            g_board->loadEntries[index] =
                stage_entry_create(g_stage, -1, ((u32)group << 16 | file) & 0x7FFFFFFF, -2, 0, 0, 0x60000000);
            g_script_data.step++;
        } else {
            if (g_board->loadEntries[index] == -1) {
                g_script_data.pos += 1;
                return 1;
            }
            g_board->loadEntries[index] = board_entry_unlink(g_board, index + 100);
            g_script_data.step += 2;
        }
        break;
    case 1:
        if (scene_is_built(g_stage->entries[g_board->loadEntries[index]])) {
            u8 *shown;
            s32 i;
            StageEntry *entry;
            igNode *node;
            u8 found;

            board_make_entries_from_nodes(g_board, g_board->loadEntries[index], 1);
            board_entry_link(g_board, index + 100, g_board->loadEntries[index]);
            shown = (u8 *)operator_new(g_board->idCount);
            for (i = 0; i < g_board->idCount; i++) {
                if (Board_isValid(g_board, i)) {
                    if (g_stage->entries[g_board->entrySlots[i]]->unkFE) {
                        shown[i] = 1;
                    } else {
                        shown[i] = 0;
                    }
                }
            }
            board_show(g_board, 1);
            for (i = 0; i < g_board->idCount; i++) {
                if (Board_isValid(g_board, i) && !shown[i]) {
                    entry_show(g_stage->entries[g_board->entrySlots[i]], 0);
                }
            }
            entry = g_stage->entries[g_board->entrySlot];
            if (entry->model != NULL) {
                node = entry->model;
            } else {
                node = entry->root;
            }
            node_visit_tree(node, igActor::_Meta, scene_node_set_found, &found);
            if (found) {
                if (entry->model != NULL) {
                    node = entry->model;
                } else {
                    node = entry->root;
                }
                node_visit_tree(node, NULL, stage_node_clear_bound, NULL);
            }
            for (i = 0; i < g_board->idCount; i++) {
                if (g_board->entrySlots[i] >= 0) {
                    entry = g_stage->entries[g_board->entrySlots[i]];
                    if (entry->model != NULL) {
                        node = entry->model;
                    } else {
                        node = entry->root;
                    }
                    node_visit_tree(node, igActor::_Meta, scene_node_set_found, &found);
                    if (found) {
                        if (entry->model != NULL) {
                            node = entry->model;
                        } else {
                            node = entry->root;
                        }
                        node_visit_tree(node, NULL, stage_node_clear_bound, NULL);
                    }
                }
            }
            if (shown != NULL) {
                ig_free_block(shown);
            }
            g_script_data.pos += 4;
            return 1;
        }
        break;
    case 2: {
        s32 slot;

        stage_entry_stop(g_stage, g_board->loadEntries[index]);
        for (slot = 0; slot < 0x100; slot++) {
            StageEntry *entry = g_stage->entryAt(slot);

            if (entry != NULL && entry->unk148 == g_board->loadEntries[index] && entry->unk148 != 0xFF) {
                s32 i;

                stage_entry_stop(g_stage, slot);
                for (i = 0; i < g_board->idCount; i++) {
                    if (slot == g_board->entrySlots[i]) {
                        g_board->entrySlots[i] = -1;
                    }
                }
            }
        }
        g_board->loadEntries[index] = -1;
        g_script_data.pos += 1;
        return 1;
    }
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", script_op_board_entry_load);
#endif

/* Multi-step: asks the archive for a file (file_load_start), waits for it, builds the board from it
 * (board_load), waits for the board's entry and shows the board; the marker position
 * g_board_marker.pos is reset at the start. */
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
            g_script_data.regs[0].w = file_load_start(0, group, id);
            g_script_data.step += 1;
            break;
        case 1:
            if (file_load_done(g_script_data.regs[0].w) == 0) {
                break;
            }
            g_script_data.regs[1].w = 0;
            g_script_data.regs[3].w = (s32)file_load_take(g_script_data.regs[0].w);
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
                intlist_append(&g_board->stageEntries, g_script_data.regs[2].w);
                g_script_data.regs[1].w++;
                g_script_data.step = 2;
            }
            break;
        case 4:
            if (g_script_data.regs[3].w != 0) {
                ig_free_block((void *)g_script_data.regs[3].w);
            }
            g_script_data.pos += 4;
            return 0x81;
        }
    } else {
        IntList *list;

        i = 0;
        if (0 < g_board->stageEntries.count) {
            do {
                stage_entry_stop(g_stage, intlist_get(&g_board->stageEntries, i));
                i++;
            } while (i < g_board->stageEntries.count);
        }
        list = &g_board->stageEntries;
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

/* Board opcode: sets up and starts the track of the stage entry of board slot op[0] (and of the
 * entry chained after it when that one follows, link flag 2) with the mode op[1].
 * - op[2] says which optional operands follow: 0x01 an s16 start frame (default 0), 0x02 an s16
 *   fallback for the end time, 0x04 an s16 for the track's 0x90 (default 0), 0x08 an s16 end time
 *   (when absent: -2 if mode & 3 and the 0x90 value are 0, else the 0x02 value or -1), 0x10 a
 *   byte for the range end and 0x20 an s16 speed in percent (default 100).
 * - With a valid slot it calls Track::setup (slot 0x24: arg 0, mode, start, 0x90, end time,
 *   range end) on the chained entry (entry_chain_track_setup) and on the entry's own track, then
 *   sets the speed (entry_chain_set_speed, Track::setSpeed). */
#ifdef NON_MATCHING
extern "C" {
void entry_chain_track_setup(StageEntry *entry, s32 arg, s32 mode, f32 r, f32 g, f32 b, f32 a);
s32 entry_link_flags(EntryLink *link);
StageEntry *entry_link_next(EntryLink *link);
void entry_chain_set_speed(StageEntry *entry, f32 speed);
}
s32 script_op_board_slot_track_setup(void) {
    f32 speed = 1.0f;
    s32 fallback = -1;
    s32 start = 0;
    s32 value90 = 0;
    s32 end = -1;
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 slot = op[0];
    u8 mode = op[1];
    u8 mask = op[2];
    s32 rangeEnd;
    StageEntry *entry;

    g_script_data.pos += 3;
    rangeEnd = 0;
    if (mask & 1) {
        op = g_script_data.code + g_script_data.pos;
        start = (s16)(op[0] | op[1] << 8);
        g_script_data.pos += 2;
    }
    if (mask & 2) {
        op = g_script_data.code + g_script_data.pos;
        fallback = (s16)(op[0] | op[1] << 8);
        g_script_data.pos += 2;
    }
    if (mask & 4) {
        op = g_script_data.code + g_script_data.pos;
        value90 = (s16)(op[0] | op[1] << 8);
        g_script_data.pos += 2;
    }
    if (mask & 8) {
        op = g_script_data.code + g_script_data.pos;
        end = (s16)(op[0] | op[1] << 8);
        g_script_data.pos += 2;
    }
    if (mask & 0x10) {
        rangeEnd = g_script_data.code[g_script_data.pos];
        g_script_data.pos += 1;
    }
    if (mask & 0x20) {
        op = g_script_data.code + g_script_data.pos;
        speed = (s16)(op[0] | op[1] << 8) / 100.0f;
        g_script_data.pos += 2;
    }
    if (!(mode & 3) && value90 == 0 && end == -1) {
        end = -2;
    }
    if (fallback != -1 && end == -1) {
        end = fallback;
    }
    if (Board_isValid(g_board, slot)) {
        entry = Stage_entry(g_board->entrySlots[slot]);
        if (entry_link_next((EntryLink *)entry->unk120) != NULL &&
            (entry_link_flags((EntryLink *)entry_link_next((EntryLink *)entry->unk120)->unk120) & 2)) {
            entry_chain_track_setup(entry_link_next((EntryLink *)entry->unk120), 0, mode, start, value90, end, rangeEnd);
        }
        if (entry->track != NULL) {
            entry->track->setup(0, mode, start, value90, end, rangeEnd);
        }
        if (entry_link_next((EntryLink *)entry->unk120) != NULL &&
            (entry_link_flags((EntryLink *)entry_link_next((EntryLink *)entry->unk120)->unk120) & 2)) {
            entry_chain_set_speed(entry_link_next((EntryLink *)entry->unk120), speed);
        }
        entry->track->setSpeed(speed);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", script_op_board_slot_track_setup);
#endif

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
                IntList *list = entry->linkedSlots;
                s32 j;

                if (list != NULL) {
                    __dt__7IntNodeFv(list->head, 1);
                    list->head = NULL;
                    list->count = 0;
                } else {
                    list = (IntList *)operator_new(8);
                    if (list != NULL) {
                        list = __ct__7IntListFv(list);
                    }
                    entry->linkedSlots = list;
                }
                for (j = 0; j < count; j++) {
                    if (i != j) {
                        intlist_append(entry->linkedSlots, g_board->entrySlots[slots[j]]);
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
/* Calls entry_set_flags on the stage entries of board slots op[0]..op[1]. */
s32 script_op_board_slots_set_flags(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u32 value = (op[6] << 24) | (op[5] << 16) | (op[4] << 8) | op[3];
    s32 last = op[1];
    s32 i = op[0];
    u8 arg = op[2];
    s32 k;

    for (k = i; k <= last; k++) {
        entry_set_flags(g_stage->entries[g_board->entrySlots[k]], value, arg);
    }
    g_script_data.pos += 7;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", script_op_board_slots_set_flags);
#endif

/* Stores op[0] as g_board's next camera mode (0x46), which script_op_camera_mode_apply makes the
 * current one: the board opcode's copy of script_op_camera_mode_store. Returns 1. */
s32 script_op_board_camera_mode_store(void) {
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
            if (func_00366360(cell) && !board_cell_is_solid(cell)) {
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

s32 script_op_nop_415540_13(void) {
    return 1;
}

s32 script_op_nop_415540_14(void) {
    return 1;
}

s32 script_op_nop_415540_15(void) {
    return 1;
}

/* Makes a new reference for the board from an actor's attack, and registers it (kind 9). */
s32 script_op_board_new_ref(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 slot;
    Actor *actor;
    u16 count;

    g_script_data.pos = 3;
    slot = actor_resolve_code(op[0], 0);
    actor = &g_board_actors[slot];
    count = func_0032C5C0(actor->skills[actor->attackIndex].id, 0x11);
    board_attack_range_update(slot, 0);
    if (count < 2) {
        g_board->flags |= 8;
    } else {
        g_board->flags |= 0x2000;
    }
    if (g_board->attackRangeHighlight != NULL) {
        igRef<igObject> *ref;
        igObject *object;

        scene_attrset_remove_node(g_scene, 9, g_board->attackRangeHighlight);
        ref = &g_board->attackRangeHighlight;
        object = ref->_ptr;
        if (object != NULL) {
            igRef<igObject>::release(object);
        }
        ref->_ptr = NULL;
    }
    g_board->attackRangeHighlight = board_attack_highlight_build(g_board, 0x10, 0, -1, 0x20000000, 0.1f);
    scene_attrset_add_node(g_scene, 9, g_board->attackRangeHighlight);
    g_board->flags |= 8;
    return 1;
}

/* Clears the board's highlight. */
s32 script_op_board_highlight_clear(void) {
    board_highlight_clear(g_board);
    g_board->flags &= ~0x2008;
    return 1;
}

s32 script_op_nop_415540_18(void) {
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
s32 script_op_nop_415540_21(void) {
    g_script_data.pos += 1;
    return 1;
}

s32 script_op_nop_415540_22(void) {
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

s32 script_op_nop_415540_24(void) {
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
            x = g_board_marker.pos.x;
            arg = op[1];
            y = g_board_marker.pos.y;
            z = g_board_marker.pos.z;
            g_script_data.pos += 2;
        }
        pos[0] = x;
        pos[1] = y;
        pos[2] = z;
        board_cell_effect_start(pos, arg);
        g_script_data.step += 1;
        break;
    case 1:
        if (!xform_is_animating(g_camera)) {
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
    s32 frames = (u16)(op[4] | (op[5] << 8));
    s32 mode = (u16)(op[6] | (op[7] << 8));
    ColorRGBA color;

    color.r = op[0];
    color.g = g;
    color.b = b;
    color.a = a;
    board_set_color(g_board, &color, frames, mode);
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

/* Sets the board's red, green and blue (op[0..2]) and keeps its alpha: board_set_rgb with the
 * frame count op[3..4] and the animation mode op[5..6]. Returns 1. */
s32 script_op_board_set_rgb(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 g = op[1];
    u8 b = op[2];
    s32 frames = (u16)(op[3] | (op[4] << 8));
    s32 mode = (u16)(op[5] | (op[6] << 8));
    ColorRGBA color;

    color.r = op[0];
    color.g = g;
    color.b = b;
    color.a = 0x80;
    board_set_rgb(g_board, &color, frames, mode);
    g_script_data.pos += 7;
    return 1;
}

#ifdef NON_MATCHING
/* Sets the alpha of every stage entry of the board that has flag 0x80000. */
s32 script_op_board_flagged_alpha(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 count = g_board->idCount;
    u8 alpha = op[0];
    u16 frames = op[1] | (op[2] << 8);
    u16 mode = op[3] | (op[4] << 8);
    s32 i;

    for (i = 0; i < count; i++) {
        StageEntry *entry = Board_entry(g_board, i);

        if (entry != NULL && (entry->flags & 0x80000)) {
            entry_chain_set_alpha(entry, alpha, frames, mode);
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
    s32 time = (u16)(op[8] | (op[9] << 8));
    s32 mode = (u16)(op[10] | (op[11] << 8));
    s32 i;

    for (i = first; i <= last; i++) {
        if (Board_isValid(g_board, i)) {
            StageEntry *entry = Stage_entry(g_board->entrySlots[i]);
            igVec4f pos;

            pos.x = x;
            pos.y = y;
            pos.z = z;
            pos.w = 1.0f;
            xform_move_to(entry, &pos, time, mode);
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
    s32 frames = (u16)(op[6] | (op[7] << 8));
    s32 mode = (u16)(op[8] | (op[9] << 8));
    ColorRGBA color;

    color.r = op[2];
    color.g = op[3];
    color.b = op[4];
    color.a = op[5];
    for (; i <= last; i++) {
        board_entry_set_color(g_board, i, &color, frames, mode);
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
    s32 frames = (u16)(op[3] | (op[4] << 8));
    s32 mode = (u16)(op[5] | (op[6] << 8));

    for (; i <= last; i++) {
        board_entry_set_alpha(g_board, i, alpha, frames, mode);
    }
    g_script_data.pos += 7;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", script_op_board_slots_set_alpha);
#endif

/* Skips a 5-byte operand and does nothing else. */
s32 script_op_nop_415540_35(void) {
    g_script_data.pos += 5;
    return 1;
}

/* Skips a 1-byte operand and does nothing else. */
s32 script_op_nop_415540_36(void) {
    g_script_data.pos += 1;
    return 1;
}

/* Applies the current size's colours and floats to the board's object (op[0] == 0). */
s32 script_op_board_apply_size(void) {
    if (g_script_data.code[g_script_data.pos] == 0) {
        Board *board = g_board;
        void *obj = g_light_set->lights[board->lightIndex];
        BoardGrid *size = board->grids[board->gridIndex];
        ColorRGBA color;
        ColorWord color2;

        color.r = size->lightColor.r;
        color.g = size->lightColor.g;
        color.b = size->lightColor.b;
        color.a = size->lightColor.a;
        stage_light_set_color_rgb(obj, &color, 0, 0);
        size = g_board->grids[g_board->gridIndex];
        stage_light_set_direction(obj, size->lightDir[0], size->lightDir[1], size->lightDir[2]);
        size = g_board->grids[g_board->gridIndex];
        color2.color.r = size->clearColor.r;
        color2.color.g = size->clearColor.g;
        color2.color.b = size->clearColor.b;
        color2.color.a = size->clearColor.a;
        scene_set_clear_color(g_light_set, color2.word);
    }
    g_script_data.pos += 1;
    return 1;
}

/* Skips an 8-byte operand and does nothing else. */
s32 script_op_nop_415540_38(void) {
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

/* Puts the clip of the board's stage entry (g_stage->entries[g_board->entrySlot]) with its
 * animation set op[0] in clip slot op[1] of the current camera node's animation
 * (cam_anim_set_clip), as script_op_cam_anim_from_actor does with an actor's clip; returns 1. */
s32 script_op_cam_anim_from_board(void) {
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
        IntList *list = (IntList *)entry->unk170;

        if (list != NULL) {
            __dt__7IntListFv(list, 1);
            entry->unk170 = NULL;
        }
        list = (IntList *)operator_new(8);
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
                intlist_append((IntList *)entry->unk170, (u8)low | ((x << 24) | (y << 16)));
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
        kind = g_script_data.regs[0].b;
        id = g_script_data.regs[1].hu;
        arg = g_script_data.regs[2].b;
    } else if (arg == 1) {
        id += 0x200;
    }
    switch (g_script_data.step) {
    case 0:
        g_script_data.regs[7].w = stage_entry_create(g_stage, -1, ((u32)kind << 16 | id) & 0x7FFFFFFF, -2, 0, 0, 0);
        g_script_data.step += 1;
    case 1:
        if (scene_is_built(g_stage->entries[g_script_data.regs[7].w])) {
            slot = actor_spawn(slot, g_script_data.regs[7].w, arg);
            g_battle_state.cards[slot].unk8 = id;
            actor_set_clip(g_stage->entries[g_script_data.regs[7].w], 6);
            actor_set_clip(g_stage->entries[g_script_data.regs[7].w], -1);
            actor_play_clip_object(&g_board_actors[slot], 0, 0, 0, 0, 0.0f, -1.0f, 0.0f, -1.0f);
            if (kind == 10) {
                StageEntry *entry = g_stage->entries[g_script_data.regs[7].w];
                igSkin *skin = g_stage->clips[entry->clip].ref1C;

                if (skin != NULL) {
                    node_visit_tree(skin->_skinnedGraph, 0, scene_node_clear_bound, 0);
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
        Actor *actor = &g_board_actors[i];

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
igVec4f cell_snap(Actor *actor);
}

/* Script opcode: moves the actors of code op[0] (0xFF: all 32) that are on the board and not
 * flagged 0x8000 to where cell_snap puts them, at 1.25 times the height of the cell there
 * (xform_move_to, time op[1..2], flags op[3..6]). */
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
        Actor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !(actor->flags & 0x8000)) {
            igVec4f target = cell_snap(actor);
            Board *board = g_board;
            target.y = board->worldHeight(target);
            xform_move_to((StageEntry *)actor, &target, time, flags);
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
    s32 rangeEnd;
    Actor *actor;
    s32 x;
    s32 mode;
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 mask;

    actor = &g_board_actors[actor_resolve_code(op[0], 0)];
    mask = op[4];
    state = op[1];
    sub = op[2];
    mode = op[3];
    x = 0;
    g_script_data.pos += 5;
    z = 0;
    y = -1;
    w = y;
    rangeEnd = 0;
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
        rangeEnd = g_script_data.code[g_script_data.pos];
        g_script_data.pos += 1;
    }
    if (y != -1 && w == -1) {
        w = y;
    }
    if (g_settings.bit2) {
        if (state == 2 && sub == 0) {
            if (flag_get_number(0x445, 2) == 2) {
                if (actor->info->owner == 0) {
                    pad_vibrate(&g_pads.pads[0], 0, 500000000, 0xFF);
                    pad_vibrate(&g_pads.pads[0], 1, 500000000, 0xF0);
                } else {
                    pad_vibrate(&D_004866A8, 0, 500000000, 0xFF);
                    pad_vibrate(&D_004866A8, 1, 500000000, 0xF0);
                }
            } else {
                pad_vibrate(&g_pads.pads[0], 0, 500000000, 0xFF);
                pad_vibrate(&g_pads.pads[0], 1, 500000000, 0xF0);
            }
        } else if (flag_get_number(0x445, 2) == 2) {
            if (actor->info->owner == 0) {
                pad_vibrate(&g_pads.pads[0], 0, 0, 0xFF);
                pad_vibrate(&g_pads.pads[0], 1, 0, 0xF0);
            } else {
                pad_vibrate(&D_004866A8, 0, 0, 0xFF);
                pad_vibrate(&D_004866A8, 1, 0, 0xF0);
            }
        } else {
            pad_vibrate(&g_pads.pads[0], 0, 0, 0xFF);
            pad_vibrate(&g_pads.pads[0], 1, 0, 0xF0);
        }
    }
    if (state == 3 && sub == 0 && flag_test(0x4AC)) {
        battle_fit_target_model();
    }
    if (actor->flags & 1) {
        actor_play_clip_object(actor, state, sub, rangeEnd, mode, x, y, z, w);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CB350", script_op_actor_state);
#endif

/* Waits (0x80) until the track of actor op[0]'s stage entry is done. */
s32 script_op_actor_wait(void) {
    Actor *actor = &g_board_actors[actor_resolve_code(g_script_data.code[g_script_data.pos], 0)];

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
        Actor *actor = &g_board_actors[i];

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
        Actor *actor = &g_board_actors[i];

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
StageEntry *actor_stage_entry(Actor *actor) {
    return g_stage->entries[actor->entry];
}

/* Passes op[0..2] to func_0032E630. */
s32 script_op_4155F0_9(void) {
    u8 *op = g_script_data.code + g_script_data.pos;

    func_0032E630(op[0], op[1], op[2]);
    g_script_data.pos += 3;
    return 1;
}

s32 script_op_nop_4155F0_10(void) {
    return 1;
}

s32 script_op_nop_4155F0_11(void) {
    return 1;
}

#ifdef NON_MATCHING
/* Calls actor_set_alpha (alpha op[1], two 16-bit operands) on the actors of code op[0]. */
s32 script_op_actor_set_alpha(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i;
    u8 alpha = op[1];
    u16 frames = op[2] | (op[3] << 8);
    u16 mode = op[4] | (op[5] << 8);
    s32 code = op[0];

    if (code == 0xFF) {
        i = 0;
    } else {
        i = actor_resolve_code(code, 0);
    }
    while (i >= 0) {
        Actor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !(actor->flags & 0x8000)) {
            actor_set_alpha(actor, alpha, frames, mode);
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

