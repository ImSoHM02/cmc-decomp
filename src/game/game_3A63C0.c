#include "common.h"
#include "game/script.h"

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

/* 0x240-byte records of the table at 0x4FEA30. */
typedef struct UnkRecord240 {
    char pad[0x240];
} UnkRecord240;

extern "C" {

extern u16 D_004934D2;
extern UnkRecord240 D_004FEA30[];
extern u32 *D_005033A0;

void func_0035E500(u32 *obj, s32 arg1, s32 arg2);
void func_0035EFE0(u32 *obj);
void func_00391620(UnkRecord240 *record);
s32 func_003A71E0(void);
s32 func_003A7200(void);
s32 func_003A7220(void);
s32 func_003A7320(void);
s32 func_003A7360(void);
s32 func_003A74C0(void);
s32 func_003A8D10(void);
s32 func_003A9470(void);

}

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A63C0);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A64B0);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A6600);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A6720);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A6870);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A6A50);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A6B50);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A7120);

s32 func_003A71E0(void) {
    D_0048FD9C++;
    return 1;
}

s32 func_003A7200(void) {
    D_0048FD9C++;
    return 1;
}

/* Script opcode: sets or clears bit 15 of *D_005033A0 from a one-byte operand. */
s32 func_003A7220(void) {
    if (D_0048FD40[D_0048FD9C] != 0) {
        *D_005033A0 |= 0x8000;
    } else {
        *D_005033A0 &= ~0x8000;
    }
    D_0048FD9C++;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A7290);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A72A0);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A7310);

/* Script opcode: relative jump by a signed 16-bit little-endian operand. */
s32 func_003A7320(void) {
    u8 *operand = &D_0048FD40[D_0048FD9C];

    D_0048FD9C += (s16)((operand[1] << 8) | operand[0]);
    return 1;
}

s32 func_003A7360(void) {
    D_0048FD9C += 4;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A7380);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A7460);

s32 func_003A74C0(void) {
    func_0035EFE0(D_005033A0);
    func_0035E500(D_005033A0, 0x18C, 0);
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A7500);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A7730);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A7DA0);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A7E20);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A7EF0);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A8010);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A8B30);

s32 func_003A8D10(void) {
    D_004934D2++;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A8D30);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A8F70);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A9030);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A9250);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A9260);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A9300);

s32 func_003A9470(void) {
    func_00391620(&D_004FEA30[D_004934D2]);
    D_004934D2++;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A94C0);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A95A0);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A9660);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A96E0);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A9A30);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A9BC0);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A9CC0);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003A9E90);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003AA0C0);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003AA1D0);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003AA330);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003AA550);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003AA5F0);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003AA6C0);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003AA800);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003AA860);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003AAC60);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003AADE0);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003AAF40);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003AB020);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003AB200);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003AB270);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003AB870);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003ABA70);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003ABB80);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003ABCB0);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003ABFA0);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003AC0A0);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003AC170);

INCLUDE_ASM("asm/nonmatchings/game/game_3A63C0", func_003AC180);
