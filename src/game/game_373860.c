#include "common.h"
#include "game/actor.h"
#include "game/stage.h"
#include "game/orient.h"
#include "string.h"
#include "game/layer2d.h"
extern "C" {
void func_00373530(u32 ***states, u32 *count, u32 newCount);
}
/* A voice of a key item's list (view): bit 0 of flags in use, bit 1 linked; the object it plays
 * on is `kind` (0: a 2D-layer unit, 1: an entry of D_005032D0, 2: a key item) number `index`. */
typedef struct UnkVoice373 {
    /* 0x0 */ u32 flags;
    /* 0x4 */ u8 kind;
    /* 0x5 */ char pad5[2];
    /* 0x7 */ u8 priority;
    /* 0x8 */ char pad8[2];
    /* 0xA */ u16 index;
} UnkVoice373;
/* The parent pointer at 0x34 the three kinds of object share (view). */
typedef struct UnkParented {
    /* 0x00 */ char pad00[0x34];
    /* 0x34 */ void *parent;
} UnkParented;
extern "C" u32 func_00371840(void ***voices, u32 *count, u32 newCount);
typedef struct UnkKeyRec {
    /* 0x0 */ char padRec[7];
    /* 0x7 */ u8 flags7;
    /* 0x8 */ char padRec8[8];
} UnkKeyRec;
typedef struct UnkBoardSize373 {
    /* 0x0 */ u8 w;
} UnkBoardSize373;
typedef struct UnkBoard373 {
    /* 0x00 */ u32 flagsBoard;
    /* 0x04 */ UnkBoardSize373 *sizes[8];
    /* 0x24 */ s32 size;
} UnkBoard373;
typedef struct UnkVec4f373 {
    f32 x, y, z, w;
} UnkVec4f373;
typedef struct UnkRefObj {
    /* 0x00 */ char padRef[0x28];
    /* 0x28 */ u16 refs;
} UnkRefObj;
typedef struct UnkRefSlots {
    /* 0x000 */ char padRefSlots[0x74];
    /* 0x074 */ u16 entry; /* the actor's stage entry (UnkActor.entry) */
    /* 0x076 */ char padRefSlots76[0x108 - 0x76];
    /* 0x108 */ UnkRefObj *slots[1];
} UnkRefSlots;
extern "C" void func_00377DB0(UnkRefSlots *owner, s32 i);
typedef struct UnkVoiceBank {
    /* 0x00 */ char padBank[0x38];
    /* 0x38 */ u32 flags; /* 0x20000000: holds a manager object */
    /* 0x3C */ void **voices; /* func_00371B20's array */
    /* 0x40 */ u32 **states; /* bit 0 of each first word */
    /* 0x44 */ u32 voiceCount;
    /* 0x48 */ u32 stateCount;
    /* 0x4C */ char padBank4C[0x80];
    /* 0xCC */ s32 obj; /* an object of D_004FDFD0, -1 when none */
    /* 0xD0 */ void *unkD0; /* freed with func_0014F610 */
    /* 0xD4 */ char padBankD4[0x11];
    /* 0xE5 */ u8 camCount; /* camera nodes of g_camera_nodes */
    /* 0xE6 */ char padBankE6[0xA];
    /* 0xF0 */ s32 ready;
    /* 0xF4 */ s32 unkF4;
    /* 0xF8 */ u8 *camUsed; /* one byte per camera node */
} UnkVoiceBank;
extern "C" void *func_00371B20(void **voices, u32 count, u8 priority);
extern "C" void *func_00371CA0(void **voices, u32 count, u8 priority);
extern "C" void func_003760D0(struct UnkKeyItem *item);
typedef struct UnkKeyMgr {
    /* 0x00 */ struct UnkKeyItem *items[32];
    /* 0x80 */ u16 count;
} UnkKeyMgr;
extern "C" void func_0014F780(void *p);
extern "C" void func_0031FDB0(s32 *slot, s32 value);
extern "C" s32 func_003B8680(s32 handle);
typedef struct UnkKeySlots {
    /* 0x00 */ char padSlots[0x38];
    /* 0x38 */ s32 key38;
    /* 0x3C */ char padSlots3C[0x3C];
    /* 0x78 */ s32 key78;
} UnkKeySlots;
typedef struct UnkEntryA8 {
    /* 0x00 */ char data[0xA8];
} UnkEntryA8;
typedef struct UnkEntryList {
    /* 0x00 */ char head[0xC];
    /* 0x0C */ UnkEntryA8 entries[1];
} UnkEntryList;

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

extern "C" void func_00374520(struct UnkKeyItem *item);

/* A transform at the start of a key item and at 0x60 (view): func_002AFD20 resets it and
 * func_00373C20 then sets z to 318 and clears the link. */
typedef struct UnkKeyXform {
    /* 0x00 */ char pad00[8];
    /* 0x08 */ f32 z;
    /* 0x0C */ char pad0C[0x24];
    /* 0x30 */ u32 flags;
    /* 0x34 */ void *link;
} UnkKeyXform;

extern "C" void func_002AFD20(UnkKeyXform *xform);

/* A key item of D_00503A40 (view, as game_36EB00's UnkKeyItem): flags at 0x38. Deleted with
 * func_00374520 as its destructor and func_0014F780 as its operator delete. */
typedef struct UnkKeyItem {
    ~UnkKeyItem() { func_00374520(this); }
    static void operator delete(void *p) { func_0014F780(p); }

    /* 0x00 */ UnkKeyXform xform;
    /* 0x38 */ u32 flags;
    /* 0x3C */ void **voices; /* sorted with voice_compare_priority while flags bit 11 is set */
    /* 0x40 */ void **unk40; /* UnkVoiceBank.states */
    /* 0x44 */ u32 voiceCount;
    /* 0x48 */ u32 unk48;
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ s32 unk50;
    /* 0x54 */ f32 unk54;
    /* 0x58 */ s32 unk58;
    /* 0x5C */ s32 unk5C;
    /* 0x60 */ UnkKeyXform xform60;
    /* 0x98 */ s32 unk98; /* set by func_00373890 only while flags bit 0 is set */
    /* 0x9C */ s32 unk9C;
    /* 0xA0 */ f32 unkA0;
    /* 0xA4 */ u8 color[4]; /* 0xCD, 0xCD, 0xCD, 0x80 from func_00377430 */
    /* 0xA8 */ s32 unkA8;
    /* 0xAC */ s32 unkAC;
    /* 0xB0 */ s32 keyB0; /* set with func_0031FDB0 */
    /* 0xB4 */ char padB4[4];
    /* 0xB8 */ s32 unkB8;
    /* 0xBC */ struct UnkKeyItem *ownerBC;
    /* 0xC0 */ f32 unkC0;
    /* 0xC4 */ f32 unkC4;
    /* 0xC8 */ f32 unkC8;
    /* 0xCC */ s32 unkCC;
    /* 0xD0 */ s32 unkD0;
    /* 0xD4 */ s32 unkD4;
    /* 0xD8 */ s32 unkD8;
    /* 0xDC */ s32 keyDC;
    /* 0xE0 */ char padE0[4];
    /* 0xE4 */ u8 unkE4;
    /* 0xE5 */ u8 byteCount;
    /* 0xE6 */ u16 unkE6;
    /* 0xE8 */ u16 unkE8;
    /* 0xEA */ char padEA[2];
    /* 0xEC */ u32 dataSize;
    /* 0xF0 */ void *data;
    /* 0xF4 */ s32 unkF4;
    /* 0xF8 */ u8 *bytes;
    /* 0xFC */ s32 unkFC;
    /* 0x100 */ struct UnkKeyRec *recs;
    /* 0x104 */ s32 unk104;
    /* 0x108 */ void *unk108;
    /* 0x10C */ s32 unk10C;
    /* 0x110 */ void *unk110;
    /* 0x114 */ char unk114[2];
    /* 0x116 */ char pad116[2];
} UnkKeyItem;

typedef struct UnkShort3 {
    s16 x, y, z;
} UnkShort3;

typedef struct UnkVec3 {
    f32 x, y, z;
} UnkVec3;

extern "C" {

extern s32 D_005056F0;
extern UnkBoard373 *D_005033A0;

void qsort(void *base, u32 count, u32 size, s32 (*compare)(const void *, const void *));
UnkShort3 func_00326BD0(f32 x, f32 z);
void func_0035E140(UnkVec3 *out, UnkBoard373 *board, s32 x, s32 y);
UnkVec4f373 *func_002B0730(UnkTransform *pose);
s32 sound_start_bank01(UnkKeyRec *rec, s32 a, s32 b);
s32 voice_compare_priority(const void *a, const void *b);
void func_003747E0(UnkKeyItem *item);
void func_00374520(UnkKeyItem *item);
void func_00374A90(UnkKeyItem *item);
void func_003758E0(UnkKeyItem *item);
void func_00375A80(UnkKeyItem *item);
void func_00339E10(void *entry);
void func_0033A190(void *entry, s32 alpha, s32 arg2, s32 arg3);
void func_00373860(UnkKeyItem *item, s32 on);
s32 func_00377660(void);
void func_003777B0(UnkActor *actor, u32 mask, s32 mode);
void func_00377AD0(UnkShort3 *out, UnkVec3 *pos);
void func_001DD370(igVec4f *out, const igVec4f *in, igMatrix44f *m);
void func_002AFEB0(UnkActor *actor, igMatrix44f *m);
void func_00377C00(UnkActor *actor, s32 alpha, s32 arg2, s32 arg3);
void func_00377CB0(UnkActor *actor);
s32 func_003B8580(s32 handle, s32 mask, s32 arg2);

}

void func_00373860(UnkKeyItem *item, s32 on) {
    if (on) {
        item->flags |= 2;
    } else {
        item->flags &= ~2;
    }
}

extern "C" void func_00373890(UnkKeyItem *item, s32 value) {
    if (item->flags & 1) {
        item->unk98 = value;
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_003738B0);

extern "C" s32 func_00373AE0(s32 *table, s32 i) {
    return table[i];
}

extern "C" void func_00373AF0(UnkKeySlots *obj, s32 value) {
    func_0031FDB0(&obj->key78, value);
}

extern "C" UnkEntryA8 *func_00373B00(UnkEntryList *list, s32 i) {
    return &list->entries[i];
}

extern "C" void func_00373B20(UnkKeySlots *obj, s32 value) {
    func_0031FDB0(&obj->key38, value);
}

extern "C" s32 func_00373B30(s32 *table, s32 i) {
    return table[i];
}

/* A key item's flags (view): the high half is set (mode > 0), cleared (mode 0) or replaced
 * (mode < 0) from `bits`; 0x1000000 and 0x2000000 are passed on to func_002B02D0 and
 * func_002B0360, and either of them marks 0x30 bits 0-1. */
typedef struct UnkKeyFlags373 {
    /* 0x00 */ char pad00[0x30];
    /* 0x30 */ u32 dirty;
    /* 0x34 */ char pad34[4];
    /* 0x38 */ u32 flags;
} UnkKeyFlags373;

extern "C" void func_002B02D0(UnkKeyFlags373 *obj, u32 on);
extern "C" void func_002B0360(UnkKeyFlags373 *obj, u32 on);

extern "C" void func_00373B40(UnkKeyFlags373 *obj, u32 bits, s32 mode) {
    if (!(obj->flags & 1)) {
        return;
    }
    if (mode < 0) {
        obj->flags = (obj->flags & 0xFFFF) | (bits & 0xFFFF0000);
    } else if (mode != 0) {
        obj->flags |= (bits & 0xFFFF0000);
    } else {
        obj->flags &= (~bits | 0xFFFF);
    }
    if (bits & 0x1000000) {
        func_002B02D0(obj, obj->flags & 0x1000000);
    }
    if (bits & 0x2000000) {
        func_002B0360(obj, obj->flags & 0x2000000);
    }
    if (bits & 0x3000000) {
        obj->dirty |= 3;
    }
}

/* Resets a transform (func_002AFD20) at z 318 with no link. */
static inline void UnkKeyXform_reset(UnkKeyXform *xform) {
    func_002AFD20(xform);
    xform->z = 318.0f;
    xform->link = NULL;
}

/* Sets a key item up unless it is in use (flags bit 0): its fields cleared, the transform at
 * 0x60 linked to the item, grey colour, the key at 0xB0 cleared and its own transform reset. */
extern "C" void func_00373C20(UnkKeyItem *item) {
    if (!(item->flags & 1)) {
        item->flags = 0;
        item->voices = NULL;
        item->unk40 = 0;
        item->voiceCount = 0;
        item->unk48 = 0;
        item->unk4C = 0;
        item->unk50 = 0;
        item->unk54 = 0.0f;
        item->unk58 = 0;
        item->unk5C = 0;
        UnkKeyXform_reset(&item->xform60);
        item->xform60.link = item;
        item->unk98 = 0;
        item->unk9C = -1;
        item->unkA0 = 1.0f;
        item->unkC0 = -1.0f;
        item->unkC4 = -1.0f;
        item->unkC8 = -1.0f;
        item->unkCC = -1;
        item->unkD0 = 0;
        item->unkD4 = 0;
        item->unkD8 = 0;
        item->keyDC = 0;
        item->unkE4 = 30;
        item->byteCount = 0;
        item->unkE6 = 0;
        item->unkE8 = 0;
        item->dataSize = 0;
        item->data = NULL;
        item->unkF4 = 0;
        item->bytes = NULL;
        item->unkFC = 0;
        item->recs = NULL;
        item->unk104 = 0;
        item->unk108 = 0;
        item->unk10C = 0;
        item->unk110 = 0;
        item->color[0] = 0xCD;
        item->color[1] = 0xCD;
        item->color[2] = 0xCD;
        item->color[3] = 0x80;
        item->unkA8 = 0;
        item->unkAC = 0;
        item->unkB8 = 5;
        item->ownerBC = item;
        item->keyB0 = -1;
        func_0031FDB0(&item->keyB0, -1);
        memset(item->unk114, 0, 2);
        UnkKeyXform_reset(&item->xform);
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00373D60);

extern "C" void *func_0014F420(u32 size);

/* Makes item a copy of src: releases what it holds first (flags bit 0), then copies the key,
 * its data block and byte table into fresh allocations, and the fields around them. */
extern "C" void func_00374410(UnkKeyItem *item, UnkKeyItem *src) {
    s32 i;

    if (item->flags & 1) {
        func_00374520(item);
    }
    item->flags = 0x4001;
    item->keyDC = src->keyDC;
    item->dataSize = src->dataSize;
    item->data = func_0014F420(item->dataSize);
    memcpy(item->data, src->data, item->dataSize);
    item->unkE6 = src->unkE6;
    item->unkE8 = src->unkE8;
    item->unkE4 = src->unkE4;
    item->unk54 = src->unk54;
    item->byteCount = src->byteCount;
    item->bytes = (u8 *)func_0014F420(item->byteCount);
    for (i = 0; i < item->byteCount; i++) {
        item->bytes[i] = src->bytes[i];
    }
    item->unkFC = src->unkFC;
    item->recs = src->recs;
    item->unk104 = src->unk104;
    item->unk108 = src->unk108;
    item->unk10C = src->unk10C;
}

extern "C" {
void func_00376D60(struct UnkVoiceBank *bank);
s32 func_00376F60(struct UnkVoiceBank *bank);
void func_002B6000(u32 start, u32 end);
void func_00371980(void ***voices, u32 *count);
void func_0014F610(void *p);
s32 func_00374750(UnkKeyItem *item);
void *func_003706C0(void *sound, s32 flags);
void *func_00370EF0(void *buf, s32 flags);
void func_003746B0(void *p);
void func_003746C0(void *p);
void func_00100110(void *array, void *(*destructor)(void *, s32), void (*dealloc)(void *), s32 sized);
}

/* The key item's destructor: when in use, releases its bank (func_00376D60, func_00376F60),
 * its range of animations, its record arrays unless another item of its key takes them over
 * (func_00374750), its voices, states, data and bytes; then sets it up again. */
extern "C" void func_00374520(UnkKeyItem *item) {
    u32 i;

    if (item->flags & 1) {
        func_00376D60((UnkVoiceBank *)item);
        func_00376F60((UnkVoiceBank *)item);
        func_002B6000((u32)item, (u32)(item + 1));
        if (!(item->flags & 0x4000) && !func_00374750(item)) {
            if (item->recs) {
                func_00100110(item->recs, func_003706C0, func_003746C0, 0);
            }
            if (item->unk108) {
                func_00100110(item->unk108, func_003706C0, func_003746C0, 0);
            }
            if (item->unk110) {
                func_00100110(item->unk110, func_00370EF0, func_003746B0, 0);
            }
        }
        func_00371980(&item->voices, &item->voiceCount);
        if (item->unk40) {
            for (i = 0; i < item->unk48; i++) {
                if (item->unk40[i]) {
                    func_0014F780(item->unk40[i]);
                }
            }
            if (item->unk40) {
                func_0014F610(item->unk40);
            }
            item->unk40 = 0;
            item->unk48 = 0;
        }
        if (item->data) {
            func_0014F610(item->data);
        }
        if (item->bytes) {
            func_0014F610(item->bytes);
        }
        item->flags &= ~1;
    }
    func_00373C20(item);
}

extern "C" void func_003746B0(void *p) {
    func_0014F780(p);
}

extern "C" void func_003746C0(void *p) {
    func_0014F780(p);
}

/* Runs sound_start_bank01 on record i of an active item and marks the record (bit 0 of byte 7). */
extern "C" s32 func_003746D0(UnkKeyItem *item, s32 i, s32 a, s32 b) {
    UnkKeyRec *rec;
    if (!(item->flags & 1)) {
        return 0;
    }
    if (sound_start_bank01(&item->recs[i], a, b) == 0) {
        return 0;
    }
    rec = &item->recs[i];
    rec->flags7 |= 1;
    return 1;
}

extern "C" s32 func_003775E0(UnkKeyMgr *mgr, s32 key, u32 mask);
extern "C" UnkKeyMgr *D_00503A40;

/* Hands the item's records over to the other item of its key that has flag 0x4000, which
 * loses the flag; the item takes it. 0 when there is none. */
extern "C" s32 func_00374750(UnkKeyItem *item) {
    s32 i = func_003775E0(D_00503A40, item->keyDC, 0x4000);
    if (i < 0) {
        return 0;
    }
    UnkKeyItem *other = D_00503A40->items[i];
    other->flags &= ~0x4000;
    other->recs = item->recs;
    other->unk108 = item->unk108;
    other->unk110 = item->unk110;
    item->flags |= 0x4000;
    return 1;
}

#ifdef NON_MATCHING
extern "C" UnkEntryList *D_005032D0;
extern "C" void *func_00376EA0(UnkVoiceBank *bank, s32 priority);
static inline void *UnkVoice373_object(UnkVoice373 *voice) {
    if (!(voice->flags & 1)) {
        return NULL;
    }
    s32 index = voice->index;
    if (index == 0xFFFF) {
        return NULL;
    }
    switch (voice->kind) {
    case 0:
        return D_004FE0D0->units[index];
    case 1:
        return &D_005032D0->entries[index];
    case 2:
        return D_00503A40->items[index];
    default:
        return NULL;
    }
}

static inline void UnkVoice373_setParent(UnkVoice373 *voice, void *parent) {
    if (!(voice->flags & 1)) {
        return;
    }
    s32 index = voice->index;
    if (index == 0xFFFF) {
        return;
    }
    switch (voice->kind) {
    case 0:
        ((UnkParented *)D_004FE0D0->units[index])->parent = parent;
        break;
    case 1:
        ((UnkParented *)&D_005032D0->entries[index])->parent = parent;
        break;
    case 2:
        ((UnkParented *)D_00503A40->items[index])->parent = parent;
        break;
    }
}

/* Links each linked voice of `item` to the object of the voice it follows (func_00376EA0 by
 * priority), or to `item` itself when there is none. */
void func_003747E0(UnkKeyItem *item) {
    u32 i;

    for (i = 0; i < item->voiceCount; i++) {
        UnkVoice373 *voice = (UnkVoice373 *)item->voices[i];

        if ((voice->flags & 1) && (voice->flags & 2)) {
            UnkVoice373 *lead =
                (UnkVoice373 *)func_00376EA0((UnkVoiceBank *)item, voice->priority);

            if (lead != NULL) {
                void *object = UnkVoice373_object(lead);

                UnkVoice373_setParent(voice, object);
            } else {
                UnkVoice373_setParent(voice, item);
            }
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_003747E0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00374A90);

extern "C" void func_00375870(UnkKeyItem *item) {
    if (item->flags & 0x800 ? 1 : 0) {
        qsort(item->voices, item->voiceCount, 4, voice_compare_priority);
        func_003747E0(item);
        item->flags &= ~0x800;
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_003758E0);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00375A80);

extern "C" void func_003760D0(UnkKeyItem *item) {
    u32 f;

    if (item->flags & 1) {
        f = item->xform.flags;
        item->xform.flags = (f & 3) ? f | 8 : f & ~8;
        item->xform.flags &= ~3;
        func_00374A90(item);
        func_00375870(item);
        func_003758E0(item);
        func_00375A80(item);
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00376150);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_003764C0);

#ifdef NON_MATCHING
/* A record func_00376150 sorts with func_00376870 (view). */
typedef struct UnkSortRec373 {
    /* 0x0 */ u32 flags;
    /* 0x4 */ char pad4[2];
    /* 0x6 */ u8 key;
} UnkSortRec373;

/* qsort comparator for func_00376150: records with flags bit 0 set first, then by the byte at
 * 0x06. 7 diffs, colouring only (docs/hard-functions.md). */
extern "C" s32 func_00376870(const void *a, const void *b) {
    UnkSortRec373 *ra = *(UnkSortRec373 **)a;
    UnkSortRec373 *rb = *(UnkSortRec373 **)b;
    u32 fa = ra->flags & 1;
    u32 fb = rb->flags;

    if (fa && !(fb & 1)) {
        return -1;
    }
    if (!fa && !(fb & 1)) {
        return 0;
    }
    if (!fa && (fb & 1)) {
        return 1;
    }
    if (ra->key < rb->key) {
        return -1;
    }
    return rb->key < ra->key;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00376870);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_003768F0);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_003769C0);

extern "C" {
void func_00371980(void ***voices, u32 *count);
void func_0014F610(void *p);
UnkCamNode *camera_nodes_get(UnkCamSlots *slots, s32 index);
void func_002B2B40(UnkCamNode *node, s32 on);
void func_002B31D0(UnkCamNode *cam, f32 *points, s32 count, u16 time, u16 mode);
}

/* Clears a ready bank: releases its voices (func_00371980), frees each state and the state
 * array, then switches the camera nodes it uses back on (node 0 with its flag set) unless
 * flag 0x80000000 is set. */
extern "C" void func_00376D60(UnkVoiceBank *bank) {
    u32 i;
    s32 n;

    if (bank->flags & 1) {
        func_00371980(&bank->voices, &bank->voiceCount);
        if (bank->states) {
            for (i = 0; i < bank->stateCount; i++) {
                if (bank->states[i]) {
                    func_0014F780(bank->states[i]);
                }
            }
            if (bank->states) {
                func_0014F610(bank->states);
            }
            bank->states = 0;
            bank->stateCount = 0;
        }
        bank->unkF4 = 0;
        if (!(bank->flags & 0x80000000)) {
            for (n = 0; n < bank->camCount; n++) {
                if (bank->camUsed[n]) {
                    func_002B2B40(camera_nodes_get(g_camera_nodes, n), n == 0);
                    func_002B31D0(camera_nodes_get(g_camera_nodes, n), 0, 0, 0, 0);
                }
            }
        }
    }
}

extern "C" void *func_00376EA0(UnkVoiceBank *bank, s32 priority) {
    if (!bank->ready) {
        return 0;
    }
    if (priority < 0 || priority >= 0x100) {
        return 0;
    }
    return func_00371B20(bank->voices, bank->voiceCount, priority);
}

extern "C" void *func_00376F00(UnkVoiceBank *bank, s32 priority) {
    if (!bank->ready) {
        return 0;
    }
    if (priority < 0 || priority >= 0x100) {
        return 0;
    }
    return func_00371CA0(bank->voices, bank->voiceCount, priority);
}

/* The object manager at D_004FDFD0 (view): its objects at 0x000. */
typedef struct UnkObjMgr373 {
    /* 0x000 */ void *objs[84];
} UnkObjMgr373;
extern "C" UnkObjMgr373 *D_004FDFD0;
extern "C" void func_00305D00(UnkObjMgr373 *mgr, s32 n);
extern "C" void func_0014F610(void *p);
/* Releases the bank's manager object and frees unkD0: -1 if the bank is not ready or holds
 * no object, else 1. */
extern "C" s32 func_00376F60(UnkVoiceBank *bank) {
    if (!bank->ready) {
        return -1;
    }
    if (!(bank->flags & 0x20000000)) {
        return -1;
    }
    if (D_004FDFD0 != NULL && bank->obj >= 0 && D_004FDFD0->objs[(u8)bank->obj] != NULL) {
        func_00305D00(D_004FDFD0, bank->obj);
    }
    bank->flags &= ~0x20040000;
    bank->obj = -1;
    if (bank->unkD0 != NULL) {
        func_0014F610(bank->unkD0);
    }
    return 1;
}

/* Returns the first voice whose bit 0 is clear, growing the array by 0x40 voices while none
 * is free; 0 if the bank is not ready. */
extern "C" void *func_00377020(UnkVoiceBank *bank) {
    u32 i;

    if (!bank->ready) {
        return 0;
    }
    i = 0;
    for (;;) {
        for (; i < bank->voiceCount; i++) {
            void *voice;
            if (!(*(u32 *)(voice = bank->voices[i]) & 1)) {
                return bank->voices[i];
            }
        }
        func_00371840(&bank->voices, &bank->voiceCount, bank->voiceCount + 0x40);
    }
}

/* Returns the first state from index i on whose bit 0 is clear, growing the array by 0x100
 * states while none is free; 0 if the bank is not ready. */
extern "C" u32 *func_003770D0(UnkVoiceBank *bank, u32 start) {
    u32 i;

    if (!bank->ready) {
        return 0;
    }
    i = start;
    for (;;) {
        for (; i < bank->stateCount; i++) {
            u32 *state;
            if (!(*(state = bank->states[i]) & 1)) {
                return bank->states[i];
            }
        }
        func_00373530(&bank->states, &bank->stateCount, bank->stateCount + 0x100);
    }
}

extern "C" u32 func_00377180(UnkVoiceBank *bank) {
    u32 i;

    if (!bank->ready) {
        return 0;
    }
    for (i = 0; i < bank->stateCount; i++) {
        if (!(*bank->states[i] & 1)) {
            break;
        }
    }
    return i;
}

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_003771E0);

/* The key manager's deleting destructor: deletes every item, then the manager itself when
 * flags is positive. */
extern "C" UnkKeyMgr *func_00377260(UnkKeyMgr *mgr, s16 flags) {
    s32 i;
    UnkKeyItem *item;

    if (mgr != NULL) {
        for (i = 0; i < 32; i++) {
            item = mgr->items[i];
            if (item != NULL) {
                delete item;
            }
        }
        if (flags > 0) {
            func_0014F780(mgr);
        }
    }
    return mgr;
}

extern "C" s32 func_003764C0(struct UnkKeyItem *item, s32 arg1);
extern "C" void func_00322590(void *renderer, s32 layer, void *node);
extern "C" void clip_tick(UnkClip *clip, s32 arg1);
extern "C" void *g_scene;

extern "C" s32 func_00377310(UnkKeyMgr *mgr) {
    s32 total = 0;
    s32 i;
    for (i = 0; i < 32; i++) {
        if (mgr->items[i] != NULL) {
            total += func_003764C0(mgr->items[i], 1);
        }
    }
    return total;
}

extern "C" void func_00374410(UnkKeyItem *item, UnkKeyItem *src);
extern "C" void func_00373D60(UnkKeyItem *item, s32 arg, u32 *id);
extern "C" void func_00377430(UnkKeyMgr *mgr, s32 i);
extern "C" s32 func_00377570(UnkKeyMgr *mgr, u32 id);

/* Creates item handle (func_00377430) for the data id: a copy of the item that already has
 * it (func_00374410), else loaded fresh (func_00373D60). */
extern "C" void func_00377390(UnkKeyMgr *mgr, s32 handle, u32 *id, s32 arg3) {
    s32 i;

    func_00377430(mgr, handle);
    func_00374520(mgr->items[handle]);
    i = func_00377570(mgr, *id);
    if (i < 0) {
        func_00373D60(mgr->items[handle], arg3, id);
    } else {
        func_00374410(mgr->items[handle], mgr->items[i]);
    }
}

extern "C" void *func_0014F420(u32 size);
extern "C" void func_00373C20(UnkKeyItem *item);

/* Creates item i if it is free (0x118 bytes, grey colour, func_00373C20) and counts it in. */
extern "C" void func_00377430(UnkKeyMgr *mgr, s32 i) {
    if (mgr->items[i] == NULL) {
        UnkKeyItem *item = (UnkKeyItem *)func_0014F420(sizeof(UnkKeyItem));
        if (item != NULL) {
            item->color[0] = 0xCD;
            item->color[1] = 0xCD;
            item->color[2] = 0xCD;
            item->color[3] = 0x80;
            item->unkA8 = 0;
            item->unkAC = 0;
            item->flags = 0;
            func_00373C20(item);
        }
        mgr->items[i] = item;
        mgr->count++;
    }
}

/* Frees item i and counts it out. */
extern "C" void func_003774C0(UnkKeyMgr *mgr, s32 i) {
    UnkKeyItem *item = mgr->items[i];

    if (item != NULL) {
        delete item;
        mgr->items[i] = NULL;
        mgr->count--;
    }
}

extern "C" s32 func_00377530(UnkKeyMgr *mgr) {
    s32 i;

    for (i = 31; i >= 0; i--) {
        if (mgr->items[i] == 0) {
            return i;
        }
    }
    return -1;
}

#ifdef NON_MATCHING
/* The index of the item holding key id, or -1. */
extern "C" s32 func_00377570(UnkKeyMgr *mgr, u32 id) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (mgr->items[i] != NULL && mgr->items[i]->keyDC != -1 && mgr->items[i]->keyDC == id) {
            return i;
        }
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377570);
#endif

#ifdef NON_MATCHING
extern "C" s32 func_003775E0(UnkKeyMgr *mgr, s32 key, u32 mask) {
    UnkKeyItem *item;
    s32 i;
    for (i = 0; i < 32; i++) {
        item = mgr->items[i];
        if (item == NULL) {
            continue;
        }
        if (item->keyDC != -1 && item->keyDC == key && (mask & item->flags)) {
            return i;
        }
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_003775E0);
#endif

s32 func_00377660(void) {
    return func_003B8580(D_005056F0, 0x600000, 0) != 0;
}

extern "C" s32 func_00377690(void) {
    return func_003B8680(D_005056F0) != 0;
}

extern "C" void func_003776C0(UnkKeyMgr *mgr) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (mgr->items[i] != 0) {
            func_003760D0(mgr->items[i]);
        }
    }
}

extern "C" void func_00377720(UnkKeyMgr *mgr) {
    s32 i;
    for (i = 31; i >= 0; i--) {
        UnkKeyItem *item = mgr->items[i];
        if (item != NULL && !(item->flags & 0x800000)) {
            func_00322590(g_scene, item->unk98, &item->keyB0);
        }
    }
}

extern "C" void func_003777A0(void) {
}

/* Sets the flags to `mask` (mode < 0), sets the bits of `mask` (mode > 0) or clears them
 * (mode 0). */
void func_003777B0(UnkActor *actor, u32 mask, s32 mode) {
    if (mode < 0) {
        actor->flags = mask;
    } else if (mode != 0) {
        actor->flags |= mask;
    } else {
        actor->flags &= ~mask;
    }
}

extern "C" {
void func_002AFDA0(UnkActor *actor, igMatrix44f *out);
void func_002B03F0(UnkStageEntry *entry, igVec4f *pos, s32 time, s32 flags);
void func_002AFF50(UnkStageEntry *entry, UnkActorVec4 *scale, s32 time, s32 flags);
void func_002B0870(UnkStageEntry *entry, UnkVec4f373 *angles, s32 time, s32 mode);
}

/* Moves the actor's stage entry to the actor: position (offset by unkF8 turned by the actor's
 * matrix when flags bit 16 is set), scale and angles, at once. */
extern "C" void func_003777F0(UnkActor *actor) {
    u32 flags = actor->flags;

    if ((flags & 1) && actor->entry != 0xFFFF) {
        igVec4f pos;
        UnkStageEntry *entry;

        if (flags & 0x10000) {
            igMatrix44f m;

            func_002AFDA0(actor, &m);
            func_001DD370(&pos, &actor->unkF8, &m);
            pos.set(pos.x + actor->cur.pos.x, pos.y + actor->cur.pos.y, pos.z + actor->cur.pos.z,
                    pos.w + actor->cur.pos.w);
        } else {
            pos.x = actor->cur.pos.x;
            pos.y = actor->cur.pos.y;
            pos.z = actor->cur.pos.z;
            pos.w = actor->cur.pos.w;
        }
        entry = g_stage->entries[actor->entry];
        func_002B03F0(entry, &pos, 0, 0);
        func_002AFF50(entry, &actor->cur.scale, 0, 0);
        func_002B0870(entry, func_002B0730(&actor->cur), 0, 0);
    }
}

/* The point 0.2 above cell (x, y) of the board, w = 1. The game stores the cell's height in z
 * as well (the z read is of pos.y, as compiled). */
extern "C" void func_00377940(UnkVec4f373 *out, s32 x, s32 y) {
    UnkVec3 pos;
    f32 py;

    func_0035E140(&pos, D_005033A0, x, y);
    py = pos.y;
    out->x = pos.x;
    out->y = py + 0.2f;
    out->z = py;
    out->w = 1.0f;
}

/* The board point under pos (cell pos / 10 in x and z), w = 1. */
extern "C" UnkVec4f373 *func_003779B0(UnkVec4f373 *out, UnkVec3 *pos) {
    UnkVec3 p;
    f32 x;
    f32 y;
    f32 z;

    func_0035E140(&p, D_005033A0, pos->x / 10.0f, pos->z / 10.0f);
    x = p.x;
    y = p.y;
    z = p.z;
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = 1.0f;
    return out;
}

#ifdef NON_MATCHING
/* pos snapped to its cell's centre in x and z (cells of 10) and to steps of 1.25 in y, w = 1. */
extern "C" void func_00377A30(UnkVec4f373 *out, UnkVec3 *pos) {
    s32 x = pos->x / 10.0f;
    s32 z = pos->z / 10.0f;
    s32 y = pos->y / 1.25f;
    out->x = x * 10 + 5;
    out->y = 1.25f * y;
    out->z = z * 10 + 5;
    out->w = 1.0f;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377A30);
#endif

void func_00377AD0(UnkShort3 *out, UnkVec3 *pos) {
    *out = func_00326BD0(pos->x, pos->z);
}

#ifdef NON_MATCHING
/* The board cell under the actor: x and z in tenths, row-major by the board's width. */
extern "C" s32 func_00377B20(UnkActor *actor) {
    return (s16)(actor->cur.pos.x / 10.0f)
         + (s16)(actor->cur.pos.z / 10.0f) * D_005033A0->sizes[D_005033A0->size]->w;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377B20);
#endif

/* Turns D_00437420 by the actor's matrix into unkE8 and returns it. */
extern "C" f32 *func_00377B90(UnkActor *actor) {
    igMatrix44f m;
    igVec4f v;

    func_002AFEB0(actor, &m);
    func_001DD370(&v, &D_00437420, &m);
    actor->unkE8.x = v.x;
    actor->unkE8.y = v.y;
    actor->unkE8.z = v.z;
    actor->unkE8.w = v.w;
    return &actor->unkE8.x;
}

void func_00377C00(UnkActor *actor, s32 alpha, s32 arg2, s32 arg3) {
    func_0033A190(g_stage->entries[actor->entry], alpha, arg2, arg3);
}

/* func_0033A190 on the actor's stage entry twice: alpha `first`, then `alpha` with b and c. */
extern "C" void func_00377C20(UnkActor *actor, s32 first, s32 alpha, s32 b, s32 c) {
    func_0033A190(g_stage->entries[actor->entry], first, 0, 0);
    func_0033A190(g_stage->entries[actor->entry], alpha, b, c);
}

void func_00377CB0(UnkActor *actor) {
    func_00339E10(g_stage->entries[actor->entry]);
}

/* The quarter (0-3) the actor faces: its heading turned by pi + pi/4, in quarter turns. */
extern "C" s32 func_00377CD0(UnkActor *actor, u8 index) {
    s32 quarter = (0.785398f + (3.141592f + func_002B0730(&actor->cur)->y)) / 1.570796f;
    if (quarter >= 4) {
        quarter -= 4;
    }
    return quarter;
}

extern "C" void func_00377D50(UnkRefSlots *owner, s32 i, UnkRefObj *obj) {
    UnkRefObj *cur = owner->slots[i];

    if (cur != 0 && cur != obj) {
        func_00377DB0(owner, i);
    }
    owner->slots[i] = obj;
    obj->refs++;
}

#ifdef NON_MATCHING
extern "C" void func_00377DB0(UnkRefSlots *owner, s32 i) {
    UnkClip *cur = (UnkClip *)owner->slots[i];
    if (cur != NULL) {
        if (cur != &g_stage->clips[g_stage->entries[owner->entry]->clip]) {
            clip_tick(cur, 0);
        }
        owner->slots[i] = NULL;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377DB0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377E30);
