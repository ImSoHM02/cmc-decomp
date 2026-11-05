#include "common.h"

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

typedef struct UnkActor {
    /* 0x00 */ char pad00[0x38];
    /* 0x38 */ u32 flags;
    /* 0x3C */ char pad3C[0x38];
    /* 0x74 */ u16 entryIndex;
    /* 0x76 */ char pad76[2];
    /* 0x78 */ u32 flags78;
} UnkActor;

typedef struct UnkShort3 {
    s16 x, y, z;
} UnkShort3;

typedef struct UnkVec3 {
    f32 x, y, z;
} UnkVec3;

typedef struct UnkEntryTable {
    /* 0x0000 */ char pad0000[0x6E00];
    /* 0x6E00 */ void *entries[256];
} UnkEntryTable;

extern "C" {

extern UnkEntryTable *D_004869B0;
extern s32 D_005056F0;

UnkShort3 func_00326BD0(f32 x, f32 z);
void func_00339E10(void *entry);
void func_0033A190(void *entry);
void func_00373860(UnkActor *actor, s32 on);
s32 func_00377660(void);
void func_003777B0(UnkActor *actor, u32 mask, s32 mode);
void func_00377AD0(UnkShort3 *out, UnkVec3 *pos);
void func_00377C00(UnkActor *actor);
void func_00377CB0(UnkActor *actor);
s32 func_003B8580(s32 handle, s32 mask, s32 arg2);

}

void func_00373860(UnkActor *actor, s32 on) {
    if (on) {
        actor->flags |= 2;
    } else {
        actor->flags &= ~2;
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00373890);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_003738B0);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00373AE0);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00373AF0);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00373B00);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00373B20);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00373B30);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00373B40);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00373C20);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00373D60);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00374410);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00374520);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_003746B0);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_003746C0);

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

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00376EA0);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00376F00);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00376F60);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377020);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_003770D0);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377180);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_003771E0);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377260);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377310);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377390);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377430);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_003774C0);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377530);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377570);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_003775E0);

s32 func_00377660(void) {
    return func_003B8580(D_005056F0, 0x600000, 0) != 0;
}

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377690);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_003776C0);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377720);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_003777A0);

/* Sets the flags to `mask` (mode < 0), sets the bits of `mask` (mode > 0) or clears them
 * (mode 0). */
void func_003777B0(UnkActor *actor, u32 mask, s32 mode) {
    if (mode < 0) {
        actor->flags78 = mask;
    } else if (mode != 0) {
        actor->flags78 |= mask;
    } else {
        actor->flags78 &= ~mask;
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
    func_0033A190(D_004869B0->entries[actor->entryIndex]);
}

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377C20);

void func_00377CB0(UnkActor *actor) {
    func_00339E10(D_004869B0->entries[actor->entryIndex]);
}

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377CD0);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377D50);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377DB0);

INCLUDE_ASM("asm/nonmatchings/game/game_373860", func_00377E30);
