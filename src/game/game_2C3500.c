/* Script opcodes on stage entries (the scene objects of g_stage): the tail of the jtbl_00415410
 * table, the stage-entry table D_00415470 (script_op_stage) that finds entries by id and shows,
 * moves, fades, places and loads them and runs their tracks down the entry chain, the memory-file
 * pair (script_op_memfile) and the start of the board-marker and cursor table jtbl_00415500
 * (script_op_marker). */
#include "common.h"
#include "game/fileload.h"
#include "game/scene.h"
#include <string.h>
#include "game/script.h"
#include "game/stage.h"
#include "game/light.h"
#include "game/actor.h"
#include <math.h>
#include "game/board.h"
#include "game/clock.h"
#include "game/anim.h"
#include "alchemy/igMemoryPool.h"
extern "C" u16 D_00486652;
extern "C" s32 stage_find_id(Stage *stage, s32 id, s32 start);
extern "C" void entry_show(StageEntry *entry, s32 on);
extern "C" void entry_chain_set_alpha(StageEntry *entry, s32 alpha, s32 frames, s32 mode);
extern "C" {
s32 stage_entry_stop_chain(Stage *stage, s32 slot);
s32 script_op_stage_stop_all(void);
void actor_show_part(StageEntry *entry, u8 part);
void actor_hide_part(StageEntry *entry, u8 part);
s32 track_check_end(Track *track);
}

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

extern "C" {

/* Handlers of script_op_marker, one per state. */
extern s32 (*jtbl_00415500[])(void);


s32 memfile_free(void *obj, const char *name);
s32 script_op_memfile(void);
s32 script_op_memfile_load(void);
s32 script_op_memfile_free(void);
s32 script_op_marker(void);

}

/* Script opcode with no operands that does nothing; returns 1. */
extern "C" s32 script_op_nop_415410_12(void) {
    return 1;
}

/* Script opcode that skips 0x13 bytes of operands unread; returns 1. */
extern "C" s32 script_op_nop_415410_13(void) {
    g_script_data.pos += 0x13;
    return 1;
}


extern "C" {
/* The board cell the script works on (x, y). */
void stage_light_set_direction(void *light, f32 x, f32 y, f32 z);
}

/* Script opcode: points the board's light along the operand's three s16 (x, y, z), normalised. */
extern "C" s32 script_op_light_direction(void) {
    void *light = g_light_set->lights[g_board->lightIndex];
    u8 *p = g_script_data.code + g_script_data.pos;
    f32 x = (s16)(p[1] << 8 | p[0]);
    f32 y = (s16)(p[3] << 8 | p[2]);
    f32 z = (s16)(p[5] << 8 | p[4]);
    f32 inv = 1.0 / sqrt(x * x + y * y + z * z);
    f32 nz = z * inv;
    f32 ny = y * inv;
    f32 nx = x * inv;
    if (light) {
        stage_light_set_direction(light, nx, ny, nz);
    }
    g_script_data.pos += 6;
    return 1;
}

/* Script opcode that skips 0x17 bytes of operands unread; returns 1. */
extern "C" s32 script_op_nop_415410_15(void) {
    g_script_data.pos += 0x17;
    return 1;
}

/* script_op_nop_415410_16 to _20: empty opcodes that return 1. */
extern "C" s32 script_op_nop_415410_16(void) {
    return 1;
}

extern "C" s32 script_op_nop_415410_17(void) {
    return 1;
}

extern "C" s32 script_op_nop_415410_18(void) {
    return 1;
}

extern "C" s32 script_op_nop_415410_19(void) {
    return 1;
}

extern "C" s32 script_op_nop_415410_20(void) {
    return 1;
}

/* Calls the handler of the stage-entry table D_00415470 that g_script_subop picks and returns
 * its result. */
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", script_op_stage);

/* Entry 0 of the stage opcode table D_00415470, run in steps (g_script_subop),
 * unverified (no matching body yet): makes a stage entry with the id special_id_get(op[0..1]) for archive kind and id from the
 * operands (stage_find_id looks for one with that id first), straight from
 * stage_entry_create_short when file_entry_size(kind, id) is 0, otherwise by loading the file
 * (file_load_start) into stage_entry_create_parts as script_op_entry_load does; then clip 9 and
 * actor_make_lists once built, freeing the loaded data. Returns 0x80 while waiting. */
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", script_op_stage_entry_load);

/* difference 19: the game keeps the branch-likely slot's original and a nop before the join */
#ifdef NON_MATCHING
/* Script opcode: for every stage entry with the id special_id_get(op[0..1]), entry_show(entry,
 * 0) when flag 0x1000000 is set, otherwise stage_entry_stop_chain on its slot. */
extern "C" s32 script_op_entry_stop(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u16 id = special_id_get(op[0] | (op[1] << 8));
    s32 slot = stage_find_id(g_stage, id, 0);

    while (slot >= 0) {
        StageEntry *entry = g_stage->entries[slot];
        if (entry->flags & 0x1000000) {
            entry_show(entry, 0);
        } else {
            stage_entry_stop_chain(g_stage, slot);
        }
        slot = stage_find_id(g_stage, id, slot + 1);
    }
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", script_op_entry_stop);
#endif

/* Script opcode: entry_show(entry, the signed third operand) on every stage entry with the
 * id special_id_get maps the first (16-bit) operand to. */
extern "C" s32 script_op_entry_show(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 raw = op[0] | op[1] << 8;
    s32 arg = (s8)op[2];
    u16 id = special_id_get(raw);
    s32 i;

    for (i = stage_find_id(g_stage, id, 0); i >= 0; i = stage_find_id(g_stage, id, i + 1)) {
        entry_show(g_stage->entries[i], arg);
    }
    g_script_data.pos += 3;
    return 1;
}

/* Script opcode: on every stage entry with the id special_id_get(op[0..1]) and the entries
 * chained after it, sets the track up (Track slot 0x24, as anim_track_setup) with mode op[2] & 0xF
 * and up to four s16 values and a byte that the bits of op[3] say follow (bit 0 the first
 * value, 0; bit 1 a fallback for the third, used when bit 3 gives none; bit 2 the second, 0;
 * bit 3 the third, -1; bit 4 the byte, 0); then entry_set_flags with the flags op[2] >> 4 picks,
 * as script_op_entry_track_mode. Returns 1. */
#ifdef NON_MATCHING
extern "C" {
void entry_chain_track_setup(StageEntry *entry, s32 arg, s32 mode, f32 r, f32 g, f32 b, f32 a);
s32 entry_link_flags(EntryLink *link);
StageEntry *entry_link_next(EntryLink *link);
void entry_set_flags(StageEntry *entry, u32 mask, s32 on);
}
extern "C" s32 script_op_entry_track_setup(void) {
    s32 i;
    s32 fallback = -1;
    u8 mode;
    s32 r = 0;
    s32 g = 0;
    s32 b = -1;
    s32 a = 0;
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 kind = (op[2] & 0xF0) >> 4;
    u8 mask;
    u16 id;

    mode = op[2] & 0xF;
    mask = op[3];
    id = special_id_get(op[0] | op[1] << 8);
    g_script_data.pos += 4;
    if (mask & 1) {
        op = g_script_data.code + g_script_data.pos;
        r = (s16)(op[0] | op[1] << 8);
        g_script_data.pos += 2;
    }
    if (mask & 2) {
        op = g_script_data.code + g_script_data.pos;
        fallback = (s16)(op[0] | op[1] << 8);
        g_script_data.pos += 2;
    }
    if (mask & 4) {
        op = g_script_data.code + g_script_data.pos;
        g = (s16)(op[0] | op[1] << 8);
        g_script_data.pos += 2;
    }
    if (mask & 8) {
        op = g_script_data.code + g_script_data.pos;
        b = (s16)(op[0] | op[1] << 8);
        g_script_data.pos += 2;
    }
    if (mask & 0x10) {
        a = g_script_data.code[g_script_data.pos];
        g_script_data.pos += 1;
    }
    if (fallback != -1 && b == -1) {
        b = fallback;
    }
    for (i = stage_find_id(g_stage, id, 0); i >= 0; i = stage_find_id(g_stage, id, i + 1)) {
        StageEntry *entry = g_stage->entries[i];
        if (entry_link_next((EntryLink *)entry->unk120) != NULL &&
            (entry_link_flags((EntryLink *)entry_link_next((EntryLink *)entry->unk120)->unk120) & 2)) {
            entry_chain_track_setup(entry_link_next((EntryLink *)entry->unk120), 0, mode, r, g, b, a);
        }
        if (entry->track != NULL) {
            entry->track->setup(0, mode, r, g, b, a);
        }
        switch (kind) {
        case 0:
            entry_set_flags(entry, 0x60000, 0);
            break;
        case 1:
            entry_set_flags(entry, 0x20000, 1);
            break;
        case 2:
            entry_set_flags(entry, 0x40000, 1);
            break;
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", script_op_entry_track_setup);
#endif

/* Calls Track slot 0x24 (the set-up, as anim_track_setup) with the six arguments on the entry's
 * track and, first, on every entry chained after it while their links have bit 1. */
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", entry_chain_track_setup);

/* Returns the flags of a stage entry's link (the member at 0x120); bit 1 means the chained
 * entry moves with this one. */
extern "C" s32 entry_link_flags(EntryLink *link) {
    return link->flags;
}

/* Returns the entry a stage entry's link points to (the word at 0x128), or NULL. */
extern "C" StageEntry *entry_link_next(EntryLink *link) {
    return link->target;
}

/* only a second nop before the inner loop's head is left (row in docs/hard-functions.md) */
/* Script opcode: waits (0x80) while any stage entry with the id special_id_get(op[0..1]), or any
 * entry chained after one, has a track still running (track_check_end 0). */
extern "C" s32 script_op_entry_track_wait(void) {
    s32 slot;
    StageEntry *entry;
    u8 *op = g_script_data.code + g_script_data.pos;
    u16 id = special_id_get(op[0] | (op[1] << 8));

    for (slot = stage_find_id(g_stage, id, 0); slot >= 0; slot = stage_find_id(g_stage, id, slot + 1)) {
        entry = g_stage->entries[slot];
        do {
            if (!track_check_end(entry->track)) {
                return 0x80;
            }
            entry = entry->next;
        } while (entry != NULL);
    }
    g_script_data.pos += 2;
    return 1;
}

/* the loop is solved (entryAt); left: the lone nop before the increment (difference 33/4) */
/* Script opcode: renames stage entries: with op[0] > 0 an entry with id op[3..4] gets the id
 * special_id_get(op[1..2]); any other entry with that id gets op[3..4]. */
extern "C" s32 script_op_entry_rename(void) {
    s32 i;
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 mode = op[0];
    u16 to = op[3] | (op[4] << 8);
    u16 from = special_id_get(op[1] | (op[2] << 8));

    for (i = 0; i < 0x100; i++) {
        StageEntry *entry = g_stage->entryAt(i);
        if (entry != NULL) {
            if (mode > 0 && to == entry->id) {
                entry->id = from;
            } else if (from == entry->id) {
                entry->id = to;
            }
        }
    }
    g_script_data.pos += 5;
    return 1;
}


/* Script opcode: actor_set_clip(entry, the third operand) on every stage entry with the id
 * special_id_get maps the first (16-bit) operand to, when the third operand is below 11. */
extern "C" s32 script_op_entry_set_clip(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 raw = op[0] | op[1] << 8;
    u8 arg = op[2];
    u16 id = special_id_get(raw);
    s32 i;

    for (i = stage_find_id(g_stage, id, 0); i >= 0; i = stage_find_id(g_stage, id, i + 1)) {
        if (arg < 11) {
            actor_set_clip(g_stage->entries[i], arg);
        }
    }
    g_script_data.pos += 3;
    return 1;
}

#ifdef NON_MATCHING
/* difference 19: the game keeps a nop in the if's branch slot and one before the join */
/* Script opcode: shows (op[3] != 0) or hides part op[2] of every stage entry with the id
 * special_id_get(op[0..1]). */
extern "C" s32 script_op_entry_show_part(void) {
    s32 slot;
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 raw = op[0] | op[1] << 8;
    u8 part = op[2];
    u8 show = op[3] ? 1 : 0;
    u16 id = special_id_get(raw);

    for (slot = stage_find_id(g_stage, id, 0); slot >= 0; slot = stage_find_id(g_stage, id, slot + 1)) {
        if (show) {
            actor_show_part(g_stage->entries[slot], part);
        } else {
            actor_hide_part(g_stage->entries[slot], part);
        }
    }
    g_script_data.pos += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", script_op_entry_show_part);
#endif

extern "C" void *xform_move_to(Pose *pose, UnkActorVec4 *target, s32 time, s32 flags);
/* Script opcode: xform_move_to (a move of the pose) towards (op[2..3], op[4..5], op[6..7], 1) over
 * op[8..9] with op[10..11], on every stage entry with the id special_id_get(op[0..1]). */
extern "C" s32 script_op_entry_move(void) {
    s32 i;
    u8 *op = g_script_data.code + g_script_data.pos;
    u16 raw = op[0] | op[1] << 8;
    f32 x = (s16)(u16)(op[2] | (op[3] << 8));
    f32 y = (s16)(u16)(op[4] | (op[5] << 8));
    f32 z = (s16)(u16)(op[6] | (op[7] << 8));
    s32 time = (u16)(op[8] | op[9] << 8);
    s32 flags = (u16)(op[10] | op[11] << 8);
    u16 id = special_id_get(raw);

    for (i = stage_find_id(g_stage, id, 0); i >= 0; i = stage_find_id(g_stage, id, i + 1)) {
        StageEntry *entry = g_stage->entries[i];
        UnkActorVec4 target;
        target.x = x;
        target.y = y;
        target.z = z;
        target.w = 1.0f;
        xform_move_to(&entry->pose, &target, time, flags);
    }
    g_script_data.pos += 12;
    return 1;
}

extern "C" void xform_scale_to(Pose *pose, UnkActorVec4 *target, s32 time, s32 flags);
/* Script opcode: xform_scale_to on the pose towards (op[2..3], op[4..5], op[6..7]) / 256 (w 1) over
 * op[8..9] with op[10..11], on every stage entry with the id special_id_get(op[0..1]). */
extern "C" s32 script_op_entry_scale(void) {
    s32 i;
    u8 *op = g_script_data.code + g_script_data.pos;
    u16 raw = op[0] | op[1] << 8;
    f32 x = (s16)(u16)(op[2] | (op[3] << 8)) / 256.0f;
    f32 y = (s16)(u16)(op[4] | (op[5] << 8)) / 256.0f;
    f32 z = (s16)(u16)(op[6] | (op[7] << 8)) / 256.0f;
    s32 time = (u16)(op[8] | op[9] << 8);
    s32 flags = (u16)(op[10] | op[11] << 8);
    u16 id = special_id_get(raw);

    for (i = stage_find_id(g_stage, id, 0); i >= 0; i = stage_find_id(g_stage, id, i + 1)) {
        StageEntry *entry = g_stage->entries[i];
        UnkActorVec4 target;
        target.x = x;
        target.y = y;
        target.z = z;
        target.w = 1.0f;
        xform_scale_to(&entry->pose, &target, time, flags);
    }
    g_script_data.pos += 12;
    return 1;
}

/* Script opcode: xform_turn_to_angles (a turn, as script_op_anim2d_rotate) by the s16 angles op[2..7]
 * (thousandths of a radian for the first, unverified) over op[8..9] with op[10..11], on every
 * stage entry with the id special_id_get(op[0..1]). Returns 1. */
extern "C" igVec4f *xform_get_angles(Pose *pose);
extern "C" void xform_turn_to_angles(Pose *pose, igVec4f *angles, s32 time, s32 mode);

#ifdef NON_MATCHING
extern "C" s32 script_op_entry_rotate(void) {
    s32 i;
    u8 *op = g_script_data.code + g_script_data.pos;
    f32 x = (s16)(u16)(op[2] | (op[3] << 8)) / 1000.0f;
    f32 y = (s16)(u16)(op[4] | (op[5] << 8)) / 1000.0f;
    f32 z = (s16)(u16)(op[6] | (op[7] << 8)) / 1000.0f;
    s32 time = (u16)(op[8] | op[9] << 8);
    s32 flags = (u16)(op[10] | op[11] << 8);
    u16 id = special_id_get(op[0] | op[1] << 8);

    for (i = stage_find_id(g_stage, id, 0); i >= 0; i = stage_find_id(g_stage, id, i + 1)) {
        igVec4f *cur = xform_get_angles(&g_stage->entries[i]->pose);
        igVec4f target;
        f32 d;

        d = x - cur->x;
        if ((d < 0.0f ? -d : d) >= 3.141592f) {
            if (x > cur->x) {
                x = cur->x - (6.283184f - (d < 0.0f ? -d : d));
            } else {
                x = cur->x + (6.283184f - (d < 0.0f ? -d : d));
            }
        }
        d = y - cur->y;
        if ((d < 0.0f ? -d : d) >= 3.141592f) {
            if (y > cur->y) {
                y = cur->y - (6.283184f - (d < 0.0f ? -d : d));
            } else {
                y = cur->y + (6.283184f - (d < 0.0f ? -d : d));
            }
        }
        d = z - cur->z;
        if ((d < 0.0f ? -d : d) >= 3.141592f) {
            if (z > cur->z) {
                z = cur->z - (6.283184f - (d < 0.0f ? -d : d));
            } else {
                z = cur->z + (6.283184f - (d < 0.0f ? -d : d));
            }
        }
        target.x = x;
        target.y = y;
        target.z = z;
        target.w = 1.0f;
        xform_turn_to_angles(&g_stage->entries[i]->pose, &target, time, flags);
    }
    g_script_data.pos += 12;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", script_op_entry_rotate);
#endif

/* Script opcode: entry_chain_set_alpha (alpha, as board_set_alpha) op[2] over op[3..4] with op[5..6] on
 * every stage entry with the id special_id_get(op[0..1]). Returns 1. */
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", script_op_entry_set_alpha);

/* Script opcode: entry_chain_set_color (colour, as board_set_color) with the four bytes op[2..5] over
 * op[6..7] with op[8..9] on every stage entry with the id special_id_get(op[0..1]). Returns 1. */
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", script_op_entry_set_color);

extern "C" void entry_chain_set_speed(StageEntry *entry, f32 speed);
/* Script opcode: sets the speed (op[2..3] / 256) of every stage entry with the id
 * special_id_get(op[0..1]), and of the entry linked after one when its link flags have bit 1. */
extern "C" s32 script_op_entry_track_speed(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u16 raw = op[0] | op[1] << 8;
    f32 speed = (u16)(op[2] | op[3] << 8) / 256.0f;
    u16 id = special_id_get(raw);
    s32 i;

    for (i = stage_find_id(g_stage, id, 0); i >= 0; i = stage_find_id(g_stage, id, i + 1)) {
        StageEntry *entry = g_stage->entries[i];
        if (entry_link_next((EntryLink *)entry->unk120) != NULL &&
            (entry_link_flags((EntryLink *)entry_link_next((EntryLink *)entry->unk120)->unk120) & 2)) {
            entry_chain_set_speed(entry_link_next((EntryLink *)entry->unk120), speed);
        }
        entry->track->setSpeed(speed);
    }
    g_script_data.pos += 4;
    return 1;
}

/* Calls Track::setSpeed on every entry chained after the entry (while their links have bit 1),
 * the last first, then on the entry's own track. */
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", entry_chain_set_speed);

extern "C" {
void entry_set_flags(StageEntry *entry, u32 mask, s32 on);
void entry_chain_set_mode(StageEntry *entry, u32 mode);
}
#ifdef NON_MATCHING
/* Script opcode: on every stage entry with the id special_id_get(op[0..1]): resumes its track
 * and the linked entries' (entry_chain_resume), sets the track mode op[2] & 0xF (entry_chain_set_mode on the
 * linked ones), then entry_set_flags with the flags op[2] >> 4 picks (0: 0x60000 off, 1: 0x20000,
 * 2: 0x40000). */
extern "C" s32 script_op_entry_track_mode(void) {
    s32 i;
    u8 *op = g_script_data.code + g_script_data.pos;
    u16 raw = op[0] | op[1] << 8;
    u8 kind = (op[2] & 0xF0) >> 4;
    u8 mode = op[2] & 0xF;
    u16 id = special_id_get(raw);

    for (i = stage_find_id(g_stage, id, 0); i >= 0; i = stage_find_id(g_stage, id, i + 1)) {
        StageEntry *entry = g_stage->entries[i];
        if (entry_link_next((EntryLink *)entry->unk120) != NULL &&
            (entry_link_flags((EntryLink *)entry_link_next((EntryLink *)entry->unk120)->unk120) & 2)) {
            entry_chain_resume(entry_link_next((EntryLink *)entry->unk120));
        }
        entry->track->resume();
        if (entry_link_next((EntryLink *)entry->unk120) != NULL &&
            (entry_link_flags((EntryLink *)entry_link_next((EntryLink *)entry->unk120)->unk120) & 2)) {
            entry_chain_set_mode(entry_link_next((EntryLink *)entry->unk120), mode);
        }
        entry->track->setMode(mode);
        switch (kind) {
        case 0:
            entry_set_flags(entry, 0x60000, 0);
            break;
        case 1:
            entry_set_flags(entry, 0x20000, 1);
            break;
        case 2:
            entry_set_flags(entry, 0x40000, 1);
            break;
        }
    }
    g_script_data.pos += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", script_op_entry_track_mode);
#endif

/* entry_chain_set_speed's walk with Track::setMode: the chained entries, then the entry itself. */
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", entry_chain_set_mode);

/* entry_chain_set_speed's walk with Track::resume: the chained entries, then the entry itself. */
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", entry_chain_resume);

/* Script opcode: resumes (op[2] != 0) or pauses the track of every stage entry with the id
 * special_id_get(op[0..1]), and the entries linked after it (entry_chain_resume, entry_chain_pause). */
extern "C" s32 script_op_entry_track_run(void) {
    s32 i;
    u8 *op = g_script_data.code + g_script_data.pos;
    u16 raw = op[0] | op[1] << 8;
    u8 on = op[2] ? 1 : 0;
    u16 id = special_id_get(raw);

    for (i = stage_find_id(g_stage, id, 0); i >= 0; i = stage_find_id(g_stage, id, i + 1)) {
        StageEntry *entry = g_stage->entries[i];
        if (on) {
            if (entry_link_next((EntryLink *)entry->unk120) != NULL &&
                (entry_link_flags((EntryLink *)entry_link_next((EntryLink *)entry->unk120)->unk120) & 2)) {
                entry_chain_resume(entry_link_next((EntryLink *)entry->unk120));
            }
            entry->track->resume();
        } else {
            if (entry_link_next((EntryLink *)entry->unk120) != NULL &&
                (entry_link_flags((EntryLink *)entry_link_next((EntryLink *)entry->unk120)->unk120) & 2)) {
                entry_chain_pause(entry_link_next((EntryLink *)entry->unk120));
            }
            entry->track->pause();
        }
    }
    g_script_data.pos += 3;
    return 1;
}

/* entry_chain_set_speed's walk with Track::pause: the chained entries, then the entry itself. */
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", entry_chain_pause);

/* Empty opcode of the stage-entry table; returns 1. */
extern "C" s32 script_op_nop_415470_16(void) {
    return 1;
}

/* Script opcode in steps: when op[0] is 0, op[2] & 0x7F is 7 and op[5] is 0xFC it only skips its 6
 * bytes. Step 0 takes the board's stage entry op[2] (g_board->stageEntries): kind 1 uses that entry
 * itself, any other kind creates a new entry of the same owner (stage_entry_create, flags 0x20);
 * the slot goes in regs[7]. Step 1 (straight after, without waiting) gives the entry id op[1],
 * shows it, restarts its tracks (setup 0, 1, 0, 0, -1, 0), turns it to op[3..4] degrees about y,
 * sets entry_set_flags flag 0x20000 (kind 1) or clip 9 then -1 and flag 0x40000, then moves it to
 * (op[5..6], op[7..8], op[9..10]) when op[0] is set, else to actor op[5]. Returns 1; 0x81 on any
 * other step. */
#ifdef NON_MATCHING
extern "C" {
s32 intlist_get(IntList *list, s32 i);
s32 actor_clip_owner(StageEntry *entry);
s32 stage_entry_create(Stage *stage, s32 slot, s32 owner, s32, s32, s32, u32 flags);
void entry_chain_track_setup(StageEntry *entry, s32 arg, s32 mode, f32 r, f32 g, f32 b, f32 a);
void xform_turn_to_angles(Pose *pose, igVec4f *angles, s32 time, s32 mode);
void entry_set_flags(StageEntry *entry, u32 mask, s32 on);
}
extern "C" s32 script_op_entry_spawn(void) {
    StageEntry *entry;
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 id = op[1];

    switch (g_script_data.step) {
    case 0: {
        s32 slot;
        StageEntry *source;

        if (op[0] == 0 && (op[2] & 0x7F) == 7 && op[5] == 0xFC) {
            g_script_data.pos += 6;
            return 1;
        }
        slot = intlist_get(&g_board->stageEntries, op[2]);
        source = g_stage->entries[slot];
        if (op[2] == 1) {
            g_script_data.regs[7].w = slot;
        } else {
            g_script_data.regs[7].w = stage_entry_create(g_stage, -1, actor_clip_owner(source), -2, 0, 0, 0x20);
        }
        g_script_data.step++;
    }
    case 1: {
        f32 angle;
        UnkActorVec4 target;
        igVec4f angles;

        entry = g_stage->entries[g_script_data.regs[7].w];
        entry->id = id;
        angle = 3.141592f * (s16)(op[4] << 8 | op[3]) / 180.0f;
        entry_show(entry, 1);
        if (entry_link_next((EntryLink *)entry->unk120) != NULL &&
            (entry_link_flags((EntryLink *)entry_link_next((EntryLink *)entry->unk120)->unk120) & 2)) {
            entry_chain_track_setup(entry_link_next((EntryLink *)entry->unk120), 0, 1, 0.0f, 0.0f, -1.0f, 0.0f);
        }
        if (entry->track != NULL) {
            entry->track->setup(0, 1, 0.0f, 0.0f, -1.0f, 0.0f);
        }
        angles.x = 0.0f;
        angles.y = angle;
        angles.z = 0.0f;
        angles.w = 1.0f;
        xform_turn_to_angles(&entry->pose, &angles, 0, 0);
        if (op[2] == 1) {
            entry_set_flags(entry, 0x20000, 1);
        } else {
            actor_set_clip(entry, 9);
            actor_set_clip(entry, -1);
            entry_set_flags(entry, 0x40000, 1);
        }
        if (op[0] != 0) {
            f32 x = (s16)(op[6] << 8 | op[5]);
            f32 z = (s16)(op[10] << 8 | op[9]);
            f32 y = (s16)(op[8] << 8 | op[7]);
            target.x = x;
            target.y = y;
            target.z = z;
            target.w = 1.0f;
            xform_move_to(&entry->pose, &target, 0, 0);
            g_script_data.pos += 11;
            return 1;
        }
        xform_move_to(&entry->pose, (UnkActorVec4 *)&g_board_actors[actor_resolve_code(op[5], 0)], 0, 0);
        g_script_data.pos += 6;
        return 1;
    }
    }
    return 0x81;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", script_op_entry_spawn);
#endif

/* Script opcode: by op[2], on every stage entry with the id special_id_get(op[0..1]): 2 moves
 * and turns it to actor op[3], 0 makes it follow that actor (entry_place_in_frame), 1 places it
 * between actors op[3] and op[4] (entry_place_between); then entry_set_flags flag 0x10000. */
#ifdef NON_MATCHING
extern "C" {
igVec4f *xform_get_angles(Pose *pose);
void xform_turn_to_angles(Pose *pose, igVec4f *angles, s32 time, s32 mode);
}
extern "C" s32 script_op_entry_place_on_actor(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 mode = op[2];
    s32 id = special_id_get(op[0] | op[1] << 8);
    s32 i;

    switch (mode) {
    case 2: {
        Actor *actor = &g_board_actors[actor_resolve_code(op[3], 0)];
        for (i = stage_find_id(g_stage, id, 0); i >= 0; i = stage_find_id(g_stage, id, i + 1)) {
            StageEntry *entry = g_stage->entries[i];
            if (entry != NULL) {
                xform_move_to(&entry->pose, (UnkActorVec4 *)actor, 0, 0);
                xform_turn_to_angles(&entry->pose, xform_get_angles((Pose *)actor), 0, 0);
            }
        }
        g_script_data.pos += 1;
        break;
    }
    case 0: {
        s32 leader = actor_resolve_code(op[3], 0);
        for (i = stage_find_id(g_stage, id, 0); i >= 0; i = stage_find_id(g_stage, id, i + 1)) {
            StageEntry *entry = g_stage->entries[i];
            if (entry != NULL) {
                s32 slot = g_board_actors[leader].entry;
                entry->follow = (s32 (*)(Pose *, StageEntry *))entry_place_in_frame;
                entry->actor = slot;
                entry->pose.t.flags |= 3;
                entry_set_flags(entry, 0x10000, 1);
            }
        }
        g_script_data.pos += 1;
        break;
    }
    case 1: {
        s32 from = actor_resolve_code(op[3], 0);
        s32 to = actor_resolve_code(op[4], 0);
        for (i = stage_find_id(g_stage, id, 0); i >= 0; i = stage_find_id(g_stage, id, i + 1)) {
            StageEntry *entry = g_stage->entries[i];
            if (entry != NULL) {
                u16 second = g_board_actors[to].entry;
                u16 first = g_board_actors[from].entry;
                entry->follow = (s32 (*)(Pose *, StageEntry *))entry_place_between;
                entry->actor = first | second << 16;
                entry->pose.t.flags |= 3;
                entry_set_flags(entry, 0x10000, 1);
            }
        }
        g_script_data.pos += 2;
        break;
    }
    }
    g_script_data.pos += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", script_op_entry_place_on_actor);
#endif


/* Four signed bytes packed low byte first, as entry_place_at_camera reads them. */
static inline s32 func_002C6460_pack(s8 x, s8 y, s8 z, s8 w) {
    return (u8)x | (u8)y << 8 | (u8)z << 16 | (u8)w << 24;
}

/* Script opcode: every stage entry with the id special_id_get(op[0..1]) follows the camera
 * (entry_place_at_camera) at the four signed bytes op[2..5]. */
extern "C" s32 script_op_entry_follow_camera(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 raw = op[0] | op[1] << 8;
    s32 x = (s8)op[2];
    s32 y = (s8)op[3];
    s32 z = (s8)op[4];
    s32 w = (s8)op[5];
    u16 id = special_id_get(raw);
    s32 i;

    for (i = stage_find_id(g_stage, id, 0); i >= 0; i = stage_find_id(g_stage, id, i + 1)) {
        StageEntry *entry = g_stage->entries[i];
        entry->follow = (s32 (*)(Pose *, StageEntry *))entry_place_at_camera;
        entry->actor = func_002C6460_pack(x, y, z, w);
        entry->pose.t.flags |= 3;
    }
    g_script_data.pos += 6;
    return 1;
}


/* Script opcode: every stage entry with the id special_id_get(op[0..1]) gets the follow routine
 * op[2] picks (0: entry_face_camera, 1: entry_take_camera_heading) and no leader. */
extern "C" s32 script_op_entry_face_camera(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 mode = op[2];
    s32 raw = op[0] | op[1] << 8;
    s32 id = special_id_get(raw);
    s32 i;

    switch (mode) {
    case 0:
        for (i = stage_find_id(g_stage, id, 0); i >= 0; i = stage_find_id(g_stage, id, i + 1)) {
            StageEntry *entry = g_stage->entries[i];
            entry->follow = (s32 (*)(Pose *, StageEntry *))entry_face_camera;
            entry->actor = 0;
            entry->pose.t.flags |= 3;
        }
        break;
    case 1:
        for (i = stage_find_id(g_stage, id, 0); i >= 0; i = stage_find_id(g_stage, id, i + 1)) {
            StageEntry *entry = g_stage->entries[i];
            entry->follow = (s32 (*)(Pose *, StageEntry *))entry_take_camera_heading;
            entry->actor = 0;
            entry->pose.t.flags |= 3;
        }
        break;
    }
    g_script_data.pos += 3;
    return 1;
}

/* Script opcode in steps: step 0 creates a stage entry (kept in regs[7]) of the same owner
 * (actor_clip_owner) as the first entry with the id special_id_get(op[1]); step 1 waits until it
 * is built, sets clips 9 and -1, entry_show 1, restarts its track and the linked entry's
 * (setup 0, 1, 0, 0, -1, 0), turns it to op[2..3] degrees about y, entry_set_flags 0x40020, then
 * moves it to (op[4..5], op[6..7], op[8..9]) when op[0] is set, else to actor op[4]. Returns 0x80
 * while waiting, 1 when done. */
#ifdef NON_MATCHING
extern "C" {
s32 actor_clip_owner(StageEntry *entry);
s32 stage_entry_create(Stage *stage, s32 slot, s32 owner, s32, s32, s32, u32 flags);
void entry_chain_track_setup(StageEntry *entry, s32 arg, s32 mode, f32 r, f32 g, f32 b, f32 a);
void xform_turn_to_angles(Pose *pose, igVec4f *angles, s32 time, s32 mode);
}
extern "C" s32 script_op_entry_copy(void) {
    StageEntry *entry;
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 code = op[1];

    switch (g_script_data.step) {
    case 0: {
        u8 id = special_id_get(code);
        s32 slot = stage_find_id(g_stage, id, 0);
        g_script_data.regs[7].w =
            stage_entry_create(g_stage, -1, actor_clip_owner(g_stage->entries[slot]), -2, 0, 0, 0);
        g_script_data.step++;
    }
    case 1:
        entry = g_stage->entries[g_script_data.regs[7].w];
        if (scene_is_built(entry)) {
            f32 angle = 3.141592f * (s16)(op[3] << 8 | op[2]) / 180.0f;
            UnkActorVec4 target;
            igVec4f angles;
            actor_set_clip(entry, 9);
            actor_set_clip(entry, -1);
            entry_show(entry, 1);
            if (entry_link_next((EntryLink *)entry->unk120) != NULL &&
                (entry_link_flags((EntryLink *)entry_link_next((EntryLink *)entry->unk120)->unk120) & 2)) {
                entry_chain_track_setup(entry_link_next((EntryLink *)entry->unk120), 0, 1, 0.0f, 0.0f, -1.0f, 0.0f);
            }
            if (entry->track != NULL) {
                entry->track->setup(0, 1, 0.0f, 0.0f, -1.0f, 0.0f);
            }
            angles.x = 0.0f;
            angles.y = angle;
            angles.z = 0.0f;
            angles.w = 1.0f;
            xform_turn_to_angles(&entry->pose, &angles, 0, 0);
            entry_set_flags(entry, 0x40020, 1);
            if (op[0] != 0) {
                f32 x = (s16)(op[5] << 8 | op[4]);
                f32 z = (s16)(op[9] << 8 | op[8]);
                f32 y = (s16)(op[7] << 8 | op[6]);
                target.x = x;
                target.y = y;
                target.z = z;
                target.w = 1.0f;
                xform_move_to(&entry->pose, &target, 0, 0);
                g_script_data.pos += 10;
                return 1;
            }
            xform_move_to(&entry->pose, (UnkActorVec4 *)&g_board_actors[actor_resolve_code(op[4], 0)], 0, 0);
            g_script_data.pos += 5;
            return 1;
        }
        break;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", script_op_entry_copy);
#endif

extern "C" {
extern void *g_effect_list;
void effect_list_remove_id(void *a, s32 slot);
void effect_list_set_entry(void *a, s32 slot, s32 c);
void effect_list_show(void *a, s32 slot, s32 c);
void effect_list_set_value(void *a, s32 slot, f32 c);
}
#ifdef NON_MATCHING
/* Script opcode: on every stage entry slot with the id special_id_get(op[1]), the g_effect_list call
 * op[0] picks (script_op_actors_effect's set, by stage slot): 1 and 2 with op[2], 3 with op[2] as a float. */
extern "C" s32 script_op_entry_effect(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 id = special_id_get(op[1]);
    s32 i;

    for (i = stage_find_id(g_stage, id, 0); i >= 0; i = stage_find_id(g_stage, id, i + 1)) {
        switch (op[0]) {
        case 1:
            effect_list_set_entry(g_effect_list, i, op[2]);
            break;
        case 0:
            effect_list_remove_id(g_effect_list, i);
            break;
        case 2:
            effect_list_show(g_effect_list, i, op[2]);
            break;
        case 3:
            effect_list_set_value(g_effect_list, i, (u32)op[2]);
            break;
        }
    }
    switch (op[0]) {
    case 0:
        g_script_data.pos += 2;
        break;
    case 1:
    case 2:
    case 3:
        g_script_data.pos += 3;
        break;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", script_op_entry_effect);
#endif

/* Script opcode in steps: the entries with id op[0] are set to alpha 0 and fade to 0x80 over
 * op[1..2] frames; once their track animations end (anim_find_in_range) it holds op[3..4] frames
 * (a float count in regs[1], adding g_frame_time), fades them to 0 over op[5..6], waits for the
 * animations and holds op[7..8]. regs[0] counts the passes: while it is below op[9..10] it goes
 * back to the fade in and returns 0; then it moves past the 11 operand bytes and returns 1.
 * Returns 0x80 while it runs. */
extern "C" s32 script_op_entry_fade_in_out(void) {
    s32 i;
    u8 *op = &g_script_data.code[g_script_data.pos];

    u8 id = op[0];
    u16 fadeIn = (op[2] << 8) | op[1];
    u32 holdIn = (u16)((op[4] << 8) | op[3]);
    u16 fadeOut = (op[6] << 8) | op[5];
    u32 holdOut = (u16)((op[8] << 8) | op[7]);
    u16 count = (op[10] << 8) | op[9];
    f32 timer;
    bool busy = false;

    switch (g_script_data.step) {
    case 0:
        g_script_data.regs[0].w = 0;
        g_script_data.step++;
    case 1:
        for (i = stage_find_id(g_stage, id, 0); i >= 0; i = stage_find_id(g_stage, id, i + 1)) {
            StageEntry *entry = g_stage->entries[i];

            entry_chain_set_alpha(entry, 0, 0, 0);
            entry_chain_set_alpha(entry, 0x80, fadeIn, 0);
        }
        g_script_data.step++;
    case 2:
        for (i = stage_find_id(g_stage, id, 0); i >= 0; i = stage_find_id(g_stage, id, i + 1)) {
            Track *track = g_stage->entries[i]->track;

            if (anim_find_in_range((u32)track + 0x40, (u32)track + 0x44)) {
                busy = true;
            }
        }
        if (busy) {
            break;
        }
        g_script_data.regs[1].w = 0;
        g_script_data.step++;
    case 3:
        timer = *(f32 *)&g_script_data.regs[1];
        if (timer < holdIn) {
            timer += g_frame_time;
            g_script_data.regs[1].w = *(s32 *)&timer;
            break;
        }
        for (i = stage_find_id(g_stage, id, 0); i >= 0; i = stage_find_id(g_stage, id, i + 1)) {
            entry_chain_set_alpha(g_stage->entries[i], 0, fadeOut, 0);
        }
        g_script_data.step++;
    case 4:
        for (i = stage_find_id(g_stage, id, 0); i >= 0; i = stage_find_id(g_stage, id, i + 1)) {
            Track *track = g_stage->entries[i]->track;

            if (anim_find_in_range((u32)track + 0x40, (u32)track + 0x44)) {
                busy = true;
            }
        }
        if (busy) {
            break;
        }
        g_script_data.regs[1].w = 0;
        g_script_data.step++;
    case 5:
        timer = *(f32 *)&g_script_data.regs[1];
        if (timer < holdOut) {
            timer += g_frame_time;
            g_script_data.regs[1].w = *(s32 *)&timer;
            break;
        }
        g_script_data.regs[0].w++;
        if ((u32)g_script_data.regs[0].w < count) {
            g_script_data.step = 1;
            return 0;
        }
        g_script_data.pos += 11;
        return 1;
    }
    return 0x80;
}

/* Script opcode: script_op_entry_track_wait's wait, skipped when the second operand's bits are set in
 * D_00486652; the operands are 4 bytes. */
extern "C" s32 script_op_entry_track_wait_unless(void) {
    s32 slot;
    StageEntry *entry;
    s32 id;
    u8 *op = g_script_data.code + g_script_data.pos;
    u16 mask = op[2] | (op[3] << 8);

    id = special_id_get(op[0] | (op[1] << 8));
    if (!(mask & D_00486652)) {
        for (slot = stage_find_id(g_stage, id, 0); slot >= 0; slot = stage_find_id(g_stage, id, slot + 1)) {
            entry = g_stage->entries[slot];
            do {
                if (!track_check_end(entry->track)) {
                    return 0x80;
                }
                entry = entry->next;
            } while (entry != NULL);
        }
    }
    g_script_data.pos += 4;
    return 1;
}

extern "C" {
s32 stage_entry_create(Stage *stage, s32 slot, s32 owner, s32, s32, s32, u32 flags);
}
/* Script opcode: creates a stage entry for the owner (op[5] << 24 | op[2] << 16 | op[3..4]) in a
 * free slot (step 0, kept in regs[7]), then once it is ready gives it the id special_id_get(op[0..1])
 * (step 1). Returns 0x80 while waiting. */
extern "C" s32 script_op_entry_create(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u16 id = op[1] << 8 | op[0];
    u8 kind;
    u16 lo = op[4] << 8 | op[3];
    kind = op[2];
    u8 hi = op[5];
    StageEntry *entry;

    switch (g_script_data.step) {
    case 0:
        id = special_id_get(id);
        g_script_data.regs[7].w = stage_entry_create(g_stage, -1, (hi << 24 | kind << 16 | lo) & 0x7FFFFFFF, -2, 0, 0, 0);
        g_script_data.step++;
    case 1:
        entry = g_stage->entries[g_script_data.regs[7].w];
        if (scene_is_built(entry)) {
            entry->id = id;
            g_script_data.pos += 6;
            return 1;
        }
        break;
    }
    return 0x80;
}


/* Script opcode: gives special id slot op[0..1] a free entry id (special_id_set with
 * entry_find_free_id()). Returns 1. */
extern "C" s32 script_op_special_id_assign(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    special_id_set(entry_find_free_id(), (op[1] << 8) | op[0]);
    g_script_data.pos += 2;
    return 1;
}

#ifdef NON_MATCHING
extern "C" s32 node_visit_tree(void *list, void *meta, void *callback, s32 arg);
extern "C" s32 stage_node_clear_bound(void);
extern "C" s32 entry_copy_node_matrix(StageEntry *entry, s32 pair);

/* Script opcode: every stage entry with the id special_id_get(op[0]) follows the actor
 * op[1] (its entry number, op[2] in the high half) with the follower op[3] picks, then
 * node_visit_tree runs stage_node_clear_bound over its list (0xB4, else 0xC0). */
extern "C" s32 script_op_entry_follow_actor(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 slot;
    u8 code = op[0];
    Actor *actor = &g_board_actors[actor_resolve_code(op[1], 0)];
    s32 pair = op[2] << 16 | actor->entry;
    u8 id = special_id_get(code);

    for (slot = stage_find_id(g_stage, id, 0); slot >= 0; slot = stage_find_id(g_stage, id, slot + 1)) {
        StageEntry *entry = g_stage->entries[slot];
        switch (op[3]) {
        case 0:
            entry->follow = (s32 (*)(Pose *, StageEntry *))entry_copy_node_position;
            entry->actor = pair;
            entry->pose.t.flags |= 3;
            break;
        case 1:
            entry->follow = (s32 (*)(Pose *, StageEntry *))entry_copy_node_matrix;
            entry->actor = pair;
            entry->pose.t.flags |= 3;
            break;
        case 2:
            entry->follow = (s32 (*)(Pose *, StageEntry *))entry_copy_node_position_heading;
            entry->actor = pair;
            entry->pose.t.flags |= 3;
            break;
        }
        void *list;
        if (entry->model != NULL) {
            list = entry->model;
        } else {
            list = entry->root;
        }
        node_visit_tree(list, NULL, (void *)stage_node_clear_bound, 0);
    }
    g_script_data.pos += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", script_op_entry_follow_actor);
#endif

#ifdef NON_MATCHING

/* Script opcode: every stage entry with the id special_id_get(op[0]) moves (xform_move_to, at
 * once) to node op[2] of actor op[1]'s entry, offset by the 16-bit op[3..4], op[5..6],
 * op[7..8] over 10. */
extern "C" s32 script_op_entry_move_to_node(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 code = op[0];
    Actor *actor = &g_board_actors[actor_resolve_code(op[1], 0)];
    igMatrix44f matrix;
    s32 x = (s16)(op[4] << 8 | op[3]) / 10;
    s32 y = (s16)(op[6] << 8 | op[5]) / 10;
    s32 z = (s16)(op[8] << 8 | op[7]) / 10;
    u8 id;
    s32 slot;

    actor_node_matrix(g_stage->entries[actor->entry], &matrix, op[2]);
    UnkActorVec4 target(*(UnkActorVec4 *)matrix.m[3]);
    target.x += x;
    target.y += y;
    target.z += z;
    id = special_id_get(code);
    for (slot = stage_find_id(g_stage, id, 0); slot >= 0; slot = stage_find_id(g_stage, id, slot + 1)) {
        xform_move_to(&g_stage->entries[slot]->pose, &target, 0, 0);
    }
    g_script_data.pos += 9;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", script_op_entry_move_to_node);
#endif

extern "C" {
s32 file_load_start(s32 dest, u16 table, u16 index);
void *file_load_take(s32 handle);
void actor_make_lists(StageEntry *entry);
}
#ifdef NON_MATCHING
/* NonMatching (docs/hard-functions.md): step 2's argument scheduling. Script opcode: loads a
 * stage entry from the archive (kind op[2] & 0x7F, id op[3..4] & 0x7FFF)
 * over several frames (step 0-3), then gives it the id special_id_get(op[0..1]). Returns 0x80
 * while waiting, 1 when the entry could not be added. */
extern "C" s32 script_op_entry_load(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u16 newId;
    s32 kind = op[2] & 0x7F;
    s32 id = (u16)(op[3] | (op[4] << 8)) & 0x7FFF;
    s32 handle = g_script_data.regs[7].w;

    newId = special_id_get(op[0] | op[1] << 8);

    switch (g_script_data.step) {
    case 0:
        handle = file_load_start(0, kind, id);
        g_script_data.regs[7].w = handle;
        g_script_data.step++;
    case 1:
        if (file_load_done(handle) == 0) {
            break;
        }
        if (stage_clips_loading(g_stage)) {
            return 0x80;
        }
        g_script_data.regs[5].w = 0;
        g_script_data.regs[6].w = (s32)file_load_take(handle);
        g_script_data.step++;
    case 2: {
        s32 size = file_load_size(handle);

        g_script_data.regs[7].w = stage_entry_create_part(g_stage, -1, ((u8)kind << 16 | id) & 0x7FFFFFFF, 0x20000000,
                                             (u8 *)g_script_data.regs[6].w, size, &g_script_data.regs[5].w);
        if (g_script_data.regs[7].w == -1) {
            if ((void *)g_script_data.regs[6].w != NULL) {
                ig_free_block((void *)g_script_data.regs[6].w);
            }
            g_script_data.pos += 5;
            return 1;
        }
        g_script_data.step++;
    } break;
    case 3:
        if (scene_is_built(g_stage->entries[g_script_data.regs[7].w])) {
            g_stage->entries[g_script_data.regs[7].w]->id = newId;
            actor_set_clip(g_stage->entries[g_script_data.regs[7].w], 9);
            actor_make_lists(g_stage->entries[g_script_data.regs[7].w]);
            g_script_data.step = 2;
        }
        break;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", script_op_entry_load);
#endif

/* Script opcode: stops every stage entry and its chain (stage_entry_stop_chain on all 256
 * slots). Returns 0x81. */
s32 script_op_stage_stop_all(void) {
    s32 i;
    for (i = 0; i < 0x100; i++) {
        stage_entry_stop_chain(g_stage, i);
    }
    return 0x81;
}

/* Matches, but its handler table template (D_004154F0) is in the data the image keeps as
 * assembly; it links from C once this unit's .rodata is split. */
/* Calls the handler for the current state (g_script_subop). */
s32 script_op_memfile(void) {
    s32 (*handlers[2])(void) = { script_op_memfile_load, script_op_memfile_free };

    return handlers[g_script_data.args[0]]();
}

/* Script opcode in steps: loads an archive file (file_load_start, waiting on file_load_done) and
 * registers its data and size as a named memory file of g_stage (memfile_add). */
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", script_op_memfile_load);

/* Script opcode: frees the memory file named by the string at offset 2 of the script
 * (memfile_free) and moves past the string. Returns 1. */
s32 script_op_memfile_free(void) {
    char *name = (char *)g_script_data.code + 2;

    memfile_free(g_stage, name);
    g_script_data.pos = strlen(name) + 3;
    return 1;
}

/* Calls the handler of jtbl_00415500 (board markers, actor selection, cursor jumps) that
 * g_script_subop picks and returns its result. */
s32 script_op_marker(void) {
    return jtbl_00415500[g_script_data.args[0]]();
}

extern "C" {
extern u8 *g_markers_file;
void entry_chain_track_setup(StageEntry *entry, s32 arg, s32 mode, f32 r, f32 g, f32 b, f32 a);
}
#ifdef NON_MATCHING
/* NonMatching (docs/hard-functions.md): a paddub scheduled before two mov.s (6 words); with
 * script_op_entry_load as asm the full build also puts the first entry_chain_track_setup call's 0.0f in f13. Script opcode: loads the four parts of archive group 0xB, file op[0] into g_board_marker over
 * several frames (step 0-4), each part's data a sub-file of the loaded table. Returns 0x80 while
 * waiting, 1 when done. */
extern "C" s32 script_op_markers_load(void) {
    u8 *op = g_script_data.code + g_script_data.pos;

    switch (g_script_data.step) {
    case 0:
        g_board_marker.entries[0] = NULL;
        g_board_marker.entries[1] = NULL;
        g_board_marker.entries[2] = NULL;
        g_board_marker.entries[3] = NULL;
        g_script_data.regs[0].w = file_load_start(0, 0xB, op[0]);
        g_script_data.regs[1].w = 0;
        g_script_data.step++;
        break;
    case 1:
        if (file_load_done(g_script_data.regs[0].w) == 0) {
            break;
        }
        g_markers_file = (u8 *)file_load_take(g_script_data.regs[0].w);
        g_script_data.step++;
    case 2: {
        u8 *entry = g_markers_file + g_script_data.regs[1].w * 4;
        u8 *start = entry + (entry[0] | (entry[1] << 8) | (entry[2] << 16) | (entry[3] << 24));
        s32 next = entry[4] | (entry[5] << 8) | (entry[6] << 16) | (entry[7] << 24);
        u8 *end = entry + next + 4;

        if (next == 0) {
            g_script_data.step = 4;
        } else if (start == end) {
            g_script_data.regs[1].w++;
        } else {
            g_script_data.regs[2].w = stage_entry_create_data(g_stage, -1, ((g_script_data.regs[1].w << 24) | (0xB << 16) | op[0]) & 0x7FFFFFFF,
                                                 0, start, end - start);
            g_board_marker.entries[g_script_data.regs[1].w] = g_stage->entries[g_script_data.regs[2].w];
            g_script_data.step++;
        }
    } break;
    case 3:
        if (scene_is_built(g_board_marker.entries[g_script_data.regs[1].w])) {
            StageEntry *entry;

            if (g_script_data.regs[1].w == 1) {
                entry_show(g_board_marker.entries[g_script_data.regs[1].w], 1);
                entry_chain_set_alpha(g_board_marker.entries[g_script_data.regs[1].w], 1, 0, 0);
            } else {
                actor_set_clip(g_board_marker.entries[g_script_data.regs[1].w], 9);
            }
            entry = g_board_marker.entries[g_script_data.regs[1].w];
            if (entry_link_next((EntryLink *)entry->unk120) != NULL &&
                (entry_link_flags((EntryLink *)entry_link_next((EntryLink *)entry->unk120)->unk120) & 2)) {
                entry_chain_track_setup(entry_link_next((EntryLink *)entry->unk120), 0, 0, 0.0f, 0.0f, -1.0f, 0.0f);
            }
            if (entry->track != NULL) {
                entry->track->setup(0, 0, 0.0f, 0.0f, -1.0f, 0.0f);
            }
            g_script_data.regs[1].w++;
            if ((u32)g_script_data.regs[1].w >= 4) {
                g_script_data.step++;
            } else {
                g_script_data.step = 2;
            }
        }
        break;
    case 4:
        g_board_marker.flags |= 0x20;
        if (g_markers_file != NULL) {
            ig_free_block(g_markers_file);
        }
        g_script_data.pos += 1;
        return 1;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", script_op_markers_load);
#endif

extern "C" void board_marker_place_entries(s32 a, s32 b);
extern "C" s32 board_cursor_mark_actor(void);

/* Script opcode: board_marker_place_entries with the script's signed bytes 2 and 3; refreshes with
 * board_cursor_mark_actor unless they are 2 and 0. */
extern "C" s32 script_op_415500_1(void) {
    s32 a = (s8)g_script_data.code[2];
    s32 b = (s8)g_script_data.code[3];
    board_marker_place_entries(a, b);
    g_board_marker.stepState = 0;
    if (a != 2 || b != 0) {
        board_cursor_mark_actor();
    }
    g_script_data.pos += 2;
    return 1;
}

extern "C" void board_marker_move_to_cell(void *marker, u8 x, u8 z);
extern "C" void board_marker_move_entries(s32 index, void *pos, s32 time, s32 mode);

/* Script opcode: moves the marker g_board_marker to the middle of the board. */
extern "C" s32 script_op_marker_to_center(void) {
    BoardGrid *dims = g_board->grids[g_board->gridIndex];
    board_marker_move_to_cell(&g_board_marker, dims->w / 2, dims->h / 2);
    board_marker_move_entries(-1, &g_board_marker.pos, 0, 0);
    board_cursor_mark_actor();
    return 1;
}

/* Script opcode run every frame (returns 0x80 to wait) while the player moves the board cursor
 * and the camera; a decision button jumps to one of the operand's 16-bit offsets (returns 0x81).
 * Step 0: clears the step timer (8.0 under a battle-state condition), board_cursor_mark_actor(0x45F).
 * Step 1: unless flag 0x45F, board_cursor_pick_actor; two buttons (pad 0x102 bits 0x800/0x400) step the
 *   marker (board_marker_step +1/-1), 0x100/0x200 turn the camera 90 degrees over 30 frames
 *   (xform_turn_to_angles, a sound) and go to wait steps 20-23/30-33 (xform_rot_is_animating);
 *   the analog stick (pad 0x132/0x133) moves the camera in camera states 0xB/0xC/0x17/0x18,
 *   which are switched back with camera_set_state.
 * Step 2: buttons 0x4000/0x2000/0x1000/0x8000/1 (and 0x7000 in camera state 0xD) take operand
 *   offsets 0-5 and leave; the other stick (pad 0x130/0x131) or the held d-pad (0x100 bits
 *   0x10-0x80) moves the cursor along the camera heading (1.5 times faster, at most 3, while
 *   0x2000 is held), which sets g_board_marker.cell and board_highlight_show marks the cell.
 * Step 3: moves the marker onto the cursor cell at its height (board_cell_world_height,
 *   xform_move_to); step 12 copies the marker's position. */
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", script_op_board_cursor);


/* Script opcode: a seven-way jump. The operand after the opcode holds one 16-bit offset per
 * value of board_cursor_hit_test; pos takes the chosen one plus 2 * (value + 1). */
extern "C" s32 script_op_switch_on_cursor(void) {
    u8 *op = g_script_data.code + 2;
    switch (board_cursor_hit_test()) {
    case 0:
        g_script_data.pos = (s16)((op[1] << 8) | op[0]);
        g_script_data.pos += 2;
        break;
    case 1:
        g_script_data.pos = (s16)((op[3] << 8) | op[2]);
        g_script_data.pos += 4;
        break;
    case 2:
        g_script_data.pos = (s16)((op[5] << 8) | op[4]);
        g_script_data.pos += 6;
        break;
    case 3:
        g_script_data.pos = (s16)((op[7] << 8) | op[6]);
        g_script_data.pos += 8;
        break;
    case 4:
        g_script_data.pos = (s16)((op[9] << 8) | op[8]);
        g_script_data.pos += 10;
        break;
    case 5:
        g_script_data.pos = (s16)((op[11] << 8) | op[10]);
        g_script_data.pos += 12;
        break;
    case 6:
        g_script_data.pos = (s16)((op[13] << 8) | op[12]);
        g_script_data.pos += 14;
        break;
    }
    return 1;
}

/* Empty opcode of the marker table; returns 1. */
extern "C" s32 script_op_nop_415500_5(void) {
    return 1;
}

extern "C" void board_marker_move_to_actor(s32 index);

/* Script opcode: makes the actor of a one-byte code (0xFF: the current g_board_marker.selectedActor) the
 * selected one. */
extern "C" s32 script_op_marker_to_actor(void) {
    s32 code = g_script_data.code[g_script_data.pos];
    if (code != 0xFF) {
        g_board_marker.selectedActor = actor_resolve_code(code, 0);
    }
    board_marker_move_to_actor(g_board_marker.selectedActor);
    board_cursor_mark_actor();
    g_script_data.pos++;
    return 1;
}

/* Script opcode: branches (script_jump_table, operand size 4) on whether the cell at
 * g_board_marker.cell has any of the operand's u16 flag bits. */
extern "C" s32 script_op_jump_on_cell_flags(void) {
    u8 *p = g_script_data.code + g_script_data.pos;
    u16 mask = p[0] | (p[1] << 8);
    BoardCell *cell = &g_board->cells[g_board_marker.cell.x + g_board_marker.cell.z * g_board->grids[g_board->gridIndex]->w];

    if (mask & cell->flags) {
        return script_jump_table(0, 4);
    }
    return script_jump_table(1, 4);
}

/* Script opcode: moves the marker g_board_marker to the two operand bytes. */
extern "C" s32 script_op_marker_to_cell(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    board_marker_move_to_cell(&g_board_marker, op[0], op[1]);
    board_marker_move_entries(-1, &g_board_marker.pos, 0, 0);
    board_cursor_mark_actor();
    g_script_data.pos += 2;
    return 1;
}

#ifdef NON_MATCHING
/* The battle's attacker and target (game_2BFB00's g_attack), under the split's names. */
extern "C" {
extern Actor *g_attack;
extern Actor *D_004FE0E4;
}

/* Script opcode: selects the attacker (operand nonzero) or the target. */
extern "C" s32 script_op_marker_to_attacker(void) {
    u32 attacker = ((u8 *)g_attack - (u8 *)g_board_actors) / sizeof(Actor);
    u32 target = ((u8 *)D_004FE0E4 - (u8 *)g_board_actors) / sizeof(Actor);

    g_board_marker.selectedActor = 0xFFFF;
    if (g_script_data.code[g_script_data.pos] != 0) {
        board_marker_move_to_actor(attacker);
    } else {
        board_marker_move_to_actor(target);
    }
    board_cursor_mark_actor();
    g_script_data.pos++;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", script_op_marker_to_attacker);
#endif

/* Script opcode that skips one operand byte unread; returns 1. */
extern "C" s32 script_op_nop_415500_10(void) {
    g_script_data.pos += 1;
    return 1;
}

/* Script opcode: puts the selected actor (g_board_marker.selectedActor) back in its saved pose
 * (actor_restore_pose); takes no operand and returns 1. */
extern "C" s32 script_op_selected_actor_restore_pose(void) {
    actor_restore_pose(&g_board_actors[g_board_marker.selectedActor]);
    return 1;
}
