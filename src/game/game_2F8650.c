#include "common.h"
#include "game/fileload.h"
#include "game/script.h"
#include "game/layer2d.h"
#include "game/battle.h"
#include "alchemy/igMemoryPool.h"

/* Event-script opcode handlers for the battle screen's objects, the 64 slots of the battle
 * manager g_battle_mgr (create, move, place relative to another, layer, fit the message window,
 * attach to an actor), and the side records; entries 15-45 and 47-61 of jtbl_00416100 only
 * return 1. See docs/game-engine.md, "Event scripts". Compiled as C++, so the func_XXXXXXXX
 * names are declared extern "C" below. */

extern "C" {
/* Views of game_30A050 functions (game/message.h says why): the definitions take s32
 * arguments and return a u8 from battle_find_free_obj. */
s32 battle_find_free_obj(void);
s32 script_resolve_ref(u8 ref);
void script_set_ref(s32 arg, u8 slot);
/* u16 `n` here: the original's declarations of msg_get disagreed (game_30A050 defines it with s32; game/message.h). */
u8 *msg_get(MsgTable *table, s32 group, u16 n, s32 *size);

extern u8 g_card_model_slot;
extern u8 g_card_model_record;
extern u16 g_card_model_id;
s32 script_op_obj_create(void); s32 script_op_obj_move_to(void); s32 script_op_obj_show(void); s32 script_op_obj_delete(void);
s32 script_op_obj_scale_to(void); s32 script_op_obj_fade_to(void); s32 script_op_obj_refresh(void); s32 script_op_obj_set_layer(void);
s32 script_op_side_copy(void); s32 script_op_objs_move_by(void); s32 script_op_obj_set_flags(void); s32 script_op_obj_place_relative(void);
s32 script_op_obj_fit_window(void); s32 script_op_obj_find_free(void); s32 script_op_obj_attach_actor(void); s32 script_op_nop_416100_15(void);
s32 script_op_nop_416100_16(void); s32 script_op_nop_416100_17(void); s32 script_op_nop_416100_18(void); s32 script_op_nop_416100_19(void);
s32 script_op_nop_416100_20(void); s32 script_op_nop_416100_21(void); s32 script_op_nop_416100_22(void); s32 script_op_nop_416100_23(void);
s32 script_op_nop_416100_24(void); s32 script_op_nop_416100_25(void); s32 script_op_nop_416100_26(void); s32 script_op_nop_416100_27(void);
s32 script_op_nop_416100_28(void); s32 script_op_nop_416100_29(void); s32 script_op_nop_416100_30(void); s32 script_op_nop_416100_31(void);
s32 script_op_nop_416100_32(void); s32 script_op_nop_416100_33(void); s32 script_op_nop_416100_34(void); s32 script_op_nop_416100_35(void);
s32 script_op_nop_416100_36(void); s32 script_op_nop_416100_37(void); s32 script_op_nop_416100_38(void); s32 script_op_nop_416100_39(void);
s32 script_op_nop_416100_40(void); s32 script_op_nop_416100_41(void); s32 script_op_nop_416100_42(void); s32 script_op_nop_416100_43(void);
s32 script_op_nop_416100_44(void); s32 script_op_nop_416100_45(void); s32 script_op_obj_jump_if_exists(void); s32 script_op_nop_416100_47(void);
s32 script_op_nop_416100_48(void); s32 script_op_nop_416100_49(void); s32 script_op_nop_416100_50(void); s32 script_op_nop_416100_51(void);
s32 script_op_nop_416100_52(void); s32 script_op_nop_416100_53(void); s32 script_op_nop_416100_54(void); s32 script_op_nop_416100_55(void);
s32 script_op_nop_416100_56(void); s32 script_op_nop_416100_57(void); s32 script_op_nop_416100_58(void); s32 script_op_nop_416100_59(void);
s32 script_op_nop_416100_60(void); s32 script_op_nop_416100_61(void); s32 script_op_load_card_models(void);

s32 file_load_start(s32 dest, s32 table, s32 index);
void *file_load_take(s32 handle);
s32 layer2d_unit_create(Layer2D *set, s32 index, s32 *key, void *data, u32 flags);
s32 layer2d_unit_free(Layer2D *set, s32 index);
void *xform_move_to(void *obj, igVec4f *pos, s32 time, s32 mode);
BattleObj *battle_obj_create(BattleMgr *mgr, u8 side, u16 a, u16 b, u16 c);
void battle_obj_remove(BattleMgr *mgr, u8 side);
s32 battle_mgr_obj_index(BattleMgr *mgr, BattleObj *obj);
void battle_obj_show(BattleObj *obj, u8 a);
void battle_obj_move_to(BattleObj *obj, s16 x, s16 y, u16 c, s32 d);
void battle_obj_set_text(BattleObj *obj, const void *src, u32 size);
void battle_obj_apply_position(BattleObj *obj);
void battle_obj_set_layer(BattleObj *obj, u8 a);
void battle_obj_scale_to(BattleObj *obj, u16 a, s32 b, f32 x, f32 y);
void battle_obj_set_flags(BattleObj *obj, s32 a, s32 b);
void battle_obj_fade_to(BattleObj *obj, u8 a, u16 b, u16 c);
f32 battle_obj_left(BattleObj *obj);
f32 battle_obj_top(BattleObj *obj);
f32 battle_obj_right(BattleObj *obj);

}

/* Recreates manager object op[0] at (op[1..2], op[3..4]) with message op[5..6] of group 0xF as its
 * text (battle_obj_create, battle_obj_set_text) and sets its flags bit 1. Returns 1. */
s32 script_op_obj_create(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 a = (u16)((op[2] << 8) | op[1]);
    s32 b = (u16)((op[4] << 8) | op[3]);
    BattleObj *obj;
    u8 *text;
    s32 len;

    obj = battle_obj_create(g_battle_mgr, script_resolve_ref(op[0]), a, b, (op[6] << 8) | op[5]);
    text = msg_get(g_battle_mgr->msgs, 0xF, (op[6] << 8) | op[5], &len);
    if (obj != NULL) {
        battle_obj_set_text(obj, text, len);
        obj->flags |= 2;
    }
    g_script_data.pos += 7;
    return 1;
}

/* Calls battle_obj_move_to on object op[0] with the signed x, y at op[1..4] and the operands op[5..10]
 * (script_op_objs_move_by passes position + delta there, so probably a move to x, y). Returns 1. */
#ifdef NON_MATCHING
s32 script_op_obj_move_to(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 x = (s16)((op[2] << 8) | op[1]);
    s32 y = (s16)((op[4] << 8) | op[3]);
    u16 c = (op[6] << 8) | op[5];
    s32 d = (op[10] << 24) | (op[9] << 16) | (op[8] << 8) | op[7];
    BattleObj *obj = g_battle_mgr->objs[(u8)script_resolve_ref(op[0])];

    if (obj != NULL) {
        battle_obj_move_to(obj, x, y, c, d);
    }
    g_script_data.pos += 11;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F8650", script_op_obj_move_to);
#endif

/* Shows (op[1] nonzero) or hides manager object op[0] with battle_obj_show, which sets or clears
 * its flag bit 0 and switches its units and message window. Returns 1. */
s32 script_op_obj_show(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    BattleObj *obj = g_battle_mgr->objs[(u8)script_resolve_ref(op[0])];

    if (obj != NULL) {
        battle_obj_show(obj, op[1]);
    }
    g_script_data.pos += 2;
    return 1;
}

/* Removes manager object op[0] (battle_obj_remove: object, message window and side record). Returns 1. */
s32 script_op_obj_delete(void) {
    battle_obj_remove(g_battle_mgr, script_resolve_ref(g_script_data.code[g_script_data.pos]));
    g_script_data.pos += 1;
    return 1;
}

/* Calls battle_obj_scale_to on object op[0] with op[5..6], the 32-bit op[7..10] and op[1..2], op[3..4]
 * as 8.8 fixed-point floats. Returns 1. */
#ifdef NON_MATCHING
s32 script_op_obj_scale_to(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 id = script_resolve_ref(op[0]);
    s32 x = (op[2] << 8) | op[1];
    s32 y = (op[4] << 8) | op[3];

    battle_obj_scale_to(g_battle_mgr->objs[id], (op[6] << 8) | op[5],
                  (op[10] << 24) | (op[9] << 16) | (op[8] << 8) | op[7], x / 256.0f, y / 256.0f);
    g_script_data.pos += 11;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F8650", script_op_obj_scale_to);
#endif

/* Calls battle_obj_fade_to on object op[0] with op[1] and the 16-bit op[2..3], op[4..5]. Returns 1. */
#ifdef NON_MATCHING
s32 script_op_obj_fade_to(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 a = (u64)op[1];
    s32 b = (u16)(op[2] | (op[3] << 8));
    s32 c = (u16)(op[4] | (op[5] << 8));
    BattleObj *obj = g_battle_mgr->objs[(u8)script_resolve_ref(op[0])];

    if (obj != NULL) {
        battle_obj_fade_to(obj, a, b, c);
    }
    g_script_data.pos += 6;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F8650", script_op_obj_fade_to);
#endif

/* Sets flag 4 of object op[0] (a script reference) when it exists: while flag 1 is set,
 * battle_obj_update then runs its message codes again (battle_obj_run_msg) on the units it has.
 * Returns 1. */
s32 script_op_obj_refresh(void) {
    BattleObj *obj = g_battle_mgr->objs[(u8)script_resolve_ref(g_script_data.code[g_script_data.pos])];

    if (obj != NULL) {
        obj->flags |= 4;
    }
    g_script_data.pos += 1;
    return 1;
}

/* Moves object op[0] to layer op[1] (battle_obj_set_layer). Returns 1. */
s32 script_op_obj_set_layer(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 a = op[1];
    BattleObj *obj = g_battle_mgr->objs[(u8)script_resolve_ref(op[0])];

    if (obj != NULL) {
        battle_obj_set_layer(obj, a);
    }
    /* The original advances the script pointer, not the offset (docs/game-engine.md, quirks). */
    g_script_data.code += 2;
    return 1;
}

#ifdef NON_MATCHING
/* Copies side op[0]'s record over side op[1]'s. */
s32 script_op_side_copy(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    WindowMenu *src = g_battle_mgr->menus[(u8)script_resolve_ref(op[0])];
    WindowMenu *dst = g_battle_mgr->menus[(u8)script_resolve_ref(op[1])];

    *dst = *src;
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F8650", script_op_side_copy);
#endif

UnkSideCell &UnkSideCell::operator=(const UnkSideCell &o) {
    a = o.a;
    b = o.b;
    c = o.c;
    d = o.d;
    e = o.e;
    return *this;
}

#ifdef NON_MATCHING
/* Moves the objects first..last by (dx, dy) from their positions. */
s32 script_op_objs_move_by(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 c = (u16)(op[6] | (op[7] << 8));
    s32 last = op[1];
    s32 i = op[0];
    s32 dx = (s16)(op[2] | (op[3] << 8));
    s32 dy = (s16)(op[4] | (op[5] << 8));
    s32 d = (u16)(op[8] | (op[9] << 8));

    for (; i <= last; i++) {
        BattleObj *obj = g_battle_mgr->objs[(u8)i];

        if (obj != NULL) {
            battle_obj_move_to(obj, dx + obj->x, dy + obj->y, c, d);
        }
    }
    g_script_data.pos += 10;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F8650", script_op_objs_move_by);
#endif

/* Calls battle_obj_set_flags on object op[0] with op[1..2] << 16 and the signed op[3], then
 * battle_obj_apply_position. Returns 1. */
s32 script_op_obj_set_flags(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 a = (u16)(op[1] | (op[2] << 8)) << 16;
    s32 b = (s8)op[3];
    BattleObj *obj = g_battle_mgr->objs[(u8)script_resolve_ref(op[0])];

    if (obj != NULL) {
        battle_obj_set_flags(obj, a, b);
        battle_obj_apply_position(obj);
    }
    g_script_data.pos += 4;
    return 1;
}

/* Places object op[0] at (x, y) relative to object op[1]: the low and high nibbles of op[2]
 * pick the anchor on each axis (1 and 2: two edges). */
s32 script_op_obj_place_relative(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 ox = (s16)(op[3] | (op[4] << 8));
    s32 oy = (s16)(op[5] | (op[6] << 8));
    s32 ref = op[1];
    s32 ax = op[2] & 0xF;
    s32 ay = op[2] >> 4;
    f32 x = ox;
    f32 y = oy;
    BattleObj *obj = g_battle_mgr->objs[(u8)script_resolve_ref(op[0])];
    BattleObj *base = g_battle_mgr->objs[(u8)script_resolve_ref(ref)];
    igVec4f pos;

    if (obj != NULL && base != NULL && obj != base) {
        switch (ax) {
        case 1:
            x += battle_obj_left(base) - base->x;
            break;
        case 2:
            x += battle_obj_right(base) - base->x;
            break;
        }
        switch (ay) {
        case 1:
            y += battle_obj_top(base) - base->y;
            break;
        case 2:
            y += battle_obj_bottom(base) - base->y;
            break;
        }
        obj->base = base;
        pos.x = x;
        pos.y = y;
        pos.z = 318.0f;
        pos.w = 1.0f;
        xform_move_to(obj, &pos, 0, 0);
    } else if (obj != NULL) {
        obj->base = NULL;
    }
    g_script_data.pos += 7;
    return 1;
}

/* Resizes object op[0]'s message window to the width and height of its text, at least
 * op[1..2] by op[3..4] (msg_text_width, msg_text_height, msg_window_resize). Returns 1. */
#ifdef NON_MATCHING
s32 script_op_obj_fit_window(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 minX = (u16)(op[1] | (op[2] << 8));
    s32 minY = (u16)(op[3] | (op[4] << 8));
    BattleObj *obj = g_battle_mgr->objs[(u8)script_resolve_ref(op[0])];

    if (obj != NULL) {
        MsgWindow *panel = g_battle_mgr->msgs->windows[battle_mgr_obj_index(g_battle_mgr, obj)];
        s32 x = msg_text_width(panel, panel->line.data);
        s32 y = msg_text_height(panel, panel->line.data);

        if (x < minX) {
            x = minX;
        }
        if (y < minY) {
            y = minY;
        }
        msg_window_resize(panel, x + (panel->x << 8) / panel->scaleX,
                      y + (panel->y << 8) / panel->scaleY + 1);
    }
    g_script_data.pos += 5;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F8650", script_op_obj_fit_window);
#endif

/* Stores a free manager object id (battle_find_free_obj) in script reference op[0]. Returns 1. */
s32 script_op_obj_find_free(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    script_set_ref(battle_find_free_obj(), op[0]);
    g_script_data.pos += 1;
    return 1;
}

/* Attaches object op[0] to the actor op[1] resolves to: sets its flag 0x10 (follow the actor,
 * see battle_obj_update in the handbook), stores the actor byte and places its animation at the
 * signed offset op[2..5] with op[6..11]. Returns 1. */
s32 script_op_obj_attach_actor(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 kind;
    s32 x, y, c, d;
    BattleObj *obj;
    igVec4f pos;

    obj = g_battle_mgr->objs[(u8)script_resolve_ref(op[0])];
    kind = actor_resolve_code(op[1], 0);
    x = (s16)((op[3] << 8) | op[2]);
    y = (s16)((op[5] << 8) | op[4]);
    c = (u16)((op[7] << 8) | op[6]);
    d = (op[11] << 24) | (op[10] << 16) | (op[9] << 8) | op[8];

    battle_obj_set_flags(obj, 0x10, 1);
    obj->actor = kind;
    pos.x = x;
    pos.y = y;
    pos.z = 318.0f;
    pos.w = 1.0f;
    xform_move_to(&obj->dx, &pos, c, d);
    g_script_data.pos += 12;
    return 1;
}

s32 script_op_nop_416100_15(void) {
    return 1;
}

s32 script_op_nop_416100_16(void) {
    return 1;
}

s32 script_op_nop_416100_17(void) {
    return 1;
}

s32 script_op_nop_416100_18(void) {
    return 1;
}

s32 script_op_nop_416100_19(void) {
    return 1;
}

s32 script_op_nop_416100_20(void) {
    return 1;
}

s32 script_op_nop_416100_21(void) {
    return 1;
}

s32 script_op_nop_416100_22(void) {
    return 1;
}

s32 script_op_nop_416100_23(void) {
    return 1;
}

s32 script_op_nop_416100_24(void) {
    return 1;
}

s32 script_op_nop_416100_25(void) {
    return 1;
}

s32 script_op_nop_416100_26(void) {
    return 1;
}

s32 script_op_nop_416100_27(void) {
    return 1;
}

s32 script_op_nop_416100_28(void) {
    return 1;
}

s32 script_op_nop_416100_29(void) {
    return 1;
}

s32 script_op_nop_416100_30(void) {
    return 1;
}

s32 script_op_nop_416100_31(void) {
    return 1;
}

s32 script_op_nop_416100_32(void) {
    return 1;
}

s32 script_op_nop_416100_33(void) {
    return 1;
}

s32 script_op_nop_416100_34(void) {
    return 1;
}

s32 script_op_nop_416100_35(void) {
    return 1;
}

s32 script_op_nop_416100_36(void) {
    return 1;
}

s32 script_op_nop_416100_37(void) {
    return 1;
}

s32 script_op_nop_416100_38(void) {
    return 1;
}

s32 script_op_nop_416100_39(void) {
    return 1;
}

s32 script_op_nop_416100_40(void) {
    return 1;
}

s32 script_op_nop_416100_41(void) {
    return 1;
}

s32 script_op_nop_416100_42(void) {
    return 1;
}

s32 script_op_nop_416100_43(void) {
    return 1;
}

s32 script_op_nop_416100_44(void) {
    return 1;
}

s32 script_op_nop_416100_45(void) {
    return 1;
}

/* Jumps by the signed 16-bit offset at op[1] if object op[0] exists. */
s32 script_op_obj_jump_if_exists(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    if (g_battle_mgr->objs[op[0]] != NULL) {
        g_script_data.pos += (s16)((op[2] << 8) | op[1]);
        g_script_data.pos += 1;
        return 1;
    }
    g_script_data.pos += 3;
    return 1;
}

s32 script_op_nop_416100_47(void) {
    return 1;
}

s32 script_op_nop_416100_48(void) {
    return 1;
}

s32 script_op_nop_416100_49(void) {
    return 1;
}

s32 script_op_nop_416100_50(void) {
    return 1;
}

s32 script_op_nop_416100_51(void) {
    return 1;
}

s32 script_op_nop_416100_52(void) {
    return 1;
}

s32 script_op_nop_416100_53(void) {
    return 1;
}

s32 script_op_nop_416100_54(void) {
    return 1;
}

s32 script_op_nop_416100_55(void) {
    return 1;
}

s32 script_op_nop_416100_56(void) {
    return 1;
}

s32 script_op_nop_416100_57(void) {
    return 1;
}

s32 script_op_nop_416100_58(void) {
    return 1;
}

s32 script_op_nop_416100_59(void) {
    return 1;
}

s32 script_op_nop_416100_60(void) {
    return 1;
}

s32 script_op_nop_416100_61(void) {
    return 1;
}

/* Multi-step opcode (step D_0048FD90): loads the models of 16 card records into the 2D layer's
 * slots 0x34-0x43, one per pass. Returns 0x80 while waiting, 0 to run the opcode again, 1 when
 * done. */
s32 script_op_load_card_models(void) {
    s32 handle = g_script_data.regs[0].w;
    void *data;
    s32 key;
    s32 slot;

    switch (g_script_data.step) {
    case 0:
        g_card_model_slot = 0;
        if (g_battle_state.vars.side == 0) {
            g_card_model_record = 0;
        } else {
            g_card_model_record = 16;
        }
        g_script_data.step++;
        break;
    case 1:
        g_card_model_id = g_battle_state.cards[g_card_model_record].word.id;
        if (!(g_battle_state.cards[g_card_model_record].flags & 1)) {
            g_script_data.step = 4;
            return 0;
        }
        slot = g_card_model_slot + 0x34;
        if (g_layer2d->units[slot] != NULL) {
            layer2d_unit_free(g_layer2d, slot);
        }
        handle = file_load_start(0, 7, g_card_model_id);
        g_script_data.regs[0].w = handle;
        g_script_data.step++;
    case 2:
        if (file_load_done(handle) == 0) {
            break;
        }
        g_script_data.step++;
    case 3:
        data = file_load_take(handle);
        key = g_card_model_id | 0x70000;
        layer2d_unit_create(g_layer2d, g_card_model_slot + 0x34, &key, data, 3);
        if (data != NULL) {
            ig_free_block(data);
        }
        g_script_data.step++;
    case 4:
        g_card_model_slot++;
        g_card_model_record++;
        if (g_card_model_slot < 16) {
            g_script_data.step = 1;
            return 0;
        }
        return 1;
    }
    return 0x80;
}
