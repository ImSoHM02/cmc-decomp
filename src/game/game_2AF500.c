#include "common.h"
#include "game/anim.h"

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

typedef struct UnkVec4 {
    f32 x, y, z, w;
} UnkVec4;

typedef struct UnkObj2B2860 {
    /* 0x00 */ char pad00[0x74];
    /* 0x74 */ UnkVec4 vec;
    /* 0x84 */ f32 value;
} UnkObj2B2860;

typedef struct UnkObj2B2B40 {
    /* 0x000 */ char pad000[0x14C];
    /* 0x14C */ u32 flags;
} UnkObj2B2B40;

typedef struct UnkObj2B13C0 {
    /* 0x00 */ char pad00[0x10];
    /* 0x10 */ UnkVec4 vec;
} UnkObj2B13C0;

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
    /* 0x14 */ u16 unk14;
    /* 0x16 */ u16 unk16;
    /* 0x18 */ char pad18[4];
} UnkSlot;

typedef struct UnkSlotSys {
    /* 0x000 */ char pad000[0x108];
    /* 0x108 */ UnkSlot slots[1];
} UnkSlotSys;

typedef struct UnkIdEntry {
    /* 0x00 */ char pad00[0xF4];
    /* 0xF4 */ u16 id;
} UnkIdEntry;

typedef struct UnkIdTable {
    /* 0x0000 */ char pad0000[0x6E00];
    /* 0x6E00 */ UnkIdEntry *entries[256];
} UnkIdTable;

extern "C" {

extern s32 D_00470C80;
extern const char *D_00470C98;
extern UnkIdTable *D_004869B0;
extern UnkOffsetEntry *D_00415030[32];
extern s32 *D_004150B0[];
extern UnkSlotSys D_00486FD0;

u16 func_002AF930(void);
void func_002B0150(void);
void func_002B04E0(UnkAnimObj *obj, s32 arg1, s32 arg2, f32 target);
void *func_002B09D0(UnkObj2B09D0 *obj);
void func_002B0A10(UnkObj2B09D0 *obj, void *sub);
UnkVec4 *func_002B12D0(UnkVec4 *v, f32 x, f32 y, f32 z, f32 w);
void func_002B13A0(u8 *arg0, s32 arg1);
s32 func_002B13C0(UnkObj2B13C0 *obj);
s32 func_002B16C0(u16 table, u16 index);
s32 func_002B1720(u16 table, u16 index);
s32 func_002B1770(s32 slot);
u16 func_002B1790(s32 slot);
u16 func_002B17B0(s32 slot);
s32 func_002B1EA0(s32 slot);
s32 func_002B1EF0(s32 slot);
void func_002B27F0(void);
void func_002B2850(UnkObj2B2860 *obj, UnkVec4 *target, s32 arg2, s32 arg3);
f32 func_002B2860(UnkObj2B2860 *obj, s32 arg1, s32 arg2, f32 target);
f32 func_002B28A0(UnkObj2B2860 *obj, s32 arg1, s32 arg2, f32 delta);
void func_002B2B40(UnkObj2B2B40 *obj, s32 on);
void func_002B6360(void *obj, void (*callback)(void), void *arg);
void func_002B6520(u8 *arg0, u8 *arg1, s32 arg2);

}

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AF500);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AF8A0);

/* Misses on the loop induction variable and short-loop padding (docs/hard-functions.md). */
#ifdef NON_MATCHING
/* Returns the first id in 0xE000..0xEFFF that no entry uses, or 0xFFFF. */
u16 func_002AF930(void) {
    s32 id;
    s32 i;

    for (id = 0xE000; id < 0xF000; id++) {
        for (i = 0; i < 256; i++) {
            UnkIdEntry *entry = D_004869B0->entries[i];

            if (entry != NULL && entry->id == id) {
                break;
            }
        }
        if (i == 256) {
            return id;
        }
    }
    return 0xFFFF;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AF930);
#endif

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

UnkVec4 *func_002B12D0(UnkVec4 *v, f32 x, f32 y, f32 z, f32 w) {
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
    return v;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B12F0);

void func_002B13A0(u8 *arg0, s32 arg1) {
    func_002B6520(arg0, arg0 + 1, arg1);
}

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B13B0);

/* Asks whether an animation targets obj->vec. */
s32 func_002B13C0(UnkObj2B13C0 *obj) {
    return func_002B5EE0((u32)&obj->vec, (u32)(&obj->vec + 1));
}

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

s32 func_002B1770(s32 slot) {
    return D_00486FD0.slots[slot].unk10;
}

u16 func_002B1790(s32 slot) {
    return D_00486FD0.slots[slot].unk14;
}

u16 func_002B17B0(s32 slot) {
    return D_00486FD0.slots[slot].unk16;
}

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

/* Matches, but its string is in the data the image keeps as assembly (D_00440CA0); it links
 * from C once this unit's data is split. */
#ifdef NON_MATCHING
/* Sets the Alchemy configuration file's path. */
void func_002B27F0(void) {
    D_00470C98 = "cdrom0:\\ALCHEMY.INI;1";
    D_00470C80 = 2;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B27F0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B2810);

void func_002B2850(UnkObj2B2860 *obj, UnkVec4 *target, s32 arg2, s32 arg3) {
    func_002B61D0(&obj->vec, target, arg2, 10, arg3);
}

f32 func_002B2860(UnkObj2B2860 *obj, s32 arg1, s32 arg2, f32 target) {
    f32 old = obj->value;

    func_002B61D0(&obj->value, &target, arg1, 7, arg2);
    return old;
}

f32 func_002B28A0(UnkObj2B2860 *obj, s32 arg1, s32 arg2, f32 delta) {
    f32 old = obj->value;
    f32 target = old + delta;

    func_002B61D0(&obj->value, &target, arg1, 7, arg2);
    return old;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B28F0);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B2A60);

void func_002B2B40(UnkObj2B2B40 *obj, s32 on) {
    if (on) {
        obj->flags |= 1;
    } else {
        obj->flags &= ~1;
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B2B70);
