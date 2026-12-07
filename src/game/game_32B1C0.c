/* The board actors: the 32 actors at g_board_actors (spawn, reset, remove, find, resolve script
 * actor codes, the per-frame float and update), their effects, and the attack calculation and
 * dice rolls the battle scripts and the battle AI use. */
#include "common.h"
#include <stdlib.h>
#include "game/ai.h"
#include "game/anim.h"
#include <math.h>
#include <string.h>
#include "alchemy/igObject.h"
#include "game/actor.h"
#include "game/battle.h"
#include "game/stage.h"
#include "game/orient.h"
#include "game/ranks.h"
#include "game/scriptthreads.h"
#include "game/board.h"
#include "game/flags.h"
#include "game/clock.h"

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

extern "C" {

extern igVec4f D_004372F8;
extern s16 g_attack_streak[];
extern u32 D_00493378;
extern u32 D_0049337C;
extern u8 D_005050B8[];
extern Actor D_004FEC70[];

void ig_matrix44f_make_rotation(igMatrix44f *m, igVec4f *axis, f32 angle);
void ig_vec4f_transform_vector(igVec4f *dst, igVec4f *src, igMatrix44f *m);
igVec4f *xform_get_angles(Actor *actor);
CamNode *camera_nodes_get(CamNodes *slots, s32 index);
class igNode;
igRef<igObject> actor_bone_select_add(StageEntry *entry, s32 index, igNode *node, u8 id);
s32 actor_part_detach(StageEntry *entry, igObject *effect);
void entry_chain_set_color(StageEntry *entry, u8 *color, s32 frames, s32 mode);
void __destroy_arr(void *array, void *dtor, u32 size, u32 count);
void __dl__FPv(void *p);
void __ct__11igMatrix44fFv(void *p);
void actor_delete(void);
void actor_place(Actor *actor);
s32 actor_cell_index(Actor *actor);
void entry_show(StageEntry *entry, u8 on);
void xform_scale_to(Actor *actor, f32 *color, s32 time, s32 mode);
s32 intlist_get(void *list, s32 index);
s32 actor_clip_owner(StageEntry *entry);
s32 stage_entry_create(Stage *stage, s32 slot, s32 record, s32, s32, s32, s32 flags);
s32 stage_entry_stop_chain(Stage *stage, u16 entry);
void actor_clip_slot_clear(Actor *actor, s32 index);
void __dt__7IntNodeFv(void *object, s32 flags);
IntList *__ct__7IntListFv(void *ref);
void board_actors_frame_update(void);
s32 xform_is_animating(Actor *actor);

s32 actor_effect_add(Actor *actor, s32 kind, s32 index, s32 matrixIndex);
s32 actor_effect_remove(Actor *actor, s32 kind, s32 index);
s32 func_0032C5C0(void);
void board_mark_sides_around(Actor *actor);
s32 battle_attack_side(Actor *actor, Actor *target);
u8 actor_spawn(u8 slot, s32 entryIndex, s8 flags);
void func_0032D640(u8 slot);
void *xform_move_to(Actor *actor, igVec4f *target, s32 time, s32 mode);
void actors_update_float(void);
s32 func_0032DE10(void);
s32 func_0032DE20(void);
void actor_remove(u8 slot);
void func_0032DFF0(void);
s32 actor_resolve_special(s32 code);
s32 func_0032E430(void);
Actor *board_actors_destroy(Actor *array, s32 flags);
Actor *actor_init(Actor *actor);
Actor *actor_pose_init(Actor *actor);

}

/* The id table of one kind (0-4); the kinds hold 1, 8, 8, 8 and 8 ids. */
static inline u8 *UnkActor_ids(Actor *actor, s32 kind) {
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
s32 actor_effect_add(Actor *actor, s32 kind, s32 index, s32 matrixIndex) {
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
    actor->effects[i] = actor_bone_select_add(g_stage->entries[actor->entry], matrixIndex, clip, id)._ptr;
    return i;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", actor_effect_add);
#endif

/* Stops the effect whose id is entry `index` of the actor's id table `kind` (actor_part_detach)
 * and frees its slot; returns the slot, or -1. */
s32 actor_effect_remove(Actor *actor, s32 kind, s32 index) {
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
f32 func_0032B480(Actor *actor, s32 index) {
    igVec4f result;
    igVec4f v;
    igVec4f pos;
    CamNode *node;

    pos.x = D_00437420.x;
    pos.y = D_00437420.y;
    pos.z = D_00437420.z;
    pos.w = D_00437420.w;
    igMatrix44f rot;
    node = camera_nodes_get(g_camera_nodes, index);
    ig_matrix44f_make_rotation(&rot, &D_004372F8, xform_get_angles(actor)->y);
    ig_vec4f_transform_vector(&pos, &pos, &rot);
    ig_vec4f_transform_vector(&pos, &pos, &node->matrix);
    ig_vec4f_transform_vector(&pos, &pos, camera_node_get_projection(node));
    v.x = pos.x;
    v.y = pos.z;
    v.z = pos.y;
    v.w = 0;
    math_direction_to_angles(&result, &v);
    return result.y;
}

/* 1 when the actor is in use and is one of the four actors of the current attack
 * (g_attack), else 0. */
s32 actor_in_attack(Actor *actor) {
    if (!(actor->flags & 1)) {
        return 0;
    }
    if (g_attack.attacker == actor || g_attack.target == actor || g_attack.attacker2 == actor || g_attack.target2 == actor) {
        return 1;
    }
    return 0;
}

/* 1 when the actor is in use and visible (flags 1 and 2). */
s32 actor_is_visible(Actor *actor) {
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
void battle_attack_settle(AttackSideState *state, Actor *actor) {
    state->targetHp = actor->info->hp;
    state->damage = state->rawDamage;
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
        state->counterDamage = 0;
        state->bit14_3 = 0;
    }
    if (actor->info->bits10.bit6 > 0) {
        state->damage = 0;
        state->counterDamage = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", battle_attack_settle);
#endif

/* Works out the attack with the attacker on its own board cell (its position / 10), through
 * battle_attack_calc_at. */
void battle_attack_calc(AttackSideState *state, Actor *actor, Actor *target, s32 attack, s32 mode) {
    battle_attack_calc_at(state, actor, target, attack, mode, (s16)(s32)(actor->cur.pos.x / 10.0f), (s16)(s32)(actor->cur.pos.z / 10.0f));
}

/* The roll half of an attack, called with battle_attack_calc's arguments: battle_attack_roll_hits with the
 * attacker and the target. */
void battle_attack_roll(AttackSideState *state, Actor *actor, Actor *other, s32 attack, s32) {
    battle_attack_roll_hits(state, actor, other);
}

/* Rolls an attack: bit 1 of 0x14 (role unknown) against the chance at 0x10, the side's
 * game flags 0x413-0x41C on the damage, then the hit (bit 0 of 0x14) with a per-side streak
 * in g_attack_streak that forces a hit or a miss after a run; ends with battle_attack_settle on the
 * target. */
void battle_attack_roll_hits(AttackSideState *state, Actor *actor, Actor *other) {
    state->hitChance = 100;
    if (rand() % 100 < state->unk10) {
        state->bit14_1 = 1;
    } else {
        state->bit14_1 = 0;
    }
    if (actor->info->owner == 0) {
        if (flag_test(0x414)) {
            state->rawDamage = 0;
        }
        if (flag_test(0x415)) {
            state->rawDamage *= 2;
        }
        if (flag_test(0x416)) {
            state->rawDamage *= 4;
        }
        if (flag_test(0x417)) {
            state->rawDamage *= 16;
        }
        if (flag_test(0x413)) {
            state->rawDamage = other->info->hp - 1;
        }
    }
    if (actor->info->owner == 1) {
        if (flag_test(0x418)) {
            state->rawDamage = 0;
        }
        if (flag_test(0x419)) {
            state->rawDamage *= 2;
        }
        if (flag_test(0x41A)) {
            state->rawDamage *= 4;
        }
        if (flag_test(0x41B)) {
            state->rawDamage *= 16;
        }
        if (flag_test(0x41C)) {
            state->rawDamage = other->info->hp - 1;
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
 * back to white (alpha 0x80), and every actor's evolve mark (actor_set_acted) and info bit 1 of
 * 0x11 are cleared. */
void actors_end_turn(void) {
    u8 color[4];
    u8 i;
    Actor *actor = g_board_actors;

    color[0] = 0xFF;
    color[1] = 0xFF;
    color[2] = 0xFF;
    color[3] = 0x80;
    for (i = 0; i < 32; i++) {
        if (actor->info->bits11.bit0 && (actor->flags & 1)) {
            entry_chain_set_color(g_stage->entries[actor->entry], color, 0, 0);
        }
        actor_set_acted(actor, 0);
        actor->info->bits11.bit1 = 0;
        actor++;
    }
}

/* Marks every board cell's kind (bits 2-3 of 0x0E) by where it lies from the actor `actor` (its cell
 * is position x / 10, z / 10): 1 everywhere first, then by the actor's yaw (xform_get_angles y, in
 * quarter turns split at +-pi/4 and +-3pi/4) 0 in the widening wedge of rows or columns on one side
 * (widths 3, 5, 7, ... from the next row) and 2 in the wedge on the other side (widths 1, 3, 5, ...
 * from the row before the actor's). With yaw 0 facing +z, 0 is the wedge in front of the actor and
 * 2 the one behind it (the direction of yaw 0 is not checked here). */
#ifdef NON_MATCHING
void board_mark_sides_around(Actor *actor) {
    s16 x = (s32)(actor->cur.pos.x / 10.0f);
    s16 z = (s32)(actor->cur.pos.z / 10.0f);
    s16 i;
    s16 line;
    s16 width;
    s16 pos;
    s16 k;
    f32 yaw;

    for (i = 0; i < g_board->grids[g_board->gridIndex]->w * g_board->grids[g_board->gridIndex]->h; i++) {
        g_board->cells[i].bits.kind = 1;
    }
    yaw = xform_get_angles(actor)->y;
    if (yaw >= -0.785398f && yaw <= 0.785398f) {
        for (line = z + 1, width = 3; line < g_board->grids[g_board->gridIndex]->h; line++, width += 2) {
            pos = x - width / 2;
            for (k = 0; k < width; k++, pos++) {
                if (pos < 0) {
                    continue;
                }
                if (pos >= g_board->grids[g_board->gridIndex]->w) {
                    break;
                }
                g_board->cells[pos + line * g_board->grids[g_board->gridIndex]->w].bits.kind = 0;
            }
        }
        for (line = z - 1, width = 1; line >= 0; line--, width += 2) {
            pos = x - width / 2;
            for (k = 0; k < width; k++, pos++) {
                if (pos < 0) {
                    continue;
                }
                if (pos >= g_board->grids[g_board->gridIndex]->w) {
                    break;
                }
                g_board->cells[pos + line * g_board->grids[g_board->gridIndex]->w].bits.kind = 2;
            }
        }
    } else if (yaw > 0.785398f && yaw < 2.356194f) {
        for (line = x + 1, width = 3; line < g_board->grids[g_board->gridIndex]->w; line++, width += 2) {
            pos = z - width / 2;
            for (k = 0; k < width; k++, pos++) {
                if (pos < 0) {
                    continue;
                }
                if (pos >= g_board->grids[g_board->gridIndex]->h) {
                    break;
                }
                g_board->cells[line + pos * g_board->grids[g_board->gridIndex]->w].bits.kind = 0;
            }
        }
        for (line = x - 1, width = 1; line >= 0; line--, width += 2) {
            pos = z - width / 2;
            for (k = 0; k < width; k++, pos++) {
                if (pos < 0) {
                    continue;
                }
                if (pos >= g_board->grids[g_board->gridIndex]->h) {
                    break;
                }
                g_board->cells[line + pos * g_board->grids[g_board->gridIndex]->w].bits.kind = 2;
            }
        }
    } else if (yaw < -0.785398f && yaw > -2.356194f) {
        for (line = x - 1, width = 3; line >= 0; line--, width += 2) {
            pos = z - width / 2;
            for (k = 0; k < width; k++, pos++) {
                if (pos < 0) {
                    continue;
                }
                if (pos >= g_board->grids[g_board->gridIndex]->h) {
                    break;
                }
                g_board->cells[line + pos * g_board->grids[g_board->gridIndex]->w].bits.kind = 0;
            }
        }
        for (line = x + 1, width = 1; line < g_board->grids[g_board->gridIndex]->w; line++, width += 2) {
            pos = z - width / 2;
            for (k = 0; k < width; k++, pos++) {
                if (pos < 0) {
                    continue;
                }
                if (pos >= g_board->grids[g_board->gridIndex]->h) {
                    break;
                }
                g_board->cells[line + pos * g_board->grids[g_board->gridIndex]->w].bits.kind = 2;
            }
        }
    } else {
        for (line = z - 1, width = 3; line >= 0; line--, width += 2) {
            pos = x - width / 2;
            for (k = 0; k < width; k++, pos++) {
                if (pos < 0) {
                    continue;
                }
                if (pos >= g_board->grids[g_board->gridIndex]->w) {
                    break;
                }
                g_board->cells[pos + line * g_board->grids[g_board->gridIndex]->w].bits.kind = 0;
            }
        }
        for (line = z + 1, width = 1; line < g_board->grids[g_board->gridIndex]->h; line++, width += 2) {
            pos = x - width / 2;
            for (k = 0; k < width; k++, pos++) {
                if (pos < 0) {
                    continue;
                }
                if (pos >= g_board->grids[g_board->gridIndex]->w) {
                    break;
                }
                g_board->cells[pos + line * g_board->grids[g_board->gridIndex]->w].bits.kind = 2;
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", board_mark_sides_around);
#endif

/* Marks the cell kinds round the target (board_mark_sides_around) and returns the kind of the attacker's cell,
 * which the attack setup stores as g_attack.flags.side (0, 1 or 2, the scripts jump on it). */
#ifdef NON_MATCHING
s32 battle_attack_side(Actor *actor, Actor *target) {
    s32 cell;

    board_mark_sides_around(target);
    cell = actor_cell_index(actor);
    return g_board->cells[cell].bits.kind;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", battle_attack_side);
#endif

/* Clears the actor block (the 32 actors and the globals after them) and resets every actor:
 * no stage entry, empty id tables and effect slots, its index, then actor_reset. */
#ifdef NON_MATCHING
void actors_init(void) {
    s32 i;
    s32 j;
    Actor *actor;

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
        actor->unk118 = 0.0f;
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
void actor_reset(Actor *actor) {
    s32 index = actor - g_board_actors;
    s32 j;

    memset(actor, 0, sizeof(Actor));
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
    memset(actor->info, 0, sizeof(ActorInfo));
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
    Actor *actor;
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
    actor->info->scale = 100;
    actor->unk108[0] = &g_stage->clips[entry->clip];
    actor->clip.slot = 0;
    actor->clip.index = 0;
    actor->nextClip.slot = -1;
    actor->nextClip.index = -1;
    color[0] = 1.0f;
    color[1] = 1.0f;
    color[2] = 1.0f;
    color[3] = 1.0f;
    xform_scale_to(actor, color, 0, 0);
    actor->ids0 = 0xFF;
    actor->unk1FA = 0xFFFF;
    actor->unk204 = -1;
    if (g_board->stageEntries.count > 0) {
        actor->unk204 = stage_entry_create(
            g_stage, -1,
            actor_clip_owner(g_stage->entries[intlist_get(&g_board->stageEntries, 0)]), -2, 0, 0, 0);
        actor->unk1BC = actor->unk204;
    }
    return slot;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", actor_spawn);
#endif

/* Calls actor_place on actor `slot`. */
void func_0032D640(u8 slot) {
    actor_place(&g_board_actors[slot]);
}

/* Shows or hides actor `slot` (flag 2) and its stage entry (entry_show) if it is in use. */
void actor_show(u8 slot, s32 on) {
    Actor *actor = &g_board_actors[slot];

    if (actor->flags & 1) {
        if (on) {
            actor->flags |= 2;
        } else {
            actor->flags &= ~2;
        }
        entry_show(g_stage->entries[actor->entry], on);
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
    Actor *actor = &g_board_actors[slot];
    s32 cell = actor_cell_index(actor);
    igVec4f pos;
    igVec4f target;
    Board *board;
    BoardGrid *size;
    f32 dist;
    f32 x;
    f32 z;

    if (cell < 0) {
        return -1;
    }
    pos.x = actor->cur.pos.x;
    pos.y = actor->cur.pos.y;
    pos.z = actor->cur.pos.z;
    pos.w = actor->cur.pos.w;
    target.x = pos.x;
    target.y = pos.y;
    target.z = pos.z;
    target.w = pos.w;
    board = g_board;
    dist = (pos.x - actor->cur.pos.x) * (pos.x - actor->cur.pos.x) +
           (pos.y - actor->cur.pos.y) * (pos.y - actor->cur.pos.y) +
           (pos.z - actor->cur.pos.z) * (pos.z - actor->cur.pos.z);
    if (!(board->cells[cell].flags & 1)) {
        dist = 2.56e10f;
        if (cell > 0 && (board->cells[cell - 1].flags & 1)) {
            x = pos.x - 10.0f;
            if ((x - actor->cur.pos.x) * (x - actor->cur.pos.x) +
                    (pos.y - actor->cur.pos.y) * (pos.y - actor->cur.pos.y) +
                    (pos.z - actor->cur.pos.z) * (pos.z - actor->cur.pos.z) <
                2.56e10f) {
                target.x = x;
                target.y = pos.y;
                target.z = pos.z;
                target.w = pos.w;
            }
        }
        size = board->grids[board->gridIndex];
        if (cell < size->w * size->h - 1 && (board->cells[cell + 1].flags & 1)) {
            x = pos.x + 10.0f;
            if ((x - actor->cur.pos.x) * (x - actor->cur.pos.x) +
                    (pos.y - actor->cur.pos.y) * (pos.y - actor->cur.pos.y) +
                    (pos.z - actor->cur.pos.z) * (pos.z - actor->cur.pos.z) <
                2.56e10f) {
                target.x = x;
                target.y = pos.y;
                target.z = pos.z;
                target.w = pos.w;
            }
        }
        size = board->grids[board->gridIndex];
        if (cell >= size->w && (board->cells[cell - size->w].flags & 1)) {
            z = pos.z - 10.0f;
            if ((pos.x - actor->cur.pos.x) * (pos.x - actor->cur.pos.x) +
                    (pos.y - actor->cur.pos.y) * (pos.y - actor->cur.pos.y) +
                    (z - actor->cur.pos.z) * (z - actor->cur.pos.z) <
                2.56e10f) {
                target.x = pos.x;
                target.y = pos.y;
                target.z = z;
                target.w = pos.w;
            }
        }
        size = board->grids[board->gridIndex];
        if (cell / size->w < size->h - 1 && (board->cells[cell + size->w].flags & 1)) {
            z = pos.z + 10.0f;
            if ((pos.x - actor->cur.pos.x) * (pos.x - actor->cur.pos.x) +
                    (pos.y - actor->cur.pos.y) * (pos.y - actor->cur.pos.y) +
                    (z - actor->cur.pos.z) * (z - actor->cur.pos.z) <
                2.56e10f) {
                target.x = pos.x;
                target.y = pos.y;
                target.z = z;
                target.w = pos.w;
            }
        }
    }
    xform_move_to(actor, &target, 0, 0);
    return dist < range * range;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", actor_step_to_free_cell);
#endif

/* Snaps actor `slot`'s y angle to the nearest quarter turn: returns 0, pi/2, -pi/2 or pi. */
f32 actor_facing_snap(u8 slot) {
    f32 angle = xform_get_angles(&g_board_actors[slot])->y;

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
    Actor *actor = g_board_actors;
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
    Actor *actor = &g_board_actors[slot];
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

/* Makes the selected actor (g_board_marker.selectedActor) the current one. */
void actor_set_current(void) {
    g_actor_selection.current = g_board_marker.selectedActor;
}

/* Stub: does nothing. */
void func_0032DFF0(void) {
}

/* Gives actor `slot` the owner `to` if its owner is `from`; returns the old owner. */
s32 actor_change_owner(s32 slot, s32 from, s32 to) {
    Actor *actor = &g_board_actors[slot];
    s32 owner = actor->owner;

    if (owner == from) {
        actor->owner = to;
    }
    return owner;
}

/* The first actor from `start` that is not in use, or -1. */
s32 actor_find_free(s32 start) {
    Actor *actor = &g_board_actors[start];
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
    Actor *actor = &g_board_actors[start];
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
        return g_actor_selection.selected;
    case 0xFE:
        return g_actor_selection.current;
    case 0xF9:
        return g_actor_selection.unk08;
    case 0xFA:
        return g_actor_selection.unk09;
    case 0xF8:
        return g_board_marker.selectedActor;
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
        Actor *actor;
        s32 i;
        u16 best;

        ai_rank_attackers();
        best = 0xFFFF;
        found = best;
        actor = D_004FEC70;
        for (i = 1; i < 16; i++, actor++) {
            if ((actor->flags & 1) && !actor->info->bits10.bit4 && best > g_ai_orders.ranks[i]) {
                best = g_ai_orders.ranks[i];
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

/* True when no animation runs on the actor's transform (xform_is_animating) or on its stage entry. */
bool actor_is_idle(Actor *actor) {
    s32 busy;
    StageEntry *entry = g_stage->entries[actor->entry];

    busy = 0;
    busy |= xform_is_animating(actor);
    busy |= anim_find_in_range((u32)entry, (u32)entry->end);
    return !busy;
}

/* Stub: returns 1. */
s32 func_0032E430(void) {
    return 1;
}

/* Per-frame update of the actors: the float (actors_update_float), then for each active actor that
 * is not frozen (0x8000) actor_play_next_clip_object, the copy of the transform to 0x80 and actor_sync_entry;
 * then board_actors_frame_update when there is a board. */
#ifdef NON_MATCHING
void actors_update(Actor *unused) {
    s32 i;
    Actor *actor;

    actors_update_float();
    for (i = 0; i < 32; i++) {
        actor = &g_board_actors[i];
        if ((actor->flags & 1) && !(actor->flags & 0x8000)) {
            actor_play_next_clip_object(actor);
            actor->prev = actor->cur;
            actor->prev.flags |= 3;
            actor_sync_entry(actor);
        }
    }
    if (g_board != NULL) {
        board_actors_frame_update();
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_32B1C0", actors_update);
#endif

/* Destroys the 32 actors of g_board_actors (__destroy_arr with the actor destructor) and
 * frees the array for a positive flag; registered by __sinit. */
Actor *board_actors_destroy(Actor *array, s32 flags) {
    if (array != NULL) {
        __destroy_arr(array, actor_delete, sizeof(Actor), 32);
        if ((s16)flags > 0) {
            __dl__FPv(array);
        }
    }
    return array;
}

/* The actor's constructor: the pose part (actor_pose_init), the matrix at 0x178, 0x1C0 = -1,
 * 0x1B8 = 0, and the id list at 0x210. */
Actor *actor_init(Actor *actor) {
    actor_pose_init(actor);
    __ct__11igMatrix44fFv(&actor->unk178);
    actor->unk1C0 = -1;
    actor->unk1B8 = 0;
    __ct__7IntListFv(&actor->list);
    return actor;
}

/* Constructs the actor's pose part: the matrix at 0x34 set to the identity. */
Actor *actor_pose_init(Actor *actor) {
    ig_matrix44f_make_identity(&actor->place.m);
    return actor;
}
