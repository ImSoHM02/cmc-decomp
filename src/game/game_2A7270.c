#include "common.h"
#include "game/actor.h"

/* The first functions of the game region. Compiled as C++ (configure.py), so functions that
 * keep their func_XXXXXXXX names are extern "C". */

/* A pointer position: func_002A8EC0 sets 0x00/0x04, the press and release handlers set
 * 0x28..0x3C. */
typedef struct UnkCursor {
    /* 0x00 */ s32 x;
    /* 0x04 */ s32 y;
    /* 0x08 */ char unk08[0x20]; /* filled by func_002A8F20 */
    /* 0x28 */ s32 pressX;
    /* 0x2C */ s32 pressY;
    /* 0x30 */ s32 curX;
    /* 0x34 */ s32 curY;
    /* 0x38 */ s32 pressed;
    /* 0x3C */ s32 unk3C;
} UnkCursor;

/* The object at D_004864C8, called through its vtable (first virtual function at 0x08). */
class UnkSystem {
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
    virtual s32 unk54();
};

typedef struct UnkVec3 {
    f32 x, y, z;
} UnkVec3;

typedef struct UnkVec4 {
    f32 x, y, z, w;
} UnkVec4;

/* A reference-counted Alchemy object: the count is the low 23 bits of the word at 0x04. */
typedef struct UnkRefObject {
    /* 0x00 */ void *vtable;
    /* 0x04 */ s32 refCount;
} UnkRefObject;

typedef struct UnkRefSlot {
    UnkRefObject *object;
} UnkRefSlot;

typedef struct UnkBig {
    /* 0x00000 */ char pad00000[0x185D8];
    /* 0x185D8 */ u32 flags185D8;
    /* 0x185DC */ void *unk185DC;
    /* 0x185E0 */ void *unk185E0;
} UnkBig;

typedef struct UnkView {
    /* 0x0000 */ char pad0000[0x100C];
    /* 0x100C */ char projection[0x40];
} UnkView;

typedef struct UnkRectObj {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ f32 left;
    /* 0x0C */ f32 top;
    /* 0x10 */ f32 right;
    /* 0x14 */ f32 bottom;
} UnkRectObj;

typedef struct UnkFlagsObj {
    /* 0x000 */ char pad000[0x2B0];
    /* 0x2B0 */ u16 unk2B0;
    /* 0x2B2 */ char pad2B2[2];
    /* 0x2B4 */ u32 flags;
} UnkFlagsObj;

typedef struct UnkMgr {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ UnkCursor *cursor;
    /* 0x0C */ char pad0C[0x40];
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ s32 unk50;
    /* 0x54 */ char pad54[4];
    /* 0x58 */ s8 unk58;
    /* 0x59 */ s8 unk59;
} UnkMgr;

typedef struct UnkEvent {
    /* 0x00 */ char pad00[0xC];
    /* 0x0C */ s16 x;
    /* 0x0E */ s16 y;
} UnkEvent;

/* A timed value slot (func_002AA7D0 sets it to the clock D_00493380 plus a delay). */
typedef struct UnkTimedSlot {
    /* 0x00 */ s64 time;
    /* 0x08 */ s32 value;
    /* 0x0C */ char pad0C[4];
} UnkTimedSlot;

/* D_00486550 and D_004866A8 (0x158 bytes apart): two timed slots at 0x138 each. */
typedef struct UnkTimedObj {
    /* 0x000 */ char pad000[0x116];
    /* 0x116 */ u16 unk116;
    /* 0x118 */ u16 unk118;
    /* 0x11A */ char pad11A[0x1E];
    /* 0x138 */ UnkTimedSlot slots[2];
} UnkTimedObj;

extern "C" {

void func_002A8F20(UnkCursor *cursor, char *area, f32 a, f32 b, f32 c, f32 d);

extern UnkBig *D_00486518;
extern UnkTimedObj D_00486550;
extern UnkTimedObj D_004866A8;
/* The 16 keys whose bits func_002AA8E0 and func_002AA950 set and clear. */
extern s32 D_00415130[16];
extern UnkBits8 D_00492640;
extern s64 D_00493380;

void func_00340C20(void);
void func_003D4F40(void);

extern u8 D_004864C0;
extern UnkSystem *D_004864C8;
extern UnkMgr *D_004864D0;
extern s32 D_004864D8;
extern s32 D_004864E0;

void func_001DA430(f32 radians);
void func_001DA850(f32 radians);
void func_001DAA00(void *matrix, f32 left, f32 right, f32 bottom, f32 top, f32 near, f32 far);
void func_001DBAC0(s32 arg0, s32 arg1);
void func_0015F5D0(UnkRefObject *object);
void func_00322A80(void *object, s32 flags);
void func_002A8120(UnkView *view);
UnkRefSlot *func_002A8AA0(UnkRefSlot *slot, UnkRefObject *object);
void func_002AA750(UnkBig *big, s32 which);
void func_002A94E0(void *arg0, UnkVec4 *v);
void *func_002A8DD0(void *arg0);
void func_002A8D60(s32 arg0, s32 arg1);
void func_002A8D70(f32 degrees);
void func_002A8D90(f32 degrees);
UnkVec3 *func_002A8DB0(UnkVec3 *v, f32 x, f32 y, f32 z);
UnkVec4 *func_002A8DE0(UnkVec4 *v, f32 x, f32 y, f32 z, f32 w);
s32 func_002A8E00(void);
s32 func_002A8E10(void);
u8 func_002A8E20(void);
void func_002A8E30(void);
s32 func_002A8E40(void);
void func_002A8EC0(UnkCursor *cursor, s32 x, s32 y);
void func_002A8ED0(UnkCursor *cursor, s32 x, s32 y);
void func_002A8EF0(UnkCursor *cursor, s32 x, s32 y);
void func_002A8F00(UnkCursor *cursor, s32 x, s32 y);
void func_002A9540(UnkRectObj *obj, f32 left, f32 top, f32 right, f32 bottom);
void func_002AA8E0(s32 arg0, s32 key);
void func_002AA950(s32 arg0, s32 key);
u16 func_002AB2D0(UnkFlagsObj *obj, u16 value);
u32 func_002AB2F0(UnkFlagsObj *obj, u32 mask, s32 mode);

void func_002A7270(s32 arg0, s32 arg1, s32 arg2) {
    UnkMgr *mgr = D_004864D0;

    mgr->unk0 = arg1;
    mgr->unk4 = arg2;
    func_002A8EC0(mgr->cursor, arg1, arg2);
}

void func_002A7290(s32 arg0, s32 arg1) {
    switch (arg1) {
    case 27:
        D_004864C0 = 1;
        break;
    }
    func_002AA8E0(arg0, arg1);
}

void func_002A72C0(s32 arg0, s32 key) {
    func_002AA950(arg0, key);
}

void func_002A72D0(s32 arg0, UnkEvent *event, s32 mode) {
    s32 x = event->x;
    s32 y = event->y;
    UnkMgr *mgr = D_004864D0;

    mgr->unk50 = 1;
    mgr->unk59 = 0;
    mgr->unk58 = 0;
    switch (mode) {
    case 0:
        func_002A8ED0(mgr->cursor, x, y);
        mgr->unk58 = 1;
        break;
    case 1:
        mgr->unk4C = y;
        mgr->unk59 = 1;
        break;
    }
}

void func_002A7340(s32 arg0, UnkEvent *event, s32 mode) {
    s32 x = event->x;
    s32 y = event->y;
    UnkMgr *mgr = D_004864D0;

    mgr->unk50 = 1;
    mgr->unk59 = 0;
    mgr->unk58 = 0;
    switch (mode) {
    case 0:
        func_002A8F00(mgr->cursor, x, y);
        mgr->unk58 = 0;
        break;
    case 1:
        mgr->unk59 = 0;
        break;
    }
}

}

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A73B0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A7560);

extern "C" void func_002A76A0(void) {
    func_00340C20();
    func_003D4F40();
}

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A76D0);

/* Sets an orthographic projection for the 640x448 screen. */
void func_002A8120(UnkView *view) {
    func_001DAA00(&view->projection, 0.0f, 639.0f, 447.0f, 0.0f, -100.0f, 100.0f);
}

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A8160);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A83A0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A89A0);

/* Assigns `object` to a reference slot: takes a reference on the new object and drops the one
 * held on the old (the inlined smart pointer assignment). */
UnkRefSlot *func_002A8AA0(UnkRefSlot *slot, UnkRefObject *object) {
    UnkRefObject *old;

    if (object != NULL) {
        object->refCount++;
    }
    old = slot->object;
    if (old != NULL) {
        old->refCount--;
        if ((old->refCount & 0x7FFFFF) == 0) {
            func_0015F5D0(old);
        }
    }
    slot->object = object;
    return slot;
}

extern "C" void *func_002A8B20(void *p) {
    return p;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A8B30);

extern "C" igMatrix44f *func_002A8D30(igMatrix44f *dst, const igMatrix44f *src) {
    func_001D9F90(dst, src);
    return dst;
}

void func_002A8D60(s32 arg0, s32 arg1) {
    func_001DBAC0(arg1, arg0);
}

void func_002A8D70(f32 degrees) {
    func_001DA850(0.017453292f * degrees);
}

void func_002A8D90(f32 degrees) {
    func_001DA430(0.017453292f * degrees);
}

UnkVec3 *func_002A8DB0(UnkVec3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
    return v;
}

void *func_002A8DD0(void *arg0) {
    return arg0;
}

UnkVec4 *func_002A8DE0(UnkVec4 *v, f32 x, f32 y, f32 z, f32 w) {
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
    return v;
}

s32 func_002A8E00(void) {
    return D_004864D8;
}

s32 func_002A8E10(void) {
    return D_004864E0;
}

u8 func_002A8E20(void) {
    return D_004864C0;
}

void func_002A8E30(void) {
    D_004864C0 = 1;
}

s32 func_002A8E40(void) {
    return D_004864C8->unk54();
}

extern "C" UnkCursor *func_002A8E60(UnkCursor *cursor, s32 x, s32 y) {
    f32 zero = 0.0f;

    cursor->pressX = 0;
    cursor->pressY = 0;
    cursor->curX = 0;
    cursor->curY = 0;
    cursor->pressed = 0;
    cursor->unk3C = 0;
    cursor->x = x;
    cursor->y = y;
    func_002A8F20(cursor, cursor->unk08, zero, zero, zero, zero);
    return cursor;
}

void func_002A8EC0(UnkCursor *cursor, s32 x, s32 y) {
    cursor->x = x;
    cursor->y = y;
}

void func_002A8ED0(UnkCursor *cursor, s32 x, s32 y) {
    cursor->pressX = cursor->curX = x;
    cursor->pressY = cursor->curY = y;
    cursor->pressed = 1;
}

void func_002A8EF0(UnkCursor *cursor, s32 x, s32 y) {
    cursor->curX = x;
    cursor->curY = y;
}

void func_002A8F00(UnkCursor *cursor, s32 x, s32 y) {
    cursor->curX = x;
    cursor->curY = y;
    cursor->pressed = 0;
    cursor->unk3C = 0;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A8F20);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A9150);

/* Misses only on the callee's name: 2.3 calls sqrt__Fd even with an extern "C" declaration
   (docs/hard-functions.md). */
#ifdef NON_MATCHING
extern "C" double sqrt(double x);
/* Given a and the two lengths b and c: r = |(b, c)|; returns sqrt(a*a - r*r) while r is below
   a / sqrt(2), else (a / sqrt(2))^2 / r. */
extern "C" f32 func_002A9350(f32 a, f32 b, f32 c) {
    f32 r = sqrt(b * b + c * c);
    if (r < 0.70710677f * a) {
        return sqrt(a * a - r * r);
    } else {
        f32 t = a / 1.4142135f;
        return t * t / r;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A9350);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A93F0);

/* Misses on multiply-add selection and the FPU hazard padding (docs/hard-functions.md). */
/* Divides each component of v by v's squared length. */
void func_002A94E0(void *arg0, UnkVec4 *v) {
    f32 d = v->x * v->x + v->y * v->y + v->z * v->z + v->w * v->w;

    v->x = v->x / d;
    v->y = v->y / d;
    v->z = v->z / d;
    v->w = v->w / d;
}

void func_002A9540(UnkRectObj *obj, f32 left, f32 top, f32 right, f32 bottom) {
    obj->left = left;
    obj->top = top;
    obj->right = right;
    obj->bottom = bottom;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A9560);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A96B0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A97E0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A9900);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A9A00);

extern "C" bool func_002A9B80(void) {
    return !(D_00486518->flags185D8 & 0x10000);
}

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A9BB0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A9CD0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A9E20);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AA4B0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AA630);

/* Misses: the game loads the pointer through a computed field address (docs/hard-functions.md). */
#ifdef NON_MATCHING
/* Deletes one of the two objects at 0x185DC/0x185E0 (`delete p; p = NULL;` written out with
 * the deleting destructor's call). */
void func_002AA750(UnkBig *big, s32 which) {
    if (which == 0) {
        if (big->unk185DC != NULL) {
            func_00322A80(big->unk185DC, 1);
        }
        big->unk185DC = NULL;
    } else {
        if (big->unk185E0 != NULL) {
            func_00322A80(big->unk185E0, 1);
        }
        big->unk185E0 = NULL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AA750);
#endif

extern "C" void func_002AA7D0(UnkTimedObj *obj, s32 index, s64 delay, s32 value) {
    if (D_00492640.bit2) {
        obj->slots[index].time = D_00493380 + delay;
        obj->slots[index].value = value;
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AA810);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AA850);

#ifdef NON_MATCHING
/* Sets the bit of every entry of D_00415130 equal to key in both masks of D_00486550. */
void func_002AA8E0(s32 arg0, s32 key) {
    UnkTimedObj *obj = &D_00486550;
    s32 i;
    for (i = 0; i < 16; i++) {
        if (key == D_00415130[i]) {
            u16 bit = 1 << i;
            obj->unk118 |= bit;
            obj->unk116 |= bit;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AA8E0);
#endif

#ifdef NON_MATCHING
/* Clears the bit of every entry of D_00415130 equal to key in both masks of D_00486550. */
void func_002AA950(s32 arg0, s32 key) {
    UnkTimedObj *obj = &D_00486550;
    s32 i;
    for (i = 0; i < 16; i++) {
        if (key == D_00415130[i]) {
            u16 mask = ~(1 << i);
            obj->unk118 &= mask;
            obj->unk116 &= mask;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AA950);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AA9C0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AABC0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AAC30);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AACA0);

u16 func_002AB2D0(UnkFlagsObj *obj, u16 value) {
    u16 old = obj->unk2B0;

    obj->unk2B0 = value;
    return old;
}

extern "C" s32 func_002AB2E0(void) {
    return 0;
}

/* Sets the flags to `mask` (mode < 0), sets the bits of `mask` (mode > 0) or clears them
 * (mode 0); returns the old flags. */
u32 func_002AB2F0(UnkFlagsObj *obj, u32 mask, s32 mode) {
    u32 old = obj->flags;

    if (mode < 0) {
        obj->flags = mask;
    } else if (mode != 0) {
        obj->flags = old | mask;
    } else {
        obj->flags = old & ~mask;
    }
    return old;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AB330);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AB710);
