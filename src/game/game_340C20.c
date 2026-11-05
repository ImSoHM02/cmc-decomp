#include "common.h"

/* Compiled as C++ (configure.py), so functions that keep their func_XXXXXXXX names are
 * declared extern "C" here; their definitions below inherit the C linkage. */

typedef struct UnkCallbackHolder {
    /* 0x00 */ char pad00[0x40];
    /* 0x40 */ void (*callback)(void);
} UnkCallbackHolder;

extern "C" {

extern UnkCallbackHolder *D_00503330;
extern void *D_00503338;

void func_0015D620(void *arg0, void *arg1);
void func_0015E080(void (*arg0)(void), void (*arg1)(void));
void func_0015E780(void (*callback)(void));
void func_001F8BE0(void);
void func_00340C20(void);
void func_00340C90(void);
void func_00340CA0(void);
void func_00340F90(void);
void func_00341410(void);
void func_003415C0(void);
void func_003415F0(void);
void func_00341600(void *arg);
void func_00341780(void);

}

void func_00340C20(void) {
    func_00340C90();
    func_00340F90();
    func_00341410();
    func_00341780();
}

INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00340C60);

void func_00340C90(void) {
    func_0015E780(func_00340CA0);
}

INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00340CA0);

INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00340DD0);

INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00340E20);

INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00340E90);

INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00340F90);

INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00340FA0);

INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_003410D0);

INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00341120);

INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00341130);

INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_003411A0);

INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00341260);

INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00341410);

INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00341420);

INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00341560);

INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_003415B0);

void func_003415C0(void) {
    func_0015E080(func_003415F0, D_00503330->callback = func_001F8BE0);
}

INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_003415E0);

INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_003415F0);

void func_00341600(void *arg) {
    func_00341780();
    func_0015D620(D_00503338, arg);
}

INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00341640);

INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00341780);

INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00341790);

INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_003418D0);

INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00341920);

INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00341A10);

INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00341A20);

INCLUDE_ASM("asm/nonmatchings/game/game_340C20", func_00341AA0);
