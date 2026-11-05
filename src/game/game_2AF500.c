#include "common.h"

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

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

typedef struct UnkIdEntry {
    /* 0x00 */ char pad00[0xF4];
    /* 0xF4 */ u16 id;
    /* 0xF6 */ char padF6[2];
    /* 0xF8 */ u16 record;
} UnkIdEntry;

/* One of the 320 records of D_004869B0 (0x58 bytes). */
typedef struct UnkIdRecord {
    /* 0x00 */ char pad00[0x20];
    /* 0x20 */ s32 flags;
    /* 0x24 */ char pad24[4];
    /* 0x28 */ u16 state;
    /* 0x2A */ char pad2A[0x2E];
} UnkIdRecord;

typedef struct UnkIdTable {
    /* 0x0000 */ UnkIdRecord records[320];
    /* 0x6E00 */ UnkIdEntry *entries[256];
} UnkIdTable;

/* A ring of up to 8 fading entries: every interval the next slot gets a new entry, made
 * like the target entry, and each live slot fades out over the duration (func_002AF500). */
typedef struct UnkFadeSlot {
    /* 0x00 */ s32 entry;
    /* 0x04 */ f32 alpha;
} UnkFadeSlot;

typedef struct UnkFader {
    /* 0x00 */ UnkFadeSlot slots[8];
    /* 0x40 */ s32 target;
    /* 0x44 */ char pad44[4];
    /* 0x48 */ s64 interval;
    /* 0x50 */ s64 duration;
    /* 0x58 */ s64 timer;
    /* 0x60 */ u8 flags;
    /* 0x64 */ s32 count;
    /* 0x68 */ s32 head;
    /* 0x6C */ s32 tail;
} UnkFader;

extern "C" {

extern UnkScene *D_00470B30;
extern UnkIdTable *D_004869B0;
extern s64 D_004933A8;
extern s32 D_0048FDB4;
extern s32 D_0048FDB8;
extern s32 D_0048FDBC;
extern s32 D_0048FDC0;
extern s32 D_0048FDC4;
extern s32 D_0048FDC8;
extern s32 D_0048FDCC;
extern s32 D_0048FDD0;

s32 func_002AF410(UnkFader *fader);
s32 func_002AF500(UnkFader *fader);
u16 func_002AF9B0(u16 id);
void func_002AFAA0(u16 id, u16 slot);
void func_002AFF50(UnkIdEntry *entry, void *arg1, s32 arg2, s32 arg3);
void func_002B03F0(UnkIdEntry *entry, UnkIdEntry *target, s32 arg2, s32 arg3);
void *func_002B0730(UnkIdEntry *entry);
void func_002B0870(UnkIdEntry *entry, void *arg1, s32 arg2, s32 arg3);
void func_00338610(UnkIdEntry *entry, u32 mask, s32 arg2);
void func_00338EA0(UnkIdEntry *entry, s32 arg1);
void func_00339940(UnkIdEntry *entry, u32 arg1);
void func_00339E10(UnkIdEntry *entry, u8 *color, s32 arg2, s32 arg3);
void func_0033A190(UnkIdEntry *entry, s32 alpha, s32 arg2, s32 arg3);
void func_0033AC60(UnkIdEntry *entry, s32 target);

u16 func_002AF930(void);
s32 func_00318890(u16 flag);
s32 func_002AF8A0(UnkObj2AF8A0 *obj);
u8 *func_002AFC00(u8 *obj);

}

/* Misses on the div hazard nops and branch-likely choices (docs/hard-functions.md). */
#ifdef NON_MATCHING
/* Releases an entry: clears its 0x10000000 flag and marks its record (state 1) with 0x400. */
static inline void releaseEntry(s32 id) {
    if (id >= 0) {
        UnkIdEntry *entry = D_004869B0->entries[id];

        if (entry != NULL) {
            UnkIdRecord *record;

            func_00338610(entry, 0x10000000, 1);
            record = &D_004869B0->records[entry->record];
            if (record->state == 1) {
                record->flags |= 0x400;
            }
        }
    }
}

s32 func_002AF500(UnkFader *fader) {
    s32 i;

    if (fader->flags & 1) {
        if (fader->timer > D_004933A8) {
            fader->timer -= D_004933A8;
        } else {
            s32 next;

            fader->timer = 0;
            next = (fader->tail + 1) % fader->count;
            if (next != fader->head) {
                UnkFadeSlot *slot = &fader->slots[next];
                UnkIdEntry *entry;
                UnkIdEntry *target;

                if (slot->entry >= 0) {
                    releaseEntry(slot->entry);
                }
                slot->entry = func_002AF410(fader);
                fader->slots[next].alpha = 1.0f;
                entry = D_004869B0->entries[slot->entry];
                target = D_004869B0->entries[fader->target];
                if (entry != NULL && target != NULL) {
                    u8 color[4];

                    func_0033AC60(entry, fader->target);
                    func_00338EA0(entry, 1);
                    func_002B03F0(entry, target, 0, 0);
                    func_002B0870(entry, func_002B0730(target), 0, 0);
                    func_002AFF50(entry, (u8 *)target + 0x20, 0, 0);
                    func_00339940(entry, 0x40000000);
                    color[0] = 0x40;
                    color[1] = 0x80;
                    color[2] = 0xFF;
                    color[3] = 128.0f;
                    func_00339E10(entry, color, 0, 0);
                    fader->tail = next;
                }
            }
            fader->timer = fader->interval;
        }
    }

    for (i = fader->head;; i++) {
        s32 count = fader->count;
        UnkFadeSlot *slot;

        i %= count;
        slot = &fader->slots[i];
        if (slot->entry >= 0) {
            UnkIdEntry *entry = D_004869B0->entries[slot->entry];

            if (entry != NULL) {
                f32 step = 1.0f * D_004933A8;
                f32 alpha = slot->alpha - step / fader->duration;

                if (alpha <= 0.0f) {
                    fader->head = (fader->head + 1) % count;
                    releaseEntry(slot->entry);
                    slot->entry = -1;
                } else {
                    slot->alpha = alpha;
                    func_0033A190(entry, (s32)(128.0f * alpha), 0, 0);
                }
            }
        }
        if (i == fader->tail) {
            break;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AF500);
#endif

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

/* The game's compiler compares the u16 with slt and biases the switch with lui/ori/add;
 * 2.3-991202 uses sltu and two addi (mechanism 1, docs/hard-functions.md). */
#ifdef NON_MATCHING
/* The id of one of eight slots (0xF000-0xF007); other ids below 0xE000 pass through and
 * 0xE000-0xEFFF give 0xFFFF. */
u16 func_002AF9B0(u16 id) {
    if (id < 0xE000) {
        return id;
    }
    if (id < 0xF000) {
        return 0xFFFF;
    }
    switch (id) {
    case 0xF000:
        return D_0048FDB4;
    case 0xF001:
        return D_0048FDB8;
    case 0xF002:
        return D_0048FDBC;
    case 0xF003:
        return D_0048FDC0;
    case 0xF004:
        return D_0048FDC4;
    case 0xF005:
        return D_0048FDC8;
    case 0xF006:
        return D_0048FDCC;
    case 0xF007:
        return D_0048FDD0;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AF9B0);
#endif

/* Mechanism 1 as func_002AF9B0. */
#ifdef NON_MATCHING
/* Stores an id of 0xE000-0xEFFF in one of the eight slots. */
void func_002AFAA0(u16 id, u16 slot) {
    if (id >= 0xE000 && id < 0xF000) {
        switch (slot) {
        case 0xF000:
            D_0048FDB4 = id;
            break;
        case 0xF001:
            D_0048FDB8 = id;
            break;
        case 0xF002:
            D_0048FDBC = id;
            break;
        case 0xF003:
            D_0048FDC0 = id;
            break;
        case 0xF004:
            D_0048FDC4 = id;
            break;
        case 0xF005:
            D_0048FDC8 = id;
            break;
        case 0xF006:
            D_0048FDCC = id;
            break;
        case 0xF007:
            D_0048FDD0 = id;
            break;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AFAA0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AFB60);

INCLUDE_ASM("asm/nonmatchings/game/game_2AF500", func_002AFB80);

u8 *func_002AFC00(u8 *obj) {
    *obj = 0;
    return obj;
}
