#include "common.h"

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

/* An object whose first member is a float animated by func_002B61D0. */
typedef struct UnkAnimObj {
    /* 0x00 */ f32 value;
    /* 0x04 */ char pad04[0x2C];
    /* 0x30 */ s32 flags;
} UnkAnimObj;

typedef struct UnkObj2B09D0 {
    /* 0x00 */ char pad00[0x10];
    /* 0x10 */ char sub[0x20];
    /* 0x30 */ s32 flags;
} UnkObj2B09D0;

typedef struct UnkObj2B2860 {
    /* 0x00 */ char pad00[0x84];
    /* 0x84 */ f32 value;
} UnkObj2B2860;

/* An offset table entry: a 31-bit offset and a flag in the top bit. */
typedef struct UnkOffsetEntry {
    u32 offset : 31;
    u32 flag : 1;
} UnkOffsetEntry;

/* 28-byte slots in the global at 0x486FD0. */
typedef struct UnkSlot {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 value;
    /* 0x08 */ char pad08[8];
    /* 0x10 */ s32 unk10;
    /* 0x14 */ char pad14[8];
} UnkSlot;

typedef struct UnkSlotSys {
    /* 0x000 */ char pad000[0x108];
    /* 0x108 */ UnkSlot slots[1];
} UnkSlotSys;

extern "C" {

extern UnkOffsetEntry *D_00415030[32];
extern s32 *D_004150B0[];
extern UnkSlotSys D_00486FD0;

void func_002B0150(void);
void func_002B04E0(UnkAnimObj *obj, s32 arg1, s32 arg2, f32 target);
void *func_002B09D0(UnkObj2B09D0 *obj);
void func_002B0A10(UnkObj2B09D0 *obj, void *sub);
s32 func_002B16C0(u16 table, u16 index);
s32 func_002B1720(u16 table, u16 index);
s32 func_002B1EA0(s32 slot);
s32 func_002B1EF0(s32 slot);
f32 func_002B2860(UnkObj2B2860 *obj, s32 arg1, s32 arg2, f32 target);
void func_002B61D0(f32 *value, f32 *target, s32 arg2, s32 mode, s32 arg4);
void func_002B6360(void *obj, void (*callback)(void), void *arg);

}

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AF500);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AF8A0);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AF930);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AF9B0);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AFAA0);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AFB60);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AFB80);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AFC00);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AFC10);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AFD20);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AFDA0);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AFEB0);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AFF50);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B0150);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B0160);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B0210);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B02D0);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B0360);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B03F0);

void func_002B04E0(UnkAnimObj *obj, s32 arg1, s32 arg2, f32 target) {
    func_002B61D0(&obj->value, &target, arg1, 7, arg2);
    func_002B6360(obj, func_002B0150, obj);
    obj->flags |= 3;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B0540);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B05A0);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B0600);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B0730);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B07B0);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B0870);

void *func_002B09D0(UnkObj2B09D0 *obj) {
    if (obj->flags & 4) {
        func_002B0A10(obj, obj->sub);
    }
    return obj->sub;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B0A10);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B0AE0);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B0BF0);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B0DA0);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B1080);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B1220);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B12D0);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B12F0);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B13A0);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B13B0);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B13C0);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B13D0);

/* Size of entry `index` of table `table`, rounded up to 2 KB. */
s32 func_002B16C0(u16 table, u16 index) {
    UnkOffsetEntry *entry = D_00415030[table & 0x1F] + index;

    return (entry[1].offset - entry[0].offset + 0x7FF) & ~0x7FF;
}

s32 func_002B1720(u16 table, u16 index) {
    s32 *entries = D_004150B0[table];

    if (entries == (s32 *)-1) {
        return 0;
    }
    return entries[index];
}

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B1770);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B1790);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B17B0);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B17D0);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B1B10);

s32 func_002B1EA0(s32 slot) {
    UnkSlot *s;

    if (slot < 0) {
        return 0;
    }
    s = &D_00486FD0.slots[slot];
    if (s->state == 7) {
        s->state = 0;
    }
    return s->value;
}

s32 func_002B1EF0(s32 slot) {
    UnkSlot *s;

    if (slot < 0) {
        return 0;
    }
    s = &D_00486FD0.slots[slot];
    return s->unk10;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B1F30);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B1F70);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B1FE0);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B20A0);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B2130);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B2300);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B2500);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B27F0);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B2810);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B2850);

f32 func_002B2860(UnkObj2B2860 *obj, s32 arg1, s32 arg2, f32 target) {
    f32 old = obj->value;

    func_002B61D0(&obj->value, &target, arg1, 7, arg2);
    return old;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B28A0);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B28F0);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B2A60);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B2B40);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B2B70);
