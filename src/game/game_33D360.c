#include "common.h"
#include <string.h>
#include "alchemy/igMetaObject.h"
typedef struct UnkBits33D {
    /* 0x0 */ char padBits33D[4];
    /* 0x4 */ u32 bits;
} UnkBits33D;
typedef struct UnkRec33D {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ s32 unk4;
    /* 0x8 */ s16 unk8;
    /* 0xA */ s16 unkA;
} UnkRec33D;

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

typedef struct UnkLight {
    /* 0x00 */ char pad00[0x38];
    /* 0x38 */ u32 flags;
    /* 0x3C */ u8 level;
} UnkLight;

/* A bitset with its own storage. */
typedef struct UnkBitset {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ u8 *bits;
    /* 0x08 */ u16 count;
} UnkBitset;

/* A 0xA8-byte sound bank entry (game_2B7750 UnkBankEntry). */
typedef struct UnkBankEntry33D {
    /* 0x00 */ char pad00[0x38];
    /* 0x38 */ u32 flags;
    /* 0x3C */ char pad3C[0x6C];
} UnkBankEntry33D;

extern "C" {

extern void *D_00503320;
extern void *D_00503338;
extern void *D_005032F0;
extern igMetaObject *_Meta__19igBlendFunctionAttr;

void *func_0014F420(u32 size);
void func_0014F780(void *p);
s32 func_002B5EE0(u32 start, u32 end);
void func_0033DB70(void *p);
void func_0033F4F0(void *p);
void func_0033E9C0(UnkLight *light, s32 on);
void func_0033EB10(UnkLight *light, s32 level);
void func_00340030(UnkBitset *set, s32 arg1, u16 count);

}

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_0033D360);

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_0033D510);

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_0033D660);

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_0033D730);

extern "C" void *func_0033D7B0(void *obj, s32 flags) {
    if (obj) {
        func_0033DB70(obj);
        if ((s16)flags > 0) {
            func_0014F780(obj);
        }
    }
    return obj;
}

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_0033D810);

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_0033D8E0);

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_0033DA90);

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_0033DB70);

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_0033DBE0);

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_0033DC70);

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_0033DD40);

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_0033E320);

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_0033E5C0);

extern "C" void *func_0033E630(void *obj, s32 flags) {
    if (obj) {
        func_0033F4F0(obj);
        if ((s16)flags > 0) {
            func_0014F780(obj);
        }
    }
    return obj;
}

extern "C" bool func_0033E690(UnkBankEntry33D *entry) {
    if (!(entry->flags & 1)) {
        return false;
    }
    return func_002B5EE0((u32)entry, (u32)(entry + 1)) ? 1 : 0;
}

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_0033E6D0);

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_0033E930);

void func_0033E9C0(UnkLight *light, s32 on) {
    if (light->flags & 1) {
        if (on) {
            light->flags |= 8;
        } else {
            light->flags &= ~8;
        }
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_0033EA00);

/* Misses: the game keeps the compare in $v1, 2.3 in $at (docs/hard-functions.md). */
void func_0033EB10(UnkLight *light, s32 level) {
    if (level < 0) {
        level = 0;
    }
    if (level >= 64) {
        level = 63;
    }
    light->level = level;
}

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_0033EB40);

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_0033EC40);

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_0033ED40);

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_0033F3A0);

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_0033F4F0);

extern "C" void func_0033F5C0(void *p) {
    func_0014F780(p);
}

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_0033F5D0);

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_0033F8A0);

extern "C" u32 func_0033FA90(UnkBits33D *obj) {
    return obj->bits & 3;
}

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_0033FAA0);

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_0033FBD0);

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_0033FC60);

extern "C" UnkRec33D *func_0033FF40(UnkRec33D *rec) {
    rec->unk0 = 0;
    rec->unk4 = 0;
    rec->unk8 = 0;
    rec->unkA = 0;
    return rec;
}

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_0033FF60);

void func_00340030(UnkBitset *set, s32 arg1, u16 count) {
    s32 size;

    set->unk0 = arg1;
    set->count = count;
    size = (count + 7) >> 3;
    set->bits = (u8 *)func_0014F420(size);
    memset(set->bits, 0, size);
}

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_00340090);

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_00340150);

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_003401E0);

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_00340270);

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_003402E0);

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_00340390);

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_00340450);

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_003404D0);

extern "C" void func_00340610(void) {
    if (D_005032F0) {
        _Meta__19igBlendFunctionAttr->_abstractProxy = D_005032F0;
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_00340630);

extern "C" void *func_00340680(void) {
    return D_00503320;
}

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_00340690);

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_003406A0);

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_00340760);

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_00340950);

INCLUDE_ASM("asm/nonmatchings/game/game_33D360", func_00340A10);

extern "C" void *func_00340C10(void) {
    return D_00503338;
}
