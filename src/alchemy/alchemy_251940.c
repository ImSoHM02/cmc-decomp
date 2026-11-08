#include "common.h"

extern unsigned int D_004742F0[];
extern unsigned int D_0047CD38;
extern unsigned int D_0047CD48;

extern int D_0047D530;
extern unsigned int D_0047D5B0;
extern s64 D_0047D5C0;
extern s64 D_0047D5C8;
extern s64 D_0047D5D0;
extern s64 D_003F96E0;
extern "C" void func_00260E50(unsigned int* out);

struct Ps2Obj18 { char _00[0x14]; Ps2Obj18* _14; };
extern Ps2Obj18* D_0047CA40[];
extern "C" void func_0018BDD0(Ps2Obj18* p, int tag);

struct Ps2Attr { char _00[0xC]; unsigned char _0C; char _0D[3]; char* _10; char _14[0xC]; short _20; short _22; short _24; short _26[3]; short _2C; };

struct Ps2DrawFrame { char _00[0x1A8]; int _1A8; int _1AC; };
extern Ps2DrawFrame* D_0047C420;
extern int D_0047D588;
extern int D_0047D5A8;
extern "C" void func_0024D400(int value);

extern int D_0047D060;
extern int D_0047D064;
extern int D_0047D068;

struct Ps2Slot64q { s64 _00; int _pad[14]; };
struct Ps2Buffer { int _00[3]; int _0C; int _10; Ps2Buffer* _next; };
extern Ps2Slot64q D_00474420[];
extern int D_003F94D8;
extern int D_0047C6F8;
extern int D_0047D088;
extern int D_0047D090;

extern s64 D_0047D4C0;
extern s64 D_0047D4C8;
extern s64 D_0047D4D0;
extern s64 D_0047D4D8;
extern s64 D_0047D540;
extern short D_0047A4A0;
extern int D_0047D598;
extern int D_0047D5A0;
extern int D_0047D5E0;
extern int D_0047D5E8;

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00251940);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00251BA0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00251D90);

extern "C" void func_00251DD0(int count)
{
    D_0047C6F8 = count - 1 > 0 ? count - 1 : 0;
    D_003F94D8 |= 0x191;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00251E10);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00251EF0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00251FD0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00252090);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00252140);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00252230);

#ifdef NON_MATCHING
extern "C" void func_00252510(int i, unsigned int* a, unsigned int* b)
{
    if (i > 0) {
        if ((D_004742F0[i] >> 1) & 1) {
            *a = D_0047CD38 | 0x1080000;
            *b = D_0047CD48 | 0x1080000;
        } else {
            *a = (D_0047CD38 | 0x1000000) & ~0x80000;
            *b = (D_0047CD48 | 0x1000000) & ~0x80000;
        }
    } else {
        *a = D_0047CD38;
        *b = D_0047CD48;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00252510);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_002525C0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_002526D0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00252B70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00252F40);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00253000);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00253140);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_002532B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00253320);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_002533E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00253530);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_002536A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00253710);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_002543B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_002546F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00254CC0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00254F60);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_002557A0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_002558F0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_002566B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00256930);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00256EB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_002570B0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00257BB0);

#ifdef NON_MATCHING
extern "C" Ps2Buffer* func_00257CF0(Ps2Buffer* node, s64 key)
{
    for (; node != 0; node = node->_next) {
        if (key == D_00474420[node->_10]._00) {
            return node;
        }
    }
    return node;
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00257CF0);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00257D30);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00257D90);

extern "C" void func_00258290(void)
{
    Ps2Obj18** slot;
    Ps2Obj18* next;
    Ps2Obj18* o;
    int i;
    i = 0;
    do {
        slot = &D_0047CA40[i];
        o = *slot;
        while (o) {
            next = o->_14;
            func_0018BDD0(o, 0x11);
            o = next;
        }
        *slot = 0;
        i++;
    } while (i < 6);
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00258310);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00258890);

extern "C" void func_00258D40(int which)
{
    switch (which) {
    case 0:
        D_0047D060 = 0;
        break;
    case 1:
        D_0047D064 = 0;
        break;
    case 2:
        D_0047D068 = 0;
        break;
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00258D90);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00258E80);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00259480);

#ifdef NON_MATCHING
extern "C" void func_00259550(int which)
{
    switch (which) {
    case 2:
        D_0047D090 = 1;
        break;
    case 1:
        D_0047D088 = 1;
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00259550);
#endif

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00259590);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00259A70);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_00259AE0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_0025A430);

extern "C" void func_0025AF30()
{
    D_0047D4C0 = -1;
    D_0047D4C8 = -1;
    D_0047D4D0 = -1;
    D_0047D4D8 = -1;
}

extern "C" void func_0025AF60(void)
{
    unsigned int now;
    s64 d;
    D_0047D530 = 1;
    func_00260E50(&now);
    d = (unsigned int)(now - D_0047D5B0);
    D_0047D5C8 += d;
    D_0047D5C0++;
    if (d < D_003F96E0) {
        D_003F96E0 = d;
    }
    if (d > D_0047D5D0) {
        D_0047D5D0 = d;
    }
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_0025B000);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_0025B1F0);

extern "C" int func_0025B260(s64 value)
{
    return D_0047D540 + 1 >= value;
}

extern "C" int func_0025B280(int value)
{
    return value != D_0047A4A0;
}

extern "C" void func_0025B2A0()
{
    D_0047D598 = 1;
}

extern "C" void func_0025B2B0(int value)
{
    D_0047D5A0 = value;
}

extern "C" void func_0025B2C0(int value)
{
    D_0047D5E0 = value;
    D_0047D5E8 = 0;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_0025B2E0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_0025B670);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_0025BAB0);

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_0025BBC0);

extern "C" int func_0025BC90(int flag)
{
    D_0047C420->_1A8 = ++D_0047D588;
    D_0047C420->_1AC = -1;
    D_0047D5A8++;
    if (flag) {
        func_0024D400(0x35);
    }
    return D_0047D588;
}

INCLUDE_ASM("asm/nonmatchings/alchemy/alchemy_251940", func_0025BD00);
