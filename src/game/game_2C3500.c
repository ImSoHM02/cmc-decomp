#include "common.h"
#include <string.h>
#include "game/script.h"

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

extern "C" {

/* Current state of the state machines of func_002C7AA0 and func_002E7D50. */
extern u8 D_0048FDA1;
extern void *D_004869B0;
/* Handlers of func_002C7CA0, one per state. */
extern s32 (*jtbl_00415500[])(void);

void func_002AC200(void *obj, const char *name);
s32 func_002C7AA0(void);
s32 func_002C7AF0(void);
s32 func_002C7C50(void);
s32 func_002C7CA0(void);

}

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C3500);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C3510);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C3530);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C3660);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C3680);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C3690);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C36A0);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C36B0);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C36C0);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C36D0);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C3740);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C3C80);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C3D80);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C3E60);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C4210);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C4400);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C4410);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C4420);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C4510);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C4600);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C46E0);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C4800);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C49A0);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C4B70);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C4FC0);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C50E0);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C5230);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C53C0);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C5530);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C5730);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C58A0);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C5A30);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C5BD0);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C5D60);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C5D70);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C6120);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C6460);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C65B0);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C6720);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C6A70);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C6C30);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C70E0);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C7200);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C7360);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C73D0);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C7590);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C77C0);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C7A50);

/* Matches, but its handler table template (D_004154F0) is in the data the image keeps as
 * assembly; it links from C once this unit's .rodata is split. */
#ifdef NON_MATCHING
/* Calls the handler for the current state (D_0048FDA1). */
s32 func_002C7AA0(void) {
    s32 (*handlers[2])(void) = { func_002C7AF0, func_002C7C50 };

    return handlers[D_0048FDA1]();
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C7AA0);
#endif

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C7AF0);

/* Script opcode: its operand is a string at offset 2 of the script. */
s32 func_002C7C50(void) {
    char *name = (char *)D_0048FD40 + 2;

    func_002AC200(D_004869B0, name);
    D_0048FD9C = strlen(name) + 3;
    return 1;
}

s32 func_002C7CA0(void) {
    return jtbl_00415500[D_0048FDA1]();
}

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C7CD0);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C80D0);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C8150);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C81E0);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002CAE90);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002CB070);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002CB080);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002CB100);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002CB1B0);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002CB230);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002CB2F0);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002CB310);
