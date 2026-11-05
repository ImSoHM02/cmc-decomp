#include "common.h"

/* The first functions of the game region. Compiled as C++ (configure.py), so functions that
 * keep their func_XXXXXXXX names are extern "C". */

typedef struct UnkMgr {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 handle;
    /* 0x0C */ char pad0C[0x40];
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ s32 unk50;
    /* 0x54 */ char pad54[4];
    /* 0x58 */ s8 unk58;
    /* 0x59 */ s8 unk59;
} UnkMgr;

typedef struct UnkEvent {
    /* 0x00 */ char pad00[0xC];
    /* 0x0C */ s16 x;
    /* 0x0E */ s16 y;
} UnkEvent;

extern "C" {

extern UnkMgr *D_004864D0;
extern s8 D_004864C0;

void func_002A8EC0(s32 handle);
void func_002A8ED0(s32 handle, s32 x, s32 y);
void func_002A8F00(s32 handle, s32 x, s32 y);
void func_002AA8E0(void);
void func_002AA950(void);

void func_002A7270(s32 arg0, s32 arg1, s32 arg2) {
    UnkMgr *mgr = D_004864D0;

    mgr->unk0 = arg1;
    mgr->unk4 = arg2;
    func_002A8EC0(mgr->handle);
}

void func_002A7290(s32 arg0, s32 arg1) {
    switch (arg1) {
    case 27:
        D_004864C0 = 1;
        break;
    }
    func_002AA8E0();
}

void func_002A72C0(void) {
    func_002AA950();
}

void func_002A72D0(s32 arg0, UnkEvent *event, s32 mode) {
    s32 x = event->x;
    s32 y = event->y;
    UnkMgr *mgr = D_004864D0;

    mgr->unk50 = 1;
    mgr->unk59 = 0;
    mgr->unk58 = 0;
    switch (mode) {
    case 0:
        func_002A8ED0(mgr->handle, x, y);
        mgr->unk58 = 1;
        break;
    case 1:
        mgr->unk4C = y;
        mgr->unk59 = 1;
        break;
    }
}

void func_002A7340(s32 arg0, UnkEvent *event, s32 mode) {
    s32 x = event->x;
    s32 y = event->y;
    UnkMgr *mgr = D_004864D0;

    mgr->unk50 = 1;
    mgr->unk59 = 0;
    mgr->unk58 = 0;
    switch (mode) {
    case 0:
        func_002A8F00(mgr->handle, x, y);
        mgr->unk58 = 0;
        break;
    case 1:
        mgr->unk59 = 0;
        break;
    }
}

}

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A73B0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A7560);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A76A0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A76D0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A8120);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A8160);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A83A0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A89A0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A8AA0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A8B20);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A8B30);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A8D30);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A8D60);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A8D70);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A8D90);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A8DB0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A8DD0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A8DE0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A8E00);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A8E10);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A8E20);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A8E30);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A8E40);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A8E60);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A8EC0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A8ED0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A8EF0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A8F00);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A8F20);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A9150);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A9350);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A93F0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A94E0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A9540);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A9560);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A96B0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A97E0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A9900);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A9A00);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A9B80);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A9BB0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A9CD0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002A9E20);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AA4B0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AA630);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AA750);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AA7D0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AA810);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AA850);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AA8E0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AA950);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AA9C0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AABC0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AAC30);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AACA0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AB2D0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AB2E0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AB2F0);

INCLUDE_ASM("asm/nonmatchings/game/game_2A7270", func_002AB330);
