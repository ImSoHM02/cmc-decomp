#include "common.h"
#include "game/script.h"
#include "game/actor.h"
#include "game/stage.h"
#include "game/battle.h"

/* Event-script opcode handlers: most are stubs that return 1; the ones here work on the battle
 * cards' list object D_005055B8, the camera and the attack state (docs/game-engine.md, "Event
 * scripts"). Compiled as C++, so the func_XXXXXXXX names are declared extern "C" below. */

/* An item of D_005055B8 (view). */
typedef struct UnkPanelItem {
    /* 0x00 */ char pad00;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ char pad02[2];
    /* 0x04 */ u16 unk04;
    /* 0x06 */ u16 unk06;
    /* 0x08 */ char pad08[4];
    /* 0x0C */ u8 *script;
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 unk11;
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
} UnkPanelItem;

/* The 0x108-byte object at D_005055B8, created by func_003ADFD0. */
typedef struct UnkPanelList {
    /* 0x000 */ UnkPanelItem *items[65];
    /* 0x104 */ s32 current;
} UnkPanelList;

/* The board D_005033A0 (view; game_35A5E0 has the full one). */
typedef struct UnkBoardView {
    /* 0x000 */ u32 flags;
    /* 0x004 */ u8 *sizes[8]; /* width and height first */
    /* 0x024 */ s32 size;
    /* 0x028 */ char pad28[0x1D];
    /* 0x045 */ u8 unk45;
    /* 0x046 */ u8 unk46;
    /* 0x047 */ u8 unk47;
    /* 0x048 */ char pad48[0x98];
    /* 0x0E0 */ s32 *ids;
} UnkBoardView;

extern "C" {

extern s32 (*jtbl_00424590[])(void);
extern s32 (*jtbl_00424610[])(void);
extern s32 (*jtbl_00424640[])(void);
extern s32 (*jtbl_00424660[])(void);

extern u8 *D_0048FD4C[];
extern u16 D_0048FD8C;
extern s32 D_0048FDB4;
extern s8 D_004906C5;
extern s16 D_004906C6;
extern s16 D_004906C8;
extern s8 D_00490719;
extern s16 D_0049071A;
extern s16 D_0049071C;
extern u8 D_004934C8[];
extern u16 D_004FE966;
extern u8 D_004FE96A;
extern u8 D_0050323B;
extern UnkBoardView *D_005033A0;
extern UnkPanelList *D_005055B8;

void *func_00100660(u32 size);
void *func_002B0730(UnkPose *pose);
void func_002B0870(UnkCamNode *cam, void *angles, s32 time, s32 mode);
void func_002B2860(UnkCamNode *cam, s32 time, s32 mode, f32 value);
u8 *func_0030BEF0(UnkMsgTable *table, s32 group, s32 kind, s32 arg);
void func_00338EA0(UnkStageEntry *entry, s32 arg1);
void func_0036DCC0(u8 mode, s32 arg);
void func_003A4780(UnkPanelItem *item, s32 arg);
void func_003A4A80(UnkPanelItem *item);
void func_003A4AE0(UnkPanelItem *item);
UnkPanelList *func_003A4B00(UnkPanelList *list);
void func_003A4B30(UnkPanelList *list, s32 arg);
void func_003A4BC0(UnkPanelList *list, u8 a, u8 b, s32 c, u8 d, u8 e, u8 f, u8 g, s32 h, s32 i);
void func_003A4CC0(UnkPanelList *list, u8 a, u8 b, u8 *script);
s32 func_003A4E30(UnkPanelList *list, u8 a, s32 *out);
s32 func_003A4EA0(UnkPanelList *list, u8 a, s32 *out);
void func_003D6D90(u8 *area, s32 x, s32 y, s32 w, s32 h, s32 arg);
void func_003B1070(void);
s32 func_003AC190(void); s32 func_003AC1A0(void); s32 func_003AC1B0(void); s32 func_003AC1C0(void);
s32 func_003AC240(void); s32 func_003AC280(void); s32 func_003AC870(void); s32 func_003ACB10(void);
s32 func_003ACF90(void); s32 func_003AD2C0(void); s32 func_003AD4D0(void); s32 func_003AD4E0(void);
s32 func_003AD510(void); s32 func_003AD5C0(void); s32 func_003AD670(void); s32 func_003AD6D0(void);
s32 func_003AD980(void); s32 func_003ADB80(void); s32 func_003ADCB0(void); s32 func_003ADD90(void);
s32 func_003ADED0(void); s32 func_003ADEE0(void); s32 func_003ADEF0(void); s32 func_003ADF00(void);
s32 func_003ADF10(void); s32 func_003ADF20(void); s32 func_003ADF30(void); s32 func_003ADF40(void);
s32 func_003ADF50(void); s32 func_003ADF60(void); s32 func_003ADF70(void); s32 func_003ADF80(void);
s32 func_003ADF90(void); s32 func_003ADFA0(void); s32 func_003ADFD0(void); s32 func_003AE050(void);
s32 func_003AE0F0(void); s32 func_003AE180(void); s32 func_003AE2E0(void); s32 func_003AE3E0(void);
s32 func_003AE470(void); s32 func_003AE500(void); s32 func_003AE610(void); s32 func_003AE6C0(void);
s32 func_003AE7C0(void); s32 func_003AE940(void); s32 func_003AEC20(void); s32 func_003AF810(void);
s32 func_003AF840(void); s32 func_003AFAF0(void); s32 func_003AFC10(void); s32 func_003AFC30(void);
s32 func_003AFC50(void); s32 func_003AFC80(void); s32 func_003B02E0(void); s32 func_003B0460(void);
s32 func_003B0DD0(void); s32 func_003B0E10(void); s32 func_003B1040(void); s32 func_003B1110(void);
s32 func_003B1500(void); s32 func_003B1780(void); s32 func_003B18C0(void);

}

s32 func_003AC190(void) {
    return 1;
}

s32 func_003AC1A0(void) {
    return 1;
}

s32 func_003AC1B0(void) {
    return 1;
}

s32 func_003AC1C0(void) {
    u8 *msg = func_0030BEF0(D_004FDFD0->msgs, 11, 2, 0);
    UnkActor *actor = &D_004FEA30[D_0050323B];
    D_0048FDB4 = msg[actor->info->id * 2 + 1] + 0x120;
    return 1;
}

s32 func_003AC240(void) {
    func_0030BEF0(D_004FDFD0->msgs, 11, 2, 0);
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003AC280);

INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003AC870);

INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003ACB10);

INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003ACF90);

INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003AD2C0);

s32 func_003AD4D0(void) {
    return 1;
}

s32 func_003AD4E0(void) {
    return jtbl_00424590[D_0048FDA1]();
}

INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003AD510);

INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003AD5C0);

INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003AD670);

INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003AD6D0);

INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003AD980);

INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003ADB80);

INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003ADCB0);

INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003ADD90);

s32 func_003ADED0(void) {
    return 1;
}

s32 func_003ADEE0(void) {
    return 1;
}

s32 func_003ADEF0(void) {
    return 1;
}

s32 func_003ADF00(void) {
    return 1;
}

s32 func_003ADF10(void) {
    return 1;
}

s32 func_003ADF20(void) {
    return 1;
}

s32 func_003ADF30(void) {
    return 1;
}

s32 func_003ADF40(void) {
    return 1;
}

s32 func_003ADF50(void) {
    return 1;
}

s32 func_003ADF60(void) {
    return 1;
}

s32 func_003ADF70(void) {
    return 1;
}

s32 func_003ADF80(void) {
    return 1;
}

s32 func_003ADF90(void) {
    return 1;
}

s32 func_003ADFA0(void) {
    return jtbl_00424610[D_0048FDA1]();
}

s32 func_003ADFD0(void) {
    if (D_0048FD40[D_0048FD9C] != 0) {
        UnkPanelList *list = (UnkPanelList *)func_00100660(0x108);
        if (list != NULL) {
            list = func_003A4B00(list);
        }
        D_005055B8 = list;
    } else {
        func_003A4B30(D_005055B8, 1);
    }
    D_0048FD9C += 1;
    return 1;
}

s32 func_003AE050(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    func_003A4BC0(D_005055B8, op[0], op[1], (u16)((op[3] << 8) | op[2]), op[6], op[7], op[8], op[9], (u16)((op[5] << 8) | op[4]), op[10]);
    D_0048FD9C += 11;
    return 1;
}

#ifdef NON_MATCHING
s32 func_003AE0F0(void) {
    if (D_005055B8 != NULL) {
        UnkPanelItem *item = D_005055B8->items[D_005055B8->current];
        if (item != NULL) {
            if (D_0048FD40[D_0048FD9C] != 0) {
                func_003A4A80(item);
            } else {
                func_003A4AE0(item);
            }
        }
    }
    D_0048FD9C += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003AE0F0);
#endif

#ifdef NON_MATCHING
s32 func_003AE180(void) {
    s32 hit = 0;
    u8 *op = D_0048FD40 + D_0048FD9C;
    UnkPanelItem *item = D_005055B8->items[D_005055B8->current];
    u16 value = (op[2] << 8) | op[1];
    if (item != NULL) {
        switch (op[0]) {
        case 0:
            if (item->unk04 == value) {
                hit = 1;
            }
            break;
        case 1:
            if ((item->unk04 * 100) / item->unk06 < value) {
                hit = 1;
            }
            break;
        case 2:
            if ((item->unk04 * 100) / item->unk06 > value) {
                hit = 1;
            }
            break;
        }
    }
    if (hit) {
        D_0048FD9C = (u16)((op[4] << 8) | op[3]);
    }
    D_0048FD9C += 5;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003AE180);
#endif

#ifdef NON_MATCHING
s32 func_003AE2E0(void) {
    u8 grow = D_0048FD40[D_0048FD9C];
    UnkPanelItem *item = D_005055B8->items[D_005055B8->current];
    u8 *size;
    s32 x0 = item->unk10 - grow;
    s32 y0;
    s32 x1;
    s32 y1;
    if (x0 < 0) {
        x0 = 0;
    }
    y0 = item->unk11 - grow;
    if (y0 < 0) {
        y0 = 0;
    }
    x1 = item->unk12 + grow;
    size = D_005033A0->sizes[D_005033A0->size];
    if (x1 >= size[0]) {
        x1 = size[0] - 1;
    }
    y1 = item->unk13 + grow;
    if (y1 >= size[1]) {
        y1 = size[1] - 1;
    }
    func_003D6D90(D_004934C8, (u8)x0, (u8)y0, (u8)(x1 - x0 + 1), (u8)(y1 - y0 + 1), 1);
    D_0048FD9C += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003AE2E0);
#endif

#ifdef NON_MATCHING
s32 func_003AE3E0(void) {
    u8 *op = D_0048FD40 + D_0048FD9C;
    func_003A4CC0(D_005055B8, op[0], op[1], op + (op[2] | (op[3] << 8) | (op[4] << 16) | (op[5] << 24)) + 2);
    D_0048FD9C += 6;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003AE3E0);
#endif

#ifdef NON_MATCHING
s32 func_003AE470(void) {
    UnkPanelItem *item = D_005055B8->items[D_005055B8->current];
    if (item != NULL) {
        if (item->script != NULL) {
            D_0048FD4C[D_0048FD8C++] = D_0048FD40 + D_0048FD9C;
            D_0048FD40 = item->script;
            D_0048FD9C = 0;
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003AE470);
#endif

#ifdef NON_MATCHING
s32 func_003AE500(void) {
    UnkPanelItem **slot;
    if (D_0048FD40[D_0048FD9C] != 0) {
        s32 id = D_005033A0->ids[D_005055B8->items[D_005055B8->current]->unk01];
        func_00338EA0(id < 0 ? NULL : D_004869B0->entries[id], 0);
        slot = &D_005055B8->items[D_005055B8->current];
        if (*slot != NULL) {
            func_003A4780(*slot, 1);
            *slot = NULL;
        }
    } else {
        slot = &D_005055B8->items[D_005055B8->current];
        if (*slot != NULL) {
            func_003A4780(*slot, 1);
            *slot = NULL;
        }
    }
    D_0048FD9C += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003AE500);
#endif

s32 func_003AE610(void) {
    s32 out;
    u8 *op = D_0048FD40 + D_0048FD9C;
    u8 arg = op[1];
    switch (op[0]) {
    case 0:
        if (func_003A4E30(D_005055B8, arg, &out)) {
            D_005055B8->current = out;
        }
        break;
    case 1:
        if (func_003A4EA0(D_005055B8, arg, &out)) {
            D_005055B8->current = out;
        }
        break;
    case 2:
        D_005055B8->current = arg;
        break;
    }
    return 1;
}

#ifdef NON_MATCHING
s32 func_003AE6C0(void) {
    UnkPanelItem *item = D_005055B8->items[D_005055B8->current];
    if (D_0048FD40[D_0048FD9C] != 0) {
        s32 id = D_005033A0->ids[item->unk01];
        func_00338EA0(id < 0 ? NULL : D_004869B0->entries[id], 1);
    } else {
        s32 id = D_005033A0->ids[item->unk01];
        func_00338EA0(id < 0 ? NULL : D_004869B0->entries[id], 0);
    }
    D_0048FD9C += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003AE6C0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003AE7C0);

INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003AE940);

INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003AEC20);

s32 func_003AF810(void) {
    return jtbl_00424640[D_0048FDA1]();
}

INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003AF840);

#ifdef NON_MATCHING
s32 func_003AFAF0(void) {
    if (D_004FE96A & 0x10) {
        switch (D_005033A0->unk45) {
        case 13:
            break;
        case 11:
        case 23:
            func_002B0870(D_004877F8, func_002B0730(&D_004877F8->saved), 12, 0);
            func_002B2860(D_004877F8, 12, 0, D_004877F8->savedUnk84);
            D_004FE96A &= 0xEF;
            break;
        case 12:
        case 24:
            func_002B0870(D_004877F8, func_002B0730(&D_004877F8->saved), 12, 0);
            func_002B2860(D_004877F8, 12, 0, D_004877F8->savedUnk84);
            D_004FE96A &= 0xEF;
            break;
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003AFAF0);
#endif

s32 func_003AFC10(void) {
    D_004FE96A &= 0xEF;
    return 1;
}

s32 func_003AFC30(void) {
    D_005033A0->unk47 = D_005033A0->unk45;
    return 1;
}

s32 func_003AFC50(void) {
    u8 mode = D_005033A0->unk47;
    D_005033A0->unk45 = mode;
    func_0036DCC0(mode, 0);
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003AFC80);

INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003B02E0);

INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003B0460);

INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003B0DD0);

INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003B0E10);

s32 func_003B1040(void) {
    return jtbl_00424660[D_0048FDA1]();
}

#ifdef NON_MATCHING
void func_003B1070(void) {
    UnkSlotState *state = &D_004FE10C;
    D_004FE0E0 = &D_004FEA30[0];
    D_004FE0E4 = &D_004FEA30[1];
    D_004FE966 = 1;
    state->bit14_0 = 1;
    state->damage = 10;
    D_004906C5 = 50;
    D_004906C6 = 100;
    D_004906C8 = 1000;
    D_00490719 = 50;
    D_0049071A = 100;
    D_0049071C = 1000;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003B1070);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003B1110);

INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003B1500);

#ifdef NON_MATCHING
s32 func_003B1780(void) {
    UnkActor *actor;
    u8 *op = D_0048FD40 + D_0048FD9C;
    switch (op[0]) {
    case 0:
        D_004FE966 = D_004FE0E0 - D_004FEA30;
        break;
    case 1:
        D_004FE966 = D_004FE0E4 - D_004FEA30;
        break;
    }
    actor = &D_004FEA30[D_004FE966];
    if (actor->info->unk06 < 100) {
        D_0048FD9C += (s16)((op[2] << 8) | op[1]);
        D_0048FD9C += 1;
    } else {
        D_0048FD9C += 3;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003B1780);
#endif

#ifdef NON_MATCHING
s32 func_003B18C0(void) {
    UnkActor *actor;
    switch (D_0048FD40[D_0048FD9C]) {
    case 0:
        actor = D_004FE0E0;
        break;
    case 1:
        actor = D_004FE0E4;
        break;
    default:
        actor = &D_004FEA30[D_004FE966];
        break;
    }
    actor->info->unk06 += actor->unk15C;
    actor->unk15C = 0;
    D_0048FD9C += 1;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_3AC190", func_003B18C0);
#endif
