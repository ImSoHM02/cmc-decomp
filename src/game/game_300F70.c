#include "common.h"
#include <string.h>
#include "game/layer2d.h"
typedef struct UnkVec3f300 {
    f32 x, y, z;
} UnkVec3f300;
typedef struct UnkVec4f300 {
    f32 x, y, z, w;
} UnkVec4f300;
typedef struct UnkSlots1400 {
    /* 0x0000 */ char padSlots1400[0x1400];
    /* 0x1400 */ void *slots[1];
} UnkSlots1400;
typedef struct UnkFlags30 {
    /* 0x00 */ char padFlags30[0x30];
    /* 0x30 */ u32 flags;
} UnkFlags30;

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

/* 16-byte entries of the table at 0x4FDBD0 (64 of them). */
typedef struct UnkEntry {
    /* 0x0 */ u16 id;
    /* 0x2 */ u16 flags; /* bit 0: in use; bit 1: set by func_003059B0 when its flag is 0 */
    /* 0x4 */ char pad4[8];
    /* 0xC */ u8 *text; /* set by func_003048C0 (a script string, func_002B7750 unit) */
} UnkEntry;

/* The 0x3A88-byte manager at D_004FDFD0, built by func_00305AD0. */
/* An object the manager keeps (view): its position and flags (0x10000/0x20000: x/y centred). */
typedef struct UnkMgrObj {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ char pad08[0x30];
    /* 0x38 */ s32 flags;
} UnkMgrObj;

/* A text window (view of game/message.h's UnkTextWindow): its size. */
typedef struct UnkMsgWindow300 {
    /* 0x0000 */ char pad0000[0x1A2C];
    /* 0x1A2C */ s16 width;
    /* 0x1A2E */ s16 height;
} UnkMsgWindow300;

/* The message table (view of game/message.h's UnkMsgTable): its windows. */
typedef struct UnkMsgTable300 {
    /* 0x000 */ char pad000[0x200];
    /* 0x200 */ UnkMsgWindow300 *windows[64];
} UnkMsgTable300;

typedef struct UnkMgr3A88 {
    /* 0x0000 */ UnkMgrObj *objs[0xE21]; /* the n-th has the message table's window n */
    /* 0x3884 */ UnkMsgTable300 *msgs; /* the message table (game/message.h) */
    /* 0x3888 */ char pad3888[0x200];
} UnkMgr3A88;

typedef struct UnkObj306310 {
    /* 0x000 */ char pad000[0x38];
    /* 0x038 */ s32 flags;
    /* 0x03C */ u16 unk3C; /* message number in group 0xF (func_003063C0) */
    /* 0x03E */ char pad03E[0x3A];
    /* 0x078 */ char scale[0x20]; /* animated scale, set by func_002AFF50 */
    /* 0x098 */ char anim098[0x10C];
    /* 0x1A4 */ u8 data[1];
} UnkObj306310;

extern "C" {

extern u8 D_0049D6BA;
extern UnkEntry D_004FDBD0[64];
extern UnkMgr3A88 *D_004FDFD0;

void *func_0014F420(u32 size);
void func_002AFF50(void *item, UnkVec4f300 *scale, s32 time, s32 mode);
void func_002B6360(void *value, void (*callback)(void *, void *), void *arg);
void func_00302BD0(void);
void func_003039A0(void);
void func_003048C0(s32 id, u8 *text);
void func_00304940(s32 id);
UnkEntry *func_00304970(void);
UnkEntry *func_003049C0(s32 id);
void func_003059B0(s32 id, s32 show);
void func_00305A30(void);
void func_00305A90(void);
UnkMgr3A88 *func_00305AD0(UnkMgr3A88 *mgr);
void func_00305B40(UnkMgr3A88 *mgr, s32 flags);
void func_00306310(UnkObj306310 *obj, const void *src, u32 size);
u8 *func_0030BEF0(UnkMsgTable300 *table, s32 group, u16 n, s32 *size);
void func_0030A030(void *value, void *obj);

}

/* Known difference 1 (docs/compiler-id.md): the game compares the u8 with slti, as 2.3.3
   promotes it; 2.3 gives sltiu. An s32 local would copy the difference into the source
   (refused, game19b; orchestrator at the game36 merge). */
extern "C" void func_00300F70(void) {
    if (D_0049D6BA < 0x80) {
        func_003039A0();
    } else {
        func_00302BD0();
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00300FB0);

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00301730);

extern "C" s32 func_00301D90(void) {
    return 1;
}

extern "C" s32 func_00301DA0(void) {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00301DB0);

extern "C" s32 func_003023F0(void) {
    return 1;
}

extern "C" s32 func_00302400(void) {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00302410);

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00302530);

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_003026B0);

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00302900);

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00302BD0);

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00302C70);

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00302FC0);

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00303620);

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_003039A0);

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00303A40);

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00303B00);

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00303C40);

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00303D40);

extern "C" f32 func_00303F10(UnkVec3f300 *a, UnkVec3f300 *b) {
    return b->x * a->x + b->y * a->y + b->z * a->z;
}

extern "C" UnkVec4f300 *func_00303F40(UnkVec4f300 *out, UnkVec4f300 *a, UnkVec4f300 *b) {
    f32 w = a->w - b->w;
    f32 z = a->z - b->z;
    f32 y = a->y - b->y;
    f32 x = a->x - b->x;

    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
    return out;
}

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00303F90);

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_003041B0);

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00304800);

void func_003048C0(s32 id, u8 *text) {
    UnkEntry *entry = func_003049C0(id);

    if (entry == NULL) {
        entry = func_00304970();
        if (entry == NULL) {
            return;
        }
    }
    memset(entry, 0, sizeof(UnkEntry));
    entry->id = id;
    entry->text = text;
    entry->flags |= 1;
}

void func_00304940(s32 id) {
    UnkEntry *entry = func_003049C0(id);

    if (entry != NULL) {
        memset(entry, 0, sizeof(UnkEntry));
    }
}

UnkEntry *func_00304970(void) {
    s32 i;

    for (i = 0; i < 64; i++) {
        UnkEntry *entry = &D_004FDBD0[i];
        if (!(entry->flags & 1)) {
            return entry;
        }
    }
    return NULL;
}

UnkEntry *func_003049C0(s32 id) {
    s32 i;

    for (i = 0; i < 64; i++) {
        UnkEntry *entry = &D_004FDBD0[i];
        if ((entry->flags & 1) && entry->id == id) {
            return entry;
        }
    }
    return NULL;
}

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00304A20);

#ifdef NON_MATCHING
void func_003059B0(s32 id, s32 show) {
    UnkEntry *entry = func_003049C0(id);

    if (entry != NULL) {
        if (show) {
            entry->flags &= ~2;
        } else {
            entry->flags |= 2;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_003059B0);
#endif

/* Recreates the manager: `delete D_004FDFD0; D_004FDFD0 = new UnkMgr3A88;` written out with
 * the calls the compiler makes (operator new, the constructor, the deleting destructor). */
void func_00305A30(void) {
    UnkMgr3A88 *mgr;

    if (D_004FDFD0 != NULL) {
        func_00305B40(D_004FDFD0, 1);
        D_004FDFD0 = NULL;
    }
    mgr = (UnkMgr3A88 *)func_0014F420(sizeof(UnkMgr3A88));
    if (mgr != NULL) {
        mgr = func_00305AD0(mgr);
    }
    D_004FDFD0 = mgr;
}

void func_00305A90(void) {
    if (D_004FDFD0 != NULL) {
        func_00305B40(D_004FDFD0, 1);
        D_004FDFD0 = NULL;
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00305AD0);

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00305B40);

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00305BF0);

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00305D00);

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00305DA0);

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00305E40);

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00305E80);

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00305EC0);

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00305FD0);

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_003060A0);

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_003061A0);

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00306210);

void func_00306310(UnkObj306310 *obj, const void *src, u32 size) {
    memcpy(obj->data, src, size);
    obj->flags |= 4;
}

/* Loads the object's message (group 0xF, number unk3C) into its data and sets flag 4. */
extern "C" void func_00306350(UnkObj306310 *obj) {
    s32 size;
    u8 *msg = func_0030BEF0(D_004FDFD0->msgs, 0xF, obj->unk3C, &size);
    func_00306310(obj, msg, size);
    obj->flags |= 4;
}

/* Sets the object's message number, loads it and sets flag 2. */
extern "C" void func_003063C0(UnkObj306310 *obj, u16 n) {
    s32 size;
    u8 *msg;
    obj->unk3C = n;
    msg = func_0030BEF0(D_004FDFD0->msgs, 0xF, obj->unk3C, &size);
    func_00306310(obj, msg, size);
    obj->flags |= 2;
}

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00306430);

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00306490);

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_003066B0);

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00306850);

extern "C" void func_00309AE0(u8 *rgba, u8 r, u8 g, u8 b, u8 a) {
    rgba[0] = r;
    rgba[1] = g;
    rgba[2] = b;
    rgba[3] = a;
}

extern "C" void func_00309B00(void *item, s32 time, s32 mode, f32 x, f32 y, f32 z) {
    UnkVec4f300 scale;

    scale.x = x;
    scale.y = y;
    scale.z = z;
    scale.w = 1.0f;
    func_002AFF50(item, &scale, time, mode);
}

extern "C" void *func_00309B40(UnkSlots1400 *owner, s32 i) {
    return owner->slots[i];
}

extern "C" void func_00309B50(UnkFlags30 *obj) {
    obj->flags |= 3;
}

/* A list node of unit keys (func_00309B60, func_00306430). */
typedef struct UnkKeyNode {
    /* 0x0 */ s32 key; /* a slot of D_004FE0D0 */
    /* 0x4 */ char pad4[4];
    /* 0x8 */ struct UnkKeyNode *next;
} UnkKeyNode;

/* The owner of a key list (func_00309B60). */
typedef struct UnkKeyOwner {
    /* 0x0000 */ char pad0000[0x3F];
    /* 0x003F */ u8 layer; /* the units' layer base */
    /* 0x0040 */ char pad0040[0x1368];
    /* 0x13A8 */ UnkKeyNode *head;
} UnkKeyOwner;

extern "C" void func_00309B60(UnkKeyOwner *owner, s32 layer);

#ifdef NON_MATCHING
void func_00309B60(UnkKeyOwner *owner, s32 layer) {
    UnkUnit *unit;
    UnkKeyNode *node;

    if (owner->layer == (u8)layer) {
        return;
    }
    for (node = owner->head; node != NULL; node = node->next) {
        unit = D_004FE0D0->units[node->key];
        if (unit != NULL ? true : false) {
            unit->layer = (u8)((u8)layer + (unit->layer - owner->layer));
        }
    }
    owner->layer = layer;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00309B60);
#endif

extern "C" void func_00309BE0(UnkObj306310 *obj, s32 time, s32 mode, f32 x, f32 y) {
    UnkVec4f300 scale;

    scale.x = x;
    scale.y = y;
    scale.z = 1.0f;
    scale.w = 1.0f;
    func_002AFF50(obj->scale, &scale, time, mode);
    func_002B6360(obj->anim098, func_0030A030, obj);
}

extern "C" void func_00309C40(UnkObj306310 *obj, s32 bits, s32 mode) {
    if (mode < 0) {
        obj->flags = bits;
    } else if (mode) {
        obj->flags |= bits;
    } else {
        obj->flags &= ~bits;
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00309C80);

#ifdef NON_MATCHING
/* The object's left edge: x less half its window's width when it is centred
 * (hard-functions.md: only the game's short-loop padding nop differs). */
extern "C" f32 func_00309D50(UnkMgrObj *obj) {
    s32 i = 0;
    while (D_004FDFD0->objs[i] != obj) {
        i++;
    }
    f32 width = D_004FDFD0->msgs->windows[i]->width;
    if (obj->flags & 0x10000) {
        return obj->x - width / 2.0f;
    }
    return obj->x;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00309D50);
#endif

#ifdef NON_MATCHING
/* The object's top edge: y less half its window's height when it is centred
 * (hard-functions.md: only the game's short-loop padding nop differs). */
extern "C" f32 func_00309DE0(UnkMgrObj *obj) {
    s32 i = 0;
    while (D_004FDFD0->objs[i] != obj) {
        i++;
    }
    f32 height = D_004FDFD0->msgs->windows[i]->height;
    if (obj->flags & 0x20000) {
        return obj->y - height / 2.0f;
    }
    return obj->y;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00309DE0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_300F70", func_00309E70);
