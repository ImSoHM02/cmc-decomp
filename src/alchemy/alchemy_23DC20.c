#include "common.h"

struct Ps2Slot64 { int _00; int _pad[15]; };
struct Ps2ListNode { int _00; Ps2ListNode* _next; int _08; int _0C; };
extern unsigned int D_004742F0[];
extern int D_0047A9D0;
extern int D_004743D8;
extern int D_004743D0;
extern int D_004743C0;
extern int D_004743C8;
extern int D_003F94D8;
extern int D_004743E8;
extern int D_004743F0;
extern int D_00474400;
extern Ps2ListNode* D_00474408;
extern Ps2Slot64 D_00474440[];
extern "C" void func_0023E060();
extern "C" void func_00258E80(int id, void* arg);

extern "C" void func_0023DC20(int state)
{
    unsigned int* flags = &D_004742F0[D_0047A9D0];
    unsigned int mask = 1 << state;
    if (!(mask & *flags)) {
        *flags |= mask;
        func_0023E060();
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023DC70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023DCD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023DD00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023DFE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023E060);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023E8F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023E920);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023EB10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023EC20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023EC80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023EE60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023EF80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023F0C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023F1C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023F270);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023F2B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023F310);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023F440);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023F750);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023F780);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023F880);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023F9E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023FB10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023FC10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023FCC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023FD90);

extern "C" void func_0023FDE0(int value)
{
    D_004743D8 = value;
}

extern "C" void func_0023FDF0(int value)
{
    D_004743D0 = value;
}

extern "C" void func_0023FE00(int a, int b)
{
    D_004743C0 = a;
    D_004743C8 = b;
    D_003F94D8 |= 0xA0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_0023FE30);

extern "C" void func_00240080(int value)
{
    D_004743E8 = value;
}

extern "C" void func_00240090(int on)
{
    D_004743F0 = on ? 2 : 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_002400B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_00240350);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_002405C0);

extern "C" void func_00240830()
{
    D_00474408 = 0;
    D_00474400 = 0x400000;
    func_00258E80(3, &D_00474408);
}

extern "C" int func_00240860(Ps2ListNode* node)
{
    return node->_0C;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_00240870);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_00240A10);

extern "C" void func_00240CE0(Ps2ListNode* node)
{
    node->_next = D_00474408;
    node->_0C = 0;
    D_00474408 = node;
    node->_08 = 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_00240D00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_00240E00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_00240E90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_00240FA0);

extern "C" int func_00241230(int i)
{
    return D_00474440[i]._00;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_00241250);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_002412A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_23DC20", func_002413E0);
