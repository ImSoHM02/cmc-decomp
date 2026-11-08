#include "common.h"
#include "game/script.h"
#include "game/cardman.h"
#include "game/battle.h"
extern "C" void func_003188D0(u16 first, u16 count, u16 value);
typedef struct UnkFloat12 {
    /* 0x00 */ f32 m[12];
    /* 0x30 */ s32 w;
} UnkFloat12;
typedef struct UnkFlags122 {
    /* 0x000 */ char padF122[0x122];
    /* 0x122 */ u16 flags;
} UnkFlags122;
extern "C" UnkFlags122 *D_00486818;
extern "C" s32 (*jtbl_00415F10[])(void);
extern "C" s32 (*jtbl_00415F80[])(void);
extern "C" void func_003D4CA0(void);
extern "C" void func_003D4CD0(void);
extern "C" void func_003D3340(void);

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

typedef struct UnkPair {
    s32 a;
    s32 b;
} UnkPair;

typedef struct UnkVec4 {
    f32 x, y, z, w;
} UnkVec4;

extern "C" {

/* Handlers of func_002E8AE0, one per state. */
extern s32 (*jtbl_00415F00[])(void);

void func_003D4AC0(void);
void func_003D4C70(void);
s32 func_002E7D50(void);
s32 func_002E7DA0(void);
s32 func_002E7DC0(void);
s32 func_002E7DE0(void);
s32 func_002E8AE0(void);
UnkPair *func_002EFEA0(UnkPair *dst, const UnkPair *src);
UnkVec4 *func_002F00E0(UnkVec4 *dst, const UnkVec4 *src);
s32 func_002F1630(void);
s32 func_002F42A0(void);
s32 func_002F4C90(void);

}

/* Matches, but its handler table template (D_00415ED0) is in the data the image keeps as
 * assembly; it links from C once this unit's .rodata is split. */
/* Calls the handler for the current state (D_0048FDA1). */
s32 func_002E7D50(void) {
    s32 (*handlers[3])(void) = { func_002E7DA0, func_002E7DC0, func_002E7DE0 };

    return handlers[D_0048FD40.args[0]]();
}

s32 func_002E7DA0(void) {
    D_0048FD40.pos = 5;
    return 1;
}

s32 func_002E7DC0(void) {
    D_0048FD40.pos++;
    return 1;
}

s32 func_002E7DE0(void) {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E7DF0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E85E0);

s32 func_002E8AE0(void) {
    return jtbl_00415F00[D_0048FD40.args[0]]();
}

extern "C" s32 func_002E8B10(void) {
    if ((u32)D_0048FD40.regs[4].w >= 0x20) {
        D_0048FD40.regs[4].w = 0;
    }
    if ((u32)D_0048FD40.regs[5].w >= 0x115) {
        D_0048FD40.regs[5].w = 0;
    }
    D_0048FD40.regs[6].w = 1;
    D_0048FD40.regs[7].w = 0;
    D_00486818->flags |= 0xA0;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E8B70);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E9000);

extern "C" s32 func_002E91B0(void) {
    return 1;
}

extern "C" s32 func_002E91C0(void) {
    return 1;
}

extern "C" s32 func_002E91D0(void) {
    return jtbl_00415F10[D_0048FD40.args[0]]();
}

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E9200);

extern "C" s32 func_002E96C0(void) {
    return 0x80;
}

extern "C" s32 func_002E96D0(void) {
    return 0x80;
}

extern "C" s32 func_002E96E0(void) {
    return 1;
}

extern "C" s32 func_002E96F0(void) {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E9700);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E9A90);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002E9F40);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002EAC20);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002EB3E0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002EC720);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002ED600);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002EE6A0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002EEC30);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002EEFF0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002EF320);

UnkPair *func_002EFEA0(UnkPair *dst, const UnkPair *src) {
    dst->a = src->a;
    dst->b = src->b;
    return dst;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002EFEC0);

extern "C" UnkFloat12 *func_002F0010(UnkFloat12 *dst, const UnkFloat12 *src) {
    dst->m[0] = src->m[0];
    dst->m[1] = src->m[1];
    dst->m[2] = src->m[2];
    dst->m[3] = src->m[3];
    dst->m[4] = src->m[4];
    dst->m[5] = src->m[5];
    dst->m[6] = src->m[6];
    dst->m[7] = src->m[7];
    dst->m[8] = src->m[8];
    dst->m[9] = src->m[9];
    dst->m[10] = src->m[10];
    dst->m[11] = src->m[11];
    dst->w = src->w;
    return dst;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F0080);

UnkVec4 *func_002F00E0(UnkVec4 *dst, const UnkVec4 *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = src->w;
    return dst;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F0110);

extern "C" s32 func_002F06D0(void) {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F06E0);

extern "C" s32 func_002F07C0(void) {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F07D0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F0D70);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F0E00);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F15C0);

extern "C" s32 func_002F1610(void) {
    return 1;
}

extern "C" s32 func_002F1620(void) {
    return 1;
}

s32 func_002F1630(void) {
    D_0048FD40.pos++;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F1650);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F2300);

extern "C" s32 func_002F2380(void) {
    func_003188D0((u16)((D_0048FD40.args[2] << 8) + D_0048FD40.args[1]), D_0048FD40.args[0],
                  (u16)((D_0048FD40.args[4] << 8) + D_0048FD40.args[3]));
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F23E0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F2450);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F2500);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F2640);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F2710);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F28F0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F29D0);

extern "C" s32 func_002F2AA0(void) {
    return jtbl_00415F80[D_0048FD40.args[0]]();
}

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F2AD0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F2DF0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F2E80);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F2F90);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F3010);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F3180);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F3DA0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F4170);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F4250);

extern "C" s32 func_002F4290(void) {
    return 0x80;
}

s32 func_002F42A0(void) {
    func_003D4AC0();
    D_0050A250.saveSlot = 0;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F42D0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F4370);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F4A00);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F4B70);

s32 func_002F4C90(void) {
    func_003D4C70();
    return 0x81;
}

extern "C" s32 func_002F4CB0(void) {
    func_003D4CA0();
    return 0x81;
}

extern "C" s32 func_002F4CD0(void) {
    func_003D4CD0();
    return 0x81;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F4CF0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F4FD0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F5050);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F5190);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F51F0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F52A0);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F5310);

extern "C" s32 func_002F53A0(void) {
    D_0048FDE0.vars.round = D_0048FD40.code[D_0048FD40.pos];
    D_0048FD40.pos++;
    return 1;
}

extern "C" s32 func_002F53E0(void) {
    func_003D3340();
    return 0x81;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F5400);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F5560);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F5660);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F5770);

INCLUDE_ASM("asm/nonmatchings/game/game_2E7D50", func_002F57F0);
