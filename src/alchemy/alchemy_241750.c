#include "common.h"

struct Ps2Slot64q { s64 _00; int _pad[14]; };
struct Ps2Buffer { int _00[3]; int _0C; int _10; Ps2Buffer* _next; };
extern Ps2Slot64q D_00474420[];
struct Ps2Slot64c { int _00; int _pad[15]; };
extern Ps2Slot64c D_00474444[];
extern Ps2Slot64c D_00474448[];

struct Ps2Slot64b { int _00; int _pad[15]; };
struct Ps2Node18 { int _00[5]; Ps2Node18* _next; int _18; };
extern Ps2Slot64b D_0047444C[];
extern Ps2Slot64b D_0047442C[];
extern int D_0047A450;
extern int D_0047A458;
extern int D_0047A4C8;
extern short D_0047A49A;
extern int D_0047A4AC;
extern int D_003F8C88;
extern Ps2Node18* D_0047A4D8;
extern int D_0047A860;
extern int D_0047D508;
extern "C" void func_00258E80(int id, void* arg);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00241750);

extern "C" int func_002417C0(int i)
{
    return D_0047444C[i]._00;
}

extern "C" void func_002417E0(int i, s64 a, int b, int c)
{
    D_00474420[i]._00 = a;
    D_00474444[i]._00 = b;
    D_00474448[i]._00 = c;
}

extern "C" int func_00241820(int i)
{
    return D_0047442C[i]._00 & 1;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00241840);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_002418C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00241930);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_002419A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00241A10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00241A80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00241AD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00241B60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00241C40);

extern "C" void func_00241E60(int value)
{
    D_0047A458 = D_0047A450;
    D_0047A450 = value;
}

extern "C" int func_00241E80()
{
    int old = D_0047A450;
    D_0047A450 = D_0047A458;
    D_0047A458 = 0;
    return old;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00241EB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00241F60);

extern "C" void func_00241FD0()
{
}

extern "C" void func_00241FE0(int on)
{
    int value = on != 0;
    D_0047A4C8 = value;
    D_0047A49A = value;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00242000);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00242060);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00243060);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00243B20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00243B90);

extern "C" void func_00243C10(int* out)
{
    *out = D_0047A4AC;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00243C20);

extern "C" void func_00243E70(int value)
{
    D_003F8C88 = value;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00243E80);

extern "C" void func_00244100(Ps2Node18* node)
{
    node->_next = D_0047A4D8;
    node->_18 = 0;
    D_0047A4D8 = node;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00244120);

extern "C" void func_002441B0()
{
    D_0047A4D8 = 0;
    func_00258E80(13, &D_0047A4D8);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_002441D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00244350);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00244560);

extern "C" short func_00244690(short* p)
{
    return p[0x18];
}

extern "C" short func_002446A0(short* p)
{
    return p[0x19];
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_002446B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00244BE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00244CB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00244D00);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00244D50);

extern "C" int func_00244D90(int* p)
{
    return p[3];
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00244DA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00244E30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00244E80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00244ED0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_002452B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_002454F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00245550);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_002456F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00245890);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00245A20);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00245BB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00245D50);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00245DA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00245E80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00245ED0);

extern "C" void func_00245F50()
{
    D_0047A860 = 0;
    func_00258E80(8, &D_0047A860);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00245F70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00246040);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00246090);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_002462E0);

extern "C" int func_00246380()
{
    return D_0047D508;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_241750", func_00246390);
