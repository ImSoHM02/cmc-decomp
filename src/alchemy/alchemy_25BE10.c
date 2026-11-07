#include "common.h"

struct Ps2Thread {
    char _00[0x20];
    Ps2Thread* _next;
    int _24;
    char _28[8];
    int _30;
    char _34[10];
    unsigned short _3E;
    char _40[6];
    signed char _state : 7;
    signed char _flag : 1;
    signed char _count;
};
extern int D_0047D890;
extern "C" void func_00260900();
extern "C" void func_00260840();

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

#ifdef NON_MATCHING
extern "C" void func_0025C230(Ps2Thread* thread)
{
    if (thread->_state == 2) {
        thread->_state = 3;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025C230);
#endif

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

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_0025DA50);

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

#ifdef NON_MATCHING
extern "C" void func_002603A0(Ps2Thread* thread)
{
    if (thread->_state != 1) {
        thread->_state = 6;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_002603A0);
#endif

#ifdef NON_MATCHING
extern "C" void func_002603E0(Ps2Thread* thread, int value)
{
    if (thread->_state != 1) {
        thread->_state = 6;
    }
    thread->_30 = value;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_002603E0);
#endif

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

extern "C" void func_00260800()
{
    if (D_0047D890++ == 0) {
        func_00260900();
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_25BE10", func_00260840);

extern "C" void func_002608C0()
{
    if (--D_0047D890 == 0) {
        func_00260840();
    }
}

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
