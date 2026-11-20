#include "common.h"
#include "game/shop.h"
#include "game/scriptstate.h"
#include "game/actor.h"
#include "game/battle.h"

/* Event-script opcode handlers of the card shop and deck screens, and the 32-bit set of actors
 * at g_actor_set (docs/game-engine.md, "Event scripts").
 * Compiled as C++, so the func_XXXXXXXX names are declared extern "C" below. */

#include "game/worldpos.h"
struct BoardView;
extern "C" {
extern BoardView *g_board;
s8 board_cell_height_at(BoardView *board, UnkWorldPos pos);
void func_002B03F0(UnkActor *actor, igVec4f *pos, s32 time, s32 flags);
void func_002B0870(UnkActor *actor, igVec4f *rot, s32 time, s32 flags);
void __dt__7IntNodeFv(void *node, s32 flags);
s32 intlist_append(void *list, s32 value);
extern u16 g_current_song;
extern u8 D_0049D6BA;
extern u8 D_0049D6BB;
}
extern "C" {
u8 *msg_get(MsgTable *table, s32 group, u16 n, s32 *size);
}
/* The record D_004934B4 points to (game_34A070's UnkShopStats). */
typedef struct UnkFlagsObj UnkFlagsObj;

/* The pad state g_pad points to (view): buttons pressed at 0x102. */
typedef struct UnkPadState {
    /* 0x000 */ char pad000[0x102];
    /* 0x102 */ u16 pressed;
} UnkPadState;

extern "C" {

extern s32 (*jtbl_00459650[])(void);
extern s32 D_004FE87C;
extern void *D_004934B0;
extern char D_004900B8[];
extern char D_00490CE8[];
extern char D_00492650[];
extern char D_00492790[];
extern char D_00492858[];

void *operator_new(u32 size);
void func_0014F610(void *p);
inline void release(void *p) {
    if (p != NULL) {
        func_0014F610(p);
    }
}
extern UnkFlagsObj g_pads;
extern UnkPadState *g_pad;
extern u8 D_005051AA;
extern u8 g_card_data[][0x1C];
void flag_set(u16 flag);
s32 intlist_get(void *list, s32 i);
void *__ct__12UnkActorBaseFv(void *object);
void *__ct__7IntListFv(void *list);
void __dt__7IntListFv(void *list, s32 flags);
void actor_set_card(UnkActor *actor, s32 arg1, s32 arg2);
u16 func_0039B000(UnkActor *actor);
extern u16 g_selected_actor;
void func_002AB330(UnkFlagsObj *obj, u8 value);
void snd_channel_play_scaled(s32 a, s32 b, s32 c, f32 d);
void *memset(void *p, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);
s32 func_002B17D0(s32 a, s32 b, s32 c);
s32 flag_test(u16 flag);
s32 flag_get_number(u16 first, u16 count);
s32 actor_resolve_code(s32 code, s32 start);
s32 func_0037C660(void);
void actor_mask_cells(s64 *set, u8 *range, s32 on);
void actor_mask_rect(s64 *set, s32 x0, s32 y0, s32 x1, s32 y1, s32 on);
s32 script_op_4594B0_32(void); s32 script_op_4594B0_33(void); s32 script_op_4594B0_34(void); s32 script_op_4594B0_35(void);
s32 script_op_4594B0_36(void); s32 script_op_4594B0_37(void); s32 script_op_4594B0_38(void); s32 script_op_4594B0_39(void);
s32 script_op_4594B0_40(void); s32 script_op_4594B0_41(void); s32 script_op_4594B0_42(void); s32 script_op_4594B0_43(void);
s32 script_op_4594B0_44(void); s32 script_op_4594B0_45(void); s32 script_op_4594B0_46(void); s32 script_op_4594B0_47(void);
s32 script_op_4594B0_48(void); s32 script_op_4594B0_49(void); s32 script_op_4594B0_50(void); s32 script_op_4594B0_51(void);
s32 script_op_4594B0_52(void); s32 script_op_4594B0_53(void); s32 script_op_4594B0_54(void); s32 script_op_4594B0_55(void);
s32 script_op_4594B0_56(void); s32 script_op_4594B0_57(void); s32 script_op_4594B0_58(void); s32 script_op_4594B0_59(void);
s32 script_op_4594B0_60(void); s32 script_op_4594B0_61(void); s32 script_op_4594B0_62(void); s32 script_op_4594B0_63(void);
s32 script_op_4594B0_64(void); s32 script_op_4594B0_65(void); s32 script_op_4594B0_66(void); s32 script_op_4594B0_67(void);
s32 script_op_4594B0_68(void); s32 script_op_4594B0_69(void); s32 script_op_4594B0_70(void); s32 script_op_4594B0_71(void);
s32 script_op_4594B0_72(void); s32 script_op_4594B0_73(void); s32 script_op_4594B0_74(void); s32 script_op_4594B0_75(void);
s32 script_op_4594B0_76(void); s32 script_op_4594B0_77(void); s32 script_op_4594B0_78(void); s32 script_op_4594B0_79(void);
s32 script_op_actorset(void); s32 script_op_459650_0(void); s32 script_op_459650_1(void); s32 script_op_459650_2(void);
s32 script_op_459650_3(void); s32 script_op_459650_4(void); s32 script_op_459650_5(void); s32 script_op_459650_6(void);
s32 script_op_459650_7(void); s32 script_op_459650_8(void); s32 script_op_459650_9(void); s32 script_op_459650_10(void);
s32 script_op_459650_11(void); s32 script_op_459650_12(void); s32 script_op_459650_13(void); s32 script_op_459650_14(void);

}

s32 script_op_4594B0_32(void) {
    D_004FE87C = func_002B17D0(0, 0x16, 0x384);
    return 1;
}

extern "C" {
s32 func_002B1F30(s32 handle);
u8 *func_002B1EA0(s32 handle);
void *func_0014F490(u32 size, s32 arg1);
s32 func_0032ACF0(UnkActor *actor, s32 kind, s32 *arg, u8 *data, s32 state, u8 *file);
extern UnkActor D_00502FF0;
extern u8 *D_00504160;
extern void *D_004FE900;
}

/* The 0x1000-byte buffer a loaded script is copied to, allocated on first use. */
static inline void *scriptBuffer(void) {
    if (D_004FE900 == NULL) {
        D_004FE900 = func_0014F490(0x1000, 1);
    }
    return D_004FE900;
}
#ifdef NON_MATCHING
/* Loads a script file (handle D_004FE87C) in steps and runs it on D_00502FF0 (op[0] 0), or calls the
 * script copied to buf1, pushing the return address (op[0] not 0). */
s32 script_op_4594B0_33(void) {
    UnkActor *actor = &D_00502FF0;

    if (g_script_data.code[g_script_data.pos] == 0) {
        switch (g_script_data.step) {
        case 0:
            if (func_002B1F30(D_004FE87C) == 0) {
                break;
            }
            g_script_data.step++;
        case 1: {
            s32 start;
            s32 end;

            D_00504160 = func_002B1EA0(D_004FE87C);
            start = ((s32 *)D_00504160)[0];
            end = ((s32 *)D_00504160)[1] + 4;
            memcpy(scriptBuffer(), start + D_00504160, end - start);
            g_script_data.step++;
            g_script_data.regs[1].w = 0;
            break;
        }
        case 2: {
            s32 arg;
            u8 *data = D_00504160 + (((s32 *)D_00504160)[1] + 4);

            data += *(s32 *)data;
            arg = actor->info->id | 0x160000;
            g_script_data.regs[1].w = func_0032ACF0(actor, 3, &arg, data,
                                                g_script_data.regs[1].w, D_00504160);
            if (g_script_data.regs[1].w == -1) {
                release(D_00504160);
                g_script_data.pos += 1;
                return 1;
            }
            break;
        }
        }
        return 0x80;
    } else {
        u8 *buf;

        memcpy(g_script_data.buf1, D_004FE900, 0x1000);
        release(D_004FE900);
        D_004FE900 = NULL;
        buf = (u8 *)g_script_data.buf1;
        g_script_data.stack[g_script_data.depth++] = g_script_data.code + g_script_data.pos + 1;
        g_script_data.code = buf + (buf[0] | buf[1] << 8 | buf[2] << 16 | buf[3] << 24);
        g_script_data.pos = 0;
        return 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_4594B0_33);
#endif

#ifdef NON_MATCHING
/* Takes op[1] percent off the target's value at 8 (op[0] 0), or sets the amount to op[1..2] (op[0]
 * 1), at most the value. */
s32 script_op_4594B0_34(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    UnkActor *target = g_attack.target;

    switch (op[0]) {
    case 0: {
        s32 value = target->info->hp;

        g_script_data.pos += 2;
        g_attack.attackerState.damage = value - op[1] * value / 100;
        break;
    }
    case 1:
        g_attack.attackerState.damage = (op[2] << 8) | op[1];
        if (target->info->hp < g_attack.attackerState.damage) {
            g_attack.attackerState.damage = target->info->hp;
        }
        g_script_data.pos += 3;
        break;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_4594B0_34);
#endif

#ifdef NON_MATCHING
s32 script_op_4594B0_35(void) {
    UnkActorInfo *info = g_attack.target->info;

    info->hp -= g_attack.attackerState.damage;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_4594B0_35);
#endif

s32 script_op_4594B0_36(void) {
    if (flag_test(0x492) != 0) {
        g_battle_state.players[0].money = 0x1F4;
    }
    D_004934B0 = operator_new(0x5A0);
    memset(D_004934B0, 0, 0x5A0);
    D_004934B4 = (UnkShopStats *)operator_new(0x22);
    memset(D_004934B4, 0, 0x22);
    D_004934B8 = (u16 *)operator_new(0xAF0);
    memset(D_004934B8, 0, 0xAF0);
    D_004934BC = (UnkShopEntry *)operator_new(0x20D0);
    memset(D_004934BC, 0, 0x20D0);
    return 1;
}

s32 script_op_4594B0_37(void) {
    if (D_004934B0 != NULL) {
        release(D_004934B0);
    }
    D_004934B0 = NULL;
    if (D_004934B4 != NULL) {
        release(D_004934B4);
    }
    D_004934B4 = NULL;
    if (D_004934B8 != NULL) {
        release(D_004934B8);
    }
    D_004934B8 = NULL;
    if (D_004934BC != NULL) {
        release(D_004934BC);
    }
    D_004934BC = NULL;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_4594B0_38);

INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_4594B0_39);

INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_4594B0_40);

s32 script_op_4594B0_41(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    s32 count = D_004934B4->unk1C;

    if (count > 0) {
        g_script_data.pos += 2;
        return 1;
    }
    g_script_data.pos += (s16)((op[1] << 8) | op[0]);
    return 1;
}

#ifdef NON_MATCHING
s32 script_op_4594B0_42(void) {
    s32 count = 0;
    s32 i;

    for (i = 0; i < 0x578; i++) {
        if (g_battle_state.parts[i].present && !g_battle_state.parts[i].flag12) {
            D_004934B8[count] = i;
            count++;
        }
    }
    g_actor_set.menu.index = 0;
    g_actor_set.menu.unk10 = 0;
    g_actor_set.menu.unk04 = 0;
    g_actor_set.menu.amount = 0;
    g_actor_set.menu.count = count;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_4594B0_42);
#endif

#ifdef NON_MATCHING
s32 script_op_4594B0_43(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    UnkTempActor temp;
    s32 id;
    void *list;
    u32 price;
    s32 on = 0;
    UnkShopEntry *entry;

    __ct__12UnkActorBaseFv((u8 *)&temp);
    list = temp.list;
    __ct__7IntListFv(list);
    id = D_004934B8[g_actor_set.menu.index];
    temp.info = &temp.infoData;
    temp.info->level = g_battle_state.parts[id].unk0_8;
    actor_set_card((UnkActor *)&temp, id / 5, 1);
    price = func_0039B000((UnkActor *)&temp);
    entry = &D_004934BC[id];
    if (!entry->flags.bit1) {
        if (D_004934B4->unk1A + D_004934B4->unk18 - D_004934B4->unk1C < 11) {
            snd_channel_play_scaled(3, 0x40, 0, 120.0f);
            g_script_data.pos += (s16)(op[1] << 8 | op[0]);
            __dt__7IntListFv(list, -1);
            return 1;
        }
        entry->flags.bit1 = 1;
        D_004934BC[id].flags.bit2 = 1;
        D_004934B4->unk1C++;
        g_actor_set.menu.amount += price;
        snd_channel_play_scaled(1, 0x40, 0, 120.0f);
        g_script_data.pos += 2;
        __dt__7IntListFv(list, -1);
    } else {
        entry->flags.bit1 = on;
        D_004934BC[id].flags.bit2 = 1;
        D_004934B4->unk1C--;
        g_actor_set.menu.amount -= price;
        snd_channel_play_scaled(2, 0x40, 0, 120.0f);
        g_script_data.pos += 2;
        __dt__7IntListFv(list, -1);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_4594B0_43);
#endif

#ifdef NON_MATCHING
s32 script_op_4594B0_44(void) {
    s32 i;

    for (i = 0; i < 0x32; i++) {
        if (g_battle_state.items[i].present) {
            if (D_004934BC[g_battle_state.items[i].sub + g_battle_state.items[i].id * 5].flags.bit1 == 1) {
                g_battle_state.items[i].present = 0;
            }
        }
    }
    for (i = 0; i < 0x578; i++) {
        if (D_004934BC[i].flags.bit1 == 1) {
            g_battle_state.parts[i].present = 0;
            g_battle_state.parts[i].flag12 = 0;
        }
    }
    g_battle_state.players[0].money += g_actor_set.menu.amount;
    if (99999 < g_battle_state.players[0].money) {
        g_battle_state.players[0].money = 99999;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_4594B0_44);
#endif

s32 script_op_4594B0_45(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    if (g_actor_set.menu.index == g_actor_set.menu.unk10) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    g_actor_set.menu.unk10 = g_actor_set.menu.index;
    g_script_data.pos += 2;
    return 1;
}

s32 script_op_4594B0_46(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    if (flag_test(0x463) != 0 && D_004934B4->unk1C + D_004934B4->unk1A + D_004934B4->unk18 < 10) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    } else {
        g_script_data.pos += 2;
        return 1;
    }
}

s32 script_op_4594B0_47(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 i;
    s32 count = 0;

    for (i = 0; i < 0x578; i++) {
        if (g_battle_state.parts[i].present && g_battle_state.parts[i].flag12) {
            count++;
        }
    }
    if (count <= 0) {
        g_script_data.pos += (s16)((op[1] << 2) | op[0]);
        return 1;
    } else {
        g_script_data.pos += 2;
        return 1;
    }
}

s32 script_op_4594B0_48(void) {
    D_004934B4 = (UnkShopStats *)operator_new(0x22);
    memset(D_004934B4, 0, 0x22);
    D_004934B8 = (u16 *)operator_new(0xAF0);
    memset(D_004934B8, 0, 0xAF0);
    D_004934BC = (UnkShopEntry *)operator_new(0x20D0);
    memset(D_004934BC, 0, 0x20D0);
    return 1;
}

s32 script_op_4594B0_49(void) {
    if (D_004934B4 != NULL) {
        release(D_004934B4);
    }
    D_004934B4 = NULL;
    if (D_004934B8 != NULL) {
        release(D_004934B8);
    }
    D_004934B8 = NULL;
    if (D_004934BC != NULL) {
        release(D_004934BC);
    }
    D_004934BC = NULL;
    return 1;
}

#ifdef NON_MATCHING
s32 script_op_4594B0_50(void) {
    s32 i;

    g_actor_set.menu.index = 0;
    g_actor_set.menu.unk10 = 0;
    g_actor_set.menu.unk04 = 0;
    g_actor_set.menu.amount = 0;
    g_actor_set.menu.count = 0;
    g_actor_set.menu.values[0] = 0;
    memset(D_004934B4, 0, 0x22);
    for (i = 0; i < 0x578; i++) {
        if (g_battle_state.parts[i].present) {
            u8 *record = g_card_data[i / 5];

            if (g_battle_state.parts[i].flag12) {
                D_004934B4->unk00[record[1] & 0xF]++;
                D_004934B4->unk18++;
            } else {
                D_004934B4->unk08[record[1] & 0xF]++;
                D_004934B4->unk1A++;
            }
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_4594B0_50);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_4594B0_51);

s32 script_op_4594B0_52(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 old = g_actor_set.menu.values[0];
    u16 *pressed;

    func_002AB330(&g_pads, 0x10);
    pressed = &g_pad->pressed;
    if (*pressed & 0x400) {
        s32 cur = g_actor_set.menu.values[0];

        if (cur > 0) {
            g_actor_set.menu.values[0] = cur - 1;
        } else {
            g_actor_set.menu.values[0] = 7;
        }
    }
    if (*pressed & 0x800) {
        s32 next = g_actor_set.menu.values[0] + 1;

        if (next < 8) {
            g_actor_set.menu.values[0] = next;
        } else {
            g_actor_set.menu.values[0] = 0;
        }
    }
    if ((u8)old != g_actor_set.menu.values[0]) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    } else {
        g_script_data.pos += 2;
        return 1;
    }
}

s32 script_op_4594B0_53(void) {
    func_002AB330(&g_pads, 0x10);
    if (g_pad->pressed & 0x400) {
        s32 cur = g_actor_set.menu.values[1];

        if (cur > 0) {
            g_actor_set.menu.values[1] = cur - 1;
        } else {
            g_actor_set.menu.values[1] = 4;
        }
        snd_channel_play_scaled(0, 0x40, 0, 120.0f);
    }
    if (g_pad->pressed & 0x800) {
        if (g_actor_set.menu.values[1] + 1 < 5) {
            g_actor_set.menu.values[1] = g_actor_set.menu.values[1] + 1;
        } else {
            g_actor_set.menu.values[1] = 0;
        }
        snd_channel_play_scaled(0, 0x40, 0, 120.0f);
    }
    return 1;
}

#ifdef NON_MATCHING
s32 script_op_4594B0_54(void) {
    s32 id = D_004934B8[g_actor_set.menu.index];
    UnkBattleItem *item = &g_battle_state.items[g_actor_set.menu.values[2] + g_actor_set.menu.values[1] * 10];
    s32 on = 0;

    if (item->present) {
        g_battle_state.parts[item->sub + item->id * 5].flag12 = on;
        item->present = on;
    }
    if (id != 0xFFFF) {
        snd_channel_play_scaled(1, 0x40, 0, 120.0f);
        item->present = 1;
        item->id = id / 5;
        item->level = g_battle_state.parts[id].unk0_8;
        item->unk2_4 = g_battle_state.parts[id].unk0_1;
        item->sub = id % 5;
        g_battle_state.parts[id].flag12 = 1;
    } else {
        snd_channel_play_scaled(2, 0x40, 0, 120.0f);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_4594B0_54);
#endif

s32 script_op_4594B0_55(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 on = 0;
    s32 index = g_actor_set.menu.values[2] + g_actor_set.menu.values[1] * 10;
    s32 id = D_004934B8[g_actor_set.menu.index];

    func_002AB330(&g_pads, 0x10);
    if (!(g_pad->pressed & 0x1000)) {
        g_script_data.pos += 3;
        return 1;
    }
    if (op[2] == 0) {
        if (g_battle_state.items[index].present) {
            on = 1;
        }
    } else if (id != 0xFFFF) {
        on = 1;
    }
    if (on) {
        snd_channel_play_scaled(1, 0x40, 0, 120.0f);
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    } else {
        snd_channel_play_scaled(3, 0x40, 0, 120.0f);
        g_script_data.pos += 3;
        return 1;
    }
}

#ifdef NON_MATCHING
s32 script_op_4594B0_56(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 count = 0;
    u8 first = 1;
    u8 last = 0x10;
    u8 side = op[0];
    s32 i;

    if (side == 1) {
        first += 0x10;
        last += 0x10;
    }
    for (i = first; i < last; i++) {
        if (g_board_actors[i].flags & 1) {
            count++;
        }
    }
    if ((u8)count * 2 < g_battle_state.players[side].unk0F) {
        g_script_data.pos += 1;
        g_script_data.pos += (u16)((op[2] << 8) | op[1]);
        return 1;
    } else {
        g_script_data.pos += 3;
        return 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_4594B0_56);
#endif

s32 script_op_4594B0_57(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 count = 0;
    u8 first = 1;
    u8 side = op[0];
    u8 last = 0x10;
    s32 i;

    if (side == 1) {
        first += 0x10;
        last += 0x10;
    }
    for (i = first; i < last; i++) {
        if (g_board_actors[i].flags & 1) {
            count++;
        }
    }
    if (g_battle_state.players[side].unk0F - 1 - count >= op[1]) {
        g_script_data.pos += 2;
        g_script_data.pos += (u16)((op[3] << 8) | op[2]);
        return 1;
    } else {
        g_script_data.pos += 4;
        return 1;
    }
}

#ifdef NON_MATCHING
s32 script_op_4594B0_58(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 on = 0;
    u8 mode = op[4];
    s32 have = g_battle_state.vars.playHours;
    s32 want = (u16)((op[3] << 8) | op[2]);

    switch (mode & 0x7F) {
    case 0:
        if (have == want) {
            on = 1;
        }
        break;
    case 1:
        if (have >= want) {
            on = 1;
        }
        break;
    case 2:
        if (want >= have) {
            on = 1;
        }
        break;
    case 3:
        if (want < have) {
            on = 1;
        }
        break;
    case 4:
        if (have < want) {
            on = 1;
        }
        break;
    }
    if (mode & 0x80) {
        if (on) {
            g_script_data.pos += (s16)((op[1] << 8) | op[0]);
            return 1;
        }
    } else {
        if (!on) {
            g_script_data.pos += (s16)((op[1] << 8) | op[0]);
            return 1;
        }
    }
    g_script_data.pos += 6;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_4594B0_58);
#endif

#ifdef NON_MATCHING
s32 script_op_4594B0_59(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 count = 0;
    u8 on = 0;
    s32 i;
    s32 id = (u16)((op[3] << 8) | op[2]);
    u8 mode = op[4];
    u8 want = op[5];

    for (i = 0; i < 50; i++) {
        if (g_battle_state.items[i].present && g_battle_state.items[i].id == id) {
            count++;
        }
    }
    switch (mode & 0x7F) {
    case 0:
        if (count == want) {
            on = 1;
        }
        break;
    case 1:
        if (count >= want) {
            on = 1;
        }
        break;
    case 2:
        if (want >= count) {
            on = 1;
        }
        break;
    case 3:
        if (want < count) {
            on = 1;
        }
        break;
    case 4:
        if (count < want) {
            on = 1;
        }
        break;
    }
    if (mode & 0x80) {
        if (on) {
            g_script_data.pos += (s16)((op[1] << 8) | op[0]);
            return 1;
        }
    } else {
        if (!on) {
            g_script_data.pos += (s16)((op[1] << 8) | op[0]);
            return 1;
        }
    }
    g_script_data.pos += 6;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_4594B0_59);
#endif

#ifdef NON_MATCHING
s32 script_op_4594B0_60(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 count = 0;
    u8 on = 0;
    s32 i;
    s32 card = (u16)((op[3] << 8) | op[2]);
    u8 mode = op[4];
    u8 want = op[5];

    for (i = card * 5; i < (card + 1) * 5; i++) {
        if (g_battle_state.parts[i].present) {
            count++;
        }
    }
    switch (mode & 0x7F) {
    case 0:
        if (count == want) {
            on = 1;
        }
        break;
    case 1:
        if (count >= want) {
            on = 1;
        }
        break;
    case 2:
        if (want >= count) {
            on = 1;
        }
        break;
    case 3:
        if (want < count) {
            on = 1;
        }
        break;
    case 4:
        if (count < want) {
            on = 1;
        }
        break;
    }
    if (mode & 0x80) {
        if (on) {
            g_script_data.pos += (s16)((op[1] << 8) | op[0]);
            return 1;
        }
    } else {
        if (!on) {
            g_script_data.pos += (s16)((op[1] << 8) | op[0]);
            return 1;
        }
    }
    g_script_data.pos += 6;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_4594B0_60);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_4594B0_61);

#ifdef NON_MATCHING
s32 script_op_4594B0_62(void) {
    s32 i;
    s32 found = 0;

    for (i = 0; i < 0x10; i++) {
        if (flag_test(i + 0x3E0) != 0) {
            found = 1;
            break;
        }
    }
    for (i = 0; i < 0x10; i++) {
        if (flag_test(i + 0x3A0) != 0 && flag_test(i + 0x3E0) == 0) {
            if (!found) {
                flag_set(0x385);
            } else {
                flag_set(0x386);
            }
        }
    }
    for (i = 0; i < 0x20; i++) {
        if (flag_test(i + 0x3A0) != 0) {
            flag_set(i + 0x3E0);
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_4594B0_62);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_4594B0_63);

#ifdef NON_MATCHING
s32 script_op_4594B0_64(void) {
    u16 shown = 0;
    u16 owned = 0;
    u8 *op = g_script_data.code + g_script_data.pos;
    u16 total = 0;
    u16 *ids = (u16 *)msg_get(g_battle_mgr->msgs, 9, 8, NULL);
    s32 i;
    s32 j;

    for (i = 0; i < 0x118; i++) {
        u16 id = ids[i];

        if (id == 0xFFFF) {
            break;
        }
        if ((g_card_data[id][1] & 0xF) == g_actor_set.menu.values[0]) {
            D_004934B8[shown] = 0xFFFF;
            for (j = 0; j < 5; j++) {
                if (g_battle_state.parts[id * 5 + j].present) {
                    owned++;
                    D_004934B8[shown] = id;
                    break;
                }
            }
            shown++;
        } else {
            for (j = 0; j < 5; j++) {
                if (g_battle_state.parts[id * 5 + j].present) {
                    owned++;
                    break;
                }
            }
        }
        total++;
    }
    D_004934B4->unk1E = owned;
    D_004934B4->unk20 = total;
    if (op[0] == 0) {
        g_actor_set.menu.index = 0;
        g_actor_set.menu.count = shown;
    } else {
        g_actor_set.menu.count = shown;
        while (g_actor_set.menu.index >= g_actor_set.menu.count) {
            g_actor_set.menu.index = g_actor_set.menu.count - 1;
        }
    }
    g_script_data.pos++;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_4594B0_64);
#endif

s32 script_op_4594B0_65(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 id = D_004934B8[g_actor_set.menu.index];

    if (id != 0xFFFF) {
        g_script_data.regs[0].w = op[0];
        g_script_data.regs[1].w = id;
        g_script_data.regs[2].w = g_battle_state.vars.side;
    } else {
        g_script_data.pos += 1;
        g_script_data.pos += (s16)((op[2] << 8) | op[1]);
        return 1;
    }
    g_script_data.pos += 3;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_4594B0_66);

#ifdef NON_MATCHING
s32 script_op_4594B0_67(void) {
    s32 i;
    UnkActor *actor;

    for (i = 0; i < 0x20; i++) {
        if ((actor = &g_board_actors[i])->flags & 1) {
            actor->info->bits10.bit2 = 1;
            actor->info->x = (u8)(actor->cur.pos.x / 10.0f);
            actor->info->z = (u8)(actor->cur.pos.z / 10.0f);
            actor->info->unk20 = intlist_get(&actor->list, 0);
            actor->info->unk22 = intlist_get(&actor->list, 1);
        } else {
            actor->info->bits10.bit2 = 0;
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_4594B0_67);
#endif

#ifdef NON_MATCHING
s32 script_op_4594B0_68(void) {
    s32 i;
    UnkActor *actor;

    for (i = 0; i < 0x20; i++) {
        if ((actor = &g_board_actors[i])->info->bits10.bit2) {
            igVec4f pos;
            f32 scale;

            actor->flags |= 0x8000;
            actor_set_card(actor, actor->info->id, 0);
            pos.x = actor->info->x * 10 + 5;
            pos.z = actor->info->z * 10 + 5;
            pos.y = 0.0f;
            BoardView *board = g_board;
            UnkWorldPos copy(pos);
            pos.y = 1.25f * board_cell_height_at(board, copy);
            func_002B03F0(actor, &pos, 0, 0);
            igVec4f rot;
            rot.x = 0.0f;
            rot.y = 0.0f;
            rot.z = 0.0f;
            rot.w = 1.0f;
            func_002B0870(actor, &rot, 0, 0);
            scale = (u32)(u16)actor->info->unk12 / 100.0f;
            actor->cur.scale.x = scale;
            actor->cur.scale.y = scale;
            actor->cur.scale.z = actor->cur.scale.x;
            actor->cur.scale.w = 1.0f;
            __dt__7IntNodeFv(actor->list.head, 1);
            actor->list.head = NULL;
            actor->list.count = 0;
            intlist_append(&actor->list, (actor->info->unk20 | 0x10000) & 0x7FFFFFFF);
            intlist_append(&actor->list, (actor->info->unk22 | 0x10000) & 0x7FFFFFFF);
        } else {
            actor->flags &= ~0x8000;
        }
    }
    s32 v = g_current_song;
    D_0049D6BB = v;
    D_0049D6BA = v >> 8;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_4594B0_68);
#endif

#ifdef NON_MATCHING
s32 script_op_4594B0_69(void) {
    u8 *op = g_script_data.code;
    AttackSideState *side;
    UnkActor *target;
    s32 kind;

    op += g_script_data.pos;
    side = &g_attack.attackerState;
    target = g_attack.target;
    kind = op[0];

    if (kind == 0 && g_battle_state.vars.side == 0 && side->knockedOut != 0 && target->info->id == 0x115) {
        g_script_data.pos += 1;
        g_script_data.pos += (s16)((op[2] << 8) | op[1]);
        return 1;
    }
    if (kind == 0x81 && (u16)flag_get_number(0x445, 2) == 2 && g_battle_state.vars.side == 1 && side->knockedOut != 0 && target->info->id == 0x115) {
        g_script_data.pos += 1;
        g_script_data.pos += (s16)((op[2] << 8) | op[1]);
        return 1;
    }
    g_script_data.pos += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_4594B0_69);
#endif

#ifdef NON_MATCHING
/* Script opcode: jumps when the attacker's state has unk15 set, the target is not card 0x115 and
 * exactly one actor of the side's range is on the board (operand 0: side 0, actors 17-26;
 * operand 0x81: side 1 with game flags 0x445.. at 2, actors 1-10). */
s32 script_op_4594B0_70(void) {
    u8 *op = g_script_data.code;
    s32 kind;
    AttackSideState *state;
    UnkActor *target;
    s32 i;
    s32 count;

    op += g_script_data.pos;
    kind = op[0];
    target = g_attack.target;
    state = &g_attack.attackerState;

    if (kind == 0 && g_battle_state.vars.side == 0 && state->knockedOut != 0 && target->info->id != 0x115) {
        count = 0;
        for (i = 0x11; i < 0x1B; i++) {
            if (g_board_actors[i].flags & 1) {
                count++;
            }
        }
        if (count == 1) {
            g_script_data.pos += 1;
            g_script_data.pos += (s16)((op[2] << 8) | op[1]);
            return 1;
        }
    }
    if (kind == 0x81 && (flag_get_number(0x445, 2) & 0xFFFF) == 2 && g_battle_state.vars.side == 1 &&
        state->knockedOut != 0 && target->info->id != 0x115) {
        count = 0;
        for (i = 1; i < 0xB; i++) {
            if (g_board_actors[i].flags & 1) {
                count++;
            }
        }
        if (count == 1) {
            g_script_data.pos += 1;
            g_script_data.pos += (s16)((op[2] << 8) | op[1]);
            return 1;
        }
    }
    g_script_data.pos += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_4594B0_70);
#endif

s32 script_op_4594B0_71(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    if (g_actor_set.menu.count == 0) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}

s32 script_op_4594B0_72(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    if (g_battle_state.items[g_actor_set.menu.values[2] + g_actor_set.menu.values[1] * 10].present && g_battle_state.items[g_actor_set.menu.values[2] + g_actor_set.menu.values[1] * 10].unk0_14) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    } else {
        g_script_data.pos += 2;
        return 1;
    }
}

s32 script_op_4594B0_73(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    switch (g_battle_state.players[g_battle_state.vars.side].unk10) {
    case 1:
        switch (D_005051AA) {
        case 2:
            g_script_data.pos += (s16)((op[1] << 8) | op[0]);
            return 1;
        case 3:
            g_script_data.pos += 2;
            g_script_data.pos += (s16)((op[3] << 8) | op[2]);
            return 1;
        case 5:
            g_script_data.pos += 4;
            g_script_data.pos += (s16)((op[5] << 8) | op[4]);
            return 1;
        }
        break;
    case 0x12:
    case 0x17:
        switch (D_005051AA) {
        case 2:
            g_script_data.pos += 6;
            g_script_data.pos += (s16)((op[7] << 8) | op[6]);
            return 1;
        case 3:
            g_script_data.pos += 8;
            g_script_data.pos += (s16)((op[9] << 8) | op[8]);
            return 1;
        }
        break;
    case 2:
        g_script_data.pos += 10;
        g_script_data.pos += (s16)((op[11] << 8) | op[10]);
        return 1;
    case 0xB:
        g_script_data.pos += 12;
        g_script_data.pos += (s16)((op[13] << 8) | op[12]);
        return 1;
    case 0x10:
    case 0x14:
    case 0x19:
        g_script_data.pos += 14;
        g_script_data.pos += (s16)((op[15] << 8) | op[14]);
        return 1;
    case 0x15:
    case 0x1A:
        g_script_data.pos += 16;
        g_script_data.pos += (s16)((op[17] << 8) | op[16]);
        return 1;
    }
    g_script_data.pos += 18;
    g_script_data.pos += (s16)((op[19] << 8) | op[18]);
    return 1;
}

s32 script_op_4594B0_74(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    switch (g_battle_state.players[g_battle_state.vars.side].unk10) {
    case 1:
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    case 0x12:
    case 0x17:
        g_script_data.pos += 2;
        g_script_data.pos += (s16)((op[3] << 8) | op[2]);
        return 1;
    case 0x10:
    case 0x14:
    case 0x19:
        g_script_data.pos += 4;
        g_script_data.pos += (s16)((op[5] << 8) | op[4]);
        return 1;
    case 8:
        g_script_data.pos += 6;
        g_script_data.pos += (s16)((op[7] << 8) | op[6]);
        return 1;
    default:
        g_script_data.pos += 8;
        g_script_data.pos += (s16)((op[9] << 8) | op[8]);
        return 1;
    }
}

s32 script_op_4594B0_75(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    s32 count = D_004934B4->unk1A;

    if (count > 0) {
        g_script_data.pos += 2;
        return 1;
    }
    g_script_data.pos += (s16)((op[1] << 8) | op[0]);
    return 1;
}

s32 script_op_4594B0_76(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    if ((flag_get_number(0x445, 2) & 0xFFFF) != 2 && func_0037C660() == 0) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    } else {
        g_script_data.pos += 2;
        return 1;
    }
}

s32 script_op_4594B0_77(void) {
    memcpy(g_battle_state.cards, D_00492650, 0x140);
    memcpy(D_004900B8, D_00492790, 0xC8);
    memcpy(D_00490CE8, D_00492858, 0xAF0);
    return 1;
}

s32 script_op_4594B0_78(void) {
    return 1;
}

s32 script_op_4594B0_79(void) {
    g_script_data.pos += 1;
    return 1;
}

s32 script_op_actorset(void) {
    return jtbl_00459650[g_script_data.args[0]]();
}

s32 script_op_459650_0(void) {
    g_actor_set.mask = 0;
    g_actor_set.menu.unk00 = 0;
    g_actor_set.menu.unk01 = 0;
    return 1;
}

s32 script_op_459650_1(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    for (; g_actor_set.menu.unk00 < 32; g_actor_set.menu.unk00++) {
        if (g_actor_set.mask & (1 << g_actor_set.menu.unk00)) {
            g_selected_actor = g_actor_set.menu.unk00;
            g_script_data.pos += 2;
            return 1;
        }
    }
    g_script_data.pos += (s16)((op[1] << 8) | op[0]);
    return 1;
}

s32 script_op_459650_2(void) {
    g_actor_set.menu.unk00 += 1;
    return 1;
}

#ifdef NON_MATCHING
s32 script_op_459650_3(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    u8 on = 0;
    s32 i;

    g_actor_set.menu.unk01 = 0;
    for (i = 0; i < 0x20; i++) {
        if (g_actor_set.mask & (1 << i)) {
            g_actor_set.menu.unk01++;
        }
    }
    switch (op[2]) {
    case 0:
        if (g_actor_set.menu.unk01 == op[3]) {
            on = 1;
        }
        break;
    case 1:
        if (g_actor_set.menu.unk01 >= op[3]) {
            on = 1;
        }
        break;
    case 2:
        if (op[3] >= g_actor_set.menu.unk01) {
            on = 1;
        }
        break;
    }
    if (on) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    } else {
        g_script_data.pos += 4;
        return 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_459650_3);
#endif

s32 script_op_459650_4(void) {
    actor_mask_cells(&g_actor_set.mask, g_script_data.code + g_script_data.pos + 2, 1);
    g_script_data.pos += 2;
    return 1;
}

s32 script_op_459650_5(void) {
    actor_mask_cells(&g_actor_set.mask, g_script_data.code + g_script_data.pos + 2, 0);
    g_script_data.pos += 2;
    return 1;
}

s32 script_op_459650_6(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    actor_mask_rect(&g_actor_set.mask, op[0], op[1], op[2], op[3], 1);
    g_script_data.pos += 4;
    return 1;
}

s32 script_op_459650_7(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    actor_mask_rect(&g_actor_set.mask, op[0], op[1], op[2], op[3], 0);
    g_script_data.pos += 4;
    return 1;
}

extern "C" UnkActor D_00500E30[16];

/* Sets bit `first + n` of the script mask g_actor_set for each of the 16 actors from `actor` whose
 * flags have bit 0 (one side's actors: g_board_actors from 0, D_00500E30 from 16). */
static inline void markSide(s32 first, UnkActor *actor) {
    s32 i;

    for (i = first; i < first + 16; i++, actor++) {
        if (actor->flags & 1) {
            g_actor_set.mask |= 1 << i;
        }
    }
}

#ifdef NON_MATCHING
/* Script opcode: marks the actors in use in the script mask, by operand: 0 side 0, 1 side 1,
 * 0xFF the side whose turn it is (g_battle_state.vars.side), 0xFE the other one. */
s32 script_op_459650_8(void) {
    s32 who = g_script_data.code[g_script_data.pos];

    if (who == 0) {
        markSide(0, g_board_actors);
    } else if (who == 1) {
        markSide(16, D_00500E30);
    } else if (who == 0xFF) {
        if (g_battle_state.vars.side) {
            markSide(16, D_00500E30);
        } else {
            markSide(0, g_board_actors);
        }
    } else if (who == 0xFE) {
        if (g_battle_state.vars.side) {
            markSide(0, g_board_actors);
        } else {
            markSide(16, D_00500E30);
        }
    }
    g_script_data.pos++;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_459650_8);
#endif

s32 script_op_459650_9(void) {
    s32 kind = g_script_data.code[g_script_data.pos];

    if (kind == 0) {
        g_actor_set.mask &= 0xFFFF0000;
    } else if (kind == 1) {
        g_actor_set.mask &= 0xFFFF;
    } else if (kind == 0xFF) {
        if (g_battle_state.vars.side != 0) {
            g_actor_set.mask &= 0xFFFF;
        } else {
            g_actor_set.mask &= 0xFFFF0000;
        }
    } else if (kind == 0xFE) {
        if (g_battle_state.vars.side != 0) {
            g_actor_set.mask &= 0xFFFF0000;
        } else {
            g_actor_set.mask &= 0xFFFF;
        }
    }
    g_script_data.pos += 1;
    return 1;
}

s32 script_op_459650_10(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 i;

    for (i = op[0] != 0 ? 0 : D_00503230.selected + 1; i < 32; i++) {
        if (g_actor_set.mask & (1 << i)) {
            g_actor_set.mask &= ~(1 << i);
            D_00503230.selected = i;
            break;
        }
    }
    if (i == 32) {
        g_script_data.pos = (s16)((op[2] << 8) | op[1]);
    }
    g_script_data.pos += 3;
    return 1;
}

#ifdef NON_MATCHING
s32 script_op_459650_11(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    UnkActor *actor = &g_board_actors[actor_resolve_code(op[0], 0)];
    u8 range = op[1];
    s32 x = actor->cur.pos.x / 10.0f;
    s32 z = actor->cur.pos.z / 10.0f;
    s32 x0 = x - range;
    s32 z0 = z - range;

    actor_mask_rect(&g_actor_set.mask, (u8)x0, (u8)z0, (u8)(range + x - x0 + 1), (u8)(range + z - z0 + 1), 1);
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", script_op_459650_11);
#endif

s32 script_op_459650_12(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    if (g_actor_set.mask & (s32)((op[5] << 24) | (op[4] << 16) | (op[3] << 8) | op[2])) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    g_script_data.pos += 6;
    return 1;
}

s32 script_op_459650_13(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];

    if (g_actor_set.mask & (1 << (u8)actor_resolve_code(op[2], 0))) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    } else {
        g_script_data.pos += 3;
        return 1;
    }
}

s32 script_op_459650_14(void) {
    u8 *op = &g_script_data.code[g_script_data.pos];
    s32 i;

    for (i = 0; i < 32; i++) {
        if (g_actor_set.mask & (1 << i)) {
            g_script_data.pos += (s16)((op[1] << 8) | op[0]);
            return 1;
        }
    }
    g_script_data.pos += 2;
    return 1;
}

