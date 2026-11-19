#include "common.h"
#include "game/script.h"
#include "game/layer2d.h"
#include "game/battle.h"

/* Event-script opcode handlers for the battle screen's objects (docs/game-engine.md, "Event
 * scripts"). Compiled as C++, so the func_XXXXXXXX names are declared extern "C" below. */

typedef struct UnkVec4 {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ f32 w;
} UnkVec4;

extern "C" {
/* Views of game_30A050 functions (game/message.h says why): the definitions take s32
 * arguments and return a u8 from battle_find_free_obj. */
s32 battle_find_free_obj(void);
s32 script_resolve_ref(u8 ref);
void script_set_ref(s32 arg0, u8 arg1);
u8 *msg_get(MsgTable *table, s32 group, u16 n, s32 *size);

extern u8 D_0049BB58;
extern u8 D_0049BB60;
extern u16 D_0049BB68;
s32 func_002F8650(void); s32 func_002F8760(void); s32 func_002F8870(void); s32 func_002F88F0(void);
s32 func_002F8950(void); s32 func_002F8A50(void); s32 func_002F8B20(void); s32 func_002F8B90(void);
s32 func_002F8C10(void); s32 func_002F8E10(void); s32 func_002F8F60(void); s32 func_002F9020(void);
s32 func_002F9210(void); s32 func_002F9360(void); s32 func_002F93C0(void); s32 func_002F9520(void);
s32 func_002F9530(void); s32 func_002F9540(void); s32 func_002F9550(void); s32 func_002F9560(void);
s32 func_002F9570(void); s32 func_002F9580(void); s32 func_002F9590(void); s32 func_002F95A0(void);
s32 func_002F95B0(void); s32 func_002F95C0(void); s32 func_002F95D0(void); s32 func_002F95E0(void);
s32 func_002F95F0(void); s32 func_002F9600(void); s32 func_002F9610(void); s32 func_002F9620(void);
s32 func_002F9630(void); s32 func_002F9640(void); s32 func_002F9650(void); s32 func_002F9660(void);
s32 func_002F9670(void); s32 func_002F9680(void); s32 func_002F9690(void); s32 func_002F96A0(void);
s32 func_002F96B0(void); s32 func_002F96C0(void); s32 func_002F96D0(void); s32 func_002F96E0(void);
s32 func_002F96F0(void); s32 func_002F9700(void); s32 func_002F9710(void); s32 func_002F97A0(void);
s32 func_002F97B0(void); s32 func_002F97C0(void); s32 func_002F97D0(void); s32 func_002F97E0(void);
s32 func_002F97F0(void); s32 func_002F9800(void); s32 func_002F9810(void); s32 func_002F9820(void);
s32 func_002F9830(void); s32 func_002F9840(void); s32 func_002F9850(void); s32 func_002F9860(void);
s32 func_002F9870(void); s32 func_002F9880(void); s32 func_002F9890(void);

void func_0014F610(void *p);
s32 func_002B17D0(s32 arg0, s32 arg1, s32 arg2);
void *func_002B1EA0(s32 handle);
s32 func_0031D7E0(UnkLayer2D *set, s32 index, s32 *key, void *data, u32 flags);
s32 func_0031D990(UnkLayer2D *set, s32 index);
s32 func_002B1F30(s32 handle);
void func_002B03F0(void *obj, UnkVec4 *pos, s32 arg2, s32 arg3);
UnkBattleObj *func_00305BF0(UnkBattleMgr *mgr, u8 side, u16 a, u16 b, u16 c);
void func_00305D00(UnkBattleMgr *mgr, u8 side);
s32 func_00305E40(UnkBattleMgr *mgr, UnkBattleObj *obj);
void func_003060A0(UnkBattleObj *obj, u8 a);
void func_003061A0(UnkBattleObj *obj, s16 x, s16 y, u16 c, s32 d);
void func_00306310(UnkBattleObj *obj, const void *src, u32 size);
void func_003066B0(UnkBattleObj *obj);
void func_00309B60(UnkBattleObj *obj, u8 a);
void func_00309BE0(UnkBattleObj *obj, u16 a, s32 b, f32 x, f32 y);
void func_00309C40(UnkBattleObj *obj, s32 a, s32 b);
void func_00309C80(UnkBattleObj *obj, u8 a, u16 b, u16 c);
f32 func_00309D50(UnkBattleObj *obj);
f32 func_00309DE0(UnkBattleObj *obj);
f32 func_00309E70(UnkBattleObj *obj);
s32 actor_resolve_code(u8 arg0, s32 arg1);

}

s32 func_002F8650(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 a = (u16)((op[2] << 8) | op[1]);
    s32 b = (u16)((op[4] << 8) | op[3]);
    UnkBattleObj *obj;
    u8 *text;
    s32 len;

    obj = func_00305BF0(g_battle_mgr, script_resolve_ref(op[0]), a, b, (op[6] << 8) | op[5]);
    text = msg_get(g_battle_mgr->msgs, 0xF, (op[6] << 8) | op[5], &len);
    if (obj != NULL) {
        func_00306310(obj, text, len);
        obj->flags |= 2;
    }
    g_script_data.pos += 7;
    return 1;
}

#ifdef NON_MATCHING
s32 func_002F8760(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 x = (s16)((op[2] << 8) | op[1]);
    s32 y = (s16)((op[4] << 8) | op[3]);
    u16 c = (op[6] << 8) | op[5];
    s32 d = (op[10] << 24) | (op[9] << 16) | (op[8] << 8) | op[7];
    UnkBattleObj *obj = g_battle_mgr->objs[(u8)script_resolve_ref(op[0])];

    if (obj != NULL) {
        func_003061A0(obj, x, y, c, d);
    }
    g_script_data.pos += 11;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F8650", func_002F8760);
#endif

s32 func_002F8870(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    UnkBattleObj *obj = g_battle_mgr->objs[(u8)script_resolve_ref(op[0])];

    if (obj != NULL) {
        func_003060A0(obj, op[1]);
    }
    g_script_data.pos += 2;
    return 1;
}

s32 func_002F88F0(void) {
    func_00305D00(g_battle_mgr, script_resolve_ref(g_script_data.code[g_script_data.pos]));
    g_script_data.pos += 1;
    return 1;
}

#ifdef NON_MATCHING
s32 func_002F8950(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 id = script_resolve_ref(op[0]);
    s32 x = (op[2] << 8) | op[1];
    s32 y = (op[4] << 8) | op[3];

    func_00309BE0(g_battle_mgr->objs[id], (op[6] << 8) | op[5],
                  (op[10] << 24) | (op[9] << 16) | (op[8] << 8) | op[7], x / 256.0f, y / 256.0f);
    g_script_data.pos += 11;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F8650", func_002F8950);
#endif

#ifdef NON_MATCHING
s32 func_002F8A50(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 a = (u64)op[1];
    s32 b = (u16)(op[2] | (op[3] << 8));
    s32 c = (u16)(op[4] | (op[5] << 8));
    UnkBattleObj *obj = g_battle_mgr->objs[(u8)script_resolve_ref(op[0])];

    if (obj != NULL) {
        func_00309C80(obj, a, b, c);
    }
    g_script_data.pos += 6;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F8650", func_002F8A50);
#endif

s32 func_002F8B20(void) {
    UnkBattleObj *obj = g_battle_mgr->objs[(u8)script_resolve_ref(g_script_data.code[g_script_data.pos])];

    if (obj != NULL) {
        obj->flags |= 4;
    }
    g_script_data.pos += 1;
    return 1;
}

s32 func_002F8B90(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 a = op[1];
    UnkBattleObj *obj = g_battle_mgr->objs[(u8)script_resolve_ref(op[0])];

    if (obj != NULL) {
        func_00309B60(obj, a);
    }
    /* The original advances the script pointer, not the offset (docs/game-engine.md, quirks). */
    g_script_data.code += 2;
    return 1;
}

#ifdef NON_MATCHING
/* Copies side op[0]'s record over side op[1]'s. */
s32 func_002F8C10(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    UnkBattleSide *src = g_battle_mgr->sides[(u8)script_resolve_ref(op[0])];
    UnkBattleSide *dst = g_battle_mgr->sides[(u8)script_resolve_ref(op[1])];

    *dst = *src;
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F8650", func_002F8C10);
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
s32 func_002F8E10(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 c = (u16)(op[6] | (op[7] << 8));
    s32 last = op[1];
    s32 i = op[0];
    s32 dx = (s16)(op[2] | (op[3] << 8));
    s32 dy = (s16)(op[4] | (op[5] << 8));
    s32 d = (u16)(op[8] | (op[9] << 8));

    for (; i <= last; i++) {
        UnkBattleObj *obj = g_battle_mgr->objs[(u8)i];

        if (obj != NULL) {
            func_003061A0(obj, dx + obj->x, dy + obj->y, c, d);
        }
    }
    g_script_data.pos += 10;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2F8650", func_002F8E10);
#endif

s32 func_002F8F60(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 a = (u16)(op[1] | (op[2] << 8)) << 16;
    s32 b = (s8)op[3];
    UnkBattleObj *obj = g_battle_mgr->objs[(u8)script_resolve_ref(op[0])];

    if (obj != NULL) {
        func_00309C40(obj, a, b);
        func_003066B0(obj);
    }
    g_script_data.pos += 4;
    return 1;
}

/* Places object op[0] at (x, y) relative to object op[1]: the low and high nibbles of op[2]
 * pick the anchor on each axis (1 and 2: two edges). */
s32 func_002F9020(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 ox = (s16)(op[3] | (op[4] << 8));
    s32 oy = (s16)(op[5] | (op[6] << 8));
    s32 ref = op[1];
    s32 ax = op[2] & 0xF;
    s32 ay = op[2] >> 4;
    f32 x = ox;
    f32 y = oy;
    UnkBattleObj *obj = g_battle_mgr->objs[(u8)script_resolve_ref(op[0])];
    UnkBattleObj *base = g_battle_mgr->objs[(u8)script_resolve_ref(ref)];
    UnkVec4 pos;

    if (obj != NULL && base != NULL && obj != base) {
        switch (ax) {
        case 1:
            x += func_00309D50(base) - base->x;
            break;
        case 2:
            x += func_00309E70(base) - base->x;
            break;
        }
        switch (ay) {
        case 1:
            y += func_00309DE0(base) - base->y;
            break;
        case 2:
            y += func_00309F50(base) - base->y;
            break;
        }
        obj->base = base;
        pos.x = x;
        pos.y = y;
        pos.z = 318.0f;
        pos.w = 1.0f;
        func_002B03F0(obj, &pos, 0, 0);
    } else if (obj != NULL) {
        obj->base = NULL;
    }
    g_script_data.pos += 7;
    return 1;
}

#ifdef NON_MATCHING
s32 func_002F9210(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 minX = (u16)(op[1] | (op[2] << 8));
    s32 minY = (u16)(op[3] | (op[4] << 8));
    UnkBattleObj *obj = g_battle_mgr->objs[(u8)script_resolve_ref(op[0])];

    if (obj != NULL) {
        MsgWindow *panel = g_battle_mgr->msgs->windows[func_00305E40(g_battle_mgr, obj)];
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
INCLUDE_ASM("asm/nonmatchings/game/game_2F8650", func_002F9210);
#endif

s32 func_002F9360(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    script_set_ref(battle_find_free_obj(), op[0]);
    g_script_data.pos += 1;
    return 1;
}

s32 func_002F93C0(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 kind;
    s32 x, y, c, d;
    UnkBattleObj *obj;
    UnkVec4 pos;

    obj = g_battle_mgr->objs[(u8)script_resolve_ref(op[0])];
    kind = actor_resolve_code(op[1], 0);
    x = (s16)((op[3] << 8) | op[2]);
    y = (s16)((op[5] << 8) | op[4]);
    c = (u16)((op[7] << 8) | op[6]);
    d = (op[11] << 24) | (op[10] << 16) | (op[9] << 8) | op[8];

    func_00309C40(obj, 0x10, 1);
    obj->kind = kind;
    pos.x = x;
    pos.y = y;
    pos.z = 318.0f;
    pos.w = 1.0f;
    func_002B03F0(&obj->sub, &pos, c, d);
    g_script_data.pos += 12;
    return 1;
}

s32 func_002F9520(void) {
    return 1;
}

s32 func_002F9530(void) {
    return 1;
}

s32 func_002F9540(void) {
    return 1;
}

s32 func_002F9550(void) {
    return 1;
}

s32 func_002F9560(void) {
    return 1;
}

s32 func_002F9570(void) {
    return 1;
}

s32 func_002F9580(void) {
    return 1;
}

s32 func_002F9590(void) {
    return 1;
}

s32 func_002F95A0(void) {
    return 1;
}

s32 func_002F95B0(void) {
    return 1;
}

s32 func_002F95C0(void) {
    return 1;
}

s32 func_002F95D0(void) {
    return 1;
}

s32 func_002F95E0(void) {
    return 1;
}

s32 func_002F95F0(void) {
    return 1;
}

s32 func_002F9600(void) {
    return 1;
}

s32 func_002F9610(void) {
    return 1;
}

s32 func_002F9620(void) {
    return 1;
}

s32 func_002F9630(void) {
    return 1;
}

s32 func_002F9640(void) {
    return 1;
}

s32 func_002F9650(void) {
    return 1;
}

s32 func_002F9660(void) {
    return 1;
}

s32 func_002F9670(void) {
    return 1;
}

s32 func_002F9680(void) {
    return 1;
}

s32 func_002F9690(void) {
    return 1;
}

s32 func_002F96A0(void) {
    return 1;
}

s32 func_002F96B0(void) {
    return 1;
}

s32 func_002F96C0(void) {
    return 1;
}

s32 func_002F96D0(void) {
    return 1;
}

s32 func_002F96E0(void) {
    return 1;
}

s32 func_002F96F0(void) {
    return 1;
}

s32 func_002F9700(void) {
    return 1;
}

/* Jumps by the signed 16-bit offset at op[1] if object op[0] exists. */
s32 func_002F9710(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    if (g_battle_mgr->objs[op[0]] != NULL) {
        g_script_data.pos += (s16)((op[2] << 8) | op[1]);
        g_script_data.pos += 1;
        return 1;
    }
    g_script_data.pos += 3;
    return 1;
}

s32 func_002F97A0(void) {
    return 1;
}

s32 func_002F97B0(void) {
    return 1;
}

s32 func_002F97C0(void) {
    return 1;
}

s32 func_002F97D0(void) {
    return 1;
}

s32 func_002F97E0(void) {
    return 1;
}

s32 func_002F97F0(void) {
    return 1;
}

s32 func_002F9800(void) {
    return 1;
}

s32 func_002F9810(void) {
    return 1;
}

s32 func_002F9820(void) {
    return 1;
}

s32 func_002F9830(void) {
    return 1;
}

s32 func_002F9840(void) {
    return 1;
}

s32 func_002F9850(void) {
    return 1;
}

s32 func_002F9860(void) {
    return 1;
}

s32 func_002F9870(void) {
    return 1;
}

s32 func_002F9880(void) {
    return 1;
}

/* Multi-step opcode (step D_0048FD90): loads the models of 16 card records into the 2D layer's
 * slots 0x34-0x43, one per pass. Returns 0x80 while waiting, 0 to run the opcode again, 1 when
 * done. */
s32 func_002F9890(void) {
    s32 handle = g_script_data.regs[0].w;
    void *data;
    s32 key;
    s32 slot;

    switch (g_script_data.step) {
    case 0:
        D_0049BB58 = 0;
        if (g_battle_state.vars.side == 0) {
            D_0049BB60 = 0;
        } else {
            D_0049BB60 = 16;
        }
        g_script_data.step++;
        break;
    case 1:
        D_0049BB68 = g_battle_state.cards[D_0049BB60].id;
        if (!(g_battle_state.cards[D_0049BB60].flags & 1)) {
            g_script_data.step = 4;
            return 0;
        }
        slot = D_0049BB58 + 0x34;
        if (D_004FE0D0->units[slot] != NULL) {
            func_0031D990(D_004FE0D0, slot);
        }
        handle = func_002B17D0(0, 7, D_0049BB68);
        g_script_data.regs[0].w = handle;
        g_script_data.step++;
    case 2:
        if (func_002B1F30(handle) == 0) {
            break;
        }
        g_script_data.step++;
    case 3:
        data = func_002B1EA0(handle);
        key = D_0049BB68 | 0x70000;
        func_0031D7E0(D_004FE0D0, D_0049BB58 + 0x34, &key, data, 3);
        if (data != NULL) {
            func_0014F610(data);
        }
        g_script_data.step++;
    case 4:
        D_0049BB58++;
        D_0049BB60++;
        if (D_0049BB58 < 16) {
            g_script_data.step = 1;
            return 0;
        }
        return 1;
    }
    return 0x80;
}
