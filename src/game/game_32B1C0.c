/* The board actors: the 32 actors at g_board_actors (spawn, reset, remove, find, resolve script
 * actor codes, the per-frame float and update), their effects, and the attack calculation and
 * dice rolls the battle scripts and the battle AI use. */
#include "common.h"
#include "alchemy/igObject.h"
#include "game/actor.h"
#include "game/battle.h"
#include "game/stage.h"
#include "game/orient.h"
#include "game/ranks.h"
#include "game/scriptthreads.h"

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

typedef struct UnkVec4 {
    f32 v[4];
} UnkVec4;

/* A 16-byte cell of the board grid at g_board->cells. */
typedef struct BoardCell {
    /* 0x00 */ char pad00[2];
    /* 0x02 */ u16 flags;
    /* 0x04 */ char pad04[0xA];
    /* 0x0E */ u8 bit0E_0 : 2;
    /* 0x0E */ u8 kind : 2;
    /* 0x0F */ char pad0F;
} BoardCell;

typedef struct BoardGrid {
    u8 w;
    u8 h;
} BoardGrid;

/* The board at g_board: grid sizes at 0x04 (current at 0x24), cells at 0x30. */
typedef struct Board {
    /* 0x00 */ char pad00[4];
    /* 0x04 */ BoardGrid *grids[8];
    /* 0x24 */ s32 gridIndex;
    /* 0x28 */ char pad28[8];
    /* 0x30 */ BoardCell *cells;
    /* 0x34 */ char pad34[0x98];
    /* 0xCC */ char unkCC[4];
    /* 0xD0 */ s32 unkD0;
} Board;

extern "C" {

extern UnkVec4 D_004372F8;
extern s16 g_attack_streak[];
extern Board *g_board;
extern u32 D_00493378;
extern u32 D_0049337C;
extern f32 g_frame_time;
extern u16 g_selected_actor;
extern u8 D_005050B8[];
extern UnkActor D_004FEC70[];

void func_001DA430(igMatrix44f *m, UnkVec4 *axis, f32 angle);
void func_001DD370(UnkVec4 *dst, UnkVec4 *src, igMatrix44f *m);
UnkVec4 *func_002B0730(UnkActor *actor);
igMatrix44f *camera_node_get_projection(UnkCamNode *node);
UnkCamNode *camera_nodes_get(UnkCamSlots *slots, s32 index);
class igNode;
igRef<igObject> actor_bone_select_add(StageEntry *entry, s32 index, igNode *node, u8 id);
void actor_part_detach(StageEntry *entry, igObject *effect);
s32 flag_test(u16 flag);
u16 flag_get_number(u16 flag, s32 arg1);
void func_00339E10(StageEntry *entry, u8 *color, s32 arg2, s32 arg3);
s32 func_003916E0(UnkActor *actor, s32 arg1); /* returns the flag it stores (game_38C400) */
int rand(void);
void *memset(void *dst, int c, u32 n);
float sinf(float x);
void __destroy_arr(void *array, void *dtor, u32 size, u32 count);
void __dl__FPv(void *p);
void __ct__11igMatrix44fFv(void *p);
void func_002D7760(void);
s32 func_0032A6F0(UnkActor *actor);
s32 actor_cell_index(UnkActor *actor);
void func_00338EA0(StageEntry *entry, u8 on);
void func_002AFF50(UnkActor *actor, f32 *color, s32 arg2, s32 arg3);
s32 intlist_get(void *list, s32 arg1);
s32 actor_clip_owner(StageEntry *entry);
s32 stage_entry_create(Stage *stage, s32 arg1, s32 record, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void stage_entry_stop_chain(Stage *stage, u16 entry);
void actor_clip_slot_clear(UnkActor *actor, s32 index);
void stage_entry_stop(Stage *stage, s32 id);
void __dt__7IntNodeFv(void *object, s32 arg1);
void __ct__7IntListFv(void *ref);
void func_00378090(UnkActor *actor);
void actor_sync_entry(UnkActor *actor);
void func_00396B30(void);
s32 func_002B13B0(UnkActor *actor);
s32 anim_find_in_range(u32 start, u32 end);
void ai_rank_attackers(void);

s32 actor_effect_add(UnkActor *actor, s32 kind, s32 index, s32 arg3);
s32 actor_effect_remove(UnkActor *actor, s32 kind, s32 index);
f32 func_0032B480(UnkActor *actor, s32 index);
s32 actor_in_attack(UnkActor *actor);
s32 actor_is_visible(UnkActor *actor);
s32 func_0032C5C0(void);
void actors_end_turn(void);
void func_0032C6C0(s32 arg0);
s32 func_0032D150(UnkActor *actor, s32 arg1);
void actors_init(void);
void actor_reset(UnkActor *actor);
u8 actor_spawn(u8 slot, s32 entryIndex, s8 flags);
void func_0032D640(u8 slot);
void actor_show(u8 slot, s32 on);
s32 func_0032D6E0(void);
s32 actor_step_to_free_cell(u8 slot, f32 range);
void func_002B03F0(UnkActor *actor, UnkVec4 *target, s32 arg2, s32 arg3);
f32 actor_facing_snap(u8 slot);
void actors_update_float(void);
s32 func_0032DE10(void);
s32 func_0032DE20(void);
void actor_remove(u8 slot);
void actor_set_current(void);
void func_0032DFF0(void);
s32 actor_change_owner(s32 slot, s32 from, s32 to);
s32 actor_find_free(s32 start);
s32 actor_find_by_owner(s32 owner, s32 start);
s32 actor_resolve_special(s32 code);
s32 actor_resolve_code(s32 code, s32 start);
bool actor_is_idle(UnkActor *actor);
s32 func_0032E430(void);
void actors_update(void);
UnkActor *board_actors_destroy(UnkActor *array, s32 flags);
UnkActor *actor_init(UnkActor *actor);
UnkActor *actor_pose_init(UnkActor *actor);

}

/* The id table of one kind (0-4); the kinds hold 1, 8, 8, 8 and 8 ids. */
static inline u8 *UnkActor_ids(UnkActor *actor, s32 kind) {
    switch (kind) {
    case 0:
        return &actor->ids0;
    case 1:
        return actor->ids1.v;
    case 2:
        return actor->ids2.v;
    case 3:
        return actor->ids3.v;
    case 4:
        return actor->ids4.v;
    }
    return NULL;
}

/* Starts the effect `id` of the actor's id table `kind` at `index` in a free effect slot (an
 * object from actor_bone_select_add on the actor's stage entry); returns the slot, or -1 when the id
 * is empty or all eight slots are taken. */
#ifdef NON_MATCHING
s32 actor_effect_add(UnkActor *actor, s32 kind, s32 index, s32 arg3) {
    u8 id = UnkActor_ids(actor, kind)[index];
    s32 i;
    StageEntry *entry;
    igNode *clip;

    if (id == 0xFF) {
        return -1;
    }
    for (i = 0; i < 8; i++) {
        if (actor->effects[i] == NULL) {
            break;
        }
    }
    if (i >= 8) {
        return -1;
    }
    entry = g_stage->entries[id];
    actor->effectIds.v[i] = id;
    clip = (igNode *)g_stage->clips[entry->clip].ref04._ptr;
    actor->effects[i] = actor_bone_select_add(g_stage->entries[actor->entry], arg3, clip, id)._ptr;
    return i;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", actor_effect_add);
#endif

/* Stops the effect whose id is entry `index` of the actor's id table `kind` (actor_part_detach)
 * and frees its slot; returns the slot, or -1. */
s32 actor_effect_remove(UnkActor *actor, s32 kind, s32 index) {
    s32 id = UnkActor_ids(actor, kind)[index];
    s32 i;

    if (id == 0xFF) {
        return -1;
    }
    for (i = 0; i < 8; i++) {
        if (actor->effects[i] != NULL && actor->effectIds.v[i] == id) {
            break;
        }
    }
    if (i >= 8) {
        return -1;
    }
    actor_part_detach(g_stage->entries[actor->entry], actor->effects[i]);
    actor->effects[i] = NULL;
    actor->effectIds.v[i] = 0xFF;
    return i;
}

/* Turns the vector D_00437420 by the actor's y angle, the camera node `index`'s matrix and
 * its view matrix (camera_node_get_projection), and returns the y look angle of the result (math_direction_to_angles,
 * with y and z swapped). */
f32 func_0032B480(UnkActor *actor, s32 index) {
    igVec4f result;
    igVec4f v;
    UnkVec4 pos;
    UnkCamNode *node;

    pos.v[0] = D_00437420.x;
    pos.v[1] = D_00437420.y;
    pos.v[2] = D_00437420.z;
    pos.v[3] = D_00437420.w;
    igMatrix44f rot;
    node = camera_nodes_get(g_camera_nodes, index);
    func_001DA430(&rot, &D_004372F8, func_002B0730(actor)->v[1]);
    func_001DD370(&pos, &pos, &rot);
    func_001DD370(&pos, &pos, &node->matrix);
    func_001DD370(&pos, &pos, camera_node_get_projection(node));
    v.x = pos.v[0];
    v.y = pos.v[2];
    v.z = pos.v[1];
    v.w = 0;
    math_direction_to_angles(&result, &v);
    return result.y;
}

/* 1 when the actor is in use and is one of the four actors of the current attack
 * (g_attack), else 0. */
s32 actor_in_attack(UnkActor *actor) {
    if (!(actor->flags & 1)) {
        return 0;
    }
    if (g_attack.attacker == actor || g_attack.target == actor || g_attack.attacker2 == actor || g_attack.target2 == actor) {
        return 1;
    }
    return 0;
}

/* 1 when the actor is in use and visible (flags 1 and 2). */
s32 actor_is_visible(UnkActor *actor) {
    if ((actor->flags & 1) == 0) {
        return 0;
    }
    return (actor->flags & 2) != 0;
}

/* Works out an attack of `actor` on `target` into the state block as if the attacker stood on
 * board cell (x, z): damage at 0x06 and the rest of the result (2512 bytes, asm only; the
 * battle AI calls it too). */
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", battle_attack_calc_at);

/* Settles the damage of an attack on `actor` (the target): game flags 0x427/0x429 force a hit
 * on or off per side, a hit does at least 10 unless info bit 6 of 0x10 is set, and damage
 * that reaches the target's HP (info 0x08) is cut to it and marks a knock-out (0x15; bit 0 of
 * 0x16 when the excess is at least 30% of 0x138). */
#ifdef NON_MATCHING
void battle_attack_settle(AttackSideState *state, UnkActor *actor) {
    state->unk00 = actor->info->hp;
    state->damage = state->unk08;
    switch (flag_get_number(0x429, 2)) {
    case 1:
        if (actor->info->owner == 1) {
            state->hit = 1;
        }
        break;
    case 2:
        if (actor->info->owner == 1) {
            state->hit = 0;
        }
        break;
    }
    switch (flag_get_number(0x427, 2)) {
    case 1:
        if (actor->info->owner == 0) {
            state->hit = 1;
        }
        break;
    case 2:
        if (actor->info->owner == 0) {
            state->hit = 0;
        }
        break;
    }
    if (state->hit == 1) {
        if (actor->info->bits10.bit6 == 0 && state->damage < 10) {
            state->damage = 10;
        }
        if (actor->info->hp - state->damage > 0) {
            state->knockedOut = 0;
        } else {
            if ((state->damage - actor->info->hp) * 100 >= actor->maxHp * 30) {
                state->bit16_0 = 1;
            }
            state->damage = actor->info->hp;
            state->knockedOut = 1;
        }
    } else {
        state->damage = 0;
        state->knockedOut = 0;
    }
    if (state->knockedOut) {
        state->unk0A = 0;
        state->bit14_3 = 0;
    }
    if (actor->info->bits10.bit6 > 0) {
        state->damage = 0;
        state->unk0A = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", battle_attack_settle);
#endif

/* Works out the attack with the attacker on its own board cell (its position / 10), through
 * battle_attack_calc_at. */
void battle_attack_calc(AttackSideState *state, UnkActor *actor, UnkActor *target, s32 attack, s32 arg4) {
    battle_attack_calc_at(state, actor, target, attack, arg4, (s16)(s32)(actor->cur.pos.x / 10.0f), (s16)(s32)(actor->cur.pos.z / 10.0f));
}

/* The roll half of an attack, called with battle_attack_calc's arguments: battle_attack_roll_hits with the
 * attacker and the target. */
void battle_attack_roll(AttackSideState *state, UnkActor *actor, UnkActor *other, s32 attack, s32 arg4) {
    battle_attack_roll_hits(state, actor, other);
}

/* Rolls an attack: bit 1 of 0x14 (role unknown) against the chance at 0x10, the side's
 * game flags 0x413-0x41C on the damage, then the hit (bit 0 of 0x14) with a per-side streak
 * in g_attack_streak that forces a hit or a miss after a run; ends with battle_attack_settle on the
 * target. */
void battle_attack_roll_hits(AttackSideState *state, UnkActor *actor, UnkActor *other) {
    state->hitChance = 100;
    if (rand() % 100 < state->unk10) {
        state->bit14_1 = 1;
    } else {
        state->bit14_1 = 0;
    }
    if (actor->info->owner == 0) {
        if (flag_test(0x414)) {
            state->unk08 = 0;
        }
        if (flag_test(0x415)) {
            state->unk08 *= 2;
        }
        if (flag_test(0x416)) {
            state->unk08 *= 4;
        }
        if (flag_test(0x417)) {
            state->unk08 *= 16;
        }
        if (flag_test(0x413)) {
            state->unk08 = other->info->hp - 1;
        }
    }
    if (actor->info->owner == 1) {
        if (flag_test(0x418)) {
            state->unk08 = 0;
        }
        if (flag_test(0x419)) {
            state->unk08 *= 2;
        }
        if (flag_test(0x41A)) {
            state->unk08 *= 4;
        }
        if (flag_test(0x41B)) {
            state->unk08 *= 16;
        }
        if (flag_test(0x41C)) {
            state->unk08 = other->info->hp - 1;
        }
    }
    if (rand() % 100 < state->hitChance) {
        state->hit = 1;
        g_attack_streak[actor->info->owner] += 100 - state->hitChance;
        if (g_attack_streak[actor->info->owner] >= 150) {
            g_attack_streak[actor->info->owner] -= 100;
            state->hit = 0;
        }
    } else {
        state->hit = 0;
        g_attack_streak[actor->info->owner] -= state->hitChance;
        if (g_attack_streak[actor->info->owner] <= -150) {
            g_attack_streak[actor->info->owner] += 100;
            state->hit = 1;
        }
    }
    battle_attack_settle(state, other);
}

/* Stub: returns 0. */
s32 func_0032C5C0(void) {
    return 0;
}

/* End-of-turn reset of all 32 actors: an active actor with info bit 0 of 0x11 gets its colour
 * back to white (alpha 0x80), and every actor's evolve mark (func_003916E0) and info bit 1 of
 * 0x11 are cleared. */
void actors_end_turn(void) {
    u8 color[4];
    u8 i;
    UnkActor *actor = g_board_actors;

    color[0] = 0xFF;
    color[1] = 0xFF;
    color[2] = 0xFF;
    color[3] = 0x80;
    for (i = 0; i < 32; i++) {
        if (actor->info->bits11.bit0 && (actor->flags & 1)) {
            func_00339E10(g_stage->entries[actor->entry], color, 0, 0);
        }
        func_003916E0(actor, 0);
        actor->info->bits11.bit1 = 0;
        actor++;
    }
}

/* Reads the board (g_board) and actor angles (func_002B0730) for `arg0`; 2704 bytes, asm
 * only, its role not worked out yet. */
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", func_0032C6C0);

/* Runs func_0032C6C0 with `arg1` and returns the kind bits of the actor's board cell. */
#ifdef NON_MATCHING
s32 func_0032D150(UnkActor *actor, s32 arg1) {
    s32 cell;

    func_0032C6C0(arg1);
    cell = actor_cell_index(actor);
    return g_board->cells[cell].kind;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", func_0032D150);
#endif

/* Clears the actor block (the 32 actors and the globals after them) and resets every actor:
 * no stage entry, empty id tables and effect slots, its index, then actor_reset. */
#ifdef NON_MATCHING
void actors_init(void) {
    s32 i;
    s32 j;
    UnkActor *actor;

    /* The 32 actors and the 0x18 bytes after them (D_00503238-D_00503247, one block in the
     * original). */
    memset(g_board_actors, 0, 0x4818);
    for (i = 0; i < 32; i++) {
        actor = &g_board_actors[i];
        actor->entry = 0xFFFF;
        actor->flags = 0;
        actor->ids0 = 0xFF;
        actor->index = i;
        actor->unk108[0] = NULL;
        actor->unk108[1] = NULL;
        actor->unk108[2] = NULL;
        actor->unk108[3] = NULL;
        actor->unk118 = 0;
        for (j = 0; j < 8; j++) {
            actor->ids1.v[j] = 0xFF;
            actor->ids2.v[j] = 0xFF;
            actor->ids3.v[j] = 0xFF;
            actor->ids4.v[j] = 0xFF;
            actor->effects[j] = NULL;
            actor->effectIds.v[j] = 0xFF;
        }
        actor_reset(actor);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", actors_init);
#endif

/* Clears one actor (no entry, empty id tables) and points it at its info record, entry
 * `index` of the 0x28-byte table at g_battle_state + 0x3A0, which it clears too. */
#ifdef NON_MATCHING
void actor_reset(UnkActor *actor) {
    s32 index = actor - g_board_actors;
    s32 j;

    memset(actor, 0, sizeof(UnkActor));
    actor->entry = 0xFFFF;
    actor->ids0 = 0xFF;
    for (j = 0; j < 8; j++) {
        actor->ids1.v[j] = 0xFF;
        actor->ids2.v[j] = 0xFF;
        actor->ids3.v[j] = 0xFF;
        actor->ids4.v[j] = 0xFF;
    }
    actor->unk1FA = 0xFFFF;
    actor->info = &g_battle_state.infos[index];
    memset(actor->info, 0, sizeof(UnkActorInfo));
    actor->info->unk00 = 0xFFFF;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", actor_reset);
#endif

/* Puts an actor on stage entry `entryIndex` in `slot` (0xFF: the first free one) and returns
 * the slot; the low 7 bits of `flags` are the side, 0x80 keeps the old state. When g_board's
 * 0xD0 is positive it also creates a second entry (0x204, copied to 0x1BC) from the clip of
 * the board's first listed entry. */
#ifdef NON_MATCHING
u8 actor_spawn(u8 slot, s32 entryIndex, s8 flags) {
    UnkActor *actor;
    StageEntry *entry = g_stage->entries[entryIndex];
    u8 keep = flags & 0x80;

    actor = NULL;
    s32 i;
    f32 color[4];

    if (slot == 0xFF) {
        for (i = 0; i < 32; i++) {
            if (!(g_board_actors[i].flags & 1)) {
                slot = i;
                actor = &g_board_actors[i];
                break;
            }
        }
    } else {
        actor = &g_board_actors[slot];
    }
    if (!keep) {
        actor_reset(actor);
    }
    entry->actor = slot;
    actor->entry = entryIndex;
    actor->flags = 1;
    actor->unk1C8 = 0;
    actor->info->owner = flags & 0x7F;
    actor->unk137 = 3;
    actor->info->unk12 = 100;
    actor->unk108[0] = &g_stage->clips[entry->clip];
    actor->unk11C.x = 0;
    actor->unk11C.z = 0;
    actor->unk124.x = -1;
    actor->unk124.z = -1;
    color[0] = 1.0f;
    color[1] = 1.0f;
    color[2] = 1.0f;
    color[3] = 1.0f;
    func_002AFF50(actor, color, 0, 0);
    actor->ids0 = 0xFF;
    actor->unk1FA = 0xFFFF;
    actor->unk204 = -1;
    if (g_board->unkD0 > 0) {
        actor->unk204 = stage_entry_create(
            g_stage, -1,
            actor_clip_owner(g_stage->entries[intlist_get(g_board->unkCC, 0)]), -2, 0, 0, 0);
        actor->unk1BC = actor->unk204;
    }
    return slot;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", actor_spawn);
#endif

/* Calls func_0032A6F0 on actor `slot`. */
void func_0032D640(u8 slot) {
    func_0032A6F0(&g_board_actors[slot]);
}

/* Shows or hides actor `slot` (flag 2) and its stage entry (func_00338EA0) if it is in use. */
void actor_show(u8 slot, s32 on) {
    UnkActor *actor = &g_board_actors[slot];

    if (actor->flags & 1) {
        if (on) {
            actor->flags |= 2;
        } else {
            actor->flags &= ~2;
        }
        func_00338EA0(g_stage->entries[actor->entry], on);
    }
}

/* Stub: returns -1. */
s32 func_0032D6E0(void) {
    return -1;
}

/* Steps the actor towards a neighbouring free board cell when its own cell is taken: the
 * left, right, back and front cells (10 units away) are tried in turn, the last one that
 * qualifies wins; returns whether the remaining distance is within `range`. */
#ifdef NON_MATCHING
s32 actor_step_to_free_cell(u8 slot, f32 range) {
    UnkActor *actor = &g_board_actors[slot];
    s32 cell = actor_cell_index(actor);
    UnkVec4 pos;
    UnkVec4 target;
    Board *board;
    BoardGrid *size;
    f32 dist;
    f32 x;
    f32 z;

    if (cell < 0) {
        return -1;
    }
    pos.v[0] = actor->cur.pos.x;
    pos.v[1] = actor->cur.pos.y;
    pos.v[2] = actor->cur.pos.z;
    pos.v[3] = actor->cur.pos.w;
    target.v[0] = pos.v[0];
    target.v[1] = pos.v[1];
    target.v[2] = pos.v[2];
    target.v[3] = pos.v[3];
    board = g_board;
    dist = (pos.v[0] - actor->cur.pos.x) * (pos.v[0] - actor->cur.pos.x) +
           (pos.v[1] - actor->cur.pos.y) * (pos.v[1] - actor->cur.pos.y) +
           (pos.v[2] - actor->cur.pos.z) * (pos.v[2] - actor->cur.pos.z);
    if (!(board->cells[cell].flags & 1)) {
        dist = 2.56e10f;
        if (cell > 0 && (board->cells[cell - 1].flags & 1)) {
            x = pos.v[0] - 10.0f;
            if ((x - actor->cur.pos.x) * (x - actor->cur.pos.x) +
                    (pos.v[1] - actor->cur.pos.y) * (pos.v[1] - actor->cur.pos.y) +
                    (pos.v[2] - actor->cur.pos.z) * (pos.v[2] - actor->cur.pos.z) <
                2.56e10f) {
                target.v[0] = x;
                target.v[1] = pos.v[1];
                target.v[2] = pos.v[2];
                target.v[3] = pos.v[3];
            }
        }
        size = board->grids[board->gridIndex];
        if (cell < size->w * size->h - 1 && (board->cells[cell + 1].flags & 1)) {
            x = pos.v[0] + 10.0f;
            if ((x - actor->cur.pos.x) * (x - actor->cur.pos.x) +
                    (pos.v[1] - actor->cur.pos.y) * (pos.v[1] - actor->cur.pos.y) +
                    (pos.v[2] - actor->cur.pos.z) * (pos.v[2] - actor->cur.pos.z) <
                2.56e10f) {
                target.v[0] = x;
                target.v[1] = pos.v[1];
                target.v[2] = pos.v[2];
                target.v[3] = pos.v[3];
            }
        }
        size = board->grids[board->gridIndex];
        if (cell >= size->w && (board->cells[cell - size->w].flags & 1)) {
            z = pos.v[2] - 10.0f;
            if ((pos.v[0] - actor->cur.pos.x) * (pos.v[0] - actor->cur.pos.x) +
                    (pos.v[1] - actor->cur.pos.y) * (pos.v[1] - actor->cur.pos.y) +
                    (z - actor->cur.pos.z) * (z - actor->cur.pos.z) <
                2.56e10f) {
                target.v[0] = pos.v[0];
                target.v[1] = pos.v[1];
                target.v[2] = z;
                target.v[3] = pos.v[3];
            }
        }
        size = board->grids[board->gridIndex];
        if (cell / size->w < size->h - 1 && (board->cells[cell + size->w].flags & 1)) {
            z = pos.v[2] + 10.0f;
            if ((pos.v[0] - actor->cur.pos.x) * (pos.v[0] - actor->cur.pos.x) +
                    (pos.v[1] - actor->cur.pos.y) * (pos.v[1] - actor->cur.pos.y) +
                    (z - actor->cur.pos.z) * (z - actor->cur.pos.z) <
                2.56e10f) {
                target.v[0] = pos.v[0];
                target.v[1] = pos.v[1];
                target.v[2] = z;
                target.v[3] = pos.v[3];
            }
        }
    }
    func_002B03F0(actor, &target, 0, 0);
    return dist < range * range;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", actor_step_to_free_cell);
#endif

/* Snaps actor `slot`'s y angle to the nearest quarter turn: returns 0, pi/2, -pi/2 or pi. */
f32 actor_facing_snap(u8 slot) {
    f32 angle = func_002B0730(&g_board_actors[slot])->v[1];

    if (angle >= -0.785398f && angle <= 0.785398f) {
        return 0.0f;
    }
    if (angle > 0.785398f && angle < 2.356194f) {
        return 1.570796f;
    }
    if (angle < -0.785398f && angle > -2.356194f) {
        return -1.570796f;
    }
    return 3.141592f;
}

/* Per-frame float of all actors: a rising actor (0x800) counts 0x200 up to 20 by the frame
 * time and then bobs (0x1000); a bobbing actor's y is its base y plus 0.2 sin of a frame
 * counter (D_00493378 under game flag 0x43F, else D_0049337C) less 0.1. */
#ifdef NON_MATCHING
void actors_update_float(void) {
    UnkActor *actor = g_board_actors;
    s32 i;

    for (i = 0; i < 32; i++, actor++) {
        if (actor->flags & 0x800) {
            if (actor->unk200 < 20.0f) {
                actor->unk200 += g_frame_time;
            } else {
                actor->flags &= ~0x800;
                actor->flags |= 0x1000;
            }
        }
        if (actor->flags & 0x1000) {
            if (flag_test(0x43F)) {
                actor->cur.pos.y =
                    (actor->baseY + 0.2f * sinf(3.141592f * D_00493378 / 20.0f)) - 0.1;
            } else {
                actor->cur.pos.y =
                    (actor->baseY + 0.2f * sinf(3.141592f * D_0049337C / 20.0f)) - 0.1;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", actors_update_float);
#endif

/* Stub: returns 1. */
s32 func_0032DE10(void) {
    return 1;
}

/* Stub: returns 1. */
s32 func_0032DE20(void) {
    return 1;
}

/* Removes actor `slot` if it is in use: stops its stage entry chain, the four parts at 0x108,
 * every effect id of its four tables and the entry at 0x204, then empties its id list. */
void actor_remove(u8 slot) {
    UnkActor *actor = &g_board_actors[slot];
    s32 i;

    if (actor->flags & 1) {
        actor->flags = 0;
        if (actor->entry != 0xFFFF) {
            stage_entry_stop_chain(g_stage, actor->entry);
            for (i = 0; i < 4; i++) {
                if (actor->unk108[i] != NULL) {
                    actor_clip_slot_clear(actor, i);
                }
            }
            for (i = 0; i < 8; i++) {
                if (actor->ids1.v[i] != 0xFF) {
                    stage_entry_stop(g_stage, actor->ids1.v[i]);
                    actor->ids1.v[i] = 0xFF;
                }
                if (actor->ids2.v[i] != 0xFF) {
                    stage_entry_stop(g_stage, actor->ids2.v[i]);
                    actor->ids2.v[i] = 0xFF;
                }
                if (actor->ids3.v[i] != 0xFF) {
                    stage_entry_stop(g_stage, actor->ids3.v[i]);
                    actor->ids3.v[i] = 0xFF;
                }
                if (actor->ids4.v[i] != 0xFF) {
                    stage_entry_stop(g_stage, actor->ids4.v[i]);
                    actor->ids4.v[i] = 0xFF;
                }
            }
        }
        if (actor->unk204 >= 0) {
            stage_entry_stop(g_stage, actor->unk204);
        }
        __dt__7IntNodeFv(actor->list.head, 1);
        actor->list.head = NULL;
        actor->list.count = 0;
    }
}

/* Makes the selected actor (g_selected_actor) the current one. */
void actor_set_current(void) {
    D_00503230.current = g_selected_actor;
}

/* Stub: does nothing. */
void func_0032DFF0(void) {
}

/* Gives actor `slot` the owner `to` if its owner is `from`; returns the old owner. */
s32 actor_change_owner(s32 slot, s32 from, s32 to) {
    UnkActor *actor = &g_board_actors[slot];
    s32 owner = actor->owner;

    if (owner == from) {
        actor->owner = to;
    }
    return owner;
}

/* The first actor from `start` that is not in use, or -1. */
s32 actor_find_free(s32 start) {
    UnkActor *actor = &g_board_actors[start];
    s32 i;

    for (i = start; i < 32; i++, actor++) {
        if (!(actor->flags & 1)) {
            return i;
        }
    }
    return -1;
}

/* The first actor in use from `start` whose owner (0x76) is `owner`, or -1. */
s32 actor_find_by_owner(s32 owner, s32 start) {
    UnkActor *actor = &g_board_actors[start];
    s32 i;

    for (i = start; i < 32; i++, actor++) {
        if ((actor->flags & 1) && actor->owner == owner) {
            return i;
        }
    }
    return -1;
}

/* Resolves the special actor codes 0xC0-0xFF of actor_resolve_code: the attack's target
 * (0xFB) or attacker (0xFC), the selected and current actors, single saved slots, the table
 * D_005050B8 for 0xEB-0xEF, and for 0xDF the first side's actor 1-15 with the lowest rank
 * after ai_rank_attackers; -1 for the rest. */
s32 actor_resolve_special(s32 code) {
    switch (code) {
    case 0xFB:
        if (g_attack.target != NULL) {
            return g_attack.target - g_board_actors;
        }
        break;
    case 0xFC:
        if (g_attack.attacker != NULL) {
            return g_attack.attacker - g_board_actors;
        }
        break;
    case 0xFD:
        return D_00503230.selected;
    case 0xFE:
        return D_00503230.current;
    case 0xF9:
        return D_00503230.unk08;
    case 0xFA:
        return D_00503230.unk09;
    case 0xF8:
        return g_selected_actor;
    case 0xF6:
        return script_thread_get_owner(g_script_threads, 0xFF);
    case 0xEB:
    case 0xEC:
    case 0xED:
    case 0xEE:
    case 0xEF:
        return D_005050B8[code];
    case 0xDF: {
        u16 found;
        UnkActor *actor;
        s32 i;
        u16 best;

        ai_rank_attackers();
        best = 0xFFFF;
        found = best;
        actor = D_004FEC70;
        for (i = 1; i < 16; i++, actor++) {
            if ((actor->flags & 1) && !actor->info->bits10.bit4 && best > D_005097C0.ranks[i]) {
                best = D_005097C0.ranks[i];
                found = i;
            }
        }
        return found;
    }
    }
    return -1;
}

/* Turns a script actor code into a slot: below 0x40 the slot itself, 0x40-0x7F the first
 * actor from `start` owned by `code - 0x40`, 0x80-0xBF none (-1), above that actor_resolve_special. */
s32 actor_resolve_code(s32 code, s32 start) {
    if (code < 0x40) {
        return code;
    }
    if (code < 0x80) {
        return actor_find_by_owner(code - 0x40, start);
    }
    if (code < 0xC0) {
        return -1;
    }
    return actor_resolve_special(code);
}

/* True when no animation runs on the actor's transform (func_002B13B0) or on its stage entry. */
bool actor_is_idle(UnkActor *actor) {
    s32 busy;
    StageEntry *entry = g_stage->entries[actor->entry];

    busy = 0;
    busy |= func_002B13B0(actor);
    busy |= anim_find_in_range((u32)entry, (u32)entry->end);
    return !busy;
}

/* Stub: returns 1. */
s32 func_0032E430(void) {
    return 1;
}

/* Per-frame update of the actors: the float (actors_update_float), then for each active actor that
 * is not frozen (0x8000) func_00378090, the copy of the transform to 0x80 and actor_sync_entry;
 * then func_00396B30 when there is a board. */
#ifdef NON_MATCHING
void actors_update(void) {
    s32 i;
    UnkActor *actor;

    actors_update_float();
    for (i = 0; i < 32; i++) {
        actor = &g_board_actors[i];
        if ((actor->flags & 1) && !(actor->flags & 0x8000)) {
            func_00378090(actor);
            actor->prev = actor->cur;
            actor->prev.flags |= 3;
            actor_sync_entry(actor);
        }
    }
    if (g_board != NULL) {
        func_00396B30();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", actors_update);
#endif

/* Destroys the 32 actors of g_board_actors (__destroy_arr with the actor destructor) and
 * frees the array for a positive flag; registered by __sinit. */
UnkActor *board_actors_destroy(UnkActor *array, s32 flags) {
    if (array != NULL) {
        __destroy_arr(array, func_002D7760, sizeof(UnkActor), 32);
        if ((s16)flags > 0) {
            __dl__FPv(array);
        }
    }
    return array;
}

/* The actor's constructor: the pose part (actor_pose_init), the matrix at 0x178, 0x1C0 = -1,
 * 0x1B8 = 0, and the id list at 0x210. */
UnkActor *actor_init(UnkActor *actor) {
    actor_pose_init(actor);
    __ct__11igMatrix44fFv(actor->unk178);
    actor->unk1C0 = -1;
    actor->unk1B8 = 0;
    __ct__7IntListFv(&actor->list);
    return actor;
}

/* Constructs the actor's pose part: the matrix at 0x34 set to the identity. */
UnkActor *actor_pose_init(UnkActor *actor) {
    func_001D9A20(&actor->place.m);
    return actor;
}
