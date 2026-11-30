#include "common.h"
#include "game/script.h"
#include "game/actor.h"
#include "game/battle.h"
#include "string.h"
#include "game/stage.h"

/* Sub-opcodes 13-76 of script_op_actor (jtbl_004155F0), on the battle actors and their models:
 * colour, position, angles and scale over time, animation clips, parts, owners and cards, and
 * jumps on an actor's state. Most take an actor code (actor_resolve_code) and act on each actor
 * it names; many slots are empty handlers. Compiled as C++, so the func_XXXXXXXX names are
 * declared extern "C" below. */

/* The four colour bytes an opcode passes by address to func_00377CB0 (entry_chain_set_color, the colour
 * change board_set_color uses) and entry_chain_set_own_color; entry_chain_set_own_color stores them in the entry's bytes
 * 0x106-0x109, which scale the track's red, green, blue and alpha (0x40-0x43) in that order. */
typedef struct ScriptColorArgs {
    /* 0x0 */ u8 a;
    /* 0x1 */ u8 b;
    /* 0x2 */ u8 c;
    /* 0x3 */ s8 d;
} ScriptColorArgs;

extern "C" {

extern u8 g_script_saved_quarter;

void func_00377CB0(Actor *actor, ScriptColorArgs *args, u16 time, u16 mode);
void entry_chain_set_own_color(StageEntry *entry, ScriptColorArgs *args);
/* game_2AFC10 defines xform_move_to with s32 time and mode; this unit was compiled against u16/u32
 * (with s32 the guarded script_op_actor_set_heading scores lower; ruling protocheck3). */
void *xform_move_to(Actor *actor, f32 *pos, u16 time, u32 mode);
void xform_move_by(Actor *actor, f32 *pos, u16 time, u32 mode);
void xform_turn_to_angles(void *pose, f32 *rot, u16 time, u32 mode);
s32 actor_facing_quarter(Actor *actor, u8 index);
void actor_set_alpha(Actor *actor, s32 alpha, s32 b, s32 c);
f32 *func_00377B90(Actor *actor);
f32 *xform_get_angles(void *pose);

s32 actor_find_by_owner(s32 owner, s32 start);
bool actor_is_idle(Actor *actor);
s32 actor_set_clip(StageEntry *entry, s32 anim);
void actor_clip_release(Actor *actor, u8 slot);
void actor_set_current(void);
void func_0032E6B0(u8 code);
u8 func_0032E6C0(u8 code);
void entry_chain_set_speed(s32 handle, u8 arg1, f32 value);
s32 actor_stage_entry(Actor *actor);
void func_0032E430(Actor *actor);
s32 track_passing_frame(void *anim, u8 time, f32 frame);
void func_0032DE10(Actor *actor, s32 a, s32 b, s32 c);
void actor_show_part(StageEntry *entry, u8 part);
void actor_hide_part(StageEntry *entry, u8 part);
s32 actor_change_owner(s32 slot, s32 from, s32 to);
f32 actor_facing_snap(u8 slot);
void func_0032DFF0(u8 cell, f32 *pos);
void func_0032D640(u8 cell, f32 *pos, f32 angle);
s32 script_op_actor_set_color(void); s32 script_op_stall_4155F0_14(void); s32 script_op_actor_set_own_color(void); s32 script_op_actor_move_to(void);
s32 script_op_actor_wait_idle(void); s32 script_op_actor_copy_pose(void); s32 script_op_nop_4155F0_19(void); s32 script_op_actors_move_by(void);
s32 script_op_count_actors(void); s32 script_op_actor_clip_load(void); s32 script_op_actor_clip_release(void); s32 script_op_actor_set_current(void);
s32 script_op_jump_by_current_actor(void); s32 script_op_stall_4155F0_26(void); s32 script_op_actors_set_clip(void); s32 script_op_actor_build_render_lists(void);
s32 script_op_nop_4155F0_29(void); s32 script_op_actors_scale(void); s32 script_op_actor_copy_state(void); s32 script_op_actor_set_card(void);
s32 script_op_nop_4155F0_33(void); s32 script_op_actor_add_depth_write(void); s32 script_op_4155F0_35(void); s32 script_op_nop_4155F0_36(void);
s32 script_op_nop_4155F0_37(void); s32 script_op_actor_entry_set_angles(void); s32 script_op_nop_4155F0_39(void); s32 script_op_actor_move_forward(void);
s32 script_op_nop_4155F0_41(void); s32 script_op_actor_place_at_actor(void); s32 script_op_actor_facing_changed(void); s32 script_op_nop_4155F0_44(void);
s32 script_op_actor_set_heading(void); s32 script_op_4155F0_46(void); s32 script_op_nop_4155F0_47(void); s32 script_op_nop_4155F0_48(void);
s32 script_op_stall_4155F0_49(void); s32 script_op_nop_4155F0_50(void); s32 script_op_nop_4155F0_51(void); s32 script_op_actor_jump_on_owner(void);
s32 script_op_nop_4155F0_53(void); s32 script_op_actor_set_alpha_percent(void); s32 script_op_4155F0_55(void); s32 script_op_nop_4155F0_56(void);
s32 script_op_4155F0_57(void); s32 script_op_stall_4155F0_58(void); s32 script_op_actor_set_speed(void); s32 script_op_nop_4155F0_60(void);
s32 script_op_nop_4155F0_61(void); s32 script_op_4155F0_62(void); s32 script_op_actor_jump_on_idle(void); s32 script_op_nop_4155F0_64(void);
s32 script_op_actor_jump_on_frame(void); s32 script_op_actor_jump_on_card(void); s32 script_op_nop_4155F0_67(void); s32 script_op_nop_4155F0_68(void);
s32 script_op_nop_4155F0_69(void); s32 script_op_nop_4155F0_70(void); s32 script_op_nop_4155F0_71(void); s32 script_op_4155F0_72(void);
s32 script_op_actors_show_part(void); s32 script_op_nop_4155F0_74(void); s32 script_op_actor_face_actor(void); s32 script_op_actors_set_owner(void);

}

#ifdef NON_MATCHING
/* Changes the colour of each actor op[0] names to the bytes op[1..4] over the time op[5..6] with
 * the mode op[7..8] (func_00377CB0, which runs entry_chain_set_color on the actor's stage entry). */
s32 script_op_actor_set_color(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 code = op[0];
    ScriptColorArgs args;
    s32 time;
    u16 mode;
    s32 i;

    time = op[5] | (op[6] << 8);
    args.a = op[1];
    args.b = op[2];
    args.c = op[3];
    args.d = op[4];
    mode = op[7] | (op[8] << 8);
    for (i = code == 0xFF ? 0 : actor_resolve_code(code, 0); i >= 0;) {
        Actor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !(actor->flags & 0x8000)) {
            func_00377CB0(actor, &args, time, mode);
        }
        i++;
        if (code == 0xFF) {
            if (i >= 32) {
                break;
            }
        } else if (code >= 0x40 && code < 0x80) {
            i = actor_find_by_owner(code - 0x40, i);
        } else {
            break;
        }
    }
    g_script_data.pos += 9;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", script_op_actor_set_color);
#endif

/* An empty handler: waits for good (returns 0x80). */
s32 script_op_stall_4155F0_14(void) {
    return 0x80;
}

#ifdef NON_MATCHING
/* Gives the stage entry of each actor op[0] names (0xFF: all 32; live, without flags 0x8000) the
 * own colour op[1..4] (red, green, blue, alpha) through entry_chain_set_own_color, which rescales the shown
 * colour to it at once. */
s32 script_op_actor_set_own_color(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 code = op[0];
    ScriptColorArgs args;
    s32 i;

    args.a = op[1];
    args.b = op[2];
    args.c = op[3];
    args.d = op[4];
    for (i = code == 0xFF ? 0 : actor_resolve_code(code, 0); i >= 0;) {
        Actor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !(actor->flags & 0x8000)) {
            entry_chain_set_own_color(g_stage->entries[actor->entry], &args);
        }
        i++;
        if (code == 0xFF) {
            if (i >= 32) {
                break;
            }
        } else if (code >= 0x40 && code < 0x80) {
            i = actor_find_by_owner(code - 0x40, i);
        } else {
            break;
        }
    }
    g_script_data.pos += 5;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", script_op_actor_set_own_color);
#endif

#ifdef NON_MATCHING
/* Moves actor op[1] to the position op[2..7] (signed; tenths when op[0] is set) over the time
 * op[8..9] with the mode op[10..13]. */
s32 script_op_actor_move_to(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    Actor *actor = &g_board_actors[actor_resolve_code(op[1], 0)];
    f32 pos[4];
    f32 x = (s16)((op[3] << 8) | op[2]);
    f32 y = (s16)((op[5] << 8) | op[4]);
    f32 z = (s16)((op[7] << 8) | op[6]);

    if (op[0] != 0) {
        z *= 0.1f;
        x *= 0.1f;
        y *= 0.1f;
    }
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    pos[3] = 1.0f;
    xform_move_to(actor, pos, (u16)((op[9] << 8) | op[8]),
                  op[10] | (op[11] << 8) | (op[12] << 16) | (op[13] << 24));
    g_script_data.pos += 14;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", script_op_actor_move_to);
#endif

/* Waits until actor op[0]'s motion is done. */
s32 script_op_actor_wait_idle(void) {
    if (actor_is_idle(&g_board_actors[actor_resolve_code(g_script_data.code[g_script_data.pos], 0)])) {
        g_script_data.pos += 1;
        return 1;
    }
    return 0x80;
}

/* Copies actor op[1]'s transform and matrix to actor op[0]. */
s32 script_op_actor_copy_pose(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 dstCode = op[0];
    s32 srcCode = op[1];
    s32 dstIndex = actor_resolve_code(dstCode, 0);
    s32 srcIndex = actor_resolve_code(srcCode, 0);
    Actor *dst = &g_board_actors[dstIndex];
    Actor *src = &g_board_actors[srcIndex];

    UnkActor_copyPose(dst, src);
    g_script_data.pos += 2;
    return 1;
}

/* An empty handler: does nothing and moves on (returns 1). */
s32 script_op_nop_4155F0_19(void) {
    return 1;
}

#ifdef NON_MATCHING
/* Moves each actor op[1] names by the offset op[2..7] (signed; tenths when op[0] is set) over the
 * time op[8..9] with the mode op[10..13] (xform_move_by). */
s32 script_op_actors_move_by(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 code = op[1];
    u32 mode = op[10] | (op[11] << 8) | (op[12] << 16) | (op[13] << 24);
    u16 time = (op[9] << 8) | op[8];
    f32 pos[4];
    s32 i;

    pos[0] = (s16)((op[3] << 8) | op[2]);
    pos[1] = (s16)((op[5] << 8) | op[4]);
    pos[2] = (s16)((op[7] << 8) | op[6]);
    if (op[0] != 0) {
        pos[0] *= 0.1f;
        pos[1] *= 0.1f;
        pos[2] *= 0.1f;
        pos[3] *= 0.1f;
    }
    pos[3] = 1.0f;
    for (i = code == 0xFF ? 0 : actor_resolve_code(code, 0); i >= 0;) {
        Actor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !(actor->flags & 0x8000)) {
            xform_move_by(actor, pos, time, mode);
        }
        i++;
        if (code == 0xFF) {
            if (i >= 32) {
                break;
            }
        } else if (code >= 0x40 && code < 0x80) {
            i = actor_find_by_owner(code - 0x40, i);
        } else {
            break;
        }
    }
    g_script_data.pos += 14;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", script_op_actors_move_by);
#endif

#ifdef NON_MATCHING
/* Counts the live actors of owners 0, 1 and 2 and jumps (absolute offset op[2..3], plus 4)
 * when owner op[0] has at most op[1]. */
s32 script_op_count_actors(void) {
    Actor *actor = g_board_actors;
    s32 n0 = 0;
    s32 n1 = 0;
    s32 n2 = 0;
    s32 jump = 0;
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 i;

    for (i = 0; i < 32; i++, actor++) {
        if (actor->flags & 1) {
            switch (actor->info->owner) {
            case 0:
                n0++;
                break;
            case 1:
                n1++;
                break;
            case 2:
                n2++;
                break;
            }
        }
    }
    switch (op[0]) {
    case 0:
        if (op[1] >= n0) {
            jump = 1;
        }
        break;
    case 1:
        if (op[1] >= n1) {
            jump = 1;
        }
        break;
    case 2:
        if (op[1] >= n2) {
            jump = 1;
        }
        break;
    }
    if (jump) {
        g_script_data.pos = (s16)((op[3] << 8) | op[2]);
        g_script_data.pos += 4;
        return 1;
    }
    g_script_data.pos += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", script_op_count_actors);
#endif

/* A stepped opcode (g_script_data.step) that loads a clip file into clip slot op[1] (0x108) of actor
 * op[0]: it requests file kind op[2], id op[1] + 5 * D_0048FF80[actor].id (file_load_start), waits for it
 * (file_load_done) and feeds its data to actor_clip_load_step until that returns below 0, then frees the data.
 * It skips the load when file_entry_size gives at most 0x800 or the slot is already set. */
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", script_op_actor_clip_load);

/* Releases clip slot op[1] of actor op[0] (actor_clip_release: its effects, the clip and its entry chains). */
s32 script_op_actor_clip_release(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    actor_clip_release(&g_board_actors[actor_resolve_code(op[0], 0)], op[1]);
    g_script_data.pos += 2;
    return 1;
}

/* Makes the selected actor the current one (actor_set_current). */
s32 script_op_actor_set_current(void) {
    actor_set_current();
    return 1;
}

#ifdef NON_MATCHING
/* A table of 3-byte entries (an actor index, a 16-bit offset) ended by 0xFF 0xFF: jumps to the
 * entry of the current actor g_current_actor. */
s32 script_op_jump_by_current_actor(void) {
    s32 n = 0;
    s32 off = 0;
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 i;

    while (op[off] != 0xFF || op[off + 1] != 0xFF) {
        off += 3;
        n++;
    }
    for (i = 0; i < n; i++, op += 3) {
        if (g_actor_selection.current == *op) {
            return script_jump_table(0, (s16)(i * 3 + 3));
        }
    }
    g_script_data.pos += n * 3 + 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", script_op_jump_by_current_actor);
#endif

/* An empty handler: waits for good (returns 0x80). */
s32 script_op_stall_4155F0_26(void) {
    return 0x80;
}

/* Sets the animation op[1] (below 11) on the model of each actor op[0] names. */
s32 script_op_actors_set_clip(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i;
    u8 anim;
    s32 code;

    code = op[0];
    anim = op[1];
    if (code == 0xFF) {
        i = 0;
    } else {
        i = actor_resolve_code(code, 0);
    }
    while (i >= 0) {
        Actor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !(actor->flags & 0x8000) && anim < 11) {
            actor_set_clip(g_stage->entries[actor->entry], anim);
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

/* A stepped opcode that readies actor op[0]'s model for drawing: step 0 collects the geometry under
 * its stage entry's root at 0xC0 (scene_geometry_collect) and builds the render lists, step 1
 * prefixes the textures of the entry's stage record (0xF8) and ends the opcode (0x81). The later
 * steps scan the eight ids of actor_id_table's five slots; step 1's 0x81 seems to leave them unused. */
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", script_op_actor_build_render_lists);

/* An empty handler: does nothing and moves on (returns 1). */
s32 script_op_nop_4155F0_29(void) {
    return 1;
}

/* Scales each actor op[0] names from op[1..6] to op[7..12] (signed hundredths) over the time
 * op[13..14] with the mode op[15..18] (xform_scale_from_to). */
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", script_op_actors_scale);

/* Copies actor op[1]'s state (0x134-0x16F) and card data (0x24 bytes) to actor op[0]. */
s32 script_op_actor_copy_state(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 to = actor_resolve_code(op[0], 0);
    u8 from = actor_resolve_code(op[1], 0);
    Actor *dst = &g_board_actors[to];
    Actor *src = &g_board_actors[from];

    memcpy(&dst->pad134, &src->pad134, 0x3C);
    memcpy(dst->info, src->info, 0x24);
    g_script_data.pos += 2;
    return 1;
}

/* Gives actor op[0] the card op[1] (actor_set_card, mode 1), first setting info bytes 5 and 6 from
 * op[4], or when op[4] is 0xFF from the battle card record of op[2] (battle_card_find). */
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", script_op_actor_set_card);

/* An empty handler: does nothing and moves on (returns 1). */
s32 script_op_nop_4155F0_33(void) {
    return 1;
}

/* Adds a depth-write state (attrlist_add_depth_write_state) to the attribute set at 0xB4, else
 * 0xC0, of an actor's stage entry. The actor code is read from code[2], not from the operands. */
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", script_op_actor_add_depth_write);

#ifdef NON_MATCHING
/* Three 2-byte jump offsets after the actor byte op[0]: takes the one actor op[0]'s 0x1F6
 * picks (0-2; the first when op[0] is 0). */
s32 script_op_4155F0_35(void) {
    s32 n = 0;
    u8 *op = &g_script_data.code[g_script_data.pos];
    Actor *actor = &g_board_actors[op[0]];

    if (op[0] != 0) {
        s32 pick = actor->unk1F6;

        if (pick != 0) {
            if (pick == 1) {
                n = 1;
            } else if (pick == 2) {
                n = 2;
            }
        }
    }
    n *= 2;
    g_script_data.pos = n + (s16)((op[n + 2] << 8) | op[n + 1]) + 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", script_op_4155F0_35);
#endif

/* An empty handler: skips its 4 operand bytes. */
s32 script_op_nop_4155F0_36(void) {
    g_script_data.pos += 4;
    return 1;
}

/* An empty handler: does nothing and moves on (returns 1). */
s32 script_op_nop_4155F0_37(void) {
    return 1;
}

/* Sets the angles of actor op[2]'s stage entry at once (xform_turn_to_angles, time 0): the signed op[2..7]
 * when op[1] is set (op[2] is both the actor and the low byte of x), else zero. */
s32 script_op_actor_entry_set_angles(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    Actor *actor = &g_board_actors[actor_resolve_code(op[2], 0)];
    f32 pos[4];

    if (op[1] != 0) {
        if (actor->flags & 1) {
            void *entry = g_stage->entries[actor->entry];
            pos[0] = (s16)((op[3] << 8) | op[2]);
            pos[1] = (s16)((op[5] << 8) | op[4]);
            pos[2] = (s16)((op[7] << 8) | op[6]);
            pos[3] = 1.0f;
            xform_turn_to_angles(entry, pos, 0, 0);
        }
        g_script_data.pos += 8;
        return 1;
    } else {
        if (actor->flags & 1) {
            void *entry = g_stage->entries[actor->entry];
            pos[0] = 0.0f;
            pos[1] = 0.0f;
            pos[2] = 0.0f;
            pos[3] = 1.0f;
            xform_turn_to_angles(entry, pos, 0, 0);
        }
        g_script_data.pos += 2;
        return 1;
    }
}

/* An empty handler: skips its 9 operand bytes. */
s32 script_op_nop_4155F0_39(void) {
    g_script_data.pos += 9;
    return 1;
}

#ifdef NON_MATCHING
/* Scales actor op[0]'s func_00377B90 vector by op[1..2] and moves it there over the time
 * op[3..4] with the mode op[5..8]; the offset advances by 4 only (the opcode reads 9 bytes). */
s32 script_op_actor_move_forward(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    Actor *actor = &g_board_actors[actor_resolve_code(op[0], 0)];
    f32 scale = (u16)((op[2] << 8) | op[1]);
    s32 time = (u16)((op[4] << 8) | op[3]);
    u32 mode = (op[8] << 24) | (op[7] << 16) | (op[6] << 8) | op[5];
    igVec4f v;
    f32 *src = func_00377B90(actor);

    v[0] = src[0];
    v[1] = src[1];
    v[2] = src[2];
    v[3] = src[3];
    v.set(scale * v[0], scale * v[1], scale * v[2], scale * v[3]);
    xform_move_by(actor, &v[0], time, mode);
    g_script_data.pos += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", script_op_actor_move_forward);
#endif

/* An empty handler: skips its 3 operand bytes. */
s32 script_op_nop_4155F0_41(void) {
    g_script_data.pos += 3;
    return 1;
}

/* Places actor op[1] at actor op[2]'s position, facing op[2]'s heading snapped to a quarter turn
 * (actor_facing_snap, func_0032D640). The operands are read from code + 2 rather than the
 * current offset, as in script_op_actor_place; both branches of op[0] do the same. */
s32 script_op_actor_place_at_actor(void) {
    Actor *actor = &g_board_actors[g_script_data.code[4]];
    f32 pos[3];
    u8 *op;
    f32 angle;

    pos[0] = actor->cur.pos.x;
    pos[1] = actor->cur.pos.y;
    pos[2] = actor->cur.pos.z;
    op = g_script_data.code + 2;
    angle = actor_facing_snap(op[2]);
    if (op[0] == 0) {
        func_0032DFF0(op[1], pos);
        func_0032D640(op[1], pos, angle);
    } else {
        func_0032DFF0(op[1], pos);
        func_0032D640(op[1], pos, angle);
    }
    g_script_data.pos += 3;
    return 1;
}

/* Saves actor_facing_quarter of actor op[0] (op[1] set), or jumps by comparing it with the saved one
 * (op[2..3] if different, op[4..5] if the same; absolute offsets plus 4 or 6). */
s32 script_op_actor_facing_changed(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 index = op[0];
    Actor *actor = &g_board_actors[index];

    if (op[1] != 0) {
        g_script_saved_quarter = actor_facing_quarter(actor, index);
        g_script_data.pos += 2;
        return 1;
    }
    u8 now = actor_facing_quarter(actor, index);

    if (g_script_saved_quarter != now) {
        g_script_data.pos = (s16)((op[3] << 8) | op[2]) + 4;
    } else {
        g_script_data.pos = (s16)((op[5] << 8) | op[4]) + 6;
    }
    return 1;
}

/* An empty handler: does nothing and moves on (returns 1). */
s32 script_op_nop_4155F0_44(void) {
    return 1;
}

#ifdef NON_MATCHING
/* Turns actor op[0] to the heading op[1..2] (degrees) over the time op[3..4] with the mode
 * op[5..8], keeping the other two angles of xform_get_angles. */
s32 script_op_actor_set_heading(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    Actor *actor = &g_board_actors[op[0]];
    u16 time = (op[4] << 8) | op[3];
    u32 mode = op[5] | (op[6] << 8) | (op[7] << 16) | (op[8] << 24);
    f32 *rot = xform_get_angles(actor);
    f32 v[4];

    v[0] = rot[0];
    v[1] = 3.141592f * (s16)((op[2] << 8) | op[1]) / 180.0f;
    v[2] = rot[2];
    v[3] = 1.0f;
    xform_turn_to_angles(actor, v, time, mode);
    g_script_data.pos += 9;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", script_op_actor_set_heading);
#endif

/* Calls func_0032E6C0 (op[0] 0xFF) or func_0032E6B0 on op[0]; both are stubs, so the opcode only
 * skips its operand. */
s32 script_op_4155F0_46(void) {
    u8 code = g_script_data.code[g_script_data.pos];

    if (code == 0xFF) {
        func_0032E6C0(code);
    } else {
        func_0032E6B0(code);
    }
    g_script_data.pos += 1;
    return 1;
}

/* An empty handler: skips its 3 operand bytes. */
s32 script_op_nop_4155F0_47(void) {
    g_script_data.pos += 3;
    return 1;
}

/* An empty handler: skips its 2 operand bytes. */
s32 script_op_nop_4155F0_48(void) {
    g_script_data.pos += 2;
    return 1;
}

/* An empty handler: waits for good (returns 0x80). */
s32 script_op_stall_4155F0_49(void) {
    return 0x80;
}

/* An empty handler: skips its 2 operand bytes. */
s32 script_op_nop_4155F0_50(void) {
    g_script_data.pos += 2;
    return 1;
}

/* An empty handler: skips its operand byte. */
s32 script_op_nop_4155F0_51(void) {
    g_script_data.pos += 1;
    return 1;
}

/* Jumps (absolute offset op[3..4], plus 3) when the owner of actor op[1] is op[2] (op[0] != 0)
 * or is not (op[0] == 0). */
s32 script_op_actor_jump_on_owner(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 index = actor_resolve_code(op[1], 0);
    Actor *actor = &g_board_actors[index];
    u8 jump = 0;

    if (op[2] == actor->info->owner) {
        if (op[0] != 0) {
            jump = 1;
        }
    } else if (op[0] == 0) {
        jump = 1;
    }
    if (jump) {
        g_script_data.pos = (s16)((op[4] << 8) | op[3]);
    }
    g_script_data.pos += 3;
    return 1;
}

/* An empty handler: skips its operand byte. */
s32 script_op_nop_4155F0_53(void) {
    g_script_data.pos += 1;
    return 1;
}

#ifdef NON_MATCHING
/* Fades actor op[0] (0xFF: the current one, g_current_actor) to op[1..2] percent. */
s32 script_op_actor_set_alpha_percent(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    Actor *actor;

    if (op[0] != 0xFF) {
        actor = &g_board_actors[op[0]];
    } else {
        actor = &g_board_actors[g_actor_selection.current];
    }
    if (actor->flags & 1) {
        actor_set_alpha(actor, (s16)((op[2] << 8) | op[1]) * 255 / 100, 0, 0);
    }
    g_script_data.pos += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", script_op_actor_set_alpha_percent);
#endif

/* Resolves actor code op[0] and drops the result: in effect it only skips its operand. */
s32 script_op_4155F0_55(void) {
    actor_resolve_code(g_script_data.code[g_script_data.pos], 0);
    g_script_data.pos += 1;
    return 1;
}

/* An empty handler: does nothing and moves on (returns 1). */
s32 script_op_nop_4155F0_56(void) {
    return 1;
}

/* Sets or clears flag 0x200 of actor op[1]. */
s32 script_op_4155F0_57(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    Actor *actor = &g_board_actors[op[1]];

    if (op[0] != 0) {
        actor->flags |= 0x200;
    } else {
        actor->flags &= ~0x200;
    }
    g_script_data.pos += 2;
    return 1;
}

/* An empty handler: waits for good (returns 0x80). */
s32 script_op_stall_4155F0_58(void) {
    return 0x80;
}

/* Sets the speed of actor op[0]'s stage entry and the entries chained to it to op[1..2] / 100
 * (entry_chain_set_speed). */
s32 script_op_actor_set_speed(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    Actor *actor = &g_board_actors[actor_resolve_code(op[0], 0)];

    if (actor->entry != 0xFFFF) {
        s32 handle = actor_stage_entry(actor);

        entry_chain_set_speed(handle, op[2], (s16)((op[2] << 8) | op[1]) / 100.0f);
    }
    g_script_data.pos += 3;
    return 1;
}

/* An empty handler: does nothing and moves on (returns 1). */
s32 script_op_nop_4155F0_60(void) {
    return 1;
}

/* An empty handler: does nothing and moves on (returns 1). */
s32 script_op_nop_4155F0_61(void) {
    return 1;
}

/* Calls the stub func_0032E430 on actor op[0]: in effect it only skips its operand. */
s32 script_op_4155F0_62(void) {
    func_0032E430(&g_board_actors[actor_resolve_code(g_script_data.code[g_script_data.pos], 0)]);
    g_script_data.pos += 1;
    return 1;
}

/* Jumps (absolute offset op[2..3], plus 4) when actor op[0]'s motion is done (op[0] != 0) or
 * still running (op[0] == 0). */
s32 script_op_actor_jump_on_idle(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    if (actor_is_idle(&g_board_actors[actor_resolve_code(op[0], 0)])) {
        if (op[0] != 0) {
            g_script_data.pos = (s16)((op[3] << 8) | op[2]) + 4;
        } else {
            g_script_data.pos += 4;
        }
    } else if (op[0] != 0) {
        g_script_data.pos += 4;
    } else {
        g_script_data.pos = (s16)((op[3] << 8) | op[2]) + 4;
    }
    return 1;
}

/* An empty handler: does nothing and moves on (returns 1). */
s32 script_op_nop_4155F0_64(void) {
    return 1;
}

/* Jumps (absolute offset op[3..4], plus 5) when the animation of actor op[0]'s model has
 * passed frame op[1..2]. */
s32 script_op_actor_jump_on_frame(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    f32 frame = (u16)((op[2] << 8) | op[1]);
    u8 index = op[0];
    Actor *actor = &g_board_actors[index];

    if (track_passing_frame(g_stage->entries[actor->entry]->track, index, frame)) {
        g_script_data.pos = (s16)((op[4] << 8) | op[3]) + 5;
    } else {
        g_script_data.pos += 5;
    }
    return 1;
}

/* Jumps (absolute offset op[2..3], plus 4) when actor op[0]'s card id is op[1]. */
s32 script_op_actor_jump_on_card(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 index = actor_resolve_code(op[0], 0);
    Actor *actor = &g_board_actors[index];

    if (op[1] == actor->info->id) {
        g_script_data.pos = (s16)((op[3] << 8) | op[2]);
    }
    g_script_data.pos += 4;
    return 1;
}

/* An empty handler: does nothing and moves on (returns 1). */
s32 script_op_nop_4155F0_67(void) {
    return 1;
}

/* An empty handler: does nothing and moves on (returns 1). */
s32 script_op_nop_4155F0_68(void) {
    return 1;
}

/* An empty handler: does nothing and moves on (returns 1). */
s32 script_op_nop_4155F0_69(void) {
    return 1;
}

/* An empty handler: does nothing and moves on (returns 1). */
s32 script_op_nop_4155F0_70(void) {
    return 1;
}

/* An empty handler: skips its 0x15 operand bytes. */
s32 script_op_nop_4155F0_71(void) {
    g_script_data.pos += 0x15;
    return 1;
}

/* Calls the stub func_0032DE10 on actor op[0] when it is in use: in effect it only skips its operand. */
s32 script_op_4155F0_72(void) {
    Actor *actor = &g_board_actors[g_script_data.code[g_script_data.pos]];

    if (!(actor->flags & 1)) {
        g_script_data.pos += 1;
        return 1;
    }
    func_0032DE10(actor, 0, 0, 1);
    g_script_data.pos += 1;
    return 1;
}

/* Shows (op[2] != 0) or hides part op[1] of the models of the actors op[0] names. */
s32 script_op_actors_show_part(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i;
    u8 part;
    u8 show;
    s32 code;

    code = op[0];
    part = op[1];
    show = op[2] ? 1 : 0;
    if (code == 0xFF) {
        i = 0;
    } else {
        i = actor_resolve_code(code, 0);
    }
    while (i >= 0) {
        Actor *actor = &g_board_actors[i];

        if ((actor->flags & 1) && !(actor->flags & 0x8000) && actor != NULL && (actor->flags & 1)) {
            if (show) {
                actor_show_part(g_stage->entries[actor->entry], part);
            } else {
                actor_hide_part(g_stage->entries[actor->entry], part);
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
    g_script_data.pos += 3;
    return 1;
}

/* An empty handler: does nothing and moves on (returns 1). */
s32 script_op_nop_4155F0_74(void) {
    return 1;
}

/* Turns actor op[0] to face actor op[1] along the axis of the larger of their x and z distances
 * (0, 90, -90 or 180 degrees), the shorter way round, keeping its other angles (xform_turn_to_angles). */
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", script_op_actor_face_actor);

#ifdef NON_MATCHING
/* Sets the owner of actors: op[0] 0 clears it (0xFFFF) and 1 sets it to op[2] on each actor op[1]
 * names; 2 moves every actor of owner op[1] to op[2] and 3 swaps the two (actor_change_owner). */
s32 script_op_actors_set_owner(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i;
    s32 mode;
    s32 owner;
    s32 code;

    mode = op[0];
    code = op[1];
    owner = op[2];
    if (mode < 2) {
        if (code == 0xFF) {
            i = 0;
        } else {
            i = actor_resolve_code(code, 0);
        }
        while (i >= 0) {
            Actor *actor = &g_board_actors[i];

            if ((actor->flags & 1) && !(actor->flags & 0x8000)) {
                switch (mode) {
                case 0:
                    actor->owner = 0xFFFF;
                    break;
                case 1:
                    actor->owner = owner;
                    break;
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
    } else {
        for (i = 0; i < 32; i++) {
            if (mode < 3 || owner != actor_change_owner(i, owner, code)) {
                actor_change_owner(i, code, owner);
            }
        }
    }
    g_script_data.pos += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2CF6A0", script_op_actors_set_owner);
#endif
