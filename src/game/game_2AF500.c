#include "common.h"
#include "game/anim.h"

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

/* An object with three floats animated by func_002B61D0; func_002B0150 sets its flags when an
 * animation step runs. */
typedef struct UnkAnimObj {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
    /* 0x0C */ char pad0C[0x24];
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

/* Caches a vector at 0x10 (computed by func_001DBF80 from the data there); flags bit 2 marks
 * it valid. */
typedef struct UnkObj2B0730 {
    /* 0x00 */ char pad00[0x10];
    /* 0x10 */ UnkVec4 vec;
    /* 0x20 */ char pad20[0x10];
    /* 0x30 */ u32 flags;
} UnkObj2B0730;

/* The object at D_00470B30 and the chain to a drawable with a virtual setter at 0x5C. */
typedef struct UnkColorResult {
    s32 value;
} UnkColorResult;

class UnkDrawable {
public:
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual UnkColorResult unk5C(u32 color);
};

typedef struct UnkDrawableList {
    /* 0x00 */ char pad00[0x10];
    /* 0x10 */ UnkDrawable **data;
} UnkDrawableList;

typedef struct UnkScene {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ UnkDrawableList *list;
} UnkScene;

typedef struct UnkObj2AF8A0 {
    /* 0x0000 */ char pad0000[0x7618];
    /* 0x7618 */ u8 unk7618;
} UnkObj2AF8A0;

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

extern UnkScene *D_00470B30;
extern s32 D_00470C80;
extern const char *D_00470C98;
extern UnkIdTable *D_004869B0;
extern UnkOffsetEntry *D_00415030[32];
extern s32 *D_004150B0[];
extern UnkSlotSys D_00486FD0;

u16 func_002AF930(void);
void func_001DBF80(UnkVec4 *v, f32 *x, f32 *y, f32 *z);
s32 func_00318890(u16 flag);
s32 func_002AF8A0(UnkObj2AF8A0 *obj);
UnkVec4 *func_002B0730(UnkObj2B0730 *obj);
u8 *func_002AFC00(u8 *obj);
void func_002B0150(void *value, UnkAnimObj *obj);
void func_002B04E0(UnkAnimObj *obj, s32 arg1, s32 arg2, f32 target);
void func_002B0540(UnkAnimObj *obj, s32 arg1, s32 arg2, f32 target);
void func_002B05A0(UnkAnimObj *obj, s32 arg1, s32 arg2, f32 target);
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
/* Registers `callback(value, arg)` on the animation of the value at `value`. */
void func_002B6360(void *value, void (*callback)(void *, UnkAnimObj *), UnkAnimObj *arg);
void func_002B6520(u8 *arg0, u8 *arg1, s32 arg2);

}

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AF500);

/* Sets the color of the scene's first drawable from game flag 0x454. */
s32 func_002AF8A0(UnkObj2AF8A0 *obj) {
    if (obj->unk7618) {
        if (func_00318890(0x454)) {
            D_00470B30->list->data[0]->unk5C(0xCB7355);
        } else {
            D_00470B30->list->data[0]->unk5C(0x3F940A);
        }
    }
    return 0;
}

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

u8 *func_002AFC00(u8 *obj) {
    *obj = 0;
    return obj;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AFC10);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AFD20);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AFDA0);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AFEB0);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AFF50);

void func_002B0150(void *value, UnkAnimObj *obj) {
    obj->flags |= 3;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B0160);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B0210);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B02D0);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B0360);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B03F0);

void func_002B04E0(UnkAnimObj *obj, s32 arg1, s32 arg2, f32 target) {
    func_002B61D0(&obj->x, &target, arg1, 7, arg2);
    func_002B6360(&obj->x, func_002B0150, obj);
    obj->flags |= 3;
}

void func_002B0540(UnkAnimObj *obj, s32 arg1, s32 arg2, f32 target) {
    func_002B61D0(&obj->y, &target, arg1, 7, arg2);
    func_002B6360(&obj->y, func_002B0150, obj);
    obj->flags |= 3;
}

void func_002B05A0(UnkAnimObj *obj, s32 arg1, s32 arg2, f32 target) {
    func_002B61D0(&obj->z, &target, arg1, 7, arg2);
    func_002B6360(&obj->z, func_002B0150, obj);
    obj->flags |= 3;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002B0600);

UnkVec4 *func_002B0730(UnkObj2B0730 *obj) {
    f32 x, y, z;

    if (obj->flags & 4) {
        return &obj->vec;
    }
    func_001DBF80(&obj->vec, &x, &y, &z);
    obj->vec.x = x;
    obj->vec.y = y;
    obj->vec.z = z;
    obj->vec.w = 1.0f;
    obj->flags |= 4;
    return &obj->vec;
}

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
