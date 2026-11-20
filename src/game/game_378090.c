#include "common.h"
#include "game/options.h"
#include "game/shop.h"
#include "game/script.h"
#include "game/actor.h"
#include "game/stage.h"
#include "game/battle.h"
#include "game/message.h"
#include "game/anim.h"
#include "game/fogset.h"

/* Event-script opcode handlers: lists on the battle manager's sides, the shop menus and the
 * script registers (docs/game-engine.md, "Event scripts"). Compiled as C++, so the
 * func_XXXXXXXX names are declared extern "C" below. */

/* A flag byte with a three-bit field (view of D_00505222). */
typedef struct UnkMenuFlags {
    u8 bit0 : 1;
    u8 count : 3;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
} UnkMenuFlags;

/* Two records of 0x54 bytes (one object with the battle state; game_2E2C60's D_004906C0). */
typedef struct UnkScriptTimer {
    /* 0x00 */ s32 value;
    /* 0x04 */ UnkBits8 bits;
    /* 0x05 */ char pad05[0x4F];
} UnkScriptTimer;

/* A seven-bit chance and the outcome of its roll (g_chance, D_005051D1). */
typedef struct UnkChance {
    u8 percent : 7;
    u8 failed : 1;
} UnkChance;

typedef struct UnkFadeColor {
    f32 r;
    f32 g;
    f32 b;
    f32 a;
} UnkFadeColor;

extern "C" {
s32 rand_n(s32 range);
extern s32 D_00493378;
}

/* A random number below `range`. */
inline s32 randomBelow(s32 range) {
    return (rand_n(range) + D_00493378) % range;
}

extern "C" {
extern UnkMenuFlags D_00505222;
extern UnkBits8 D_00505221;
extern u8 D_00505386;
extern char D_00505380[];
extern u8 D_005051C4;
extern UnkChance g_chance[2];
extern u8 D_004933B0[];
extern UnkActor g_board_actors[];
extern u8 D_005051B0[];
extern u8 D_005051C0;
extern u8 D_005051C1;
extern u8 D_005051C2;
extern u8 D_005051C3;
extern u8 D_005051C5;
extern f32 D_005051C8;
extern u8 D_005051CE;
extern u8 D_005051CF;
extern s32 (*g_battle_screen_ops[])(MsgBuf *, MsgBuf *, u8 *);
extern s32 (*jtbl_004171B0[])(void);
extern s32 (*jtbl_00417480[])(void);
extern s32 (*jtbl_004174A0[])(void);

void *memset(void *dst, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);
void anim_set_callback(void *value, void (*callback)(void *, FogSet *), FogSet *arg);
void snd_channel_play_scaled(u16 sound, s32 arg1, s32 arg2, f32 arg3);
s32 flag_test(u16 flag);
s32 flag_get_number(u16 first, u16 count);
void flag_set(u16 flag);
void flag_clear(u16 flag);
void func_00377E30(UnkActor *actor, s32 x, s32 z, s32 arg3, s32 arg4, f32 a, f32 b, f32 c, f32 d);
void func_00214250(void *object, s32 arg);
void func_00214590(void *object, s32 arg);
void func_0039FE10(void *self, u8 a, u8 b);
void battle_obj_set_msg(UnkBattleObj *obj, s32 arg);
void battle_obj_clear_texts(UnkBattleObj *obj);
void battle_obj_load_msg(UnkBattleObj *obj);
void script_op_ring_text(MsgBuf *a, MsgBuf *b, s32 arg);
s32 track_check_end(void *track);
void func_00161B00(igAttrList *list, igObject *item); /* adds item to the list */

void func_00378090(UnkActor *actor);
void func_00378140(u8 side, u8 count, u8 rows, u8 cols, s16 x, s16 y, u8 arg6, u8 arg7, u8 clear);
s32 script_op_4171B0_4(void);
s32 script_op_4171B0_9(void);
s32 script_op_4171B0_13(void);
s32 script_op_4171B0_16(void);
s32 func_0037B090(void);
s32 script_op_4174A0_11(void);
s32 script_op_4174A0_12(void);
void *operator_new(u32 size);
void func_00378280(u8 side);
void func_003782D0(u8 side, s16 a, s16 b, const UnkBytes4 *arg3);
void func_00378300(u8 side, s32 i, s16 v);
void func_00378330(u8 side, s32 i);
void func_00379360(FogSet *fade, const UnkFadeColor *color, s32 arg2, s32 arg3);
void func_00379400(FogSet *fade, s32 arg1, s32 arg2, f32 x, f32 y);
void func_003794E0(void *value, FogSet *fade);
void func_003794F0(FogSet *fade);
s32 func_00379550(s32 *ref, s32 arg);
s32 func_00379590(s32 *ref);
s32 func_003795D0(void);
s32 script_op_4171B0_0(void);
s32 script_op_4171B0_1(void);
s32 script_op_4171B0_2(void);
s32 script_op_4171B0_3(void);
s32 script_op_4171B0_5(void);
s32 script_op_4171B0_6(void);
s32 script_op_4171B0_11(void);
s32 script_op_4171B0_12(void);
s32 script_op_4171B0_14(void);
s32 script_op_4171B0_15(void);
s32 script_op_4171B0_17(void);
s32 script_op_4171B0_18(void);
s32 func_0037B1A0(void);
s32 script_op_417480_0(void);
s32 func_0037C950(void);
s32 script_op_4174A0_0(void);
s32 script_op_4174A0_1(void);
s32 script_op_4174A0_2(void);
s32 script_op_4174A0_5(void);
s32 script_op_4174A0_6(void);
s32 script_op_4174A0_7(void);
s32 script_op_4174A0_9(void);
s32 script_op_4174A0_10(void);
s32 script_op_4174A0_14(void);
s32 script_op_4174A0_15(void);
}

#ifdef NON_MATCHING
void func_00378090(UnkActor *actor) {
    s32 x = actor->unk124.x;
    if (x >= 0) {
        s32 z = actor->unk124.z;
        if (z >= 0 && (actor->unk11C.x != x || actor->unk11C.z != z)) {
            if (track_check_end(g_stage->entries[actor->entry]->track) != 0) {
                func_00377E30(actor, actor->unk124.x, actor->unk124.z, 3, 0, 0.0f, -1.0f, 0.0f, -1.0f);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_00378090);
#endif

void func_00378140(u8 side, u8 count, u8 rows, u8 cols, s16 x, s16 y, u8 arg6, u8 arg7, u8 clear) {
    UnkBattleObj *obj = g_battle_mgr->objs[side];
    UnkBattleSide *s = g_battle_mgr->sides[side];
    if (clear != 0) {
        memset(s, 0, 0x78);
    }
    s->unk24 = 0;
    s->unk02 = count;
    s->unk04 = rows;
    s->unk00 = count / rows;
    if (count % rows != 0) {
        s->unk00 += 1;
    }
    s->unk08 = arg6;
    s->unk09 = arg7;
    s->unk06 = cols;
    s->unk07 = rows / cols;
    obj->unk1465 = 1;
    obj->unk1466 = 1;
    obj->unk1464 = 1;
    if (rows % cols != 0) {
        s->unk07 += 1;
    }
    s->unk18 = x;
    s->unk1A = y;
}

void func_00378280(u8 side) {
    UnkBattleObj *obj = g_battle_mgr->objs[side];
    memset(g_battle_mgr->sides[side], 0, 0x78);
    obj->unk1464 = 0;
}

#ifdef NON_MATCHING
void func_003782D0(u8 side, s16 a, s16 b, const UnkBytes4 *arg3) {
    UnkBattleSide *s = g_battle_mgr->sides[side];
    s->unk14 = a;
    s->unk16 = b;
    memcpy(&s->unk1C, arg3, 4);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_003782D0);
#endif

void func_00378300(u8 side, s32 i, s16 v) {
    g_battle_mgr->sides[side]->unk6C[i] = v;
}

void func_00378330(u8 side, s32 i) {
    u16 v = g_battle_mgr->sides[side]->unk6C[i];
    if (v != 0xFFFF) {
        snd_channel_play_scaled(v, 0x40, 0, 120.0f);
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_00378390);

INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_00378830);

INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_00378C20);

FogSet::FogSet() {
    fog.instantiate(NULL);
    fog->_mode = IG_GFX_FOG_MODE_LINEAR;
    state.instantiate(NULL);
    set.instantiate(NULL);
    func_00161B00(set->_attributes, fog._ptr);
    func_00161B00(set->_attributes, state._ptr);
    state->setEnabled(false);
}

extern "C" {
void func_00161B00(igAttrList *list, igObject *item);
}

FogSet::~FogSet() {
    state->setEnabled(false);
    fog = NULL;
    state = NULL;
    set = NULL;
}

extern "C" {
void func_00379360(FogSet *fade, const UnkFadeColor *color, s32 arg2, s32 arg3);
}

void func_00379360(FogSet *fade, const UnkFadeColor *color, s32 arg2, s32 arg3) {
    UnkFadeColor c = *color;
    if (arg2 == 0) {
        fade->r = c.r;
        fade->g = c.g;
        fade->b = c.b;
        fade->a = c.a;
        fade->fog->_color.set(c.r, c.g, c.b, 1.0f);
    } else {
        anim_value_start(&fade->r, &c, arg2, 10, arg3);
    }
}

void func_00379400(FogSet *fade, s32 arg1, s32 arg2, f32 x, f32 y) {
    f32 *anim;
    if (arg1 == 0) {
        fade->fogNear = x;
        fade->fogFar = y;
        fade->fog->setRange(x, y);
    } else {
        anim = 0;
        if (anim_value_start(&fade->fogNear, &x, arg1, 7, arg2) != 0) {
            anim = &fade->fogNear;
        }
        if (anim_value_start(&fade->fogFar, &y, arg1, 7, arg2) != 0) {
            anim = &fade->fogFar;
        }
        if (anim != 0) {
            anim_set_callback(anim, func_003794E0, fade);
        }
    }
}

void func_003794E0(void *value, FogSet *fade) {
    fade->flags |= 1;
}

void func_003794F0(FogSet *fade) {
    if (fade->state->_enabled) {
        fade->fog->setRange(fade->fogNear, fade->fogFar);
        fade->fog->_color.set(fade->r, fade->g, fade->b, 1.0f);
        fade->flags &= ~1;
    }
}

s32 func_00379550(s32 *ref, s32 arg) {
    if (*ref != 0) {
        func_00214250((void *)*ref, arg);
        arg = *ref;
    }
    return arg;
}

s32 func_00379590(s32 *ref) {
    s32 v = 0;
    if (*ref != 0) {
        v = **(s32 **)(*(s32 *)(*ref + 0x1C) + 0x10);
        func_00214590((void *)*ref, v);
    }
    return v;
}

s32 func_003795D0(void) {
    return jtbl_004171B0[g_script_data.args[0]]();
}

s32 script_op_4171B0_0(void) {
    return 0x81;
}

s32 script_op_4171B0_1(void) {
    if (flag_test(0x42D) != 0 || (flag_get_number(0x445, 2) & 0xFFFF) == 2) {
        g_script_data.pos += 2;
        return 0x81;
    } else {
        u8 *op = g_script_data.code + g_script_data.pos;
        func_0039FE10(D_00505380, op[0], op[1]);
        g_script_data.pos += 2;
        return 0x81;
    }
}

s32 script_op_4171B0_2(void) {
    return D_00505386 != 0 ? 0x80 : 0x81;
}

s32 script_op_4171B0_3(void) {
    switch (g_script_data.code[g_script_data.pos]) {
    case 0:
        D_00505222.bit0 = 0;
        break;
    case 1:
        D_00505221.bit3 = 0;
        break;
    }
    g_script_data.pos += 1;
    return 1;
}

s32 script_op_4171B0_4(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    UnkBattleObj *obj = g_battle_mgr->objs[op[0]];
    UnkBattleSide *s = g_battle_mgr->sides[op[0]];
    s32 mode = op[1];
    if (mode == 0) {
        s->unk0A = g_actor_set.menu.index;
        s->unk02 = g_actor_set.menu.count;
        s->unk0E = g_actor_set.menu.unk04;
        if (s->unk0A < s->unk0E) {
            s->base = s->unk0A + ((s->unk02 + s->unk06 - 1) / s->unk06) * s->unk06 - s->unk0E;
        } else {
            s->base = s->unk0A - s->unk0E;
        }
    } else if (mode == 1) {
        g_actor_set.menu.index = s->unk0A;
        g_actor_set.menu.unk04 = s->unk0E;
    } else if (mode == 2) {
        s->unk0A = g_actor_set.menu.index;
        s->unk02 = g_actor_set.menu.count;
        if (g_actor_set.menu.index >= s->unk02) {
            g_actor_set.menu.index -= s->unk06;
        }
        s->unk0E = g_actor_set.menu.unk04;
        obj->unk1466 = 0;
        if (s->unk0A < s->unk0E) {
            s->base = s->unk0A + ((s->unk02 + s->unk06 - 1) / s->unk06) * s->unk06 - s->unk0E;
        } else {
            s->base = s->unk0A - s->unk0E;
        }
    } else if (mode == 3) {
        /* nothing here: the game keeps the compare with 3 and branches to the end */
    } else if (mode == 4) {
        g_actor_set.menu.values[2] = s->unk0A;
    } else if (mode == 5) {
        s->unk0A = g_actor_set.menu.values[2];
        s->base = g_actor_set.menu.values[2];
    } else if (mode == 6) {
        D_00503230.current = D_004933B0[g_actor_set.menu.index];
    } else if (mode == 7) {
        s16 top = s->unk0A;
        s16 first = s->unk0E;
        s->base = top - first;
    }
    g_script_data.pos += 2;
    return 1;
}

#ifdef NON_MATCHING
s32 script_op_4171B0_5(void) {
    s32 op = g_script_data.code[g_script_data.pos];
    if (op == 0) {
        D_00505222.bit4 = 0;
    } else if (op == 1) {
        D_00505222.bit4 = 1;
    } else {
        D_00505222.bit4 = 0;
        D_00505222.count = 0;
    }
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_4171B0_5);
#endif

s32 script_op_4171B0_6(void) {
    if (g_script_data.code[g_script_data.pos] == 0) {
        D_00505222.bit5 = 0;
    }
    g_script_data.pos += 1;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_4171B0_7);

INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_4171B0_8);

#ifdef NON_MATCHING
s32 script_op_4171B0_9(void) {
    switch (g_script_data.code[g_script_data.pos]) {
    case 0:
        g_battle_state.players[0].bits1C.bit0 = 1;
        g_battle_state.players[0].bits1C.bit1 = 0;
        g_battle_state.players[0].unk18 = 0;
        break;
    default:
    case 1:
        g_battle_state.players[0].bits1C.bit0 = 0;
        g_battle_state.players[0].bits1C.bit1 = 0;
        g_battle_state.players[0].unk18 = 0;
        g_battle_state.players[1].bits1C.bit0 = 0;
        g_battle_state.players[1].bits1C.bit1 = 0;
        g_battle_state.players[1].unk18 = 0;
        break;
    }
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_4171B0_9);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_4171B0_10);

s32 script_op_4171B0_11(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    g_actor_set.menu.values[op[1]] = g_battle_mgr->sides[op[0]]->unk0A;
    g_script_data.pos += 2;
    return 1;
}

s32 script_op_4171B0_12(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    UnkBattleSide *s = g_battle_mgr->sides[op[0]];
    s->unk0A = g_actor_set.menu.values[op[1]];
    s->base = g_actor_set.menu.values[op[1]];
    g_script_data.pos += 2;
    return 1;
}

s32 script_op_4171B0_13(void) {
    u16 start = g_actor_set.menu.index;
    s32 i;
    for (i = 0; i < g_actor_set.menu.count; i++) {
        g_actor_set.menu.index %= g_actor_set.menu.count;
        if (!(g_board_actors[D_004933B0[g_actor_set.menu.index]].flags & 1)) {
            break;
        }
        g_actor_set.menu.index += 1;
    }
    if (i == g_actor_set.menu.count) {
        g_actor_set.menu.index = start;
    }
    if (g_actor_set.menu.count < 6) {
        g_actor_set.menu.unk04 = 0;
    } else {
        if (g_actor_set.menu.unk04 > g_actor_set.menu.index) {
            g_actor_set.menu.unk04 = g_actor_set.menu.index;
        }
        if (g_actor_set.menu.unk04 + 4 < g_actor_set.menu.index) {
            g_actor_set.menu.unk04 = g_actor_set.menu.index - 4;
        }
    }
    return 1;
}

s32 script_op_4171B0_14(void) {
    g_script_options.unk2_0 = g_script_data.code[g_script_data.pos];
    flag_set(0x4B5);
    g_script_data.pos += 1;
    return 1;
}

s32 script_op_4171B0_15(void) {
    g_script_options.unk2_5 = g_script_data.code[g_script_data.pos];
    g_script_data.pos += 1;
    return 1;
}

#ifdef NON_MATCHING
s32 script_op_4171B0_16(void) {
    AttackSideState *state = &g_attack.attackerState;
    if (state->damage * 100 >= g_attack.target->maxHp * 50 && state->knockedOut == 0) {
        UnkActorInfo *info = g_attack.target->info;
        if (g_battle_state.vars.side != info->owner) {
            if (info->id == 0x115) {
                flag_set(0x4D0);
            } else {
                flag_set(0x4CF);
            }
        }
    }
    if (state->knockedOut != 0) {
        UnkActorInfo *info = g_attack.target->info;
        if (g_battle_state.vars.side != info->owner) {
            if (info->id == 0x115) {
                flag_set(0x4CE);
            } else {
                flag_set(0x4CD);
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_4171B0_16);
#endif

s32 script_op_4171B0_17(void) {
    g_script_data.pos += 1;
    return 1;
}

s32 script_op_4171B0_18(void) {
    g_script_data.pos += 1;
    return 1;
}

#ifdef NON_MATCHING
s32 func_0037B090(void) {
    s32 i = g_script_data.args[1];
    MsgBuf *text = g_battle_mgr->texts[i];
    if (text != 0) {
        msg_buf_clear(text);
    } else {
        text = (MsgBuf *)operator_new(0x1210);
        if (text != 0) {
            text = msg_buf_init(text);
        }
        g_battle_mgr->texts[i] = text;
    }
    text = g_battle_mgr->texts2[i];
    if (text != 0) {
        msg_buf_clear(text);
    } else {
        text = (MsgBuf *)operator_new(0x1210);
        if (text != 0) {
            text = msg_buf_init(text);
        }
        g_battle_mgr->texts2[i] = text;
    }
    return g_battle_screen_ops[g_script_data.args[0]](g_battle_mgr->texts[i], g_battle_mgr->texts2[i], g_script_data.code + g_script_data.pos);
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_0037B090);
#endif

s32 func_0037B1A0(void) {
    return jtbl_00417480[g_script_data.args[0]]();
}

s32 script_op_417480_0(void) {
    s32 id;
    g_script_data.regs[7].w = g_script_data.code[g_script_data.pos];
    id = g_script_data.regs[7].w;
    g_battle_mgr->sides[0]->unk0A = id;
    g_battle_mgr->sides[0]->base = id;
    battle_obj_set_msg(g_battle_mgr->objs[0], 0x31F);
    battle_obj_clear_texts(g_battle_mgr->objs[0]);
    script_op_ring_text(g_battle_mgr->texts[0], g_battle_mgr->texts2[0], 0);
    battle_obj_load_msg(g_battle_mgr->objs[0]);
    g_battle_mgr->objs[0]->flags |= 2;
    g_script_data.pos += 1;
    return 1;
}

extern "C" s32 D_00504110;
extern "C" s32 D_00504118;
extern "C" u16 D_00486652;
extern "C" void scene_light_fade(u8 arg0, u16 arg1);
extern "C" bool func_002A9B80(void);
extern "C" {
extern s32 D_00504120;
void script_op_ring_text_ids(MsgBuf *a, MsgBuf *b, s32 arg);
void func_003563C0(MsgBuf *a, MsgBuf *b, s32 arg);
s32 script_op_417480_2(void);
}
extern "C" s32 script_op_417480_1(void);
/* Script opcode (steps in g_script_data.step): a three-way choice with a 900-frame timeout
 * (D_00504118; the choice D_00504110 starts at 3 when it runs out). Up (0x10) and down (0x40)
 * move it, 0x4000 confirms and stores it in option bits 1-2 of byte 1; then a jump through the
 * table of 16-bit offsets after the opcode, indexed by the choice. */
s32 script_op_417480_1(void) {
    u8 *op = g_script_data.code + g_script_data.pos;

    switch (g_script_data.step) {
    case 0:
        g_script_data.step++;
        D_00504110 = 0;
        D_00504118 = 900;
        break;
    case 1:
        rand_n(3);
        if (--D_00504118 == 0) {
            D_00504110 = 3;
            g_script_data.step++;
        } else if (D_00486652 & 8) {
            snd_channel_play_scaled(1, 0x40, 0, 120.0f);
            g_script_data.step++;
        }
        break;
    case 2:
        g_script_data.pos += (s16)(op[D_00504110 * 2 + 1] << 8 | op[D_00504110 * 2]);
        g_script_data.pos += D_00504110 * 2;
        return 0x81;
    case 3:
        if (D_00486652 & 0x4000) {
            snd_channel_play_scaled(1, 0x40, 0, 120.0f);
            scene_light_fade(0, 0x1E);
            if (D_00504110 > 3) {
                if (D_00504110 == 1) {
                    s32 none = 0;
                    g_script_options.unk1_1 = none;
                } else {
                    g_script_options.unk1_1 = 3;
                }
            } else {
                g_script_options.unk1_1 = D_00504110;
            }
            g_script_data.step++;
        } else {
            if (D_00486652 & 0x10) {
                snd_channel_play_scaled(0, 0x40, 0, 120.0f);
                if (D_00504110 > 0) {
                    D_00504110--;
                } else {
                    D_00504110 = 1;
                }
            }
            if (D_00486652 & 0x40) {
                snd_channel_play_scaled(0, 0x40, 0, 120.0f);
                if (D_00504110 <= 0) {
                    D_00504110++;
                } else {
                    D_00504110 = 0;
                }
            }
        }
        break;
    case 4:
        if (func_002A9B80()) {
            g_script_data.pos += (s16)(op[D_00504110 * 2 + 1] << 8 | op[D_00504110 * 2]);
            g_script_data.pos += D_00504110 * 2;
            return 0x81;
        }
        break;
    }
    return 0x80;
}

#ifdef NON_MATCHING
s32 script_op_417480_2(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 index = g_battle_mgr->sides[0]->unk0A;
    s32 count = flag_test(0x4DC) != 0 ? 6 : 5;

    switch (g_script_data.step) {
    case 0:
        g_battle_mgr->sides[0]->unk0A = g_script_data.regs[7].hu;
        g_script_data.step++;
        break;
    case 1:
        g_script_data.step++;
        D_00504120 = 900;
        break;
    case 2:
        rand_n(3);
        if (--D_00504120 == 0) {
            g_battle_mgr->sides[0]->unk0A = 6;
            g_battle_mgr->sides[0]->base = 6;
            g_script_data.step++;
        } else if (D_00486652 & 0x4008) {
            g_battle_mgr->sides[0]->unk0A = index;
            g_battle_mgr->sides[0]->base = index;
            battle_obj_set_msg(g_battle_mgr->objs[0], 0x31F);
            battle_obj_clear_texts(g_battle_mgr->objs[0]);
            script_op_ring_text(g_battle_mgr->texts[0], g_battle_mgr->texts2[0], 0);
            battle_obj_load_msg(g_battle_mgr->objs[0]);
            g_battle_mgr->objs[0]->flags |= 2;
            g_script_data.step++;
        } else if (D_00486652 & 0x10) {
            snd_channel_play_scaled(0, 0x40, 0, 120.0f);
            if (index > 0) {
                index--;
            } else {
                index = count - 1;
            }
            g_battle_mgr->sides[0]->unk0A = index;
            g_battle_mgr->sides[0]->base = index;
            battle_obj_set_msg(g_battle_mgr->objs[0], 0x31E);
            battle_obj_clear_texts(g_battle_mgr->objs[0]);
            script_op_ring_text_ids(g_battle_mgr->texts[0], g_battle_mgr->texts2[0], 0);
            battle_obj_load_msg(g_battle_mgr->objs[0]);
            g_battle_mgr->objs[0]->flags |= 2;
            g_script_data.step = 10;
        } else if (D_00486652 & 0x41) {
            snd_channel_play_scaled(0, 0x40, 0, 120.0f);
            if (index < count - 1) {
                index++;
            } else {
                index = 0;
            }
            g_battle_mgr->sides[0]->unk0A = index;
            g_battle_mgr->sides[0]->base = index;
            battle_obj_set_msg(g_battle_mgr->objs[0], 0x31F);
            battle_obj_clear_texts(g_battle_mgr->objs[0]);
            func_003563C0(g_battle_mgr->texts[0], g_battle_mgr->texts2[0], 0);
            battle_obj_load_msg(g_battle_mgr->objs[0]);
            g_battle_mgr->objs[0]->flags |= 2;
            g_script_data.step = 10;
        }
        break;
    case 3:
        g_script_data.pos += (s16)(op[index * 2 + 1] << 8 | op[index * 2]);
        g_script_data.pos += index * 2;
        return 0x81;
    case 0x12:
        g_script_data.step = 1;
        break;
    default:
        g_script_data.step++;
        break;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_417480_2);
#endif

extern "C" s32 script_op_417480_3(void);
#ifdef NON_MATCHING
/* Script opcode (steps in g_script_data.step): a five-way choice on the second side's cursor
 * (unk0A, mirrored in base). Right (0x10) and left (0x41) move it with wrap-around and a sound,
 * 0x2000 picks entry 5, 0x4008 confirms; then a jump through the table of 16-bit offsets after
 * the opcode, indexed by the cursor. */
s32 script_op_417480_3(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 index = g_battle_mgr->sides[1]->unk0A;

    switch (g_script_data.step) {
    case 0:
        g_script_data.step++;
        break;
    case 1:
        g_script_data.step++;
        break;
    case 2:
        rand_n(3);
        if (D_00486652 & 0x2000) {
            g_battle_mgr->sides[1]->unk0A = 5;
            g_battle_mgr->sides[1]->base = 5;
            g_script_data.step++;
        } else if (D_00486652 & 0x4008) {
            g_script_data.step++;
        } else if (D_00486652 & 0x10) {
            snd_channel_play_scaled(0, 0x40, 0, 120.0f);
            if (index > 0) {
                index--;
            } else {
                index = 4;
            }
            g_battle_mgr->sides[1]->unk0A = index;
            g_battle_mgr->sides[1]->base = index;
            battle_obj_set_msg(g_battle_mgr->objs[1], 0x290);
            g_script_data.step = 1;
        } else if (D_00486652 & 0x41) {
            snd_channel_play_scaled(0, 0x40, 0, 120.0f);
            if (index < 4) {
                index++;
            } else {
                index = 0;
            }
            g_battle_mgr->sides[1]->unk0A = index;
            g_battle_mgr->sides[1]->base = index;
            battle_obj_set_msg(g_battle_mgr->objs[1], 0x290);
            g_script_data.step = 1;
        }
        break;
    default:
    case 3:
        g_script_data.pos += (s16)(op[index * 2 + 1] << 8 | op[index * 2]);
        g_script_data.pos += index * 2;
        return 0x81;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_417480_3);
#endif

/* The pad state g_pad points to (view of game_2DF9B0's): pressed buttons at 0x102. */
typedef struct UnkPadView {
    /* 0x000 */ char pad000[0x102];
    /* 0x102 */ u16 pressed;
} UnkPadView;

extern "C" {
void snd_queue_command(u32 command);
void script_op_settings_marks(MsgBuf *a, MsgBuf *b, s32 arg);
s32 script_op_417480_4(void);
}
extern "C" UnkPadView *g_pad;
extern "C" u8 g_pads;
extern "C" void func_002AB330(u8 *obj, u8 value);

#ifdef NON_MATCHING
s32 script_op_417480_4(void) {
    s32 index = g_battle_mgr->side184->unk0A;

    switch (g_script_data.step) {
    case 0:
        g_script_data.step++;
        break;
    case 1:
        g_script_data.step++;
        break;
    case 2:
        rand_n(3);
        func_002AB330(&g_pads, 0x10);
        if (g_pad->pressed & 0x2000) {
            g_script_data.step++;
        } else if (g_pad->pressed & 0x40A0) {
            snd_channel_play_scaled(1, 0x40, 0, 120.0f);
            switch (index) {
            case 0:
                g_settings.bit0 = (g_settings.bit0 + 1) & 1;
                snd_queue_command((g_settings.bit0 << 8) + 0x15000000);
                break;
            case 1:
                g_settings.bit1 = (g_settings.bit1 + 1) & 1;
                break;
            case 2:
                g_settings.bit2 = (g_settings.bit2 + 1) & 1;
                break;
            }
            battle_obj_clear_texts(g_battle_mgr->objs[13]);
            script_op_settings_marks(g_battle_mgr->texts[13], g_battle_mgr->texts2[13], 0);
            battle_obj_load_msg(g_battle_mgr->objs[13]);
            g_battle_mgr->objs[13]->flags |= 2;
            g_script_data.step = 1;
        } else if (g_pad->pressed & 0x10) {
            snd_channel_play_scaled(0, 0x40, 0, 120.0f);
            if (index > 0) {
                index--;
            } else {
                index = 2;
            }
            g_battle_mgr->side184->unk0A = index;
            g_battle_mgr->side184->base = index;
            battle_obj_clear_texts(g_battle_mgr->objs[13]);
            script_op_settings_marks(g_battle_mgr->texts[13], g_battle_mgr->texts2[13], 0);
            battle_obj_load_msg(g_battle_mgr->objs[13]);
            g_battle_mgr->objs[13]->flags |= 2;
            g_script_data.step = 1;
        } else if (g_pad->pressed & 0x40) {
            snd_channel_play_scaled(0, 0x40, 0, 120.0f);
            if (index < 2) {
                index++;
            } else {
                index = 0;
            }
            g_battle_mgr->side184->unk0A = index;
            g_battle_mgr->side184->base = index;
            battle_obj_clear_texts(g_battle_mgr->objs[13]);
            script_op_settings_marks(g_battle_mgr->texts[13], g_battle_mgr->texts2[13], 0);
            battle_obj_load_msg(g_battle_mgr->objs[13]);
            g_battle_mgr->objs[13]->flags |= 2;
            g_script_data.step = 1;
        }
        break;
    default:
    case 3:
        return 0x81;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_417480_4);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_417480_5);

INCLUDE_ASM("asm/nonmatchings/game/game_378090", func_0037C660);

s32 func_0037C950(void) {
    return jtbl_004174A0[g_script_data.args[0]]();
}

s32 script_op_4174A0_0(void) {
    UnkBattleSide *s = g_battle_mgr->sides[g_script_data.code[g_script_data.pos]];
    s->unk0A = g_battle_state.vars.stage;
    s->base = g_battle_state.vars.stage;
    s->unk02 = 5;
    s->unk04 = 5;
    g_script_data.pos += 1;
    return 1;
}

s32 script_op_4174A0_1(void) {
    s8 page;
    g_battle_state.vars.stage = g_battle_mgr->sides[g_script_data.code[g_script_data.pos]]->unk0A;
    g_script_data.pos += 1;
    page = g_battle_state.vars.stage;
    g_battle_state.vars.unk149 = page * 5 - 5;
    return 1;
}

s32 script_op_4174A0_2(void) {
    g_battle_state.vars.stage = g_script_data.code[g_script_data.pos];
    g_script_data.pos += 1;
    return 1;
}

/* The 0x118-byte camera entries of g_cam_anims seen from their time field at 0xA8. */
typedef struct UnkCamTime {
    /* 0x00 */ s64 time;
    /* 0x08 */ char pad08[0x110];
} UnkCamTime;

extern "C" UnkCamTime D_00503458[];
extern "C" u8 D_00504128;
extern "C" u8 D_00504130;
extern "C" s32 script_op_4174A0_3(void);
#ifdef NON_MATCHING
/* Script opcode: steps the operand side's cursor through six entries (0x40 back, 0x10 forward)
 * to the next one whose flag 0x35A + entry is set; a move keeps the old and new entry in
 * D_00504128/D_00504130, triples the camera time and takes jump 1 or 2 of the opcode's table;
 * 0x4000 and 0x2000 take jumps 0 and 1 without a move. */
s32 script_op_4174A0_3(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    UnkBattleSide *side = g_battle_mgr->sides[op[0]];
    u8 old = side->unk0A;
    u8 dir = 2;
    s64 *time;

    func_002AB330(&g_pads, 0x12);
    if (g_pad->pressed & 0x40) {
        side->unk0A += 5;
        side->unk0A %= 6;
        while (old != side->unk0A) {
            if (flag_test(side->unk0A + 0x35A)) {
                break;
            }
            side->unk0A += 5;
            side->unk0A %= 6;
        }
        dir = 3;
        side->base = side->unk0A;
    }
    if (g_pad->pressed & 0x10) {
        side->unk0A += 1;
        side->unk0A %= 6;
        while (old != side->unk0A) {
            if (flag_test(side->unk0A + 0x35A)) {
                break;
            }
            side->unk0A += 1;
            side->unk0A %= 6;
        }
        dir = 2;
        side->base = side->unk0A;
    }
    if (side->unk0A != old) {
        D_00504128 = old;
        D_00504130 = side->unk0A;
        time = &D_00503458[g_camera_nodes->current].time;
        *time *= 3.0f;
        g_script_data.pos += dir * 2 + 1;
        g_script_data.pos += (s16)(op[dir * 2 + 2] << 8 | op[dir * 2 + 1]);
        return 1;
    }
    if (g_pad->pressed & 0x4000) {
        g_script_data.pos += 1;
        g_script_data.pos += (s16)(op[2] << 8 | op[1]);
        return 1;
    }
    if (g_pad->pressed & 0x2000) {
        g_script_data.pos += 3;
        g_script_data.pos += (s16)(op[4] << 8 | op[3]);
        return 1;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_4174A0_3);
#endif

extern "C" s32 script_op_4174A0_4(void);
/* Script opcode: puts the operand side's cursor on the stage's entry (unk149) when its flag is
 * set (0x341 + entry, or 0x321 + entry and flag 0x500 while game flags 0x445.. are set), else on
 * the stage's first entry; cursor = entry % 5. */
s32 script_op_4174A0_4(void) {
    s32 flag;
    s32 i;
    s32 cur;
    UnkBattleSide *side = g_battle_mgr->sides[g_script_data.code[g_script_data.pos]];
    s8 page;

    i = 0;
    cur = g_battle_state.vars.unk149;
    flag = g_battle_state.vars.stage * 5 - 4;

    for (; i < 5; i++, flag++) {
        if ((flag_get_number(0x445, 2) & 0xFFFF) == 0) {
            if (flag_test(flag + 0x340) != 0 && cur == flag - 1) {
                g_battle_state.vars.unk149 = flag - 1;
                side->unk0A = g_battle_state.vars.unk149 % 5;
                side->base = g_battle_state.vars.unk149 % 5;
                side->unk02 = 5;
                side->unk04 = 5;
                g_script_data.pos += 1;
                return 1;
            }
        } else {
            if (((u16)flag_test(flag + 0x320) | (u16)flag_test(0x500)) != 0 && cur == flag - 1) {
                g_battle_state.vars.unk149 = flag - 1;
                side->unk0A = g_battle_state.vars.unk149 % 5;
                side->base = g_battle_state.vars.unk149 % 5;
                side->unk02 = 5;
                side->unk04 = 5;
                g_script_data.pos += 1;
                return 1;
            }
        }
    }
    page = g_battle_state.vars.stage;
    g_battle_state.vars.unk149 = page * 5 - 5;
    side->unk0A = g_battle_state.vars.unk149 % 5;
    side->base = g_battle_state.vars.unk149 % 5;
    side->unk02 = 5;
    side->unk04 = 5;
    g_script_data.pos += 1;
    return 1;
}

s32 script_op_4174A0_5(void) {
    s8 row = g_battle_mgr->sides[g_script_data.code[g_script_data.pos]]->unk0A;
    s8 page = g_battle_state.vars.stage;
    g_battle_state.vars.unk149 = row + page * 5 - 5;
    g_script_data.pos += 1;
    return 1;
}

s32 script_op_4174A0_6(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i = g_battle_state.vars.unk149 * 2;
    g_script_data.pos += (op[i + 1] << 8) | op[i];
    g_script_data.pos += i;
    return 1;
}

s32 script_op_4174A0_7(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    if ((flag_get_number(0x445, 2) & 0xFFFF) == 0 && flag_test(g_battle_state.vars.unk149 + 0x321) != 0) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    } else {
        g_script_data.pos += 2;
        return 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_4174A0_8);

s32 script_op_4174A0_9(void) {
    g_battle_state.vars.unk149 = g_script_data.code[g_script_data.pos];
    g_script_data.pos += 1;
    return 1;
}

#ifdef NON_MATCHING
s32 script_op_4174A0_10(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 i = g_battle_state.vars.stage * 2;

    g_script_data.pos += i;
    g_script_data.pos += (s16)((op[i + 1] << 8) | op[i]);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_4174A0_10);
#endif

#ifdef NON_MATCHING
s32 script_op_4174A0_11(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    g_chance[0].percent = op[0];
    g_chance[1].percent = op[1];
    if (randomBelow(100) < g_chance[0].percent) {
        g_chance[0].failed = 0;
    } else {
        g_chance[0].failed = 1;
    }
    if (randomBelow(100) < g_chance[1].percent) {
        g_chance[1].failed = 0;
    } else {
        g_chance[1].failed = 1;
    }
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_4174A0_11);
#endif

#ifdef NON_MATCHING
s32 script_op_4174A0_12(void) {
    s32 i;
    D_005051B0[0] = 0;
    D_005051B0[1] = 0;
    D_005051B0[2] = 1;
    D_005051B0[3] = 0;
    D_005051B0[4] = 2;
    D_005051B0[5] = 0;
    D_005051B0[6] = 3;
    D_005051B0[7] = 0;
    D_005051B0[8] = 4;
    D_005051B0[9] = 0;
    D_005051B0[10] = 5;
    D_005051B0[11] = 0;
    D_005051B0[12] = 6;
    D_005051B0[13] = 0;
    D_005051B0[14] = 7;
    D_005051B0[15] = 0;
    for (i = 0; i < 30; i++) {
        u8 *p = &D_005051B0[randomBelow(8) * 2];
        u8 v = *p;
        *p = D_005051B0[0];
        D_005051B0[0] = v;
    }
    D_005051C0 = 0;
    D_005051C1 = 7;
    D_005051C2 = 0;
    D_005051C3 = 0;
    D_005051C4 = 0;
    D_005051C5 = 5;
    D_005051C8 = 20.0f;
    D_005051CE = 0;
    D_005051CF = 0;
    g_battle_state.vars.bits18A.bit1 = 0;
    if (randomBelow(100) < 70) {
        flag_set(0x4AA);
    } else {
        flag_clear(0x4AA);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_4174A0_12);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_4174A0_13);

s32 script_op_4174A0_14(void) {
    D_005051C4 += 1;
    return 1;
}

s32 script_op_4174A0_15(void) {
    D_005051C4 = g_script_data.code[g_script_data.pos];
    g_script_data.pos += 1;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_378090", script_op_4174A0_16);

