/* Event-script opcodes of the battle board: the last entries of jtbl_004243C0 (stage entries moved
 * to cells, the board timers), and four sub-opcode tables: scripted hits and their waits
 * (jtbl_00424590), the board's hit areas g_hit_areas (jtbl_00424610), the board camera
 * (jtbl_00424640) and the experience award after an attack (jtbl_00424660). It also holds the ray
 * probe g_ray_probe and the board cursor and marker stepping (board_cursor_pick_actor, board_marker_step). */
#include "common.h"
#include "game/random.h"
#include "game/script.h"
#include "game/flags.h"
#include "game/actor.h"
#include "game/stage.h"
#include "game/battle.h"
#include "game/shop.h"
#include <math.h>
#include <string.h>
#include "alchemy/igAABox.h"
#include "game/card.h"
#include "game/board.h"
#include "game/hitarea.h"
#include "game/scenegraph.h"

/* The ray probe state at g_ray_probe. */
typedef struct RayProbe {
    /* 0x00 */ char pad00[4];
    /* 0x04 */ u8 hit;
    /* 0x05 */ char pad05[3];
    /* 0x08 */ s32 unk08;
    /* 0x0C */ char pad0C[0x18];
    /* 0x24 */ igVec3f origin;
    /* 0x30 */ igVec3f direction;
    /* 0x3C */ f32 length;
    /* 0x40 */ igVec3f unit;
    /* 0x4C */ f32 unk4C;
} RayProbe;
extern "C" RayProbe *g_ray_probe;
extern "C" {
/* The 32 entries of g_hit_waits (bit 0 used, bit 1 done), followed by the u16 g_hit_waits_active. */
typedef struct HitWait {
    /* 0x0 */ u16 flags;
    /* 0x2 */ u8 id;   /* script_op_hit_waits_run: the attack's id less 0x12D */
    /* 0x3 */ u8 cellX; /* the field cell it waits on */
    /* 0x4 */ u8 cellZ;
    /* 0x5 */ char pad5[3];
    /* 0x8 */ u8 *code; /* where the script waits */
    /* 0xC */ s32 unkC;
} HitWait;
extern HitWait g_hit_waits[32];
extern u16 g_hit_waits_active;
}

/* Compiled as C++, so the func_XXXXXXXX names are declared extern "C" below (docs/game-engine.md,
 * "Event scripts"). */

/* The flag byte at g_hit_sides. */
typedef struct UnkPanelFlags {
    u8 bit0 : 1;
    u8 bit1 : 1;
} UnkPanelFlags;

extern "C" {

extern s32 (*jtbl_00424590[])(void);
extern s32 (*jtbl_00424610[])(void);
extern s32 (*jtbl_00424640[])(void);

extern UnkPanelFlags g_hit_sides;


/* The six angles script_op_target_turn walks through, in degrees. */
extern const AngleTable g_target_turn_angles;

void *__nw__FUi(u32 size);
void *__ct__9ActorBaseFv(UnkTempActor *actor);
s32 snd_channel_play_scaled(s32 a, s32 b, s32 c, f32 d);
IntList *__ct__7IntListFv(void *list);
IntList *__dt__7IntListFv(void *list, s32 flags);
void actor_set_card(UnkTempActor *actor, s32 id, s32 arg);
void *xform_get_angles(Pose *pose);
void xform_turn_to_angles(CamNode *cam, void *angles, s32 time, s32 mode);
f32 cam_set_distance(CamNode *cam, s32 time, s32 mode, f32 value);
u8 *msg_get(MsgTable *table, s32 group, s32 n, s32 *size);
void entry_show(StageEntry *entry, s32 on);
void camera_set_state(u8 mode, s32 arg);
void hit_area_delete(HitArea *item, s32 arg);
HitAreaList *hit_area_list_delete(HitAreaList *list, s32 arg);
void hit_area_list_add(HitAreaList *list, u8 a, u8 b, s32 c, u8 d, u8 e, u8 f, u8 g, s32 h, s32 i);
void hit_area_list_assign(HitAreaList *list, u8 a, u8 b, u8 *script);
s32 hit_area_list_find_next(HitAreaList *list, u8 a, s32 *out);
s32 hit_area_list_find_key(HitAreaList *list, u8 a, s32 *out);
s32 script_op_attack_test_setup(void);
s32 script_op_nop_4243C0_69(void); s32 script_op_nop_4243C0_70(void); s32 script_op_nop_4243C0_71(void); s32 script_op_4243C0_72(void);
s32 script_op_4243C0_73(void); s32 script_op_move_stage_id_along_line(void); s32 script_op_move_stage_id_random_cell(void); s32 script_op_card_effect_classify(void);
s32 script_op_card_effect_buff_regs(void); s32 script_op_board_timers_step(void); s32 script_op_nop_4243C0_79(void); s32 script_op_scripted_hit(void);
s32 script_op_hit_waits_clear(void); s32 script_op_hit_wait_add(void); s32 script_op_hit_waits_join(void); s32 script_op_hit_waits_run(void);
s32 script_op_hit_waits_mark(void); s32 script_op_hit_side_jump(void); s32 script_op_target_turn(void); s32 script_op_selected_hit(void);
s32 script_op_nop_424590_8(void); s32 script_op_nop_424590_9(void); s32 script_op_nop_424590_10(void); s32 script_op_nop_424590_11(void);
s32 script_op_nop_424590_12(void); s32 script_op_nop_424590_13(void); s32 script_op_nop_424590_14(void); s32 script_op_nop_424590_15(void);
s32 script_op_nop_424590_16(void); s32 script_op_nop_424590_17(void); s32 script_op_nop_424590_18(void); s32 script_op_nop_424590_19(void);
s32 script_op_nop_424590_20(void); s32 script_op_hit_area(void); s32 script_op_hit_areas_init(void); s32 script_op_hit_area_add(void);
s32 script_op_hit_area_actor_load_store(void); s32 script_op_hit_area_jump_value(void); s32 script_op_hit_area_mask_actors(void); s32 script_op_hit_area_assign(void);
s32 script_op_panel_call(void); s32 script_op_hit_area_delete(void); s32 script_op_hit_area_select(void); s32 script_op_hit_area_show_entry(void);
s32 script_op_hit_area_move_stage_id(void); void board_cursor_pick_actor(u8 mode, f32 t); s32 board_marker_step(void); s32 script_op_board_cam(void);
s32 script_op_board_cam_zoom(void); s32 script_op_cam_restore(void); s32 script_op_board_cam_forget(void); s32 script_op_board_cam_mode_save(void);
s32 script_op_board_cam_mode_restore(void); s32 geom_tri_push_sphere(void); s32 ray_probe_create(void);
s32 script_op_exp(void); s32 script_op_exp_award(void);
s32 script_op_exp_jump_if_none(void); s32 script_op_exp_jump_if_below_100(void); s32 script_op_exp_commit(void);

}

/* Script opcode with no effect: returns 1 (done). */
s32 script_op_nop_4243C0_69(void) {
    return 1;
}

/* Script opcode with no effect: returns 1 (done). */
s32 script_op_nop_4243C0_70(void) {
    return 1;
}

/* Script opcode with no effect: returns 1 (done). */
s32 script_op_nop_4243C0_71(void) {
    return 1;
}

/* Script opcode: register 0 gets 0x120 plus byte `id * 2 + 1` of message table 11 kind 2, for the
 * card of the current actor g_actor_selection.current (what the byte means is not known). */
s32 script_op_4243C0_72(void) {
    u8 *msg = msg_get(g_battle_mgr->msgs, 11, 2, 0);
    Actor *actor = &g_board_actors[g_actor_selection.current];
    g_script_data.regs[0].w = msg[actor->info->id * 2 + 1] + 0x120;
    return 1;
}

/* Script opcode: only fetches message table 11 kind 2 (msg_get) and drops it. */
s32 script_op_4243C0_73(void) {
    msg_get(g_battle_mgr->msgs, 11, 2, 0);
    return 1;
}

extern "C" {
extern u8 g_current_actor;
s32 stage_find_id(Stage *stage, s32 id, s32 start);
void *xform_move_to(Pose *pose, UnkActorVec4 *target, s32 time, s32 flags);
}

/* Script opcode: moves the stage entries with the id special_id_get(op[0..1]) (xform_move_to) to
 * the point op[2] / op[3] of the way along the line of cells with flag 0x80 (the line of a
 * direction-form effect, see board_mark_effect_direction) that starts at g_current_actor's cell,
 * at 1.25 times the height of the cell under that point; four operand bytes.
 * - It looks for flagged cells in the actor's row to the left, then to the right, then in its
 *   column towards z 0, then away from it, and takes the first direction with any.
 * - The line runs from the actor cell's edge on that side (1 or 9 units into the 10-unit cell,
 *   centred on the other axis) to the far edge of the farthest flagged cell in that direction;
 *   the scan does not stop at an unflagged cell. */
#ifdef NON_MATCHING
/* NonMatching: register allocation in the four scans and the point maths (382 words against 380); see docs/hard-functions.md */
extern "C" s32 script_op_move_stage_id_along_line(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 none = 1;
    Actor *actor = &g_board_actors[g_current_actor];
    u16 raw = op[0] | op[1] << 8;
    s8 x = actor->place.a.x / 10.0f;
    s8 z = actor->place.a.z / 10.0f;
    s8 i;
    f32 fromX;
    f32 fromZ;
    f32 toX;
    f32 toZ;
    u32 along;
    u32 total;
    f32 px;
    f32 py;
    f32 pz;
    u16 id;
    s32 n;

    if (x - 1 >= 0 && none) {
        for (i = x - 1; i >= 0; i--) {
            if (g_board->cells[i + z * g_board->grids[g_board->gridIndex]->w].flags & 0x80) {
                none = 0;
                fromX = x * 10 + 1;
                fromZ = z * 10 + 5;
                toX = i * 10 + 1;
                toZ = fromZ;
            }
        }
    }
    if (x + 1 < g_board->grids[g_board->gridIndex]->w && none) {
        for (i = x + 1; i < g_board->grids[g_board->gridIndex]->w; i++) {
            if (g_board->cells[i + z * g_board->grids[g_board->gridIndex]->w].flags & 0x80) {
                none = 0;
                fromX = x * 10 + 9;
                fromZ = z * 10 + 5;
                toX = i * 10 + 9;
                toZ = fromZ;
            }
        }
    }
    if (z - 1 >= 0 && none) {
        for (i = z - 1; i >= 0; i--) {
            if (g_board->cells[x + i * g_board->grids[g_board->gridIndex]->w].flags & 0x80) {
                none = 0;
                fromX = x * 10 + 5;
                fromZ = z * 10 + 1;
                toZ = i * 10 + 1;
                toX = fromX;
            }
        }
    }
    if (z + 1 < g_board->grids[g_board->gridIndex]->h && none) {
        for (i = z + 1; i < g_board->grids[g_board->gridIndex]->h; i++) {
            if (g_board->cells[x + i * g_board->grids[g_board->gridIndex]->w].flags & 0x80) {
                none = 0;
                fromX = x * 10 + 5;
                fromZ = z * 10 + 9;
                toZ = i * 10 + 9;
                toX = fromX;
            }
        }
    }
    along = op[2];
    total = op[3];
    px = fromX + along * (toX - fromX) / total;
    pz = fromZ + along * (toZ - fromZ) / total;
    py = 1.25f * g_board->cells[(s32)(pz / 10.0f) * g_board->grids[g_board->gridIndex]->w + (s32)(px / 10.0f)].height;
    id = special_id_get(raw);

    for (n = stage_find_id(g_stage, id, 0); n >= 0; n = stage_find_id(g_stage, id, n + 1)) {
        StageEntry *entry = g_stage->entries[n];
        UnkActorVec4 target;
        target.x = px;
        target.y = py;
        target.z = pz;
        target.w = 1.0f;
        xform_move_to(&entry->pose, &target, 0, 0);
    }
    g_script_data.pos += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", script_op_move_stage_id_along_line);
#endif

#ifdef NON_MATCHING
/* NonMatching: the cell height index (the game divides z by 10 before x, mult z by the width) and one loop scheduling swap; see docs/hard-functions.md */

/* Script opcode: picks one of the first 50 board cells with flag 0x40 (rand_n) and moves
 * every stage entry with the id special_id_get(op[0..1]) at once (xform_move_to) to its centre,
 * at 1.25 times its height. */
extern "C" s32 script_op_move_stage_id_random_cell(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u16 raw = op[0] | op[1] << 8;
    s32 count = 0;
    s32 xs[50];
    s32 ys[50];
    s8 x;
    s8 y;
    BoardCell *cell;
    s32 pick;
    f32 fx;
    f32 fz;
    f32 fy;
    u16 id;
    s32 i;

    board_effect_range_show(g_current_actor, 1);
    cell = g_board->cells;
    for (y = 0; y < g_board->grids[g_board->gridIndex]->h && count < 50; y++) {
        for (x = 0; x < g_board->grids[g_board->gridIndex]->w && count < 50; x++) {
            if (cell->flags & 0x40) {
                xs[count] = x;
                ys[count] = y;
                count++;
            }
            cell++;
        }
    }
    pick = rand_n(count);
    fx = xs[pick] * 10 + 5;
    fz = ys[pick] * 10 + 5;
    fy = 1.25f * g_board->cells[(s32)(fz / 10.0f) * g_board->grids[g_board->gridIndex]->w + (s32)(fx / 10.0f)].height;
    id = special_id_get(raw);

    for (i = stage_find_id(g_stage, id, 0); i >= 0; i = stage_find_id(g_stage, id, i + 1)) {
        StageEntry *entry = g_stage->entries[i];
        UnkActorVec4 target;
        target.x = fx;
        target.y = fy;
        target.z = fz;
        target.w = 1.0f;
        xform_move_to(&entry->pose, &target, 0, 0);
    }
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", script_op_move_stage_id_random_cell);
#endif

/* Two signed counts per entry of D_00423AC0, indexed by a card record's byte 7. */
typedef struct UnkCardPair {
    /* 0x0 */ s16 a;
    /* 0x2 */ s16 b;
} UnkCardPair;

extern "C" {
extern UnkCardPair D_00423AC0[];
}

/* Script opcode without operands, returns 1: classifies the card effect of actor 0xFE (its CardForm
 * record, card 0x115 mapped to 0x136 + 4 * element + tier) into register 0 (D_0048FDB4) and game
 * flag 0x4D1. Also resolves actor 0xFB and drops the result.
 * - Variant (type) 7, a timed effect: the flag is set and 0x152 given first; sub-kinds 2, 4 and 8
 *   clear it and give 0x153, and kind 5 does so only when neither of its two D_00423AC0 counts is
 *   above 0. These follow actor_effect_apply's kinds: the flag is set for the effects that help
 *   the target (stats added, the cost 0x140 lowered by kind 9) and cleared for those that hurt
 *   it (stats taken, the cost raised by kind 8).
 * - Variant 6: sub-kinds 1, 4, 5, 8 and 9 set the flag and give 0x160 + the highest bit of the
 *   record's mask; 2, 3, 6 and 7 clear it and give 0x168 + that bit.
 * - Any other variant gives 0x150 and leaves the flag. */
s32 script_op_card_effect_classify(void) {
    Actor *actor = &g_board_actors[actor_resolve_code(0xFE, 0)];
    u8 type;
    u16 sub;
    u16 pair;
    CardForm *form;
    u8 mask;
    s32 bit;

    actor_resolve_code(0xFB, 0);
    type = D_0041AB90[Actor_cardId(actor)].type;
    sub = D_0041AB90[Actor_cardId(actor)].sub;
    form = &D_0041AB90[Actor_cardId(actor)];
    pair = form->unk07;
    form = &D_0041AB90[Actor_cardId(actor)];
    mask = form->mask;
    D_0048FDB4.items[0].w = 0x150;
    if (type != 1 && type != 2 && type != 3) {
        if (type == 7) {
            flag_set(0x4D1);
            D_0048FDB4.items[0].w = 0x152;
            switch (sub) {
            case 1:
            case 3:
            case 9:
                flag_set(0x4D1);
                D_0048FDB4.items[0].w = 0x152;
                break;
            case 2:
            case 4:
            case 8:
                flag_clear(0x4D1);
                D_0048FDB4.items[0].w = 0x153;
                break;
            case 5:
                if (D_00423AC0[pair].a > 0 || D_00423AC0[pair].b > 0) {
                    flag_set(0x4D1);
                    D_0048FDB4.items[0].w = 0x152;
                } else {
                    flag_clear(0x4D1);
                    D_0048FDB4.items[0].w = 0x153;
                }
                break;
            }
            if (sub & 0x40) {
                flag_set(0x4D1);
                D_0048FDB4.items[0].w = 0x152;
            }
            if (sub & 0x20) {
                flag_set(0x4D1);
                D_0048FDB4.items[0].w = 0x152;
            }
        } else if (type == 6) {
            switch (sub) {
            case 1:
            case 4:
            case 5:
            case 8:
            case 9:
                flag_set(0x4D1);
                D_0048FDB4.items[0].w = 0x160;
                for (bit = 0; bit < 8; bit++) {
                    if (mask & (1 << bit)) {
                        D_0048FDB4.items[0].w = bit + 0x160;
                    }
                }
                break;
            case 2:
            case 3:
            case 6:
            case 7:
                flag_clear(0x4D1);
                D_0048FDB4.items[0].w = 0x168;
                for (bit = 0; bit < 8; bit++) {
                    if (mask & (1 << bit)) {
                        D_0048FDB4.items[0].w = bit + 0x168;
                    }
                }
                break;
            }
        }
    }
    return 1;
}

#ifdef NON_MATCHING
/* Script opcode: sets registers 0-2 to 0x83, 0x11 or 0x12, 0 by whether the card effect of actor
 * 0xFE (its D_0041AB90 type and sub-type) helps or hurts its target; returns 1. Also resolves
 * actor 0xFB and drops the result. Register 1 is set only for types 6 and 7 and keeps its old
 * value for the other types.
 * - Type 7, the timed effect script_op_card_effect_result starts with the sub-type as the kind
 *   actor_effect_apply reads: 0x11 for kinds 1 and 3 (add to 0x142/0x14A or 0x144/0x148/0x14C)
 *   and 9 (lowers the cost 0x140), 0x12 for 2 and 4 (take from those stats) and 8 (raises the
 *   cost), and for kind 5 0x11 when either count of its D_00423AC0 pair (record byte 0x07) is
 *   positive, else 0x12. Sub-type bit 0x20 or 0x40 always gives 0x11.
 * - Type 6: 0x11 for sub-types 1, 4, 5, 8 and 9, 0x12 for 2, 3, 6 and 7 (what these do is not
 *   read). script_op_card_effect_classify splits the effects the same way into flag 0x4D1. */
s32 script_op_card_effect_buff_regs(void) {
    Actor *actor = &g_board_actors[actor_resolve_code(0xFE, 0)];
    u8 type;
    u16 sub;
    u16 pair;
    CardForm *form;

    actor_resolve_code(0xFB, 0);
    type = D_0041AB90[Actor_cardId(actor)].type;
    sub = D_0041AB90[Actor_cardId(actor)].sub;
    form = &D_0041AB90[Actor_cardId(actor)];
    pair = form->unk07;
    g_script_data.regs[0].w = 0x83;
    g_script_data.regs[2].w = 0;
    if (type != 1 && type != 2 && type != 3) {
        if (type == 7) {
            g_script_data.regs[1].w = 0x11;
            switch (sub) {
            case 1:
            case 3:
            case 9:
                g_script_data.regs[1].w = 0x11;
                break;
            case 2:
            case 4:
            case 8:
                g_script_data.regs[1].w = 0x12;
                break;
            case 5:
                if (D_00423AC0[pair].a > 0 || D_00423AC0[pair].b > 0) {
                    g_script_data.regs[1].w = 0x11;
                } else {
                    g_script_data.regs[1].w = 0x12;
                }
                break;
            }
            if (sub & 0x40) {
                g_script_data.regs[1].w = 0x11;
            }
            if (sub & 0x20) {
                g_script_data.regs[1].w = 0x11;
            }
        } else if (type == 6) {
            switch (sub) {
            case 1:
            case 4:
            case 5:
            case 8:
            case 9:
                g_script_data.regs[1].w = 0x11;
                break;
            case 2:
            case 3:
            case 6:
            case 7:
                g_script_data.regs[1].w = 0x12;
                break;
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", script_op_card_effect_buff_regs);
#endif

extern "C" {
extern s8 g_cell_bonus[][8];
extern s32 g_board_timer_scan;
void board_timer_step(Board *board, BoardTimer *timer);
}
/* Script opcode on the board's timers: with op[0] clear, clears g_cell_bonus and g_side_bonus and
 * counts every used timer down by one (calling board_timer_step while it is above 1), then starts the
 * scan at -1; else steps the scan: a used timer at zero hands its value to register 0 and is freed
 * (pos += 3), any other one waits (0), and past the last the script jumps to op[1..2] + 3. */
extern "C" s32 script_op_board_timers_step(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i;

    if (op[0] == 0) {
        memset(g_cell_bonus, 0, 0xC80);
        memset(g_side_bonus, 0, 8);
        for (i = 0; i < 0x80; i++) {
            if (g_board->timers[i].used && g_board->timers[i].count > 0) {
                if (g_board->timers[i].count > 1) {
                    board_timer_step(g_board, &g_board->timers[i]);
                }
                g_board->timers[i].count--;
            }
        }
        g_board_timer_scan = -1;
        g_script_data.pos += 1;
        return 1;
    }
    g_board_timer_scan++;
    if (g_board_timer_scan <= 0x7F) {
        if (g_board->timers[g_board_timer_scan].used && g_board->timers[g_board_timer_scan].count == 0) {
            g_script_data.regs[0].w = g_board->timers[g_board_timer_scan].record;
            g_board->timers[g_board_timer_scan].used = 0;
            g_script_data.pos += 3;
            return 1;
        }
        return 0;
    }
    g_script_data.pos = (s16)(op[2] << 8 | op[1]);
    g_script_data.pos += 3;
    return 1;
}

/* Script opcode with no effect: returns 1 (done). */
s32 script_op_nop_4243C0_79(void) {
    return 1;
}

/* Script opcode: runs the scripted-hit handler jtbl_00424590[g_script_subop] and returns its result. */
s32 script_op_scripted_hit(void) {
    return jtbl_00424590[g_script_data.args[0]]();
}

#ifdef NON_MATCHING
/* Script opcode: clears the 32 wait entries and both panel flags. */
s32 script_op_hit_waits_clear(void) {
    s32 i;

    for (i = 0; i < 32; i++) {
        g_hit_waits[i].flags = 0;
        g_hit_waits[i].unkC = 0;
    }
    g_hit_sides.bit0 = 0;
    g_hit_sides.bit1 = 0;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", script_op_hit_waits_clear);
#endif

/* Script opcode: takes the first free wait entry and points it at the s16 operand's offset
 * from the operand. */
s32 script_op_hit_wait_add(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    HitWait *e = g_hit_waits;
    u8 i;

    for (i = 0; i < 32; i++, e++) {
        if (!(e->flags & 1)) {
            e->flags |= 1;
            e->code = op + (s16)((op[1] << 8) | op[0]);
            break;
        }
    }
    g_hit_waits_active |= 1;
    g_script_data.pos += 2;
    return 1;
}

/* Script opcode: waits (0x80) while a used wait entry is not done (bit 1); then clears g_hit_waits_active
 * and returns 0x81. */
s32 script_op_hit_waits_join(void) {
    HitWait *e = g_hit_waits;
    s32 i;
    for (i = 0; i < 32; i++, e++) {
        if (e->flags & 1) {
            if (!(e->flags & 2)) {
                return 0x80;
            }
        }
    }
    g_hit_waits_active = 0;
    return 0x81;
}

/* Script opcode: the scripted hit for the wait entries. Each used entry not yet handled (bit 3,
 * set here) looks for the active actor standing on its field cell and runs the attack with the
 * stack actor of id `entry id + 0x12D`; the first hit becomes the current actor. The cells are
 * compared as u8 on both sides (the game masks each operand at the compare). */
s32 script_op_hit_waits_run(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    HitWait *e = g_hit_waits;
    UnkTempActor temp;
    s32 i;

    __ct__9ActorBaseFv(&temp);
    __ct__7IntListFv(temp.list);
    temp.info = &temp.infoData;
    for (i = 0; i < 32; i++, e++) {
        if ((e->flags & 1) && !(e->flags & 8)) {
            s32 j;
            Actor *actor;
            u16 id;
            s32 cellX;
            s32 cellZ;

            e->flags |= 8;
            cellX = e->cellX;
            cellZ = e->cellZ;
            id = e->id;
            actor = g_board_actors;
            for (j = 0; j < 32; j++, actor++) {
                if (actor->flags & 1) {
                    s32 z = (u8)(actor->cur.pos.z / 10.0f);
                    if ((u8)cellX == (u8)(u32)(actor->cur.pos.x / 10.0f) && (u8)cellZ == (u8)z) {
                        actor_set_card(&temp, id + 0x12D, 1);
                        temp.pos.x = actor->cur.pos.x;
                        temp.pos.y = actor->cur.pos.y;
                        temp.pos.z = actor->cur.pos.z;
                        temp.pos.w = actor->cur.pos.w;
                        temp.info->level = 1;
                        battle_attack_calc(&g_attack.attackerState, (Actor *)&temp, actor, 0, 0);
                        if (g_attack.attackerState.damage > 0) {
                            g_attack.target = actor;
                            g_actor_selection.current = j;
                            g_actor_selection.selected = j;
                            g_board_marker.selectedActor = j;
                            if (actor->info->owner == 0) {
                                g_hit_sides.bit0 = 1;
                            } else {
                                g_hit_sides.bit1 = 1;
                            }
                            g_script_data.pos += 2;
                            __dt__7IntListFv(temp.list, -1);
                            return 1;
                        }
                    }
                }
            }
        }
    }
    g_script_data.pos += (s16)((op[1] << 8) | op[0]);
    __dt__7IntListFv(temp.list, -1);
    return 1;
}

#ifdef NON_MATCHING
/* Script opcode: marks wait entries for the actors whose element bit (1 << actor->element) is in op[1] standing on a
 * board cell whose id is op[2..3]: each such actor takes the next free entry (from where the last
 * one left off), with its cell and the attack id op[0]; then sets bit 0 of g_hit_waits_active. */
s32 script_op_hit_waits_mark(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 cell;
    u8 id;
    u8 mask;
    HitWait *e;
    Actor *actor;
    u8 i;
    s32 x;
    s32 z;

    e = g_hit_waits;
    actor = g_board_actors;
    mask = op[1];
    id = op[0];
    cell = (u16)((op[3] << 8) | op[2]);
    for (i = 0; i < 32; i++, actor++) {
        if (actor->flags & 1) {
            if (mask & (1 << actor->element)) {
                x = (u8)(actor->cur.pos.x / 10.0f);
                z = (u8)(actor->cur.pos.z / 10.0f);

                if ((u16)cell == g_board->cells[(u8)x + z * g_board->grids[g_board->gridIndex]->w].id) {
                    u8 j;

                    for (j = 0; j < 32; j++, e++) {
                        if (!(e->flags & 1)) {
                            e->flags |= 1;
                            e->flags |= 2;
                            e->flags |= 4;
                            e->cellX = x;
                            e->cellZ = z;
                            e->id = id;
                            break;
                        }
                    }
                }
            }
        }
    }
    g_hit_waits_active |= 1;
    g_script_data.pos += 4;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", script_op_hit_waits_mark);
#endif

/* Script opcode: jumps by the s16 operand op[0..1] and returns 0x81 when the side bit op[2] of
 * g_hit_sides is set (2: both sides); else skips its 3 operand bytes. */
s32 script_op_hit_side_jump(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 which = op[2];
    if (which == 0) {
        if (g_hit_sides.bit0) {
            g_script_data.pos += (s16)((op[1] << 8) | op[0]);
            return 0x81;
        }
    } else if (which == 1) {
        if (g_hit_sides.bit1) {
            g_script_data.pos += (s16)((op[1] << 8) | op[0]);
            return 0x81;
        }
    } else if (which == 2) {
        if (g_hit_sides.bit0 && g_hit_sides.bit1) {
            g_script_data.pos += (s16)((op[1] << 8) | op[0]);
            return 0x81;
        }
    }
    g_script_data.pos += 3;
    return 1;
}

/* Script opcode: turns g_attack.target to g_target_turn_angles[g_script_subop] degrees about z (xform_turn_to_angles),
 * one step a call; waits (0x80) until step 5, then returns 1. */
s32 script_op_target_turn(void) {
    AngleTable table = g_target_turn_angles;
    Actor *actor = g_attack.target;
    igVec4f *src = (igVec4f *)xform_get_angles((Pose *)actor);
    igVec4f rot;
    s32 index = g_script_data.step;
    f32 y = src->y;
    f32 x = src->x;
    rot.x = x;
    rot.y = y;
    rot.z = (3.141592f * table.values[index]) / 180.0f;
    rot.w = 1.0f;
    xform_turn_to_angles((CamNode *)actor, &rot, 0, 0);
    if (g_script_data.step == 5) {
        return 1;
    }
    g_script_data.step += 1;
    return 0x80;
}

/* Script opcode: hits the selected actor g_actor_selection.selected with a stack actor of card id
 * op[0] + 0x12D (level 1, at the target's position); on damage it becomes the target and current actor. */
s32 script_op_selected_hit(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    UnkTempActor temp;
    Actor *target;
    __ct__9ActorBaseFv(&temp);
    __ct__7IntListFv(temp.list);
    temp.info = &temp.infoData;
    target = &g_board_actors[g_actor_selection.selected];
    actor_set_card(&temp, *op + 0x12D, 1);
    temp.pos.x = target->cur.pos.x;
    temp.pos.y = target->cur.pos.y;
    temp.pos.z = target->cur.pos.z;
    temp.pos.w = target->cur.pos.w;
    temp.info->level = 1;
    battle_attack_calc(&g_attack.attackerState, (Actor *)&temp, target, 0, 0);
    if (g_attack.attackerState.damage > 0) {
        g_attack.target = target;
        g_actor_selection.current = g_actor_selection.selected;
        g_board_marker.selectedActor = g_actor_selection.selected;
    }
    g_script_data.pos += 1;
    __dt__7IntListFv(temp.list, -1);
    return 1;
}

s32 script_op_nop_424590_8(void) {
    return 1;
}

s32 script_op_nop_424590_9(void) {
    return 1;
}

s32 script_op_nop_424590_10(void) {
    return 1;
}

s32 script_op_nop_424590_11(void) {
    return 1;
}

s32 script_op_nop_424590_12(void) {
    return 1;
}

s32 script_op_nop_424590_13(void) {
    return 1;
}

s32 script_op_nop_424590_14(void) {
    return 1;
}

s32 script_op_nop_424590_15(void) {
    return 1;
}

s32 script_op_nop_424590_16(void) {
    return 1;
}

s32 script_op_nop_424590_17(void) {
    return 1;
}

s32 script_op_nop_424590_18(void) {
    return 1;
}

s32 script_op_nop_424590_19(void) {
    return 1;
}

s32 script_op_nop_424590_20(void) {
    return 1;
}

/* Script opcode: runs the hit-area handler jtbl_00424610[g_script_subop] and returns its result. */
s32 script_op_hit_area(void) {
    return jtbl_00424610[g_script_data.args[0]]();
}

/* Script opcode: op[0] set creates the area list g_hit_areas (0x108 bytes, hit_area_list_clear); op[0]
 * clear calls hit_area_list_delete(list, 1) on it instead. */
s32 script_op_hit_areas_init(void) {
    if (g_script_data.code[g_script_data.pos] != 0) {
        HitAreaList *list = (HitAreaList *)__nw__FUi(0x108);
        if (list != NULL) {
            list = hit_area_list_clear(list);
        }
        g_hit_areas = list;
    } else {
        hit_area_list_delete(g_hit_areas, 1);
    }
    g_script_data.pos += 1;
    return 1;
}

/* Script opcode: passes the list g_hit_areas and ten operands (two 16-bit) to hit_area_list_add, which
 * is likely the area adder; 11 operand bytes. */
s32 script_op_hit_area_add(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    hit_area_list_add(g_hit_areas, op[0], op[1], (u16)((op[3] << 8) | op[2]), op[6], op[7], op[8], op[9], (u16)((op[5] << 8) | op[4]), op[10]);
    g_script_data.pos += 11;
    return 1;
}

/* The stage entry behind a board index. */
static inline StageEntry *UnkPanelList_entry(s32 index) {
    s32 id = g_board->entrySlots[index];
    return id < 0 ? NULL : g_stage->entries[id];
}

/* Script opcode: calls hit_area_load_actor (op[0] set) or hit_area_store_actor (clear) on the current area. */
s32 script_op_hit_area_actor_load_store(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    if (g_hit_areas != NULL) {
        HitArea *item = g_hit_areas->items[g_hit_areas->current];
        if (item != NULL) {
            if (*op != 0) {
                hit_area_load_actor(item);
            } else {
                hit_area_store_actor(item);
            }
        }
    }
    g_script_data.pos += 1;
    return 1;
}

#ifdef NON_MATCHING
/* Script opcode: jumps to op[3..4] + 5 when the current area's value equals op[1..2] (op[0] 0), or
 * its percentage of maxValue is below (1) or above (2) it; else skips 5 bytes. */
s32 script_op_hit_area_jump_value(void) {
    s32 hit = 0;
    u8 *op = g_script_data.code + g_script_data.pos;
    HitArea *item = g_hit_areas->items[g_hit_areas->current];
    u16 value = (op[2] << 8) | op[1];
    if (item != NULL) {
        switch (op[0]) {
        case 0:
            if (item->value == value) {
                hit = 1;
            }
            break;
        case 1:
            if ((item->value * 100) / item->maxValue < value) {
                hit = 1;
            }
            break;
        case 2:
            if ((item->value * 100) / item->maxValue > value) {
                hit = 1;
            }
            break;
        }
    }
    if (hit) {
        g_script_data.pos = (u16)((op[4] << 8) | op[3]);
        g_script_data.pos += 5;
    } else {
        g_script_data.pos += 5;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", script_op_hit_area_jump_value);
#endif

#ifdef NON_MATCHING
/* Script opcode: marks the current area grown by op[0] cells, clamped to the board, in
 * g_actor_set.mask (actor_mask_rect). */
s32 script_op_hit_area_mask_actors(void) {
    HitArea *item = g_hit_areas->items[g_hit_areas->current];
    s32 grow = g_script_data.code[g_script_data.pos];
    BoardGrid *size;
    s32 x0 = item->left - grow;
    s32 y0;
    s32 x1;
    s32 y1;
    if (x0 < 0) {
        x0 = 0;
    }
    y0 = item->top - grow;
    if (y0 < 0) {
        y0 = 0;
    }
    x1 = item->right + grow;
    size = g_board->grids[g_board->gridIndex];
    if (x1 >= size->w) {
        x1 = size->w - 1;
    }
    y1 = item->bottom + grow;
    if (y1 >= size->h) {
        y1 = size->h - 1;
    }
    actor_mask_rect(&g_actor_set.mask, (u8)x0, (u8)y0, (u8)(x1 - x0 + 1), (u8)(y1 - y0 + 1), 1);
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", script_op_hit_area_mask_actors);
#endif

/* Script opcode: passes op[0], op[1] and the script at op + 2 + the 32-bit offset op[2..5] to
 * hit_area_list_assign on g_hit_areas; 6 operand bytes. */
s32 script_op_hit_area_assign(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    hit_area_list_assign(g_hit_areas, op[0], op[1], op + ((op[5] << 24) | (op[4] << 16) | (op[3] << 8) | op[2]) + 2);
    g_script_data.pos += 6;
    return 1;
}

/* Script opcode: runs the current area's script as a subroutine (pushes the position on
 * g_script_data.stack). */
s32 script_op_panel_call(void) {
    HitArea *item = g_hit_areas->items[g_hit_areas->current];
    if (item != NULL) {
        if (item->script != NULL) {
            g_script_data.stack[g_script_data.depth++] = g_script_data.code + g_script_data.pos;
            g_script_data.code = item->script;
            g_script_data.pos = 0;
        }
    }
    return 1;
}

#ifdef NON_MATCHING
/* Script opcode: deletes the current area (hit_area_delete) and clears its slot; with op[0] set it
 * first calls entry_show(entry, 0) on the area's stage entry. */
s32 script_op_hit_area_delete(void) {
    HitArea **slot;
    if (g_script_data.code[g_script_data.pos] != 0) {
        entry_show(UnkPanelList_entry(g_hit_areas->items[g_hit_areas->current]->entrySlot), 0);
        slot = &g_hit_areas->items[g_hit_areas->current];
        if (*slot != NULL) {
            hit_area_delete(*slot, 1);
            *slot = NULL;
        }
    } else {
        slot = &g_hit_areas->items[g_hit_areas->current];
        if (*slot != NULL) {
            hit_area_delete(*slot, 1);
            *slot = NULL;
        }
    }
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", script_op_hit_area_delete);
#endif

/* Script opcode: sets the list's current area from hit_area_list_find_next (op[0] 0) or hit_area_list_find_key (1) for
 * op[1], or to op[1] itself (2). Does not advance g_script_pos. */
s32 script_op_hit_area_select(void) {
    s32 out;
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 arg = op[1];
    switch (op[0]) {
    case 0:
        if (hit_area_list_find_next(g_hit_areas, arg, &out)) {
            g_hit_areas->current = out;
        }
        break;
    case 1:
        if (hit_area_list_find_key(g_hit_areas, arg, &out)) {
            g_hit_areas->current = out;
        }
        break;
    case 2:
        g_hit_areas->current = arg;
        break;
    }
    return 1;
}

#ifdef NON_MATCHING
/* Script opcode: shows the stage entry of the current hit area (g_hit_areas) and the entries
 * chained after it when op[0] is set, else hides them (entry_show 1 or 0); returns 1. */
s32 script_op_hit_area_show_entry(void) {
    HitArea *item = g_hit_areas->items[g_hit_areas->current];
    if (g_script_data.code[g_script_data.pos] != 0) {
        entry_show(UnkPanelList_entry(item->entrySlot), 1);
    } else {
        entry_show(UnkPanelList_entry(item->entrySlot), 0);
    }
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", script_op_hit_area_show_entry);
#endif

extern "C" {
s32 stage_find_id(Stage *stage, s32 id, s32 start);
void *xform_move_to(Pose *pose, UnkActorVec4 *target, s32 time, s32 flags);
}
/* Script opcode: moves every stage entry with the id special_id_get(op[0..1]) at once
 * (xform_move_to) to the centre of the current panel item's area (5 units a cell). */
extern "C" s32 script_op_hit_area_move_stage_id(void) {
    s32 i;
    u8 *op = g_script_data.code + g_script_data.pos;
    u16 raw = op[0] | op[1] << 8;
    HitArea *item = g_hit_areas->items[g_hit_areas->current];
    f32 x = (item->left + item->right) * 10 / 2;
    f32 z = (item->top + item->bottom) * 10 / 2;
    u16 id = special_id_get(raw);

    for (i = stage_find_id(g_stage, id, 0); i >= 0; i = stage_find_id(g_stage, id, i + 1)) {
        StageEntry *entry = g_stage->entries[i];
        UnkActorVec4 target;
        target.x = x;
        target.y = 0.0f;
        target.z = z;
        target.w = 1.0f;
        xform_move_to(&entry->pose, &target, 0, 0);
    }
    g_script_data.pos += 2;
    return 1;
}

typedef struct UnkCursorPad {
    /* 0x000 */ char pad000[0x100];
    /* 0x100 */ u16 held;
} UnkCursorPad;
extern "C" {
extern UnkCursorPad *g_pad;
extern Flags8 D_00505221;
extern Flags8 D_00505222;
}

/* Board cursor actor pick (script_op_board_cursor): bit 0 of D_00505222 is set only for
 * mode 0 with g_board flag 4 clear, bit 3 of D_00505221 clear, t <= 0, camera mode not 0xD and none of
 * pad buttons 0x5CF1 held. Unless t > 0, camera mode 0xD or buttons 0xCF1 held, it looks for the first of
 * board actors 0-26 that is live (flags 1 and 2) on the cursor cell g_board_marker.cell (position / 10);
 * a hit sets D_00505221 bit 3 (mode 0; mode 1 also D_00505222 bit 4), g_board_marker.selectedActor and
 * clears D_00505222 bit 0. No hit (or the early exit) clears D_00505221 bit 3. */
#ifdef NON_MATCHING
void board_cursor_pick_actor(u8 mode, f32 t) {
    s32 i;
    Actor *actor;

    if (mode != 0 || (g_board->flags & 4) || D_00505221.bit3 == 1 || t > 0.0f || g_board->cameraMode == 0xD ||
        (g_pad->held & 0x5CF1)) {
        D_00505222.bit0 = 0;
    } else {
        D_00505222.bit0 = 1;
    }
    if (t > 0.0f || g_board->cameraMode == 0xD || (g_pad->held & 0xCF1)) {
        D_00505221.bit3 = 0;
        return;
    }
    actor = g_board_actors;
    for (i = 0; i < 27; i++) {
        if ((actor->flags & 1) && (actor->flags & 2) && g_board_marker.cell.x == (u8)actor->cur.pos.x / 10 &&
            g_board_marker.cell.z == (u8)actor->cur.pos.z / 10) {
            if (mode == 0) {
                D_00505221.bit3 = 1;
            } else if (mode == 1) {
                D_00505222.bit4 = 1;
                D_00505221.bit3 = 1;
            }
            g_board_marker.selectedActor = i;
            D_00505222.bit0 = 0;
            break;
        }
        actor++;
    }
    if (i == 27) {
        D_00505221.bit3 = 0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", board_cursor_pick_actor);
#endif

/* Steps the board marker (asm only; docs/game-engine.md 3.15 has the reading). */
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", board_marker_step);

/* Script opcode: runs the board-camera handler jtbl_00424640[g_script_subop] and returns its result. */
s32 script_op_board_cam(void) {
    return jtbl_00424640[g_script_data.args[0]]();
}

/* Script opcode: in board camera modes 11 and 12 saves the camera (cam_pose_copy), tilts it by
 * 10 degrees and moves it to distance 120 or 170 over 30 frames, plays sound 10 and sets bit 0x10
 * of g_board_marker.flags; nothing when that bit is already set. */
s32 script_op_board_cam_zoom(void) {
    igVec4f *src;
    igVec4f rot;
    if (g_board_marker.flags & 0x10) {
        return 1;
    }
    cam_pose_copy(&g_camera->saved, &g_camera->cur);
    switch (g_board->cameraMode) {
    case 11:
        src = (igVec4f *)xform_get_angles((Pose *)g_camera);
        rot.x = src->x;
        rot.y = src->y;
        rot.z = src->z;
        rot.w = src->w;
        rot.x += 0.17453289f;
        if (rot.y < -1.570796f) {
            rot.y = -3.141592f;
        } else if (!(rot.y <= 1.570796f)) {
            rot.y = 3.141592f;
        } else {
            rot.y = 0.0f;
        }
        xform_turn_to_angles(g_camera, &rot, 30, 0);
        cam_set_distance(g_camera, 30, 0, 120.0f);
        camera_set_state(g_board->cameraMode, 0);
        snd_channel_play_scaled(10, 0x40, 0, 120.0f);
        g_board_marker.flags |= 0x10;
        break;
    case 12:
        src = (igVec4f *)xform_get_angles((Pose *)g_camera);
        rot.x = src->x;
        rot.y = src->y;
        rot.z = src->z;
        rot.w = src->w;
        rot.x += 0.17453289f;
        if (rot.y < -1.570796f) {
            rot.y = -3.141592f;
        } else if (!(rot.y <= 1.570796f)) {
            rot.y = 3.141592f;
        } else {
            rot.y = 0.0f;
        }
        xform_turn_to_angles(g_camera, &rot, 30, 0);
        cam_set_distance(g_camera, 30, 0, 170.0f);
        camera_set_state(g_board->cameraMode, 0);
        snd_channel_play_scaled(10, 0x40, 0, 120.0f);
        g_board_marker.flags |= 0x10;
        break;
    case 13:
        break;
    }
    return 1;
}

/* Script opcode: when bit 0x10 of g_board_marker.flags is set, moves the camera back to the saved
 * pose and distance over 12 frames and clears the bit. */
s32 script_op_cam_restore(void) {
    if (!(g_board_marker.flags & 0x10)) {
        return 1;
    }
    switch (g_board->cameraMode) {
    case 11:
    case 23:
        xform_turn_to_angles(g_camera, xform_get_angles(&g_camera->saved.pose), 12, 0);
        cam_set_distance(g_camera, 12, 0, g_camera->saved.distance);
        g_board_marker.flags &= 0xEF;
        break;
    case 12:
    case 24:
        xform_turn_to_angles(g_camera, xform_get_angles(&g_camera->saved.pose), 12, 0);
        cam_set_distance(g_camera, 12, 0, g_camera->saved.distance);
        g_board_marker.flags &= 0xEF;
        break;
    case 13:
        break;
    }
    return 1;
}

/* Script opcode: clears bit 0x10 of g_board_marker.flags, so script_op_cam_restore does nothing. */
s32 script_op_board_cam_forget(void) {
    g_board_marker.flags &= 0xEF;
    return 1;
}

/* Script opcode: saves the board camera mode (0x45) in g_board 0x47. */
s32 script_op_board_cam_mode_save(void) {
    g_board->savedCameraMode = g_board->cameraMode;
    return 1;
}

/* Script opcode: sets the board camera mode back from g_board 0x47 (camera_set_state). */
s32 script_op_board_cam_mode_restore(void) {
    u8 mode = g_board->savedCameraMode;
    g_board->cameraMode = mode;
    camera_set_state(mode, 0);
    return 1;
}

/* Pushes a sphere of radius `radius` at `pos` (moved there from `prev`) out of a triangle (three
 * vec4 corners at `tri`) and returns -1 (out of reach), 0 (contact point outside the triangle) or
 * 1 (pushed); ray_probe_test_geometry calls it for igGeometry triangles.
 * It takes the unit normal of the triangle (func_001DC880, a cross product), the signed distance of
 * `pos` from its plane (vec3_plane_distance) and the move's crossing time t (geom_sphere_plane_time with
 * radius - 0.2); it returns -1 when the distance is at least `radius` and t is not in 0..1.
 * The contact point is `pos` dropped onto the plane, or with `swept` set and t in 0..1 the point
 * at t on the move from `prev` dropped onto it; three edge tests (cross products against the
 * normal) decide whether it lies inside the triangle.
 * Inside, `pos` becomes the contact point plus (radius + 0.05) along the normal, keeping its own y. */
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", geom_tri_push_sphere);

/* Creates the 0xB0-byte ray probe game_init stores in g_ray_probe, with its igRay, igAABox,
 * igIntersectTraversal and igProbe (asm only). */
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", ray_probe_create);

/* Tests the ray probe g_ray_probe against the triangles of one igGeometry node, with the world
 * matrix at ctx 0x0C (the first argument is not read); returns 0. func_003B0DD0 calls it.
 * The test is a swept sphere: a sphere of the probe's radius (float 0x4C) moving along the segment.
 * - First it climbs the node's first parents (getParentCount__6igNodeFv and getParent__6igNodeFi,
 *   vtable slots 0x54 and 0x58) to the nearest igTransform, a result it never uses.
 * - The segment runs from the probe origin (0x24) to origin + direction (0x30). Each geometry
 *   attribute of the node's list at 0x20 gives a vertex array (0x0C) and a primitive type (0x14):
 *   3 steps three vertices per triangle, 4 (a strip) one.
 * - Each triangle is moved by the matrix (ig_vec4f_transform_array) and skipped when two corners are equal or
 *   two edges are parallel (|dot of the unit edges| at least 0.999); the rest go to
 *   geom_tri_push_sphere (pos the segment's end, prev its origin, swept 1, the radius), and a
 *   result above 0 is a hit. The pushed end point stays in a local, so later triangles test the
 *   pushed position and the probe never gets it back.
 * - On a hit, when the probe has an IntList at 0x00, the node's parents (the same two slots)
 *   are climbed to the one two below the root, which is looked up among the board's entries (the
 *   node at 0xB4, else 0xC0, of each stage entry in g_board's list at 0xE0); the entry's index
 *   (0xFF none, 0xFE for a node too near the root) is added once (intlist_get, intlist_append).
 * - After any hit the probe's hit byte 0x04 is 1, the matrix is copied to 0x5C and the node kept
 *   at 0x9C. */
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", ray_probe_test_geometry);

/* The context ray_probe_test_geometry reads: only unkC (a node) is used there. */
typedef struct UnkGeomVisit {
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ char pad10[0x40];
} UnkGeomVisit;
extern "C" s32 ray_probe_test_geometry(s32 unused, s32 node, UnkGeomVisit *ctx);
/* Runs ray_probe_test_geometry over node with a context whose word 0xC is `matrix` (the visit
 * callback's matrix argument); returns node. */
extern "C" s32 func_003B0DD0(s32 node, s32 matrix) {
    UnkGeomVisit ctx;
    ctx.unk0C = matrix;
    ray_probe_test_geometry(0, node, &ctx);
    return node;
}

/* Casts the ray probe g_ray_probe from origin along direction through node
 * (node_visit_tree_with_matrix), copies the probe's direction back and returns its hit byte. */
extern "C" u8 ray_probe_cast(igVec3f *origin, igVec3f *direction, igNode *node, f32 radius,
                             s32 (*visit)(igNode *, igMatrix44f *, s32)) {
    if (node != NULL) {
        igNewRef<igAABox> box(NULL);
        igVec3f *unit;
        f32 inv;

        sqrt(direction->x * direction->x + direction->y * direction->y + direction->z * direction->z);
        igMatrix44f matrix;
        g_ray_probe->hit = 0;
        g_ray_probe->unk08 = 0;
        g_ray_probe->origin = *origin;
        g_ray_probe->direction = *direction;
        g_ray_probe->length = sqrtf(g_ray_probe->direction.x * g_ray_probe->direction.x +
                                   g_ray_probe->direction.y * g_ray_probe->direction.y +
                                   g_ray_probe->direction.z * g_ray_probe->direction.z);
        g_ray_probe->unit = g_ray_probe->direction;
        unit = &g_ray_probe->unit;
        inv = 1.0f / sqrtf(unit->x * unit->x + unit->y * unit->y + unit->z * unit->z);
        unit->x *= inv;
        unit->y *= inv;
        unit->z *= inv;
        g_ray_probe->unk4C = radius;
        igMatrix44f world(matrix);
        node_visit_tree_with_matrix(node, NULL, visit, &world, 0);
        *direction = g_ray_probe->direction;
    }
    return g_ray_probe->hit;
}

/* Declared next to its one user. MWCC holds back the code of a function that uses a class
   template's members (ray_probe_cast's igRef) until the next file-scope declaration that is not
   a function definition, so this one also keeps ray_probe_cast in its place. */
extern s32 (*jtbl_00424660[])(void);

/* Script opcode: runs the experience handler jtbl_00424660[g_script_subop] and returns its result. */
s32 script_op_exp(void) {
    return jtbl_00424660[g_script_data.args[0]]();
}

/* Script opcode that fakes an attack for testing: actor 0 hits actor 1 for 10 damage, and both
 * players' fields 0x1D/0x1E/0x20 become 50/100/1000. */
s32 script_op_attack_test_setup(void) {
    AttackSideState *state = &g_attack.attackerState;
    g_attack.attacker = &g_board_actors[0];
    g_attack.target = &g_board_actors[1];
    g_board_marker.selectedActor = 1;
    state->hit = 1;
    state->damage = 10;
    g_battle_state.players[0].elementPowerBase = 50;
    g_battle_state.players[0].leaderGain = 100;
    g_battle_state.players[0].leaderHp = 1000;
    g_battle_state.players[1].elementPowerBase = 50;
    g_battle_state.players[1].leaderGain = 100;
    g_battle_state.players[1].leaderHp = 1000;
    return 1;
}

extern "C" s32 battle_exp_level_scale(s8 diff, u16 value);
extern "C" void actor_add_exp(Actor *actor, u16 amount);

/* Script opcode: the experience award after an attack (op[0] 0 attacker, 1 target, 2 clears the
 * attacker's pending experience); skipped while
 * flag_get_number(0x445, 2) is non-zero. See docs/game-engine.md 3.1. */
s32 script_op_exp_award(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    AttackSideState *state = &g_attack.attackerState;
    s32 which;
    if (flag_get_number(0x445, 2) != 0) {
        g_script_data.pos += 1;
        return 1;
    }
    which = op[0];
    if (which == 0) {
        Actor *actor = g_attack.attacker;
        Actor *other;
        ActorInfo *otherInfo;
        ActorInfo *info;
        CardData *card;
        if (actor == NULL) {
            g_script_data.pos += 1;
            return 1;
        }
        other = g_attack.target;
        if (other == NULL) {
            g_script_data.pos += 1;
            return 1;
        }
        otherInfo = other->info;
        info = actor->info;
        if (info->owner == otherInfo->owner) {
            g_script_data.pos += 1;
            return 1;
        }
        card = &g_card_data[otherInfo->id];
        if (state->damage != 0 && state->hit) {
            if (state->knockedOut != 0) {
                actor_add_exp(actor, battle_exp_level_scale(otherInfo->level - info->level, card->exp));
            } else {
                actor_add_exp(actor, battle_exp_level_scale(otherInfo->level - info->level, card->exp / 10));
            }
        }
        g_board_marker.selectedActor = actor - g_board_actors;
    } else if (which == 1) {
        Actor *other = g_attack.attacker;
        Actor *actor;
        CardData *card;
        if (other == NULL) {
            g_script_data.pos += 1;
            return 1;
        }
        actor = g_attack.target;
        if (actor == NULL) {
            g_script_data.pos += 1;
            return 1;
        }
        if (other->info->owner == actor->info->owner) {
            g_script_data.pos += 1;
            return 1;
        }
        card = &g_card_data[other->info->id];
        if (state->damage != 0 && state->counterDamage != 0 && state->hit) {
            if (state->bit14_3) {
                actor_add_exp(actor, battle_exp_level_scale(other->info->level - actor->info->level, card->exp));
            } else {
                actor_add_exp(actor, battle_exp_level_scale(other->info->level - actor->info->level, card->exp / 10));
            }
        }
        g_board_marker.selectedActor = actor - g_board_actors;
    } else if (which == 2) {
        Actor *actor = g_attack.attacker;
        if (actor == NULL) {
            g_script_data.pos += 1;
            return 1;
        }
        actor->expGain = 0;
    } else if (which == 2) {
        Actor *actor = g_attack.target;
        if (actor == NULL) {
            g_script_data.pos += 1;
            return 1;
        }
        actor->expGain = 0;
    }
    g_script_data.pos += 1;
    return 1;
}

/* Script opcode: jumps by op[1..2] when the attacker (op[0] 0), the target (1) or the selected actor
 * has no pending experience (0x15C) or is not live
 * (always while flag_get_number(0x445, 2) is non-zero); else skips 3 bytes. */
s32 script_op_exp_jump_if_none(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 which;
    if (flag_get_number(0x445, 2) != 0) {
        g_script_data.pos += (s16)((op[2] << 8) | op[1]);
        g_script_data.pos += 1;
        return 1;
    }
    which = op[0];
    if (which == 0) {
        Actor *actor = g_attack.attacker;
        g_board_marker.selectedActor = actor - g_board_actors;
        if (actor->expGain == 0 || !(actor->flags & 1)) {
            g_script_data.pos += (s16)((op[2] << 8) | op[1]);
            g_script_data.pos += 1;
            return 1;
        }
    } else if (which == 1) {
        Actor *actor = g_attack.target;
        g_board_marker.selectedActor = actor - g_board_actors;
        if (actor->expGain == 0 || !(actor->flags & 1)) {
            g_script_data.pos += (s16)((op[2] << 8) | op[1]);
            g_script_data.pos += 1;
            return 1;
        }
    } else {
        Actor *actor = &g_board_actors[g_board_marker.selectedActor];
        if (actor->expGain == 0 || !(actor->flags & 1)) {
            g_script_data.pos += (s16)((op[2] << 8) | op[1]);
            g_script_data.pos += 1;
            return 1;
        }
    }
    g_script_data.pos += 3;
    return 1;
}

/* Script opcode: selects the attacker (op[0] 0) or target (1), then jumps by op[1..2] when the
 * selected actor's experience is below 100; else skips 3 bytes. */
s32 script_op_exp_jump_if_below_100(void) {
    Actor *actor;
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 which = op[0];
    if (which == 0) {
        g_board_marker.selectedActor = g_attack.attacker - g_board_actors;
    } else if (which == 1) {
        g_board_marker.selectedActor = g_attack.target - g_board_actors;
    }
    actor = &g_board_actors[g_board_marker.selectedActor];
    if (actor->info->exp < 100) {
        g_script_data.pos += (s16)((op[2] << 8) | op[1]);
        g_script_data.pos += 1;
        return 1;
    }
    g_script_data.pos += 3;
    return 1;
}

/* Script opcode: adds the attacker's (op[0] 0), target's (1) or selected actor's pending experience
 * (0x15C) to its card's experience and clears it. */
s32 script_op_exp_commit(void) {
    Actor *actor;
    s32 which = g_script_data.code[g_script_data.pos];
    if (which == 0) {
        actor = g_attack.attacker;
    } else if (which == 1) {
        actor = g_attack.target;
    } else if (which != 0) {
        actor = &g_board_actors[g_board_marker.selectedActor];
    }
    actor->info->exp += actor->expGain;
    actor->expGain = 0;
    g_script_data.pos += 1;
    return 1;
}
