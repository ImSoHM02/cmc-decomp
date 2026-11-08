#include "common.h"
#include <string.h>
#include "game/script.h"
#include "game/stage.h"
#include "game/actor.h"
extern "C" {
s32 func_002AE340(UnkStage *stage, s32 slot);
s32 func_002C7A50(void);
}

/* The member at 0x120 of a stage entry (game_35A5E0): flags and a linked object. */
typedef struct UnkLink2C {
    /* 0x0 */ s32 flags;
    /* 0x4 */ char pad4[4];
    /* 0x8 */ void *target;
} UnkLink2C;

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

extern "C" {

/* Handlers of func_002C7CA0, one per state. */
extern s32 (*jtbl_00415500[])(void);

extern u16 D_004FE966;

void func_002AC200(void *obj, const char *name);
void func_0032A620(UnkActor *actor);
s32 func_002C7AA0(void);
s32 func_002C7AF0(void);
s32 func_002C7C50(void);
s32 func_002C7CA0(void);

}

extern "C" s32 func_002C3500(void) {
    return 1;
}

extern "C" s32 func_002C3510(void) {
    D_0048FD40.pos += 0x13;
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C3530);

extern "C" s32 func_002C3660(void) {
    D_0048FD40.pos += 0x17;
    return 1;
}

extern "C" s32 func_002C3680(void) {
    return 1;
}

extern "C" s32 func_002C3690(void) {
    return 1;
}

extern "C" s32 func_002C36A0(void) {
    return 1;
}

extern "C" s32 func_002C36B0(void) {
    return 1;
}

extern "C" s32 func_002C36C0(void) {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C36D0);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C3740);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C3C80);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C3D80);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C3E60);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C4210);

extern "C" s32 func_002C4400(UnkLink2C *link) {
    return link->flags;
}

extern "C" void *func_002C4410(UnkLink2C *link) {
    return link->target;
}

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

extern "C" s32 func_002C5D60(void) {
    return 1;
}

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

#ifdef NON_MATCHING
s32 func_002C7A50(void) {
    s32 i;
    for (i = 0; i < 0x100; i++) {
        func_002AE340(D_004869B0, i);
    }
    return 0x81;
}
#else
INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C7A50);
#endif

/* Matches, but its handler table template (D_004154F0) is in the data the image keeps as
 * assembly; it links from C once this unit's .rodata is split. */
/* Calls the handler for the current state (D_0048FDA1). */
s32 func_002C7AA0(void) {
    s32 (*handlers[2])(void) = { func_002C7AF0, func_002C7C50 };

    return handlers[D_0048FD40.args[0]]();
}

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C7AF0);

/* Script opcode: its operand is a string at offset 2 of the script. */
s32 func_002C7C50(void) {
    char *name = (char *)D_0048FD40.code + 2;

    func_002AC200(D_004869B0, name);
    D_0048FD40.pos = strlen(name) + 3;
    return 1;
}

s32 func_002C7CA0(void) {
    return jtbl_00415500[D_0048FD40.args[0]]();
}

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C7CD0);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C80D0);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C8150);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002C81E0);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002CAE90);

extern "C" s32 func_002CB070(void) {
    return 1;
}

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002CB080);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002CB100);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002CB1B0);

INCLUDE_ASM("asm/nonmatchings/game/game_2C3500", func_002CB230);

extern "C" s32 func_002CB2F0(void) {
    D_0048FD40.pos += 1;
    return 1;
}

extern "C" s32 func_002CB310(void) {
    func_0032A620(&D_004FEA30[D_004FE966]);
    return 1;
}
