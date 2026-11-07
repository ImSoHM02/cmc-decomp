#include "common.h"
#include "game/script.h"

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

extern "C" {

extern s64 D_004934C8;
/* Handlers of func_0038C100, one per state. */
extern s32 (*jtbl_00459710[])(void);

s32 func_0038B460(void);
s32 func_0038C100(void);
/* return-1 stubs */
s32 func_0038B760(void);
s32 func_0038B770(void);
s32 func_0038B780(void);
s32 func_0038B790(void);
s32 func_0038B7A0(void);
s32 func_0038B7B0(void);
s32 func_0038B7C0(void);
s32 func_0038B7D0(void);
s32 func_0038B7E0(void);
s32 func_0038B7F0(void);
s32 func_0038B800(void);
s32 func_0038C030(void);
s32 func_0038C040(void);
s32 func_0038C050(void);
s32 func_0038C060(void);
s32 func_0038C070(void);
s32 func_0038C080(void);
s32 func_0038C090(void);
s32 func_0038C0A0(void);
s32 func_0038C0B0(void);
s32 func_0038C0C0(void);
s32 func_0038C0D0(void);
s32 func_0038C0E0(void);
s32 func_0038C0F0(void);
s32 func_0038C130(void);
s32 func_0038C240(void);
s32 func_0038C250(void);
s32 func_0038C260(void);
s32 func_0038C270(void);
s32 func_0038C280(void);
s32 func_0038C290(void);
s32 func_0038C2A0(void);
s32 func_0038C2B0(void);
s32 func_0038C2C0(void);
s32 func_0038C2D0(void);
s32 func_0038C2E0(void);
s32 func_0038C2F0(void);
s32 func_0038C300(void);
s32 func_0038C310(void);
s32 func_0038C320(void);
s32 func_0038C330(void);
s32 func_0038C340(void);
s32 func_0038C350(void);
s32 func_0038C360(void);
s32 func_0038C370(void);
s32 func_0038C380(void);
s32 func_0038C390(void);
s32 func_0038C3A0(void);
s32 func_0038C3B0(void);
s32 func_0038C3C0(void);
s32 func_0038C3D0(void);
s32 func_0038C3E0(void);
s32 func_0038C3F0(void);
void func_003D6FC0(void *obj, s32 value, s32 arg2);

}

INCLUDE_ASM("asm/nonmatchings/game/game_38B320", func_0038B320);

INCLUDE_ASM("asm/nonmatchings/game/game_38B320", func_0038B400);

s32 func_0038B460(void) {
    func_003D6FC0(&D_004934C8, D_0048FD40.code[D_0048FD40.pos], 0);
    D_0048FD40.pos++;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_38B320", func_0038B4C0);

INCLUDE_ASM("asm/nonmatchings/game/game_38B320", func_0038B5C0);

INCLUDE_ASM("asm/nonmatchings/game/game_38B320", func_0038B690);

s32 func_0038B760(void) {
    return 1;
}

s32 func_0038B770(void) {
    return 1;
}

s32 func_0038B780(void) {
    return 1;
}

s32 func_0038B790(void) {
    return 1;
}

s32 func_0038B7A0(void) {
    return 1;
}

s32 func_0038B7B0(void) {
    return 1;
}

s32 func_0038B7C0(void) {
    return 1;
}

s32 func_0038B7D0(void) {
    return 1;
}

s32 func_0038B7E0(void) {
    return 1;
}

s32 func_0038B7F0(void) {
    return 1;
}

s32 func_0038B800(void) {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_38B320", func_0038B810);

INCLUDE_ASM("asm/nonmatchings/game/game_38B320", func_0038BA40);

INCLUDE_ASM("asm/nonmatchings/game/game_38B320", func_0038BCE0);

s32 func_0038C030(void) {
    return 1;
}

s32 func_0038C040(void) {
    return 1;
}

s32 func_0038C050(void) {
    return 1;
}

s32 func_0038C060(void) {
    return 1;
}

s32 func_0038C070(void) {
    return 1;
}

s32 func_0038C080(void) {
    return 1;
}

s32 func_0038C090(void) {
    return 1;
}

s32 func_0038C0A0(void) {
    return 1;
}

s32 func_0038C0B0(void) {
    return 1;
}

s32 func_0038C0C0(void) {
    return 1;
}

s32 func_0038C0D0(void) {
    return 1;
}

s32 func_0038C0E0(void) {
    return 1;
}

s32 func_0038C0F0(void) {
    return 1;
}

s32 func_0038C100(void) {
    return jtbl_00459710[D_0048FD40.args[0]]();
}

s32 func_0038C130(void) {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_38B320", func_0038C140);

s32 func_0038C240(void) {
    return 1;
}

s32 func_0038C250(void) {
    return 1;
}

s32 func_0038C260(void) {
    return 1;
}

s32 func_0038C270(void) {
    return 1;
}

s32 func_0038C280(void) {
    return 1;
}

s32 func_0038C290(void) {
    return 1;
}

s32 func_0038C2A0(void) {
    return 1;
}

s32 func_0038C2B0(void) {
    return 1;
}

s32 func_0038C2C0(void) {
    return 1;
}

s32 func_0038C2D0(void) {
    return 1;
}

s32 func_0038C2E0(void) {
    return 1;
}

s32 func_0038C2F0(void) {
    return 1;
}

s32 func_0038C300(void) {
    return 1;
}

s32 func_0038C310(void) {
    return 1;
}

s32 func_0038C320(void) {
    return 1;
}

s32 func_0038C330(void) {
    return 1;
}

s32 func_0038C340(void) {
    return 1;
}

s32 func_0038C350(void) {
    return 1;
}

s32 func_0038C360(void) {
    return 1;
}

s32 func_0038C370(void) {
    return 1;
}

s32 func_0038C380(void) {
    return 1;
}

s32 func_0038C390(void) {
    return 1;
}

s32 func_0038C3A0(void) {
    return 1;
}

s32 func_0038C3B0(void) {
    return 1;
}

s32 func_0038C3C0(void) {
    return 1;
}

s32 func_0038C3D0(void) {
    return 1;
}

s32 func_0038C3E0(void) {
    return 1;
}

s32 func_0038C3F0(void) {
    return 1;
}
