#include "common.h"
#include "game/actor.h"
#include "game/stage.h"
typedef struct UnkRefObj {
    /* 0x00 */ char padRef[0x28];
    /* 0x28 */ u16 refs;
} UnkRefObj;
typedef struct UnkRefSlots {
    /* 0x000 */ char padRefSlots[0x108];
    /* 0x108 */ UnkRefObj *slots[1];
} UnkRefSlots;
extern "C" void func_00377DB0(UnkRefSlots *owner, s32 i);
typedef struct UnkVoiceBank {
    /* 0x00 */ char padBank[0x3C];
    /* 0x3C */ void **voices; /* func_00371B20's array */
    /* 0x40 */ u32 **states; /* bit 0 of each first word */
    /* 0x44 */ u32 voiceCount;
    /* 0x48 */ u32 stateCount;
    /* 0x4C */ char padBank4C[0xA4];
    /* 0xF0 */ s32 ready;
} UnkVoiceBank;
extern "C" void *func_00371B20(void **voices, u32 count, u8 priority);
extern "C" void *func_00371CA0(void **voices, u32 count, u8 priority);
extern "C" void func_003760D0(struct UnkKeyItem *item);
typedef struct UnkKeyMgr {
    /* 0x00 */ struct UnkKeyItem *items[32];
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

/* A key item of D_00503A40 (view, as game_36EB00's UnkKeyItem): flags at 0x38. */
typedef struct UnkKeyItem {
    /* 0x00 */ char pad00[0x38];
    /* 0x38 */ u32 flags;
    /* 0x3C */ char pad3C[0x5C];
    /* 0x98 */ s32 unk98; /* set by func_00373890 only while flags bit 0 is set */
} UnkKeyItem;

typedef struct UnkShort3 {
    s16 x, y, z;
} UnkShort3;

typedef struct UnkVec3 {
    f32 x, y, z;
} UnkVec3;

extern "C" {

extern s32 D_005056F0;

UnkShort3 func_00326BD0(f32 x, f32 z);
void func_00339E10(void *entry);
void func_0033A190(void *entry);
void func_00373860(UnkKeyItem *item, s32 on);
s32 func_00377660(void);
void func_003777B0(UnkActor *actor, u32 mask, s32 mode);
void func_00377AD0(UnkShort3 *out, UnkVec3 *pos);
void func_00377C00(UnkActor *actor);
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

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00373B40);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00373C20);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00373D60);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00374410);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00374520);

extern "C" void func_003746B0(void *p) {
    func_0014F780(p);
}

extern "C" void func_003746C0(void *p) {
    func_0014F780(p);
}

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_003746D0);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00374750);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_003747E0);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00374A90);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00375870);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_003758E0);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00375A80);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_003760D0);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00376150);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_003764C0);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00376870);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_003768F0);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_003769C0);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00376D60);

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

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00376F60);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377020);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_003770D0);

#ifdef NON_MATCHING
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
#else
INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377180);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_003771E0);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377260);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377310);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377390);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377430);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_003774C0);

#ifdef NON_MATCHING
extern "C" s32 func_00377530(UnkKeyMgr *mgr) {
    s32 i;

    for (i = 31; i >= 0; i--) {
        if (mgr->items[i] == 0) {
            return i;
        }
    }
    return -1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377530);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377570);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_003775E0);

s32 func_00377660(void) {
    return func_003B8580(D_005056F0, 0x600000, 0) != 0;
}

extern "C" s32 func_00377690(void) {
    return func_003B8680(D_005056F0) != 0;
}

#ifdef NON_MATCHING
extern "C" void func_003776C0(UnkKeyMgr *mgr) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (mgr->items[i] != 0) {
            func_003760D0(mgr->items[i]);
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_003776C0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377720);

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

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_003777F0);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377940);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_003779B0);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377A30);

void func_00377AD0(UnkShort3 *out, UnkVec3 *pos) {
    *out = func_00326BD0(pos->x, pos->z);
}

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377B20);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377B90);

void func_00377C00(UnkActor *actor) {
    func_0033A190(D_004869B0->entries[actor->entry]);
}

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377C20);

void func_00377CB0(UnkActor *actor) {
    func_00339E10(D_004869B0->entries[actor->entry]);
}

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377CD0);

#ifdef NON_MATCHING
extern "C" void func_00377D50(UnkRefSlots *owner, s32 i, UnkRefObj *obj) {
    UnkRefObj **slot = &owner->slots[i];
    UnkRefObj *cur = *slot;

    if (cur != 0 && cur != obj) {
        func_00377DB0(owner, i);
    }
    *slot = obj;
    obj->refs++;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377D50);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377DB0);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377E30);
