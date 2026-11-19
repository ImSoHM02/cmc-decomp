#include "common.h"
#include <string.h>
#include "game/shop.h"
#include "game/actor.h"
#include "game/battle.h"
#include "game/board.h"
#include "game/script.h"
#include "game/stage.h"

/* Script opcodes of the battle flow: player turns, the saved copies of the battle state, the
 * deck and card lists (docs/game-engine.md, "Event scripts"). Compiled as C++ (configure.py), so
 * functions that keep their func_XXXXXXXX names are declared extern "C" here. */

/* A 0x1C-byte card record of D_00417800 (view; game_2E1850). */
typedef struct UnkCardStats {
    /* 0x00 */ char pad00[0x1B];
    /* 0x1B */ u8 unk1B;
} UnkCardStats;

/* A 0x10-byte record of D_00419A40: a card's three stats in tenths. */
typedef struct UnkCardScale {
    /* 0x0 */ char pad0[2];
    /* 0x2 */ s16 x;
    /* 0x4 */ s16 y;
    /* 0x6 */ s16 z;
    /* 0x8 */ char pad8[8];
} UnkCardScale;

/* The saved copies of the players' card flags (script_op_4174A0_34 allocates them). */
typedef struct UnkSavedState {
    /* 0x00 */ u8 *cur[2];
    /* 0x08 */ u8 *saved[2];
    /* 0x10 */ u16 ids[2];
    /* 0x14 */ u16 unk14; /* the lowest item value script_op_4174A0_32 finds */
} UnkSavedState;



extern "C" {

extern UnkCardStats D_00417800[];
extern UnkCardScale D_00419A40[];
extern u16 D_00417590[][6];
extern u16 D_004175E0[][6];
extern u8 D_00417560[][6];
extern u16 D_004FE920;
extern u16 D_004FE922;
extern u8 D_00504128;
extern u8 D_00504130;
extern u8 D_005051CC;
extern u8 D_004900B8[];
extern u8 D_00490CE8[];
extern u8 D_00492650[];
extern u8 D_00492790[];
extern u8 D_00492858[];
extern "C" {
extern u8 D_0048FF78[];
extern u8 D_00490680[];
}
typedef struct UnkTime37 {
    f32 value;
} UnkTime37;
extern "C" {
extern const UnkTime37 D_00417630;
extern igMatrix44f D_004FE880;
extern igMatrix44f D_004FE8C0;
void func_001DA270(igMatrix44f *matrix, const igVec3f *scale);
s32 func_0033A790(StageEntry *entry, UnkTime37 *time, s32 arg2);
void entry_set_object_matrix(StageEntry *entry, void *arg1, igMatrix44f *matrix);
}
extern UnkSavedState D_00493350;
extern u8 *D_004934B0;
extern s32 D_004FE87C;
extern u16 D_00504092;
extern u8 D_005051CD;
extern UnkBits8 D_005051D1;
extern s32 (*jtbl_004594B0[])(void);

void *operator_new(u32 size);
void func_0014F610(void *p);
s32 func_002B17D0(s32 arg0, s32 arg1, s32 arg2);
void func_002B03F0(void *pose, f32 *pos, s32 arg2, s32 arg3);
void flag_set(u16 flag);
void flag_clear(u16 flag);
s32 func_00318890(u16 flag);
s32 func_003189D0(u16 first, u16 count);
s32 func_00318DA0(u8 *bits, u16 bit);
s32 actor_resolve_code(s32 code, s32 start);
void func_00364420(u8 slot);
void func_0036D760(u8 arg0, s16 arg1, u8 arg2);
void func_00396DE0(void);


s32 script_op_4174A0_17(void); s32 script_op_4174A0_18(void); s32 script_op_4174A0_19(void); s32 script_op_4174A0_20(void);
s32 script_op_4174A0_21(void); s32 script_op_4174A0_22(void); s32 script_op_4174A0_23(void); s32 script_op_4174A0_24(void);
s32 script_op_4174A0_25(void); s32 script_op_4174A0_26(void); s32 script_op_4174A0_27(void); s32 script_op_4174A0_28(void);
s32 script_op_4174A0_29(void); s32 script_op_4174A0_30(void); s32 script_op_4174A0_31(void); s32 script_op_4174A0_32(void);
s32 script_op_4174A0_33(void); s32 script_op_4174A0_34(void); s32 script_op_4174A0_35(void); s32 script_op_4174A0_36(void);
s32 script_op_4174A0_37(void); s32 script_op_4174A0_38(void); s32 script_op_4174A0_39(void); s32 script_op_4174A0_40(void);
s32 script_op_4174A0_41(void); s32 script_op_4174A0_42(void); s32 script_op_4174A0_43(void); s32 script_op_4174A0_44(void);
s32 script_op_4174A0_45(void); s32 script_op_4174A0_46(void); s32 script_op_4174A0_47(void); s32 func_00381930(void);
s32 script_op_4594B0_0(void); s32 script_op_4594B0_1(void); s32 script_op_4594B0_2(void); s32 script_op_4594B0_3(void);
s32 script_op_4594B0_4(void); s32 script_op_4594B0_5(void); s32 script_op_4594B0_6(void); s32 script_op_4594B0_7(void);
s32 script_op_4594B0_8(void); s32 script_op_4594B0_9(void); s32 script_op_4594B0_10(void); s32 script_op_4594B0_11(void);
s32 script_op_4594B0_12(void); s32 script_op_4594B0_13(void); s32 script_op_4594B0_14(void); s32 script_op_4594B0_15(void);
s32 script_op_4594B0_16(void); s32 script_op_4594B0_17(void); s32 script_next_player(void); s32 script_op_4594B0_19(void);
s32 script_op_4594B0_20(void); s32 script_op_4594B0_21(void); s32 script_op_4594B0_22(void); s32 script_op_4594B0_23(void);
s32 script_op_4594B0_24(void); s32 script_op_4594B0_25(void); s32 script_op_4594B0_26(void); s32 script_op_4594B0_27(void);
s32 script_op_4594B0_28(void); s32 script_op_4594B0_29(void); s32 script_op_4594B0_30(void); s32 script_op_4594B0_31(void);

}

/* Frees a block of func_0014F610's heap (as game_30A050). */
static inline void Mem_free(void *p) {
    if (p != NULL) {
        func_0014F610(p);
    }
}

#ifdef NON_MATCHING
s32 script_op_4174A0_17(void) {
    s32 side = g_battle_state.vars.side;
    BoardView *board = g_board;
    if ((board->cells[D_004FE920 + D_004FE922 * board->sizes[board->size]->w].flags & 0x200) && side != 0) {
        g_battle_state.vars.bits18A.bit1 += 1;
        g_battle_state.vars.bits18A.bit1 = g_battle_state.vars.bits18A.bit1 & 1;
    }
    if ((board->cells[D_004FE920 + D_004FE922 * board->sizes[board->size]->w].flags & 0x400) && side == 0) {
        g_battle_state.vars.bits18A.bit1 += 1;
        g_battle_state.vars.bits18A.bit1 = g_battle_state.vars.bits18A.bit1 & 1;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_4174A0_17);
#endif

s32 script_op_4174A0_18(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    if (!g_battle_state.vars.bits18A.bit0) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}

s32 script_op_4174A0_19(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    if ((u16)func_003189D0(0x445, 2) == 2) {
        if (D_005051CC != 0) {
            g_script_data.pos += 6;
            g_script_data.pos += (s16)((op[7] << 8) | op[6]);
        } else {
            g_script_data.pos += 4;
            g_script_data.pos += (s16)((op[5] << 8) | op[4]);
        }
    } else if (D_005051CC != 0) {
        g_script_data.pos += 2;
        g_script_data.pos += (s16)((op[3] << 8) | op[2]);
    } else {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
    }
    return 1;
}

s32 script_op_4174A0_20(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    if (D_005051CD != 0) {
        g_script_data.pos += 2;
        g_script_data.pos += (s16)((op[3] << 8) | op[2]);
    } else {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
    }
    return 1;
}

s32 script_op_4174A0_21(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 i = op[0];
    g_battle_state.vars.unk18B[i] = op[1];
    g_battle_state.vars.unk18D[i] = op[2];
    g_battle_state.vars.unk190[i] = (op[4] << 8) | op[3];
    g_script_data.pos += 5;
    return 1;
}

s32 script_op_4174A0_22(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 side = g_battle_state.vars.side;
    BoardView *board = g_board;
    BoardCell *cell = &board->cells[D_004FE920 + D_004FE922 * board->sizes[board->size]->w];
    if ((cell->flags & 0x400) && side != 0) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    cell = &board->cells[D_004FE920 + D_004FE922 * board->sizes[board->size]->w];
    if ((cell->flags & 0x200) && side == 0) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}

s32 script_op_4174A0_23(void) {
    if (!D_005051D1.bit7) {
        g_battle_state.vars.bits18A.bit1 = 0;
    } else {
        g_battle_state.vars.bits18A.bit1 = 1;
    }
    return 1;
}

s32 script_op_4174A0_24(void) {
    g_actor_set.menu.values[0] = 0;
    g_actor_set.menu.values[1] = 0;
    g_actor_set.menu.values[2] = 0;
    g_actor_set.menu.values[3] = 0;
    g_actor_set.menu.values[4] = 0;
    g_actor_set.menu.values[5] = g_script_data.code[g_script_data.pos];
    g_script_data.pos += 1;
    return 1;
}

s32 script_op_4174A0_25(void) {
    if (func_00318890(0x35F) != 0) {
        if (D_00417590[D_00504128][D_00504130] < D_004175E0[D_00504128][D_00504130]) {
            func_0036D760(D_00417560[D_00504128][D_00504130], 0x3E8, 0);
        } else {
            func_0036D760(D_00417560[D_00504128][D_00504130], -0x3E8, 0);
        }
    } else {
        if (D_00417590[D_00504128][D_00504130] < D_004175E0[D_00504128][D_00504130]) {
            func_0036D760(D_00417560[D_00504128][D_00504130], 0x3E8, 0);
        } else {
            func_0036D760(D_00417560[D_00504128][D_00504130], -0x3E8, 0);
        }
    }
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_4174A0_26);

#ifdef NON_MATCHING
s32 script_op_4174A0_27(void) {
    s32 i = 0;
    u8 id = ((s8)g_battle_state.vars.stage - 1) * 5;
    do {
        flag_clear((u8)id + 0x320);
        id++;
        i++;
    } while (i < 5);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_4174A0_27);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_4174A0_28);

INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_4174A0_29);

INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_4174A0_30);

s32 script_op_4174A0_31(void) {
    flag_clear(0x47D);
    if ((u16)func_003189D0(0x445, 2) == 0) {
        if (g_battle_state.vars.stage == 1 || g_battle_state.vars.stage == 5) {
            s32 id = g_battle_state.vars.stage * 5 - 4;
            s32 i = 0;
            s32 count = 0;
            do {
                if (func_00318890(id + 0x340) != 0) {
                    count++;
                }
                i++;
                id++;
            } while (i < 5);
            if (count < 2) {
                flag_set(0x47D);
            }
        }
    } else if (func_00318890(0x500) != 0) {
        flag_clear(0x47D);
    } else {
        s32 id = g_battle_state.vars.stage * 5 - 4;
        s32 i = 0;
        s32 count = 0;
        do {
            if (func_00318890(id + 0x320) != 0) {
                count++;
            }
            i++;
            id++;
        } while (i < 5);
        if (func_00318890(g_battle_state.vars.unk149 + 0x321) == 0) {
            i = 0;
            count = 0;
            id = g_battle_state.vars.stage * 5 - 4;
            do {
                if (func_00318890(id + 0x320) != 0) {
                    g_battle_state.vars.unk149 = id - 1;
                    break;
                }
                i++;
                id++;
            } while (i < 5);
        }
        if (count < 2) {
            flag_set(0x47D);
        }
    }
    return 1;
}

/* The battle limits table D_00424166 (6 bytes per stage, indexed by g_battle_state.vars.unk149). */
typedef struct UnkStageLimits {
    u16 unk0;
    u16 unk2;
    u8 unk4;
    u8 pad5;
} UnkStageLimits;
extern "C" {
extern UnkStageLimits D_00424166[];
extern UnkStageLimits D_00424168[];
extern UnkStageLimits D_0042416A[];
extern s8 D_004934E5;
extern s8 D_004934E6;
extern s8 D_004934E7;
extern s8 D_004934E8;
extern s8 D_004934E9;
extern s8 D_004934EA;
extern s8 D_004934EB;
extern s8 D_004934EC;
void *__ct__12UnkActorBaseFv(u8 *object);
void __ct__10UnkIntListFv(void *list);
void __dt__10UnkIntListFv(void *list, s32 flags);
void func_00393A00(UnkActor *actor, s32 level);
void func_0038D180(UnkActor *actor, s32 id, s32 arg2);
}
/* script_op_4174A0_32's stack actor: the actor (__ct__12UnkActorBaseFv sets it up) and its info record. */
typedef struct UnkActorTemp {
    /* 0x000 */ char pad000[0x130];
    /* 0x130 */ UnkActorInfo *info;
    /* 0x134 */ char pad134[0xDC];
    /* 0x210 */ u8 list[0x30];
    /* 0x240 */ UnkActorInfo infoData;
} UnkActorTemp;
s32 script_op_4174A0_32(void) {
    UnkActorTemp tmp;
    s32 i;
    s32 side;
    s32 min;
    UnkActor *actor;

    __ct__12UnkActorBaseFv((u8 *)&tmp);
    __ct__10UnkIntListFv(tmp.list);
    D_004934E5 = 0;
    D_004934E6 = 0;
    D_004934E7 = 0;
    D_004934E8 = 0;
    D_004934E9 = 0;
    D_004934EA = 0;
    D_004934EB = 0;
    D_004934EC = 0;
    tmp.info = &tmp.infoData;
    g_battle_state.players[0].unk0C = D_00424166[g_battle_state.vars.unk149].unk0;
    g_battle_state.players[0].unk02 = D_00424168[g_battle_state.vars.unk149].unk0;
    g_battle_state.players[0].unk0E = D_0042416A[g_battle_state.vars.unk149].unk0;
    actor = (UnkActor *)&tmp;
    if (g_battle_state.players[0].unk0C > 1000) {
        g_battle_state.players[0].unk0C = 1000;
    }
    D_00493350.ids[0] = 0xFFFF;
    D_00493350.ids[1] = 0xFFFF;
    D_00493350.unk14 = 0;
    for (side = 0; side < 2; side++) {
        min = 999;
        for (i = 0; i < 50; i++) {
            if (((UnkBattleState *)D_00493350.cur[side])->items[i].present && !((UnkBattleState *)D_00493350.cur[side])->items[i].unk0_14) {
                actor->info->owner = side;
                func_00393A00(actor, ((UnkBattleState *)D_00493350.cur[side])->items[i].level);
                actor->info->exp = ((UnkBattleState *)D_00493350.cur[side])->items[i].unk2_4;
                actor->info->bits10.bit3 = 0;
                func_0038D180(actor, ((UnkBattleState *)D_00493350.cur[side])->items[i].id, 1);
                if (actor->unk158 < min) {
                    min = actor->unk158;
                }
            }
        }
        if (D_00493350.unk14 < min) {
            D_00493350.unk14 = min;
        }
    }
    if (D_00493350.unk14 > g_battle_state.players[0].unk0C) {
        g_battle_state.players[0].unk0C = D_00493350.unk14;
    }
    __dt__10UnkIntListFv(tmp.list, -1);
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_4174A0_33);

#ifdef NON_MATCHING
s32 script_op_4174A0_34(void) {
    s32 i;
    for (i = 0; i < 2; i++) {
        u8 **slot = &D_00493350.cur[i];
        slot[0] = (u8 *)operator_new(0x2868);
        slot[2] = (u8 *)operator_new(0x2868);
        memcpy(slot[0], &g_battle_state, 0x2868);
        D_00493350.ids[i] = 0xFFFF;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_4174A0_34);
#endif

s32 script_op_4174A0_35(void) {
    s32 i;
    for (i = 0; i < 2; i++) {
        u8 **slot = &D_00493350.cur[i];
        if (slot[0] != 0) {
            Mem_free(slot[0]);
        }
        if (slot[2] != 0) {
            Mem_free(slot[2]);
        }
        slot[0] = 0;
    }
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_4174A0_36);

s32 script_op_4174A0_37(void) {
    if (D_004934B0 != 0) {
        Mem_free(D_004934B0);
    }
    D_004934B0 = 0;
    if (D_004934B4 != 0) {
        Mem_free(D_004934B4);
    }
    D_004934B4 = 0;
    if (D_004934B8 != 0) {
        Mem_free(D_004934B8);
    }
    D_004934B8 = 0;
    if (D_004934BC != 0) {
        Mem_free(D_004934BC);
    }
    D_004934BC = 0;
    return 1;
}

#ifdef NON_MATCHING
/* Script opcode: takes the menu's chosen id (D_004934B8 at the menu index) and looks at its row
 * of five two-byte slots at 0xF08 of the other side's state; while any slot's bit 0 is clear,
 * stores the id as this side's and goes on, else jumps by the operand. */
extern "C" s32 script_op_4174A0_38(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 side = g_battle_state.vars.side;
    s32 count = 0;
    s32 i = 0;
    s32 id = D_004934B8[g_actor_set.menu.index];
    s32 off = id / 5 * 10;

    for (; i < 5; i++, off += 2) {
        if (D_00493350.cur[1 - side][0xF08 + off] & 1) {
            count++;
        }
    }
    if (count < 5) {
        D_00493350.ids[side] = id;
        g_script_data.pos += 2;
        return 1;
    }
    g_script_data.pos += (s16)((op[1] << 8) | op[0]);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_4174A0_38);
#endif

#ifdef NON_MATCHING
s32 script_op_4174A0_39(void) {
    s32 side = g_battle_state.vars.side;
    switch (g_script_data.code[g_script_data.pos]) {
    case 3:
        memcpy((u8 *)&g_battle_state + side * 0xA0 + 0x198, D_00493350.cur[side] + 0x198, 0x140);
        break;
    case 1:
        memcpy(D_004900B8, D_00493350.cur[side] + 0x2D8, 0xC8);
        break;
    case 0:
    default: {
        u8 **saved = &D_00493350.cur[side];
        memcpy(D_004900B8, *saved + 0x2D8, 0xC8);
        memcpy(D_00490CE8, *saved + 0xF08, 0xAF0);
        memcpy((u8 *)&g_battle_state + side * 0x54 + 0x8A0, *saved + 0x8A0, 0x54);
        break;
    }
    }
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_4174A0_39);
#endif

#ifdef NON_MATCHING
/* Script opcode: saves parts of the battle state into this side's copy (D_00493350.cur[side]):
 * op 0 the items, the part records and the side's 0x54 bytes at 0x8A0; op 1 the items; op 2 the
 * cards, items, part records, 0x8A0 block and header, then marks each present part with bit 12 set
 * by bit 13 (clearing it otherwise); op 3 the whole state into the second copy. */
s32 script_op_4174A0_40(void) {
    s32 side = g_battle_state.vars.side;
    s32 i;

    switch (g_script_data.code[g_script_data.pos]) {
    case 3:
        memcpy(D_00493350.saved[side], &g_battle_state, 0x2868);
        break;
    case 2: {
        u8 **cur = &D_00493350.cur[side];
        memcpy(*cur + 0x198, D_0048FF78, 0x140);
        memcpy(*cur + 0x2D8, D_004900B8, 0xC8);
        memcpy(*cur + 0xF08, D_00490CE8, 0xAF0);
        memcpy(*cur + 0x8A0, D_00490680, 0x54);
        memcpy(*cur, &g_battle_state, 0x198);
        for (i = 0; i < 0x578; i++) {
            if (((UnkBattleState *)*cur)->parts[i].present && ((UnkBattleState *)*cur)->parts[i].flag12) {
                ((UnkBattleState *)*cur)->parts[i].flag13 = 1;
            } else {
                ((UnkBattleState *)*cur)->parts[i].flag13 = 0;
            }
        }
        break;
    }
    case 1:
        memcpy(D_00493350.cur[side] + 0x2D8, D_004900B8, 0xC8);
        break;
    case 0:
    default: {
        u8 **cur = &D_00493350.cur[side];
        memcpy(*cur + 0x2D8, D_004900B8, 0xC8);
        memcpy(*cur + 0xF08, D_00490CE8, 0xAF0);
        memcpy(*cur + 0x8A0, (u8 *)&g_battle_state + side * 0x54 + 0x8A0, 0x54);
        break;
    }
    }
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_4174A0_40);
#endif

s32 script_op_4174A0_41(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    if (g_battle_state.vars.unk149 + 1 == op[0]) {
        g_script_data.pos += 1;
        g_script_data.pos += (s16)((op[2] << 8) | op[1]);
        return 1;
    }
    g_script_data.pos += 3;
    return 1;
}

s32 script_op_4174A0_42(void) {
    s32 i;
    for (i = 0x321; i < 0x33A; i++) {
        if (func_00318DA0(D_00493350.cur[0] + 4, i) != 0 || func_00318DA0(D_00493350.cur[1] + 4, i) != 0) {
            flag_set(i);
        }
    }
    if (func_00318DA0(D_00493350.cur[0] + 4, 0x500) != 0 || func_00318DA0(D_00493350.cur[1] + 4, 0x500) != 0) {
        for (i = 0x321; i < 0x33A; i++) {
            flag_set(i);
        }
    }
    return 1;
}

s32 script_op_4174A0_43(void) {
    D_00493350.ids[g_battle_state.vars.side] = 0xFFFF;
    return 1;
}

s32 script_op_4174A0_44(void) {
    return 1;
}

s32 script_op_4174A0_45(void) {
    return 1;
}

s32 script_op_4174A0_46(void) {
    return 1;
}

s32 script_op_4174A0_47(void) {
    return 1;
}

s32 func_00381930(void) {
    return jtbl_004594B0[g_script_data.args[0]]();
}

s32 script_op_4594B0_0(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    if ((u16)func_003189D0(0x445, 2) != 2) {
        g_battle_state.players[0].unk0E = *op;
        g_battle_state.players[1].unk0E = *op;
    }
    memcpy(D_00492650, g_battle_state.cards, 0x140);
    memcpy(D_00492790, D_004900B8, 0xC8);
    memcpy(D_00492858, D_00490CE8, 0xAF0);
    g_script_data.pos += 1;
    return 1;
}

s32 script_op_4594B0_1(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    g_battle_state.vars.unk14E = *op;
    if (*op == 0) {
        D_00492458[0] = 0;
        D_00492458[1] = 0;
        D_00492458[2] = 0;
        D_00492458[3] = 0;
        D_00492458[4] = 0;
        D_00492458[5] = 0;
        D_00492458[6] = 0;
        D_00492458[7] = 0;
    }
    g_script_data.pos += 1;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_4594B0_2);

INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_4594B0_3);

s32 script_op_4594B0_4(void) {
    return 1;
}

extern "C" {
extern s16 D_004906B0;
extern s16 D_004906B2;
extern u16 D_004906B4;
extern s16 D_00490704;
extern s16 D_00490706;
extern u16 D_00490708;
}

s32 script_op_4594B0_5(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    if ((u16)func_003189D0(0x445, 2) == 2) {
        D_004906B0 = 0;
        D_004906B2 = 0;
        D_00490704 = 0;
        D_00490706 = 0;
        if (D_004906B4 > 999) {
            D_004906B4 = 0x7FFF;
        }
        if (D_00490708 > 999) {
            D_00490708 = 0x7FFF;
        }
    } else {
        D_004906B0 = 0;
        D_004906B2 = (op[1] << 8) | op[0];
        D_004906B4 = (op[3] << 8) | op[2];
        D_00490704 = 0;
        D_00490706 = (op[1] << 8) | op[0];
        D_00490708 = (op[3] << 8) | op[2];
    }
    if (func_00318890(0x472) != 0) {
        D_004906B4 = 999;
    }
    g_script_data.pos += 4;
    return 1;
}

/* The pad state D_00486820 points to: the buttons pressed this frame at 0x102. */
typedef struct UnkPadState {
    char pad000[0x102];
    u16 pressed;
} UnkPadState;
extern "C" {
extern UnkPadState *D_00486820;
extern u8 g_current_actor;
extern u16 D_00504138;
void func_002B6000(void *start, void *end);
void func_002B4E30(u32 value, s32 arg1, u32 base, u32 target, s32 type, s32 count, s32 mode, f32 time);
s32 func_002B6100(void *start, void *end, s32 arg2, f32 time);
void func_002FF330(u32 sound, u8 a, u8 b, f32 volume);
void func_003060A0(UnkBattleObj *obj, s32 arg1);
void func_003061A0(UnkBattleObj *obj, s32 x, s32 y, s32 arg3, s32 arg4);
void func_00306210(UnkBattleObj *obj);
void func_00306350(UnkBattleObj *obj);
void func_00349500(MsgBuf *text, MsgBuf *text2, s32 arg2);
}

static inline void UnkPanel_close(UnkBattleObj *obj) {
    func_00306210(obj);
    func_00349500(g_battle_mgr->texts[1], g_battle_mgr->texts2[1], 0);
    func_00306350(obj);
    obj->flags |= 2;
}
s32 script_op_4594B0_6(void) {
    UnkActor *actor = &g_board_actors[g_current_actor];
    u8 owner = actor->info->owner;
    UnkBattleObj *panel = g_battle_mgr->objs[1];
    UnkBattleObj *icon = g_battle_mgr->objs[14];
    s32 diff;

    switch (g_script_data.step) {
    case 0:
        if (g_battle_state.players[owner].unk04 + (u16)actor->unk15A < g_battle_state.players[owner].unk06) {
            D_00504138 = g_battle_state.players[owner].unk04 + (u16)actor->unk15A;
        } else {
            D_00504138 = g_battle_state.players[owner].unk06;
        }
        if (icon != NULL) {
            if (owner) {
                func_003061A0(icon, 0x242, 0x48, 0, 0);
            } else {
                func_003061A0(icon, 0x14A, 0x48, 0, 0);
            }
            func_003060A0(icon, 1);
        }
        func_002FF330(5, 0x40, 0, 120.0f);
        {
            u32 points = (u32)&g_battle_state.players[owner].unk04;
            f32 time = 40.0f;
            func_002B4E30(points, 0, points, (u32)&D_00504138, 4, 5, 0, time);
        }
        g_script_data.step++;
        break;
    default:
        if (D_00486820->pressed & 0x6800) {
            func_002B6000(&g_battle_state.players[owner].unk04, &g_battle_state.players[owner].unk06);
            diff = D_00504138 - g_battle_state.players[owner].unk04;
            if (diff > 20) {
                func_002B4E30((u32)&g_battle_state.players[owner].unk04, 0, (u32)&g_battle_state.players[owner].unk04, (u32)&D_00504138, 4, 5, 0, 10.0f);
            } else if (diff > 4) {
                f32 time = 2.0f;
                func_002B4E30((u32)&g_battle_state.players[owner].unk04, 0, (u32)&g_battle_state.players[owner].unk04, (u32)&D_00504138, 4, 5, 0, time);
            } else {
                g_battle_state.players[owner].unk04 = D_00504138;
                if (panel != NULL) {
                    UnkPanel_close(panel);
                }
                return 0x81;
            }
        }
        if (func_002B6100(&g_battle_state.players[owner].unk04, &g_battle_state.players[owner].unk06, 0, 0.0f) != 0) {
            if (panel != NULL) {
                UnkPanel_close(panel);
            }
            break;
        }
        g_battle_state.players[owner].unk04 = D_00504138;
        if (panel != NULL) {
            UnkPanel_close(panel);
        }
        return 0x81;
    }
    return 0x80;
}

INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_4594B0_7);

INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_4594B0_8);

/* g_battle_state's player records under the split names of their fields at 0x4, 0x6 and 0x8: the
 * points, their upper bound and a signed gain (script_op_4594B0_10). */
typedef struct UnkPlayerGain {
    /* 0x00 */ s16 gain;
    /* 0x02 */ char pad02[0x52];
} UnkPlayerGain;

extern "C" {
extern UnkPlayer D_004906A8[];
extern UnkPlayer D_004906AA[];
extern UnkPlayerGain D_004906AC[];
extern u16 D_00504140;
extern UnkActor D_00502FF0;
}
/* Script opcode: counts the used slots of D_00502FF0's ids3 (0xFF is free); with fewer than
 * five, goes to the signed offset op[0..1] plus 2, else to op[2..3] plus 4. */
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_4594B0_9);

/* Script command: adds player (arg & 1)'s gain to its points, up to their bound. With arg 2 or
 * more at once; otherwise counted up on screen with the icon and a sound, skipped by a button. */
s32 script_op_4594B0_10(void) {
    s32 arg = g_script_data.code[g_script_data.pos];
    u8 side = arg & 1;
    UnkBattleObj *panel = g_battle_mgr->objs[1];
    UnkBattleObj *icon = g_battle_mgr->objs[14];
    s32 diff;

    switch (g_script_data.step) {
    case 0: {

        if (D_004906A8[side].unk00 >= D_004906AA[side].unk00) {
            g_script_data.pos++;
            return 0x81;
        }
        if (arg >= 2) {
            s32 sum = D_004906A8[side].unk00 + D_004906AC[side].gain;

            D_00504140 = sum;
            if (D_004906AA[side].unk00 < D_00504140) {
                D_00504140 = D_004906AA[side].unk00;
            }
            D_004906A8[side].unk00 = D_00504140;
            g_script_data.pos++;
            return 0x81;
        }
        if (icon != NULL) {
            if (side) {
                func_003061A0(icon, 0x1FA, 0x48, 0, 0);
            } else {
                func_003061A0(icon, 0x102, 0x48, 0, 0);
            }
            func_003060A0(icon, 1);
        }
        func_002FF330(5, 0x40, 0, 120.0f);
        s16 sum = D_004906A8[side].unk00 + D_004906AC[side].gain;

        D_00504140 = sum;
        if (D_00504140 > D_004906AA[side].unk00) {
            D_00504140 = D_004906AA[side].unk00;
        }
        {
            u32 points = (u32)&g_battle_state.players[side].unk00;
            func_002B4E30(points, 0, points, (u32)&D_00504140, 4, 5, 0, 40.0f);
        }
        g_script_data.step++;
        break;
    }
    case 1:
        if (D_00486820->pressed & 0x6800) {
            func_002B6000(&g_battle_state.players[side].unk00, &g_battle_state.players[side].unk02);
            diff = D_00504140 - D_004906A8[side].unk00;
            if (diff > 20) {
                func_002B4E30((u32)&g_battle_state.players[side].unk00, 0, (u32)&g_battle_state.players[side].unk00, (u32)&D_00504140, 4, 5, 0, 10.0f);
            } else if (diff > 4) {
                f32 time = 2.0f;
                func_002B4E30((u32)&g_battle_state.players[side].unk00, 0, (u32)&g_battle_state.players[side].unk00, (u32)&D_00504140, 4, 5, 0, time);
            } else {
                D_004906A8[side].unk00 = D_00504140;
                if (panel != NULL) {
                    UnkPanel_close(panel);
                }
                g_script_data.pos++;
                return 0x81;
            }
        }
        if (func_002B6100(&g_battle_state.players[side].unk00, &g_battle_state.players[side].unk02, 0, 0.0f) != 0) {
            if (panel != NULL) {
                UnkPanel_close(panel);
            }
            break;
        }
        D_004906A8[side].unk00 = D_00504140;
        if (panel != NULL) {
            UnkPanel_close(panel);
        }
        g_script_data.pos++;
        return 0x81;
    default:
        g_script_data.step++;
        break;
    }
    return 0x80;
}

/* The player whose turn it is and the player records, under the split's names (g_battle_state's
 * side and players, include/game/battle.h). */
extern "C" {
extern u8 g_battle_player;
extern UnkPlayer D_004906A8[];
}

/* A 14-byte record of the card table at D_0041AB90 (view): a signed cost at 0x8
 * (script_op_4594B0_12). */
typedef struct UnkCardRow37E {
    /* 0x0 */ char pad0[8];
    /* 0x8 */ s16 cost;
    /* 0xA */ char padA[4];
} UnkCardRow37E;

extern "C" {
extern UnkCardRow37E D_0041AB90[];
extern u16 D_00504148;
extern s16 D_005051AC;
}

/* The card record of id `id`: all 159 reads of D_0041AB90 in the game add the field offset at
 * the load, never to the symbol (needs a ruling, gamebig10). */
static inline UnkCardRow37E *Card_row(u16 id) {
    return &D_0041AB90[id];
}

s32 script_op_4594B0_11(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    UnkActor *actor = &g_board_actors[g_current_actor];
    UnkActorInfo *info = actor->info;
    s32 owner = info->owner;

    if ((actor->flags & 1) && (u8)owner == g_battle_player && !info->bits11.bit0 &&
        D_004906A8[(u8)owner].unk00 < (u16)actor->unk140) {
        if (op[0] == 0) {
            g_script_data.pos += 1;
            g_script_data.pos += (s16)((op[2] << 8) | op[1]);
            return 1;
        }
        g_script_data.pos += 3;
        return 1;
    }
    if (op[0] == 0) {
        g_script_data.pos += 3;
        return 1;
    }
    g_script_data.pos += (s16)((op[2] << 8) | op[1]);
    g_script_data.pos += 1;
    return 1;
}

#ifdef NON_MATCHING
/* Script command: takes a cost from the current actor's owner's points (arg 3: D_005051AC,
 * arg 2: the card record's cost, which also uses up one of the card's charges; otherwise the
 * actor's 0x140), counted down on screen and skipped by a button. Arg 0 only for a card with
 * bit 1 of its 0x11 flags; game flag 0x402 or any other arg skips it. */
s32 script_op_4594B0_12(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    UnkBattleObj *panel;
    UnkActor *actor = &g_board_actors[g_current_actor];
    u8 owner;
    s32 diff;

    panel = g_battle_mgr->objs[1];
    owner = actor->info->owner;
    if (func_00318890(0x402) != 0) {
        g_script_data.pos++;
        return 1;
    }
    if ((op[0] != 0 || actor->info->bits11.bit1 != 1) && op[0] - 1U >= 3) {
        g_script_data.pos++;
        return 1;
    }
    switch (g_script_data.step) {
    case 0:
        if (op[0] == 3) {
            s16 left = D_004906A8[owner].unk00 - D_005051AC;

            D_00504148 = left;
        } else if (op[0] == 2) {
            s16 cost = Card_row(Actor_cardRecordId(actor))->cost;
            s16 left = D_004906A8[owner].unk00 - cost;

            D_00504148 = left;
            actor->info->unk15--;
        } else {
            s16 left = D_004906A8[owner].unk00 - actor->unk140;

            D_00504148 = left;
        }
        func_002B4E30((u32)&g_battle_state.players[owner].unk00, 0, (u32)&g_battle_state.players[owner].unk00, (u32)&D_00504148, 4, 5, 0, 20.0f);
        g_script_data.step++;
        break;
    default:
        if (D_00486820->pressed & 0x6800) {
            func_002B6000(&g_battle_state.players[owner].unk00, &g_battle_state.players[owner].unk02);
            diff = D_004906A8[owner].unk00 - D_00504148;
            if (diff > 20) {
                func_002B4E30((u32)&g_battle_state.players[owner].unk00, 0, (u32)&g_battle_state.players[owner].unk00, (u32)&D_00504148, 4, 5, 0, 4.0f);
            } else if (diff > 4) {
                func_002B4E30((u32)&g_battle_state.players[owner].unk00, 0, (u32)&g_battle_state.players[owner].unk00, (u32)&D_00504148, 4, 5, 0, 2.0f);
            } else {
                D_004906A8[owner].unk00 = D_00504148;
                if (panel != NULL) {
                    UnkPanel_close(panel);
                }
                g_script_data.pos++;
                return 0x81;
            }
        }
        if (func_002B6100(&g_battle_state.players[owner].unk00, &g_battle_state.players[owner].unk02, 0, 0.0f) != 0) {
            UnkPanel_close(panel);
            break;
        }
        D_004906A8[owner].unk00 = D_00504148;
        UnkPanel_close(panel);
        g_script_data.pos++;
        return 0x81;
    }
    return 0x80;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_4594B0_12);
#endif

/* NonMatching: the game keeps `found` in v0 and re-masks it after the loop (an inlined bool
 * helper?); see docs/hard-functions.md */
#ifdef NON_MATCHING
/* Script opcode: skips the 2-byte operand when the side to play (0 or 1) has an actor on the
 * field (flag bit 0, info bit 0 of 0x11 clear) whose cost at 0x140 is within the player's
 * 0x00, else jumps by it. */
s32 script_op_4594B0_13(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 found = 0;
    u8 side = g_battle_state.vars.side;
    UnkActor *actor;
    s32 i;

    if (side < 2) {
        actor = g_board_actors;
        for (i = 0; i < 32; i++, actor++) {
            if ((actor->flags & 1) && actor->info->owner == side && !actor->info->bits11.bit0 &&
                g_battle_state.players[side].unk00 >= (u16)actor->unk140) {
                found = 1;
            }
        }
    }
    if (!found) {
        g_script_data.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    g_script_data.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_4594B0_13);
#endif

s32 script_op_4594B0_14(void) {
    if (func_00318890(0x481) != 0) {
        D_004FE87C = func_002B17D0(0, 0x16, (u16)(D_00504092 + 0x12C));
    } else {
        D_004FE87C = func_002B17D0(0, 0x16, D_00504092);
    }
    return 1;
}

extern "C" {
void *func_0014F490(u32 size, s32 arg1);
u8 *func_002B1EA0(s32 handle);
s32 func_002B1F30(s32 handle);
s32 func_0032A8F0(UnkActor *actor, s32 kind, s32 *key, u8 *data, s32 index, s32 arg5);
extern UnkActor D_00502FF0;
extern u8 *D_00504150;
extern void *D_004FE900;
extern u16 D_00504090;
}
#ifdef NON_MATCHING
/* Script opcode: with op[0] clear, loads the file D_004FE87C (step 0-1), copies its first part into
 * D_004FE900 and runs the rest through func_0032A8F0 for the actor D_00502FF0 until it returns -1
 * (step 2); with op[0] set, copies D_004FE900 back to buf1 and calls the script there. */
s32 script_op_4594B0_15(void) {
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
            void *dst;

            D_00504150 = func_002B1EA0(D_004FE87C);
            start = ((s32 *)D_00504150)[0];
            end = ((s32 *)D_00504150)[1] + 4;
            if (D_004FE900 == NULL) {
                D_004FE900 = func_0014F490(0x1000, 1);
            }
            dst = D_004FE900;
            memcpy(dst, D_00504150 + start, end - start);
            g_script_data.step++;
            g_script_data.regs[1].w = 0;
        } break;
        case 2: {
            u8 *data = D_00504150 + (((s32 *)D_00504150)[1] + 4);
            s32 off = *(s32 *)data;

            if (func_00318890(0x43A) != 0) {
                s32 key = D_00504090 | 0x160000;
                g_script_data.regs[1].w = func_0032A8F0(actor, 3, &key, data + off, g_script_data.regs[1].w, 1);
            } else {
                s32 key = actor->info->id | 0x160000;
                g_script_data.regs[1].w = func_0032A8F0(actor, 3, &key, data + off, g_script_data.regs[1].w, 1);
            }
            if (g_script_data.regs[1].w == -1) {
                if (D_00504150 != NULL) {
                    func_0014F610(D_00504150);
                }
                g_script_data.pos++;
                return 1;
            }
        } break;
        }
        return 0x80;
    }
    {
        u8 *buf;

        memcpy(g_script_data.buf1, D_004FE900, 0x1000);
        if (D_004FE900 != NULL) {
            func_0014F610(D_004FE900);
        }
        D_004FE900 = NULL;
        buf = (u8 *)g_script_data.buf1;
        g_script_data.stack[g_script_data.depth++] = g_script_data.code + g_script_data.pos + 1;
        g_script_data.code = buf + (buf[0] | buf[1] << 8 | buf[2] << 16 | buf[3] << 24);
        g_script_data.pos = 0;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_4594B0_15);
#endif

#ifdef NON_MATCHING
/* Script opcode: sets the scale op[1..2] / 100 (all three axes) on one of the two matrices
 * D_004FE880 (op[0] set, actor code 0x1F) or D_004FE8C0 (actor code 0x1E) and, when that actor's
 * stage entry has an object list, applies a copy of the matrix to the entry. */
s32 script_op_4594B0_16(void) {
    UnkTime37 time = D_00417630;
    u8 *op = g_script_data.code + g_script_data.pos;
    igVec3f scale;
    UnkActor *actor;
    igMatrix44f *matrix;
    StageEntry *entry;

    scale.x = (u32)(u16)((op[2] << 8) | op[1]) / 100.0f;
    scale.y = (u32)(u16)((op[2] << 8) | op[1]) / 100.0f;
    scale.z = (u32)(u16)((op[2] << 8) | op[1]) / 100.0f;
    if (op[0]) {
        actor = &g_board_actors[actor_resolve_code(0x1F, 0)];
        func_001DA270(&D_004FE880, &scale);
        matrix = &D_004FE880;
    } else {
        actor = &g_board_actors[actor_resolve_code(0x1E, 0)];
        func_001DA270(&D_004FE8C0, &scale);
        matrix = &D_004FE8C0;
    }
    entry = g_stage->entries[actor->entry];
    if (entry->unkB4 && func_0033A790(entry, &time, 1) > 0) {
        igMatrix44f copy(*matrix);
        entry_set_object_matrix(entry, NULL, &copy);
    }
    g_script_data.pos += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_4594B0_16);
#endif

#ifdef NON_MATCHING
s32 script_op_4594B0_17(void) {
    UnkActor *actor = &g_board_actors[actor_resolve_code(g_script_data.code[g_script_data.pos], 0)];
    UnkCardScale *scale = &D_00419A40[actor->info->id];
    f32 pos[4];
    pos[0] = scale->x / 10.0f;
    pos[1] = scale->y / 10.0f;
    pos[2] = scale->z / 10.0f;
    pos[3] = 1.0f;
    func_002B03F0(actor, pos, 0, 0);
    g_script_data.pos += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_4594B0_17);
#endif

#ifdef NON_MATCHING
s32 script_next_player(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 side;
    func_00396DE0();
    g_battle_state.vars.side += 1;
    g_battle_state.vars.side &= 1;
    if (g_battle_state.vars.side == g_battle_state.vars.bits18A.bit0) {
        g_battle_state.vars.round += 1;
    }
    side = g_battle_state.vars.side * 2;
    g_script_data.pos += side;
    g_script_data.pos += (s16)((op[side + 1] << 8) | op[side]);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_next_player);
#endif

#ifdef NON_MATCHING
s32 script_op_4594B0_19(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 side;
    g_battle_state.vars.side = g_battle_state.vars.bits18A.bit0;
    side = g_battle_state.vars.side * 2;
    g_script_data.pos += side;
    g_script_data.pos += (s16)((op[side + 1] << 8) | op[side]);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_4594B0_19);
#endif

s32 script_op_4594B0_20(void) {
    s8 side = g_script_data.code[g_script_data.pos];
    g_script_data.pos += 1;
    g_battle_state.vars.side = side & 1;
    return 1;
}

s32 script_op_4594B0_21(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 on;
    if (op[0] != 0) {
        on = (u8)(1 - g_battle_state.vars.bits18A.bit1);
    } else {
        on = g_battle_state.vars.bits18A.bit1;
    }
    if (on != 0) {
        g_script_data.pos += 3;
        g_script_data.pos += (s16)((op[4] << 8) | op[3]);
        return 1;
    }
    g_script_data.pos += 1;
    g_script_data.pos += (s16)((op[2] << 8) | op[1]);
    return 1;
}

s32 script_op_4594B0_22(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    u8 mine = g_battle_state.vars.side == g_battle_state.vars.bits18A.bit0 ? 1 : 0;
    if (op[0] == 0) {
        if (mine) {
            g_script_data.pos += 1;
            g_script_data.pos += (s16)((op[2] << 8) | op[1]);
            return 1;
        }
    } else if (!mine) {
        g_script_data.pos += 1;
        g_script_data.pos += (s16)((op[2] << 8) | op[1]);
        return 1;
    }
    g_script_data.pos += 3;
    return 1;
}

extern "C" {
void *func_0014F490(u32 size, s32 arg1);
s32 stage_entry_create_parts(Stage *stage, s32 slot, s32 id, u32 flags, u8 *data, s32 size);
u8 *func_002B1EA0(s32 handle);
s32 func_002B1F30(s32 handle);
u8 *func_0032A880(UnkActor *actor, s32 kind);
u32 func_003362F0(StageEntry *entry);
extern UnkActor D_00502FF0;
extern u8 *D_00504158;
extern void *D_004FE900;
extern u16 D_00504090;
}
INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_4594B0_23);

s32 script_op_4594B0_24(void) {
    func_00364420(D_00503230.current);
    return 1;
}

s32 script_op_4594B0_25(void) {
    u8 *op = g_script_data.code + g_script_data.pos;
    s32 slot;
    UnkActor *actor;
    UnkCardStats *stats;
    s32 value;
    actor_resolve_code(0xFC, 0);
    if (*op != 0) {
        slot = actor_resolve_code(0xFC, 0);
    } else {
        slot = actor_resolve_code(0xFB, 0);
    }
    actor = &g_board_actors[slot];
    stats = &D_00417800[actor->info->id];
    value = stats->unk1B;
    if (value == 0) {
        g_script_data.regs[0].w = 0xB0;
    } else {
        g_script_data.regs[0].w = value + 0xAF;
    }
    g_script_data.pos += 1;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_4594B0_26);

INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_4594B0_27);

INCLUDE_ASM("asm/nonmatchings/game/game_37E970", script_op_4594B0_28);

s32 script_op_4594B0_29(void) {
    s32 i;
    UnkActor *actor = g_board_actors;
    i = 0;
    do {
        actor->unk138 = 0;
        i++;
        actor->info->unk08 = 0;
        actor->unk13E = 0;
        actor->info->unk0E = 0;
        actor->unk13C = 0;
        actor->info->unk0C = 0;
        actor->bits134.bit1 = 0;
        actor->info->bits10.bit4 = 0;
        actor->info->bits10.bit6 = 0;
        actor->info->unk18 = 0;
        actor++;
    } while (i < 0x20);
    return 1;
}

s32 script_op_4594B0_30(void) {
    D_00503230.savedAttacker = D_004FE0E0.attacker;
    D_00503230.savedTarget = D_004FE0E0.target;
    return 1;
}

s32 script_op_4594B0_31(void) {
    D_004FE0E0.attacker = D_00503230.savedAttacker;
    D_004FE0E0.target = D_00503230.savedTarget;
    return 1;
}
