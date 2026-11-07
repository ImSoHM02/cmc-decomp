#include "common.h"
#include "game/scriptstate.h"
#include "game/actor.h"
#include "game/battle.h"

/* Event-script opcode handlers of the card shop and deck screens, and the 32-bit set of actors
 * at D_004934C8 (docs/game-engine.md, "Event scripts").
 * Compiled as C++, so the func_XXXXXXXX names are declared extern "C" below. */

/* The record D_004934B4 points to (game_34A070's UnkShopStats). */
typedef struct UnkShopCounts {
    /* 0x00 */ char pad00[0x18];
    /* 0x18 */ u8 unk18;
    /* 0x19 */ char pad19;
    /* 0x1A */ u16 unk1A;
    /* 0x1C */ u16 unk1C;
} UnkShopCounts;

typedef struct UnkFlagsObj UnkFlagsObj;

/* The pad state D_00486810 points to (view): buttons pressed at 0x102. */
typedef struct UnkPadState {
    /* 0x000 */ char pad000[0x102];
    /* 0x102 */ u16 pressed;
} UnkPadState;

extern "C" {

extern s32 (*jtbl_00459650[])(void);
extern s32 D_004FE87C;
extern void *D_004934B0;
extern UnkShopCounts *D_004934B4;
extern void *D_004934B8;
extern void *D_004934BC;
/* A set of actors, one bit each (the bits above 31 stay clear). */
extern s64 D_004934C8;
extern u8 D_004934D0;
extern u8 D_004934D1;
extern u16 D_004934D2;
extern u16 D_004934D6;
extern u16 D_004934E0;
extern char D_0048FF78[];
extern char D_004900B8[];
extern char D_00490CE8[];
extern char D_00492650[];
extern char D_00492790[];
extern char D_00492858[];
extern u32 D_004906D0;
extern u8 D_0050323D;

void *func_0014F420(u32 size);
void func_0014F610(void *p);
inline void release(void *p) {
    if (p != NULL) {
        func_0014F610(p);
    }
}
extern UnkFlagsObj D_00486550;
extern UnkPadState *D_00486810;
extern u8 D_004934E6;
extern u16 D_004FE966;
void func_002AB330(UnkFlagsObj *obj, u8 value);
void func_002FF330(s32 a, s32 b, s32 c, f32 d);
void *memset(void *p, s32 value, u32 size);
void *memcpy(void *dst, const void *src, u32 size);
s32 func_002B17D0(s32 a, s32 b, s32 c);
s32 func_00318890(u16 flag);
s32 func_003189D0(u16 first, u16 count);
s32 func_0032E310(s32 code, s32 start);
s32 func_0037C660(void);
void func_003D6B00(s64 *set, u8 *range, s32 on);
void func_003D6D90(s64 *set, s32 x0, s32 y0, s32 x1, s32 y1, s32 on);
s32 func_00385700(void); s32 func_00385730(void); s32 func_003859B0(void); s32 func_00385A90(void);
s32 func_00385AC0(void); s32 func_00385B90(void); s32 func_00385C50(void); s32 func_00386460(void);
s32 func_00386950(void); s32 func_00386C30(void); s32 func_00386CA0(void); s32 func_00386D40(void);
s32 func_00387010(void); s32 func_00387180(void); s32 func_00387200(void); s32 func_003872C0(void);
s32 func_00387380(void); s32 func_00387410(void); s32 func_003874A0(void); s32 func_003875F0(void);
s32 func_00387940(void); s32 func_00387A70(void); s32 func_00387B50(void); s32 func_00387D60(void);
s32 func_00387EF0(void); s32 func_00388020(void); s32 func_00388150(void); s32 func_003882E0(void);
s32 func_003884D0(void); s32 func_003886C0(void); s32 func_00388900(void); s32 func_003889F0(void);
s32 func_00388E20(void); s32 func_00389040(void); s32 func_00389100(void); s32 func_00389900(void);
s32 func_00389A30(void); s32 func_00389CB0(void); s32 func_00389E30(void); s32 func_0038A040(void);
s32 func_0038A0B0(void); s32 func_0038A160(void); s32 func_0038A4E0(void); s32 func_0038A6B0(void);
s32 func_0038A720(void); s32 func_0038A7D0(void); s32 func_0038A830(void); s32 func_0038A840(void);
s32 func_0038A860(void); s32 func_0038A890(void); s32 func_0038A8B0(void); s32 func_0038A970(void);
s32 func_0038A990(void); s32 func_0038AAD0(void); s32 func_0038AB30(void); s32 func_0038AB90(void);
s32 func_0038ABF0(void); s32 func_0038AC50(void); s32 func_0038AE90(void); s32 func_0038AFA0(void);
s32 func_0038B070(void); s32 func_0038B150(void); s32 func_0038B1F0(void); s32 func_0038B290(void);

}

s32 func_00385700(void) {
    D_004FE87C = func_002B17D0(0, 0x16, 0x384);
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_00385730);

#ifdef NON_MATCHING
/* Takes op[1] percent off the target's value at 8 (op[0] 0), or sets the amount to op[1..2] (op[0]
 * 1), at most the value. */
s32 func_003859B0(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    UnkActor *target = D_004FE0E4;

    switch (op[0]) {
    case 0: {
        s32 value = target->info->unk08;

        D_0048FD40.pos += 2;
        D_004FE112 = value - op[1] * value / 100;
        break;
    }
    case 1:
        D_004FE112 = (op[2] << 8) | op[1];
        if (target->info->unk08 < D_004FE112) {
            D_004FE112 = target->info->unk08;
        }
        D_0048FD40.pos += 3;
        break;
    }
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_003859B0);
#endif

#ifdef NON_MATCHING
s32 func_00385A90(void) {
    UnkActorInfo *info = D_004FE0E4->info;

    info->unk08 -= D_004FE112;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_00385A90);
#endif

s32 func_00385AC0(void) {
    if (func_00318890(0x492) != 0) {
        D_004906D0 = 0x1F4;
    }
    D_004934B0 = func_0014F420(0x5A0);
    memset(D_004934B0, 0, 0x5A0);
    D_004934B4 = (UnkShopCounts *)func_0014F420(0x22);
    memset(D_004934B4, 0, 0x22);
    D_004934B8 = func_0014F420(0xAF0);
    memset(D_004934B8, 0, 0xAF0);
    D_004934BC = func_0014F420(0x20D0);
    memset(D_004934BC, 0, 0x20D0);
    return 1;
}

s32 func_00385B90(void) {
    if (D_004934B0 != NULL) {
        release(D_004934B0);
    }
    D_004934B0 = NULL;
    if (D_004934B4 != NULL) {
        release(D_004934B4);
    }
    D_004934B4 = NULL;
    if (D_004934B8 != NULL) {
        release(D_004934B8);
    }
    D_004934B8 = NULL;
    if (D_004934BC != NULL) {
        release(D_004934BC);
    }
    D_004934BC = NULL;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_00385C50);

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_00386460);

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_00386950);

s32 func_00386C30(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];

    s32 count = D_004934B4->unk1C;

    if (count > 0) {
        D_0048FD40.pos += 2;
        return 1;
    }
    D_0048FD40.pos += (s16)((op[1] << 8) | op[0]);
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_00386CA0);

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_00386D40);

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_00387010);

s32 func_00387180(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];

    if (D_004934D2 == D_004934E0) {
        D_0048FD40.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    D_004934E0 = D_004934D2;
    D_0048FD40.pos += 2;
    return 1;
}

s32 func_00387200(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];

    if (func_00318890(0x463) != 0 && D_004934B4->unk1C + D_004934B4->unk1A + D_004934B4->unk18 < 10) {
        D_0048FD40.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    } else {
        D_0048FD40.pos += 2;
        return 1;
    }
}

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_003872C0);

s32 func_00387380(void) {
    D_004934B4 = (UnkShopCounts *)func_0014F420(0x22);
    memset(D_004934B4, 0, 0x22);
    D_004934B8 = func_0014F420(0xAF0);
    memset(D_004934B8, 0, 0xAF0);
    D_004934BC = func_0014F420(0x20D0);
    memset(D_004934BC, 0, 0x20D0);
    return 1;
}

s32 func_00387410(void) {
    if (D_004934B4 != NULL) {
        release(D_004934B4);
    }
    D_004934B4 = NULL;
    if (D_004934B8 != NULL) {
        release(D_004934B8);
    }
    D_004934B8 = NULL;
    if (D_004934BC != NULL) {
        release(D_004934BC);
    }
    D_004934BC = NULL;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_003874A0);

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_003875F0);

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_00387940);

s32 func_00387A70(void) {
    func_002AB330(&D_00486550, 0x10);
    if (D_00486810->pressed & 0x400) {
        s32 cur = D_004934E6;

        if (cur > 0) {
            D_004934E6 = cur - 1;
        } else {
            D_004934E6 = 4;
        }
        func_002FF330(0, 0x40, 0, 120.0f);
    }
    if (D_00486810->pressed & 0x800) {
        if (D_004934E6 + 1 < 5) {
            D_004934E6 = D_004934E6 + 1;
        } else {
            D_004934E6 = 0;
        }
        func_002FF330(0, 0x40, 0, 120.0f);
    }
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_00387B50);

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_00387D60);

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_00387EF0);

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_00388020);

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_00388150);

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_003882E0);

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_003884D0);

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_003886C0);

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_00388900);

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_003889F0);

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_00388E20);

#ifdef NON_MATCHING
s32 func_00389040(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    u16 id = ((u16 *)D_004934B8)[D_004934D2];

    if (id != 0xFFFF) {
        D_0048FD40.regs[0] = op[0];
        D_0048FD40.regs[1] = id;
        D_0048FD40.regs[2] = D_0048FF30;
        D_0048FD40.pos += 3;
        return 1;
    } else {
        D_0048FD40.pos += 1;
        D_0048FD40.pos += (s16)((op[2] << 8) | op[1]);
        return 1;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_00389040);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_00389100);

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_00389900);

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_00389A30);

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_00389CB0);

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_00389E30);

s32 func_0038A040(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];

    if (D_004934D6 == 0) {
        D_0048FD40.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    D_0048FD40.pos += 2;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_0038A0B0);

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_0038A160);

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_0038A4E0);

s32 func_0038A6B0(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];

    s32 count = D_004934B4->unk1A;

    if (count > 0) {
        D_0048FD40.pos += 2;
        return 1;
    }
    D_0048FD40.pos += (s16)((op[1] << 8) | op[0]);
    return 1;
}

s32 func_0038A720(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];

    if ((func_003189D0(0x445, 2) & 0xFFFF) != 2 && func_0037C660() == 0) {
        D_0048FD40.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    } else {
        D_0048FD40.pos += 2;
        return 1;
    }
}

s32 func_0038A7D0(void) {
    memcpy(D_0048FF78, D_00492650, 0x140);
    memcpy(D_004900B8, D_00492790, 0xC8);
    memcpy(D_00490CE8, D_00492858, 0xAF0);
    return 1;
}

s32 func_0038A830(void) {
    return 1;
}

s32 func_0038A840(void) {
    D_0048FD40.pos += 1;
    return 1;
}

s32 func_0038A860(void) {
    return jtbl_00459650[D_0048FD40.args[0]]();
}

s32 func_0038A890(void) {
    D_004934C8 = 0;
    D_004934D0 = 0;
    D_004934D1 = 0;
    return 1;
}

#ifdef NON_MATCHING
s32 func_0038A8B0(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];

    for (; D_004934D0 < 32; D_004934D0++) {
        if (D_004934C8 & (1 << D_004934D0)) {
            D_004FE966 = D_004934D0;
            D_0048FD40.pos += 2;
            return 1;
        }
    }
    D_0048FD40.pos += (s16)((op[1] << 8) | op[0]);
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_0038A8B0);
#endif

s32 func_0038A970(void) {
    D_004934D0 += 1;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_0038A990);

s32 func_0038AAD0(void) {
    func_003D6B00(&D_004934C8, D_0048FD40.code + D_0048FD40.pos + 2, 1);
    D_0048FD40.pos += 2;
    return 1;
}

s32 func_0038AB30(void) {
    func_003D6B00(&D_004934C8, D_0048FD40.code + D_0048FD40.pos + 2, 0);
    D_0048FD40.pos += 2;
    return 1;
}

s32 func_0038AB90(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];

    func_003D6D90(&D_004934C8, op[0], op[1], op[2], op[3], 1);
    D_0048FD40.pos += 4;
    return 1;
}

s32 func_0038ABF0(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];

    func_003D6D90(&D_004934C8, op[0], op[1], op[2], op[3], 0);
    D_0048FD40.pos += 4;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_0038AC50);

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_0038AE90);

#ifdef NON_MATCHING
s32 func_0038AFA0(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    s32 i;

    for (i = op[0] != 0 ? 0 : D_0050323D + 1; i < 32; i++) {
        if (D_004934C8 & (1 << i)) {
            D_004934C8 &= ~(1 << i);
            D_0050323D = i;
            break;
        }
    }
    if (i == 32) {
        D_0048FD40.pos = (s16)((op[2] << 8) | op[1]);
    }
    D_0048FD40.pos += 3;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_0038AFA0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_0038B070);

s32 func_0038B150(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];

    if (D_004934C8 & (s32)((op[5] << 24) | (op[4] << 16) | (op[3] << 8) | op[2])) {
        D_0048FD40.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    }
    D_0048FD40.pos += 6;
    return 1;
}

s32 func_0038B1F0(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];

    if (D_004934C8 & (1 << (u8)func_0032E310(op[2], 0))) {
        D_0048FD40.pos += (s16)((op[1] << 8) | op[0]);
        return 1;
    } else {
        D_0048FD40.pos += 3;
        return 1;
    }
}

#ifdef NON_MATCHING
s32 func_0038B290(void) {
    u8 *op = &D_0048FD40.code[D_0048FD40.pos];
    s32 i;

    for (i = 0; i < 32; i++) {
        if (D_004934C8 & (1 << i)) {
            D_0048FD40.pos += (s16)((op[1] << 8) | op[0]);
            return 1;
        }
    }
    D_0048FD40.pos += 2;
    return 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_385700", func_0038B290);
#endif

