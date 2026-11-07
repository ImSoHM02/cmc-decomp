#include "common.h"

extern int D_0047D718;
extern int D_0047D720;
extern int D_0047D778;
extern int D_0047D8A0;
extern int D_0047D8F8;
extern int D_0047DC10;
extern int D_0047DC18;
extern "C" void func_00260F10(int usec);
extern "C" int SignalSema(int sema);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025BE10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025BE80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025BED0);

extern "C" unsigned short func_0025BF60(unsigned short* p)
{
    return p[0x1F];
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025BF70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025C020);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025C070);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025C1C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025C230);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025C270);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025C5C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025CCB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025CD00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025CE20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025CFA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025D250);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025D3E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025D510);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025D580);

extern "C" int func_0025DA50(int value)
{
    int bits = 0;
    while ((value >>= 1) != 0) {
        bits++;
    }
    return bits;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025DA80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025E280);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025E640);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025EA10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025EDC0);

extern "C" s64 func_0025EEE0(s64* p)
{
    return *p;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025EEF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025F2C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025F460);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025F640);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025F770);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025FE20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00260350);

extern "C" void func_00260390(int* p, int value)
{
    p[9] = value;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_002603A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_002603E0);

extern "C" void func_00260420(int bit)
{
    if (bit > 0) {
        D_0047D718 |= 1 << bit;
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00260450);

extern "C" void func_00260580(int value)
{
    D_0047D720 = value;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00260590);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00260800);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00260840);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_002608C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00260900);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00260B90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00260C20);

extern "C" void func_00260E50(int* out)
{
    *out = *(volatile int*)0x10000800 | (D_0047D778 << 16);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00260E70);

extern "C" void func_00260EF0(int msec)
{
    func_00260F10(msec * 1000);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00260F10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00260FB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00261070);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_002611A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00261340);

extern "C" void func_002613D0()
{
    D_0047D8A0 = 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_002613E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_002614B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00261580);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00261710);

extern "C" int func_00261A40()
{
    return D_0047D8F8;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00261A50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00261B10);

extern "C" void func_00261B90()
{
    D_0047DC18 = 0;
    SignalSema(D_0047DC10);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00261BB0);
